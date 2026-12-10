/**
 * @file addons/script/eval/visit_for.c
 * @brief For statement (range and array/vector/map iteration).
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"

void flecs_script_for_prepare(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state)
{
    ecs_os_zeromem(state);
    state->for_slot = v->for_slot;
    state->outer_key = v->for_key;
    state->for_input = v->for_input;
    state->for_internal = v->for_internal;
    state->force = v->force;
    state->run_all = v->run_all;

    if (node->for_slot >= 0 &&
        node->for_slot < ecs_vec_count(&v->state->for_slots))
    {
        ecs_script_for_slot_t *slot = ecs_vec_get_t(
            &v->state->for_slots, ecs_script_for_slot_t, node->for_slot);
        slot->scope_slot = node->scope->scope_slot;
    }
}

void flecs_script_for_begin(
    ecs_script_eval_visitor_t *v,
    const ecs_script_for_t *node)
{
    v->for_slot = node->for_slot;
    if (node->sequential) {
        v->run_all = true;
        v->for_input |= node->node.input;
        v->for_internal.bits |= node->node.internal.bits;
        if (!v->for_internal.ext) {
            v->for_internal.ext = node->node.internal.ext;
        }
    } else if (flecs_script_eval_force(v, &node->node, false)) {
        v->run_all = true;
    }
}

static bool flecs_script_for_order_stale(
    const ecs_script_for_slot_t *slot,
    ecs_entity_t entity,
    int32_t visit)
{
    if (!slot) {
        return false;
    }

    const ecs_script_for_entry_t *entry = ecs_map_get_deref(
        &slot->entries, ecs_script_for_entry_t, entity);
    return entry && entry->visit != visit;
}

static bool flecs_script_for_order_matches(
    const ecs_entity_t *children,
    int32_t child_count,
    const ecs_entity_t *order,
    int32_t count,
    const ecs_script_for_slot_t *slot,
    int32_t visit)
{
    int32_t i, k = 0;
    for (i = 0; i < child_count; i ++) {
        if (children[i] == order[0]) {
            break;
        }
    }

    if ((child_count - i) >= count && !ecs_os_memcmp(&children[i], order,
        ECS_SIZEOF(ecs_entity_t) * count))
    {
        return true;
    }

    for (; i < child_count && k < count; i ++) {
        if (children[i] == order[k]) {
            k ++;
        } else if (!flecs_script_for_order_stale(slot, children[i], visit)) {
            return false;
        }
    }

    return k == count;
}

static void flecs_script_for_order_apply(
    ecs_world_t *world,
    ecs_entity_t parent,
    const ecs_entity_t *order,
    int32_t count,
    const ecs_script_for_slot_t *slot,
    int32_t visit)
{
    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_childof(parent));
    if (!cr || !(cr->flags & EcsIdOrderedChildren)) {
        return;
    }

    ecs_vec_t *vec = &cr->pair->ordered_children;
    const ecs_entity_t *children = ecs_vec_first_t(vec, ecs_entity_t);
    int32_t i, child_count = ecs_vec_count(vec);
    if (!child_count || flecs_script_for_order_matches(
        children, child_count, order, count, slot, visit))
    {
        return;
    }

    ecs_map_t members;
    ecs_map_init(&members, &world->allocator);
    for (i = 0; i < count; i ++) {
        ecs_map_ensure(&members, order[i])[0] = 1;
    }

    ecs_entity_t *result = flecs_alloc_n(
        &world->allocator, ecs_entity_t, child_count);
    int32_t anchor = -1, other = 0;
    for (i = 0; i < child_count; i ++) {
        ecs_map_val_t *member = ecs_map_get(&members, children[i]);
        if (member) {
            member[0] = 2;
            if (anchor == -1) {
                anchor = other;
            }
        } else {
            result[other ++] = children[i];
        }
    }

    if (anchor != -1) {
        int32_t member_count = child_count - other;
        ecs_os_memmove_n(&result[anchor + member_count], &result[anchor],
            ecs_entity_t, other - anchor);

        int32_t m = anchor;
        for (i = 0; i < count; i ++) {
            ecs_map_val_t *member = ecs_map_get(&members, order[i]);
            if (member[0] == 2) {
                result[m ++] = order[i];
                member[0] = 3;
            }
        }

        ecs_assert(m == anchor + member_count, ECS_INTERNAL_ERROR, NULL);

        if (ecs_os_memcmp(result, children,
            ECS_SIZEOF(ecs_entity_t) * child_count))
        {
            ecs_set_child_order(world, parent, result, child_count);
        }
    }

    flecs_free_n(&world->allocator, ecs_entity_t, child_count, result);
    ecs_map_fini(&members);
}

void flecs_script_for_order_add(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t entity)
{
    flecs_script_for_state_t *state = v->for_order;
    if (v->parent != state->order_parent) {
        return;
    }

    ecs_vec_t *vec = &state->order;
    if (vec->count < vec->size) {
        ((ecs_entity_t*)vec->array)[vec->count ++] = entity;
    } else {
        ecs_vec_append_t(NULL, vec, ecs_entity_t)[0] = entity;
    }
}

void flecs_script_for_order_begin(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state)
{
    ecs_entity_t parent = v->parent;
    state->prev_order = v->for_order;
    if (!parent || (v->for_order && v->for_order->order_parent == parent)) {
        return;
    }

    ecs_world_t *world = v->world;
    if (ecs_is_stage(world) ||
        (world->flags & (EcsWorldReadonly|EcsWorldMultiThreaded)))
    {
        return;
    }

    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_childof(parent));
    if (!cr || (cr->flags & (EcsIdOrderedChildren|EcsIdPrefabChildren)) !=
        EcsIdOrderedChildren)
    {
        return;
    }

    int32_t expect = 0;
    if (state->kind == FlecsScriptForArray ||
        state->kind == FlecsScriptForVector)
    {
        expect = state->count;
    } else if (state->kind == FlecsScriptForRange) {
        expect = state->count - state->from;
    }

    state->order_parent = parent;
    state->order_slot = node->for_slot;
    ecs_vec_init_t(NULL, &state->order, ecs_entity_t,
        expect > 0 ? expect : 0);
    v->for_order = state;
}

void flecs_script_for_order_end(
    ecs_script_eval_visitor_t *v,
    flecs_script_for_state_t *state)
{
    v->for_order = state->prev_order;
    if (!state->order_parent) {
        return;
    }

    int32_t count = ecs_vec_count(&state->order);
    if (count > 1 && ecs_is_alive(v->world, state->order_parent)) {
        const ecs_script_for_slot_t *slot = NULL;
        if (state->order_slot >= 0 &&
            state->order_slot < ecs_vec_count(&v->state->for_slots))
        {
            slot = ecs_vec_get_t(&v->state->for_slots,
                ecs_script_for_slot_t, state->order_slot);
        }

        flecs_script_for_order_apply(v->world, state->order_parent,
            ecs_vec_first_t(&state->order, ecs_entity_t), count,
            slot, v->visit);
    }

    ecs_vec_fini_t(NULL, &state->order, ecs_entity_t);
    state->order_parent = 0;
}

static int flecs_script_for_query_init(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state)
{
    const ecs_query_t *q = node->query->query;
    if (!q) {
        flecs_script_eval_error(v, node,
            "query '%s' is not initialized", node->query->name);
        return -1;
    }

    state->kind = FlecsScriptForQuery;
    state->elem_var = -1;
    state->key_var = -1;
    state->index_var = -1;
    state->entity_var = -1;

    int32_t field_count = flecs_script_query_data_fields(q, NULL);
    int32_t var_count = node->loop_var_count;
    if (var_count != field_count && var_count != field_count + 1) {
        if (field_count) {
            flecs_script_eval_error(v, node,
                "query '%s' has %d data field%s: expected %d or %d loop "
                "variables (the first one being the matched entity), got %d",
                node->query->name, field_count, field_count == 1 ? "" : "s",
                field_count, field_count + 1, var_count);
        } else {
            flecs_script_eval_error(v, node,
                "query '%s' has no data fields: expected 1 loop variable "
                "for the matched entity, got %d", node->query->name,
                var_count);
        }
        return -1;
    }

    int8_t fields[FLECS_TERM_COUNT_MAX];
    flecs_script_query_data_fields(q, fields);

    int32_t i = 0, f;
    if (var_count == field_count + 1) {
        state->entity_var = 0;
        state->var_types[i ++] = ecs_id(ecs_entity_t);
    }

    for (f = 0; f < field_count; f ++) {
        ecs_id_t id = q->ids[fields[f]];
        ecs_entity_t type = ecs_get_typeid(v->world, id);
        if (!type || !ecs_get_type_info(v->world, type)) {
            flecs_script_eval_error(v, node,
                "cannot bind field %d of query '%s' to loop variable '%s': "
                "id '%s' has no type", fields[f] + 1, node->query->name,
                node->loop_vars[i], flecs_errstr(ecs_id_str(v->world, id)));
            return -1;
        }

        state->var_types[i ++] = type;
    }

    return 0;
}

int flecs_script_for_query_iter(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state)
{
    ecs_world_t *world = v->world;
    const ecs_query_t *q = node->query->query;
    ecs_script_var_t *var = ecs_script_vars_from_sp(v->vars, node->query_sp);
    if (!var || var->value.type != ecs_id(EcsScriptQuery)) {
        flecs_script_eval_error(v, node,
            "query '%s' is not declared", node->query->name);
        return -1;
    }

    flecs_script_for_query_t *qs = ecs_os_calloc_t(flecs_script_for_query_t);
    state->query = qs;
    qs->field_count = flecs_script_query_data_fields(q, qs->fields);

    int32_t f;
    for (f = 0; f < qs->field_count; f ++) {
        int32_t var_index = f + (state->entity_var == 0);
        qs->ti[f] = ecs_get_type_info(world, state->var_types[var_index]);
        ecs_assert(qs->ti[f] != NULL, ECS_INTERNAL_ERROR, NULL);
    }

    qs->active = flecs_script_query_iter(var->value.ptr, &qs->it);
    return 0;
}

void flecs_script_for_fini(
    ecs_script_eval_visitor_t *v,
    flecs_script_for_state_t *state)
{
    flecs_script_for_query_t *qs = state->query;
    if (qs) {
        if (qs->active) {
            ecs_iter_fini(&qs->it);
        }

        int32_t f;
        for (f = 0; f < qs->field_count; f ++) {
            if (qs->defaults[f]) {
                flecs_type_info_dtor(qs->defaults[f], 1, qs->ti[f]);
                ecs_os_free(qs->defaults[f]);
            }
        }

        ecs_os_free(qs->entities);
        ecs_os_free(qs);
        state->query = NULL;
    }

    if (state->collection.type) {
        ecs_ptr_free(v->world, state->collection.type, state->collection.ptr);
        state->collection.type = 0;
    }
}

int flecs_script_for_init(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state,
    const ecs_value_t *collection)
{
    if (node->query) {
        return flecs_script_for_query_init(v, node, state);
    }

    ecs_entity_t key_type = 0, elem_type = ecs_id(ecs_i32_t);
    if (collection) {
        ecs_entity_t type = collection->type;
        const EcsType *type_ptr = ecs_get(v->world, type, EcsType);
        switch(type_ptr ? type_ptr->kind : EcsPrimitiveType) {
        case EcsArrayType: {
            const EcsArray *array = ecs_get(v->world, type, EcsArray);
            ecs_assert(array != NULL, ECS_INTERNAL_ERROR, NULL);
            state->kind = FlecsScriptForArray;
            state->elems = collection->ptr;
            state->count = array->count;
            elem_type = array->type;
            break;
        }
        case EcsVectorType: {
            const EcsVector *vector = ecs_get(v->world, type, EcsVector);
            ecs_assert(vector != NULL, ECS_INTERNAL_ERROR, NULL);
            state->kind = FlecsScriptForVector;
            if (collection->ptr) {
                state->elems = ecs_vec_first(collection->ptr);
                state->count = ecs_vec_count(collection->ptr);
            }

            elem_type = vector->type;
            break;
        }
        case EcsMapType: {
            const EcsMap *map = ecs_get(v->world, type, EcsMap);
            ecs_assert(map != NULL, ECS_INTERNAL_ERROR, NULL);
            state->kind = FlecsScriptForMap;
            if (collection->ptr) {
                state->map_it = ecs_map_iter(collection->ptr);
            }

            key_type = map->key_type;
            elem_type = map->type;
            break;
        }
        default:
            flecs_script_eval_error(v, node,
                "for loop cannot iterate value of type '%s': "
                "not an array, vector or map",
                flecs_errstr(ecs_get_path(v->world, type)));
            return -1;
        }
    }

    bool map = state->kind == FlecsScriptForMap;
    int32_t var_count = node->loop_var_count;
    if (var_count > (map ? 3 : 2)) {
        if (state->kind == FlecsScriptForRange) {
            flecs_script_eval_error(v, node,
                "too many loop variables for range "
                "(expected 'value' or '(index, value)')");
        } else if (map) {
            flecs_script_eval_error(v, node,
                "too many loop variables for map (expected 'elem', "
                "'(key, elem)' or '(key, index, elem)')");
        } else {
            flecs_script_eval_error(v, node,
                "too many loop variables for %s "
                "(expected 'elem' or '(index, elem)')",
                state->kind == FlecsScriptForArray ? "array" : "vector");
        }

        return -1;
    }

    const ecs_type_info_t *elem_ti = ecs_get_type_info(v->world, elem_type);
    if (!elem_ti) {
        flecs_script_eval_error(v, node,
            "for loop element type is not a valid type");
        return -1;
    }

    state->elem_size = elem_ti->size;
    state->entity_key = (state->kind == FlecsScriptForArray ||
        state->kind == FlecsScriptForVector) &&
            elem_type == ecs_id(ecs_entity_t);

    int32_t i = 0;
    state->key_var = state->index_var = -1;
    if (map && var_count >= 2) {
        const ecs_type_info_t *key_ti = ecs_get_type_info(v->world, key_type);
        ecs_assert(key_ti != NULL, ECS_INTERNAL_ERROR, NULL);
        state->key_size = key_ti->size;
        state->var_types[i] = key_type;
        state->key_var = i ++;
    }

    if (var_count == (map ? 3 : 2)) {
        state->var_types[i] = ecs_id(ecs_i32_t);
        state->index_var = i ++;
    }

    state->var_types[i] = elem_type;
    state->elem_var = i;
    return 0;
}

int flecs_script_for_declare_vars(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state,
    bool alloc_elem)
{
    v->vars = flecs_script_vars_push(v->vars, &v->r->stack, v->r->allocator);
    ecs_script_vars_set_size(v->vars, node->loop_var_count);
    state->vars = v->vars;
    state->var_base = 0;

    int32_t i;
    for (i = 0; i < node->loop_var_count; i ++) {
        const char *name = node->loop_vars[i];
        ecs_script_var_t *var = ecs_script_vars_declare(v->vars, name);
        if (!var) {
            flecs_script_eval_error(v, node,
                "duplicate loop variable '%s'", name);
            goto error;
        }

        var->value.type = state->var_types[i];
        if (state->kind == FlecsScriptForQuery) {
            var->type_info = ecs_get_type_info(v->world, var->value.type);
            continue;
        }

        if (!alloc_elem && i == state->elem_var) {
            continue;
        }

        const ecs_type_info_t *ti = ecs_get_type_info(
            v->world, var->value.type);
        if (!ti) {
            flecs_script_eval_error(v, node,
                "invalid type for loop variable '%s'", name);
            goto error;
        }

        var->value.ptr = flecs_stack_calloc(
            &v->r->stack, ti->size, ti->alignment);
        var->type_info = ti;
        var->owned = true;
    }

    return 0;
error:
    v->vars = ecs_script_vars_pop(v->vars);
    return -1;
}

static int flecs_script_for_enter(
    ecs_script_eval_visitor_t *v,
    ecs_script_for_t *node,
    flecs_script_for_state_t *state)
{
    flecs_script_for_prepare(v, node, state);

    if (node->query) {
    } else if (!node->expr) {
        ecs_value_t from = { .type = ecs_id(ecs_i32_t), .ptr = &state->from };
        ecs_value_t to = { .type = ecs_id(ecs_i32_t), .ptr = &state->count };
        if (flecs_script_eval_expr(v, &node->from, &from) ||
            flecs_script_eval_expr(v, &node->to, &to))
        {
            return -1;
        }
    } else if (flecs_script_eval_expr(v, &node->expr, &state->collection)) {
        return -1;
    }

    if (flecs_script_for_init(v, node, state,
            node->expr && !node->query ? &state->collection : NULL) ||
        (node->query && flecs_script_for_query_iter(v, node, state)) ||
        flecs_script_for_declare_vars(v, node, state,
            state->kind == FlecsScriptForRange))
    {
        flecs_script_for_fini(v, state);
        return -1;
    }

    flecs_script_for_begin(v, node);
    flecs_script_for_order_begin(v, node, state);
    return 0;
}

static void* flecs_script_for_query_field(
    flecs_script_for_query_t *qs,
    int32_t f)
{
    ecs_iter_t *it = &qs->it;
    int8_t field = qs->fields[f];
    const ecs_type_info_t *ti = qs->ti[f];
    const void *ptr = NULL;
    if (ecs_field_is_set(it, field) &&
        ecs_field_size(it, field) == (size_t)ti->size)
    {
        ecs_entity_t src = ecs_field_src(it, field);
        if (!src) {
            src = qs->entity;
        }

        if (src && ecs_is_alive(it->world, src)) {
            ptr = ecs_get_id(it->world, src, ecs_field_id(it, field));
        }
    }

    if (!ptr) {
        if (!qs->defaults[f]) {
            qs->defaults[f] = ecs_os_malloc(ti->size);
            flecs_type_info_ctor(qs->defaults[f], 1, ti);
        }

        ptr = qs->defaults[f];
    }

    return ECS_CONST_CAST(void*, ptr);
}

static bool flecs_script_for_query_next(
    flecs_script_for_state_t *state)
{
    flecs_script_for_query_t *qs = state->query;
    if (!qs) {
        return false;
    }

    do {
        while (qs->row >= qs->count) {
            if (!qs->active || !ecs_query_next(&qs->it)) {
                qs->active = false;
                return false;
            }

            qs->row = 0;
            qs->count = qs->it.count ? qs->it.count : 1;
            if (qs->it.count) {
                if (qs->entities_size < qs->it.count) {
                    qs->entities = ecs_os_realloc_n(
                        qs->entities, ecs_entity_t, qs->it.count);
                    qs->entities_size = qs->it.count;
                }

                ecs_os_memcpy_n(qs->entities, qs->it.entities,
                    ecs_entity_t, qs->it.count);
            }
        }

        qs->entity = qs->it.count ? qs->entities[qs->row] : 0;
        qs->row ++;
    } while (qs->entity && !ecs_is_alive(qs->it.world, qs->entity));

    ecs_script_var_t *vars = &((ecs_script_var_t*)
        state->vars->vars.array)[state->var_base];
    int32_t f, var = 0;
    if (state->entity_var == 0) {
        vars[var ++].value.ptr = &qs->entity;
    }

    for (f = 0; f < qs->field_count; f ++) {
        vars[var ++].value.ptr = flecs_script_for_query_field(qs, f);
    }

    state->key = flecs_script_for_key(state->outer_key,
        qs->entity ? qs->entity : (uint64_t)state->index);
    state->index ++;
    return true;
}

bool flecs_script_for_next(
    flecs_script_for_state_t *state)
{
    if (state->kind == FlecsScriptForQuery) {
        return flecs_script_for_query_next(state);
    }

    ecs_script_var_t *vars = &((ecs_script_var_t*)
        state->vars->vars.array)[state->var_base];
    ecs_script_var_t *elem = &vars[state->elem_var];
    int32_t i = state->index;
    uint64_t key = (uint64_t)i;

    switch(state->kind) {
    case FlecsScriptForRange: {
        int32_t value = state->from + i;
        if (value >= state->count) {
            return false;
        }

        *(int32_t*)elem->value.ptr = value;
        key = (uint64_t)(int64_t)value;
        break;
    }
    case FlecsScriptForArray:
    case FlecsScriptForVector:
        if (i >= state->count) {
            return false;
        }
        elem->value.ptr = ECS_OFFSET(state->elems, state->elem_size * i);
        elem->owned = false;
        if (state->entity_key && *(ecs_entity_t*)elem->value.ptr) {
            key = *(ecs_entity_t*)elem->value.ptr;
        }
        break;
    case FlecsScriptForQuery:
        return false;
    case FlecsScriptForMap:
        if (!ecs_map_next(&state->map_it)) {
            return false;
        }
        key = ecs_map_key(&state->map_it);
        if (state->key_var != -1) {
            ecs_os_memcpy(vars[state->key_var].value.ptr, &key,
                state->key_size);
        }

        if (state->elem_size > ECS_SIZEOF(ecs_map_val_t)) {
            elem->value.ptr = ecs_map_ptr(&state->map_it);
        } else {
            elem->value.ptr = &state->map_it.res[1];
        }

        elem->owned = false;
        break;
    }

    if (state->index_var != -1) {
        *(int32_t*)vars[state->index_var].value.ptr = i;
    }

    state->index = i + 1;
    state->key = flecs_script_for_key(state->outer_key, key);
    return true;
}

void flecs_script_eval_for_leave(
    ecs_script_eval_visitor_t *v,
    flecs_script_for_state_t *state)
{
    flecs_script_for_order_end(v, state);
    v->vars = ecs_script_vars_pop(v->vars);
    v->for_slot = state->for_slot;
    v->for_key = state->outer_key;
    v->for_input = state->for_input;
    v->for_internal = state->for_internal;
    v->force = state->force;
    v->run_all = state->run_all;
    flecs_script_for_fini(v, state);
}

int flecs_script_step_for(
    ecs_script_runner_t *r,
    flecs_script_frame_t *frame)
{
    ecs_script_eval_visitor_t *v = &r->v;
    ecs_script_for_t *node = (ecs_script_for_t*)frame->node;
    flecs_script_for_state_t *state = &frame->state.for_;

    if (frame->pc == 0) {
        if (flecs_script_for_enter(v, node, state)) {
            return -1;
        }

        frame->pc = 1;
    }

    if (flecs_script_for_next(state)) {
        v->for_key = state->key;
        flecs_script_scope_push(r, node->scope);
        return 0;
    }

    flecs_script_eval_for_leave(v, state);
    flecs_script_frame_pop(r);
    return 0;
}

#endif
