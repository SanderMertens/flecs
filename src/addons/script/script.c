/**
 * @file addons/script/script.c
 * @brief Script API.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "script.h"

ECS_COMPONENT_DECLARE(EcsScript);
ECS_COMPONENT_DECLARE(EcsScriptVisitor);
ECS_COMPONENT_DECLARE(EcsScriptConstVar);
ECS_COMPONENT_DECLARE(EcsScriptMutVar);
ECS_COMPONENT_DECLARE(EcsScriptFunction);
ECS_COMPONENT_DECLARE(EcsScriptMethod);
ECS_DECLARE(EcsScriptVectorType);
ECS_DECLARE(EcsScriptIncludedBy);
ECS_DECLARE(EcsScriptReconcileDelete);

static void flecs_script_undo_fini(
    ecs_vec_t *undo)
{
    char **versions = ecs_vec_first(undo);
    int32_t i, count = ecs_vec_count(undo);
    for (i = 0; i < count; i ++) {
        ecs_os_free(versions[i]);
    }

    ecs_vec_fini_t(NULL, undo, char*);
}

static void flecs_script_undo_push(
    EcsScript *s,
    const char *code)
{
    if (!s->code || !ecs_os_strcmp(s->code, code)) {
        return;
    }

    ecs_vec_init_if_t(&s->undo, char*);

    if (ecs_vec_count(&s->undo) >= FLECS_SCRIPT_UNDO_MAX) {
        ecs_os_free(ecs_vec_first_t(&s->undo, char*)[0]);
        ecs_vec_remove_ordered_t(&s->undo, char*, 0);
    }

    ecs_vec_append_t(NULL, &s->undo, char*)[0] = s->code;
    s->code = NULL;
}

static void flecs_script_component_fini(
    EcsScript *ptr)
{
    if (ptr->template_) {
        flecs_script_template_fini(
            flecs_script_impl(ptr->script), ptr->template_);
    }

    if (ptr->script) {
#ifdef FLECS_SCRIPT_ASYNC
        if (!ptr->template_) {
            flecs_script_async_tasks_free(
                &flecs_script_impl(ptr->script)->async_tasks);
        }
#endif
        ecs_script_free(ptr->script);
    }

    ecs_os_free(ptr->filename);
    ecs_os_free(ptr->code);
    ecs_os_free(ptr->error);
    ecs_os_free(ptr->saved_code);
    flecs_script_undo_fini(&ptr->undo);
    flecs_script_ref_observers_fini(&ptr->observers);
    flecs_script_ref_observers_fini(&ptr->dyn_observers);
}

static ECS_MOVE(EcsScript, dst, src, {
    flecs_script_component_fini(dst);
    *dst = *src;
    ecs_os_zeromem(src);
})

static ECS_DTOR(EcsScript, ptr, {
    flecs_script_component_fini(ptr);
})

static ecs_id_t flecs_script_tag(
    ecs_entity_t script,
    ecs_entity_t instance)
{
    if (!instance) {
        return ecs_pair_t(EcsScript, script);
    } else {
        return ecs_pair(EcsChildOf, instance);
    }
}

ecs_script_t* flecs_script_new(
    ecs_world_t *world) 
{
    ecs_script_impl_t *result = ecs_os_calloc_t(ecs_script_impl_t);
    flecs_allocator_init(&result->allocator);
    ecs_parser_t parser = { .script = result };
    result->root = flecs_script_scope_new(&parser);
    result->pub.world = world;
    result->refcount = 1;
    ecs_vec_init_t(NULL, &result->async_tasks, void*, 0);
    ecs_vec_init_t(NULL, &result->refs, ecs_script_ref_t, 0);
    flecs_script_reads_init(&result->run_refs);
    flecs_script_state_init(&result->state);
    ecs_vec_init_t(NULL, &result->regions, ecs_script_region_t, 0);
    ecs_vec_init_t(NULL, &result->internal_ext, uint64_t*, 0);
    ecs_vec_init_t(NULL, &result->unresolved_refs,
        ecs_script_unresolved_ref_t, 0);
    ecs_vec_init_t(NULL, &result->unresolved_component_refs,
        ecs_script_unresolved_component_ref_t, 0);
    ecs_vec_init_t(NULL, &result->failed_includes, ecs_entity_t, 0);
    ecs_vec_init_t(NULL, &result->includes, ecs_entity_t, 0);
    ecs_vec_init_t(NULL, &result->owned_includes, ecs_entity_t, 0);
    ecs_vec_init_t(NULL, &result->script_deps, ecs_entity_t, 0);
    ecs_vec_init_t(NULL, &result->skip_unknown_warned, char*, 0);
    return &result->pub;
}

char* ecs_script_ir_to_str(
    const ecs_script_t *script)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));
    int r = 0;
    if (!impl->compiled) {
        ecs_entity_t prev_scope = ecs_set_scope(script->world, 0);
        r = flecs_script_eval(script, NULL, 0, 0, NULL);
        ecs_set_scope(script->world, prev_scope);
    }

    ecs_script_ir_t *ir = r ? NULL : flecs_script_ir_ensure(impl);
    if (!ir) {
        goto error;
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    flecs_script_ir_to_buf(impl, ir, &buf);
    return ecs_strbuf_get(&buf);
error:
    return NULL;
}

void flecs_script_skip_unknown_warn(
    ecs_script_t *script,
    const char *name,
    const char *msg)
{
    ecs_script_impl_t *impl = flecs_script_impl(script);
    char **names = ecs_vec_first(&impl->skip_unknown_warned);
    int32_t i, count = ecs_vec_count(&impl->skip_unknown_warned);
    for (i = 0; i < count; i ++) {
        if (!ecs_os_strcmp(names[i], name)) {
            return;
        }
    }

    ecs_vec_append_t(NULL, &impl->skip_unknown_warned, char*)[0] =
        ecs_os_strdup(name);

    ecs_warn("%s: %s '%s'", impl->pub.name ? impl->pub.name : "script",
        msg, name);
}

void flecs_script_pos_to_line_col(
    const char *code,
    const char *pos,
    int32_t *line,
    int32_t *column)
{
    line[0] = 0;
    column[0] = 0;
    if (!code || !pos || (pos < code) || (pos > &code[ecs_os_strlen(code)])) {
        return;
    }

    const char *ptr, *line_start = code;
    line[0] = 1;
    for (ptr = code; ptr < pos; ptr ++) {
        if (ptr[0] == '\n') {
            line[0] ++;
            line_start = ptr + 1;
        }
    }

    column[0] = flecs_ito(int32_t, pos - line_start) + 1;
}

void flecs_script_unresolved_ref_add(
    ecs_script_impl_t *impl,
    const char *pos,
    const char *name,
    flecs_script_unresolved_kind_t kind)
{
    ecs_script_unresolved_ref_t *ref = ecs_vec_append_t(
        NULL, &impl->unresolved_refs, ecs_script_unresolved_ref_t);
    ref->name = name;
    ref->kind = kind;
    flecs_script_pos_to_line_col(impl->pub.code, pos, &ref->line, &ref->column);
    ref->offset = ref->line ? (int32_t)(pos - impl->pub.code) : -1;
}

void ecs_script_clear(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance)
{
    if (!instance) {
        flecs_delete_with(world, ecs_pair_t(EcsScript, script), true);
    } else {
        ecs_assert(ecs_is_alive(world, instance), ECS_INTERNAL_ERROR, NULL);
        ecs_vec_t to_delete = {0};
        ecs_vec_init_t(&world->allocator, &to_delete, ecs_entity_t, 0);

        ecs_iter_t it = ecs_children(world, instance);
        while (ecs_children_next(&it)) {
            if (it.table) {
                if (ecs_table_has_id(world, it.table, ecs_pair(EcsScriptTemplate, script))) {
                    int32_t i, count = it.count;
                    for (i = 0; i < count; i ++) {
                        ecs_vec_append_t(
                            &world->allocator, &to_delete, ecs_entity_t)[0] = 
                                it.entities[i];
                    }
                }
            } else {
                int32_t i, count = it.count;
                for (i = 0; i < count; i ++) {
                    ecs_entity_t e = it.entities[i];
                    if (ecs_has_pair(world, e, EcsScriptTemplate, script)) {
                        ecs_vec_append_t(
                            &world->allocator, &to_delete, ecs_entity_t)[0] = e;
                    }
                }
            }
        }

        ecs_entity_t *to_delete_ids = ecs_vec_first(&to_delete);
        int32_t i, count = ecs_vec_count(&to_delete);
        for (i = 0; i < count; i ++) {
            ecs_delete(world, to_delete_ids[i]);
        }

        ecs_vec_fini_t(&world->allocator, &to_delete, ecs_entity_t);
    }
}

int ecs_script_run_w_desc(
    ecs_world_t *world,
    const char *name,
    const char *code,
    const ecs_script_eval_desc_t *desc,
    ecs_script_eval_result_t *result)
{
    ecs_script_t *script = ecs_script_parse(world, name, code, desc, result);
    if (!script) {
        return -1;
    }

    int r = ecs_script_eval(script, desc, result);
    ecs_script_free(script);
    return r;
}

int ecs_script_run(
    ecs_world_t *world,
    const char *name,
    const char *code,
    ecs_script_eval_result_t *result)
{
    return ecs_script_run_w_desc(world, name, code, NULL, result);
}

int ecs_script_run_file_w_desc(
    ecs_world_t *world,
    const char *filename,
    const ecs_script_eval_desc_t *desc)
{
    char *script = flecs_load_from_file(filename);
    if (!script) {
        return -1;
    }

    int result = ecs_script_run_w_desc(world, filename, script, desc, NULL);
    ecs_os_free(script);
    return result;
}

int ecs_script_run_file(
    ecs_world_t *world,
    const char *filename) 
{
    return ecs_script_run_file_w_desc(world, filename, NULL);
}

void ecs_script_free(
    ecs_script_t *script)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_script_impl_t *impl = flecs_script_impl(script);
    ecs_check(impl->refcount > 0, ECS_INVALID_OPERATION, NULL);
    if (!--impl->refcount) {
#ifdef FLECS_SCRIPT_ASYNC
        flecs_script_async_tasks_free(&impl->async_tasks);
#endif
        ecs_vec_fini_t(NULL, &impl->async_tasks, void*);
        ecs_assert(impl->task_refcount == 0, ECS_INVALID_OPERATION,
            "script freed while tasks are still alive");
        flecs_script_ir_free(impl->ir);
        impl->ir = NULL;
        flecs_script_ref_index_free(impl->dyn_index);
        impl->dyn_index = NULL;
        flecs_script_edit_cache_fini(impl);
        flecs_script_visit_free(script);
        flecs_expr_visit_free(script, impl->expr);
        ecs_vec_fini_t(NULL, &impl->refs, ecs_script_ref_t);
        flecs_script_reads_fini(&impl->run_refs);
        flecs_script_state_fini(&impl->state);
        ecs_vec_fini_t(NULL, &impl->regions, ecs_script_region_t);
        {
            uint64_t **ext = ecs_vec_first(&impl->internal_ext);
            int32_t ei, ecount = ecs_vec_count(&impl->internal_ext);
            for (ei = 0; ei < ecount; ei ++) {
                ecs_os_free(ext[ei]);
            }

            ecs_vec_fini_t(NULL, &impl->internal_ext, uint64_t*);
        }
        ecs_vec_fini_t(NULL, &impl->unresolved_refs,
            ecs_script_unresolved_ref_t);
        ecs_vec_fini_t(NULL, &impl->unresolved_component_refs,
            ecs_script_unresolved_component_ref_t);
        ecs_vec_fini_t(NULL, &impl->failed_includes, ecs_entity_t);
        ecs_vec_fini_t(NULL, &impl->includes, ecs_entity_t);
        ecs_vec_fini_t(NULL, &impl->owned_includes, ecs_entity_t);
        ecs_vec_fini_t(NULL, &impl->script_deps, ecs_entity_t);
        {
            char **warned = ecs_vec_first(&impl->skip_unknown_warned);
            int32_t wi, wcount = ecs_vec_count(&impl->skip_unknown_warned);
            for (wi = 0; wi < wcount; wi ++) {
                ecs_os_free(warned[wi]);
            }

            ecs_vec_fini_t(NULL, &impl->skip_unknown_warned, char*);
        }
        flecs_free(&impl->allocator,
            impl->token_buffer_size, impl->token_buffer);
        flecs_allocator_fini(&impl->allocator);
        ecs_os_free(ECS_CONST_CAST(char*, impl->pub.name)); /* safe, owned value */
        ecs_os_free(ECS_CONST_CAST(char*, impl->pub.code)); /* safe, owned value */
        ecs_os_free(impl);
    }

