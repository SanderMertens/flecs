#include <core.h>

void Table_get_index(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {10, 20});

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Position)), 0);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Velocity)), 1);

    ecs_fini(world);
}

void Table_get_index_after_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_new_low_id(world);
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    test_assert(Tag < ecs_id(Position));
    test_assert(Tag < ecs_id(Velocity));

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {10, 20});
    ecs_add_id(world, e, Tag);

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);
    test_int(ecs_table_get_type_index(world, table, Tag), 0);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Position)), 1);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Velocity)), 2);

    ecs_fini(world);
}

void Table_get_index_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, Foo);
    ecs_add_id(world, e, Bar);

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);
    test_int(ecs_table_get_type_index(world, table, Foo), 0);
    test_int(ecs_table_get_type_index(world, table, Bar), 1);

    ecs_fini(world);
}

void Table_get_index_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tgt);

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, Tgt, {10, 20});
    ecs_set_pair(world, e, Velocity, Tgt, {10, 20});

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);
    test_int(ecs_table_get_type_index(world, table, ecs_pair_t(Position, Tgt)), 0);
    test_int(ecs_table_get_type_index(world, table, ecs_pair_t(Velocity, Tgt)), 1);

    ecs_fini(world);
}

void Table_get_index_pair_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, RelA, Tgt);
    ecs_add_pair(world, e, RelB, Tgt);

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);
    test_int(ecs_table_get_type_index(world, table, ecs_pair(RelA, Tgt)), 0);
    test_int(ecs_table_get_type_index(world, table, ecs_pair(RelB, Tgt)), 1);

    ecs_fini(world);
}

void Table_get_index_not_in_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {10, 20});

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Position)), 0);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Velocity)), 1);
    test_int(ecs_table_get_type_index(world, table, ecs_id(Mass)), -1);

    ecs_fini(world);
}

void Table_get_column(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    int32_t pos_id = ecs_table_get_column_index(world, table, ecs_id(Position));
    int32_t vel_id = ecs_table_get_column_index(world, table, ecs_id(Velocity));

    Position *p = ecs_table_get_column(table, pos_id, 0);
    test_assert(p != NULL);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get_column(table, vel_id, 0);
    test_assert(v != NULL);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_column_for_low_tag(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_entity_t Tag = ecs_new_low_id(world);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_add_id(world, e1, Tag);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    int32_t tag_id = ecs_table_get_type_index(world, table, Tag);
    test_assert(tag_id == 1);

    int32_t tag_column_id = ecs_table_get_column_index(world, table, Tag);
    test_assert(tag_column_id == -1);

    test_expect_abort();
    ecs_table_get_column(table, tag_id, 0);
}

void Table_get_column_for_tag(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_add(world, e1, Tag);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    int32_t tag_id = ecs_table_get_type_index(world, table, Tag);
    test_assert(tag_id == 1);

    int32_t tag_column_id = ecs_table_get_column_index(world, table, Tag);
    test_assert(tag_column_id == -1);

    test_expect_abort();
    ecs_table_get_column(table, tag_id, 0);
}

void Table_get_column_for_high_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t ecs_id(Position) = ecs_component(world, {
        .entity = ecs_new(world),
        .type.size = ECS_SIZEOF(Position),
        .type.alignment = ECS_ALIGNOF(Position)
    });

    ecs_entity_t ecs_id(Velocity) = ecs_component(world, {
        .entity = ecs_new(world),
        .type.size = ECS_SIZEOF(Velocity),
        .type.alignment = ECS_ALIGNOF(Velocity)
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});
    ecs_add(world, e1, Foo);

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});
    ecs_add(world, e2, Foo);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    test_int(0, ecs_table_get_type_index(world, table, Foo));
    test_int(1, ecs_table_get_type_index(world, table, ecs_id(Position)));
    test_int(2, ecs_table_get_type_index(world, table, ecs_id(Velocity)));

    test_int(-1, ecs_table_get_column_index(world, table, Foo));
    int32_t pos_id = ecs_table_get_column_index(world, table, ecs_id(Position));
    int32_t vel_id = ecs_table_get_column_index(world, table, ecs_id(Velocity));
    test_int(pos_id, 0);
    test_int(vel_id, 1);

    Position *p = ecs_table_get_column(table, pos_id, 0);
    test_assert(p != NULL);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get_column(table, vel_id, 0);
    test_assert(v != NULL);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_column_for_component_after_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t tag_w_low_id = ecs_entity(world, {
        .use_low_id = true
    });

    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});
    ecs_add_id(world, e1, tag_w_low_id);

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});
    ecs_add_id(world, e2, tag_w_low_id);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    int32_t pos_id = ecs_table_get_column_index(world, table, ecs_id(Position));
    int32_t vel_id = ecs_table_get_column_index(world, table, ecs_id(Velocity));

    test_assert(pos_id != -1);
    test_assert(vel_id != -1);

    Position *p = ecs_table_get_column(table, pos_id, 0);
    test_assert(p != NULL);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get_column(table, vel_id, 0);
    test_assert(v != NULL);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_column_w_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    int32_t pos_id = ecs_table_get_column_index(world, table, ecs_id(Position));
    int32_t vel_id = ecs_table_get_column_index(world, table, ecs_id(Velocity));

    Position *p = ecs_table_get_column(table, pos_id, 1);
    test_assert(p != NULL);
    test_int(p[0].x, 20);
    test_int(p[0].y, 30);

    Velocity *v = ecs_table_get_column(table, vel_id, 1);
    test_assert(v != NULL);
    test_int(v[0].x, 2);
    test_int(v[0].y, 3);

    ecs_fini(world);
}

