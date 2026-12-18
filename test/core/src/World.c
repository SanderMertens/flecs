#include <core.h>
#include <stdlib.h>

void World_setup(void) {
    ecs_log_set_level(-3);
}

static void Move(ecs_iter_t *it) {
    Position *pos = ecs_field(it, Position, 0);
    Velocity *vel = ecs_field(it, Velocity, 1);
    probe_iter(it);

    int row;
    for (row = 0; row < it->count; row ++) {
        Position *p = &pos[row];
        Velocity *v = &vel[row];
        p->x += v->x * it->delta_time;
        p->y += v->y * it->delta_time;
    }
}

void World_progress_w_0(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Position);
    ecs_add(world, e1, Velocity);

    ECS_SYSTEM(world, Move, EcsOnUpdate, Position, Velocity);

    Probe ctx = {0};
    ecs_set_ctx(world, &ctx, NULL);

    ecs_set(world, e1, Position, {0, 0});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_progress(world, 0);

    test_int(ctx.count, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.system, Move);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.s[0][1], 0);

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_assert(p->x != 0);
    test_assert(p->y != 0);

    ecs_fini(world);
}

void World_progress_w_t(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Position);
    ecs_add(world, e1, Velocity);

    ECS_SYSTEM(world, Move, EcsOnUpdate, Position, Velocity);

    Probe ctx = {0};
    ecs_set_ctx(world, &ctx, NULL);

    ecs_set(world, e1, Position, {0, 0});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_progress(world, 2);

    test_int(ctx.count, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.system, Move);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.s[0][1], 0);

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 2);
    test_int(p->y, 4);

    ecs_fini(world);
}

void World_range_add_existing_staged(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert(e < 1000);

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 1500);
    ecs_entity_range_set(world, range);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add(stage, e, Velocity);
    ecs_readonly_end(world);

    ecs_fini(world);
}

void World_range_add_in_range_staged(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 500, 1000);
    ecs_entity_range_set(world, range);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e == 500);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add(stage, e, Velocity);
    ecs_readonly_end(world);

    ecs_fini(world);
}

void World_range_get(void) {
    ecs_world_t *world = ecs_mini();

    test_assert(ecs_entity_range_get(world) == NULL);

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    const ecs_entity_range_t *default_range = ecs_entity_range_get(world);
    test_assert(default_range != NULL);
    test_assert(default_range != range_a);
    test_assert(default_range != range_b);
    test_uint(default_range->min, 1);
    test_uint(default_range->max, 999);

    ecs_entity_range_set(world, range_a);
    test_assert(ecs_entity_range_get(world) == range_a);

    ecs_entity_range_set(world, range_b);
    test_assert(ecs_entity_range_get(world) == range_b);

    ecs_entity_range_set(world, range_a);
    test_assert(ecs_entity_range_get(world) == range_a);

    ecs_fini(world);
}

void World_range_recycled_in_range(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 5000, 10000);
    ecs_entity_range_set(world, range);

    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 5000);

    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 5001);

    ecs_delete(world, e1);

    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 5000);
    test_assert(e3 != e1);

    ecs_fini(world);
}

void World_range_switch_preserves_recycled(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_delete(world, e1);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 3000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 1000);
    test_assert(e3 != e1);

    ecs_fini(world);
}

void World_range_no_cross_recycle(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_delete(world, e1);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 3000);

    ecs_fini(world);
}

void World_range_delete_outside_range(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e_a = ecs_new(world);
    test_uint((uint32_t)e_a, 1000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e_b = ecs_new(world);
    test_uint((uint32_t)e_b, 3000);

    ecs_delete(world, e_a);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e_a2 = ecs_new(world);
    test_uint((uint32_t)e_a2, 1000);
    test_assert(e_a2 != e_a);

    ecs_fini(world);
}

void World_range_multiple_switches(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t a1 = ecs_new(world);
    ecs_entity_t a2 = ecs_new(world);
    test_uint((uint32_t)a1, 1000);
    test_uint((uint32_t)a2, 1001);
    ecs_delete(world, a1);
    ecs_delete(world, a2);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t b1 = ecs_new(world);
    ecs_entity_t b2 = ecs_new(world);
    test_uint((uint32_t)b1, 3000);
    test_uint((uint32_t)b2, 3001);
    ecs_delete(world, b1);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t a3 = ecs_new(world);
    ecs_entity_t a4 = ecs_new(world);
    test_assert((uint32_t)a3 >= 1000 && (uint32_t)a3 <= 1001);
    test_assert((uint32_t)a4 >= 1000 && (uint32_t)a4 <= 1001);
    test_assert((uint32_t)a3 != (uint32_t)a4);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t b3 = ecs_new(world);
    test_uint((uint32_t)b3, 3000);
    test_assert(b3 != b1);

    ecs_entity_t b4 = ecs_new(world);
    test_uint((uint32_t)b4, 3002);

    ecs_fini(world);
}

void World_range_unbounded(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 0);
    ecs_entity_range_set(world, range);

    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 1001);

    ecs_delete(world, e1);

    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 1000);
    test_assert(e3 != e1);

    ecs_entity_t e4 = ecs_new(world);
    test_uint((uint32_t)e4, 1002);

    ecs_fini(world);
}

void World_range_delete_outside_all_ranges(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t pre = ecs_new(world);
    test_assert(pre != 0);

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 5000, 6000);
    ecs_entity_range_set(world, range);

    ecs_delete(world, pre);

    ecs_entity_t e = ecs_new(world);
    test_uint((uint32_t)e, 5000);

    ecs_fini(world);
}

void World_range_set_clears_pre_existing_not_alive(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 5000, 6000);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_delete(world, e1);
    ecs_delete(world, e2);

    ecs_entity_range_set(world, range);

    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 5000);

    ecs_fini(world);
}

void World_range_three_ranges_binary_search(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);
    const ecs_entity_range_t *range_c = ecs_entity_range_new(world, 5000, 6000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t ea = ecs_new(world);
    test_uint((uint32_t)ea, 1000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t eb = ecs_new(world);
    test_uint((uint32_t)eb, 3000);

    ecs_entity_range_set(world, range_c);
    ecs_entity_t ec = ecs_new(world);
    test_uint((uint32_t)ec, 5000);

    ecs_delete(world, ea);
    ecs_delete(world, eb);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t ea2 = ecs_new(world);
    test_uint((uint32_t)ea2, 1000);
    test_assert(ea2 != ea);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t eb2 = ecs_new(world);
    test_uint((uint32_t)eb2, 3000);
    test_assert(eb2 != eb);

    ecs_entity_range_set(world, range_c);
    ecs_entity_t ec2 = ecs_new(world);
    test_uint((uint32_t)ec2, 5001);

    ecs_fini(world);
}

void World_range_set_same_range(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 2000);
    ecs_entity_range_set(world, range);

    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_delete(world, e1);

    ecs_entity_range_set(world, range);

    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 1000);
    test_assert(e2 != e1);

    ecs_fini(world);
}

void World_range_bulk_new(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    test_uint((uint32_t)e2, 1001);
    test_uint((uint32_t)e3, 1002);
    ecs_delete(world, e1);
    ecs_delete(world, e2);

    ecs_entity_range_set(world, range_b);
    const ecs_entity_t *bulk = ecs_bulk_new(world, Position, 3);
    test_assert(bulk != NULL);
    test_uint((uint32_t)bulk[0], 3000);
    test_uint((uint32_t)bulk[1], 3001);
    test_uint((uint32_t)bulk[2], 3002);

    ecs_fini(world);
}

void World_range_delete_w_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t ea = ecs_insert(world, ecs_value(Position, {1, 2}));
    test_uint((uint32_t)ea, 1000);
    ecs_add(world, ea, Velocity);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t eb = ecs_insert(world, ecs_value(Position, {3, 4}));
    test_uint((uint32_t)eb, 3000);

    ecs_delete(world, ea);
    test_assert(!ecs_is_alive(world, ea));

    ecs_entity_range_set(world, range_a);
    ecs_entity_t ea2 = ecs_new(world);
    test_uint((uint32_t)ea2, 1000);
    test_assert(ea2 != ea);

    test_assert(!ecs_has(world, ea2, Position));
    test_assert(!ecs_has(world, ea2, Velocity));

    ecs_fini(world);
}

void World_range_recycle_then_fresh(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 2000);
    ecs_entity_range_set(world, range);

    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_delete(world, e1);

    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 1000);
    test_assert(e2 != e1);

    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 1001);

    ecs_entity_t e4 = ecs_new(world);
    test_uint((uint32_t)e4, 1002);

    ecs_fini(world);
}

void World_range_delete_recycled_same_range(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 2000);
    ecs_entity_range_set(world, range);

    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_delete(world, e1);

    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 1000);
    test_assert(e2 != e1);

    ecs_delete(world, e2);

    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 1000);
    test_assert(e3 != e2);
    test_assert(e3 != e1);

    ecs_delete(world, e3);
    ecs_entity_t e4 = ecs_new(world);
    test_uint((uint32_t)e4, 1000);
    test_assert(e4 != e3);

    ecs_fini(world);
}

void World_range_invalid_max_lt_min(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    test_expect_abort();
    ecs_entity_range_new(world, 2000, 1000);
}

void World_range_set_unknown_range(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_range_t fake_range = { .min = 1000, .max = 2000 };

    test_expect_abort();
    ecs_entity_range_set(world, &fake_range);
}

void World_range_overlapping_assert(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_range_new(world, 1000, 2000);

    test_expect_abort();
    ecs_entity_range_new(world, 1500, 2500);
}

void World_range_overlapping_at_boundary_assert(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_range_new(world, 1000, 2000);

    test_expect_abort();
    ecs_entity_range_new(world, 2000, 3000);
}

void World_range_new_after_delete_assert(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);

    test_expect_abort();
    ecs_entity_range_new(world, 1000, 2000);
}

void World_range_adjacent_no_overlap(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *a = ecs_entity_range_new(world, 1000, 1999);
    const ecs_entity_range_t *b = ecs_entity_range_new(world, 2000, 3000);
    test_assert(a != NULL);
    test_assert(b != NULL);

    ecs_entity_range_set(world, a);
    ecs_entity_t ea = ecs_new(world);
    test_uint((uint32_t)ea, 1000);

    ecs_entity_range_set(world, b);
    ecs_entity_t eb = ecs_new(world);
    test_uint((uint32_t)eb, 2000);

    ecs_fini(world);
}