error:
    return;
}

static EcsScript* flecs_script_set_error(
    ecs_world_t *world,
    ecs_entity_t e,
    char *error,
    const char *fallback)
{
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    ecs_os_free(s->error);
    s->error = error ? error : ecs_os_strdup(fallback);
    return s;
}

void flecs_script_report_error(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *name,
    bool failed,
    char *error)
{
    if (!ecs_is_alive(world, e)) {
        ecs_os_free(error);
        return;
    }

    const EcsScript *prev = ecs_get(world, e, EcsScript);
    bool had_error = prev && prev->error;
    char *prev_error = had_error ? ecs_os_strdup(prev->error) : NULL;

    EcsScript *s = flecs_script_set_error(world, e, failed ? error : NULL,
        failed ? "failed to evaluate script" : NULL);
    if (failed) {
        flecs_log_uncaptured(-3, "%s: %s", name ? name : "script", s->error);
    } else {
        ecs_os_free(error);
    }

    if ((prev_error == NULL) != (s->error == NULL) ||
        (prev_error && ecs_os_strcmp(prev_error, s->error)))
    {
        ecs_modified(world, e, EcsScript);
    }

    ecs_os_free(prev_error);
}

static ecs_script_t* flecs_script_update_parse_code(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
{
    const char *name = ecs_get_name(world, e);
    const EcsScript *s = ecs_ensure(world, e, EcsScript);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_eval_desc_t parse_desc = {
        .skip_unknown = s->skip_unknown,
        .ir = s->ir
    };

    ecs_script_t *parsed = ecs_script_parse(
        world, name, code, &parse_desc, &parse_result);
    if (!parsed) {
        s = flecs_script_set_error(
            world, e, parse_result.error, "failed to parse script");
        ecs_log_(-3, NULL, 0, "%s: %s", name ? name : "script", s->error);
    }

    return parsed;
}

static int flecs_script_update_parse(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_t *parsed,
    bool push_undo)
{
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    if (s->template_) {
        char *template_name = ecs_get_path(world, s->template_->props.type);
        flecs_script_set_error(world, e, flecs_asprintf(
            "cannot update scripts for individual templates, "
            "update parent script instead (tried to update '%s')",
                template_name), NULL);
        ecs_err("%s", s->error);
        ecs_os_free(template_name);
        if (parsed) {
            ecs_script_free(parsed);
        }
        return -1;
    }

    if (push_undo && !instance) {
        flecs_script_undo_push(s, code);
    }

    ecs_os_free(s->code);
    s->code = ecs_os_strdup(code);
    ecs_os_free(s->error);
    s->error = NULL;

    ecs_script_ref_index_t *dyn_index = NULL;
    if (s->script) {
        ecs_script_impl_t *prev = flecs_script_impl(s->script);
        if (prev->entity == e) {
            dyn_index = prev->dyn_index;
            prev->dyn_index = NULL;
        }
#ifdef FLECS_SCRIPT_ASYNC
        flecs_script_async_tasks_free(&prev->async_tasks);
#endif
        ecs_script_free(s->script);
    }

    flecs_script_runtime_error_reset(flecs_script_runtime_get(world));
    if (!parsed) {
        parsed = flecs_script_update_parse_code(world, e, code);
    }

    s->script = parsed;
    if (!parsed) {
        flecs_script_ref_index_free(dyn_index);
        if (!instance) {
            flecs_script_ref_observers_clear(world, &s->observers);
            flecs_script_dyn_observers_clear(world, e, 0, &s->dyn_observers);
        }

        return -1;
    }

    ecs_script_impl_t *impl = flecs_script_impl(parsed);
    impl->entity = e;
    if (!impl->dyn_index) {
        impl->dyn_index = dyn_index;
    } else {
        flecs_script_ref_index_free(dyn_index);
    }

    return 0;
}

static void flecs_script_update_observers(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_script_t *parsed)
{
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    ecs_vec_t *script_refs = &flecs_script_impl(s->script)->refs;
    flecs_script_observe_refs(world, e, script_refs, &s->observers);
    ecs_vec_clear(script_refs);
    s = ecs_ensure(world, e, EcsScript);
    flecs_script_update_dyn_observers(world, e, 0,
        &flecs_script_impl(parsed)->run_refs, &s->dyn_observers, UINT64_MAX);
    flecs_script_reads_clear(&flecs_script_impl(parsed)->run_refs);
}

/* Check whether a list of scripts contains a script. */
static bool flecs_script_includes_has(
    const ecs_vec_t *list,
    ecs_entity_t script)
{
    const ecs_entity_t *elems = ecs_vec_first(list);
    int32_t i, count = ecs_vec_count(list);
    for (i = 0; i < count; i ++) {
        if (elems[i] == script) {
            return true;
        }
    }

    return false;
}

/* Find the managed scripts that an include loaded for a script: those its last
 * evaluation included, in the order it included them, then any others. */
static void flecs_script_includes_get(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_vec_t *out)
{
    const EcsScript *s = ecs_get(world, e, EcsScript);
    if (s && s->script) {
        const ecs_vec_t *order = &flecs_script_impl(s->script)->includes;
        const ecs_entity_t *elems = ecs_vec_first(order);
        int32_t i, count = ecs_vec_count(order);
        for (i = 0; i < count; i ++) {
            ecs_entity_t included = elems[i];
            if (ecs_is_alive(world, included) &&
                ecs_has_pair(world, included, EcsScriptIncludedBy, e) &&
                !flecs_script_includes_has(out, included))
            {
                ecs_vec_append_t(NULL, out, ecs_entity_t)[0] = included;
            }
        }
    }

    ecs_iter_t it = ecs_each_id(world, ecs_pair(EcsScriptIncludedBy, e));
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (!flecs_script_includes_has(out, it.entities[i])) {
                ecs_vec_append_t(NULL, out, ecs_entity_t)[0] = it.entities[i];
            }
        }
    }
}

