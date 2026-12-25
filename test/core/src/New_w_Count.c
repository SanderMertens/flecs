#include <core.h>

static ECS_COMPONENT_DECLARE(Position);
static ECS_COMPONENT_DECLARE(Velocity);

void New_w_Count_empty(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_t *ids = ecs_bulk_new_w_id(world, 0, 1000);
    test_assert(ids != NULL);

    int i;
    for (i = 0; i < 1000; i ++) {
        test_assert(ids[i] != 0);
    }

    ecs_fini(world);
}

void New_w_Count_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    const ecs_entity_t *ids = ecs_bulk_new(world, Position, 1000);
    test_assert(ids != NULL);

    int i;
    for (i = 0; i < 1000; i ++) {
        ecs_entity_t e = ids[i];
        test_assert(e != 0);
        test_assert(ecs_has(world, e, Position));
    }

    test_int(ecs_count(world, Position), 1000);

    ecs_fini(world);
}

void New_w_Count_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    const ecs_entity_t *ids = ecs_bulk_new_w_id(world, Tag, 1000);
    test_assert(ids != NULL);
    test_int(ecs_count_id(world, Tag), 1000);

    int i;
    for (i = 0; i < 1000; i ++) {
        ecs_entity_t e = ids[i];
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Tag));
    }

    ecs_fini(world);
}

void New_w_Count_bulk_init_empty(void) {
    ecs_world_t *world = ecs_mini();

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_get_table(world, entities[0]) != NULL);
    test_assert(ecs_get_table(world, entities[1]) != NULL);
    test_assert(ecs_get_table(world, entities[2]) != NULL);

    ecs_fini(world);
}

void New_w_Count_bulk_init_empty_w_entities(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t ents[] = {1000, 1001, 1002};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .entities = ents,
        .count = 3
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_uint(entities[0], 1000);
    test_uint(entities[1], 1001);
    test_uint(entities[2], 1002);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    ecs_fini(world);
}

void New_w_Count_bulk_init_1_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {Tag}
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Tag));
    test_assert(ecs_has(world, entities[1], Tag));
    test_assert(ecs_has(world, entities[2], Tag));

    ecs_fini(world);
}

void New_w_Count_bulk_init_1_tag_w_entities(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t ents[] = {1000, 1001, 1002};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .entities = ents,
        .count = 3,
        .ids = {Tag}
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_uint(entities[0], 1000);
    test_uint(entities[1], 1001);
    test_uint(entities[2], 1002);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Tag));
    test_assert(ecs_has(world, entities[1], Tag));
    test_assert(ecs_has(world, entities[2], Tag));

    ecs_fini(world);
}

void New_w_Count_bulk_init_2_tags(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {TagA, TagB}
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], TagA));
    test_assert(ecs_has(world, entities[1], TagA));
    test_assert(ecs_has(world, entities[2], TagA));

    test_assert(ecs_has(world, entities[0], TagB));
    test_assert(ecs_has(world, entities[1], TagB));
    test_assert(ecs_has(world, entities[2], TagB));

    ecs_fini(world);
}

void New_w_Count_bulk_init_1_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position)}
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    test_assert( ecs_get(world, entities[0], Position) != NULL);
    test_assert( ecs_get(world, entities[1], Position) != NULL);
    test_assert( ecs_get(world, entities[2], Position) != NULL);

    ecs_fini(world);
}

void New_w_Count_bulk_init_2_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position), ecs_id(Velocity)}
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    test_assert(ecs_has(world, entities[0], Velocity));
    test_assert(ecs_has(world, entities[1], Velocity));
    test_assert(ecs_has(world, entities[2], Velocity));

    test_assert( ecs_get(world, entities[0], Position) != NULL);
    test_assert( ecs_get(world, entities[1], Position) != NULL);
    test_assert( ecs_get(world, entities[2], Position) != NULL);

    test_assert( ecs_get(world, entities[0], Velocity) != NULL);
    test_assert( ecs_get(world, entities[1], Velocity) != NULL);
    test_assert( ecs_get(world, entities[2], Velocity) != NULL);

    ecs_fini(world);
}