void World_range_recycle_last_id_n_times(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 1000);
    ecs_entity_range_set(world, range);

    ecs_entity_t prev = 0;
    int32_t i;
    for (i = 0; i < 3; i ++) {
        ecs_entity_t e = ecs_new(world);
        test_uint((uint32_t)e, 1000);
        if (prev) {
            test_assert(e != prev);
        }
        prev = e;
        ecs_delete(world, e);
    }

    ecs_entity_t last = ecs_new(world);
    test_uint((uint32_t)last, 1000);
    test_assert(last != prev);

    ecs_fini(world);
}

void World_range_cascade_delete_across_ranges(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t parent = ecs_new(world);
    test_uint((uint32_t)parent, 1000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, parent);
    test_uint((uint32_t)c1, 3000);
    test_uint((uint32_t)c2, 3001);

    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));

    ecs_entity_t c3 = ecs_new(world);
    ecs_entity_t c4 = ecs_new(world);
    test_assert((uint32_t)c3 >= 3000 && (uint32_t)c3 <= 3001);
    test_assert((uint32_t)c4 >= 3000 && (uint32_t)c4 <= 3001);
    test_assert((uint32_t)c3 != (uint32_t)c4);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t p2 = ecs_new(world);
    test_uint((uint32_t)p2, 1000);
    test_assert(p2 != parent);

    ecs_fini(world);
}

void World_range_deferred_delete_across_ranges(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t ea = ecs_new(world);
    test_uint((uint32_t)ea, 1000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t eb = ecs_new(world);
    test_uint((uint32_t)eb, 3000);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, ea);
    test_assert(ecs_is_alive(stage_1, ea));
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, ea));

    ecs_entity_t eb2 = ecs_new(world);
    test_uint((uint32_t)eb2, 3001);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t ea2 = ecs_new(world);
    test_uint((uint32_t)ea2, 1000);
    test_assert(ea2 != ea);

    ecs_fini(world);
}

void World_range_randomized_10_ranges(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *ranges[10];
    ecs_vec_t alive[10];
    int32_t r;
    for (r = 0; r < 10; r ++) {
        ecs_entity_t min = (ecs_entity_t)((r + 1) * 1000000);
        ranges[r] = ecs_entity_range_new(world, min, min + 99999);
        ecs_vec_init_t(NULL, &alive[r], ecs_entity_t, 0);
    }

    int32_t active = 0;
    ecs_entity_range_set(world, ranges[0]);
    srand(42);

    int32_t i;
    for (i = 0; i < 5000; i ++) {
        switch (rand() % 3) {
        case 0:
            active = rand() % 10;
            ecs_entity_range_set(world, ranges[active]);
            break;
        case 1: {
            ecs_entity_t e = ecs_new(world);
            test_assert((uint32_t)e >= (uint32_t)ranges[active]->min);
            test_assert((uint32_t)e <= (uint32_t)ranges[active]->max);
            ecs_vec_append_t(NULL, &alive[active], ecs_entity_t)[0] = e;
            break;
        }
        case 2: {
            int32_t dr = rand() % 10;
            int32_t count = ecs_vec_count(&alive[dr]);
            if (count > 0) {
                int32_t slot = rand() % count;
                ecs_entity_t *arr = ecs_vec_first_t(&alive[dr], ecs_entity_t);
                ecs_delete(world, arr[slot]);
                arr[slot] = arr[count - 1];
                ecs_vec_set_count_t(NULL, &alive[dr], ecs_entity_t, count - 1);
            }
            break;
        }
        }
    }

    for (r = 0; r < 10; r ++) {
        ecs_vec_fini_t(NULL, &alive[r], ecs_entity_t);
    }

    ecs_fini(world);
}

void World_range_exhausted(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1000, 1002);
    ecs_entity_range_set(world, range);

    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 1001);
    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 1002);

    test_expect_abort();
    ecs_new(world);
}

void World_range_delete_recycled_to_correct_range(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e1 = ecs_new(world);
    test_uint((uint32_t)e1, 1000);
    ecs_delete(world, e1);

    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 1000);
    test_assert(e2 != e1);

    ecs_entity_range_set(world, range_b);
    ecs_delete(world, e2);
    test_assert(!ecs_is_alive(world, e2));

    ecs_entity_t eb = ecs_new(world);
    test_uint((uint32_t)eb, 3000);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 1000);
    test_assert(e3 != e2);
    test_assert(e3 != e1);

    ecs_fini(world);
}

void World_range_create_small_range_from_1(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    test_expect_abort();
    // range cannot be below last alive entity id.
    ecs_entity_range_new(world, 1, 10);
}

void World_range_create_large_range_from_1(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);

    const ecs_entity_range_t *range = ecs_entity_range_new(world, 1, 1000);
    // first range and starts from 1
    test_assert(ecs_entity_range_get(world) == range);

    ecs_delete(world, e1);
    ecs_entity_t e2 = ecs_new(world);
    test_uint(e1, (uint32_t)e2);

    ecs_fini(world);
}

void World_range_prefab_spawn_deferred_after_range_switch(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *r1 = ecs_entity_range_new(world, 1, 10000 - 1);
    const ecs_entity_range_t *r2 = ecs_entity_range_new(world, 10000, 100000);

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child = ecs_entity(world, {
        .name = "PrefabChild",
        .parent = prefab
    });
    ecs_add_id(world, child, EcsPrefab);

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_entity_range_set(world, r2);
    ecs_entity_t inst = ecs_new_w_pair(stage_1, EcsIsA, prefab);
    ecs_entity_range_set(world, r1);
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, inst));
    test_uint((uint32_t)inst, 10000);
    ecs_entity_t inst_child = ecs_lookup_child(world, inst, "PrefabChild");
    test_assert(inst_child != 0);
    test_uint((uint32_t)inst_child, 10001);
    test_assert(r1 == ecs_entity_range_get(world));

    ecs_entity_t e = ecs_new(world);
    test_assert((uint32_t)e < 10000);

    ecs_entity_range_set(world, r2);
    ecs_entity_t e2 = ecs_new(world);
    test_uint((uint32_t)e2, 10002);

    ecs_fini(world);
}

void World_range_new_from_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);

    ecs_entity_t e1 = ecs_new_from_range(world, range_b);
    test_uint(e1, 3000);
    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_entity_range_get(world) == range_a);

    ecs_entity_t e2 = ecs_new_from_range(world, range_b);
    test_uint(e2, 3001);
    test_assert(ecs_is_alive(world, e2));

    ecs_add(world, e1, Foo);
    test_assert(ecs_has(world, e1, Foo));

    ecs_entity_t e3 = ecs_new(world);
    test_uint(e3, 1000);

    ecs_fini(world);
}

void World_range_new_from_range_active(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);

    ecs_entity_t e1 = ecs_new_from_range(world, range_a);
    test_uint(e1, 1000);
    test_assert(ecs_is_alive(world, e1));

    ecs_entity_t e2 = ecs_new(world);
    test_uint(e2, 1001);

    ecs_entity_t e3 = ecs_new_from_range(world, range_a);
    test_uint(e3, 1002);

    ecs_delete(world, e3);
    ecs_entity_t e4 = ecs_new_from_range(world, range_a);
    test_uint((uint32_t)e4, 1002);
    test_assert(e4 != e3);
    test_assert(ecs_is_alive(world, e4));
    test_assert(!ecs_is_alive(world, e3));

    ecs_fini(world);
}

void World_range_new_from_range_recycled(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e1 = ecs_new(world);
    test_uint(e1, 3000);

    ecs_entity_range_set(world, range_a);
    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));

    ecs_entity_t e2 = ecs_new_from_range(world, range_b);
    test_uint((uint32_t)e2, 3000);
    test_assert(e2 != e1);
    test_assert(ecs_is_alive(world, e2));
    test_assert(!ecs_is_alive(world, e1));

    ecs_entity_t e3 = ecs_new_from_range(world, range_b);
    test_uint(e3, 3001);

    ecs_entity_t e4 = ecs_new(world);
    test_uint(e4, 1000);

    ecs_fini(world);
}

void World_range_new_from_range_recycled_after_switch(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e1 = ecs_new(world);
    test_uint(e1, 3000);
    ecs_entity_t e2 = ecs_new(world);
    test_uint(e2, 3001);
    ecs_delete(world, e1);

    ecs_entity_range_set(world, range_a);

    ecs_entity_t e3 = ecs_new_from_range(world, range_b);
    test_uint((uint32_t)e3, 3000);
    test_assert(e3 != e1);
    test_assert(ecs_is_alive(world, e3));

    ecs_entity_t e4 = ecs_new_from_range(world, range_b);
    test_uint(e4, 3002);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e5 = ecs_new(world);
    test_uint(e5, 3003);

    ecs_fini(world);
}

void World_range_new_from_range_delete(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);

    ecs_entity_t e1 = ecs_new_from_range(world, range_b);
    test_uint(e1, 3000);
    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));

    ecs_entity_t e2 = ecs_new(world);
    test_uint(e2, 1000);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e3 = ecs_new(world);
    test_uint((uint32_t)e3, 3000);
    test_assert(e3 != e1);
    test_assert(ecs_is_alive(world, e3));

    ecs_entity_t e4 = ecs_new(world);
    test_uint(e4, 3001);

    ecs_fini(world);
}

void World_range_new_from_range_then_set(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);

    ecs_entity_t e1 = ecs_new_from_range(world, range_b);
    test_uint(e1, 3000);
    ecs_entity_t e2 = ecs_new_from_range(world, range_b);
    test_uint(e2, 3001);

    ecs_entity_range_set(world, range_b);
    ecs_entity_t e3 = ecs_new(world);
    test_uint(e3, 3002);

    ecs_entity_range_set(world, range_a);
    ecs_entity_t e4 = ecs_new(world);
    test_uint(e4, 1000);

    ecs_fini(world);
}