/* Evaluate the scripts that depend on a removed script again, and unload the
 * managed scripts it owned through its includes and that no other script
 * includes, the last included first. */
static void flecs_script_on_remove(
    ecs_iter_t *it)
{
    ecs_world_t *world = it->world;
    if (ecs_get_world(world)->flags & EcsWorldQuit) {
        return;
    }

    ecs_world_t *stage = ecs_get_stage(world, 0);
    EcsScript *scripts = ecs_field(it, EcsScript, 0);
    int32_t i;
    for (i = 0; i < it->count; i ++) {
        if (!scripts[i].script || scripts[i].template_) {
            continue;
        }

        ecs_entity_t e = it->entities[i];
        flecs_script_enqueue_dependents(world, stage, e);

        ecs_script_impl_t *impl = flecs_script_impl(scripts[i].script);
        const ecs_entity_t *includes = ecs_vec_first(&impl->includes);
        int32_t j;
        for (j = ecs_vec_count(&impl->includes) - 1; j >= 0; j --) {
            ecs_entity_t included = includes[j];
            if (!ecs_is_alive(world, included) ||
                !flecs_script_includes_has(&impl->owned_includes, included))
            {
                continue;
            }

            ecs_entity_t other;
            int32_t k = 0;
            while ((other = ecs_get_target(
                world, included, EcsScriptIncludedBy, k ++)))
            {
                if (other != e) {
                    break;
                }
            }

            if (other) {
                ecs_remove_pair(stage, included, EcsScriptIncludedBy, e);
            } else {
                ecs_delete(stage, included);
            }
        }
    }
}