void New_w_Count_bulk_init_1_component_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Position p[] = {
        {10, 20},
        {30, 40},
        {50, 60}
    };

    void *data[] = {p};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position)},
        .data = data
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));


    const Position *ptr;
    ptr = ecs_get(world, entities[0], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get(world, entities[1], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ptr = ecs_get(world, entities[2], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 50);
    test_int(ptr->y, 60);

    ecs_fini(world);
}

void New_w_Count_bulk_init_2_components_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Position p[] = {
        {10, 20},
        {30, 40},
        {50, 60}
    };

    Velocity v[] = {
        {1, 2},
        {3, 4},
        {5, 6}
    };

    void *data[] = {p, v};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position), ecs_id(Velocity)},
        .data = data
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    test_assert(ecs_has(world, entities[0], Velocity));
    test_assert(ecs_has(world, entities[1], Velocity));
    test_assert(ecs_has(world, entities[2], Velocity));

    {
    const Position *ptr;
    ptr = ecs_get(world, entities[0], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get(world, entities[1], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ptr = ecs_get(world, entities[2], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 50);
    test_int(ptr->y, 60);
    }

    {
    const Velocity *ptr;
    ptr = ecs_get(world, entities[0], Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1);
    test_int(ptr->y, 2);

    ptr = ecs_get(world, entities[1], Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 3);
    test_int(ptr->y, 4);

    ptr = ecs_get(world, entities[2], Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 5);
    test_int(ptr->y, 6);
    }

    ecs_fini(world);
}

void New_w_Count_bulk_init_2_components_tag_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Position p[] = {
        {10, 20},
        {30, 40},
        {50, 60}
    };

    Velocity v[] = {
        {1, 2},
        {3, 4},
        {5, 6}
    };

    void *data[] = {p, NULL, v};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position), Tag, ecs_id(Velocity)},
        .data = data
    });

    test_assert(entities != NULL);

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);
    test_assert(entities[2] != 0);

    test_assert(entities[0] != entities[1]);
    test_assert(entities[0] != entities[2]);
    test_assert(entities[0] != entities[1]);
    test_assert(entities[1] != entities[2]);

    test_assert(ecs_is_alive(world, entities[0]));
    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(ecs_is_alive(world, entities[2]));

    test_assert(ecs_has(world, entities[0], Tag));
    test_assert(ecs_has(world, entities[1], Tag));
    test_assert(ecs_has(world, entities[2], Tag));

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    test_assert(ecs_has(world, entities[0], Velocity));
    test_assert(ecs_has(world, entities[1], Velocity));
    test_assert(ecs_has(world, entities[2], Velocity));

    {
    const Position *ptr;
    ptr = ecs_get(world, entities[0], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get(world, entities[1], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ptr = ecs_get(world, entities[2], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 50);
    test_int(ptr->y, 60);
    }

    {
    const Velocity *ptr;
    ptr = ecs_get(world, entities[0], Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1);
    test_int(ptr->y, 2);

    ptr = ecs_get(world, entities[1], Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 3);
    test_int(ptr->y, 4);

    ptr = ecs_get(world, entities[2], Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 5);
    test_int(ptr->y, 6);
    }

    ecs_fini(world);
}

void New_w_Count_add_after_bulk(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;

    const ecs_entity_t *ids = ecs_bulk_new_w_id(world, Tag, 10);
    test_assert(ids != NULL);
    test_int(ecs_count_id(world, Tag), 10);

    int i;
    for (i = 0; i < 10; i ++) {
        ecs_entity_t e = ids[i];
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Tag));
    }

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    test_assert(ecs_has(world, e, Tag));

    ecs_fini(world);
}

