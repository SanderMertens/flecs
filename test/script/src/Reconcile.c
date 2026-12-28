#include <script.h>

static bool ir_enabled;

void Reconcile_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
}

static void Reconcile_count(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    count[0] += it->count;
}

static void Reconcile_invoked(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    count[0] ++;
}

void Reconcile_keep_entity_ids(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2} }\n"
            "b {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "a { Position: {1, 2} }\n"
        "b {}\n"
        "c {}\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_lookup(world, "b") == b);
    test_assert(ecs_lookup(world, "c") != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reconcile_reopened_struct_add_member(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = "struct P(x: f32)\nP { x { Tag } }\ne { P: {10} }" });
    test_assert(s != 0);
    test_int(ecs_script_update(world, s, 0,
        "struct P(x: f32, y: f32)\nP { y { Tag } }\ne { P: {10, 20} }"), 0);

    ecs_entity_t p = ecs_lookup(world, "P");
    test_int(ecs_get(world, p, EcsComponent)->size, 8);
    test_assert(!ecs_has_id(world, ecs_lookup(world, "P.x"), tag));
    test_assert(ecs_has_id(world, ecs_lookup(world, "P.y"), tag));

    const float *ptr = ecs_get_id(world, ecs_lookup(world, "e"), p);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], 20);

    ecs_fini(world);
}

void Reconcile_unchanged_component_not_set(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Reconcile_count,
        .ctx = &count
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2} }\n"
            "b { Position: {3, 4} }\n"
    });
    test_assert(s != 0);
    test_int(count, 2);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");

    count = 0;
    test_int(0, ecs_script_update(world, s, 0,
        "a { Position: {1, 2} }\n"
        "b { Position: {5, 6} }\n"));
    test_int(count, 1);

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_lookup(world, "b") == b);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Reconcile_remove_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Reconcile_count,
        .ctx = &count
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a {\n"
            "  Position: {1, 2}\n"
            "  Velocity: {3, 4}\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(ecs_has(world, a, Velocity));

    test_int(0, ecs_script_update(world, s, 0,
        "a {\n"
        "  Position: {1, 2}\n"
        "}\n"));

    test_int(count, 1);
    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_has(world, a, Position));
    test_assert(!ecs_has(world, a, Velocity));

    ecs_fini(world);
}

void Reconcile_remove_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a {\n"
            "  Foo\n"
            "  Bar\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "a {\n"
        "  Bar\n"
        "}\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(!ecs_has(world, a, Foo));
    test_assert(ecs_has(world, a, Bar));

    ecs_fini(world);
}

void Reconcile_add_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "a { Foo }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "a {\n"
        "  Foo\n"
        "  Position: {10, 20}\n"
        "}\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_has(world, a, Foo));

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reconcile_delete_undeclared_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a {}\n"
            "b {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(0, ecs_script_update(world, s, 0, "a {}\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(!ecs_is_alive(world, b));
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Reconcile_rename_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Foo }\n"
            "b {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "c { Foo }\n"
        "b {}\n"));

    test_assert(!ecs_is_alive(world, a));
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") == b);

    ecs_entity_t c = ecs_lookup(world, "c");
    test_assert(c != 0);
    test_assert(ecs_has(world, c, Foo));

    ecs_fini(world);
}

void Reconcile_keep_child_ids(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "parent {\n"
            "  a { Foo }\n"
            "  b {}\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t a = ecs_lookup(world, "parent.a");
    ecs_entity_t b = ecs_lookup(world, "parent.b");
    test_assert(parent != 0);
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "parent {\n"
        "  a {}\n"
        "  c {}\n"
        "}\n"));

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.a") == a);
    test_assert(!ecs_has(world, a, Foo));
    test_assert(!ecs_is_alive(world, b));

    ecs_entity_t c = ecs_lookup(world, "parent.c");
    test_assert(c != 0);
    test_assert(ecs_has_pair(world, c, EcsChildOf, parent));

    ecs_fini(world);
}

void Reconcile_child_order(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "parent {\n"
            "  flecs.core.OrderedChildren\n"
            "  a {}\n"
            "  b {}\n"
            "  c {}\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t a = ecs_lookup(world, "parent.a");
    ecs_entity_t b = ecs_lookup(world, "parent.b");
    ecs_entity_t c = ecs_lookup(world, "parent.c");
    test_assert(parent != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_uint(children.ids[0], a);
        test_uint(children.ids[1], b);
        test_uint(children.ids[2], c);
    }

    test_int(0, ecs_script_update(world, s, 0,
        "parent {\n"
        "  flecs.core.OrderedChildren\n"
        "  c {}\n"
        "  d {}\n"
        "  a {}\n"
        "  b {}\n"
        "}\n"));

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.a") == a);
    test_assert(ecs_lookup(world, "parent.b") == b);
    test_assert(ecs_lookup(world, "parent.c") == c);

    ecs_entity_t d = ecs_lookup(world, "parent.d");
    test_assert(d != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 4);
        test_uint(children.ids[0], c);
        test_uint(children.ids[1], d);
        test_uint(children.ids[2], a);
        test_uint(children.ids[3], b);
    }

    ecs_fini(world);
}

