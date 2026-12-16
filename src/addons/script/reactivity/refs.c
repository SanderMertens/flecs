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

ecs_script_ref_t* flecs_script_ref_ensure(
    ecs_vec_t *refs,
    const ecs_script_ref_t *value)
{
    return flecs_script_ref_add(refs, value, false);
}

static void flecs_script_ref_eval(
    ecs_world_t *world,
    ecs_entity_t script,
    uint64_t input)
{
    EcsScript *s = ecs_get_mut(world, script, EcsScript);
    if (!s || !s->script || !input) {
        return;
    }

    ecs_script_impl_t *impl = flecs_script_impl(s->script);
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    ecs_script_runtime_t *pool = flecs_script_runtime_get(world);
    impl->refcount ++;
    impl->evaluating = true;
    impl->evaluating_inputs = input;

    ecs_script_runtime_t *runtime = flecs_script_runtime_acquire_call(pool);
    ecs_script_eval_desc_t desc = { .runtime = runtime };
    ecs_script_eval_result_t result = {0};
    ecs_entity_t prev_scope = ecs_set_scope(world, 0);
    ecs_vec_clear(&impl->run_refs);
    int rc = flecs_script_eval(s->script, &desc,
        ecs_pair_t(EcsScript, script), input, &result);
    ecs_set_scope(world, prev_scope);
    impl->evaluating = false;
    impl->evaluating_inputs = 0;
    s = ecs_is_alive(world, script)
        ? ecs_get_mut(world, script, EcsScript) : NULL;
    if (s && s->script == &impl->pub && !rc) {
        flecs_script_update_dyn_observers(world, script, 0,
            &impl->run_refs, &s->dyn_observers, input);
    }

    ecs_vec_clear(&impl->run_refs);
    if (s && s->code && ecs_os_strcmp(s->code, impl->pub.code)) {
        ecs_os_free(result.error);
    } else {
        flecs_script_report_error(
            world, script, impl->pub.name, rc != 0, result.error);
    }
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
    if (!runtime->include_depth && !runtime->resolving) {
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

static void flecs_script_ref_dispatch(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script,
    ecs_entity_t instance,
    uint64_t input)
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
        if (s->script && flecs_script_impl(s->script)->evaluating) {
            uint64_t active = flecs_script_impl(s->script)->evaluating_inputs;
            if (!active || !(input & ~active)) {
                return;
            }
        }
        if (instance && s->template_ && ecs_is_alive(world, instance)) {
            const EcsScriptTemplateRoot *root = ecs_get_pair(world,
                instance, EcsScriptTemplateRoot, script);
            if (root && root->evaluating && !(input & ~root->evaluating)) {
                return;
            }
        }
        if (!input && !s->template_ &&
            flecs_script_defer_resolve(world, script))
        {
            return;
        }

        if (ecs_is_stage(stage) || (world->flags & EcsWorldReadonly) ||
            flecs_script_runtime_get(world)->update_depth)
        {
            flecs_script_ref_enqueue(
                world, stage, script, instance, input, false);
            return;
        }
    }

    if (s->template_) {
        flecs_script_template_reeval(world, script, instance, input);
    } else if (s->script && flecs_script_impl(s->script)->evaluating) {
        return;
    } else if (input) {
        flecs_script_ref_eval(world, script, input);
    } else {
        flecs_script_resolve_run(world, script);
    }
}

static void flecs_script_ref_on_set(
    ecs_iter_t *it)
{
    ecs_script_ref_ctx_t *ctx = it->ctx;
    if (!ecs_map_is_init(&ctx->subscribers)) {
        flecs_script_ref_dispatch(
            it->world, it->stage, ctx->script, ctx->instance, ctx->input);
        return;
    }

    for (int32_t i = 0; i < it->count; i ++) {
        ecs_vec_t *subs = ecs_map_get_deref(&ctx->subscribers, ecs_vec_t,
            it->entities[i]);
        if (!subs) {
            continue;
        }
        ecs_script_ref_t *refs = ecs_vec_first(subs);
        for (int32_t j = 0; j < ecs_vec_count(subs); j ++) {
            flecs_script_ref_dispatch(it->world, it->stage, ctx->script,
                refs[j].instance, refs[j].input);
        }
    }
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

    flecs_script_ref_dispatch(it->world, it->stage, ctx->script, 0, 0);
}