void Table_get_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    Position *p = ecs_table_get_id(world, table, ecs_id(Position), 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get_id(world, table, ecs_id(Velocity), 0);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    Position *p = ecs_table_get(world, table, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get(world, table, Velocity, 0);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set_pair(world, e1, Position, Tgt, {10, 20});
    ecs_set_pair(world, e1, Velocity, Tgt, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set_pair(world, e2, Position, Tgt, {20, 30});
    ecs_set_pair(world, e2, Velocity, Tgt, {2, 3});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    Position *p = ecs_table_get_pair(world, table, Position, Tgt, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get_pair(world, table, Velocity, Tgt, 0);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_from_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {20, 30});
    ecs_set(world, e2, Velocity, {2, 3});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    test_assert(stage != NULL);
    test_assert(stage != world);

    Position *p = ecs_table_get(stage, table, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 20);
    test_int(p[1].y, 30);

    Velocity *v = ecs_table_get(stage, table, Velocity, 0);
    test_int(v[0].x, 1);
    test_int(v[0].y, 2);
    test_int(v[1].x, 2);
    test_int(v[1].y, 3);

    ecs_fini(world);
}

void Table_get_depth(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, e3);

    test_int(1, ecs_table_get_depth(world, ecs_get_table(world, e2), EcsChildOf));
    test_int(2, ecs_table_get_depth(world, ecs_get_table(world, e3), EcsChildOf));
    test_int(3, ecs_table_get_depth(world, ecs_get_table(world, e4), EcsChildOf));

    ecs_fini(world);
}

void Table_get_depth_non_acyclic(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, Tgt);
    
    test_expect_abort();
    ecs_table_get_depth(world, ecs_get_table(world, e1), Rel);
}

void Table_get_depth_2_paths(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsIsA, e2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsIsA, e2);
    ecs_add_pair(world, e4, EcsIsA, e3);

    test_int(1, ecs_table_get_depth(world, ecs_get_table(world, e2), EcsIsA));
    test_int(2, ecs_table_get_depth(world, ecs_get_table(world, e3), EcsIsA));
    test_int(3, ecs_table_get_depth(world, ecs_get_table(world, e4), EcsIsA));

    ecs_fini(world);
}