void Reconcile_conditional_entity_recreated(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *code =
        "const v = 1\n"
        "if $v == 1 {\n"
        "  a { Foo }\n"
        "}\n"
        "b {}\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    test_int(0, ecs_script_update(world, s, 0, code));

    test_assert(!ecs_is_alive(world, a));
    ecs_entity_t a_2 = ecs_lookup(world, "a");
    test_assert(a_2 != 0);
    test_assert(ecs_has(world, a_2, Foo));
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Reconcile_for_entity_recreated(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *code =
        "for i in 0..2 {\n"
        "  \"e_{i}\" { Foo }\n"
        "}\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(s != 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    test_assert(e_0 != 0);
    test_assert(e_1 != 0);

    test_int(0, ecs_script_update(world, s, 0, code));

    test_assert(!ecs_is_alive(world, e_0));
    test_assert(!ecs_is_alive(world, e_1));
    test_assert(ecs_has(world, ecs_lookup(world, "e_0"), Foo));
    test_assert(ecs_has(world, ecs_lookup(world, "e_1"), Foo));

    ecs_fini(world);
}

void Reconcile_anonymous_entity_recreated(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *code = "_ { Foo }\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(s != 0);

    ecs_iter_t it = ecs_each(world, Foo);
    test_bool(true, ecs_each_next(&it));
    test_int(it.count, 1);
    ecs_entity_t e = it.entities[0];
    test_bool(false, ecs_each_next(&it));

    test_int(0, ecs_script_update(world, s, 0, code));

    test_assert(!ecs_is_alive(world, e));
    test_int(ecs_count(world, Foo), 1);

    ecs_fini(world);
}

void Reconcile_prefab_change_updates_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab Base { Position: {1, 2} }\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "prefab Base { Position: {3, 4} }\n"
        "inst : Base {}\n"));

    test_assert(ecs_lookup(world, "Base") == base);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);
    test_assert(ecs_has_pair(world, inst, EcsIsA, base));

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_prefab_value_change_keeps_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab Base { Position: {1, 2} }\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "prefab Base { Position: {3, 4} }\n"
        "inst : Base {}\n"));

    test_assert(ecs_lookup(world, "inst") == inst);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_prefab_child_value_change_keeps_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
            "prefab Base { a { Position: {1, 2} }\n b { Position: {5, 6} } }\n"
            "inst : Base { Position: {10, 20} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    ecs_entity_t a = ecs_lookup(world, "inst.a");
    ecs_entity_t b = ecs_lookup(world, "inst.b");
    test_assert(inst != 0);
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base { a { Position: {3, 4} }\n b { Position: {5, 6} } }\n"
        "inst : Base { Position: {10, 20} }\n"));

    test_assert(ecs_lookup(world, "inst") == inst);
    test_assert(ecs_lookup(world, "inst.a") == a);
    test_assert(ecs_lookup(world, "inst.b") == b);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reconcile_prefab_child_value_change_keeps_override(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
            "prefab Base { a { Position: {1, 2} } }\n"
            "inst : Base { a { Position: {7, 8} } }\n"
            "plain : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "inst.a");
    ecs_entity_t plain_a = ecs_lookup(world, "plain.a");
    test_assert(a != 0);
    test_assert(plain_a != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base { a { Position: {3, 4} } }\n"
        "inst : Base { a { Position: {7, 8} } }\n"
        "plain : Base {}\n"));

    test_assert(ecs_lookup(world, "inst.a") == a);
    test_assert(ecs_lookup(world, "plain.a") == plain_a);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 7);
    test_int(p->y, 8);

    p = ecs_get(world, plain_a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_prefab_child_value_change_keeps_instance_in_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t prefabs = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "prefabs" }),
        .code =
            "@tree ChildOf\n"
            "prefab Base { a { Position: {1, 2} } }\n"
    });
    test_assert(prefabs != 0);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    ecs_entity_t a = ecs_lookup(world, "inst.a");
    test_assert(inst != 0);
    test_assert(a != 0);

    test_int(0, ecs_script_update(world, prefabs, 0,
        "@tree ChildOf\n"
        "prefab Base { a { Position: {3, 4} } }\n"));

    test_assert(ecs_lookup(world, "inst") == inst);
    test_assert(ecs_lookup(world, "inst.a") == a);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_prefab_new_child_instantiated(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
            "prefab Base { a { Position: {1, 2} } }\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base { a { Position: {1, 2} }\n b { Position: {3, 4} } }\n"
        "inst : Base {}\n"));

    ecs_entity_t b = ecs_lookup(world, "inst.b");
    test_assert(b != 0);

    const Position *p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_prefab_child_value_change_updates_inherited_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
            "prefab Base { a { Position: {1, 2} } }\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "inst.a");
    test_assert(a != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base { a { Position: {3, 4} } }\n"
        "inst : Base {}\n"));

    test_assert(ecs_lookup(world, "inst.a") == a);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_prefab_child_value_change_keeps_values_script_did_not_change(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
            "prefab Base { a { Position: {1, 2}\n Velocity: {5, 6} } }\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "inst.a");
    test_assert(a != 0);
    ecs_set(world, a, Velocity, {7, 8});

    test_int(0, ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base { a { Position: {3, 4}\n Velocity: {5, 6} } }\n"
        "inst : Base {}\n"));

    test_assert(ecs_lookup(world, "inst.a") == a);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    const Velocity *v = ecs_get(world, a, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 7);
    test_int(v->y, 8);

    ecs_fini(world);
}

