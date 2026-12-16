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
