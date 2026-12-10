/**
 * @file addons/script/reactivity/refs.c
 * @brief Script component reference tracking.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"

static ECS_TAG_DECLARE(EcsScriptUpdateEvent);

static bool flecs_script_ref_matches(
    const ecs_script_ref_t *first,
    const ecs_script_ref_t *second)
{
    return first->entity == second->entity &&
        first->component == second->component &&
        first->is_has == second->is_has &&
        first->is_child == second->is_child &&
        first->is_query == second->is_query &&
        ((!first->name && !second->name) ||
         (first->name && second->name &&
            !ecs_os_strcmp(first->name, second->name)));
}

static ecs_script_ref_t* flecs_script_ref_add(
    ecs_vec_t *refs,
    const ecs_script_ref_t *value,
    bool match_input)
{
    ecs_script_ref_t *array = ecs_vec_first(refs);
    int32_t i, count = ecs_vec_count(refs);
    for (i = 0; i < count; i ++) {
        if (flecs_script_ref_matches(&array[i], value) &&
            (!match_input || array[i].input == value->input))
        {
            return &array[i];
        }
    }

    ecs_script_ref_t *ref = ecs_vec_append_t(NULL, refs, ecs_script_ref_t);
    *ref = *value;
    ref->observer = 0;
    return ref;
}

void flecs_script_reads_init(
    ecs_script_reads_t *reads)
{
    ecs_vec_init_t(NULL, &reads->refs, ecs_script_ref_t, 0);
    ecs_map_init(&reads->index, NULL);
}

static void flecs_script_reads_free_names(
    ecs_script_reads_t *reads)
{
    ecs_script_ref_t *refs = ecs_vec_first(&reads->refs);
    int32_t i, count = ecs_vec_count(&reads->refs);
    for (i = 0; i < count; i ++) {
        if (refs[i].is_query) {
            ecs_os_free(ECS_CONST_CAST(char*, refs[i].name));
        }
    }
}

void flecs_script_reads_fini(
    ecs_script_reads_t *reads)
{
    flecs_script_reads_free_names(reads);
    ecs_vec_fini_t(NULL, &reads->refs, ecs_script_ref_t);
    ecs_map_fini(&reads->index);
}

void flecs_script_reads_clear(
    ecs_script_reads_t *reads)
{
    flecs_script_reads_free_names(reads);
    ecs_vec_clear(&reads->refs);
    ecs_map_clear(&reads->index);
}

static void flecs_script_reads_add(
    ecs_script_reads_t *reads,
    const ecs_script_ref_t *value)
{
    uint64_t key[4] = {
        value->entity, value->component, value->input,
        (uint64_t)value->is_has | ((uint64_t)value->is_child << 1) |
            ((uint64_t)value->is_query << 2)
    };

    uint64_t hash = flecs_hash(key, ECS_SIZEOF(key));
    ecs_map_val_t *index = ecs_map_get(&reads->index, hash);
    if (index) {
        ecs_script_ref_t *ref = ecs_vec_get_t(
            &reads->refs, ecs_script_ref_t, (int32_t)index[0]);
        if (flecs_script_ref_matches(ref, value) &&
            ref->input == value->input)
        {
            return;
        }

        int32_t i, count = ecs_vec_count(&reads->refs);
        ecs_script_ref_t *refs = ecs_vec_first(&reads->refs);
        for (i = 0; i < count; i ++) {
            if (flecs_script_ref_matches(&refs[i], value) &&
                refs[i].input == value->input)
            {
                return;
            }
        }
    } else {
        ecs_map_insert(&reads->index, hash,
            (ecs_map_val_t)ecs_vec_count(&reads->refs));
    }

    ecs_script_ref_t *ref = ecs_vec_append_t(
        NULL, &reads->refs, ecs_script_ref_t);
    *ref = *value;
    ref->observer = 0;
    if (value->is_query) {
        ref->name = ecs_os_strdup(value->name);
    }
}

ecs_script_ref_t* flecs_script_ref_ensure(
    ecs_vec_t *refs,
    const ecs_script_ref_t *value)
{
    return flecs_script_ref_add(refs, value, false);
}

static void flecs_script_ref_eval(
    ecs_world_t *world,
    ecs_entity_t script,
    uint64_t input,
    uint64_t chain)
{
    EcsScript *s = ecs_ensure(world, script, EcsScript);
    if (!s || !s->script || !input) {
        return;
    }

    ecs_script_impl_t *impl = flecs_script_impl(s->script);
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    ecs_script_runtime_t *pool = flecs_script_runtime_get(world);
    impl->refcount ++;
    impl->evaluating = true;
    impl->eval_chain = chain | input;

    ecs_script_runtime_t *runtime = flecs_script_runtime_acquire_call(pool);
    ecs_script_eval_desc_t desc = { .runtime = runtime };
    ecs_script_eval_result_t result = {0};
    ecs_entity_t prev_scope = ecs_set_scope(world, 0);
    flecs_script_reads_clear(&impl->run_refs);
    int rc = flecs_script_eval(s->script, &desc,
        ecs_pair_t(EcsScript, script), input, &result);
    ecs_set_scope(world, prev_scope);
    impl->evaluating = false;
    s = ecs_is_alive(world, script)
        ? ecs_ensure(world, script, EcsScript) : NULL;
    if (s && s->script == &impl->pub && !rc) {
        flecs_script_update_dyn_observers(world, script, 0,
            &impl->run_refs, &s->dyn_observers, input);
    }

    flecs_script_reads_clear(&impl->run_refs);
    flecs_script_report_error(
        world, script, impl->pub.name, rc != 0, result.error);
    flecs_script_runtime_release_call(pool, runtime);
    ecs_script_free(&impl->pub);
}

const char* flecs_script_name_leaf(
    const char *name)
{
    const char *last = name, *ptr = name;
    while ((ptr = strchr(ptr, '.'))) {
        if (ptr == name || ptr[-1] != '\\') {
            last = ptr + 1;
        }

        ptr ++;
    }
    return last;
}

static int flecs_script_resolve_run(
    ecs_world_t *world,
    ecs_entity_t script)
{
    const EcsScript *s = ecs_get(world, script, EcsScript);
    if (!s || !s->code) {
        return -1;
    }

    if (s->script && flecs_script_impl(s->script)->evaluating) {
        return -1;
    }

    char *code = ecs_os_strdup(s->code);
    ecs_script_runtime_t *pool = flecs_script_runtime_get(world);
    ecs_script_runtime_t *runtime = flecs_script_runtime_acquire_call(pool);
    ecs_entity_t prev_scope = ecs_set_scope(world, 0);
    int result = flecs_script_update(world, script, 0, code, runtime);
    ecs_set_scope(world, prev_scope);
    flecs_script_runtime_release_call(pool, runtime);
    ecs_os_free(code);
    return result;
}

static bool flecs_script_defer_resolve(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    if (!runtime->include_depth && !runtime->resolving &&
        !runtime->update_depth)
    {
        return false;
    }

    ecs_vec_t *pending = &runtime->pending_resolves;
    ecs_entity_t *elems = ecs_vec_first(pending);
    int32_t i, count = ecs_vec_count(pending);
    for (i = 0; i < count; i ++) {
        if (elems[i] == script) {
            return true;
        }
    }

    ecs_vec_append_t(runtime->allocator, pending, ecs_entity_t)[0] = script;

    return true;
}

void flecs_script_pending_resolve_remove(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    ecs_vec_t *pending = &runtime->pending_resolves;
    ecs_entity_t *elems = ecs_vec_first(pending);
    int32_t i, count = ecs_vec_count(pending);
    for (i = 0; i < count; i ++) {
        if (elems[i] == script) {
            ecs_vec_remove_t(pending, ecs_entity_t, i);
            return;
        }
    }
}

void flecs_script_dependency_add(
    ecs_script_impl_t *impl,
    ecs_entity_t entity)
{
    ecs_entity_t script = impl->entity;
    if (!script) {
        return;
    }

    const ecs_world_t *world = ecs_get_world(impl->pub.world);
    ecs_entity_t owner = ecs_get_target(world, entity, ecs_id(EcsScript), 0);
    if (!owner || owner == script) {
        return;
    }

    ecs_entity_t *deps = ecs_vec_first(&impl->script_deps);
    int32_t i, count = ecs_vec_count(&impl->script_deps);
    for (i = 0; i < count; i ++) {
        if (deps[i] == owner) {
            return;
        }
    }

    ecs_vec_append_t(NULL, &impl->script_deps, ecs_entity_t)[0] = owner;
}

static bool flecs_script_depends_on(
    const ecs_world_t *world,
    ecs_entity_t script,
    const ecs_entity_t *scripts,
    int32_t script_count)
{
    const EcsScript *s = ecs_get(world, script, EcsScript);
    if (!s || !s->script || s->template_) {
        return false;
    }

    ecs_script_impl_t *impl = flecs_script_impl(s->script);
    ecs_entity_t *deps = ecs_vec_first(&impl->script_deps);
    int32_t i, j, count = ecs_vec_count(&impl->script_deps);
    for (i = 0; i < count; i ++) {
        for (j = 0; j < script_count; j ++) {
            if (deps[i] == scripts[j] && scripts[j] != script) {
                return true;
            }
        }
    }

    return false;
}

void flecs_script_update_dependents(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    if (runtime->updating_dependents) {
        return;
    }

    ecs_vec_t closure;
    ecs_vec_init_t(NULL, &closure, ecs_entity_t, 0);
    ecs_vec_append_t(NULL, &closure, ecs_entity_t)[0] = script;

    bool added;
    do {
        added = false;
        ecs_iter_t it = ecs_each(world, EcsScript);
        while (ecs_each_next(&it)) {
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                ecs_entity_t e = it.entities[i];
                ecs_entity_t *elems = ecs_vec_first(&closure);
                int32_t j, count = ecs_vec_count(&closure);
                for (j = 0; j < count; j ++) {
                    if (elems[j] == e) {
                        break;
                    }
                }

                if (j != count) {
                    continue;
                }

                if (flecs_script_depends_on(world, e, elems, count)) {
                    ecs_vec_append_t(NULL, &closure, ecs_entity_t)[0] = e;
                    added = true;
                }
            }
        }
    } while (added);

    runtime->updating_dependents = true;

    int32_t remaining = ecs_vec_count(&closure) - 1;
    while (remaining > 0) {
        ecs_entity_t *elems = ecs_vec_first(&closure);
        int32_t i, next = 0, count = ecs_vec_count(&closure);
        for (i = 1; i < count; i ++) {
            if (!elems[i]) {
                continue;
            }

            if (!next) {
                next = i;
            }

            if (!ecs_is_alive(world, elems[i]) || !flecs_script_depends_on(
                world, elems[i], &elems[1], count - 1))
            {
                next = i;
                break;
            }
        }

        ecs_entity_t dependent = elems[next];
        elems[next] = 0;
        remaining --;

        if (ecs_is_alive(world, dependent)) {
            flecs_script_resolve_run(world, dependent);
        }
    }

    runtime->updating_dependents = false;
    ecs_vec_fini_t(NULL, &closure, ecs_entity_t);
}

void flecs_script_enqueue_dependents(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script)
{
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    ecs_vec_append_t(rt->allocator, &rt->deleted_scripts, ecs_entity_t)[0] =
        script;

    if (rt->pending_marker || world->flush_depth) {
        return;
    }

    rt->pending_marker = true;
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = EcsScriptUpdateEvent,
        .entity = EcsAny
    });
}

static void flecs_script_deleted_run(
    ecs_world_t *world,
    ecs_script_runtime_t *rt)
{
    while (ecs_vec_count(&rt->deleted_scripts)) {
        ecs_vec_t deleted = rt->deleted_scripts;
        ecs_vec_init_t(rt->allocator, &rt->deleted_scripts, ecs_entity_t, 0);

        const ecs_entity_t *scripts = ecs_vec_first(&deleted);
        int32_t i, count = ecs_vec_count(&deleted);
        for (i = 0; i < count; i ++) {
            flecs_script_update_dependents(world, scripts[i]);
        }

        ecs_vec_fini_t(rt->allocator, &deleted, ecs_entity_t);
    }
}

void flecs_script_missing_component_ref(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(
        ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world)));
    if (!runtime->missing_component_depth) {
        return;
    }

    ecs_vec_t *refs = &runtime->missing_component_refs;
    ecs_script_unresolved_component_ref_t *elems = ecs_vec_first(refs);
    int32_t i, count = ecs_vec_count(refs);
    for (i = 0; i < count; i ++) {
        if (elems[i].entity == entity && elems[i].component == component) {
            return;
        }
    }

    ecs_vec_append_t(runtime->allocator, refs,
        ecs_script_unresolved_component_ref_t)[0] =
            (ecs_script_unresolved_component_ref_t){
                .entity = entity,
                .component = component
            };
}

int32_t flecs_script_missing_component_push(
    ecs_world_t *world)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    runtime->missing_component_depth ++;
    return ecs_vec_count(&runtime->missing_component_refs);
}

void flecs_script_missing_component_pop(
    ecs_world_t *world,
    ecs_script_impl_t *impl,
    int32_t start,
    bool failed)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    runtime->missing_component_depth --;

    ecs_vec_t *refs = &runtime->missing_component_refs;
    ecs_script_unresolved_component_ref_t *elems = ecs_vec_first(refs);
    int32_t i, count = ecs_vec_count(refs);
    if (failed && impl) {
        for (i = start; i < count; i ++) {
            ecs_vec_append_t(NULL, &impl->unresolved_component_refs,
                ecs_script_unresolved_component_ref_t)[0] = elems[i];
        }
    }

    ecs_vec_set_count_t(runtime->allocator, refs,
        ecs_script_unresolved_component_ref_t, start);
}

void flecs_script_run_pending_resolves(
    ecs_world_t *world)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    if (runtime->resolving) {
        return;
    }

    runtime->resolving = true;

    ecs_vec_t *pending = &runtime->pending_resolves;
    ecs_vec_t round;
    ecs_vec_init_t(runtime->allocator, &round, ecs_entity_t, 0);
    bool progress = true;

    while (progress && ecs_vec_count(pending)) {
        progress = false;

        ecs_vec_t tmp = round;
        round = *pending;
        *pending = tmp;

        ecs_entity_t *elems = ecs_vec_first(&round);
        int32_t i, count = ecs_vec_count(&round);
        for (i = 0; i < count; i ++) {
            ecs_entity_t script = elems[i];
            if (!ecs_is_alive(world, script)) {
                continue;
            }

            if (!flecs_script_resolve_run(world, script)) {
                progress = true;
            }
        }

        ecs_vec_clear(&round);
    }

    ecs_vec_clear(pending);
    ecs_vec_fini_t(runtime->allocator, &round, ecs_entity_t);
    runtime->resolving = false;
}

static uint64_t flecs_script_pending_key(
    const ecs_script_pending_t *entry)
{
    uint64_t key_data[3] = {
        entry->script, entry->instance,
        ((uint64_t)(uint32_t)entry->depth << 1) | (entry->input != 0)
    };
    return flecs_hash(key_data, ECS_SIZEOF(key_data));
}

static void flecs_script_pending_link(
    ecs_script_runtime_t *rt,
    ecs_script_pending_t *entry,
    uint64_t key,
    int32_t index)
{
    ecs_map_ensure(&rt->pending_index, key)[0] = (ecs_map_val_t)index;
    ecs_map_val_t *last = entry->instance
        ? ecs_map_ensure(&rt->pending_instances, entry->instance)
        : ecs_map_ensure(&rt->pending_templates, entry->script);
    entry->prev = last[0] ? (int32_t)last[0] - 1 : -1;
    last[0] = (ecs_map_val_t)index + 1;
}

static void flecs_script_pending_merge(
    ecs_script_runtime_t *rt,
    ecs_script_pending_t *cur,
    const ecs_script_pending_t *entry)
{
    if (entry->instantiate && !cur->instantiate) {
        rt->pending_flips ++;
    }

    cur->input |= entry->input;
    cur->chain &= entry->chain;
    cur->instantiate |= entry->instantiate;
    cur->reactive &= entry->reactive;
}

static void flecs_script_pending_push(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script,
    ecs_entity_t instance,
    uint64_t input,
    uint64_t chain,
    bool instantiate,
    bool reactive)
{
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    ecs_script_pending_t entry = {
        .script = script,
        .instance = instance,
        .input = input,
        .chain = chain,
        .depth = rt->template_depth,
        .prev = -1,
        .instantiate = instantiate,
        .reactive = reactive
    };

    uint64_t key = flecs_script_pending_key(&entry);
    ecs_map_val_t *index = ecs_map_get(&rt->pending_index, key);
    if (index) {
        int32_t i = (int32_t)index[0];
        ecs_script_pending_t *cur = ecs_vec_get_t(
            &rt->pending, ecs_script_pending_t, i);
        if (i >= rt->pending_next && cur->script == script &&
            cur->instance == instance && cur->depth == entry.depth &&
            (cur->input != 0) == (input != 0))
        {
            flecs_script_pending_merge(rt, cur, &entry);
            return;
        }
    }

    flecs_script_pending_link(rt, &entry, key, ecs_vec_count(&rt->pending));
    ecs_vec_append_t(NULL, &rt->pending, ecs_script_pending_t)[0] = entry;

    if (rt->pending_marker || world->flush_depth) {
        return;
    }

    rt->pending_marker = true;
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = EcsScriptUpdateEvent,
        .entity = EcsAny
    });
}

void flecs_script_ref_enqueue(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script,
    ecs_entity_t instance,
    uint64_t input,
    bool instantiate)
{
    flecs_script_pending_push(
        world, stage, script, instance, input, 0, instantiate, false);
}

static void flecs_script_ref_dispatch(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script,
    ecs_entity_t instance,
    uint64_t input,
    uint64_t chain)
{
    if (ecs_get_world(world)->flags & EcsWorldQuit) {
        return;
    }

    if (!ecs_is_alive(world, script)) {
        return;
    }

    const EcsScript *s = ecs_get(world, script, EcsScript);
    if (!s || (!s->template_ && (!s->code || (input && !s->script)))) {
        return;
    }

    if (stage) {
        if (!input && !s->template_ &&
            flecs_script_defer_resolve(world, script))
        {
            return;
        }

        if (ecs_is_stage(stage)) {
            if (input && !s->template_ && s->script) {
                ecs_script_impl_t *impl = flecs_script_impl(s->script);
                if (impl->evaluating) {
                    input &= ~impl->eval_chain;
                    if (!input) {
                        return;
                    }

                    chain = impl->eval_chain;
                }
            }

            flecs_script_pending_push(
                world, stage, script, instance, input, chain, false, true);
            return;
        }
    }

    if (s->template_) {
        flecs_script_template_reeval(world, script, instance, input);
    } else if (s->script && flecs_script_impl(s->script)->evaluating) {
        return;
    } else if (input) {
        flecs_script_ref_eval(world, script, input, chain);
    } else {
        flecs_script_resolve_run(world, script);
    }
}

static void flecs_script_ref_on_set(
    ecs_iter_t *it)
{
    ecs_script_ref_ctx_t *ctx = it->ctx;
    flecs_script_ref_dispatch(
        it->world, it->stage, ctx->script, ctx->instance, ctx->input, 0);
}

static void flecs_script_resolve_on_set(
    ecs_iter_t *it)
{
    ecs_script_ref_ctx_t *ctx = it->ctx;
    if (ctx->name) {
        int32_t i;
        for (i = 0; i < it->count; i ++) {
            const char *name = ecs_get_name(it->world, it->entities[i]);
            if (name && !ecs_os_strcmp(name, ctx->name)) {
                break;
            }
        }

        if (i == it->count) {
            return;
        }
    }

    flecs_script_ref_dispatch(it->world, it->stage, ctx->script, 0, 0, 0);
}

static void flecs_script_on_update_event(
    ecs_iter_t *it)
{
    ecs_assert(ecs_is_stage(it->stage), ECS_INTERNAL_ERROR, NULL);
    ecs_world_t *world = it->world;
    ecs_assert(flecs_poly_is(world, ecs_world_t), ECS_INTERNAL_ERROR, NULL);

    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    rt->pending_marker = false;
}

static void flecs_script_pending_run_one(
    ecs_world_t *world,
    ecs_script_runtime_t *rt,
    int32_t i,
    bool instantiate_only);

static bool flecs_script_pending_deferred(
    const ecs_world_t *world,
    const ecs_script_runtime_t *rt,
    const ecs_script_pending_t *entry)
{
    int32_t i, count = ecs_vec_count(&rt->updating);
    if (!count || !entry->script || !entry->reactive) {
        return false;
    }

    ecs_entity_t owner = entry->script;
    if (entry->instance) {
        if (!ecs_is_alive(world, entry->instance)) {
            return false;
        }

        owner = ecs_get_target(world, entry->instance, ecs_id(EcsScript), 0);
    } else {
        if (!ecs_is_alive(world, entry->script)) {
            return false;
        }

        const EcsScript *s = ecs_get(world, entry->script, EcsScript);
        if (s && s->template_ && s->script) {
            owner = flecs_script_impl(s->script)->entity;
        }
    }

    const ecs_entity_t *updating = ecs_vec_first(&rt->updating);
    for (i = 0; i < count; i ++) {
        if (updating[i] == owner) {
            return false;
        }
    }

    return true;
}

static void flecs_script_pending_compact(
    ecs_script_runtime_t *rt)
{
    ecs_script_pending_t *entries = ecs_vec_first(&rt->pending);
    int32_t i, kept = 0, count = ecs_vec_count(&rt->pending);

    ecs_map_clear(&rt->pending_index);
    ecs_map_clear(&rt->pending_instances);
    ecs_map_clear(&rt->pending_templates);

    for (i = 0; i < count; i ++) {
        ecs_script_pending_t entry = entries[i];
        if (!entry.script) {
            continue;
        }

        uint64_t key = flecs_script_pending_key(&entry);
        ecs_map_val_t *index = ecs_map_get(&rt->pending_index, key);
        if (index) {
            flecs_script_pending_merge(rt, &entries[(int32_t)index[0]], &entry);
            continue;
        }

        flecs_script_pending_link(rt, &entry, key, kept);
        entries[kept ++] = entry;
    }

    ecs_vec_set_count_t(NULL, &rt->pending, ecs_script_pending_t, kept);
}

static int32_t flecs_script_pending_first(
    ecs_world_t *world,
    ecs_script_runtime_t *rt,
    ecs_map_t *map,
    ecs_entity_t key,
    int32_t after,
    bool instantiate_only)
{
    ecs_map_val_t *last = ecs_map_get(map, key);
    int32_t i = last ? (int32_t)last[0] - 1 : -1, result = -1;
    while (i > after) {
        const ecs_script_pending_t *entry = ecs_vec_get_t(
            &rt->pending, ecs_script_pending_t, i);
        if (entry->script && (!instantiate_only || entry->instantiate) &&
            !flecs_script_pending_deferred(world, rt, entry))
        {
            result = i;
        }

        i = entry->prev;
    }

    return result;
}

static void flecs_script_pending_run_parents(
    ecs_world_t *world,
    ecs_script_runtime_t *rt,
    ecs_entity_t instance,
    int32_t i,
    bool instantiate_only)
{
    ecs_vec_t chain;
    ecs_vec_init_t(NULL, &chain, ecs_entity_t, 0);
    ecs_entity_t cur = ecs_is_alive(world, instance)
        ? ecs_get_parent(world, instance) : 0;
    while (cur) {
        ecs_vec_append_t(NULL, &chain, ecs_entity_t)[0] = cur;
        cur = ecs_get_parent(world, cur);
    }

    int32_t k = ecs_vec_count(&chain);
    while (k --) {
        ecs_entity_t parent = ecs_vec_get_t(&chain, ecs_entity_t, k)[0];
        if (!ecs_is_alive(world, parent)) {
            continue;
        }

        int32_t j, n = 0;
        ecs_entity_t tmpl;
        while ((j = flecs_script_pending_first(world, rt,
            &rt->pending_instances, parent, i, instantiate_only)) != -1)
        {
            flecs_script_pending_run_one(world, rt, j, instantiate_only);
        }

        while (ecs_is_alive(world, parent) && (tmpl = ecs_get_target(
            world, parent, ecs_id(EcsScriptTemplateRoot), n ++)))
        {
            while ((j = flecs_script_pending_first(world, rt,
                &rt->pending_templates, tmpl, i, instantiate_only)) != -1)
            {
                flecs_script_pending_run_one(world, rt, j, instantiate_only);
            }
        }
    }

    ecs_vec_fini_t(NULL, &chain, ecs_entity_t);
}

static void flecs_script_pending_run_one(
    ecs_world_t *world,
    ecs_script_runtime_t *rt,
    int32_t i,
    bool instantiate_only)
{
    ecs_script_pending_t *entry = ecs_vec_get_t(
        &rt->pending, ecs_script_pending_t, i);
    if (!entry->script || (instantiate_only && !entry->instantiate) ||
        flecs_script_pending_deferred(world, rt, entry))
    {
        return;
    }

    if (entry->instance) {
        flecs_script_pending_run_parents(
            world, rt, entry->instance, i, instantiate_only);
        entry = ecs_vec_get_t(&rt->pending, ecs_script_pending_t, i);
        if (!entry->script) {
            return;
        }
    }

    ecs_script_pending_t p = *entry;
    entry->script = 0;
    rt->template_depth = p.depth;
    rt->pending_next = i + 1;
    rt->pending_start = ecs_vec_count(&rt->pending);
    rt->pending_scan = rt->pending_start;
    rt->pending_scan_flips = rt->pending_flips;
    if (rt->template_bulk && (!p.instance ||
        p.script != rt->template_bulk_script))
    {
        flecs_script_ir_bulk_end(rt);
    }

    rt->template_bulk_ready = p.instance &&
        (!instantiate_only || rt->template_bulk_scope);
    flecs_script_ref_dispatch(
        world, NULL, p.script, p.instance, p.input, p.chain);
    rt->template_bulk_ready = false;
}

static void flecs_script_pending_run(
    ecs_world_t *world,
    ecs_script_runtime_t *rt,
    int32_t from,
    bool instantiate_only)
{
    int32_t i = from, prev_depth = rt->template_depth;
    int32_t prev_next = rt->pending_next, prev_start = rt->pending_start;
    int32_t prev_scan = rt->pending_scan;
    uint32_t prev_scan_flips = rt->pending_scan_flips;
    uint32_t flips = rt->pending_flips;
    if (instantiate_only && prev_scan_flips == flips && prev_scan > i) {
        i = prev_scan;
    }

    for (; i < ecs_vec_count(&rt->pending); i ++) {
        flecs_script_pending_run_one(world, rt, i, instantiate_only);
    }

    if (!instantiate_only) {
        flecs_script_ir_bulk_end(rt);
    }

    rt->pending_next = prev_next;
    rt->pending_start = prev_start;
    rt->template_depth = prev_depth;

    if (instantiate_only && rt->pending_flips == flips) {
        rt->pending_scan = i;
        rt->pending_scan_flips = flips;
    } else {
        rt->pending_scan = prev_scan;
        rt->pending_scan_flips = prev_scan_flips;
    }
}

void flecs_script_flush_pending(
    ecs_world_t *world)
{
    ecs_script_runtime_t *rt = world->stages[0]->runtime;
    if (!rt || (world->flags & EcsWorldReadonly)) {
        return;
    }

    if (ecs_vec_count(&rt->deleted_scripts) && !rt->pending_active &&
        !rt->updating_dependents)
    {
        flecs_script_deleted_run(world, rt);
    }

    if (!ecs_vec_count(&rt->pending)) {
        return;
    }

    if (rt->pending_active) {
        if (rt->template_depth) {
            flecs_script_pending_run(world, rt, rt->pending_start, true);
        }

        return;
    }

    rt->pending_active = true;
    flecs_script_pending_run(world, rt, 0, false);

    if (ecs_vec_count(&rt->updating)) {
        flecs_script_pending_compact(rt);
    } else {
        ecs_vec_clear(&rt->pending);
        ecs_map_clear(&rt->pending_index);
        ecs_map_clear(&rt->pending_instances);
        ecs_map_clear(&rt->pending_templates);
    }

    rt->pending_next = 0;
    rt->pending_start = 0;
    rt->pending_scan = 0;
    rt->pending_scan_flips = rt->pending_flips;
    rt->pending_active = false;
}

static void flecs_script_ref_ctx_free(
    void *ptr)
{
    ecs_script_ref_ctx_t *ctx = ptr;
    ecs_os_free(ctx->name);
    ecs_os_free(ctx);
}

static ecs_entity_t flecs_script_observer_create(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_observer_desc_t *desc)
{
    desc->entity = script ? ecs_new_w_pair(world, EcsChildOf, script) : 0;
    ecs_entity_t observer = ecs_observer_init(world, desc);
    if (!observer && desc->entity) {
        ecs_delete(world, desc->entity);
    }

    return observer;
}

static ecs_entity_t flecs_script_ref_observer_init(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_observer_desc_t *desc,
    uint64_t input,
    const char *name)
{
    ecs_script_ref_ctx_t *ctx = ecs_os_malloc_t(ecs_script_ref_ctx_t);
    ctx->script = script;
    ctx->instance = instance;
    ctx->name = name ? ecs_os_strdup(name) : NULL;
    ctx->input = input;

    desc->ctx = ctx;
    desc->ctx_free = flecs_script_ref_ctx_free;

    ecs_entity_t observer = flecs_script_observer_create(world, script, desc);
    if (!observer) {
        flecs_script_ref_ctx_free(ctx);
    }

    return observer;
}

static ecs_entity_t flecs_script_create_ref_observer(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    ecs_observer_desc_t desc = {
        .query.flags = EcsQueryDontKeepAlive,
        .events = { EcsOnSet },
        .callback = ref->is_resolve
            ? flecs_script_resolve_on_set
            : flecs_script_ref_on_set
    };

    const char *name = NULL;
    if (ref->is_query) {
        desc.query.expr = ref->name;
        desc.events[0] = EcsMonitor;
    } else if (ref->is_resolve && ref->name) {
        desc.query.terms[0].id = ecs_pair_t(EcsIdentifier, EcsName);
        if (ref->component) {
            desc.query.terms[1].id = ref->component;
            desc.query.terms[2].id = ecs_id(EcsTypeSerializer);
            desc.query.terms[2].oper = EcsOptional;
        }

        name = ref->name;
    } else {
        desc.query.terms[0].id = ref->component;
        desc.query.terms[0].src.id = ref->entity;
        if (ref->is_has) {
            desc.events[0] = EcsOnAdd;
            if (!ref->is_resolve) {
                desc.events[1] = EcsOnRemove;
            }
        } else if (!ref->entity && !ref->is_resolve) {
            desc.events[1] = EcsOnAdd;
            desc.events[2] = EcsOnRemove;
        }
    }

    return flecs_script_ref_observer_init(world, script, instance, &desc,
        ref->is_resolve ? 0 : ref->input, name);
}

typedef struct ecs_script_ref_sub_t {
    ecs_entity_t instance;
    uint64_t input;
    int32_t count;
} ecs_script_ref_sub_t;

typedef struct ecs_script_ref_shared_t {
    ecs_entity_t script;
    ecs_id_t component;
    ecs_map_t entities;
    int32_t count;
    bool is_has;
} ecs_script_ref_shared_t;

#define FLECS_SCRIPT_REF_SUBS_LOCAL (8)

void flecs_script_ref_index_free(
    ecs_script_ref_index_t *index)
{
    if (!index) {
        return;
    }

    ecs_map_fini(&index->has);
    ecs_map_fini(&index->set);
    ecs_os_free(index);
}

static void flecs_script_ref_shared_free(
    void *ptr)
{
    ecs_script_ref_shared_t *shared = ptr;
    ecs_map_iter_t it = ecs_map_iter(&shared->entities);
    while (ecs_map_next(&it)) {
        ecs_vec_t *subs = ecs_map_ptr(&it);
        ecs_vec_fini_t(NULL, subs, ecs_script_ref_sub_t);
        ecs_os_free(subs);
    }

    ecs_map_fini(&shared->entities);
    ecs_os_free(shared);
}

static void flecs_script_ref_shared_on_event(
    ecs_iter_t *it)
{
    ecs_script_ref_shared_t *shared = it->ctx;
    if (!it->entities) {
        return;
    }

    ecs_script_ref_sub_t local[FLECS_SCRIPT_REF_SUBS_LOCAL];
    int32_t i;
    for (i = 0; i < it->count; i ++) {
        const ecs_vec_t *subs = ecs_map_get_deref(
            &shared->entities, ecs_vec_t, it->entities[i]);
        int32_t j, count = subs ? ecs_vec_count(subs) : 0;
        if (!count) {
            continue;
        }

        ecs_script_ref_sub_t *elems = local;
        if (count > FLECS_SCRIPT_REF_SUBS_LOCAL) {
            elems = ecs_os_malloc_n(ecs_script_ref_sub_t, count);
        }

        ecs_os_memcpy_n(elems, ecs_vec_first(subs),
            ecs_script_ref_sub_t, count);

        ecs_entity_t script = shared->script;
        for (j = 0; j < count; j ++) {
            flecs_script_ref_dispatch(it->world, it->stage, script,
                elems[j].instance, elems[j].input, 0);
        }

        if (elems != local) {
            ecs_os_free(elems);
        }
    }
}

static ecs_script_ref_index_t* flecs_script_ref_index_get(
    ecs_world_t *world,
    ecs_entity_t script,
    bool ensure)
{
    if (!script || !ecs_is_alive(world, script)) {
        return NULL;
    }

    EcsScript *s = ecs_get_mut(world, script, EcsScript);
    if (!s) {
        return NULL;
    }

    ecs_script_ref_index_t **ptr;
    if (s->template_) {
        ptr = &s->template_->dyn_index;
    } else if (s->script && flecs_script_impl(s->script)->entity == script) {
        ptr = &flecs_script_impl(s->script)->dyn_index;
    } else {
        return NULL;
    }

    if (!ptr[0] && ensure) {
        ptr[0] = ecs_os_calloc_t(ecs_script_ref_index_t);
        ecs_map_init(&ptr[0]->has, NULL);
        ecs_map_init(&ptr[0]->set, NULL);
    }

    return ptr[0];
}

static ecs_script_ref_shared_t* flecs_script_ref_shared_get(
    const ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t observer,
    ecs_id_t component,
    bool is_has)
{
    if (!observer || !ecs_is_alive(world, observer)) {
        return NULL;
    }

    const ecs_observer_t *o = ecs_observer_get(world, observer);
    if (!o || o->callback != flecs_script_ref_shared_on_event) {
        return NULL;
    }

    ecs_script_ref_shared_t *shared = o->ctx;
    if (shared->script != script || shared->component != component ||
        shared->is_has != is_has)
    {
        return NULL;
    }

    return shared;
}

static ecs_entity_t flecs_script_ref_shared_acquire(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    ecs_script_ref_index_t *index = flecs_script_ref_index_get(
        world, script, true);
    if (!index) {
        return 0;
    }

    ecs_map_t *map = ref->is_has ? &index->has : &index->set;
    ecs_map_val_t *existing = ecs_map_get(map, ref->component);
    ecs_entity_t observer = existing ? (ecs_entity_t)existing[0] : 0;
    ecs_script_ref_shared_t *shared = flecs_script_ref_shared_get(
        world, script, observer, ref->component, ref->is_has);

    if (!shared) {
        shared = ecs_os_calloc_t(ecs_script_ref_shared_t);
        shared->script = script;
        shared->component = ref->component;
        shared->is_has = ref->is_has;
        ecs_map_init(&shared->entities, NULL);

        ecs_observer_desc_t desc = {
            .query.flags = EcsQueryDontKeepAlive,
            .callback = flecs_script_ref_shared_on_event,
            .ctx = shared,
            .ctx_free = flecs_script_ref_shared_free
        };

        desc.query.terms[0].id = ref->component;
        if (ref->is_has) {
            desc.events[0] = EcsOnAdd;
            desc.events[1] = EcsOnRemove;
        } else {
            desc.events[0] = EcsOnSet;
        }

        observer = flecs_script_observer_create(world, script, &desc);

        if (!observer) {
            flecs_script_ref_shared_free(shared);
            return 0;
        }

        index = flecs_script_ref_index_get(world, script, true);
        map = ref->is_has ? &index->has : &index->set;
        ecs_map_ensure(map, ref->component)[0] = observer;
    }

    ecs_vec_t *subs = ecs_map_ensure_alloc_t(
        &shared->entities, ecs_vec_t, ref->entity);
    ecs_vec_init_if_t(subs, ecs_script_ref_sub_t);
    ecs_script_ref_sub_t *elems = ecs_vec_first(subs);
    int32_t i, count = ecs_vec_count(subs);
    for (i = 0; i < count; i ++) {
        if (elems[i].instance == instance && elems[i].input == ref->input) {
            break;
        }
    }

    if (i == count) {
        ecs_vec_append_t(NULL, subs, ecs_script_ref_sub_t)[0] =
            (ecs_script_ref_sub_t){
                .instance = instance,
                .input = ref->input
            };
        elems = ecs_vec_first(subs);
    }

    elems[i].count ++;
    shared->count ++;

    return observer;
}

static void flecs_script_ref_shared_release(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    ecs_script_ref_shared_t *shared = flecs_script_ref_shared_get(
        world, script, ref->observer, ref->component, ref->is_has);
    if (!shared) {
        return;
    }

    ecs_vec_t *subs = ecs_map_get_deref(
        &shared->entities, ecs_vec_t, ref->entity);
    if (subs) {
        ecs_script_ref_sub_t *elems = ecs_vec_first(subs);
        int32_t i, count = ecs_vec_count(subs);
        for (i = 0; i < count; i ++) {
            if (elems[i].instance == instance &&
                elems[i].input == ref->input)
            {
                shared->count --;
                if (!(-- elems[i].count)) {
                    ecs_vec_remove_t(subs, ecs_script_ref_sub_t, i);
                }
                break;
            }
        }

        if (!ecs_vec_count(subs)) {
            ecs_vec_fini_t(NULL, subs, ecs_script_ref_sub_t);
            ecs_map_remove_free(&shared->entities, ref->entity);
        }
    }

    if (!shared->count) {
        ecs_script_ref_index_t *index = flecs_script_ref_index_get(
            world, script, false);
        if (index) {
            ecs_map_t *map = ref->is_has ? &index->has : &index->set;
            ecs_map_val_t *existing = ecs_map_get(map, ref->component);
            if (existing && (ecs_entity_t)existing[0] == ref->observer) {
                ecs_map_remove(map, ref->component);
            }
        }

        ecs_delete(world, ref->observer);
    }
}

typedef struct ecs_script_child_watch_t {
    ecs_entity_t script;
    ecs_map_t names;
    ecs_entity_t observers[3];
    int32_t observer_count;
    int32_t count;
} ecs_script_child_watch_t;

static uint64_t flecs_script_child_name_hash(
    const char *name)
{
    uint64_t hash = flecs_hash(name, ecs_os_strlen(name));
    return hash ? hash : 1;
}

static void flecs_script_child_watch_free(
    void *ptr)
{
    ecs_script_child_watch_t *watch = ptr;
    if (-- watch->observer_count) {
        return;
    }

    ecs_map_iter_t it = ecs_map_iter(&watch->names);
    while (ecs_map_next(&it)) {
        ecs_vec_t *subs = ecs_map_ptr(&it);
        ecs_vec_fini_t(NULL, subs, ecs_script_ref_sub_t);
        ecs_os_free(subs);
    }

    ecs_map_fini(&watch->names);
    ecs_os_free(watch);
}

static void flecs_script_child_watch_on_event(
    ecs_iter_t *it)
{
    ecs_script_child_watch_t *watch = it->ctx;
    if (!it->entities) {
        return;
    }

    ecs_script_ref_sub_t local[FLECS_SCRIPT_REF_SUBS_LOCAL];
    int32_t i;
    for (i = 0; i < it->count; i ++) {
        const char *name = ecs_get_name(it->world, it->entities[i]);
        if (!name) {
            continue;
        }

        const ecs_vec_t *subs = ecs_map_get_deref(&watch->names, ecs_vec_t,
            flecs_script_child_name_hash(name));
        int32_t j, count = subs ? ecs_vec_count(subs) : 0;
        if (!count) {
            continue;
        }

        ecs_script_ref_sub_t *elems = local;
        if (count > FLECS_SCRIPT_REF_SUBS_LOCAL) {
            elems = ecs_os_malloc_n(ecs_script_ref_sub_t, count);
        }

        ecs_os_memcpy_n(elems, ecs_vec_first(subs),
            ecs_script_ref_sub_t, count);

        ecs_entity_t script = watch->script;
        for (j = 0; j < count; j ++) {
            flecs_script_ref_dispatch(it->world, it->stage, script,
                elems[j].instance, elems[j].input, 0);
        }

        if (elems != local) {
            ecs_os_free(elems);
        }
    }
}

static ecs_script_child_watch_t* flecs_script_child_watch_get(
    const ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t observer)
{
    if (!observer || !ecs_is_alive(world, observer)) {
        return NULL;
    }

    const ecs_observer_t *o = ecs_observer_get(world, observer);
    if (!o || o->callback != flecs_script_child_watch_on_event) {
        return NULL;
    }

    ecs_script_child_watch_t *watch = o->ctx;
    if (watch->script != script) {
        return NULL;
    }

    return watch;
}

static ecs_entity_t flecs_script_child_watch_acquire(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    ecs_script_ref_index_t *index = flecs_script_ref_index_get(
        world, script, true);
    if (!index) {
        return 0;
    }

    ecs_script_child_watch_t *watch = flecs_script_child_watch_get(
        world, script, index->child_observer);
    if (!watch) {
        watch = ecs_os_calloc_t(ecs_script_child_watch_t);
        watch->script = script;
        ecs_map_init(&watch->names, NULL);

        ecs_observer_desc_t desc[3] = {{
            .query.terms = {{ .id = ecs_pair_t(EcsIdentifier, EcsName) }},
            .events = { EcsOnSet, EcsOnRemove }
        }, {
            .query.terms = {{ .id = ecs_childof(EcsWildcard) }},
            .events = { EcsOnAdd }
        }, {
            .query.terms = {{ .id = ecs_id(EcsParent) }},
            .events = { EcsOnSet }
        }};

        int32_t i;
        for (i = 0; i < 3; i ++) {
            desc[i].query.flags = EcsQueryDontKeepAlive;
            desc[i].callback = flecs_script_child_watch_on_event;
            desc[i].ctx = watch;
            desc[i].ctx_free = flecs_script_child_watch_free;
            watch->observer_count ++;
            watch->observers[i] = flecs_script_observer_create(
                world, script, &desc[i]);
            if (!watch->observers[i]) {
                watch->observer_count --;
            }
        }

        if (!watch->observers[0] || !watch->observers[1] ||
            !watch->observers[2])
        {
            for (i = 0; i < 3; i ++) {
                if (watch->observers[i]) {
                    ecs_delete(world, watch->observers[i]);
                }
            }
            return 0;
        }

        index = flecs_script_ref_index_get(world, script, true);
        index->child_observer = watch->observers[0];
    }

    ecs_vec_t *subs = ecs_map_ensure_alloc_t(
        &watch->names, ecs_vec_t, ref->component);
    ecs_vec_init_if_t(subs, ecs_script_ref_sub_t);
    ecs_script_ref_sub_t *elems = ecs_vec_first(subs);
    int32_t i, count = ecs_vec_count(subs);
    for (i = 0; i < count; i ++) {
        if (elems[i].instance == instance && elems[i].input == ref->input) {
            break;
        }
    }

    if (i == count) {
        ecs_vec_append_t(NULL, subs, ecs_script_ref_sub_t)[0] =
            (ecs_script_ref_sub_t){
                .instance = instance,
                .input = ref->input
            };
        elems = ecs_vec_first(subs);
    }

    elems[i].count ++;
    watch->count ++;

    return watch->observers[0];
}

static void flecs_script_child_watch_release(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    ecs_script_child_watch_t *watch = flecs_script_child_watch_get(
        world, script, ref->observer);
    if (!watch) {
        return;
    }

    ecs_vec_t *subs = ecs_map_get_deref(
        &watch->names, ecs_vec_t, ref->component);
    if (subs) {
        ecs_script_ref_sub_t *elems = ecs_vec_first(subs);
        int32_t i, count = ecs_vec_count(subs);
        for (i = 0; i < count; i ++) {
            if (elems[i].instance == instance &&
                elems[i].input == ref->input)
            {
                watch->count --;
                if (!(-- elems[i].count)) {
                    ecs_vec_remove_t(subs, ecs_script_ref_sub_t, i);
                }
                break;
            }
        }

        if (!ecs_vec_count(subs)) {
            ecs_vec_fini_t(NULL, subs, ecs_script_ref_sub_t);
            ecs_map_remove_free(&watch->names, ref->component);
        }
    }

    if (!watch->count) {
        ecs_script_ref_index_t *index = flecs_script_ref_index_get(
            world, script, false);
        if (index && index->child_observer == ref->observer) {
            index->child_observer = 0;
        }

        ecs_entity_t observers[3];
        ecs_os_memcpy_n(observers, watch->observers, ecs_entity_t, 3);
        int32_t i;
        for (i = 0; i < 3; i ++) {
            if (ecs_is_alive(world, observers[i])) {
                ecs_delete(world, observers[i]);
            }
        }
    }
}

static void flecs_script_ref_observer_release(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    if (!ref->observer) {
        return;
    }

    if (ref->is_child) {
        flecs_script_child_watch_release(world, script, instance, ref);
    } else if (ref->is_shared) {
        flecs_script_ref_shared_release(world, script, instance, ref);
    } else if (ecs_is_alive(world, ref->observer)) {
        ecs_delete(world, ref->observer);
    }
}

ecs_entity_t flecs_script_query_observer_init(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_query_desc_t *query,
    ecs_entity_t event,
    uint64_t input)
{
    ecs_observer_desc_t desc = {
        .query = *query,
        .events = { event },
        .callback = flecs_script_ref_on_set
    };

    return flecs_script_ref_observer_init(
        world, script, instance, &desc, input, NULL);
}

static void flecs_script_update_ref_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_vec_t *refs,
    ecs_vec_t *observers,
    bool share)
{
    ecs_vec_init_if_t(observers, ecs_script_ref_t);
    ecs_script_ref_t *new_refs = ecs_vec_first(refs);
    int32_t i, new_count = ecs_vec_count(refs);

    for (i = 0; i < new_count; i ++) {
        ecs_script_ref_t value = new_refs[i];
        value.name = (value.is_resolve || value.is_query) ? value.name : NULL;
        value.is_shared = share && value.entity && !value.is_resolve &&
            !value.is_child;
        ecs_script_ref_t *old_refs = ecs_vec_first(observers);
        int32_t j, old_count = ecs_vec_count(observers);
        for (j = i; j < old_count; j ++) {
            if (old_refs[j].observer &&
                old_refs[j].input == value.input &&
                old_refs[j].is_resolve == value.is_resolve &&
                old_refs[j].is_shared == value.is_shared &&
                flecs_script_ref_matches(&old_refs[j], &value))
            {
                break;
            }
        }

        if (j == old_count) {
            if (value.is_child) {
                value.observer = flecs_script_child_watch_acquire(
                    world, script, instance, &value);
            } else if (value.is_shared) {
                value.observer = flecs_script_ref_shared_acquire(
                    world, script, instance, &value);
                value.is_shared = value.observer != 0;
            }

            if (!value.is_shared && !value.is_child) {
                value.observer = flecs_script_create_ref_observer(
                    world, script, instance, &value);
            }

            value.name = value.name ? ecs_os_strdup(value.name) : NULL;
            ecs_vec_append_t(NULL, observers, ecs_script_ref_t)[0] = value;
            old_refs = ecs_vec_first(observers);
        }

        value = old_refs[i];
        old_refs[i] = old_refs[j];
        old_refs[j] = value;
    }

    ecs_script_ref_t *old_refs = ecs_vec_first(observers);
    int32_t old_count = ecs_vec_count(observers);
    for (i = new_count; i < old_count; i ++) {
        flecs_script_ref_observer_release(world, script, instance, &old_refs[i]);

        if (old_refs[i].is_resolve || old_refs[i].is_query) {
            ecs_os_free(ECS_CONST_CAST(char*, old_refs[i].name));
        }
    }

    ecs_vec_set_count_t(NULL, observers, ecs_script_ref_t, new_count);
}

void flecs_script_observe_refs(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_vec_t *refs,
    ecs_vec_t *observers)
{
    flecs_script_ref_observers_clear(world, observers);
    flecs_script_update_ref_observers(world, script, 0, refs, observers, false);
}

void flecs_script_record_dyn_ref(
    ecs_script_reads_t *run_refs,
    ecs_entity_t entity,
    ecs_id_t component,
    uint64_t input,
    bool is_has)
{
    flecs_script_reads_add(run_refs, &(ecs_script_ref_t){
        .entity = entity,
        .component = component,
        .input = input,
        .is_has = is_has
    });
}

void flecs_script_record_dyn_child_ref(
    ecs_script_reads_t *run_refs,
    ecs_entity_t parent,
    const char *name,
    uint64_t input)
{
    flecs_script_reads_add(run_refs, &(ecs_script_ref_t){
        .entity = parent,
        .component = flecs_script_child_name_hash(name),
        .input = input,
        .is_child = true
    });
}

void flecs_script_record_dyn_query_ref(
    ecs_script_reads_t *run_refs,
    const char *expr,
    uint64_t input)
{
    flecs_script_reads_add(run_refs, &(ecs_script_ref_t){
        .name = expr,
        .component = flecs_hash(expr, ecs_os_strlen(expr)),
        .input = input,
        .is_query = true
    });
}

void flecs_script_update_dyn_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_script_reads_t *run_refs,
    ecs_vec_t *observers,
    uint64_t input)
{
    ecs_script_ref_t *new_refs = ecs_vec_first(&run_refs->refs);
    int32_t i, new_count = ecs_vec_count(&run_refs->refs);

    if (!new_count && !ecs_vec_count(observers)) {
        return;
    }

    uint64_t recorded = 0;
    for (i = 0; i < new_count; i ++) {
        recorded |= new_refs[i].input;
    }

    uint64_t discard = input | recorded;

    ecs_vec_t refs;
    ecs_vec_init_t(NULL, &refs, ecs_script_ref_t, new_count);

    ecs_script_ref_t *old_refs = ecs_vec_first(observers);
    int32_t old_count = ecs_vec_count(observers);
    for (i = 0; i < old_count; i ++) {
        if (old_refs[i].input & discard) {
            continue;
        }

        if (old_refs[i].entity && !ecs_is_alive(world, old_refs[i].entity)) {
            continue;
        }

        ecs_script_ref_t *ref = ecs_vec_append_t(
            NULL, &refs, ecs_script_ref_t);
        *ref = old_refs[i];
        ref->observer = 0;
    }

    for (i = 0; i < new_count; i ++) {
        if (new_refs[i].entity && !ecs_is_alive(world, new_refs[i].entity)) {
            continue;
        }

        ecs_script_ref_t *ref = ecs_vec_append_t(
            NULL, &refs, ecs_script_ref_t);
        *ref = new_refs[i];
        ref->observer = 0;
    }

    flecs_script_update_ref_observers(
        world, script, instance, &refs, observers, true);

    ecs_vec_fini_t(NULL, &refs, ecs_script_ref_t);
}

void flecs_script_update_resolve_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_script_impl_t *impl,
    ecs_vec_t *observers)
{
    int32_t i, ref_count = ecs_vec_count(&impl->unresolved_refs);
    ecs_script_unresolved_ref_t *refs = ecs_vec_first(
        &impl->unresolved_refs);
    int32_t component_ref_count = ecs_vec_count(
        &impl->unresolved_component_refs);
    ecs_script_unresolved_component_ref_t *component_refs = ecs_vec_first(
        &impl->unresolved_component_refs);

    ecs_vec_t resolve_refs;
    ecs_vec_init_t(NULL, &resolve_refs, ecs_script_ref_t, 0);

    for (i = 0; i < ref_count; i ++) {
        if (refs[i].kind == FlecsScriptUnresolvedVariable) {
            continue;
        }

        const char *name = flecs_script_name_leaf(refs[i].name);
        ecs_id_t component = 0;
        if (refs[i].kind == FlecsScriptUnresolvedComponent) {
            component = ecs_id(EcsComponent);
        }

        flecs_script_ref_ensure(&resolve_refs, &(ecs_script_ref_t){
            .name = name,
            .component = component
        })->is_resolve = true;
    }

    for (i = 0; i < component_ref_count; i ++) {
        flecs_script_ref_ensure(&resolve_refs, &(ecs_script_ref_t){
            .entity = component_refs[i].entity,
            .component = component_refs[i].component,
            .is_has = component_refs[i].is_has
        })->is_resolve = true;
    }

    ecs_entity_t *includes = ecs_vec_first(&impl->failed_includes);
    int32_t include_count = ecs_vec_count(&impl->failed_includes);
    for (i = 0; i < include_count; i ++) {
        if (!ecs_is_alive(world, includes[i])) {
            continue;
        }

        const EcsScript *child = ecs_get(world, includes[i], EcsScript);
        if (!child || !child->error) {
            continue;
        }

        const ecs_script_ref_t *child_refs = ecs_vec_first(&child->observers);
        int32_t j, child_count = ecs_vec_count(&child->observers);
        for (j = 0; j < child_count; j ++) {
            if (!child_refs[j].is_resolve) {
                continue;
            }

            flecs_script_ref_ensure(&resolve_refs, &(ecs_script_ref_t){
                .entity = child_refs[j].entity,
                .name = child_refs[j].name,
                .component = child_refs[j].component,
                .is_has = child_refs[j].is_has
            })->is_resolve = true;
        }
    }

    if (!ecs_vec_count(&resolve_refs)) {
        ecs_script_ref_t *old_refs = ecs_vec_first(observers);
        int32_t old_count = ecs_vec_count(observers);
        for (i = 0; i < old_count; i ++) {
            if (old_refs[i].is_resolve) {
                ecs_script_ref_t *ref = ecs_vec_append_t(
                    NULL, &resolve_refs, ecs_script_ref_t);
                *ref = old_refs[i];
                ref->observer = 0;
            }
        }
    }

    flecs_script_update_ref_observers(
        world, script, 0, &resolve_refs, observers, false);

    ecs_vec_fini_t(NULL, &resolve_refs, ecs_script_ref_t);
}

void flecs_script_ref_observers_fini(
    ecs_vec_t *observers)
{
    int32_t i, count = ecs_vec_count(observers);
    ecs_script_ref_t *refs = ecs_vec_first(observers);
    for (i = 0; i < count; i ++) {
        if (refs[i].is_resolve || refs[i].is_query) {
            ecs_os_free(ECS_CONST_CAST(char*, refs[i].name));
        }
    }

    ecs_vec_fini_t(NULL, observers, ecs_script_ref_t);
}

void flecs_script_dyn_observers_clear(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_vec_t *observers)
{
    int32_t i, count = ecs_vec_count(observers);
    ecs_script_ref_t *refs = ecs_vec_first(observers);
    for (i = 0; i < count; i ++) {
        flecs_script_ref_observer_release(world, script, instance, &refs[i]);
    }

    flecs_script_ref_observers_fini(observers);
    ecs_vec_init_t(NULL, observers, ecs_script_ref_t, 0);
}

void flecs_script_ref_observers_clear(
    ecs_world_t *world,
    ecs_vec_t *observers)
{
    flecs_script_dyn_observers_clear(world, 0, 0, observers);
}

void flecs_script_refs_import(
    ecs_world_t *world)
{
    ECS_TAG_DEFINE(world, EcsScriptUpdateEvent);

    ecs_observer(world, {
        .entity = ecs_entity(world, { .name = "ScriptUpdateObserver" }),
        .query.terms = {{ .id = EcsAny }},
        .events = { EcsScriptUpdateEvent },
        .callback = flecs_script_on_update_event
    });
}

#endif