void Reconcile_change_base(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab A { Position: {1, 2} }\n"
            "prefab B { Position: {3, 4} }\n"
            "inst : A {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");

    test_int(0, ecs_script_update(world, s, 0,
        "prefab A { Position: {1, 2} }\n"
        "prefab B { Position: {3, 4} }\n"
        "inst : B {}\n"));

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);
    test_assert(!ecs_has_pair(world, inst, EcsIsA, a));
    test_assert(ecs_has_pair(world, inst, EcsIsA, b));

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_with_block(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "with Foo {\n"
            "  a {}\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(ecs_has(world, a, Foo));

    test_int(0, ecs_script_update(world, s, 0,
        "with Bar {\n"
        "  a {}\n"
        "}\n"));

    a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(!ecs_has(world, a, Foo));
    test_assert(ecs_has(world, a, Bar));

    ecs_fini(world);
}

void Reconcile_change_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "const v = 1\n"
            "a { Position: {$v, 2} }\n"
    });
    test_assert(s != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "const v = 5\n"
        "a { Position: {$v, 2} }\n"));

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reconcile_template_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "template Tree {\n"
            "  prop h: f32 = 1\n"
            "  trunk { Position: {0, $h} }\n"
            "}\n"
            "t1 { Tree: {h: 2} }\n"
    });
    test_assert(s != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "template Tree {\n"
        "  prop h: f32 = 1\n"
        "  trunk { Position: {0, $h} }\n"
        "}\n"
        "t1 { Tree: {h: 3} }\n"));

    ecs_entity_t trunk = ecs_lookup(world, "t1.trunk");
    test_assert(trunk != 0);

    const Position *p = ecs_get(world, trunk, Position);
    test_assert(p != NULL);
    test_int(p->y, 3);

    ecs_fini(world);
}

void Reconcile_failed_update(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "a { Foo }\n"
    });
    test_assert(s != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "a { Foo }\nb { Unknown }\n") != 0);
    ecs_log_set_level(-1);

    test_int(0, ecs_script_update(world, s, 0, "a { Foo }\n"));

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(ecs_has(world, a, Foo));
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Reconcile_restore_modified_value(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *code = "a { Position: {1, 2} }\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    ecs_set(world, a, Position, {10, 20});

    test_int(0, ecs_script_update(world, s, 0, code));

    test_assert(ecs_lookup(world, "a") == a);
    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reconcile_empty_update_deletes_template_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "template Switch {\n"
            "  mut on: bool = false\n"
            "  base {}\n"
            "}\n"
            "template Lever : Switch {\n"
            "  handle {}\n"
            "}\n"
            "lever { Lever: {} }\n"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "lever.handle") != 0);

    test_int(0, ecs_script_update(world, s, 0, ""));

    test_assert(ecs_lookup(world, "Switch") == 0);
    test_assert(ecs_lookup(world, "Lever") == 0);
    test_assert(ecs_lookup(world, "lever") == 0);

    ecs_iter_t it = ecs_each_pair_t(world, EcsScript, s);
    test_bool(false, ecs_each_next(&it));

    ecs_fini(world);
}