void flecs_script_ref_enqueue(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script,
    ecs_entity_t instance,
    uint64_t input,
    bool instantiate)
{
    ecs_script_runtime_t *rt = flecs_script_runtime_get(world);
    ecs_script_pending_t entry = {
        .script = script,
        .instance = instance,
        .input = input,
        .depth = rt->template_depth,
        .instantiate = instantiate
    };

    uint64_t key_data[3] = {
        script, instance, ((uint64_t)(uint32_t)entry.depth << 1) | (input != 0)
    };
    uint64_t key = flecs_hash(key_data, ECS_SIZEOF(key_data));
    ecs_map_val_t *index = ecs_map_get(&rt->pending_index, key);
    if (index) {
        int32_t i = (int32_t)index[0];
        ecs_script_pending_t *cur = ecs_vec_get_t(
            &rt->pending, ecs_script_pending_t, i);
        if (i >= rt->pending_next && cur->script == script &&
            cur->instance == instance && cur->depth == entry.depth &&
            (cur->input != 0) == (input != 0))
        {
            cur->input |= input;
            cur->instantiate |= instantiate;
            return;
        }
    }

    ecs_map_ensure(&rt->pending_index, key)[0] =
        (ecs_map_val_t)ecs_vec_count(&rt->pending);
    ecs_vec_append_t(NULL, &rt->pending, ecs_script_pending_t)[0] = entry;

    if (rt->pending_marker || world->flush_depth || !stage ||
        (world->flags & EcsWorldReadonly) || (rt->update_depth && !instantiate))
    {
        return;
    }

    rt->pending_marker = true;
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = EcsScriptUpdateEvent,
        .entity = EcsAny
    });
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

static void flecs_script_pending_run(
    ecs_world_t *world,
    ecs_script_runtime_t *rt,
    int32_t from,
    bool instantiate_only)
{
    int32_t i, prev_depth = rt->template_depth;
    int32_t level = 0, next_level = INT32_MAX;
    int32_t prev_next = rt->pending_next, prev_start = rt->pending_start;
next:
    for (i = from; i < ecs_vec_count(&rt->pending); i ++) {
        ecs_script_pending_t *entry = ecs_vec_get_t(
            &rt->pending, ecs_script_pending_t, i);
        ecs_script_pending_t p = *entry;
        if (!p.script || (instantiate_only && !p.instantiate)) {
            continue;
        }

        if (!instantiate_only && p.instance && ecs_is_alive(world, p.instance)) {
            int32_t depth = ecs_get_depth(world, p.instance, EcsChildOf);
            if (depth > level) {
                next_level = depth < next_level ? depth : next_level;
                continue;
            }
        }

        entry->script = 0;
        rt->template_depth = p.depth;
        rt->pending_next = from;
        rt->pending_start = ecs_vec_count(&rt->pending);
        flecs_script_ref_dispatch(world, NULL, p.script, p.instance, p.input);
    }

    if (next_level != INT32_MAX) {
        level = next_level;
        next_level = INT32_MAX;
        goto next;
    }

    rt->pending_next = prev_next;
    rt->pending_start = prev_start;
    rt->template_depth = prev_depth;
}

void flecs_script_flush_pending(
    ecs_world_t *world)
{
    ecs_script_runtime_t *rt = world->stages[0]->runtime;
    if (!rt || !ecs_vec_count(&rt->pending) || (world->flags & EcsWorldReadonly)) {
        return;
    }

    if (rt->pending_active) {
        if (rt->template_depth) {
            flecs_script_pending_run(world, rt, rt->pending_start, true);
        }

        return;
    }

    rt->pending_active = true;
    if (rt->update_depth) {
        flecs_script_pending_run(world, rt, 0, true);
        rt->pending_active = false;
        return;
    }
    flecs_script_pending_run(world, rt, 0, false);

    ecs_vec_clear(&rt->pending);
    ecs_map_clear(&rt->pending_index);
    rt->pending_next = 0;
    rt->pending_start = 0;
    rt->pending_active = false;
}

static void flecs_script_ref_ctx_free(
    void *ptr)
{
    ecs_script_ref_ctx_t *ctx = ptr;
    if (ecs_map_is_init(&ctx->subscribers)) {
        ecs_map_iter_t it = ecs_map_iter(&ctx->subscribers);
        while (ecs_map_next(&it)) {
            ecs_vec_fini_t(NULL, ecs_map_ptr(&it), ecs_script_ref_t);
            ecs_os_free(ecs_map_ptr(&it));
        }
        ecs_map_fini(&ctx->subscribers);
    }
    ecs_os_free(ctx->name);
    ecs_os_free(ctx);
}

