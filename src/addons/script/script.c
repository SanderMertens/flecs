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

    if (ptr->last_good) {
        ecs_script_free(ptr->last_good);
    }
    ecs_vec_fini_t(NULL, &ptr->includes, ecs_entity_t);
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
    ecs_world_t *world,
    ecs_allocator_t *allocator)
{
    ecs_script_impl_t *result = ecs_os_calloc_t(ecs_script_impl_t);
    result->allocator = allocator;
    if (!allocator) {
        result->allocator = &result->own_allocator;
        flecs_allocator_init(result->allocator);
    }

    ecs_parser_t parser = { .script = result };
    result->root = flecs_script_scope_new(&parser);
    result->pub.world = world;
    result->refcount = 1;
    ecs_vec_init_t(NULL, &result->async_tasks, void*, 0);
    ecs_vec_init_t(NULL, &result->refs, ecs_script_ref_t, 0);
    ecs_vec_init_t(NULL, &result->run_refs, ecs_script_ref_t, 0);
    flecs_script_state_init(&result->state);
    ecs_vec_init_t(NULL, &result->regions, ecs_script_region_t, 0);
    ecs_vec_init_t(NULL, &result->dep_words, flecs_script_dep_word_t, 0);
    ecs_vec_init_t(NULL, &result->unresolved_refs,
        ecs_script_unresolved_ref_t, 0);
    ecs_vec_init_t(NULL, &result->unresolved_component_refs,
        ecs_script_unresolved_component_ref_t, 0);
    ecs_vec_init_t(NULL, &result->failed_includes, ecs_entity_t, 0);
    ecs_vec_init_t(NULL, &result->includes, ecs_entity_t, 0);
    ecs_vec_init_t(NULL, &result->dependencies, ecs_entity_t, 0);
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

    const char *file = impl->pub.name ? impl->pub.name : "script";
    ecs_script_unresolved_ref_t *refs = ecs_vec_first(&impl->unresolved_refs);
    for (i = 0; i < ecs_vec_count(&impl->unresolved_refs); i ++) {
        if (refs[i].name == name && refs[i].line) {
            flecs_log_uncaptured(-2, "%s: %d: %s '%s'",
                file, refs[i].line, msg, name);
            return;
        }
    }
    flecs_log_uncaptured(-2, "%s: %s '%s'", file, msg, name);
}

void flecs_script_line_index_init(
    ecs_script_impl_t *impl)
{
    const char *code = impl->pub.code;
    if (!code || impl->line_index_code == code) {
        return;
    }

    if (impl->line_index_code) {
        ecs_vec_fini_t(NULL, &impl->line_index, int32_t);
    }

    ecs_vec_init_t(NULL, &impl->line_index, int32_t, 0);
    ecs_vec_append_t(NULL, &impl->line_index, int32_t)[0] = 0;

    const char *ptr;
    for (ptr = code; ptr[0]; ptr ++) {
        if (ptr[0] == '\n') {
            ecs_vec_append_t(NULL, &impl->line_index, int32_t)[0] =
                flecs_ito(int32_t, (ptr + 1) - code);
        }
    }

    impl->line_index_code = code;
    impl->line_index_len = flecs_ito(int32_t, ptr - code);
}

void flecs_script_pos_to_line_col(
    ecs_script_impl_t *impl,
    const char *pos,
    int32_t *line,
    int32_t *column)
{
    const char *code = impl->pub.code;
    line[0] = 0;
    column[0] = 0;

    if (!code || !pos || pos < code) {
        return;
    }

    flecs_script_line_index_init(impl);

    int32_t offset = flecs_ito(int32_t, pos - code);
    if (offset > impl->line_index_len) {
        return;
    }

    const int32_t *starts = ecs_vec_first(&impl->line_index);
    int32_t low = 0, high = ecs_vec_count(&impl->line_index) - 1;

    while (low < high) {
        int32_t mid = low + ((high - low + 1) / 2);
        if (starts[mid] <= offset) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }

    line[0] = low + 1;
    column[0] = (offset - starts[low]) + 1;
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
    flecs_script_pos_to_line_col(impl, pos, &ref->line, &ref->column);
    ref->offset = ref->line ? (int32_t)(pos - impl->pub.code) : -1;
}