void Table_get_column_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_entity_t ecs_id(Mass) = ecs_component(world, {
        .entity = ecs_new(world),
        .type.size = 4,
        .type.alignment = 4
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_add(world, e1, Tag);
    ecs_set(world, e1, Mass, {1});

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    test_uint(8, ecs_table_get_column_size(table, 0));
    test_uint(4, ecs_table_get_column_size(table, 1));

    ecs_fini(world);
}

void Table_has_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Foo);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    test_assert(ecs_table_has_id(world, table, Foo));
    test_assert(!ecs_table_has_id(world, table, Tag));

    ecs_fini(world);
}

void Table_has_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, Rel, Tgt);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    test_assert(ecs_table_has_id(world, table, ecs_pair(Rel, Tgt)));
    test_assert(!ecs_table_has_id(world, table, Tag));

    ecs_fini(world);
}

void Table_has_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, Rel, Tgt);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    test_assert(ecs_table_has_id(world, table, ecs_pair(Rel, EcsWildcard)));
    test_assert(!ecs_table_has_id(world, table, Tag));

    ecs_fini(world);
}

void Table_has_any_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, Rel, Tgt);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    test_assert(ecs_table_has_id(world, table, ecs_pair(Rel, EcsAny)));
    test_assert(!ecs_table_has_id(world, table, Tag));

    ecs_fini(world);
}

void Table_get_target_out_of_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel0);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Rel2);
    ECS_TAG(world, Tgt0);
    ECS_TAG(world, Tgt1);
    ECS_TAG(world, Tgt2);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel0, Tgt0);
    ecs_add_pair(world, e, Rel, Tgt1);
    ecs_add_pair(world, e, Rel2, Tgt2);

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);

    test_uint(ecs_table_get_target(world, table, Rel, 0), Tgt1);
    test_uint(ecs_table_get_target(world, table, Rel, -1), 0);
    test_uint(ecs_table_get_target(world, table, Rel, 1), 0);

    ecs_fini(world);
}

void Table_clear_table_kills_entities(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Position);

    ecs_table_t *table = ecs_get_table(world, e1);
   
    ecs_table_clear_entities(world, table);

    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));
    test_int(0, ecs_table_count(table));

    ecs_fini(world);
}

void Table_clear_table_cleans_up_targets(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_entity_t other = ecs_new_w_pair(world, Rel, e);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);

    ecs_table_clear_entities(world, ecs_get_table(world, e));

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, other));
    test_assert(!ecs_has_pair(world, other, Rel, EcsWildcard));

    ecs_fini(world);
}

void Table_clear_table_recycled_id_inherits_nothing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_entity_t other = ecs_new_w_pair(world, Rel, e);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);

    ecs_table_clear_entities(world, ecs_get_table(world, e));

    ecs_entity_t fresh = ecs_new(world);
    if ((uint32_t)fresh != (uint32_t)e) {
        fresh = ecs_new(world);
    }
    test_assert((uint32_t)fresh == (uint32_t)e);
    test_assert(!ecs_has_pair(world, other, Rel, fresh));
    test_assert(!ecs_is_alive(world, child));

    ecs_iter_t it = ecs_children(world, fresh);
    test_assert(!ecs_children_next(&it));

    ecs_fini(world);
}

void Table_clear_table_pair_on_own_entity(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Position);
    ecs_add_pair(world, b, Rel, b);
    ecs_entity_t a = ecs_new(world);
    ecs_add(world, a, Position);
    ecs_add_pair(world, a, Rel, b);
    test_assert(ecs_get_table(world, a) == ecs_get_table(world, b));

    ecs_table_clear_entities(world, ecs_get_table(world, a));

    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));

    ecs_fini(world);
}

void Table_clear_table_non_fragmenting_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Position);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_table_clear_entities(world, ecs_get_table(world, p));

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