void World_range_new_from_range_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 4000);

    ecs_entity_range_set(world, range_a);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t e1 = ecs_new_from_range(stage_1, range_b);
    test_uint(e1, 3000);
    test_assert(ecs_is_alive(stage_1, e1));
    ecs_add(stage_1, e1, Foo);
    test_assert(!ecs_has(world, e1, Foo));
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_has(world, e1, Foo));

    ecs_fini(world);
}

void World_range_new_from_range_exhausted(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    const ecs_entity_range_t *range_b = ecs_entity_range_new(world, 3000, 3001);

    ecs_entity_range_set(world, range_a);

    ecs_entity_t e1 = ecs_new_from_range(world, range_b);
    test_uint(e1, 3000);
    ecs_entity_t e2 = ecs_new_from_range(world, range_b);
    test_uint(e2, 3001);

    test_expect_abort();
    ecs_new_from_range(world, range_b);
}

void World_range_new_from_range_unknown_range(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *range_a = ecs_entity_range_new(world, 1000, 2000);
    ecs_entity_range_set(world, range_a);

    ecs_entity_range_t fake_range = { .min = 3000, .max = 4000 };

    test_expect_abort();
    ecs_new_from_range(world, &fake_range);
}

void World_range_new_from_range_null(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    test_expect_abort();
    ecs_new_from_range(world, NULL);
}

static void TOnLoad(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 0);
        p[i].x ++;
    }
}

static void TPostLoad(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 1);
        p[i].x ++;
    }
}

static void TPreUpdate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 2);
        p[i].x ++;
    }
}

static void TOnUpdate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 3);
        p[i].x ++;
    }
}

static void TOnValidate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 4);
        p[i].x ++;
    }
}

static void TPostUpdate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 5);
        p[i].x ++;
    }
}

static void TPreStore(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 6);
        p[i].x ++;
    }
}

static void TOnStore(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 7);
        p[i].x ++;
    }
}

static void TManual(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 8);
        p[i].x ++;
    }
}

void World_phases(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ECS_SYSTEM(world, TOnLoad, EcsOnLoad, Position);
    ECS_SYSTEM(world, TPostLoad, EcsPostLoad, Position);
    ECS_SYSTEM(world, TPreUpdate, EcsPreUpdate, Position);
    ECS_SYSTEM(world, TOnUpdate, EcsOnUpdate, Position);
    ECS_SYSTEM(world, TOnValidate, EcsOnValidate, Position);
    ECS_SYSTEM(world, TPostUpdate, EcsPostUpdate, Position);
    ECS_SYSTEM(world, TPreStore, EcsPreStore, Position);
    ECS_SYSTEM(world, TOnStore, EcsOnStore, Position);
    ECS_SYSTEM(world, TManual, 0, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    ecs_set(world, e, Position, {0, 0});

    ecs_progress(world, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 8);

    ecs_run(world, TManual, 0, NULL);

    test_int(p->x, 9);

    ecs_fini(world);
}

void World_phases_match_in_create(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    ecs_set(world, e, Position, {0, 0});

    ECS_SYSTEM(world, TOnLoad, EcsOnLoad, Position);
    ECS_SYSTEM(world, TPostLoad, EcsPostLoad, Position);
    ECS_SYSTEM(world, TPreUpdate, EcsPreUpdate, Position);
    ECS_SYSTEM(world, TOnUpdate, EcsOnUpdate, Position);
    ECS_SYSTEM(world, TOnValidate, EcsOnValidate, Position);
    ECS_SYSTEM(world, TPostUpdate, EcsPostUpdate, Position);
    ECS_SYSTEM(world, TPreStore, EcsPreStore, Position);
    ECS_SYSTEM(world, TOnStore, EcsOnStore, Position);
    ECS_SYSTEM(world, TManual, 0, Position);

    ecs_progress(world, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 8);

    ecs_run(world, TManual, 0, NULL);

    test_int(p->x, 9);

    ecs_fini(world);
}

static void TMergeOnLoad(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 0);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergePostLoad(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 1);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergePreUpdate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 2);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergeOnUpdate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 3);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergeOnValidate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 4);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergePostUpdate(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 5);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergePreStore(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 6);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergeOnStore(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 7);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

static void TMergeManual(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        test_int(p[i].x, 8);
        ecs_set(it->stage, it->entities[i], Position, {p[i].x + 1, 0});
    }
}

void World_phases_w_merging(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ECS_SYSTEM(world, TMergeOnLoad, EcsOnLoad, Position, [out] Position());
    ECS_SYSTEM(world, TMergePostLoad, EcsPostLoad, Position, [out] Position());
    ECS_SYSTEM(world, TMergePreUpdate, EcsPreUpdate, Position, [out] Position());
    ECS_SYSTEM(world, TMergeOnUpdate, EcsOnUpdate, Position, [out] Position());
    ECS_SYSTEM(world, TMergeOnValidate, EcsOnValidate, Position, [out] Position());
    ECS_SYSTEM(world, TMergePostUpdate, EcsPostUpdate, Position, [out] Position());
    ECS_SYSTEM(world, TMergePreStore, EcsPreStore, Position, [out] Position());
    ECS_SYSTEM(world, TMergeOnStore, EcsOnStore, Position, [out] Position());
    ECS_SYSTEM(world, TMergeManual, 0, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    ecs_set(world, e, Position, {0, 0});

    ecs_progress(world, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 8);

    ecs_run(world, TMergeManual, 0, NULL);

    p = ecs_get(world, e, Position);
    test_int(p->x, 9);

    ecs_fini(world);
}

static void TimeCheck(ecs_iter_t *it) {
    test_assert(it->delta_time > 0);
}

void World_measure_time(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ECS_SYSTEM(world, TimeCheck, EcsOnLoad, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    int i = 0;
    for (i = 0; i < 1000; i ++) {
        ecs_progress(world, 0);
    }

    ecs_fini(world);
}

void World_control_fps(void) {
    test_is_flaky();

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ECS_SYSTEM(world, TimeCheck, EcsOnLoad, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    double start, now = 0;
    ecs_set_target_fps(world, 20);

    /* Run a few times to give the code an opportunity to calibrate */
    ecs_progress(world, 0);
    ecs_progress(world, 0);
    ecs_progress(world, 0);
    ecs_progress(world, 0);
    ecs_progress(world, 0);

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    /* Run for one second */
    int count = 0;
    do {    
        ecs_progress(world, 0);
        if (!count) {
            start = stats->delta_time;
        }

        now += stats->delta_time;
        count ++;
    } while ((now - start) < 1.0);

    /* CI can be unpredictable, just make sure it's in the right ballpark */
    test_assert(count >= 15);
    test_assert(count < 25);

    ecs_fini(world);
}

static void busy_wait(float wait_time) {
    ecs_time_t start, t;
    ecs_os_get_time(&start);

    do {
        t = start;
    } while (ecs_time_measure(&t) < wait_time);
}

static void BusySystem(ecs_iter_t *it) {
    /* Spend 14msec doing something */
    busy_wait(0.014);
}

void World_control_fps_busy_system(void) {
    test_is_flaky();

    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, BusySystem, EcsOnUpdate, 0);

    double start, now = 0;
    ecs_set_target_fps(world, 20);

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    /* Run for one second */
    int count = 0;
    do {    
        ecs_progress(world, 0);
        if (!count) {
            start = stats->delta_time;
        }

        now += stats->delta_time;
        count ++;
    } while ((now - start) < 1.0);

    /* FPS control relies on sleep, which relies on the OS scheduler. Therefore
     * pick a wide enough range to avoid tests failing at random. */
    test_assert(count >= 15);
    test_assert(count < 25);

    ecs_fini(world);
}

void World_control_fps_busy_app(void) {
    test_is_flaky();

    ecs_world_t *world = ecs_init();

    double start, now = 0;
    ecs_set_target_fps(world, 20);

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    /* Run for one second */
    int count = 0;
    do {    
        ecs_progress(world, 0);
        if (!count) {
            start = stats->delta_time;
        }

        now += stats->delta_time;
        count ++;

        busy_wait(0.014);
    } while ((now - start) < 1.0);

    /* FPS control relies on sleep, which relies on the OS scheduler. Therefore
     * pick a wide enough range to avoid tests failing at random. */
    test_assert(count >= 15);
    test_assert(count < 25);

    ecs_fini(world);
}

void World_measure_fps_vs_actual(void) {
    test_is_flaky();

    ecs_world_t *world = ecs_init();

    ecs_set_target_fps(world, 60);

    /* Run 10 times, test if one second has passed */
    ecs_time_t t;
    ecs_os_get_time(&t);
    int32_t i;
    for (i = 0; i < 60; i ++) {
        ecs_progress(world, 0);
    }

    float elapsed = ecs_time_measure(&t);
    test_assert(elapsed >= 0.9);

    ecs_fini(world);
}

void World_measure_delta_time_vs_actual(void) {
    test_is_flaky();

    ecs_world_t *world = ecs_init();

    ecs_set_target_fps(world, 60);
    const ecs_world_info_t *stats = ecs_get_world_info(world);

    /* Run 10 times, test if one second has passed */
    ecs_time_t t;
    float delta_time = 0;
    ecs_os_get_time(&t);
    int32_t i;
    for (i = 0; i < 60; i ++) {
        ecs_progress(world, 0);
        delta_time += stats->delta_time;
    }

    float elapsed = ecs_time_measure(&t);
    test_assert(delta_time - elapsed < 0.1);
    test_assert(elapsed >= 0.9);    

    ecs_fini(world);
}

static void RandomSystem(ecs_iter_t *it) {
    /* wait at most 16msec */
    float rnd_time = ((float)rand() / (float)RAND_MAX) * 0.016;
    busy_wait(rnd_time);
}

void World_control_fps_random_system(void) {
    test_is_flaky();

    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, RandomSystem, EcsOnUpdate, 0);

    double start, now = 0;
    ecs_set_target_fps(world, 20);

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    /* Run for one second */
    int count = 0;
    do {    
        ecs_progress(world, 0);
        if (!count) {
            start = stats->delta_time;
        }

        now += stats->delta_time;
        count ++;
    } while ((now - start) < 1.0);

    /* FPS control relies on sleep, which relies on the OS scheduler. Therefore
     * pick a wide enough range to avoid tests failing at random. */
    test_assert(count >= 15);
    test_assert(count < 25);

    ecs_fini(world);
}

void World_control_fps_random_app(void) {
    test_is_flaky();
    
    ecs_world_t *world = ecs_init();

    double start, now = 0;
    ecs_set_target_fps(world, 20);

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    /* Run for one second */
    int count = 0;
    do {    
        ecs_progress(world, 0);
        if (!count) {
            start = stats->delta_time;
        }

        now += stats->delta_time;
        count ++;

        float rnd_time = ((float)rand() / (float)RAND_MAX) * 0.016;
        busy_wait(rnd_time);
    } while ((now - start) < 1.0);

    /* FPS control relies on sleep, which relies on the OS scheduler. Therefore
     * pick a wide enough range to avoid tests failing at random. */
    test_assert(count >= 15);
    test_assert(count < 25);

    ecs_fini(world);
}

void World_quit(void) {
    ecs_world_t *world = ecs_init();

    int32_t count = 0;

    while (ecs_progress(world, 0)) {
        test_int(count, 0);
        ecs_quit(world);
        count ++;
    }

    test_int(count, 1);

    ecs_fini(world);
}

void World_get_delta_time(void) {
    ecs_world_t *world = ecs_init();

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    test_int(stats->delta_time, 0);

    ecs_progress(world, 1.0);

    test_flt(stats->delta_time, 1.0);

    ecs_fini(world);
}

void World_get_delta_time_auto(void) {
    ecs_world_t *world = ecs_init();

    const ecs_world_info_t *stats = ecs_get_world_info(world);

    test_int(stats->delta_time, 0);

    ecs_progress(world, 0);

    test_assert(stats->delta_time != 0);

    ecs_fini(world);
}

void World_recreate_world(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_fini(world) == 0);

    world = ecs_init();

    test_assert(ecs_fini(world) == 0);
}

