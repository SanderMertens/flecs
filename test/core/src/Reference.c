#include <core.h>

void Reference_setup(void) {
    ecs_log_set_level(-3);
}

void Reference_get_ref(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_get_ref_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_add(world, e, Velocity);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 != NULL);
    test_assert(p2 != p);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_fini(world);
}

void Reference_get_ref_after_add_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t dummy = ecs_new_w(world, Position);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_add(world, dummy, Velocity);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 != NULL);
    test_assert(p2 != p);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_set(world, e, Position, {30, 40});

    const Position *p3 = ecs_ref_get(world, &ref, Position);
    test_assert(p3 != NULL);
    test_assert(p3 == p2);
    test_int(p3->x, 30);
    test_int(p3->y, 40);

    ecs_fini(world);
}

void Reference_get_ref_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_add(world, e, Velocity);
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, e, Velocity);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 != NULL);
    test_assert(p2 != p);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_fini(world);
}

void Reference_get_ref_after_remove_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t dummy = ecs_new_w(world, Position);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, dummy, Position);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 != NULL);
    test_assert(p2 != p);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_set(world, e, Position, {30, 40});

    const Position *p3 = ecs_ref_get(world, &ref, Position);
    test_assert(p3 != NULL);
    test_assert(p3 == p2);
    test_int(p3->x, 30);
    test_int(p3->y, 40);

    ecs_fini(world);
}

void Reference_get_ref_after_remove_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, e, Position);

    test_assert(ecs_ref_get(world, &ref, Position) == NULL);

    ecs_fini(world);
}

void Reference_get_ref_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_delete(world, e);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 == NULL);

    ecs_fini(world);
}

void Reference_get_ref_after_delete_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t dummy = ecs_new_w(world, Position);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_delete(world, dummy);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 != NULL);
    test_assert(p2 != p);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_set(world, e, Position, {30, 40});

    const Position *p3 = ecs_ref_get(world, &ref, Position);
    test_assert(p3 != NULL);
    test_assert(p3 == p2);
    test_int(p3->x, 30);
    test_int(p3->y, 40);

    ecs_fini(world);
}

void Reference_get_ref_after_delete_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_add_pair(world, e, EcsChildOf, parent);
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_delete(world, parent);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 == NULL);

    ecs_fini(world);
}

void Reference_get_ref_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_clear(world, e);

    test_assert(ecs_ref_get(world, &ref, Position) == NULL);

    ecs_fini(world);
}

void Reference_get_ref_after_clear_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_table_t *table = ecs_get_table(world, e);
    test_assert(table != NULL);

    ecs_table_clear_entities(world, table);

    test_assert(!ecs_is_alive(world, e));
    test_assert(ecs_ref_get(world, &ref, Position) == NULL);

    ecs_fini(world);
}

void Reference_get_ref_after_clear_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t dummy = ecs_new_w(world, Position);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_clear(world, dummy);

    const Position *p2 = ecs_ref_get(world, &ref, Position);
    test_assert(p2 != NULL);
    test_assert(p2 != p);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_set(world, e, Position, {30, 40});

    const Position *p3 = ecs_ref_get(world, &ref, Position);
    test_assert(p3 != NULL);
    test_assert(p3 == p2);
    test_int(p3->x, 30);
    test_int(p3->y, 40);

    ecs_fini(world);
}

void Reference_get_ref_after_realloc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    int i;
    for (i = 0; i < 1000; i ++) {
        // Creating lots of entities which will trigger allocations
        ecs_new_w(world, Position);
    }

    p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_get_ref_staged(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {30, 40});

    test_expect_abort();
    ecs_ref_get(stage_1, &ref, Position);

    ecs_fini(world);
}

void Reference_get_ref_after_new_in_stage(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_new_w(stage_1, Position);

    ecs_set(stage_1, e, Position, {30, 40});

    test_expect_abort();
    ecs_ref_get(stage_1, &ref, Position);
}