void Reconcile_update_restores_removed_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "a { Foo }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    ecs_remove(world, a, Foo);

    test_int(0, ecs_script_update(world, s, 0, "a { Foo }\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_has(world, a, Foo));

    ecs_fini(world);
}

void Reconcile_reload_keeps_runtime_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "parent { kid {} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t kid = ecs_lookup(world, "parent.kid");
    test_assert(parent != 0);
    test_assert(kid != 0);
    ecs_entity_t spawned = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(0, ecs_script_reload(world, s, "parent { kid {} }\n"));

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.kid") == kid);
    test_assert(ecs_is_alive(world, spawned));

    ecs_fini(world);
}

void Reconcile_reset_recreates_entity_w_runtime_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "parent { kid {} }\n"
            "other { kid {} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t other = ecs_lookup(world, "other");
    ecs_entity_t other_kid = ecs_lookup(world, "other.kid");
    test_assert(parent != 0);
    test_assert(other != 0);
    test_assert(other_kid != 0);
    ecs_entity_t spawned = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(0, ecs_script_reset(world, s,
        "parent { kid {} }\n"
        "other { kid {} }\n"));

    test_assert(!ecs_is_alive(world, spawned));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(ecs_lookup(world, "parent") != 0);
    test_assert(ecs_lookup(world, "parent.kid") != 0);
    test_assert(ecs_lookup(world, "other") == other);
    test_assert(ecs_lookup(world, "other.kid") == other_kid);

    ecs_fini(world);
}

void Reconcile_reset_recreates_entity_w_runtime_grandchild(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "parent { kid {} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t kid = ecs_lookup(world, "parent.kid");
    test_assert(parent != 0);
    test_assert(kid != 0);
    ecs_entity_t spawned = ecs_new_w_pair(world, EcsChildOf, kid);

    test_int(0, ecs_script_reset(world, s, "parent { kid {} }\n"));

    test_assert(!ecs_is_alive(world, spawned));
    test_assert(!ecs_is_alive(world, kid));
    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.kid") != 0);

    ecs_fini(world);
}

void Reconcile_reset_keeps_entity_ids(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2}\n Foo\n b {} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "a.b");
    test_assert(a != 0);
    test_assert(b != 0);
    ecs_set(world, a, Position, {10, 20});
    ecs_remove(world, a, Foo);

    test_int(0, ecs_script_reset(world, s,
        "a { Position: {1, 2}\n Foo\n b {} }\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_lookup(world, "a.b") == b);
    test_assert(ecs_has(world, a, Foo));
    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reconcile_reset_keeps_prefab_instance(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab P { c { d {} } }\n"
            "inst : P { own {} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    ecs_entity_t own = ecs_lookup(world, "inst.own");
    test_assert(inst != 0);
    test_assert(own != 0);

    test_int(0, ecs_script_reset(world, s,
        "prefab P { c { d {} } }\n"
        "inst : P { own {} }\n"));

    test_assert(ecs_lookup(world, "inst") == inst);
    test_assert(ecs_lookup(world, "inst.own") == own);

    ecs_fini(world);
}

void Reconcile_reset_keeps_template_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *code =
        "template Tree {\n"
        "  prop h: f32 = 1\n"
        "  trunk { Position: {0, $h} }\n"
        "}\n"
        "t1 { Tree: {h: 2} }\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(s != 0);

    ecs_entity_t t1 = ecs_lookup(world, "t1");
    test_assert(t1 != 0);
    test_assert(ecs_lookup(world, "t1.trunk") != 0);

    test_int(0, ecs_script_reset(world, s, code));

    test_assert(ecs_lookup(world, "t1") == t1);
    ecs_entity_t trunk = ecs_lookup(world, "t1.trunk");
    test_assert(trunk != 0);
    const Position *p = ecs_get(world, trunk, Position);
    test_assert(p != NULL);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reconcile_reset_parse_error_keeps_world(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "parent { kid {} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t kid = ecs_lookup(world, "parent.kid");
    test_assert(parent != 0);
    test_assert(kid != 0);
    ecs_entity_t spawned = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_log_set_level(-4);
    test_assert(0 != ecs_script_reset(world, s, "parent { kid {\n"));

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.kid") == kid);
    test_assert(ecs_is_alive(world, spawned));
    test_str(ecs_get(world, s, EcsScript)->code, "parent { kid {} }\n");

    ecs_fini(world);
}

void Reconcile_prefab_add_child_updates_instance(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab Base {\n"
            "  a {}\n"
            "}\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);
    ecs_entity_t base_a = ecs_lookup(world, "Base.a");
    test_assert(base_a != 0);
    test_assert(ecs_has(world, base_a, EcsParent));

    test_int(0, ecs_script_update(world, s, 0,
        "prefab Base {\n"
        "  a {}\n"
        "  b {}\n"
        "}\n"
        "inst : Base {}\n"));

    test_assert(ecs_lookup(world, "Base") == base);
    test_assert(ecs_lookup(world, "Base.a") == base_a);
    ecs_entity_t base_b = ecs_lookup(world, "Base.b");
    test_assert(base_b != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    bool has_a = false, has_b = false;
    int32_t count = 0;
    ecs_iter_t it = ecs_children(world, inst);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            has_a |= ecs_has_pair(world, it.entities[i], EcsIsA, base_a);
            has_b |= ecs_has_pair(world, it.entities[i], EcsIsA, base_b);
            count ++;
        }
    }

    test_int(count, 2);
    test_assert(has_a);
    test_assert(has_b);

    ecs_fini(world);
}

void Reconcile_prefab_remove_child_updates_instance(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab Base {\n"
            "  a {}\n"
            "  b {}\n"
            "}\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t base_a = ecs_lookup(world, "Base.a");
    test_assert(base_a != 0);
    test_assert(ecs_has(world, base_a, EcsParent));

    test_int(0, ecs_script_update(world, s, 0,
        "prefab Base {\n"
        "  a {}\n"
        "}\n"
        "inst : Base {}\n"));

    test_assert(ecs_lookup(world, "Base.a") == base_a);
    test_assert(ecs_lookup(world, "Base.b") == 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    int32_t count = 0;
    ecs_iter_t it = ecs_children(world, inst);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(ecs_has_pair(world, it.entities[i], EcsIsA, base_a));
            count ++;
        }
    }

    test_int(count, 1);

    ecs_fini(world);
}

void Reconcile_nested_prefab_add_child_updates_instance(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "prefab Base {\n"
            "  a {\n"
            "    b {}\n"
            "  }\n"
            "}\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "prefab Base {\n"
        "  a {\n"
        "    b {}\n"
        "    c {}\n"
        "  }\n"
        "}\n"
        "inst : Base {}\n"));

    ecs_entity_t base_a = ecs_lookup(world, "Base.a");
    ecs_entity_t base_c = ecs_lookup(world, "Base.a.c");
    test_assert(base_a != 0);
    test_assert(base_c != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    ecs_entity_t inst_a = 0;
    ecs_iter_t it = ecs_children(world, inst);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_pair(world, it.entities[i], EcsIsA, base_a)) {
                inst_a = it.entities[i];
            }
        }
    }
    test_assert(inst_a != 0);

    bool has_c = false;
    int32_t count = 0;
    it = ecs_children(world, inst_a);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            has_c |= ecs_has_pair(world, it.entities[i], EcsIsA, base_c);
            count ++;
        }
    }

    test_int(count, 2);
    test_assert(has_c);

    ecs_fini(world);
}

