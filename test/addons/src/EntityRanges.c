#include <addons.h>

void EntityRanges_make_alive_recycled_id_w_generation(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *a = ecs_entity_range_new(world, 5000, 5999);
    const ecs_entity_range_t *b = ecs_entity_range_new(world, 6000, 6999);

    ecs_entity_range_set(world, a);
    ecs_entity_t e = ecs_new(world);
    test_uint(e, 5000);
    ecs_delete(world, e);

    ecs_entity_range_set(world, b);
    ecs_entity_t e1 = e | ((uint64_t)1 << 32);
    ecs_make_alive(world, e1);
    test_assert(ecs_is_alive(world, e1));

    ecs_entity_range_set(world, a);
    test_assert(ecs_is_alive(world, e1));

    ecs_entity_t n = ecs_new(world);
    test_uint(n, 5001);
    test_assert(ecs_is_alive(world, e1));

    ecs_fini(world);
}

void EntityRanges_make_alive_delete_recycled_id(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *a = ecs_entity_range_new(world, 5000, 5999);
    const ecs_entity_range_t *b = ecs_entity_range_new(world, 6000, 6999);

    ecs_entity_range_set(world, a);
    ecs_entity_t e = ecs_new(world);
    test_uint(e, 5000);
    ecs_delete(world, e);

    ecs_entity_range_set(world, b);
    ecs_entity_t e1 = e | ((uint64_t)1 << 32);
    ecs_make_alive(world, e1);
    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));

    ecs_entity_range_set(world, a);

    ecs_entity_t n1 = ecs_new(world);
    test_uint(n1, e | ((uint64_t)2 << 32));
    ecs_entity_t n2 = ecs_new(world);
    test_uint(n2, 5001);
    test_assert(ecs_is_alive(world, n1));
    test_assert(ecs_is_alive(world, n2));

    ecs_fini(world);
}

void EntityRanges_new_from_range_recycled_id_made_alive(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *a = ecs_entity_range_new(world, 5000, 5999);
    const ecs_entity_range_t *b = ecs_entity_range_new(world, 6000, 6999);

    ecs_entity_range_set(world, a);
    ecs_entity_t e = ecs_new(world);
    test_uint(e, 5000);
    ecs_delete(world, e);

    ecs_entity_range_set(world, b);
    ecs_entity_t e1 = e | ((uint64_t)1 << 32);
    ecs_make_alive(world, e1);

    ecs_entity_t n = ecs_new_from_range(world, a);
    test_uint(n, 5001);
    test_assert(ecs_is_alive(world, n));
    test_assert(ecs_is_alive(world, e1));

    ecs_fini(world);
}