void ecs_script_clear(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance)
{
    ecs_check(!instance || ecs_is_alive(world, instance),
        ECS_INVALID_PARAMETER, "script instance is not alive");
    if (!instance) {
        flecs_delete_with(world, ecs_pair_t(EcsScript, script), true);
    } else {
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
error:
    return;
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
    char *script = flecs_load_from_file(filename, NULL);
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
#ifdef FLECS_SCRIPT_EDIT
        flecs_script_edit_cache_fini(impl);
#endif
        if (impl->line_index_code) {
            ecs_vec_fini_t(NULL, &impl->line_index, int32_t);
        }
        flecs_script_visit_free(script);
        flecs_expr_visit_free(script, impl->expr);
        ecs_vec_fini_t(NULL, &impl->refs, ecs_script_ref_t);
        ecs_vec_fini_t(NULL, &impl->run_refs, ecs_script_ref_t);
        flecs_script_state_fini(&impl->state);
        ecs_vec_fini_t(NULL, &impl->regions, ecs_script_region_t);
        ecs_vec_fini_t(NULL, &impl->dep_words, flecs_script_dep_word_t);
        ecs_vec_fini_t(NULL, &impl->unresolved_refs,
            ecs_script_unresolved_ref_t);
        ecs_vec_fini_t(NULL, &impl->unresolved_component_refs,
            ecs_script_unresolved_component_ref_t);
        ecs_vec_fini_t(NULL, &impl->failed_includes, ecs_entity_t);
        ecs_vec_fini_t(NULL, &impl->includes, ecs_entity_t);
        ecs_vec_fini_t(NULL, &impl->dependencies, ecs_entity_t);
        {
            char **warned = ecs_vec_first(&impl->skip_unknown_warned);
            int32_t wi, wcount = ecs_vec_count(&impl->skip_unknown_warned);
            for (wi = 0; wi < wcount; wi ++) {
                ecs_os_free(warned[wi]);
            }

            ecs_vec_fini_t(NULL, &impl->skip_unknown_warned, char*);
        }
        ecs_os_free(impl->token_buffer);
        if (impl->allocator == &impl->own_allocator) {
            flecs_allocator_fini(impl->allocator);
        }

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
    if (!ecs_is_alive(world, e) ||
        (!failed && !ecs_get(world, e, EcsScript)->error))
    {
        ecs_os_free(error);
        return;
    }

    EcsScript *s = flecs_script_set_error(world, e, failed ? error : NULL,
        failed ? "failed to evaluate script" : NULL);
    if (failed) {
        flecs_log_uncaptured(-3, "%s: %s", name ? name : "script", s->error);
    } else {
        ecs_os_free(error);
    }

    ecs_modified(world, e, EcsScript);
}

static ecs_script_t* flecs_script_update_parse_code(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
{
    const char *name = ecs_get_name(world, e);
    const EcsScript *s = ecs_get(world, e, EcsScript);
    ecs_assert(s != NULL, ECS_INTERNAL_ERROR, NULL);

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

static void flecs_script_update_error(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    ecs_script_t *parsed,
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
    if (!instance) {
        flecs_script_update_resolve_observers(world, e,
            flecs_script_impl(parsed), &s->observers);
    }
}

static void flecs_script_update_observers(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_script_t *parsed)
{
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    ecs_vec_t *script_refs = &flecs_script_impl(s->script)->refs;
    flecs_script_update_ref_observers(world, e, 0, script_refs, &s->observers);
    ecs_vec_clear(script_refs);
    s = ecs_ensure(world, e, EcsScript);
    flecs_script_update_dyn_observers(world, e, 0,
        &flecs_script_impl(parsed)->run_refs, &s->dyn_observers, UINT64_MAX);
    ecs_vec_clear(&flecs_script_impl(parsed)->run_refs);
}

static void flecs_script_release(
    ecs_world_t *world,
    ecs_vec_t *includes)
{
    ecs_entity_t *ids = ecs_vec_first(includes);
    for (int32_t i = ecs_vec_count(includes) - 1; i >= 0; i --) {
        EcsScript *s = ecs_is_alive(world, ids[i])
            ? ecs_get_mut(world, ids[i], EcsScript) : NULL;
        if (s && !--s->include_count && s->included) {
            ecs_delete(world, ids[i]);
        }
    }
    ecs_vec_fini_t(NULL, includes, ecs_entity_t);
    *includes = (ecs_vec_t){0};
}

void flecs_script_dependency(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t e)
{
    ecs_script_impl_t *impl = v->base.script;
    if (!impl->entity || !impl->evaluating || !ecs_is_alive(v->world, e)) {
        return;
    }

    ecs_entity_t owner = ecs_get_target(v->world, e, ecs_id(EcsScript), 0);
    if (!owner || owner == impl->entity) {
        return;
    }
    ecs_entity_t *deps = ecs_vec_first(&impl->dependencies);
    for (int32_t i = 0; i < ecs_vec_count(&impl->dependencies); i ++) {
        if (deps[i] == owner) {
            return;
        }
    }
    ecs_vec_append_t(NULL, &impl->dependencies, ecs_entity_t)[0] = owner;
}

typedef enum flecs_script_update_state_t {
    ScriptUpdatePending, ScriptUpdateReady, ScriptUpdateVisited
} flecs_script_update_state_t;

static void flecs_script_collect_dependents(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_map_t *updates,
    ecs_vec_t *order,
    bool ready)
{
    ecs_iter_t it = ecs_each(world, EcsScript);
    while (ecs_each_next(&it)) {
        EcsScript *scripts = ecs_field(&it, EcsScript, 0);
        for (int32_t i = 0; i < it.count; i ++) {
            EcsScript *s = &scripts[i];
            if (s->template_ || !s->script) {
                continue;
            }
            ecs_script_impl_t *impl = flecs_script_impl(s->script);
            ecs_entity_t *deps = ecs_vec_first(&impl->dependencies);
            for (int32_t j = 0; j < ecs_vec_count(&impl->dependencies); j ++) {
                if (deps[j] != script) {
                    continue;
                }

                ecs_entity_t e = it.entities[i];
                if (updates) {
                    ecs_map_val_t *state = ecs_map_get(updates, e);
                    if (state) {
                        if (ready && *state == ScriptUpdatePending) {
                            *state = ScriptUpdateReady;
                        }
                        break;
                    }
                    ecs_map_insert(updates, e,
                        ready ? ScriptUpdateReady : ScriptUpdatePending);
                    flecs_script_collect_dependents(world, e, updates, order, false);
                }
                ecs_vec_append_t(NULL, order, ecs_entity_t)[0] = e;
                break;
            }
        }
    }
}

static void flecs_script_dependents(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script)
{
    ecs_vec_t order;
    ecs_vec_init_t(NULL, &order, ecs_entity_t, 0);
    ecs_map_t *updates = stage ? NULL : flecs_script_runtime_get(world)->updates;
    flecs_script_collect_dependents(world, script, updates, &order, true);
    ecs_entity_t *ids = ecs_vec_first(&order);
    for (int32_t i = ecs_vec_count(&order) - 1; i >= 0; i --) {
        if (stage) {
            flecs_script_ref_enqueue(world, stage, ids[i], 0, 0, false);
        } else if (*ecs_map_get(updates, ids[i]) == ScriptUpdateReady &&
            ecs_is_alive(world, ids[i]))
        {
            flecs_script_resolve_run(world, ids[i]);
        }
    }
    ecs_vec_fini_t(NULL, &order, ecs_entity_t);
}

static void flecs_script_on_remove(
    ecs_iter_t *it)
{
    if (ecs_is_fini(it->world)) {
        return;
    }
    EcsScript *scripts = ecs_field(it, EcsScript, 0);
    for (int32_t i = 0; i < it->count; i ++) {
        if (scripts[i].template_) {
            continue;
        }
        flecs_script_release(it->stage, &scripts[i].includes);
        flecs_script_dependents(it->world, it->stage, it->entities[i]);
    }
}

typedef enum flecs_script_update_kind_t {
    ScriptUpdate, ScriptReload, ScriptReset, ScriptEdit, ScriptUndo
} flecs_script_update_kind_t;

static int flecs_script_update_impl(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_runtime_t *eval_runtime,
    flecs_script_update_kind_t kind)
{
    bool is_defer = ecs_is_stage(world) || ecs_stage_is_readonly(world);
    ecs_suspend_readonly_state_t srs;
    if (is_defer) {
        world = flecs_suspend_readonly(world, &srs);
    }

    int result = -1;
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    if (s->template_) {
        ecs_err("cannot update scripts for individual templates, "
            "update parent script instead (tried to update '%s')",
            flecs_errstr(ecs_get_path(world, e)));
        goto done;
    }
    ecs_map_val_t *state = rt->updates ? ecs_map_get(rt->updates, e) : NULL;
    if (eval_runtime && state && *state == ScriptUpdateVisited) {
        result = 0;
        goto done;
    }

    char *prev_error = s->error;
    s->error = NULL;
    flecs_script_runtime_error_reset(rt);
    ecs_script_t *parsed = flecs_script_update_parse_code(world, e, code);
    char *text = ecs_os_strdup(code);
    ecs_script_t *old = s->script ? s->script : s->last_good;
    s->last_good = NULL;
    s->script = old;
    if (parsed) {
        ecs_map_t updates;
        bool outer = !rt->updates;
        if (outer) {
            ecs_map_init(&updates, NULL);
            rt->updates = &updates;
        }
        ecs_map_ensure(rt->updates, e)[0] = ScriptUpdateVisited;
        rt->update_depth ++;
        s->script = parsed;
        ecs_script_impl_t *impl = flecs_script_impl(parsed);
        impl->entity = e;
        impl->evaluating = true;
        impl->refcount ++;
        ecs_script_eval_result_t eval_result = {0};
        ecs_script_eval_desc_t desc = {.runtime = eval_runtime, .ir = s->ir};
        if (instance) {
            ecs_script_clear(world, e, instance);
        } else if (old) {
            flecs_script_diff_begin(impl, flecs_script_impl(old),
                kind == ScriptReset);
        }
        int32_t start = flecs_script_missing_component_push(world);
        result = flecs_script_eval(parsed, &desc, flecs_script_tag(e, instance),
            UINT64_MAX, &eval_result);
        flecs_script_missing_component_pop(world, impl, start,
            result != 0 && !instance);
#ifdef FLECS_SCRIPT_ASYNC
        if (old && (!result || !ecs_is_alive(world, e))) {
            /* Free tasks before the outputs they may use are deleted */
            flecs_script_async_tasks_free(&flecs_script_impl(old)->async_tasks);
        }
#endif
        if (!result && !instance && ecs_is_alive(world, e)) {
            /* Release old observers before the diff deletes what they watch */
            flecs_script_update_observers(world, e, parsed);
        }
        if (impl->diff) {
            bool success = !result && ecs_is_alive(world, e);
            flecs_script_diff_end(impl, success);
            old = success ? NULL : old;
        } else if (result && ecs_is_alive(world, e)) {
            ecs_script_clear(world, e, instance);
        }

        if (ecs_is_alive(world, e)) {
            s = ecs_get_mut(world, e, EcsScript);
            if (!old || !result) {
                ecs_vec_t includes = s->includes;
                s->includes = impl->includes;
                impl->includes = (ecs_vec_t){0};
                flecs_script_release(world, &includes);
            } else {
                flecs_script_release(world, &impl->includes);
            }
            if (result) {
                flecs_script_update_error(world, e, instance, parsed,
                    parsed->name, eval_result.error);
                s = ecs_get_mut(world, e, EcsScript);
                s->script = old;
                old = NULL;
                ecs_script_free(parsed);
            } else if (!instance) {
                flecs_script_pending_resolve_remove(world, e);
            }
        } else {
            ecs_os_free(eval_result.error);
            result = -1;
        }
        if (old) {
            ecs_script_free(old);
        }

        impl->evaluating = false;
        ecs_script_free(parsed);
        if (!result && !instance && !rt->include_depth) {
            flecs_script_dependents(world, NULL, e);
        }
        if (outer) {
            rt->updates = NULL;
            ecs_map_fini(&updates);
        }
        rt->update_depth --;
    } else if (kind == ScriptReload) {
        s->last_good = old;
        s->script = NULL;
    }

    if (!ecs_is_alive(world, e)) {
        ecs_os_free(prev_error);
        ecs_os_free(text);
        result = -1;
    } else {
        s = ecs_get_mut(world, e, EcsScript);
        if (result && (kind == ScriptEdit || kind == ScriptReset)) {
            ecs_os_free(text);
            ecs_os_free(s->error);
            s->error = prev_error;
        } else {
            ecs_os_free(prev_error);
            if (kind != ScriptUndo && !instance) {
                flecs_script_undo_push(s, text);
            }
            ecs_os_free(s->code);
            s->code = text;
            ecs_modified(world, e, EcsScript);
        }
    }
    if (!rt->update_depth) {
        flecs_script_flush_pending(world);
    }
done:
    if (is_defer) {
        flecs_resume_readonly(world, &srs);
    }
    return result;
}

int ecs_script_reset(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
{
    const EcsScript *s = ecs_get(world, e, EcsScript);
    if (!s || (!code && !s->code)) {
        return -1;
    }
    return flecs_script_update_impl(world, e, 0, code ? code : s->code,
        NULL, ScriptReset);
}

int flecs_script_try_update(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
{
    return flecs_script_update_impl(world, e, 0, code, NULL, ScriptEdit);
}

int flecs_script_update(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_runtime_t *eval_runtime)
{
    return flecs_script_update_impl(
        world, e, instance, code, eval_runtime, ScriptUpdate);
}

int ecs_script_update(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code)
{
    ecs_check(!instance || ecs_is_alive(world, instance),
        ECS_INVALID_PARAMETER, "script instance is not alive");
    ecs_check(code != NULL, ECS_INVALID_PARAMETER, "script has no code");
    return flecs_script_update(world, e, instance, code, NULL);
error:
    return -1;
}

int ecs_script_reload(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *code)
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

        file_code = flecs_load_from_file(s->filename, NULL);
        if (!file_code) {
            goto error;
        }

        ecs_os_strset(&ecs_ensure(world, e, EcsScript)->saved_code, file_code);
        code = file_code;
    }

    int result = flecs_script_update_impl(world, e, 0, code, NULL, ScriptReload);
    ecs_os_free(file_code);
    return result;
error:
    return -1;
}

int ecs_script_save(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(script != 0, ECS_INVALID_PARAMETER, NULL);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    if (!s) {
        char *path = ecs_get_path(world, script);
        ecs_err("entity '%s' is not a script", path);
        ecs_os_free(path);
        return -1;
    }

    if (!s->filename) {
        return 0;
    }

    const char *code = s->code ? s->code : "";
    if (flecs_save_to_file(s->filename, code, ecs_os_strlen(code))) {
        return -1;
    }

    EcsScript *ms = ecs_get_mut(world, script, EcsScript);
    ecs_os_strset(&ms->saved_code, code);
    ecs_modified(world, script, EcsScript);
    return 0;
error:
    return -1;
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
        world, e, 0, code, NULL, ScriptUndo);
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
    ecs_check(desc->code || desc->filename, ECS_INVALID_PARAMETER,
        "script has no code or filename");

    ecs_entity_t e = desc->entity;
    if (e) {
        /* Entities created by the script get the (Script, e) pair */
        char *err = flecs_validate_id(world, ecs_pair_t(EcsScript, e));
        if (err) {
            ecs_err("cannot use '%s' as script entity: %s",
                flecs_errstr(ecs_get_path(world, e)), err);
            ecs_os_free(err);
            return 0;
        }
    } else {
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
        script = flecs_load_from_file(desc->filename, NULL);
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
    ecs_assert(FLECS_SCRIPT_VECTOR_FUNCTION_COUNT == EcsPrimitiveKindLast + 1,
        ECS_INTERNAL_ERROR, NULL);

    ECS_MODULE(world, FlecsScript);
    ECS_IMPORT(world, FlecsMeta);

    ecs_set_name_prefix(world, "Ecs");
    ECS_COMPONENT_DEFINE(world, EcsScript);
    ECS_COMPONENT_DEFINE(world, EcsScriptVisitor);
    ecs_set_hooks(world, EcsScriptVisitor, {
        .ctor = flecs_default_ctor
    });
    ECS_TAG_DEFINE(world, EcsScriptVectorType);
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
    ecs_add_pair(world, ecs_id(EcsScript), EcsOnDeleteTarget, EcsDelete);
    ecs_add_pair(world, ecs_id(EcsScript), EcsOnInstantiate, EcsDontInherit);

    ecs_observer(world, {
        .query.terms = {{.id = ecs_id(EcsScript)}},
        .events = {EcsOnRemove},
        .callback = flecs_script_on_remove
    });
    flecs_script_template_import(world);
    flecs_script_query_import(world);
    flecs_function_import(world);
#ifdef FLECS_SCRIPT_ASYNC
    flecs_script_async_import(world);
#endif
}

#endif