void Reconcile_parse_error_keeps_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2} }\n"
            "b { Position: {3, 4} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "a { Position: {10, 20} }\n"
        "b { Position: {3, 4\n") != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);
    p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->error != NULL);
    test_assert(script->script != NULL);

    test_int(0, ecs_script_update(world, s, 0,
        "a { Position: {5, 6} }\n"
        "b { Position: {3, 4} }\n"));

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    script = ecs_get(world, s, EcsScript);
    test_assert(script->error == NULL);

    ecs_fini(world);
}

void Reconcile_eval_error_keeps_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2} }\n"
            "b { Position: {3, 4}\n"
            "  c { Foo }\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    ecs_entity_t c = ecs_lookup(world, "b.c");
    test_assert(a != 0);
    test_assert(b != 0);
    test_assert(c != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "a { Position: {10, 20}\n  Foo\n}\n"
        "b { Position: {3, 4}\n  Unknown\n"
        "  c { Foo }\n"
        "}\n"
        "d { Foo }\n") != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, c));
    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_uint(ecs_lookup(world, "b.c"), c);
    test_assert(ecs_lookup(world, "d") == 0);
    test_assert(!ecs_has(world, a, Foo));
    test_assert(ecs_has(world, c, Foo));

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script->error != NULL);

    test_int(0, ecs_script_update(world, s, 0,
        "a { Position: {5, 6} }\n"
        "b { Position: {3, 4}\n"
        "  c { Foo }\n"
        "}\n"));

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_uint(ecs_lookup(world, "b.c"), c);
    p = ecs_get(world, a, Position);
    test_int(p->x, 5);
    test_int(p->y, 6);

    script = ecs_get(world, s, EcsScript);
    test_assert(script->error == NULL);

    ecs_fini(world);
}