void World_recreate_world_w_component(void) {
    ecs_world_t *world = ecs_init();
    test_assert(world != NULL);

    {
        ECS_COMPONENT(world, Position);
        test_assert(ecs_id(Position) != 0);
    }

    test_assert(ecs_fini(world) == 0);

    {
        world = ecs_init();
        test_assert(world != NULL);

        ECS_COMPONENT(world, Position);
        test_assert(ecs_id(Position) != 0);

        test_assert(ecs_fini(world) == 0);
    }
}

void World_no_threading(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.mutex_new_ = NULL;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();
    test_assert(world != NULL);
    ecs_fini(world);
}

void World_no_time(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.get_time_ = NULL;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();
    test_assert(world != NULL);
    ecs_fini(world);
}

void World_is_entity_enabled(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    test_assert( ecs_has_id(world, e, EcsDisabled) == false);

    ecs_fini(world);
}

static int zero_time_scale_invoked = 0;

void ZeroTimeScale(ecs_iter_t *it) {
    test_assert(it->delta_time == 0.0);
    zero_time_scale_invoked ++;
}

void World_system_time_scale(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_new_w_id(world, Tag);

    ecs_set_time_scale(world, 0);

    ECS_SYSTEM(world, ZeroTimeScale, EcsOnUpdate, Tag);

    ecs_progress(world, 0);
    ecs_progress(world, 0);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_assert(info->delta_time == 0.0);

    test_int(zero_time_scale_invoked, 2);

    ecs_fini(world);
}

void World_ensure_empty_root(void) {
    ecs_world_t *world = ecs_init();

    ecs_query_t *q = ecs_query(world, { .expr = "!(ChildOf, *)" });
    ecs_iter_t it = ecs_query_iter(world, q);

    /* Make sure that the only entity in the root is the flecs module */
    test_assert(ecs_query_next(&it));
    test_int(it.count, 1);
    test_assert(it.entities[0] == EcsFlecs);

    test_assert(!ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_register_alias_twice_same_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_set_alias(world, e, "Foo");
    ecs_set_alias(world, e, "Foo");

    ecs_entity_t f = ecs_lookup(world, "Foo");
    test_assert(f == e);

    ecs_fini(world);
}

void World_register_alias_twice_different_entity(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t f = ecs_new(world);

    ecs_set_alias(world, e, "Foo");
    
    test_expect_abort();
    ecs_set_alias(world, f, "Foo");
}

void World_redefine_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_component_init(world, &(ecs_component_desc_t){
        .entity = ecs_entity(world, {
            .name = "flecs.core.Component",
            .symbol = "EcsComponent"
        }),
        .type.size = ECS_SIZEOF(EcsComponent),
        .type.alignment = ECS_ALIGNOF(EcsComponent)
    });

    test_assert(c == ecs_id(EcsComponent));

    ecs_fini(world);
}

void World_delete_empty_tables_after_mini(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_world_info_t *info = ecs_get_world_info(world);
    int32_t old_table_count = info->table_count;

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ .id = EcsAny }},
        .flags = EcsQueryMatchEmptyTables
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t empty_table_count = 0;
    while (ecs_query_next(&it)) {
        if (!ecs_table_count(it.table)) {
            empty_table_count ++;
        }
    }

    ecs_query_fini(q);

    empty_table_count --; // correct for root table

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1}); /* Increase to 1 */

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1}); /* Delete */
    test_int(info->table_count, old_table_count - empty_table_count);

    ecs_fini(world);
}

void World_delete_empty_tables_after_init(void) {
    ecs_world_t *world = ecs_init();

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ .id = EcsAny }},
        .flags = EcsQueryMatchEmptyTables
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t empty_table_count = 0;
    while (ecs_query_next(&it)) {
        if (!ecs_table_count(it.table)) {
            empty_table_count ++;
        }
    }

    ecs_query_fini(q);

    empty_table_count --; // correct for root table
    int32_t old_table_count = info->table_count;

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 }); /* Increase to 1 */

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 }); /* Delete */
    test_int(info->table_count, old_table_count - empty_table_count);

    ecs_fini(world);
}

static int dummy_hook_invoked = 0;

static void DummyHook(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    dummy_hook_invoked ++;
}

void World_delete_empty_tables_w_add_hook_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_add = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_add_hook_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_add = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_add_hook_clear_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_add = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_add_hook_clear_before_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_add = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 2
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 2
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 2
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_remove_hook_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_remove_hook_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_remove_hook_clear_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_remove_hook_clear_before_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 2
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 2
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1,
        .delete_generation = 2
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_set_hook_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_set_hook_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_set_hook_clear_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1,
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1,
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1,
        .clear_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_set_hook_clear_before_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_delete(world, p);

    test_int(1, dummy_hook_invoked);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 2,
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 2,
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 2,
        .clear_generation = 1
    });

    test_int(1, dummy_hook_invoked);

    ecs_fini(world);

    test_int(1, dummy_hook_invoked);
}

void World_delete_empty_tables_w_add_hook_delete_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_add = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_table_t *t = ecs_table_find(world, &ecs_id(Position), 1);
    test_assert(t != NULL);
    test_int(ecs_table_count(t), 0);
    test_int(ecs_table_size(t), 0);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    test_int(0, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_remove_hook_delete_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_table_t *t = ecs_table_find(world, &ecs_id(Position), 1);
    test_assert(t != NULL);
    test_int(ecs_table_count(t), 0);
    test_int(ecs_table_size(t), 0);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    test_int(0, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_set_hook_delete_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_table_t *t = ecs_table_find(world, &ecs_id(Position), 1);
    test_assert(t != NULL);
    test_int(ecs_table_count(t), 0);
    test_int(ecs_table_size(t), 0);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .clear_generation = 1
    });

    test_int(0, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_add_hook_clear_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_add = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_table_t *t = ecs_table_find(world, &ecs_id(Position), 1);
    test_assert(t != NULL);
    test_int(ecs_table_count(t), 0);
    test_int(ecs_table_size(t), 0);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    test_int(0, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_remove_hook_clear_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_table_t *t = ecs_table_find(world, &ecs_id(Position), 1);
    test_assert(t != NULL);
    test_int(ecs_table_count(t), 0);
    test_int(ecs_table_size(t), 0);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    test_int(0, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_empty_tables_w_set_hook_clear_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = DummyHook
    });

    test_int(0, dummy_hook_invoked);

    ecs_table_t *t = ecs_table_find(world, &ecs_id(Position), 1);
    test_assert(t != NULL);
    test_int(ecs_table_count(t), 0);
    test_int(ecs_table_size(t), 0);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    test_int(0, dummy_hook_invoked);

    ecs_fini(world);
}

void World_delete_1000_empty_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_run_aperiodic(world, 0);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    int32_t old_table_count = info->table_count;

    ecs_entity_t e = ecs_new_w(world, Tag);
    for (int i = 0; i < 1000; i ++) {
        ecs_add_id(world, e, ecs_new(world));
    }

    test_int(info->table_count, old_table_count + 1000 + 1);

    ecs_delete(world, e);

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 }); /* Increase to 1 */

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 }); /* Delete */

    test_assert(info->table_count <= old_table_count);

    ecs_fini(world);
}

void World_use_after_delete_empty(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);
    ecs_add(world, e, TagB);

    ecs_remove(world, e, TagA);
    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 });
    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 });
    ecs_add(world, e, TagA);

    test_assert( ecs_has(world, e, TagA));
    test_assert( ecs_has(world, e, TagB));

    ecs_fini(world);
}

void World_use_after_clear_empty(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);
    ecs_add(world, e, TagB);

    ecs_remove(world, e, TagA);
    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    ecs_add(world, e, TagA);

    test_assert( ecs_has(world, e, TagA));
    test_assert( ecs_has(world, e, TagB));

    ecs_fini(world);
}