static int clear_table_target_alive = 0;
static int clear_table_on_remove = 0;

static void ClearTableOnRemove(ecs_iter_t *it) {
    ecs_entity_t tgt = ecs_pair_second(it->world, ecs_field_id(it, 0));
    clear_table_target_alive += ecs_is_alive(it->world, tgt);
    clear_table_on_remove += it->count;
}

void Table_clear_table_on_remove_target_alive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = ClearTableOnRemove
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_new_w_pair(world, Rel, e);

    ecs_table_clear_entities(world, ecs_get_table(world, e));

    test_int(clear_table_on_remove, 1);
    test_int(clear_table_target_alive, 1);

    ecs_fini(world);
}

void Table_clear_table_entity_moved_in_survives(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_entity_t other = ecs_new(world);
    ecs_add(world, other, Position);
    ecs_add_pair(world, other, Rel, e);

    ecs_table_t *table = ecs_get_table(world, e);
    ecs_table_clear_entities(world, table);

    test_assert(!ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, other));
    test_assert(ecs_has(world, other, Position));
    test_assert(!ecs_has_pair(world, other, Rel, EcsWildcard));

    ecs_fini(world);
}

static ecs_entity_t clear_table_delete_in_observer = 0;

static void ClearTableDeleteOnRemove(ecs_iter_t *it) {
    if (clear_table_delete_in_observer) {
        ecs_delete(it->world, clear_table_delete_in_observer);
        clear_table_delete_in_observer = 0;
    }
}

void Table_clear_table_delete_in_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = ClearTableDeleteOnRemove
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_new_w_pair(world, Rel, e);

    ecs_entity_t x = ecs_new(world);
    ecs_entity_t x_child = ecs_new_w_pair(world, EcsChildOf, x);
    clear_table_delete_in_observer = x;

    ecs_table_clear_entities(world, ecs_get_table(world, e));

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, x));
    test_assert(!ecs_is_alive(world, x_child));

    ecs_fini(world);
}

static ecs_entity_t clear_table_add_in_observer = 0;
static ecs_entity_t clear_table_add_tag = 0;

static void ClearTableAddOnRemove(ecs_iter_t *it) {
    if (clear_table_add_in_observer) {
        ecs_add_id(ecs_get_stage(it->world, 0), clear_table_add_in_observer,
            clear_table_add_tag);
        clear_table_add_in_observer = 0;
    }
}

void Table_clear_table_flush_observer_commands(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = ClearTableAddOnRemove
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_entity_t y = ecs_new(world);
    clear_table_add_in_observer = y;
    clear_table_add_tag = Tag;

    ecs_table_clear_entities(world, ecs_get_table(world, e));

    test_assert(!ecs_is_alive(world, e));
    test_assert(ecs_has(world, y, Tag));

    ecs_fini(world);
}

void Table_clear_table_on_delete_panic(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add_pair(world, e, EcsOnDelete, EcsPanic);

    test_expect_abort();
    ecs_table_clear_entities(world, ecs_get_table(world, e));
}

void Table_clear_table_add_new(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t ecs_id(Position) = ecs_component(world, {
        .entity = ecs_new(world),
        .type.size = ECS_SIZEOF(Position),
        .type.alignment = ECS_ALIGNOF(Position)
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Position);

    ecs_table_t *table = ecs_get_table(world, e1);
   
    ecs_table_clear_entities(world, table);

    ecs_id(Position) = ecs_component(world, {
        .entity = ecs_new(world),
        .type.size = ECS_SIZEOF(Position),
        .type.alignment = ECS_ALIGNOF(Position)
    });  

    ecs_entity_t e3 = ecs_new(world);
    ecs_add(world, e3, Position);
    ecs_entity_t e4 = ecs_new(world);
    ecs_add(world, e4, Position);
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_is_alive(world, e4));
 
    ecs_table_t *table_e3 = ecs_get_table(world, e3);
    ecs_table_t *table_e4 = ecs_get_table(world, e4);

    test_assert(table_e3 == table_e4);
    test_int(2, ecs_table_count(table_e3));

    ecs_fini(world);
}