void Reconcile_eval_error_keeps_renamed_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2}\n"
            "  child { Position: {3, 4} }\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t child = ecs_lookup(world, "a.child");
    test_assert(a != 0);
    test_assert(child != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "b { Position: {1, 2}\n"
        "  child { Position: {3, 4} }\n"
        "}\n"
        "a { Unknown }\n") != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, child));
    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "a.child"), child);
    test_assert(ecs_lookup(world, "b") == 0);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_runtime_error_keeps_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity(world, { .name = "ext" });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2} }\n"
            "b { Position: {3, 4} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    int32_t set_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = a }},
        .events = { EcsOnSet },
        .callback = Reconcile_invoked,
        .ctx = &set_count
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "a { Position: {10, 20}\n  Foo\n}\n"
        "c { Position: {5, 6} }\n"
        "b { Position: {ext[Position].x, 4} }\n") != 0);
    ecs_log_set_level(-1);

    test_assert(set_count > 0);
    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_assert(ecs_lookup(world, "c") == 0);
    test_assert(!ecs_has(world, a, Foo));

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);
    p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script->error != NULL);
    test_assert(strstr(script->error, "does not have component 'Position'") != NULL);
    test_assert(strstr(script->code, "ext[Position].x") != NULL);

    ecs_fini(world);
}

void Reconcile_runtime_error_then_update(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity(world, { .name = "ext" });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a { Position: {1, 2} }\n"
            "b { Position: {3, 4} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "a { Position: {10, 20}\n  Foo\n}\n"
        "b { Position: {ext[Position].x, 4} }\n") != 0);
    ecs_log_set_level(-1);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script->error != NULL);
    test_assert(strstr(script->error, "does not have component 'Position'") != NULL);

    test_int(0, ecs_script_update(world, s, 0,
        "a { Position: {7, 8}\n  Foo\n}\n"
        "b { Position: {3, 4} }\n"));

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_assert(ecs_has(world, a, Foo));
    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 7);
    test_int(p->y, 8);

    script = ecs_get(world, s, EcsScript);
    test_assert(script->error == NULL);

    ecs_set(world, ecs_lookup(world, "ext"), Position, {30, 40});
    test_int(0, ecs_script_update(world, s, 0,
        "a { Position: {7, 8} }\n"
        "const v = ext[Position]\n"
        "b { Position: {v.x, v.y} }\n"));

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_assert(!ecs_has(world, a, Foo));
    p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_fini(world);
}

void Reconcile_eval_error_keeps_prefab_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "@tree ChildOf\n"
        "prefab Base {\n"
            "  Position: {1, 2}\n"
            "  child { Position: {3, 4} }\n"
            "}\n"
            "inst : Base {}\n"
    });
    test_assert(s != 0);

    ecs_entity_t base = ecs_lookup(world, "Base");
    ecs_entity_t base_child = ecs_lookup(world, "Base.child");
    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(base != 0);
    test_assert(base_child != 0);
    test_assert(inst != 0);
    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base {\n"
        "  Position: {1, 2}\n"
        "  Unknown\n"
        "  child { Position: {3, 4} }\n"
        "}\n"
        "inst : Base {}\n") != 0);
    ecs_log_set_level(-1);

    test_uint(ecs_lookup(world, "Base"), base);
    test_uint(ecs_lookup(world, "Base.child"), base_child);
    test_uint(ecs_lookup(world, "inst"), inst);
    test_uint(ecs_lookup(world, "inst.child"), child);
    test_assert(ecs_has_pair(world, inst, EcsIsA, base));

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    test_int(0, ecs_script_update(world, s, 0,
        "@tree ChildOf\n"
        "prefab Base {\n"
        "  Position: {1, 2}\n"
        "  child { Position: {5, 6} }\n"
        "}\n"
        "inst : Base {}\n"));

    test_uint(ecs_lookup(world, "inst"), inst);
    test_uint(ecs_lookup(world, "inst.child"), child);
    p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Reconcile_eval_error_keeps_template_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "template Tree {\n"
            "  prop height: f32 = 10\n"
            "  trunk { Position: {0, height} }\n"
            "}\n"
            "t { Tree: {height: 5} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t t = ecs_lookup(world, "t");
    ecs_entity_t trunk = ecs_lookup(world, "t.trunk");
    test_assert(t != 0);
    test_assert(trunk != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "template Tree {\n"
        "  prop height: f32 = 10\n"
        "  trunk { Position: {0, height}\n    Unknown\n  }\n"
        "}\n"
        "t { Tree: {height: 7} }\n") != 0);
    ecs_log_set_level(-1);

    test_uint(ecs_lookup(world, "t"), t);
    test_uint(ecs_lookup(world, "t.trunk"), trunk);

    const Position *p = ecs_get(world, trunk, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 5);

    test_int(0, ecs_script_update(world, s, 0,
        "template Tree {\n"
        "  prop height: f32 = 10\n"
        "  trunk { Position: {0, height} }\n"
        "}\n"
        "t { Tree: {height: 7} }\n"));

    test_uint(ecs_lookup(world, "t"), t);
    trunk = ecs_lookup(world, "t.trunk");
    test_assert(trunk != 0);
    p = ecs_get(world, trunk, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 7);

    ecs_fini(world);
}