void World_use_after_delete_empty_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    test_assert( ecs_has(world, e, Position));

    ecs_remove(world, e, Velocity);
    test_assert( ecs_has(world, e, Position));
    test_assert( !ecs_has(world, e, Velocity));

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 });
    test_bool(true, ecs_is_alive(world, ecs_id(Position)));
    test_bool(true, ecs_is_alive(world, ecs_id(Velocity)));
    test_assert( ecs_has(world, e, Position));

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 });
    test_bool(true, ecs_is_alive(world, ecs_id(Position)));
    test_bool(true, ecs_is_alive(world, ecs_id(Velocity)));
    test_assert( ecs_has(world, e, Position));

    ecs_add(world, e, Velocity);

    test_assert( ecs_has(world, e, Position));
    test_assert( ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void World_use_after_clear_empty_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    test_assert( ecs_has(world, e, Position));

    ecs_remove(world, e, Velocity);
    test_assert( ecs_has(world, e, Position));
    test_assert( !ecs_has(world, e, Velocity));

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    test_bool(true, ecs_is_alive(world, ecs_id(Position)));
    test_bool(true, ecs_is_alive(world, ecs_id(Velocity)));
    test_assert( ecs_has(world, e, Position));

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    test_bool(true, ecs_is_alive(world, ecs_id(Position)));
    test_bool(true, ecs_is_alive(world, ecs_id(Velocity)));
    test_assert( ecs_has(world, e, Position));

    ecs_add(world, e, Velocity);

    test_assert( ecs_has(world, e, Position));
    test_assert( ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void World_use_after_clear_empty_w_component_w_lifecycle(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Position, { 
        .ctor = flecs_default_ctor 
    });
    ecs_set_hooks(world, Velocity, { 
        .ctor = flecs_default_ctor 
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    test_assert( ecs_has(world, e, Position));

    ecs_remove(world, e, Velocity);
    test_assert( ecs_has(world, e, Position));
    test_assert( !ecs_has(world, e, Velocity));

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    test_bool(true, ecs_is_alive(world, ecs_id(Position)));
    test_bool(true, ecs_is_alive(world, ecs_id(Velocity)));
    test_assert( ecs_has(world, e, Position));

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    test_bool(true, ecs_is_alive(world, ecs_id(Position)));
    test_bool(true, ecs_is_alive(world, ecs_id(Velocity)));
    test_assert( ecs_has(world, e, Position));

    ecs_add(world, e, Velocity);

    test_assert( ecs_has(world, e, Position));
    test_assert( ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void World_use_after_clear_unused(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });
    ecs_delete_empty_tables(world,
        &(ecs_delete_empty_tables_desc_t){ .clear_generation = 1 });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);
    ecs_add(world, e, TagB);

    test_assert(ecs_has(world, e, TagA));
    test_assert(ecs_has(world, e, TagB));

    ecs_fini(world);
}

static ECS_COMPONENT_DECLARE(Test);

typedef struct Test {
    uint32_t value;
} Test;

static int at_fini_test_invoked = 0;

static void at_fini_test(
    ecs_world_t* world,
    void* context) 
{
    test_assert(ecs_singleton_ensure(world, Test) != NULL);
    at_fini_test_invoked = 1;
}

void World_ensure_in_at_fini(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Test);
    ecs_singleton_set(world, Test, { 42 });

    ecs_atfini(world, at_fini_test, NULL);

    ecs_fini(world);

    test_int(at_fini_test_invoked, 1);
}

void World_get_type_info(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(Position));
    test_assert(ti != NULL);
    test_int(ti->size, ECS_SIZEOF(Position));
    test_int(ti->alignment, ECS_ALIGNOF(Position));
    test_uint(ti->component, ecs_id(Position));

    ecs_fini(world);
}

void World_get_type_info_after_delete_with(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_delete_with(world, ecs_id(Position));

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(Position));
    test_assert(ti != NULL);
    test_int(ti->size, ECS_SIZEOF(Position));
    test_int(ti->alignment, ECS_ALIGNOF(Position));
    test_uint(ti->component, ecs_id(Position));

    ecs_fini(world);
}

void World_get_type_info_after_reuse(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_delete_with(world, ecs_id(Position));

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert( ecs_has(world, e, Position));

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(Position));
    test_assert(ti != NULL);
    test_int(ti->size, ECS_SIZEOF(Position));
    test_int(ti->alignment, ECS_ALIGNOF(Position));
    test_uint(ti->component, ecs_id(Position));

    ecs_fini(world);
}

void World_no_name_prefix_after_init(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_assert(info->name_prefix == NULL);

    ecs_fini(world);
}

void World_component_init_w_name_prefix(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_set_name_prefix(world, "Nested");

    ecs_entity_t pos = ecs_component(world, {
        .type = {
            .name = "NestedPosition",
            .size = 8,
            .alignment = 4
        }
    });

    test_assert(pos != 0);
    test_str(ecs_get_name(world, pos), "Position");

    ecs_fini(world);
}

typedef struct NestedPosition {
    float x, y;
} NestedPosition;

void World_component_macro_w_name_prefix(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_set_name_prefix(world, "Nested");

    ECS_COMPONENT(world, NestedPosition);

    test_assert(ecs_id(NestedPosition) != 0);
    test_str(ecs_get_name(world, ecs_id(NestedPosition)), "Position");

    ecs_fini(world);
}

void World_set_get_context(void) {
    ecs_world_t *world = ecs_mini();

    int ctx;
    ecs_set_ctx(world, &ctx, NULL);
    test_assert(ecs_get_ctx(world) == &ctx);
    test_assert(ecs_get_binding_ctx(world) == NULL);

    ecs_fini(world);
}

void World_set_get_binding_context(void) {
    ecs_world_t *world = ecs_mini();

    int ctx;
    ecs_set_binding_ctx(world, &ctx, NULL);
    test_assert(ecs_get_ctx(world) == NULL);
    test_assert(ecs_get_binding_ctx(world) == &ctx);

    ecs_fini(world);
}

static void ctx_free(void *ptr) {
    *(int*)ptr = 10;
}

void World_set_get_context_w_free(void) {
    ecs_world_t *world = ecs_mini();

    int ctx = 0;
    ecs_set_ctx(world, &ctx, ctx_free);
    test_assert(ecs_get_ctx(world) == &ctx);
    test_assert(ecs_get_binding_ctx(world) == NULL);
    test_int(ctx, 0);

    ecs_fini(world);

    test_int(ctx, 10);
}

void World_set_get_binding_context_w_free(void) {
    ecs_world_t *world = ecs_mini();

    int ctx = 0;
    ecs_set_binding_ctx(world, &ctx, ctx_free);
    test_assert(ecs_get_ctx(world) == NULL);
    test_assert(ecs_get_binding_ctx(world) == &ctx);
    test_int(ctx, 0);

    ecs_fini(world);

    test_int(ctx, 10);
}

void World_get_entities(void) {
    ecs_world_t *world = ecs_mini();

    int32_t count;
    int32_t alive_count;

    {
        ecs_entities_t entities = ecs_get_entities(world);
        test_assert(entities.alive_count != 0);
        test_assert(entities.count != 0);
        test_assert(entities.count == entities.alive_count);
        test_assert(entities.ids != NULL);
        test_assert(entities.ids[0] != 0);

        count = entities.count;
        alive_count = entities.alive_count;
    }

    ecs_entity_t e = ecs_new(world);

    {
        ecs_entities_t entities = ecs_get_entities(world);
        test_assert(entities.alive_count != 0);
        test_assert(entities.count != 0);
        test_assert(entities.count == entities.alive_count);
        test_assert(entities.count == count + 1);
        test_assert(entities.ids != NULL);
        test_assert(entities.ids[0] != 0);
        test_assert(entities.ids[entities.count - 1] == e);

        count = entities.count;
        alive_count = entities.alive_count;
    }

    ecs_delete(world, e);

    {
        ecs_entities_t entities = ecs_get_entities(world);
        test_assert(entities.alive_count != 0);
        test_assert(entities.count != 0);
        test_assert(entities.count == (entities.alive_count + 1));
        test_assert(entities.count == count);
        test_assert(entities.alive_count == (alive_count - 1));
        test_assert(entities.ids != NULL);
        test_assert(entities.ids[0] != 0);
        test_assert((uint32_t)entities.ids[entities.count - 1] == (uint32_t)e);
        test_assert(entities.ids[entities.count - 1] != e);

        count = entities.count;
        alive_count = entities.alive_count;
    }

    ecs_fini(world);
}

static
int post_frame_action_invoked = 0;

static void post_frame_action(
    ecs_world_t *world, 
    void *ctx) 
{
    test_int(*(int*)ctx, 10);
    post_frame_action_invoked ++;
}

void World_run_post_frame(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_frame_begin(world, 0);

    int ctx = 10;
    ecs_run_post_frame(world, post_frame_action, &ctx);

    test_int(post_frame_action_invoked, 0);
    ecs_frame_end(world);
    test_int(post_frame_action_invoked, 1);

    ecs_fini(world);
}

void World_run_post_frame_outside_of_frame(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();
    int ctx = 10;
    ecs_run_post_frame(world, post_frame_action, &ctx);
}

void World_get_flags(void) {
    ecs_world_t *world = ecs_mini();

    test_assert(!(ecs_world_get_flags(world) & EcsWorldFrameInProgress));

    ecs_frame_begin(world, 0);

    test_assert((ecs_world_get_flags(world) & EcsWorldFrameInProgress));

    ecs_frame_end(world);

    test_assert(!(ecs_world_get_flags(world) & EcsWorldFrameInProgress));

    ecs_fini(world);
}

void World_fini_queue_overflow(void) {
    /* This test verifies command flushing happens in batches during
    world fini to avoid overflowing the vector holding the
    command queue */

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    /* create a prefab entity: */
    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);
    ecs_add_id(world, prefab, ecs_id(Position));

    /* Create a large amount of entities. A number greater than 16777216,
     2^30 / sizeof(ecs_cmd_t) would overflow the command queue vector */

    ecs_bulk_init(world, &(ecs_bulk_desc_t) {
        .count = 17000000,
        .ids = { ecs_isa(prefab) }
    });

    /* on world fini, all entities must be destroyed in batches. */
    ecs_fini(world);
    
    test_assert(true); /* if ecs_fini did not crash we're good */
}

void World_exclusive_on_delete(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_add_pair(world, r, EcsOnDelete, EcsDelete);
    test_assert(ecs_has_pair(world, r, EcsOnDelete, EcsDelete));
    ecs_add_pair(world, r, EcsOnDelete, EcsRemove);
    test_assert(!ecs_has_pair(world, r, EcsOnDelete, EcsDelete));
    test_assert(ecs_has_pair(world, r, EcsOnDelete, EcsRemove));

    ecs_fini(world);
}