void Table_clear_table_check_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Position);

    ecs_table_t *table = ecs_get_table(world, e1);
    const int32_t size = ecs_table_size(table);

    ecs_table_clear_entities(world, table);

    test_int(size, ecs_table_size(table));
    test_int(0, ecs_table_count(table));

    ecs_fini(world);
}


void Table_clear_table_twice_check_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Position);

    ecs_table_t *table = ecs_get_table(world, e1);
    const int32_t size = ecs_table_size(table);

    ecs_table_clear_entities(world, table);
    ecs_table_clear_entities(world, table);

    test_int(size, ecs_table_size(table));
    test_int(0, ecs_table_count(table));
 
    ecs_fini(world);
}

static int on_remove_position = 0;

static void ecs_on_remove(Position)(ecs_iter_t *it) {
    test_assert(it->count >= 1);
    test_assert(it->event == EcsOnRemove);

    Position *p = ecs_field(it, Position, 0);
    for (int i = 0; i < it->count; i ++) {
        on_remove_position ++;
        test_int(p[i].x, 10);
        test_int(p[i].y, 20);
    }
}

void Table_clear_table_on_remove_hooks(void) {
    ecs_world_t *world = ecs_mini();
    on_remove_position = 0;

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = ecs_on_remove(Position)
    });

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    /* e2 */ ecs_insert(world, ecs_value(Position, {10, 20}));
    /* e3 */ ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_table_t *table = ecs_get_table(world, e1);
    ecs_table_clear_entities(world, table);
      
    test_int(on_remove_position, 3);

    ecs_fini(world);
}

static void Observer(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
}

void Table_clear_table_on_remove_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{EcsWildcard}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Position);

    test_int(ctx.invoked, 0);

    ecs_table_t *table = ecs_get_table(world, e1);
    ecs_table_clear_entities(world, table);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 2);

    ecs_fini(world);
}

void Table_find_w_dont_fragment(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_id_t ids[1] = { ecs_id(Position) };

    test_expect_abort();
    ecs_table_find(world, ids, 1);
}

void Table_65_records_w_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, TgtA);

    ECS_TAG(world, RelB);
    ECS_TAG(world, TgtB);

    ecs_id_t *ids = ecs_os_malloc_n(ecs_id_t, 39);
    int32_t i;

    for (i = 0; i < 19; i ++) {
        ids[i] = ecs_new(world);
    }

    for (; i < 37; i ++) {
        ids[i] = ECS_AUTO_OVERRIDE | ecs_new(world);
    }

    ids[i ++] = ecs_pair(RelA, TgtA);
    ids[i ++] = ecs_pair(RelB, TgtB);

    ecs_table_t *table = ecs_table_find(world, ids, i);
    test_assert(table != NULL);

    for (i = 0; i < 39; i ++) {
        test_assert(ecs_table_has_id(world, table, ids[i]));
    }

    ecs_os_free(ids);

    ecs_fini(world);
}

void Table_clear_table_toggle_reset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsCanToggle);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_add_id(world, e1, ECS_TOGGLE | ecs_id(Position));
    ecs_enable_id(world, e1, ecs_id(Position), true);
    test_bool(ecs_is_enabled_id(world, e1, ecs_id(Position)), true);

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    ecs_table_clear_entities(world, table);

    test_assert(!ecs_is_alive(world, e1));
    test_int(0, ecs_table_count(table));

    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Position);
    ecs_add_id(world, e2, ECS_TOGGLE | ecs_id(Position));
    test_bool(ecs_is_enabled_id(world, e2, ecs_id(Position)), false);

    ecs_fini(world);
}