void Reconcile_reload_eval_error_keeps_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "a { Position: {1, 2} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_reload(world, s,
        "a { Position: {10, 20}\n  Unknown\n}\n") != 0);
    ecs_log_set_level(-1);

    test_uint(ecs_lookup(world, "a"), a);
    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    test_int(0, ecs_script_reload(world, s, "a { Position: {3, 4} }\n"));
    test_uint(ecs_lookup(world, "a"), a);
    p = ecs_get(world, a, Position);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reconcile_reload_unresolved_value_keeps_prefab_child(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_entity_t albedo;
    } Textures;

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Textures);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(Textures),
        .members = {
            {"albedo", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "wood {}\n"
            "@tree ChildOf\n"
            "prefab Base {\n"
            "  child {\n"
            "    Textures: {albedo: wood}\n"
            "    Position: {1, 2}\n"
            "  }\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t wood = ecs_lookup(world, "wood");
    ecs_entity_t child = ecs_lookup(world, "Base.child");
    test_assert(wood != 0);
    test_assert(child != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_reload(world, s,
        "wood {}\n"
        "@tree ChildOf\n"
        "prefab Base {\n"
        "  child {\n"
        "    Textures: {albedo: undeclared}\n"
        "    Position: {3, 4}\n"
        "  }\n"
        "}\n") != 0);
    ecs_log_set_level(-1);

    test_uint(ecs_lookup(world, "Base.child"), child);
    const Textures *t = ecs_get(world, child, Textures);
    test_assert(t != NULL);
    test_uint(t->albedo, wood);
    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reconcile_runtime_error_restores_exclusive_pair(void) {
    ecs_world_t *world = ecs_init();
    ECS_TAG(world, Rel);
    ECS_TAG(world, One);
    ECS_TAG(world, Two);
    ecs_add_id(world, Rel, EcsExclusive);
    ecs_entity(world, { .name = "ext" });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = "a { (Rel, One) }"
    });
    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_uint(ecs_get_target(world, a, Rel, 0), One);

    int32_t added = 0;
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_pair(Rel, Two), .src.id = a }},
        .events = { EcsOnAdd },
        .callback = Reconcile_invoked,
        .ctx = &added
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        "a { (Rel, Two) }\n"
        "b { i32: {ext[i32]} }") != 0);
    ecs_log_set_level(-1);

    test_int(added, 1);
    test_uint(ecs_get_target(world, a, Rel, 0), One);

    ecs_fini(world);
}

void Reconcile_prefab_add_component_updates_instance(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = "prefab Base {}\ninst : Base {}"
    });

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);
    test_assert(!ecs_has(world, inst, ecs_i32_t));

    test_int(ecs_script_reload(world, s,
        "prefab Base { i32: {10} }\ninst : Base {}"), 0);
    test_assert(ecs_has(world, ecs_lookup(world, "Base"), ecs_i32_t));
    test_uint(ecs_lookup(world, "inst"), inst);
    const ecs_i32_t *value = ecs_get(world, inst, ecs_i32_t);
    test_assert(value != NULL);
    test_int(*value, 10);

    ecs_fini(world);
}

void Reconcile_prefab_remove_component_updates_instance(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = "prefab Base { i32: {10} }\ninst : Base {}"
    });

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);
    test_assert(ecs_owns(world, inst, ecs_i32_t));

    test_int(ecs_script_reload(world, s, "prefab Base {}\ninst : Base {}"), 0);
    test_assert(!ecs_has(world, ecs_lookup(world, "Base"), ecs_i32_t));
    test_uint(ecs_lookup(world, "inst"), inst);
    test_assert(!ecs_has(world, inst, ecs_i32_t));

    ecs_fini(world);
}

void Reconcile_update_deletes_component_observed_by_ref_observer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "Pos {}\n"
            "e {}\n"
            "const x = e.has(Pos)\n"
    });
    test_assert(s != 0);

    test_int(ecs_script_update(world, s, 0, "e {}\n"), 0);
    test_assert(ecs_lookup(world, "Pos") == 0);
    test_assert(ecs_lookup(world, "e") != 0);

    ecs_fini(world);
}