void World_exclusive_on_delete_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_add_pair(world, r, EcsOnDeleteTarget, EcsDelete);
    test_assert(ecs_has_pair(world, r, EcsOnDeleteTarget, EcsDelete));
    ecs_add_pair(world, r, EcsOnDeleteTarget, EcsRemove);
    test_assert(!ecs_has_pair(world, r, EcsOnDeleteTarget, EcsDelete));
    test_assert(ecs_has_pair(world, r, EcsOnDeleteTarget, EcsRemove));

    ecs_fini(world);
}

void World_exclusive_on_instantiate(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_add_pair(world, r, EcsOnInstantiate, EcsInherit);
    test_assert(ecs_has_pair(world, r, EcsOnInstantiate, EcsInherit));
    ecs_add_pair(world, r, EcsOnInstantiate, EcsDontInherit);
    test_assert(!ecs_has_pair(world, r, EcsOnInstantiate, EcsInherit));
    test_assert(ecs_has_pair(world, r, EcsOnInstantiate, EcsDontInherit));

    ecs_fini(world);
}

static void test_log(
    int32_t level,
    const char *file, 
    int32_t line,  
    const char *msg)
{ }

void World_world_init_fini_log_all(void) {
    ecs_log_set_level(4);

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = test_log;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsStats);
    ECS_IMPORT(world, FlecsUnits);
    ECS_IMPORT(world, FlecsMetrics);
    ECS_IMPORT(world, FlecsAlerts);
    ecs_fini(world);

    test_assert(true);
}

void World_mini_shrink_fini(void) {
    ecs_world_t *world = ecs_mini();

    ecs_shrink(world);

    ecs_fini(world);

    test_assert(true);
}

void World_init_shrink_fini(void) {
    ecs_world_t *world = ecs_init();

    ecs_shrink(world);

    ecs_fini(world);

    test_assert(true);
}

void World_init_shrink_twice_fini(void) {
    ecs_world_t *world = ecs_init();

    ecs_shrink(world);
    ecs_shrink(world);

    ecs_fini(world);

    test_assert(true);
}

void World_init_create_delete_entities_shrink_fini(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    int Tags = 100, Rows = 200;

    ecs_entity_t *tags = ecs_os_malloc_n(ecs_entity_t, Tags);
    for (int t = 0; t < Tags; t ++) {
        tags[t] = ecs_new(world);
    }

    ecs_entity_t *entities = ecs_os_malloc_n(ecs_entity_t, Rows * Tags);
    int32_t index = 0;
    for (int t = 0; t < Tags; t ++) {
        ecs_entity_t tag = tags[t];
        for (int e = 0; e < Rows; e ++) {
            entities[index] = ecs_new(world);
            ecs_add(world, entities[index], Position);
            ecs_add(world, entities[index], Velocity);
            ecs_add_id(world, entities[index], tag);
            index ++;
        }
    }

    ecs_shrink(world);

    index = 0;

    for (int t = 0; t < Tags; t ++) {
        ecs_entity_t tag = tags[t];
        for (int e = 0; e < Rows; e ++) {
            test_assert(ecs_is_alive(world, entities[index]));
            test_assert(ecs_has(world, entities[index], Position));
            test_assert(ecs_has(world, entities[index], Velocity));
            test_assert(ecs_has_id(world, entities[index], tag));
            index ++;
        }
    }

    for (int e = 0; e < Tags * Rows; e ++) {
        ecs_delete(world, entities[e]);
    }

    ecs_shrink(world);

    for (int e = 0; e < Tags * Rows; e ++) {
        test_assert(!ecs_is_alive(world, entities[e]));
    }

    ecs_os_free(tags);
    ecs_os_free(entities);

    ecs_fini(world);
}

void World_init_create_delete_random_1_entities_shrink_fini(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    int Tags = 100, Rows = 200, DONT_DELETE = 4;

    ecs_entity_t *tags = ecs_os_malloc_n(ecs_entity_t, Tags);
    for (int t = 0; t < Tags; t ++) {
        tags[t] = ecs_new(world);
    }

    ecs_entity_t *entities = ecs_os_malloc_n(ecs_entity_t, Rows * Tags);
    int32_t index = 0;
    for (int t = 0; t < Tags; t ++) {
        ecs_entity_t tag = tags[t];
        for (int e = 0; e < Rows; e ++) {
            entities[index] = ecs_new(world);
            ecs_add(world, entities[index], Position);
            ecs_add(world, entities[index], Velocity);
            ecs_add_id(world, entities[index], tag);
            index ++;
        }
    }

    ecs_shrink(world);

    index = 0;

    for (int t = 0; t < Tags; t ++) {
        ecs_entity_t tag = tags[t];
        for (int e = 0; e < Rows; e ++) {
            test_assert(ecs_is_alive(world, entities[index]));
            test_assert(ecs_has(world, entities[index], Position));
            test_assert(ecs_has(world, entities[index], Velocity));
            test_assert(ecs_has_id(world, entities[index], tag));
            index ++;
        }
    }

    ecs_entity_t *dont_delete = ecs_os_malloc_n(ecs_entity_t, DONT_DELETE);
    for (int e = 0; e < DONT_DELETE; e ++) {
        int32_t index;
        do {
            index = rand() % (Rows * Tags);
        } while(!entities[index]);

        dont_delete[e] = entities[index];
        entities[index] = 0;
    }

    for (int e = 0; e < Tags * Rows; e ++) {
        if (entities[e]) {
            ecs_delete(world, entities[e]);
        }
    }

    ecs_shrink(world);

    for (int e = 0; e < Tags * Rows; e ++) {
        if (entities[e]) {
            test_assert(!ecs_is_alive(world, entities[e]));
        }
    }

    for (int e = 0; e < DONT_DELETE; e ++) {
        test_assert(ecs_is_alive(world, dont_delete[e]));
    }

    ecs_os_free(tags);
    ecs_os_free(entities);
    ecs_os_free(dont_delete);

    ecs_fini(world);
}

void World_init_create_delete_random_2_entities_shrink_fini(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    int Tags = 100, Rows = 200, Delete = 4;

    ecs_entity_t *tags = ecs_os_malloc_n(ecs_entity_t, Tags);
    for (int t = 0; t < Tags; t ++) {
        tags[t] = ecs_new(world);
    }

    ecs_entity_t *entities = ecs_os_malloc_n(ecs_entity_t, Rows * Tags);
    int32_t index = 0;
    for (int t = 0; t < Tags; t ++) {
        ecs_entity_t tag = tags[t];
        for (int e = 0; e < Rows; e ++) {
            entities[index] = ecs_new(world);
            ecs_add(world, entities[index], Position);
            ecs_add(world, entities[index], Velocity);
            ecs_add_id(world, entities[index], tag);
            index ++;
        }
    }

    ecs_shrink(world);

    index = 0;

    for (int t = 0; t < Tags; t ++) {
        ecs_entity_t tag = tags[t];
        for (int e = 0; e < Rows; e ++) {
            test_assert(ecs_is_alive(world, entities[index]));
            test_assert(ecs_has(world, entities[index], Position));
            test_assert(ecs_has(world, entities[index], Velocity));
            test_assert(ecs_has_id(world, entities[index], tag));
            index ++;
        }
    }

    ecs_entity_t *delete = ecs_os_malloc_n(ecs_entity_t, Delete);
    for (int e = 0; e < Delete; e ++) {
        int32_t index;
        do {
            index = rand() % (Rows * Tags);
        } while(!entities[index]);

        delete[e] = entities[index];
        entities[index] = 0;
        ecs_delete(world, delete[e]);
    }

    ecs_shrink(world);

    for (int e = 0; e < Tags * Rows; e ++) {
        if (entities[e]) {
            test_assert(ecs_is_alive(world, entities[e]));
        }
    }

    for (int e = 0; e < Delete; e ++) {
        test_assert(!ecs_is_alive(world, delete[e]));
    }

    ecs_os_free(tags);
    ecs_os_free(entities);
    ecs_os_free(delete);

    ecs_fini(world);
}

void World_recreate_tables_after_shrink(void) {
    ecs_world_t *world = ecs_mini();

    int32_t COUNT = 1000;

    ecs_entity_t *tags = ecs_os_malloc_n(ecs_entity_t, COUNT);
    for (int32_t i = 0; i < COUNT; i ++) {
        tags[i] = ecs_new(world);
    }

    ecs_entity_t e = ecs_new(world);
    for (int32_t i = 0; i < COUNT; i ++) {
        ecs_add_id(world, e, tags[i]);
        if (i) {
            ecs_remove_id(world, e, tags[i - 1]);
        }
    }

    ecs_delete(world, e);

    ecs_shrink(world);

    e = ecs_new(world);
    for (int32_t i = 0; i < COUNT; i ++) {
        ecs_add_id(world, e, tags[i]);
        if (i) {
            ecs_remove_id(world, e, tags[i - 1]);
        }
    }

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_get_type(world, e)->count == 1);
    test_assert(ecs_has_id(world, e, tags[COUNT - 1]));

    ecs_os_free(tags);

    ecs_fini(world);
}

void World_delete_empty_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) == NULL);

    ecs_fini(world);
}

void World_delete_empty_hi_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, Tgt);

    test_assert(flecs_components_get(world, ecs_pair(Rel, Tgt)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_pair(Rel, Tgt)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_pair(Rel, Tgt)) == NULL);

    ecs_fini(world);
}

void World_delete_empty_queried_for_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) == NULL);

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_delete_empty_sparse_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) == NULL);

    ecs_fini(world);
}

void World_delete_empty_dont_fragment_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) == NULL);

    ecs_fini(world);
}

void World_dont_delete_non_empty_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_fini(world);
}

void World_dont_delete_non_empty_queried_for_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_dont_delete_non_empty_sparse_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_fini(world);
}

void World_dont_delete_non_empty_dont_fragment_component_record_w_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);
    
    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_delete(world, e);
    
    test_assert(flecs_components_get(world, ecs_id(Position)) != NULL);

    ecs_fini(world);
}


void World_remove_from_traversable_after_shrink(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = DummyHook
    });

    ecs_entity_t p = ecs_new_w(world, Position);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    ecs_delete(world, c);

    ecs_shrink(world);

    ecs_remove(world, p, Position);

    test_int(dummy_hook_invoked, 1);

    ecs_fini(world);
}