void Table_empty_flag_new(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);
    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_delete(world, e1);
    test_assert(ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_entity_t e2 = ecs_new(world);
    test_assert(ecs_get_table(world, e2) == table);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_empty_flag_new_w_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_delete(world, e1);
    test_assert(ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_entity_t e2 = ecs_new_w_id(world, Foo);
    test_assert(ecs_get_table(world, e2) == table);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_empty_flag_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_entity_t e2 = ecs_new_w_id(world, Foo);
    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_delete(world, e1);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_delete(world, e2);
    test_assert(ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_empty_flag_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_clear(world, e1);
    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_get_table(world, e1) != table);
    test_assert(ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_empty_flag_bulk_init(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);

    ecs_delete(world, e1);
    test_assert(ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(table, EcsTableNotEmpty));

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = { Foo }
    });
    test_assert(entities != NULL);
    test_assert(ecs_get_table(world, entities[0]) == table);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_empty_flag_table_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_new_w_id(world, Foo);
    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table != NULL);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_table_clear_entities(world, table);
    test_int(0, ecs_table_count(table));
    test_assert(ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_entity_t e3 = ecs_new_w_id(world, Foo);
    test_assert(ecs_get_table(world, e3) == table);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_empty_flag_on_delete_delete_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_table_t *root = ecs_get_table(world, parent);
    test_assert(root != NULL);
    test_assert(!ecs_table_has_flags(root, EcsTableEmpty));
    test_assert(ecs_table_has_flags(root, EcsTableNotEmpty));

    ecs_entity_t child1 = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child2 = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_table_t *table = ecs_get_table(world, child1);
    test_assert(table != NULL);
    test_assert(ecs_get_table(world, child2) == table);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_delete(world, child1);
    test_assert(!ecs_table_has_flags(table, EcsTableEmpty));
    test_assert(ecs_table_has_flags(table, EcsTableNotEmpty));

    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, child1));
    test_assert(!ecs_is_alive(world, child2));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(ecs_table_has_flags(root, EcsTableEmpty));
    test_assert(!ecs_table_has_flags(root, EcsTableNotEmpty));

    ecs_fini(world);
}

void Table_add_id_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_OPERATION);
    ecs_table_add_id(world, NULL, Foo);
}

void Table_remove_id_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_table_t *table = ecs_table_add_id(world, NULL, Foo);
    test_assert(table != NULL);

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_OPERATION);
    ecs_table_remove_id(world, table, Foo);
}

void Table_find_readonly(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_readonly_begin(world, false);

    test_expect_abort_code(ECS_INVALID_OPERATION);
    ecs_table_find(world, &Foo, 1);
}

void Table_swap_rows_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {1, 2}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {3, 4}));
    ecs_table_t *table = ecs_get_table(world, e1);

    ecs_table_swap_rows(world, table, -1, 0);
    ecs_table_swap_rows(world, table, 0, 2);

    test_uint(e1, ecs_table_entities(table)[0]);
    test_uint(e2, ecs_table_entities(table)[1]);

    ecs_fini(world);
}

void Table_delete_table_w_sparse_edges(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_entity_t tags[32];
    for (int i = 0; i < 32; i ++) {
        tags[i] = ecs_new(world);
        ecs_add_id(world, e, tags[i]);
        ecs_remove_id(world, e, tags[i]);
        test_assert(ecs_get_table(world, e) == table);
    }

    for (int i = 0; i < 30; i ++) {
        ecs_delete(world, tags[i]);
    }

    ecs_delete(world, e);
    ecs_delete(world, ecs_id(Position));

    ecs_delete(world, tags[30]);
    ecs_delete(world, tags[31]);

    test_assert(!ecs_is_alive(world, tags[30]));
    test_assert(!ecs_is_alive(world, tags[31]));

    ecs_fini(world);
}

void Table_column_size_overflow(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t C = ecs_component(world, {
        .type = { .size = 5 << 20, .alignment = 8 }
    });

    test_expect_abort();
    ecs_bulk_new_w_id(world, C, 1000);
}
