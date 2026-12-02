/**
 * @file addons/meta/type_support/array_ts.c
 * @brief Array type support.
 */

#include "type_support.h"

#ifdef FLECS_META

static void flecs_set_array(ecs_iter_t *it) {
    ecs_world_t *world = it->world;
    EcsArray *array = ecs_field(it, EcsArray, 0);

    int i, count = it->count;
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = it->entities[i];
        ecs_entity_t elem_type = array[i].type;
        int32_t elem_count = array[i].count;

        if (!elem_type) {
            ecs_err("array '%s' has no element type", ecs_get_name(world, e));
            continue;
        }

        if (elem_count <= 0) {
            ecs_err("array '%s' has invalid size", ecs_get_name(world, e));
            continue;
        }

        if (!ecs_is_alive(world, elem_type)) {
            ecs_err("array '%s' has invalid element type", ecs_get_name(world, e));
            continue;
        }

        flecs_meta_detect_cycles(world, elem_type, e);

        const EcsComponent *elem_ptr = ecs_get(world, elem_type, EcsComponent);
        if (!elem_ptr) {
            ecs_err("array '%s' has invalid element type", ecs_get_name(world, e));
            continue;
        }

        if (!ecs_get_type_info(world, elem_type)) {
            ecs_err("array '%s' element type has no type info", ecs_get_name(world, e));
            continue;
        }

        if ((int64_t)elem_ptr->size * elem_count > INT32_MAX) {
            ecs_err("array '%s' is too large", ecs_get_name(world, e));
            continue;
        }

        if (flecs_init_type(it->stage, e, EcsArrayType, 
            elem_ptr->size * elem_count, elem_ptr->alignment)) 
        {
            continue;
        }
    }
}

static void flecs_set_vector(ecs_iter_t *it) {
    ecs_world_t *world = it->world;
    EcsVector *array = ecs_field(it, EcsVector, 0);

    int i, count = it->count;
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = it->entities[i];
        ecs_entity_t elem_type = array[i].type;

        if (!elem_type) {
            ecs_err("vector '%s' has no element type", ecs_get_name(world, e));
            continue;
        }

        if (!ecs_is_alive(world, elem_type)) {
            ecs_err("vector '%s' has invalid element type", ecs_get_name(world, e));
            continue;
        }

        if (!ecs_get(world, elem_type, EcsComponent)) {
            ecs_err("vector '%s' has invalid element type", ecs_get_name(world, e));
            continue;
        }

        if (!ecs_get_type_info(world, elem_type)) {
            ecs_err("vector '%s' element type has no type info", ecs_get_name(world, e));
            continue;
        }

        if (flecs_init_type_t(it->stage, e, EcsVectorType, ecs_vec_t)) {
            continue;
        }
    }
}

ecs_entity_t ecs_array_init(
    ecs_world_t *world,
    const ecs_array_desc_t *desc)
{
    ecs_suspend_readonly_state_t rs;
    world = flecs_suspend_readonly(world, &rs);

    ecs_entity_t t = desc->entity;
    if (!t) {
        t = ecs_new_low_id(world);
    }

    ecs_set(world, t, EcsArray, {
        .type = desc->type,
        .count = desc->count
    });

    flecs_resume_readonly(world, &rs);

    return t;
}

ecs_entity_t ecs_vector_init(
    ecs_world_t *world,
    const ecs_vector_desc_t *desc)
{
    ecs_suspend_readonly_state_t rs;
    world = flecs_suspend_readonly(world, &rs);

    ecs_entity_t t = desc->entity;
    if (!t) {
        t = ecs_new_low_id(world);
    }

    ecs_set(world, t, EcsVector, {
        .type = desc->type
    });

    flecs_resume_readonly(world, &rs);

    return t;
}

void flecs_meta_array_init(
    ecs_world_t *world)
{
    ecs_entity_t array = ecs_entity(world, { .id = ecs_id(EcsArray),
        .name = "array", .symbol = "EcsArray" });
    ecs_add_pair(world, array, EcsOnInstantiate, EcsDontInherit);
    ecs_component(world, {
        .entity = array,
        .type.size = sizeof(EcsArray),
        .type.alignment = ECS_ALIGNOF(EcsArray)
    });

    ecs_entity_t vector = ecs_entity(world, { .id = ecs_id(EcsVector),
        .name = "vector", .symbol = "EcsVector" });
    ecs_add_pair(world, vector, EcsOnInstantiate, EcsDontInherit);
    ecs_component(world, {
        .entity = vector,
        .type.size = sizeof(EcsVector),
        .type.alignment = ECS_ALIGNOF(EcsVector)
    });

    ecs_observer(world, {
        .query.terms[0] = { .id = ecs_id(EcsArray) },
        .events = {EcsOnSet},
        .callback = flecs_set_array,
        .global_observer = true
    });

    ecs_observer(world, {
        .query.terms[0] = { .id = ecs_id(EcsVector) },
        .events = {EcsOnSet},
        .callback = flecs_set_vector,
        .global_observer = true
    });
}

#endif