/* Unload the managed scripts that an include loaded for a script when its last
 * evaluation no longer included them, and no other script includes them. The
 * last included is unloaded first, as a script may use what an earlier include
 * of the same script declares. */
static void flecs_script_includes_release(
    ecs_world_t *world,
    ecs_entity_t e,
    const ecs_vec_t *prev,
    const ecs_vec_t *cur)
{
    const ecs_entity_t *prev_elems = ecs_vec_first(prev);
    int32_t i;

    for (i = ecs_vec_count(prev) - 1; i >= 0; i --) {
        ecs_entity_t included = prev_elems[i];
        if (flecs_script_includes_has(cur, included) ||
            !ecs_is_alive(world, included))
        {
            continue;
        }

        ecs_remove_pair(world, included, EcsScriptIncludedBy, e);
        if (!ecs_get_target(world, included, EcsScriptIncludedBy, 0)) {
            ecs_delete(world, included);
        }
    }
}

static int flecs_script_update_impl(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_runtime_t *eval_runtime,
    bool preparse,
    bool push_undo,
    bool reset,
    bool rollback);

static void flecs_script_update_code(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code,
    bool push_undo)
{
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    if (s->template_) {
        return;
    }

    if (push_undo) {
        flecs_script_undo_push(s, code);
    }

    ecs_os_strset(&s->code, code);
    flecs_script_ref_observers_clear(world, &s->observers);
    s = ecs_ensure(world, e, EcsScript);
    flecs_script_dyn_observers_clear(world, e, 0, &s->dyn_observers);
}