void New_w_Count_add_after_bulk_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    const ecs_entity_t *ids = ecs_bulk_new(world, Position, 10);
    test_assert(ids != NULL);
    test_int(ecs_count(world, Position), 10);

    int i;
    for (i = 0; i < 10; i ++) {
        ecs_entity_t e = ids[i];
        test_assert(e != 0);
        test_assert(ecs_has(world, e, Position));
    }

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void New_w_Count_add_after_bulk_w_ctor(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor
    });

    const ecs_entity_t *ids = ecs_bulk_new(world, Position, 10);
    test_assert(ids != NULL);
    test_int(ecs_count(world, Position), 10);

    int i;
    for (i = 0; i < 10; i ++) {
        ecs_entity_t e = ids[i];
        test_assert(e != 0);
        test_assert(ecs_has(world, e, Position));
    }

    ecs_entity_t e = ecs_new(world);

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void New_w_Count_recycle_1_of_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);

    /* ecs_entity_t e0 = */ ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_delete(world, e1);

    const ecs_entity_t *ids = ecs_bulk_new_w_id(world, tag, 2);
    test_assert(ids[0] != 0);
    test_assert(ids[1] != 0);
    test_assert(ids[0] != e1);
    test_assert((uint32_t)ids[0] == e1);

    ecs_fini(world);
}

void New_w_Count_recycle_1_of_3(void) {
  ecs_world_t *world = ecs_mini();

  ecs_entity_t tag = ecs_new(world);

  /* ecs_entity_t e0 = */ ecs_new(world);
  ecs_entity_t e1 = ecs_new(world);
  ecs_delete(world, e1);

  const ecs_entity_t *ids = ecs_bulk_new_w_id(world, tag, 3);
  test_assert(ids[0] != 0);
  test_assert(ids[1] != 0);
  test_assert(ids[2] != 0);
  test_assert(ids[0] != e1);
  test_assert((uint32_t)ids[0] == e1);

  ecs_fini(world);
}

void New_w_Count_recycle_2_of_3(void) {
  ecs_world_t *world = ecs_mini();

  ecs_entity_t tag = ecs_new(world);

  ecs_entity_t e0 = ecs_new(world);
  ecs_entity_t e1 = ecs_new(world);
  ecs_delete(world, e1);
  ecs_delete(world, e0);

  const ecs_entity_t *ids = ecs_bulk_new_w_id(world, tag, 3);
  test_assert(ids[0] != 0);
  test_assert(ids[1] != 0);
  test_assert(ids[2] != 0);
  test_assert(ids[0] != e0);
  test_assert(ids[1] != e1);
  test_assert((uint32_t)ids[0] == e0);
  test_assert((uint32_t)ids[1] == e1);

  ecs_fini(world);
}

void New_w_Count_bulk_init_w_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_table_t *table = ecs_table_add_id(world, NULL, Tag);
    ecs_bulk_desc_t desc = {0};
    desc.count = 3;
    desc.table = table;
    const ecs_entity_t *entities = ecs_bulk_init(world, &desc);

    test_assert(entities != NULL);
    test_assert(ecs_has(world, entities[0], Tag));
    test_assert(ecs_has(world, entities[1], Tag));
    test_assert(ecs_has(world, entities[2], Tag));
    test_assert(ecs_get_table(world, entities[0]) == table);
    test_assert(ecs_get_table(world, entities[1]) == table);
    test_assert(ecs_get_table(world, entities[2]) == table);
    test_int(3, ecs_count(world, Tag));

    ecs_delete_with(world, Tag);
    test_int(0, ecs_count(world, Tag));

    ecs_fini(world);
}

void New_w_Count_bulk_ids_w_1_exceed_32_bits(void) {
	install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    const ecs_entity_range_t *range = ecs_entity_range_new(world, UINT32_MAX, 0);
    ecs_entity_range_set(world, range);
    ecs_bulk_new_w_id(world, Tag, 1);
    test_expect_abort();
    ecs_bulk_new_w_id(world, Tag, 1);

    ecs_fini(world);
}

void New_w_Count_bulk_ids_w_2_exceed_32_bits(void) {
	install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    const ecs_entity_range_t *range = ecs_entity_range_new(world, UINT32_MAX, 0);
    ecs_entity_range_set(world, range);
    test_expect_abort();
    ecs_bulk_new_w_id(world, Tag, 2);

    ecs_fini(world);
}

void New_w_Count_bulk_init_w_alive_entity(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t ents[] = {ecs_new(world)};

    test_expect_abort();

    ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .entities = ents,
        .count = 1
    });
}