void Reference_get_ref_monitored(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_new_w_pair(world, EcsChildOf, e);
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_get_nonexisting(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);
    
    ecs_ref_t ref = ecs_ref_init(world, e, Velocity);
    const Velocity *p = ecs_ref_get(world, &ref, Velocity);
    test_assert(p == NULL);

    ecs_fini(world);
}

static ECS_MOVE(Position, dst, src, {
    ecs_os_memcpy_t(dst, src, Position);
})

void Reference_get_ref_after_realloc_w_lifecycle(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .move = ecs_move(Position)
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Position);
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add(world, e2, Position);
    ecs_set(world, e, Position, {10, 20});
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    for (int i = 0; i < 1000; i ++) {
        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add(world, e, Position);
    }

    p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_get_ref_w_low_id_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_component_init(world, &(ecs_component_desc_t){
        .type.size = 0,
        .type.alignment = 0
    });

    ecs_entity_t comp = ecs_component_init(world, &(ecs_component_desc_t){
        .type.size = 4,
        .type.alignment = 4
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, tag);
    ecs_add_id(world, e, comp);

    test_assert(ecs_get_id(world, e, comp) != NULL);

    ecs_ref_t ref = ecs_ref_init_id(world, e, comp);
    test_assert(ecs_ref_get_id(world, &ref, comp) == 
        ecs_get_id(world, e, comp));

    ecs_fini(world);
}

void Reference_get_ref_w_low_id_tag_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_component_init(world, &(ecs_component_desc_t){
        .type.size = 0,
        .type.alignment = 0
    });

    ecs_entity_t id = ecs_new_low_id(world);

    ecs_entity_t comp = ecs_component_init(world, &(ecs_component_desc_t){
        .type.size = 4,
        .type.alignment = 4
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, tag);
    ecs_add_id(world, e, comp);

    test_assert(ecs_get_id(world, e, comp) != NULL);

    ecs_ref_t ref = ecs_ref_init_id(world, e, comp);

    ecs_add_id(world, e, id);

    test_assert(ecs_ref_get_id(world, &ref, comp) == 
        ecs_get_id(world, e, comp));

    ecs_fini(world);
}

void Reference_aba_table(void) {
  ecs_world_t *world = ecs_mini();

  ECS_COMPONENT(world, Position);

  ecs_entity_t t1 = ecs_new(world);
  ecs_entity_t t2 = ecs_new(world);
  ecs_entity_t t3 = ecs_new(world);
  ecs_entity_t e = ecs_new(world);

  ecs_set_pair(world, e, Position, t1, {10, 20});
  ecs_set_pair(world, e, Position, t2, {20, 30});

  ecs_ref_t r = ecs_ref_init_id(world, e, ecs_pair_t(Position, t2));

  ecs_delete(world, t1);
  ecs_set_pair(world, e, Position, t3, {30, 40});

  Position *p = ecs_ref_get_id(world, &r, ecs_pair_t(Position, t2));
  test_assert(p != NULL);
  test_int(p->x, 20);
  test_int(p->y, 30);
  
  ecs_fini(world);
}

void Reference_recycled_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {1, 2});

    ecs_ref_t r = ecs_ref_init(world, e, Position);
    test_int(ecs_ref_get(world, &r, Position)->x, 10);
    test_int(ecs_ref_get(world, &r, Position)->y, 20);

    ecs_remove(world, e, Velocity);

    ecs_delete_with(world, ecs_id(Velocity)); // deletes table

    ecs_set(world, e, Mass, {100}); // move to new table w/recycled id

    test_int(ecs_ref_get(world, &r, Position)->x, 10);
    test_int(ecs_ref_get(world, &r, Position)->y, 20);

    ecs_fini(world);
}

void Reference_recycled_table_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {1, 2});

    ecs_ref_t r = ecs_ref_init(world, e, Position);
    test_int(ecs_ref_get(world, &r, Position)->x, 10);
    test_int(ecs_ref_get(world, &r, Position)->y, 20);

    ecs_remove(world, e, Velocity);

    ecs_delete_with(world, ecs_id(Velocity)); // deletes table

    ecs_set(world, e, Mass, {100}); // move to new table w/recycled id

    test_int(ecs_ref_get(world, &r, Position)->x, 10);
    test_int(ecs_ref_get(world, &r, Position)->y, 20);

    ecs_remove(world, e, Mass);
    ecs_delete_with(world, ecs_id(Mass));
    ecs_add(world, e, Foo);

    uint64_t table_id = r.table_id;

    test_int(ecs_ref_get(world, &r, Position)->x, 10);
    test_int(ecs_ref_get(world, &r, Position)->y, 20);

    test_assert(table_id != r.table_id);

    ecs_fini(world);
}