/* Evaluate the last code of a script that evaluated without errors again after
 * new code failed, so that the entities of the script get back the values the
 * last good code gave them. The script keeps the code that failed and its
 * error. */
static void flecs_script_update_rollback(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_script_t *good,
    ecs_script_runtime_t *eval_runtime)
{
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    char *failed_code = s->code ? ecs_os_strdup(s->code) : NULL;
    char *failed_error = s->error ? ecs_os_strdup(s->error) : NULL;
    char *good_code = ecs_os_strdup(good->code ? good->code : "");

    flecs_script_update_impl(
        world, e, 0, good_code, eval_runtime, true, false, false, false);
    ecs_os_free(good_code);

    if (!ecs_is_alive(world, e)) {
        ecs_os_free(failed_code);
        ecs_os_free(failed_error);
        return;
    }

    s = ecs_ensure(world, e, EcsScript);
    ecs_os_free(s->code);
    s->code = failed_code;
    ecs_os_free(s->error);
    s->error = failed_error;
}

static void flecs_script_update_error(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    ecs_script_t *parsed,
    ecs_script_t *good,
    bool rollback,
    ecs_script_runtime_t *eval_runtime,
    const char *name,
    char *error)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    EcsScript *s = flecs_script_set_error(
        world, e, error, "failed to evaluate script");

    if (runtime->error_name && runtime->include_depth) {
        ecs_log_(-3, NULL, 0, "%s: %s: %s",
            name ? name : "script", runtime->error_name, s->error);
    } else {
        ecs_log_(-3, NULL, 0, "%s: %s",
            runtime->error_name ? runtime->error_name :
                (name ? name : "script"),
            s->error);
    }

    flecs_script_runtime_error_reset(runtime);

    s->script = good;
    ecs_script_free(parsed);

    if (!good) {
        ecs_delete_with(world, ecs_pair_t(EcsScript, e));
    } else if (rollback) {
        flecs_script_update_rollback(world, e, good, eval_runtime);
        if (!ecs_is_alive(world, e)) {
            return;
        }
    }

    if (!instance) {
        s = ecs_ensure(world, e, EcsScript);
        flecs_script_update_resolve_observers(world, e,
            flecs_script_impl(parsed), &s->observers);
        s = ecs_ensure(world, e, EcsScript);
        flecs_script_dyn_observers_clear(world, e, 0, &s->dyn_observers);
    }
}