static void hook_w_add(ecs_iter_t *it) {
    for (int i = 0; i < it->count; i ++) {
        ecs_set(it->stage, it->entities[i], Velocity, {1, 2});
    }
}

void New_w_Count_bulk_init_w_cmd_in_on_add_hook(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_set_hooks(world, Position, {
        .on_add = hook_w_add
    });

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position)}
    });

    for (int i = 0; i < 3; i ++) {
        const Velocity *v = ecs_get(world, entities[i], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void New_w_Count_bulk_init_w_cmd_in_on_add_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
        },
        .callback = hook_w_add,
        .events = { EcsOnAdd }
    });

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position)}
    });

    for (int i = 0; i < 3; i ++) {
        const Velocity *v = ecs_get(world, entities[i], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void New_w_Count_bulk_init_tag_w_data(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    Position p[] = {
        {10, 20},
        {30, 40}
    };

    void *data[] = {p};

    test_expect_abort();

    ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 2,
        .ids = {Tag},
        .data = data
    });
}

static int bulk_init_on_add_invoked = 0;

static void bulk_init_on_add(ecs_iter_t *it) {
    bulk_init_on_add_invoked += it->count;
}

void New_w_Count_bulk_init_w_table_on_add_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .callback = bulk_init_on_add,
        .events = { EcsOnAdd }
    });

    ecs_table_t *table = ecs_table_add_id(world, NULL, ecs_id(Position));

    bulk_init_on_add_invoked = 0;

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .table = table
    });

    test_assert(entities != NULL);
    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));
    test_int(bulk_init_on_add_invoked, 3);

    ecs_fini(world);
}

void New_w_Count_bulk_init_w_table_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_table_t *table = ecs_table_add_id(world, NULL, ecs_id(Position));

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .table = table
    });

    test_assert(entities != NULL);

    for (int i = 0; i < 3; i ++) {
        test_assert(ecs_has(world, entities[i], Position));
        test_assert(ecs_get(world, entities[i], Position) != NULL);
    }

    ecs_fini(world);
}

void New_w_Count_bulk_init_w_table_from_table_find_w_with(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ecs_add_pair(world, TagA, EcsWith, TagB);

    ecs_table_t *table = ecs_table_find(world, &TagA, 1);
    test_assert(table != NULL);

    const ecs_entity_t *ids = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 1,
        .table = table
    });
    test_assert(ids != NULL);
    test_assert(ecs_has(world, ids[0], TagA));
    test_assert(ecs_has(world, ids[0], TagB));

    ecs_fini(world);
}

void New_w_Count_bulk_init_w_data_for_id_not_in_table(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ecs_add_id(world, ecs_id(Position), EcsExclusive);

    Position a[] = {{1, 2}, {3, 4}};
    Position b[] = {{5, 6}, {7, 8}};

    test_expect_abort_code(ECS_INVALID_PARAMETER);
    ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 2,
        .ids = {
            ecs_pair(ecs_id(Position), TgtA),
            ecs_pair(ecs_id(Position), TgtB)
        },
        .data = (void*[]){ a, b }
    });
}

void New_w_Count_bulk_new_dont_fragment_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsDontFragment);

    const ecs_entity_t *ids = ecs_bulk_new_w_id(world, Foo, 2);
    test_assert(ids != NULL);

    ecs_entity_t e1 = ids[0], e2 = ids[1];
    test_assert(ecs_has(world, e1, Foo));
    test_assert(ecs_has(world, e2, Foo));

    ecs_fini(world);
}

void New_w_Count_bulk_init_dont_fragment_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    const ecs_entity_t *ids = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 2,
        .ids = { ecs_id(Position) }
    });
    test_assert(ids != NULL);

    ecs_entity_t e1 = ids[0], e2 = ids[1];
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    ecs_fini(world);
}

void New_w_Count_bulk_new_count_0(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_bulk_new(world, Foo, 0);
    test_int(ecs_count(world, Foo), 0);

    ecs_bulk_new(world, Foo, 2);
    test_int(ecs_count(world, Foo), 2);

    ecs_fini(world);
}