static ecs_entity_t flecs_script_ref_observer_init(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_observer_desc_t *desc,
    uint64_t input,
    const char *name)
{
    ecs_entity_t prev_scope = ecs_set_scope(world, script);

    ecs_script_ref_ctx_t *ctx = ecs_os_calloc_t(ecs_script_ref_ctx_t);
    ctx->script = script;
    ctx->instance = instance;
    ctx->name = name ? ecs_os_strdup(name) : NULL;
    ctx->input = input;

    desc->ctx = ctx;
    desc->ctx_free = flecs_script_ref_ctx_free;

    ecs_entity_t observer = ecs_observer_init(world, desc);
    if (!observer) {
        flecs_script_ref_ctx_free(ctx);
    }

    ecs_set_scope(world, prev_scope);

    return observer;
}

static ecs_entity_t flecs_script_create_ref_observer(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_script_ref_t *ref)
{
    ecs_observer_desc_t desc = {
        .events = { EcsOnSet },
        .callback = ref->is_resolve
            ? flecs_script_resolve_on_set
            : flecs_script_ref_on_set
    };

    const char *name = NULL;
    if (ref->is_resolve && ref->name) {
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
        if (!ref->entity && !ref->is_has) {
            desc.events[1] = EcsOnRemove;
            desc.query.flags |= EcsQueryDontKeepAlive;
        }
        if (ref->is_has) {
            desc.events[0] = EcsOnAdd;
            if (!ref->is_resolve) {
                desc.events[1] = EcsOnRemove;
            }
        }
    }

    return flecs_script_ref_observer_init(world, script, instance, &desc,
        ref->is_resolve ? 0 : ref->input, name);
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

static void flecs_script_ref_subscribe(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_script_ref_t *ref)
{
    if (!instance || !ref->entity) {
        ref->observer = flecs_script_create_ref_observer(
            world, script, instance, ref);
        return;
    }

    ecs_vec_t *shared = &ecs_get_mut(world, script, EcsScript)->dyn_observers;
    ecs_vec_init_if_t(shared, ecs_script_ref_t);
    ecs_script_ref_t *entry = flecs_script_ref_ensure(shared,
        &(ecs_script_ref_t){.component = ref->component, .is_has = ref->is_has});
    if (!entry->observer) {
        entry->observer = flecs_script_create_ref_observer(world, script, 0, entry);
    }
    ref->instance = instance;
    ref->observer = entry->observer;
    ecs_script_ref_ctx_t *ctx = ecs_observer_get(world, ref->observer)->ctx;
    ecs_map_init_if(&ctx->subscribers, NULL);
    ecs_vec_t *subs = ecs_map_ensure_alloc_t(
        &ctx->subscribers, ecs_vec_t, ref->entity);
    ecs_vec_init_if_t(subs, ecs_script_ref_t);
    ecs_vec_append_t(NULL, subs, ecs_script_ref_t)[0] = *ref;
}

static void flecs_script_ref_unsubscribe(
    ecs_world_t *world,
    ecs_script_ref_t *ref)
{
    if (!ref->observer || !ecs_is_alive(world, ref->observer)) {
        return;
    }
    if (ref->instance) {
        const ecs_observer_t *obs = ecs_observer_get(world, ref->observer);
        if (!obs) {
            return;
        }
        ecs_script_ref_ctx_t *ctx = obs->ctx;
        ecs_vec_t *subs = ecs_map_get_deref(
            &ctx->subscribers, ecs_vec_t, ref->entity);
        ecs_script_ref_t *refs = ecs_vec_first(subs);
        for (int32_t i = 0; i < ecs_vec_count(subs); i ++) {
            if (refs[i].instance == ref->instance &&
                refs[i].input == ref->input)
            {
                ecs_vec_remove_t(subs, ecs_script_ref_t, i);
                break;
            }
        }
        if (ecs_vec_count(subs)) {
            return;
        }
        ecs_vec_fini_t(NULL, subs, ecs_script_ref_t);
        ecs_map_remove_free(&ctx->subscribers, ref->entity);
        if (ecs_map_count(&ctx->subscribers)) {
            return;
        }
        EcsScript *s = ecs_is_alive(world, ctx->script)
            ? ecs_get_mut(world, ctx->script, EcsScript) : NULL;
        if (s) {
            refs = ecs_vec_first(&s->dyn_observers);
            for (int32_t i = 0; i < ecs_vec_count(&s->dyn_observers); i ++) {
                if (refs[i].observer == ref->observer) {
                    ecs_vec_remove_t(&s->dyn_observers, ecs_script_ref_t, i);
                    break;
                }
            }
        }
    }
    ecs_delete(world, ref->observer);
}

static void flecs_script_update_ref_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_vec_t *refs,
    ecs_vec_t *observers)
{
    ecs_vec_init_if_t(observers, ecs_script_ref_t);
    ecs_script_ref_t *new_refs = ecs_vec_first(refs);
    int32_t i, new_count = ecs_vec_count(refs);

    for (i = 0; i < new_count; i ++) {
        ecs_script_ref_t value = new_refs[i];
        value.name = value.is_resolve ? value.name : NULL;
        ecs_script_ref_t *old_refs = ecs_vec_first(observers);
        int32_t j, old_count = ecs_vec_count(observers);
        for (j = i; j < old_count; j ++) {
            if (old_refs[j].observer &&
                old_refs[j].input == value.input &&
                old_refs[j].is_resolve == value.is_resolve &&
                flecs_script_ref_matches(&old_refs[j], &value))
            {
                break;
            }
        }

        if (j == old_count) {
            flecs_script_ref_subscribe(world, script, instance, &value);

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
        flecs_script_ref_unsubscribe(world, &old_refs[i]);

        if (old_refs[i].is_resolve) {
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
    flecs_script_update_ref_observers(world, script, 0, refs, observers);
}

void flecs_script_record_dyn_ref(
    ecs_vec_t *run_refs,
    ecs_entity_t entity,
    ecs_id_t component,
    uint64_t input,
    bool is_has)
{
    flecs_script_ref_add(run_refs, &(ecs_script_ref_t){
        .entity = entity,
        .component = component,
        .input = input,
        .is_has = is_has
    }, true);
}

void ecs_function_read(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t entity,
    ecs_id_t id)
{
    if (ctx->reads && id) {
        flecs_script_record_dyn_ref(ctx->reads, entity, id, ctx->input, false);
    }
}

void ecs_function_read_has(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t entity,
    ecs_id_t id)
{
    if (ctx->reads && id) {
        flecs_script_record_dyn_ref(ctx->reads, entity, id, ctx->input, true);
    }
}

void ecs_function_read_children(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t parent)
{
    ecs_function_read(ctx, 0, ecs_pair_t(EcsIdentifier, EcsName));
    ecs_function_read_has(ctx, 0, ecs_childof(parent ? parent : EcsWildcard));
}

void ecs_function_read_query(
    const ecs_function_ctx_t *ctx,
    const char *expr)
{
    if (!ctx->reads || !expr) {
        return;
    }

    ecs_query_t *q = ecs_query(ctx->world, { .expr = expr });
    if (!q) {
        return;
    }

    for (int32_t i = 0; i < q->term_count; i ++) {
        const ecs_term_t *term = &q->terms[i];
        if (term->flags_ & EcsTermIsMember) {
            ecs_function_read(ctx, 0,
                ecs_get_parent(ctx->world, ECS_TERM_REF_ID(&term->first)));
        } else {
            ecs_function_read_has(ctx, 0, term->id);
        }
    }
    ecs_query_fini(q);
}

void flecs_script_update_dyn_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_vec_t *run_refs,
    ecs_vec_t *observers,
    uint64_t input)
{
    ecs_script_ref_t *new_refs = ecs_vec_first(run_refs);
    int32_t i, new_count = ecs_vec_count(run_refs);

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
        world, script, instance, &refs, observers);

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

    ecs_script_ref_t *keep = ecs_vec_first(observers);
    for (i = 0; i < ecs_vec_count(observers); i ++) {
        if (!keep[i].is_resolve) {
            flecs_script_ref_ensure(&resolve_refs, &keep[i]);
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
        world, script, 0, &resolve_refs, observers);

    ecs_vec_fini_t(NULL, &resolve_refs, ecs_script_ref_t);
}

void flecs_script_ref_observers_fini(
    ecs_vec_t *observers)
{
    int32_t i, count = ecs_vec_count(observers);
    ecs_script_ref_t *refs = ecs_vec_first(observers);
    for (i = 0; i < count; i ++) {
        if (refs[i].is_resolve) {
            ecs_os_free(ECS_CONST_CAST(char*, refs[i].name));
        }
    }

    ecs_vec_fini_t(NULL, observers, ecs_script_ref_t);
}

void flecs_script_ref_observers_clear(
    ecs_world_t *world,
    ecs_vec_t *observers)
{
    int32_t i, count = ecs_vec_count(observers);
    ecs_script_ref_t *refs = ecs_vec_first(observers);
    for (i = 0; i < count; i ++) {
        flecs_script_ref_unsubscribe(world, &refs[i]);
    }

    flecs_script_ref_observers_fini(observers);
    ecs_vec_init_t(NULL, observers, ecs_script_ref_t, 0);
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