static int flecs_script_update_impl(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_runtime_t *eval_runtime,
    bool preparse,
    bool push_undo,
    bool reset,
    bool rollback)
{
    ecs_assert(world != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(code != NULL, ECS_INTERNAL_ERROR, NULL);

    int result = 0;
    bool is_defer = ecs_is_stage(world) || ecs_stage_is_readonly(world);
    ecs_suspend_readonly_state_t srs;
    ecs_world_t *real_world = NULL;
    if (is_defer) {
        real_world = flecs_suspend_readonly(world, &srs);
        ecs_assert(real_world != NULL, ECS_INTERNAL_ERROR, NULL);
        world = real_world;
    }

    ecs_vec_t prev_includes;
    ecs_vec_init_t(NULL, &prev_includes, ecs_entity_t, 0);
    if (!instance) {
        flecs_script_includes_get(world, e, &prev_includes);
        flecs_script_reconcile_cycle_push(world);
    }

    ecs_script_t *preparsed = NULL;
    if (preparse || !instance) {
        preparsed = flecs_script_update_parse_code(world, e, code);
        if (!preparsed) {
            if (!preparse) {
                flecs_script_update_code(world, e, code, push_undo);
            }

            result = -1;
            goto done;
        }
    }

    ecs_script_impl_t *prev_impl = NULL;
    ecs_script_t *good = NULL;
    if (!instance) {
        const EcsScript *cur = ecs_get(world, e, EcsScript);
        if (cur && cur->script && !cur->template_) {
            ecs_script_impl_t *cur_impl = flecs_script_impl(cur->script);
            if (cur_impl->entity == e && cur_impl->compiled &&
                !cur_impl->evaluating)
            {
                prev_impl = cur_impl;
                prev_impl->refcount += 2;
                good = &prev_impl->pub;
            }
        }
    }

    const char *name = ecs_get_name(world, e);
    if (flecs_script_update_parse(
        world, e, instance, code, preparsed, push_undo))
    {
        if (prev_impl) {
            ecs_script_free(&prev_impl->pub);
            ecs_script_free(good);
        }
        result = -1;
        goto done;
    }

    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    if (!instance) {
        runtime->update_depth ++;
        ecs_vec_append_t(runtime->allocator, &runtime->updating,
            ecs_entity_t)[0] = e;
        if (!reset) {
            flecs_script_mut_vars_save(world, e);
        }
    }

    ecs_script_reconcile_t *plan = NULL;
    if (prev_impl) {
        const EcsScript *cur = ecs_get(world, e, EcsScript);
        plan = flecs_script_reconcile_begin(world, e, prev_impl,
            flecs_script_impl(cur->script), reset);
    } else {
        ecs_script_clear(world, e, instance);
    }

    if (!ecs_is_alive(world, e)) {
        if (plan) {
            flecs_script_reconcile_end(plan, false);
        }

        result = -1;
        goto done_deleted;
    }

#ifdef FLECS_DEBUG
    if (!plan) {
        ecs_iter_t it = ecs_each_pair_t(world, EcsScript, e);
        ecs_assert(!ecs_iter_is_true(&it), ECS_INTERNAL_ERROR, NULL);
    }
#endif

    EcsScript *s = ecs_ensure(world, e, EcsScript);

    ecs_script_t *parsed = s->script;
    ecs_script_impl_t *parsed_impl = flecs_script_impl(parsed);
    parsed_impl->evaluating = true;
    parsed_impl->eval_chain = 0;
    parsed_impl->refcount ++;

    ecs_script_eval_result_t eval_result = {0};
    ecs_script_eval_desc_t eval_desc = { .runtime = eval_runtime, .ir = s->ir };
    ecs_id_t tag = flecs_script_tag(e, instance);
    int32_t missing_start = flecs_script_missing_component_push(world);
    int eval_result_code = flecs_script_eval(
        parsed, &eval_desc, tag, 0, &eval_result);
    bool committed = false;
    if (!eval_result_code) {
        if (plan) {
            flecs_script_reconcile_commit(plan);
        }

        committed = true;
        eval_result_code = flecs_script_eval(
            parsed, &eval_desc, tag, UINT64_MAX, &eval_result);
    }

    flecs_script_missing_component_pop(world, parsed_impl, missing_start,
        eval_result_code != 0 && !instance);

    if (plan) {
        flecs_script_reconcile_end(plan, eval_result_code == 0);
    }

    if (!ecs_is_alive(world, e)) {
        parsed_impl->evaluating = false;
        flecs_script_runtime_error_reset(flecs_script_runtime_get(world));
        ecs_os_free(eval_result.error);
        result = -1;
        goto done_free;
    }

    if (!instance) {
        if (!eval_result_code || !good) {
            flecs_script_includes_release(
                world, e, &prev_includes, &parsed_impl->includes);
        } else if (!committed) {
            flecs_script_includes_release(
                world, e, &parsed_impl->includes, &prev_includes);
        }
    }

    if (eval_result_code) {
        bool rolled_back = good && committed && rollback;
        flecs_script_update_error(world, e, instance, parsed, good,
            rolled_back, eval_runtime, name, eval_result.error);
        good = NULL;
        if (!instance && committed && !rolled_back) {
            flecs_script_update_dependents(world, e);
        }
        result = -1;
    } else {
        parsed_impl->evaluating = false;
        if (!instance) {
            flecs_script_pending_resolve_remove(world, e);
            flecs_script_update_observers(world, e, parsed);
            flecs_script_update_dependents(world, e);
        }
    }

done_free:
    ecs_script_free(parsed);

done_deleted:
    if (good) {
        ecs_script_free(good);
    }

    if (!instance) {
        flecs_script_mut_vars_release(world, e);
    }

    if (!instance) {
        ecs_vec_remove_last(&runtime->updating);
    }

    if (!instance && !--runtime->update_depth && !runtime->include_depth) {
        flecs_script_run_pending_resolves(world);
    }

done:
    if (!instance && ecs_is_alive(world, e) && ecs_has(world, e, EcsScript)) {
        ecs_modified(world, e, EcsScript);
    }

    if (!instance && !world->flush_depth && !ecs_vec_count(
        &flecs_script_runtime_get(world)->updating))
    {
        flecs_script_flush_pending(world);
    }

    ecs_vec_fini_t(NULL, &prev_includes, ecs_entity_t);
    if (!instance) {
        flecs_script_reconcile_cycle_pop(world);
    }

    if (is_defer) {
        flecs_resume_readonly(real_world, &srs);
    }

    return result;
}

int flecs_script_update(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_runtime_t *eval_runtime)
{
    return flecs_script_update_impl(
        world, e, instance, code, eval_runtime, false, true, false, true);
}

int ecs_script_update(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code)
{
    return flecs_script_update(world, e, instance, code, NULL);
}

static int flecs_script_reload(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code,
    bool reset)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(e != 0, ECS_INVALID_PARAMETER, NULL);

    char *file_code = NULL;
    const EcsScript *s = ecs_get(world, e, EcsScript);
    if (!s) {
        ecs_err("entity is not a script, cannot reload");
        goto error;
    }

    if (!code) {
        if (!s->filename) {
            ecs_err("script was not loaded from a file, cannot reload");
            goto error;
        }

        file_code = flecs_load_from_file(s->filename);
        if (!file_code) {
            goto error;
        }

        ecs_os_strset(&ecs_ensure(world, e, EcsScript)->saved_code, file_code);
        code = file_code;
    }

    int result = flecs_script_update_impl(
        world, e, 0, code, NULL, true, true, reset, true);
    ecs_os_free(file_code);
    return result;
error:
    return -1;
}