static void CreateEntitiesOnSet(ecs_iter_t *it) {
    for (int i = 0; i < 20000; i ++) {
        ecs_new(it->stage);
    }

    void *blocks[8];
    for (int i = 0; i < 8; i ++) {
        blocks[i] = ecs_os_calloc(16384 * ECS_SIZEOF(ecs_entity_t));
    }
    for (int i = 0; i < 8; i ++) {
        ecs_os_free(blocks[i]);
    }
}

void New_w_Count_bulk_init_sparse_create_entities_in_on_set_hook(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_set_hooks(world, Position, {
        .on_set = CreateEntitiesOnSet
    });

    for (int i = 0; i < 10000; i ++) {
        ecs_new(world);
    }

    Position values[10];
    for (int i = 0; i < 10; i ++) {
        values[i] = (Position){i, i * 2};
    }

    const ecs_entity_t *ids = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 10,
        .ids = { ecs_id(Position) },
        .data = (void*[]){ values }
    });
    test_assert(ids != NULL);

    for (int i = 0; i < 10; i ++) {
        const Position *p = ecs_get(world, ids[i], Position);
        test_assert(p != NULL);
        test_int(p->x, i);
        test_int(p->y, i * 2);
    }

    ecs_fini(world);
}

static void RemoveFromOtherOnSet(ecs_iter_t *it) {
    ecs_entity_t *other = it->ctx;
    if (it->entities[0] != *other) {
        ecs_remove_id(it->world, *other, it->event_id);
    }
}

void New_w_Count_bulk_init_dont_fragment_remove_from_next_in_on_set_hook(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t entities[] = {5000, 5001};
    ecs_set_hooks(world, Position, {
        .on_set = RemoveFromOtherOnSet,
        .ctx = &entities[1]
    });

    Position values[] = {{10, 20}, {30, 40}};
    const ecs_entity_t *ids = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .entities = entities,
        .count = 2,
        .ids = { ecs_id(Position) },
        .data = (void*[]){ values }
    });
    test_assert(ids != NULL);

    const Position *p = ecs_get(world, entities[0], Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(ecs_is_alive(world, entities[1]));
    test_assert(!ecs_has(world, entities[1], Position));

    ecs_fini(world);
}

static ecs_entity_t on_set_entities[10];
static int32_t on_set_count = 0;

static bool ValidatePosition(ecs_world_t *world, ecs_entity_t e, void *ptr) {
    return true;
}

static void CreateEntitiesInTableOnSet(ecs_iter_t *it) {
    test_int(it->count, 1);
    test_assert(on_set_count < 10);
    on_set_entities[on_set_count ++] = it->entities[0];

    if (on_set_count == 1) {
        ecs_bulk_new_w_id(it->world, ecs_field_id(it, 0), 1000);
    }
}

void New_w_Count_bulk_init_create_entities_in_on_set_hook_w_on_validate_hook(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_set = CreateEntitiesInTableOnSet,
        .on_validate = ValidatePosition
    });

    Position values[10];
    ecs_entity_t entities[10];
    for (int i = 0; i < 10; i ++) {
        values[i] = (Position){i, i * 2};
        entities[i] = 5000 + (ecs_entity_t)i;
    }

    ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .entities = entities,
        .count = 10,
        .ids = { ecs_id(Position) },
        .data = (void*[]){ values }
    });

    test_int(on_set_count, 10);
    for (int i = 0; i < 10; i ++) {
        test_uint(on_set_entities[i], entities[i]);
        const Position *p = ecs_get(world, entities[i], Position);
        test_assert(p != NULL);
        test_int(p->x, i);
        test_int(p->y, i * 2);
    }

    ecs_fini(world);
}

void New_w_Count_bulk_init_w_2_targets_of_exclusive_dont_fragment(void) {
    test_quarantine("25 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Rel);

    ecs_add_id(world, Rel, EcsExclusive);
    ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t tgt = ecs_component(world, {
        .type = { .size = ECS_SIZEOF(Position), .alignment = ECS_ALIGNOF(Position) }
    });

    Position values[] = {{1, 2}, {3, 4}};

    test_expect_abort();

    ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 2,
        .ids = { ecs_pair(Rel, ecs_id(Position)), ecs_pair(Rel, tgt) },
        .data = (void*[]){ values, values }
    });
}