void World_shrink_non_fragmenting_childof(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_insert(world, ecs_value(EcsParent, {p}));

    test_assert(flecs_components_get(world, ecs_childof(p)) != NULL);

    ecs_shrink(world);

    test_assert(flecs_components_get(world, ecs_childof(p)) != NULL);

    ecs_fini(world);
}

void World_mini_all_tables_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ EcsAny }}
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (it.count == 1) {
            if (it.entities[0] == EcsFlecs) {
                // Skip table with root flecs module entity. It's technically a
                // table with builtin entities, but it can also contain entities
                // that are not builtin.
                // Deleting ::flecs is protected by (OnDelete, Panic).
                continue;
            }

            if (it.entities[0] == EcsFlecsCore) {
                // flecs.core lives in a (ChildOf, flecs) table which in theory
                // could contain other modules that are not part of the core.
                // Deleting ::flecs.core is also protected by (OnDelete. Panic).
                continue;
            }
        }

        test_assert(ecs_table_has_flags(it.table, EcsTableHasBuiltins));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_mini_all_tables_builtin_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);

    ecs_add_id(world, ecs_id(EcsComponent), tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ EcsAny }}
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (!ecs_table_get_type(it.table)->count) {
            // Skip root table which contains "tag"
            continue;
        }

        if (it.entities[0] == EcsFlecs) {
            // Skip table with root flecs module entity. It's technically a
            // table with builtin entities, but it can also contain entities
            // that are not builtin.
            // Deleting ::flecs is protected by (OnDelete, Panic).
            continue;
        }

        if (it.entities[0] == EcsFlecsCore) {
            // flecs.core lives in a (ChildOf, flecs) table which in theory
            // could contain other modules that are not part of the core.
            // Deleting ::flecs.core is also protected by (OnDelete. Panic).
            continue;
        }

        test_assert(ecs_table_has_flags(it.table, EcsTableHasBuiltins));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_user_component_not_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_table_t *table = ecs_get_table(world, ecs_id(Position));

    test_assert(!ecs_table_has_flags(table, EcsTableHasBuiltins));

    ecs_fini(world);
}

void World_remove_from_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);

    ecs_add_id(world, ecs_id(EcsComponent), tag);
    
    test_expect_abort();

    ecs_remove_id(world, ecs_id(EcsComponent), tag);
}

void World_remove_builtin_from_builtin(void) {
    install_test_abort();
    
    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_remove_id(world, EcsChildOf, EcsExclusive);
}

void World_reparent_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_add_pair(world, ecs_id(EcsComponent), EcsChildOf, EcsFlecs);
}

void World_clear_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_clear(world, ecs_id(EcsComponent));
}

void World_delete_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_delete(world, ecs_id(EcsComponent));
}

void World_rename_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_set_name(world, ecs_id(EcsComponent), "fuu");
}

void World_remove_name_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_remove_pair(
        world, ecs_id(EcsComponent), ecs_id(EcsIdentifier), EcsName);
}

void World_fini_w_scoped_component_added_to_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "outer" });
    ecs_entity_t comp = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "MyComponent", .parent = parent }),
        .type = {
            .size = ECS_SIZEOF(Position),
            .alignment = ECS_ALIGNOF(Position)
        }
    });

    ecs_add_id(world, ecs_id(EcsIdentifier), comp);
    test_assert(ecs_has_id(world, ecs_id(EcsIdentifier), comp));

    ecs_fini(world);

    test_assert(true);
}

void World_fini_w_root_component_added_to_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t comp = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "MyComponent" }),
        .type = {
            .size = ECS_SIZEOF(Position),
            .alignment = ECS_ALIGNOF(Position)
        }
    });

    ecs_add_id(world, ecs_id(EcsIdentifier), comp);
    test_assert(ecs_has_id(world, ecs_id(EcsIdentifier), comp));

    ecs_fini(world);

    test_assert(true);
}

void World_fini_w_scoped_tag_added_to_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "outer" });
    ecs_entity_t tag = ecs_entity(world, { .name = "MyTag", .parent = parent });

    ecs_add_id(world, EcsExclusive, tag);
    test_assert(ecs_has_id(world, EcsExclusive, tag));

    ecs_fini(world);

    test_assert(true);
}

void World_fini_w_scoped_component_set_on_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "outer" });
    ecs_entity_t comp = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "MyComponent", .parent = parent }),
        .type = {
            .size = ECS_SIZEOF(Position),
            .alignment = ECS_ALIGNOF(Position)
        }
    });

    Position *p = ecs_ensure_id(world, ecs_id(EcsIdentifier), comp, sizeof(Position));
    test_assert(p != NULL);
    p->x = 10;
    p->y = 20;

    const Position *ptr = ecs_get_id(world, ecs_id(EcsIdentifier), comp);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);

    test_assert(true);
}

void World_delete_scoped_component_added_to_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "outer" });
    ecs_entity_t comp = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "MyComponent", .parent = parent }),
        .type = {
            .size = ECS_SIZEOF(Position),
            .alignment = ECS_ALIGNOF(Position)
        }
    });

    ecs_add_id(world, ecs_id(EcsIdentifier), comp);

    test_expect_abort();

    ecs_delete(world, comp);
}

void World_delete_scope_of_component_added_to_builtin(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "outer" });
    ecs_entity_t comp = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "MyComponent", .parent = parent }),
        .type = {
            .size = ECS_SIZEOF(Position),
            .alignment = ECS_ALIGNOF(Position)
        }
    });

    ecs_add_id(world, ecs_id(EcsIdentifier), comp);

    test_expect_abort();

    ecs_delete(world, parent);
}

void World_delete_flecs(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_delete(world, EcsFlecs);
}

void World_reparent_flecs(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tgt = ecs_new(world);
    
    test_expect_abort();

    ecs_add_pair(world, EcsFlecs, EcsChildOf, tgt);
}

void World_rename_flecs(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_set_name(world, EcsFlecs, "fuu");
}

void World_remove_name_from_flecs(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_remove_pair(world, EcsFlecs, ecs_id(EcsIdentifier), EcsName);
}

void World_delete_flecs_core(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_delete(world, EcsFlecsCore);
}

void World_reparent_flecs_core(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tgt = ecs_new(world);
    
    test_expect_abort();

    ecs_add_pair(world, EcsFlecsCore, EcsChildOf, tgt);
}

void World_rename_flecs_core(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    test_expect_abort();

    ecs_set_name(world, EcsFlecsCore, "fuu");
}

void World_user_entity_w_flecs_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, EcsFlecs);

    // Check we can remove components, delete entity
    ecs_add(world, e, Position);
    ecs_remove(world, e, Position);

    ecs_delete(world, e);

    test_assert(true); // no asserts

    ecs_fini(world);
}

void World_add_exclusive_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsExclusive);
}

void World_add_with_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsWith, Foo);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true); // Should not assert
}

void World_add_oneof_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    ecs_add_id(world, ecs_id(Position), EcsOneOf);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true); // Should not assert
}

void World_add_oneof_pair_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsOneOf, Foo);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true); // Should not assert
}

void World_add_final_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsFinal);
}

void World_add_isa_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsIsA, Foo);

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_add_isa_after_query_tgt(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Velocity) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_pair(world, ecs_id(Position), EcsIsA, ecs_id(Velocity));
}

void World_add_inheritable_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsInheritable);
}

void World_add_isa_after_query_after_inheritable(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsInheritable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, Foo, EcsIsA, ecs_id(Position));

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_add_isa_after_query_after_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, ecs_id(Position), EcsIsA, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsIsA, Bar);

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_add_on_instantiate_inherit_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
}

void World_add_sparse_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsSparse);
}

void World_add_dont_fragment_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
}

void World_add_can_toggle_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsCanToggle);
}

void World_add_traversable_after_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsTraversable);
}

void World_add_exclusive_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsExclusive);
}

void World_add_with_after_pair_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsWith, Foo);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true); // Should not assert
}

void World_add_oneof_after_pair_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    ecs_add_id(world, ecs_id(Position), EcsOneOf);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true); // Should not assert
}

void World_add_oneof_pair_after_pair_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsOneOf, Foo);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true); // Should not assert
}

void World_add_final_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsFinal);
}

void World_add_isa_after_pair_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsIsA, Foo);

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_add_isa_after_pair_query_tgt(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Velocity, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_pair(world, ecs_id(Position), EcsIsA, ecs_id(Velocity));
}

void World_add_inheritable_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsInheritable);
}

void World_add_isa_after_pair_query_after_inheritable(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsInheritable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, Foo, EcsIsA, ecs_id(Position));

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_add_isa_after_pair_query_after_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, ecs_id(Position), EcsIsA, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    ecs_add_pair(world, ecs_id(Position), EcsIsA, Bar);

    ecs_query_fini(q);

    ecs_fini(world);
}

void World_add_on_instantiate_inherit_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
}

void World_add_sparse_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsSparse);
}

void World_add_dont_fragment_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
}

void World_add_can_toggle_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsCanToggle);
}

void World_add_traversable_after_pair_query(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair_t(Position, EcsWildcard) }}
    });

    test_assert(q != NULL);

    test_expect_abort();

    ecs_add_id(world, ecs_id(Position), EcsTraversable);
}