int ecs_script_reload(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
{
    return flecs_script_reload(world, e, code, false);
}

int ecs_script_reset(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
{
    return flecs_script_reload(world, e, code, true);
}

int ecs_script_undo(
    ecs_world_t *world,
    ecs_entity_t e)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(e != 0, ECS_INVALID_PARAMETER, NULL);

    EcsScript *s = ecs_get_mut(world, e, EcsScript);
    if (!s) {
        ecs_err("entity is not a script, cannot undo");
        goto error;
    }

    if (!ecs_vec_count(&s->undo)) {
        ecs_err("undo history of script is empty");
        goto error;
    }

    char *code = ecs_vec_last_t(&s->undo, char*)[0];
    ecs_vec_remove_last(&s->undo);

    int result = flecs_script_update_impl(
        world, e, 0, code, NULL, false, false, false, true);
    s = ecs_get_mut(world, e, EcsScript);
    if (s && s->code && ecs_os_strcmp(s->code, code)) {
        ecs_vec_append_t(NULL, &s->undo, char*)[0] = code;
    } else {
        ecs_os_free(code);
    }

    return result;
error:
    return -1;
}

ecs_entity_t ecs_script_init(
    ecs_world_t *world,
    const ecs_script_desc_t *desc)
{
    ecs_check(world != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_check(desc != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_entity_t e = desc->entity;
    if (!e) {
        if (desc->filename) {
            e = ecs_new_from_path_w_sep(world, 0, desc->filename, "/", "/");
        } else {
            e = ecs_new(world);
        }
    }

    if (desc->skip_unknown || desc->ir) {
        EcsScript *comp = ecs_ensure(world, e, EcsScript);
        comp->skip_unknown = desc->skip_unknown;
        comp->ir = desc->ir;
    }

    const char *script = desc->code;
    if (!script && desc->filename) {
        script = flecs_load_from_file(desc->filename);
        if (!script) {
            if (!desc->entity) {
                ecs_delete(world, e);
            }

            return 0;
        }

        EcsScript *comp = ecs_ensure(world, e, EcsScript);
        ecs_os_strset(&comp->filename, desc->filename);
        ecs_os_strset(&comp->saved_code, script);
    } else if (script) {
        EcsScript *comp = ecs_ensure(world, e, EcsScript);
        if (!comp->saved_code) {
            comp->saved_code = ecs_os_strdup(script);
        }
    }

    ecs_script_update(world, e, 0, script);

    if (script != desc->code) {
        /* Safe cast, only happens when script is loaded from file */
        ecs_os_free(ECS_CONST_CAST(char*, script));
    }

    return e;
error:
    return 0;
}

static int EcsScript_serialize(
    const ecs_serializer_t *ser, 
    const void *ptr) 
{
    const EcsScript *data = ptr;
    ser->member(ser, "filename");
    ser->value(ser, ecs_id(ecs_string_t), &data->filename);
    ser->member(ser, "code");
    ser->value(ser, ecs_id(ecs_string_t), &data->code);
    ser->member(ser, "error");
    ser->value(ser, ecs_id(ecs_string_t), &data->error);

    if (data->script) {
        char *ast = ecs_script_ast_to_str(data->script, true);
        ser->member(ser, "ast");
        ser->value(ser, ecs_id(ecs_string_t), &ast);
        ecs_os_free(ast);
    } else {
        char *nullString = NULL;
        ser->member(ser, "ast");
        ser->value(ser, ecs_id(ecs_string_t), &nullString);
    }

    return 0;
}

void FlecsScriptImport(
    ecs_world_t *world)
{
    ecs_assert(FLECS_SCRIPT_VECTOR_FUNCTION_COUNT == EcsPrimitiveKindLast,
        ECS_INTERNAL_ERROR, NULL);

    ECS_MODULE(world, FlecsScript);
    ECS_IMPORT(world, FlecsMeta);

    ecs_set_name_prefix(world, "Ecs");
    ECS_COMPONENT_DEFINE(world, EcsScript);
    ECS_COMPONENT_DEFINE(world, EcsScriptVisitor);
    ECS_TAG_DEFINE(world, EcsScriptVectorType);
    ECS_TAG_DEFINE(world, EcsScriptIncludedBy);
    ECS_TAG_DEFINE(world, EcsScriptReconcileDelete);
    ecs_add_id(world, EcsScriptIncludedBy, EcsPairIsTag);
    ecs_add_pair(world, ecs_id(EcsScriptVisitor), EcsOnInstantiate,
        EcsDontInherit);

    ecs_set(world, ecs_id(EcsStruct), EcsScriptVisitor, {
        .visit = flecs_script_struct_visit
    });

    ecs_set(world, ecs_id(EcsEnum), EcsScriptVisitor, {
        .visit = flecs_script_enum_visit
    });

    ecs_set(world, ecs_id(EcsBitmask), EcsScriptVisitor, {
        .visit = flecs_script_bitmask_visit
    });

    ecs_set(world, ecs_id(EcsVector), EcsScriptVisitor, {
        .visit = flecs_script_vector_visit
    });

    ecs_set(world, ecs_id(EcsArray), EcsScriptVisitor, {
        .visit = flecs_script_array_visit
    });

    ecs_set(world, ecs_id(EcsMap), EcsScriptVisitor, {
        .visit = flecs_script_map_visit
    });

    ecs_set(world, ecs_id(EcsValue), EcsScriptVisitor, {
        .visit = flecs_script_value_type_visit
    });

    ecs_set(world, ecs_id(EcsPrimitive), EcsScriptVisitor, {
        .visit = flecs_script_primitive_visit
    });

    ecs_set_hooks(world, EcsScript, {
        .ctor = flecs_default_ctor,
        .move = ecs_move(EcsScript),
        .dtor = ecs_dtor(EcsScript),
        .on_remove = flecs_script_on_remove,
        .flags = ECS_TYPE_HOOK_COPY_ILLEGAL
    });

    ECS_COMPONENT(world, ecs_script_t);

    ecs_entity_t opaque_view = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "ecs_script_view_t" }),
        .members = {
            { .name = "filename", .type = ecs_id(ecs_string_t) },
            { .name = "code", .type = ecs_id(ecs_string_t) },
            { .name = "error", .type = ecs_id(ecs_string_t) },
            { .name = "ast", .type = ecs_id(ecs_string_t) }
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(EcsScript),
        .type.as_type = opaque_view,
        .type.serialize = EcsScript_serialize
    });

    ecs_add_id(world, ecs_id(EcsScript), EcsPairIsTag);
    ecs_add_pair(world, ecs_id(EcsScript), EcsOnInstantiate, EcsDontInherit);
    ecs_add_pair(world, ecs_id(EcsScript), EcsOnDeleteTarget, EcsDelete);

    flecs_script_refs_import(world);
    flecs_script_template_import(world);
    flecs_script_query_import(world);
    flecs_function_import(world);
#ifdef FLECS_SCRIPT_ASYNC
    flecs_script_async_import(world);
#endif
}

#endif