void Reconcile_update_deletes_base_of_template_in_use_on_foreign_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "struct Iface(on: bool)\n"
            "template Light : Iface {}\n"
            "e { Light }\n"
    });
    test_assert(s != 0);

    ecs_shrink(world);

    test_int(ecs_script_update(world, s, 0, "ent {}\n"), 0);
    test_assert(ecs_lookup(world, "Light") == 0);
    test_assert(ecs_lookup(world, "Iface") == 0);
    test_assert(ecs_is_alive(world, e));

    ecs_fini(world);
}

void Reconcile_update_assign_member_of_inherited_component(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *code =
        HEAD "struct Position(x: f32, y: f32)"
        LINE "prefab Base { Position: {1, 2} }"
        LINE "e : Base { Position = {x: 10} }";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(script != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get_id(world, e, ecs_lookup(world, "Position"));
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 2);

    test_int(ecs_script_update(world, script, 0, code), 0);

    e = ecs_lookup(world, "e");
    test_assert(e != 0);
    p = ecs_get_id(world, e, ecs_lookup(world, "Position"));
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 2);

    ecs_fini(world);
}

void Reconcile_update_add_component_to_prefab_and_assign_member_of_instance(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "prefab Base {}"
            LINE "e : Base {}"
    });
    test_assert(script != 0);

    test_int(ecs_script_update(world, script, 0,
        HEAD "prefab Base { Position: {1, 2} }"
        LINE "e : Base { Position = {x: 10} }"), 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get_id(world, e, ecs_lookup(world, "Position"));
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 2);

    ecs_fini(world);
}

static void* Reconcile_poison_malloc(ecs_size_t size) {
    int64_t *ptr = malloc(16 + (size_t)size);
    ptr[0] = size;
    return &ptr[2];
}

static void* Reconcile_poison_calloc(ecs_size_t size) {
    void *ptr = Reconcile_poison_malloc(size);
    memset(ptr, 0, (size_t)size);
    return ptr;
}

static void Reconcile_poison_free(void *ptr) {
    if (ptr) {
        memset(ptr, 0xFF, (size_t)((int64_t*)ptr)[-2]);
    }
}

static void* Reconcile_poison_realloc(void *ptr, ecs_size_t size) {
    void *result = Reconcile_poison_malloc(size);
    if (ptr) {
        int64_t old_size = ((int64_t*)ptr)[-2];
        memcpy(result, ptr, (size_t)(old_size < size ? old_size : size));
        Reconcile_poison_free(ptr);
    }
    return result;
}

void Reconcile_update_own_struct_used_by_vector_const(void) {
    test_quarantine("24 Dec 2026");

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.malloc_ = Reconcile_poison_malloc;
    os_api.calloc_ = Reconcile_poison_calloc;
    os_api.realloc_ = Reconcile_poison_realloc;
    os_api.free_ = Reconcile_poison_free;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();

    const char *code =
        HEAD "struct Position(x: f32, y: f32)"
        LINE "const points: Position[] = [{1, 2}, {3, 4}]"
        LINE "e { Position: points[1] }";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(script != 0);

    test_int(ecs_script_update(world, script, 0, code), 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get_id(world, e, ecs_lookup(world, "Position"));
    test_assert(p != NULL);
    test_flt(p->x, 3);
    test_flt(p->y, 4);

    ecs_fini(world);

    ecs_os_set_api_defaults();
}

void Reconcile_update_own_nested_struct_used_by_const(void) {
    test_quarantine("24 Dec 2026");

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.malloc_ = Reconcile_poison_malloc;
    os_api.calloc_ = Reconcile_poison_calloc;
    os_api.realloc_ = Reconcile_poison_realloc;
    os_api.free_ = Reconcile_poison_free;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();

    const char *code =
        HEAD "struct Label(text: string)"
        LINE "struct Sign(label: Label, size: f32)"
        LINE "const sign: Sign = {{\"Hello\"}, 2}"
        LINE "e { Sign: sign }";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(script != 0);

    test_int(ecs_script_update(world, script, 0, code), 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const ecs_string_t *text = ecs_get_id(world, e, ecs_lookup(world, "Sign"));
    test_assert(text != NULL);
    test_str(*text, "Hello");

    ecs_fini(world);

    ecs_os_set_api_defaults();
}

void Reconcile_delete_undeclared_prefab(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "a {}\n"
            "prefab b {\n"
            "  child {}\n"
            "}\n"
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    ecs_entity_t child = ecs_lookup(world, "b.child");
    test_assert(a != 0);
    test_assert(b != 0);
    test_assert(child != 0);

    test_int(0, ecs_script_update(world, s, 0, "a {}\n"));

    test_assert(ecs_lookup(world, "a") == a);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}