void World_set_component_after_in_use(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t c = ecs_new(world);
    ecs_entity_t tgt_a = ecs_new(world);
    ecs_entity_t tgt_b = ecs_new(world);
    ecs_entity_t rel_a = ecs_new(world);
    ecs_entity_t rel_b = ecs_new(world);

    ecs_component_record_t *cr_c = flecs_components_ensure(world, c);
    test_assert(flecs_component_get_type_info(cr_c) == NULL);

    ecs_component_record_t *cr_c_tgt_a = flecs_components_ensure(world, ecs_pair(c, tgt_a));
    test_assert(flecs_component_get_type_info(cr_c_tgt_a) == NULL);

    ecs_component_record_t *cr_c_tgt_b = flecs_components_ensure(world, ecs_pair(c, tgt_b));
    test_assert(flecs_component_get_type_info(cr_c_tgt_b) == NULL);

    ecs_component_record_t *cr_rel_a_c = flecs_components_ensure(world, ecs_pair(rel_a, c));
    test_assert(flecs_component_get_type_info(cr_rel_a_c) == NULL);

    ecs_component_record_t *cr_rel_b_c = flecs_components_ensure(world, ecs_pair(rel_b, c));
    test_assert(flecs_component_get_type_info(cr_rel_b_c) == NULL);

    ecs_component_record_t *cr_c_wc = flecs_components_ensure(world, ecs_pair(c, EcsWildcard));
    test_assert(flecs_component_get_type_info(cr_c_wc) == NULL);

    ecs_component_record_t *cr_wc_c = flecs_components_ensure(world, ecs_pair(EcsWildcard, c));
    test_assert(flecs_component_get_type_info(cr_wc_c) == NULL);

    ecs_set(world, c, EcsComponent, {4, 4});

    const ecs_type_info_t *ti = ecs_get_type_info(world, c);

    test_assert(flecs_component_get_type_info(cr_c) == ti);
    test_assert(flecs_component_get_type_info(cr_c_tgt_a) == ti);
    test_assert(flecs_component_get_type_info(cr_c_tgt_b) == ti);
    test_assert(flecs_component_get_type_info(cr_rel_a_c) == ti);
    test_assert(flecs_component_get_type_info(cr_rel_b_c) == ti);

    test_assert(flecs_component_get_type_info(cr_c_wc) == NULL);
    test_assert(flecs_component_get_type_info(cr_wc_c) == NULL);

    ecs_fini(world);
}

void World_delete_empty_tables_w_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_run_aperiodic(world, 0);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    int32_t old_table_count = info->table_count;

    ecs_entity_t e = ecs_new_w(world, Tag);
    for (int i = 0; i < 100; i ++) {
        ecs_add_id(world, e, ecs_new(world));
    }

    test_int(info->table_count, old_table_count + 100 + 1);

    ecs_delete(world, e);

    /* First call increases generation to 1 */
    int32_t result;
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = 5
    });
    test_int(result, 0); /* Full scan completed */

    /* Second call deletes the tables */
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = 5
    });
    test_int(result, 0); /* Full scan completed */

    test_assert(info->table_count <= old_table_count);

    ecs_fini(world);
}

void World_delete_empty_tables_w_offset_out_of_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);
    ecs_add(world, e, TagB);
    ecs_remove(world, e, TagA);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    int32_t table_count = info->table_count;

    /* Offset way out of range, should clamp to 0 */
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = 999999
    });

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = 999999
    });

    /* Table should still be deleted despite out of range offset */
    test_assert(info->table_count < table_count);

    /* Negative offset, should clamp to 0 */
    ecs_add(world, e, TagA);
    ecs_remove(world, e, TagA);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = -1
    });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = -1
    });

    ecs_fini(world);
}

void World_delete_empty_tables_w_offset_wrap_around(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_run_aperiodic(world, 0);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    int32_t old_table_count = info->table_count;

    /* Create empty tables by adding unique components and removing them */
    ecs_entity_t e = ecs_new_w(world, Tag);
    for (int i = 0; i < 50; i ++) {
        ecs_add_id(world, e, ecs_new(world));
    }

    test_int(info->table_count, old_table_count + 50 + 1);

    ecs_delete(world, e);

    /* Use offset in the middle of the table range */
    int32_t offset = info->table_count / 2;

    /* First call increases generation */
    int32_t result;
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = offset
    });
    test_int(result, 0);

    /* Second call deletes tables */
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = offset
    });
    test_int(result, 0);

    /* Verify all empty tables were cleaned up */
    test_assert(info->table_count <= old_table_count);

    ecs_fini(world);
}

void World_delete_empty_tables_return_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    /* Without time budget, should return 0 (full scan) */
    int32_t result;
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });
    test_int(result, 0);

    /* With offset, should also return 0 for full scan */
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = 1
    });
    test_int(result, 0);

    /* With offset=0, should return 0 */
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = 0
    });
    test_int(result, 0);

    ecs_fini(world);
}

void World_delete_empty_tables_stop_at_end(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_entity_t e = ecs_new_w(world, Tag);
    for (int i = 0; i < 100; i ++) {
        ecs_add_id(world, e, ecs_new(world));
    }

    ecs_delete(world, e);

    int32_t table_count = info->table_count;
    int32_t offset = table_count + 1 - 50;

    int32_t result;
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = offset,
        .stop_at_end = true
    });
    test_int(result, 0);
    test_int(info->table_count, table_count);

    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = offset,
        .stop_at_end = true
    });
    test_int(result, 0);
    test_int(info->table_count, table_count - 50);

    ecs_fini(world);
}

void World_delete_empty_tables_stop_at_end_offset_past_end(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_entity_t e = ecs_new_w(world, Tag);
    for (int i = 0; i < 10; i ++) {
        ecs_add_id(world, e, ecs_new(world));
    }

    ecs_delete(world, e);

    int32_t table_count = info->table_count;

    int32_t result;
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = table_count + 1,
        .stop_at_end = true
    });
    test_int(result, 0);

    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .offset = table_count + 1,
        .stop_at_end = true
    });
    test_int(result, 0);
    test_int(info->table_count, table_count);

    ecs_fini(world);
}

void World_delete_empty_tables_stop_at_end_time_budget(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_entity_t e = ecs_new_w(world, Tag);
    for (int i = 0; i < 100; i ++) {
        ecs_add_id(world, e, ecs_new(world));
    }

    ecs_delete(world, e);

    int32_t count = info->table_count + 1;

    int32_t result;
    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .time_budget_seconds = 1e-9,
        .offset = count - 100,
        .stop_at_end = true
    });
    test_int(result, count);

    result = ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .time_budget_seconds = 1e-9,
        .offset = result,
        .stop_at_end = true
    });
    test_int(result, 0);

    ecs_fini(world);
}

void World_delete_empty_tables_max_edges(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });

    for (int i = 0; i < 10; i ++) {
        ecs_entity_t e = ecs_new_w(world, Tag);
        ecs_add_id(world, e, ecs_new(world));
    }

    int32_t table_count = info->table_count;

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .max_edges = 5
    });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .max_edges = 5
    });
    test_int(info->table_count, table_count);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1,
        .max_edges = 10
    });
    test_int(info->table_count, table_count - 1);

    ecs_fini(world);
}

void World_delete_empty_tables_max_edges_saturate_generation(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });

    for (int i = 0; i < 10; i ++) {
        ecs_entity_t e = ecs_new_w(world, Tag);
        ecs_add_id(world, e, ecs_new(world));
    }

    int32_t table_count = info->table_count;

    for (int i = 0; i <= UINT16_MAX; i ++) {
        ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
            .delete_generation = 1,
            .max_edges = 5
        });
    }
    test_int(info->table_count, table_count);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });
    test_int(info->table_count, table_count - 1);

    ecs_fini(world);
}

void World_set_stage_count_0(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    test_expect_abort_code(ECS_INVALID_PARAMETER);
    ecs_set_stage_count(world, 0);
}

void World_add_to_world_while_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_new_w(world, Tag);
    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_WHILE_READONLY);
    ecs_add(world, e, Tag);
}

void World_bulk_init_while_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_WHILE_READONLY);
    ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = { Tag }
    });
}

void World_new_w_table_while_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_WHILE_READONLY);
    ecs_new_w_table(world, table);
}

void World_delete_empty_tables_while_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_WHILE_READONLY);
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){
        .delete_generation = 1
    });
}

void World_range_make_alive_recycled_id_of_inactive_range(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *a = ecs_entity_range_new(world, 5000, 5999);
    const ecs_entity_range_t *b = ecs_entity_range_new(world, 6000, 6999);

    ecs_entity_range_set(world, a);
    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);

    ecs_entity_range_set(world, b);
    ecs_make_alive(world, e);
    test_assert(ecs_is_alive(world, e));

    ecs_entity_range_set(world, a);
    test_assert(ecs_is_alive(world, e));

    ecs_entity_t e2 = ecs_new(world);
    test_assert(e2 != e);
    test_assert((uint32_t)e2 != (uint32_t)e);
    test_assert(ecs_is_alive(world, e));

    ecs_fini(world);
}

void World_range_make_alive_one_of_multiple_recycled_ids_of_inactive_range(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_mini();

    const ecs_entity_range_t *a = ecs_entity_range_new(world, 5000, 5999);
    const ecs_entity_range_t *b = ecs_entity_range_new(world, 6000, 6999);

    ecs_entity_range_set(world, a);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);
    test_uint(e1, 5000);
    test_uint(e2, 5001);
    test_uint(e3, 5002);
    ecs_delete(world, e1);
    ecs_delete(world, e2);
    ecs_delete(world, e3);

    ecs_entity_range_set(world, b);
    ecs_make_alive(world, e2);
    test_assert(ecs_is_alive(world, e2));

    ecs_entity_range_set(world, a);
    test_assert(ecs_is_alive(world, e2));
    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e3));

    ecs_entity_t n1 = ecs_new(world);
    ecs_entity_t n2 = ecs_new(world);
    ecs_entity_t n3 = ecs_new(world);
    test_uint(n1, ((uint64_t)1 << 32) | 5002);
    test_uint(n2, ((uint64_t)1 << 32) | 5000);
    test_uint(n3, 5003);

    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, n1));
    test_assert(ecs_is_alive(world, n2));
    test_assert(ecs_is_alive(world, n3));

    ecs_fini(world);
}

void World_set_invalid_frame_settings(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_set_target_fps(world, -1);
    ecs_set_time_scale(world, -1);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_flt(info->target_fps, 0);
    test_flt(info->time_scale, 1);

    ecs_fini(world);
}

void World_copy_map_type_in_storage_order(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_f32_t)
    });
    test_assert(t != 0);

    ecs_world_t *world2 = ecs_init();
    ecs_entity_t t2 = ecs_new(world2);

    const ecs_type_t *type = ecs_get_type(world, t);
    int32_t i;
    for (i = 0; i < type->count; i ++) {
        ecs_id_t id = type->array[i];
        if (id == ecs_id(EcsMap) || id == ecs_id(EcsType)) {
            const ecs_type_info_t *ti = ecs_get_type_info(world, id);
            ecs_set_id(world2, t2, id, (size_t)ti->size,
                ecs_get_id(world, t, id));
        }
    }

    const EcsComponent *c = ecs_get(world2, t2, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(ecs_map_t));

    ecs_fini(world2);
    ecs_fini(world);
}