void Reference_ref_after_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {11, 20}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {12, 20}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(Position, {13, 20}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(Position, {14, 20}));

    ecs_ref_t r = ecs_ref_init(world, e1, Position);
    {
        Position *p = ecs_ref_get(world, &r, Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 20);
    }

    uint16_t table_version = r.table_version;
    uint32_t table_version_fast = r.table_version_fast;

    ecs_delete(world, e4);
    ecs_delete(world, e3);
    ecs_delete(world, e2);

    test_int(ecs_table_size(ecs_get_table(world, e1)), 4);
    test_int(ecs_table_count(ecs_get_table(world, e1)), 1);

    ecs_shrink(world);

    test_int(ecs_table_size(ecs_get_table(world, e1)), 1);
    test_int(ecs_table_count(ecs_get_table(world, e1)), 1);

    {
        Position *p = ecs_ref_get(world, &r, Position);
        test_assert(r.table_version != table_version);
        test_assert(r.table_version_fast != table_version_fast);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Reference_ref_after_shrink_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {11, 20}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {12, 20}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(Position, {13, 20}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(Position, {14, 20}));

    ecs_delete(world, e4);
    ecs_delete(world, e3);
    ecs_delete(world, e2);

    ecs_ref_t r = ecs_ref_init(world, e1, Position);
    {
        Position *p = ecs_ref_get(world, &r, Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 20);
    }

    uint16_t table_version = r.table_version;
    uint32_t table_version_fast = r.table_version_fast;

    test_int(ecs_table_size(ecs_get_table(world, e1)), 4);
    test_int(ecs_table_count(ecs_get_table(world, e1)), 1);

    ecs_shrink(world);

    test_int(ecs_table_size(ecs_get_table(world, e1)), 1);
    test_int(ecs_table_count(ecs_get_table(world, e1)), 1);

    {
        Position *p = ecs_ref_get(world, &r, Position);
        test_assert(r.table_version != table_version);
        test_assert(r.table_version_fast != table_version_fast);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Reference_ref_after_shrink_w_freed_pages(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    int32_t COUNT = 5000;
    
    ecs_entity_t *entities = ecs_os_malloc_n(ecs_entity_t, COUNT);
    ecs_ref_t *refs = ecs_os_malloc_n(ecs_ref_t, COUNT);

    for (int i = 0; i < COUNT; i ++) {
        entities[i] = ecs_insert(world, ecs_value(Position, {10 + i, 20}));
        refs[i] = ecs_ref_init(world, entities[i], Position);
    }

    for (int i = 0; i < COUNT; i ++) {
        Position *p = ecs_ref_get(world, &refs[i], Position);
        test_int(p->x, 10 + i);
        test_int(p->y, 20);
    }

    for (int i = 1; i < COUNT; i ++) {
        ecs_delete(world, entities[i]);
    }

    ecs_shrink(world);

    {
        Position *p = ecs_ref_get(world, &refs[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    for (int i = 1; i < COUNT; i ++) {
        test_assert(ecs_ref_get(world, &refs[i], Position) == NULL);
    }

    ecs_os_free(entities);
    ecs_os_free(refs);

    ecs_fini(world);
}

void Reference_ref_from_ptr(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    Position *ptr = ecs_get_mut(world, e, Position);
    test_assert(ptr != NULL);

    ecs_ref_t ref = ecs_ref_from_ptr(world, e, ecs_id(Position), ptr);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p == ptr);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_ref_from_ptr_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    Position *ptr = ecs_get_mut(world, e, Position);
    test_assert(ptr != NULL);

    ecs_ref_t ref = ecs_ref_from_ptr(world, e, ecs_id(Position), ptr);

    ecs_add(world, e, Velocity);

    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_assert(p != ptr);
    test_assert(p == ecs_get(world, e, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_ref_from_ptr_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    Position *ptr = ecs_get_mut(world, e, Position);
    test_assert(ptr != NULL);

    ecs_ref_t ref = ecs_ref_from_ptr(world, e, ecs_id(Position), ptr);

    ecs_delete(world, e);

    test_assert(ecs_ref_get(world, &ref, Position) == NULL);

    ecs_fini(world);
}

void Reference_ref_from_ptr_inherited(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_assert(ptr == ecs_get(world, base, Position));

    test_expect_abort();
    ecs_ref_from_ptr(
        world, e, ecs_id(Position), ECS_CONST_CAST(Position*, ptr));
}

void Reference_ref_from_ptr_invalid_ptr(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    Position p = {10, 20};

    test_expect_abort();
    ecs_ref_from_ptr(world, e, ecs_id(Position), &p);
}

static int ref_on_set_invoked = 0;
static ecs_entity_t ref_on_set_entity = 0;
static int32_t ref_on_set_x = 0;

static void RefOnSet(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    test_int(it->count, 1);
    ref_on_set_invoked ++;
    ref_on_set_entity = it->entities[0];
    ref_on_set_x = p[0].x;
}

void Reference_ref_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    p->x = 30;

    ecs_ref_modified(world, &ref, Position);
    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_w_on_set_hook(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = RefOnSet
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    p->x = 30;

    ecs_ref_modified(world, &ref, Position);
    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_new_w(world, Position);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    ecs_add(world, e, Velocity);

    Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    p->x = 30;

    ecs_ref_modified(world, &ref, Position);
    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_before_update(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_new_w(world, Position);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    ecs_add(world, e, Velocity);
    ecs_get_mut(world, e, Position)->x = 30;

    ecs_ref_modified(world, &ref, Position);
    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    p->x = 30;

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_ref_modified(stage, &ref, Position);
    test_int(ref_on_set_invoked, 0);
    ecs_merge(stage);

    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_staged(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    p->x = 30;

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_ref_modified(stage, &ref, Position);
    test_int(ref_on_set_invoked, 0);
    ecs_readonly_end(world);

    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_change_detection(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .inout = EcsIn }},
        .cache_kind = EcsQueryCacheAuto,
        .flags = EcsQueryDetectChanges
    });
    test_bool(ecs_query_changed(q), true);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) { }
    test_bool(ecs_query_changed(q), false);

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    ecs_ref_modified(world, &ref, Position);
    test_bool(ecs_query_changed(q), true);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Reference_ref_modified_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ref_on_set_invoked = 0;

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    p->x = 30;

    ecs_ref_modified(world, &ref, Position);
    test_int(ref_on_set_invoked, 1);
    test_uint(ref_on_set_entity, e);
    test_int(ref_on_set_x, 30);

    ecs_fini(world);
}

void Reference_ref_modified_after_remove(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RefOnSet
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    ecs_remove(world, e, Position);

    test_expect_abort();
    ecs_ref_modified(world, &ref, Position);
}

void Reference_get_ref_after_remove_all_from_kept_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    ecs_set(world, c, Position, {10, 20});
    ecs_add(world, c, Tag);

    ecs_entity_t i_1 = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t i_2 = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t children_1 = ecs_get_ordered_children(world, i_1);
    test_int(children_1.count, 1);
    ecs_entity_t ic_1 = children_1.ids[0];

    ecs_entities_t children_2 = ecs_get_ordered_children(world, i_2);
    test_int(children_2.count, 1);
    ecs_entity_t ic_2 = children_2.ids[0];

    test_assert(ecs_has(world, ic_1, Tag));
    test_assert(ecs_has(world, ic_2, Tag));
    ecs_set(world, ic_1, Position, {30, 40});

    /* Move one instance child to the table without Tag, so that it is not 
     * empty when the table of the other child is merged into it. */
    ecs_remove(world, ic_2, Tag);

    ecs_ref_t ref = ecs_ref_init(world, ic_1, Position);
    const Position *ptr = ecs_ref_get(world, &ref, Position);
    test_assert(ptr != NULL);
    test_assert(ptr == ecs_get(world, ic_1, Position));
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_remove_all(world, Tag);
    test_assert(!ecs_has(world, ic_1, Tag));

    ptr = ecs_ref_get(world, &ref, Position);
    test_assert(ptr != NULL);
    test_assert(ptr == ecs_get(world, ic_1, Position));
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_fini(world);
}

void Reference_ref_get_const(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    bool current = false;
    const Position *p = ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current);
    test_bool(current, true);
    test_assert(p != NULL);
    test_assert(p == ecs_get(world, e, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_ref_get_const_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    ecs_add(world, e, Velocity);

    bool current = true;
    const Position *p = ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current);
    test_bool(current, false);
    test_assert(p == NULL);

    ecs_ref_update(world, &ref, ecs_id(Position));

    p = ecs_ref_get_const(world, &ref, ecs_id(Position), &current);
    test_bool(current, true);
    test_assert(p != NULL);
    test_assert(p == ecs_get(world, e, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reference_ref_get_const_does_not_update(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    ecs_add(world, e, Velocity);

    ecs_ref_t copy = ref;

    bool current = true;
    test_assert(NULL == ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current));
    test_bool(current, false);
    test_assert(0 == memcmp(&ref, &copy, sizeof(ecs_ref_t)));

    test_assert(NULL == ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current));
    test_bool(current, false);

    ecs_ref_update(world, &copy, ecs_id(Position));
    const Position *p = ecs_ref_get_const(
        world, &copy, ecs_id(Position), &current);
    test_bool(current, true);
    test_assert(p == ecs_get(world, e, Position));

    test_assert(NULL == ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current));
    test_bool(current, false);

    ecs_fini(world);
}

void Reference_ref_get_const_after_remove_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    ecs_remove(world, e, Position);

    bool current = true;
    test_assert(NULL == ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current));
    test_bool(current, false);

    ecs_ref_update(world, &ref, ecs_id(Position));

    current = false;
    test_assert(NULL == ecs_ref_get_const(
        world, &ref, ecs_id(Position), &current));
    test_bool(current, true);

    ecs_fini(world);
}

void Reference_ref_get_after_many_table_changes(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    /* Grow table so that component storage is reallocated */
    int32_t i, count = 4096;
    ecs_entity_t *tmp = ecs_os_malloc_n(ecs_entity_t, count);
    for (i = 0; i < count; i ++) {
        tmp[i] = ecs_insert(world, ecs_value(Position, {1, 1}));
    }
    for (i = 0; i < count; i ++) {
        ecs_delete(world, tmp[i]);
    }
    ecs_os_free(tmp);

    for (i = 0; i < 40000; i ++) {
        ecs_ref_t r = ref;
        test_assert(ecs_ref_get(world, &r, Position) == 
            ecs_get(world, e, Position));

        ecs_entity_t d = ecs_insert(world, ecs_value(Position, {2, 2}));

        r = ref;
        test_assert(ecs_ref_get(world, &r, Position) == 
            ecs_get(world, e, Position));

        ecs_delete(world, d);
    }

    ecs_fini(world);
}

void Reference_get_ref_after_delete_in_other_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    uint32_t base = (uint32_t)ecs_get_max_id(world) + 1000;
    const ecs_entity_range_t *lo = ecs_entity_range_new(world, 1, base - 1);
    const ecs_entity_range_t *hi = ecs_entity_range_new(world, base, 0);

    ecs_entity_range_set(world, hi);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_entity_range_set(world, lo);
    ecs_delete(world, e);

    test_assert(ecs_ref_get(world, &ref, Position) == NULL);

    ecs_fini(world);
}

void Reference_get_ref_after_remove_dont_fragment_component(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_ref_t ref = ecs_ref_init(world, e, Position);
    const Position *p = ecs_ref_get(world, &ref, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_assert(ecs_ref_get(world, &ref, Position) == NULL);

    ecs_fini(world);
}
