#include <script.h>

typedef struct reload_file_t {
    const char *name;
    const char *content;
    size_t pos;
} reload_file_t;

#define RELOAD_FILE_MAX (4)

static reload_file_t reload_files[RELOAD_FILE_MAX];

static ecs_os_api_fopen_t reload_default_fopen = NULL;
static ecs_os_api_fread_t reload_default_fread = NULL;
static ecs_os_api_fclose_t reload_default_fclose = NULL;

static reload_file_t* reload_file_get(FILE *file) {
    int32_t i;
    for (i = 0; i < RELOAD_FILE_MAX; i ++) {
        if (file == (FILE*)&reload_files[i]) {
            return &reload_files[i];
        }
    }
    return NULL;
}

static FILE* reload_fopen(const char *file, const char *mode) {
    int32_t i;
    for (i = 0; i < RELOAD_FILE_MAX; i ++) {
        if (reload_files[i].name && !strcmp(file, reload_files[i].name)) {
            reload_files[i].pos = 0;
            return (FILE*)&reload_files[i];
        }
    }
    return reload_default_fopen(file, mode);
}

static size_t reload_fread(void *ptr, size_t size, size_t count, FILE *file) {
    reload_file_t *f = reload_file_get(file);
    size_t remaining, requested;
    if (!f) {
        return reload_default_fread(ptr, size, count, file);
    }

    remaining = strlen(f->content) - f->pos;
    requested = size * count;
    if (requested > remaining) {
        requested = remaining;
    }

    memcpy(ptr, &f->content[f->pos], requested);
    f->pos += requested;
    return requested;
}

static void reload_fclose(FILE *file) {
    if (!reload_file_get(file)) {
        reload_default_fclose(file);
    }
}

void Reload_setup(void) {
    memset(reload_files, 0, sizeof(reload_files));

    ecs_os_set_api_defaults();
    reload_default_fopen = ecs_os_api.fopen_;
    reload_default_fread = ecs_os_api.fread_;
    reload_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t os_api = ecs_os_api;
    os_api.fopen_ = reload_fopen;
    os_api.fread_ = reload_fread;
    os_api.fclose_ = reload_fclose;
    ecs_os_set_api(&os_api);
}

void Reload_added_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo {}\n"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") == 0);

    test_int(0, ecs_script_reload(world, s, "foo {}\nbar {}\n"));

    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    ecs_fini(world);
}

void Reload_changed_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo { Position: {x: 10, y: 20} }\n"
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    {
        const Position *p = ecs_get(world, foo, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_int(0, ecs_script_reload(
        world, s, "foo { Position: {x: 30, y: 40} }\n"));

    foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    {
        const Position *p = ecs_get(world, foo, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Reload_removed_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo {}\nbar {}\n"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    test_int(0, ecs_script_reload(world, s, "foo {}\n"));

    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") == 0);

    ecs_fini(world);
}

void Reload_removed_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo { Tag }\n"
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Tag));

    test_int(0, ecs_script_reload(world, s, "foo {}\n"));

    foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    test_assert(!ecs_has(world, foo, Tag));

    ecs_fini(world);
}

void Reload_parse_error_keeps_world(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo {}\nbar {}\n"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_reload(world, s, "foo {\n"));
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->error != NULL);
    test_assert(script->script == NULL);
    test_str(script->code, "foo {\n");

    ecs_fini(world);
}

void Reload_parse_error_then_reload(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo {}\n"
    });
    test_assert(s != 0);

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_reload(world, s, "foo {\n"));
    ecs_log_set_level(-1);

    test_int(0, ecs_script_reload(world, s, "bar {}\n"));

    test_assert(ecs_lookup(world, "foo") == 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->error == NULL);

    ecs_fini(world);
}

void Reload_from_file(void) {
    reload_files[0] = (reload_file_t){ "scene.flecs", "foo {}\n", 0 };

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .filename = "scene.flecs"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") == 0);

    reload_files[0].content = "foo {}\nbar {}\n";

    test_int(0, ecs_script_reload(world, s, NULL));

    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    ecs_fini(world);
}

void Reload_from_file_removed_entity(void) {
    reload_files[0] = (reload_file_t){ "scene.flecs", "foo {}\nbar {}\n", 0 };

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .filename = "scene.flecs"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    reload_files[0].content = "bar {}\n";

    test_int(0, ecs_script_reload(world, s, NULL));

    test_assert(ecs_lookup(world, "foo") == 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    ecs_fini(world);
}

void Reload_from_file_parse_error_keeps_world(void) {
    reload_files[0] = (reload_file_t){ "scene.flecs", "foo {}\n", 0 };

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .filename = "scene.flecs"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "foo") != 0);

    reload_files[0].content = "foo {\n";

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_reload(world, s, NULL));
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "foo") != 0);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->error != NULL);
    test_str(script->code, "foo {\n");

    ecs_fini(world);
}

void Reload_without_filename(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo {}\n"
    });
    test_assert(s != 0);

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_reload(world, s, NULL));
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "foo") != 0);

    ecs_fini(world);
}

void Reload_not_a_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsScript);

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_reload(world, e, "foo {}\n"));
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "foo") == 0);

    ecs_fini(world);
}

void Reload_keeps_entities_outside_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t manual = ecs_entity(world, { .name = "manual" });

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "foo {}\n"
    });
    test_assert(s != 0);

    test_int(0, ecs_script_reload(world, s, "bar {}\n"));

    test_assert(ecs_is_alive(world, manual));
    test_assert(ecs_lookup(world, "manual") == manual);
    test_assert(ecs_lookup(world, "foo") == 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    ecs_fini(world);
}

void Reload_saved_code_from_file(void) {
    ecs_world_t *world = ecs_init();

    reload_files[0].name = "s.flecs";
    reload_files[0].content = "a {}\n";

    ecs_entity_t s = ecs_script(world, { .filename = "s.flecs" });
    test_assert(s != 0);
    test_str(ecs_get(world, s, EcsScript)->saved_code, "a {}\n");

    ecs_script_update(world, s, 0, "b {}\n");
    test_str(ecs_get(world, s, EcsScript)->saved_code, "a {}\n");

    reload_files[0].content = "c {}\n";
    test_int(ecs_script_reload(world, s, NULL), 0);
    test_str(ecs_get(world, s, EcsScript)->saved_code, "c {}\n");
    test_str(ecs_get(world, s, EcsScript)->code, "c {}\n");

    ecs_fini(world);
}

void Reload_saved_code_from_code(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .code = "a {}" });
    test_str(ecs_get(world, s, EcsScript)->saved_code, "a {}");

    ecs_script(world, { .entity = s, .code = "b {}" });
    test_str(ecs_get(world, s, EcsScript)->saved_code, "a {}");
    test_str(ecs_get(world, s, EcsScript)->code, "b {}");

    ecs_fini(world);
}

void Reload_undo(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .code = "a {}" });
    ecs_script_update(world, s, 0, "b {}");
    ecs_script_reload(world, s, "c {}");
    test_int(ecs_vec_count(&ecs_get(world, s, EcsScript)->undo), 2);

    test_int(ecs_script_undo(world, s), 0);
    test_str(ecs_get(world, s, EcsScript)->code, "b {}");
    test_assert(ecs_lookup(world, "b") != 0);
    test_assert(ecs_lookup(world, "c") == 0);

    test_int(ecs_script_undo(world, s), 0);
    test_str(ecs_get(world, s, EcsScript)->code, "a {}");
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_int(ecs_vec_count(&ecs_get(world, s, EcsScript)->undo), 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_undo(world, s) != 0);
    test_str(ecs_get(world, s, EcsScript)->code, "a {}");

    ecs_fini(world);
}

void Reload_undo_same_code(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .code = "a {}" });
    ecs_script_update(world, s, 0, "a {}");
    ecs_script_reload(world, s, "a {}");
    test_int(ecs_vec_count(&ecs_get(world, s, EcsScript)->undo), 0);

    ecs_fini(world);
}

void Reload_undo_bounded(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .code = "e0 {}" });
    int32_t i;
    for (i = 1; i <= FLECS_SCRIPT_UNDO_MAX + 5; i ++) {
        char code[32];
        ecs_os_snprintf(code, 32, "e%d {}", i);
        ecs_script_update(world, s, 0, code);
    }

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_int(ecs_vec_count(&script->undo), FLECS_SCRIPT_UNDO_MAX);
    test_str(ecs_vec_first_t(&script->undo, char*)[0], "e5 {}");

    ecs_fini(world);
}

void Reload_prefab_inherited_by_entity_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t mats = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "mats_script" }),
        .code =
            "mats {\n"
            "  helper {}\n"
            "  prefab Iron { Position: {x: 10, y: 20} }\n"
            "}\n"
    });
    test_assert(mats != 0);

    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code = "e : mats.Iron {}\n"
    });
    test_assert(scene != 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e");
        ecs_entity_t iron = ecs_lookup(world, "mats.Iron");
        test_assert(e != 0);
        test_assert(iron != 0);
        test_assert(ecs_has_pair(world, e, EcsIsA, iron));
    }

    test_int(0, ecs_script_reload(world, mats,
        "mats {\n"
        "  prefab Iron { Position: {x: 30, y: 40} }\n"
        "  helper {}\n"
        "}\n"));

    {
        ecs_entity_t e = ecs_lookup(world, "e");
        ecs_entity_t iron = ecs_lookup(world, "mats.Iron");
        test_assert(e != 0);
        test_assert(iron != 0);
        test_assert(ecs_has_pair(world, e, EcsIsA, iron));
        test_assert(ecs_get_target(world, e, EcsIsA, 1) == 0);
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

typedef struct {
    ecs_entity_t target;
} ReloadRef;

static void Reload_count_set(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    count[0] += it->count;
}

void Reload_prefab_inherited_by_entity_of_other_script_same_code(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *mats_code =
        "mats {\n"
        "  prefab Hull { Position: {x: 10, y: 20} }\n"
        "}\n";

    ecs_entity_t mats = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "mats_script" }),
        .code = mats_code
    });
    test_assert(mats != 0);

    ecs_entity_t gate = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "gate_script" }),
        .code = "core : mats.Hull {}\n"
    });
    test_assert(gate != 0);

    ecs_entity_t hull = ecs_lookup(world, "mats.Hull");
    test_assert(hull != 0);
    test_assert(ecs_has_pair(world, ecs_lookup(world, "core"), EcsIsA, hull));

    test_int(0, ecs_script_reload(world, mats, mats_code));

    ecs_entity_t hull_2 = ecs_lookup(world, "mats.Hull");
    test_assert(hull_2 != 0);
    test_assert(hull_2 == hull);

    ecs_entity_t core = ecs_lookup(world, "core");
    test_assert(core != 0);
    test_assert(ecs_has_pair(world, core, EcsIsA, hull_2));

    const Position *p = ecs_get(world, core, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reload_conditional_isa_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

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

    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t game = ecs_entity(world, { .name = "game" });
    ecs_set(world, game, Mass, {5});

    const char *mats_code =
        "mats {\n"
        "  prefab Hull { Position: {x: 10, y: 20} }\n"
        "  prefab Dead { Velocity: {x: 1, y: 2} }\n"
        "}\n";

    ecs_entity_t mats = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "mats_script" }),
        .code = mats_code
    });
    test_assert(mats != 0);

    ecs_entity_t gate = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "gate_script" }),
        .code =
            "core : mats.Hull {\n"
            "  if game[Mass].value < 10 {\n"
            "    (IsA, mats.Dead)\n"
            "  }\n"
            "}\n"
    });
    test_assert(gate != 0);

    ecs_entity_t core = ecs_lookup(world, "core");
    test_assert(core != 0);
    test_assert(ecs_has_pair(world, core, EcsIsA, ecs_lookup(world, "mats.Hull")));
    test_assert(ecs_has_pair(world, core, EcsIsA, ecs_lookup(world, "mats.Dead")));

    ecs_entity_t dead = ecs_lookup(world, "mats.Dead");

    test_int(0, ecs_script_reload(world, mats, mats_code));

    ecs_entity_t hull_2 = ecs_lookup(world, "mats.Hull");
    ecs_entity_t dead_2 = ecs_lookup(world, "mats.Dead");
    test_assert(hull_2 != 0);
    test_assert(dead_2 != 0);
    test_assert(dead_2 == dead);

    core = ecs_lookup(world, "core");
    test_assert(core != 0);
    test_assert(ecs_has_pair(world, core, EcsIsA, hull_2));
    test_assert(ecs_has_pair(world, core, EcsIsA, dead_2));

    ecs_set(world, game, Mass, {20});
    test_assert(ecs_has_pair(world, core, EcsIsA, hull_2));
    test_assert(!ecs_has_pair(world, core, EcsIsA, dead_2));

    ecs_set(world, game, Mass, {5});
    test_assert(ecs_has_pair(world, core, EcsIsA, hull_2));
    test_assert(ecs_has_pair(world, core, EcsIsA, dead_2));

    ecs_fini(world);
}

void Reload_entity_in_component_value_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t hud = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "hud_script" }),
        .code =
            "hud {\n"
            "  screen {\n"
            "    ReloadRef: {target: window}\n"
            "  }\n"
            "}\n"
    });
    test_assert(hud != 0);

    ecs_entity_t window = ecs_lookup(world, "window");
    test_assert(window != 0);
    {
        const ReloadRef *r = ecs_get(world, ecs_lookup(world, "hud.screen"), ReloadRef);
        test_assert(r != NULL);
        test_uint(r->target, window);
    }

    test_int(0, ecs_script_reload(world, stage, "window {}\n"));

    ecs_entity_t window_2 = ecs_lookup(world, "window");
    test_assert(window_2 != 0);
    test_assert(window_2 == window);

    ecs_entity_t screen = ecs_lookup(world, "hud.screen");
    test_assert(screen != 0);
    const ReloadRef *r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window_2);

    ecs_fini(world);
}

void Reload_children_of_entity_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *gate_code = "gate {\n  Position: {x: 1, y: 2}\n}\n";

    ecs_entity_t gate_script = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "gate_script" }),
        .code = gate_code
    });
    test_assert(gate_script != 0);

    ecs_entity_t structures = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "structures_script" }),
        .code =
            "gate {\n"
            "  pylon_0 { Position: {x: 10, y: 0} }\n"
            "  pylon_1 { Position: {x: 20, y: 0} }\n"
            "}\n"
    });
    test_assert(structures != 0);

    ecs_entity_t gate = ecs_lookup(world, "gate");
    test_assert(gate != 0);
    test_assert(ecs_lookup(world, "gate.pylon_0") != 0);
    test_assert(ecs_lookup(world, "gate.pylon_1") != 0);

    test_int(0, ecs_script_reload(world, gate_script, gate_code));

    ecs_entity_t gate_2 = ecs_lookup(world, "gate");
    test_assert(gate_2 != 0);
    test_assert(gate_2 == gate);

    ecs_entity_t pylon_0 = ecs_lookup(world, "gate.pylon_0");
    ecs_entity_t pylon_1 = ecs_lookup(world, "gate.pylon_1");
    test_assert(pylon_0 != 0);
    test_assert(pylon_1 != 0);
    test_assert(ecs_has_pair(world, pylon_0, EcsChildOf, gate_2));
    test_assert(ecs_has_pair(world, pylon_1, EcsChildOf, gate_2));

    const Position *p = ecs_get(world, pylon_1, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    p = ecs_get(world, gate_2, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);

    ecs_fini(world);
}

void Reload_using_scope_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t mats = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "mats_script" }),
        .code = "mats {\n  prefab Hull { Position: {x: 10, y: 20} }\n}\n"
    });
    test_assert(mats != 0);

    ecs_entity_t gate = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "gate_script" }),
        .code = "using mats\n\ncore : Hull {}\n"
    });
    test_assert(gate != 0);

    test_int(0, ecs_script_reload(world, mats,
        "mats {\n  prefab Hull { Position: {x: 30, y: 40} }\n}\n"));

    ecs_entity_t hull = ecs_lookup(world, "mats.Hull");
    ecs_entity_t core = ecs_lookup(world, "core");
    test_assert(hull != 0);
    test_assert(core != 0);
    test_assert(ecs_has_pair(world, core, EcsIsA, hull));

    const Position *p = ecs_get(world, core, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_fini(world);
}

void Reload_template_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code =
            "template Tower {\n"
            "  prop height: f32 = 1\n"
            "  top { Position: {x: height, y: 0} }\n"
            "}\n"
    });
    test_assert(lib != 0);

    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code = "tower { Tower: {height: 5} }\n"
    });
    test_assert(scene != 0);

    {
        ecs_entity_t top = ecs_lookup(world, "tower.top");
        test_assert(top != 0);
        const Position *p = ecs_get(world, top, Position);
        test_assert(p != NULL);
        test_int(p->x, 5);
    }

    test_int(0, ecs_script_reload(world, lib,
        "template Tower {\n"
        "  prop height: f32 = 1\n"
        "  top { Position: {x: height * 2, y: 0} }\n"
        "}\n"));

    ecs_entity_t tower_template = ecs_lookup(world, "Tower");
    test_assert(tower_template != 0);

    ecs_entity_t tower = ecs_lookup(world, "tower");
    test_assert(tower != 0);
    test_assert(ecs_has_id(world, tower, tower_template));

    ecs_entity_t top = ecs_lookup(world, "tower.top");
    test_assert(top != 0);
    const Position *p = ecs_get(world, top, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    ecs_fini(world);
}

void Reload_exported_const_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t config = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "config_script" }),
        .code = "config {\n  export const speed = 10\n}\n"
    });
    test_assert(config != 0);

    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code = "e { Position: {x: config.speed, y: 0} }\n"
    });
    test_assert(scene != 0);

    {
        const Position *p = ecs_get(world, ecs_lookup(world, "e"), Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    test_int(0, ecs_script_reload(world, config,
        "config {\n  export const speed = 20\n}\n"));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    ecs_fini(world);
}

void Reload_function_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code = "fn scale(v: f32) -> f32 {\n  v * 2\n}\n"
    });
    test_assert(lib != 0);

    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code = "e { Position: {x: scale(3), y: 0} }\n"
    });
    test_assert(scene != 0);

    {
        const Position *p = ecs_get(world, ecs_lookup(world, "e"), Position);
        test_assert(p != NULL);
        test_int(p->x, 6);
    }

    test_int(0, ecs_script_reload(world, lib,
        "fn scale(v: f32) -> f32 {\n  v * 3\n}\n"));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 9);

    ecs_fini(world);
}

void Reload_transitive_dependents(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t a = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "a_script" }),
        .code = "prefab Base { Position: {x: 1, y: 2} }\n"
    });
    test_assert(a != 0);

    ecs_entity_t b = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "b_script" }),
        .code = "prefab Mid : Base {}\n"
    });
    test_assert(b != 0);

    ecs_entity_t c = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "c_script" }),
        .code = "leaf : Mid {}\n"
    });
    test_assert(c != 0);

    test_int(0, ecs_script_reload(world, a,
        "prefab Base { Position: {x: 3, y: 4} }\n"));

    ecs_entity_t base = ecs_lookup(world, "Base");
    ecs_entity_t mid = ecs_lookup(world, "Mid");
    ecs_entity_t leaf = ecs_lookup(world, "leaf");
    test_assert(base != 0);
    test_assert(mid != 0);
    test_assert(leaf != 0);
    test_assert(ecs_has_pair(world, mid, EcsIsA, base));
    test_assert(ecs_has_pair(world, leaf, EcsIsA, mid));

    const Position *p = ecs_get(world, leaf, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reload_dependent_evaluated_once(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);
    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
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
        .events = { EcsOnSet },
        .callback = Reload_count_set,
        .ctx = &count
    });

    ecs_entity_t a = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "a_script" }),
        .code = "base {}\n"
    });
    test_assert(a != 0);

    ecs_entity_t b = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "b_script" }),
        .code = "mid { ReloadRef: {target: base} }\n"
    });
    test_assert(b != 0);

    ecs_entity_t c = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "c_script" }),
        .code =
            "const vx = 1\n"
            "leaf {\n"
            "  Velocity: {x: $vx, y: 2}\n"
            "  ReloadRef: {target: mid}\n"
            "}\n"
            "leaf_2 { ReloadRef: {target: base} }\n"
    });
    test_assert(c != 0);
    test_int(count, 1);

    count = 0;
    test_int(0, ecs_script_reload(world, a, "base {}\n"));
    test_int(count, 1);

    ecs_entity_t base = ecs_lookup(world, "base");
    ecs_entity_t mid = ecs_lookup(world, "mid");
    test_assert(base != 0);
    test_assert(mid != 0);

    const ReloadRef *r = ecs_get(world, mid, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, base);

    r = ecs_get(world, ecs_lookup(world, "leaf"), ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, mid);

    r = ecs_get(world, ecs_lookup(world, "leaf_2"), ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, base);

    ecs_fini(world);
}

void Reload_cyclic_dependents(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);
    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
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
        .events = { EcsOnSet },
        .callback = Reload_count_set,
        .ctx = &count
    });

    ecs_entity_t a = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "a_script" }),
        .code = "a_ent {}\n"
    });
    test_assert(a != 0);

    ecs_entity_t b = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "b_script" }),
        .code =
            "const vx = 1\n"
            "b_ent { Velocity: {x: $vx, y: 2} }\n"
            "a_ent {\n"
            "  from_b {}\n"
            "}\n"
    });
    test_assert(b != 0);

    const char *a_code =
        "a_ent {}\n"
        "a_ref { ReloadRef: {target: b_ent} }\n";

    test_int(0, ecs_script_update(world, a, 0, a_code));
    test_assert(ecs_lookup(world, "a_ent.from_b") != 0);

    count = 0;
    test_int(0, ecs_script_reload(world, a, a_code));
    test_int(count, 1);

    ecs_entity_t a_ent = ecs_lookup(world, "a_ent");
    ecs_entity_t from_b = ecs_lookup(world, "a_ent.from_b");
    test_assert(a_ent != 0);
    test_assert(from_b != 0);
    test_assert(ecs_has_pair(world, from_b, EcsChildOf, a_ent));
    test_assert(ecs_lookup(world, "b_ent") != 0);

    count = 0;
    test_int(0, ecs_script_reload(world, b,
        "const vx = 1\n"
        "b_ent { Velocity: {x: $vx, y: 2} }\n"
        "a_ent {\n"
        "  from_b {}\n"
        "}\n"));
    test_int(count, 1);

    ecs_entity_t b_ent = ecs_lookup(world, "b_ent");
    test_assert(b_ent != 0);
    const ReloadRef *r = ecs_get(world, ecs_lookup(world, "a_ref"), ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, b_ent);

    ecs_fini(world);
}

void Reload_failed_update_reevaluates_dependents(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t hud = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "hud_script" }),
        .code = "screen { ReloadRef: {target: window} }\n"
    });
    test_assert(hud != 0);

    ecs_entity_t window = ecs_lookup(world, "window");
    test_assert(window != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_reload(world, stage,
        "window {}\nwindow { ReloadRef: {target: missing_entity} }\n") != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_is_alive(world, window));
    test_uint(ecs_lookup(world, "window"), window);
    ecs_entity_t screen = ecs_lookup(world, "screen");
    test_assert(screen != 0);
    const ReloadRef *r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window);

    test_int(0, ecs_script_reload(world, stage, "window {}\n"));

    test_uint(ecs_lookup(world, "window"), window);
    test_uint(ecs_lookup(world, "screen"), screen);
    r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window);

    const EcsScript *s = ecs_get(world, hud, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_fini(world);
}

void Reload_deleted_script_keeps_dependents(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t hud = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "hud_script" }),
        .code = "screen { ReloadRef: {target: window} }\n"
    });
    test_assert(hud != 0);

    ecs_entity_t window = ecs_lookup(world, "window");
    ecs_entity_t screen = ecs_lookup(world, "screen");
    test_assert(window != 0);
    test_assert(screen != 0);

    ecs_log_set_level(-4);
    ecs_delete(world, stage);
    ecs_log_set_level(-1);

    test_assert(!ecs_is_alive(world, window));
    test_assert(ecs_is_alive(world, hud));

    stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    window = ecs_lookup(world, "window");
    test_assert(window != 0);

    test_int(0, ecs_script_reload(world, hud,
        "screen { ReloadRef: {target: window} }\n"));
    screen = ecs_lookup(world, "screen");
    test_assert(screen != 0);
    const ReloadRef *r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window);

    ecs_fini(world);
}

void Reload_dependency_dropped_after_update(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t hud = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "hud_script" }),
        .code = "screen { ReloadRef: {target: window} }\n"
    });
    test_assert(hud != 0);

    test_int(0, ecs_script_update(world, hud, 0, "screen {}\n"));
    ecs_entity_t screen = ecs_lookup(world, "screen");
    test_assert(screen != 0);

    test_int(0, ecs_script_reload(world, stage, "window {}\n"));
    test_assert(ecs_lookup(world, "screen") == screen);

    ecs_fini(world);
}

void Reload_template_body_refs_entity_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t mats = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "mats_script" }),
        .code = "mats {\n  prefab Hull { Position: {x: 10, y: 20} }\n}\n"
    });
    test_assert(mats != 0);

    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code =
            "template Tower {\n"
            "  top : mats.Hull {}\n"
            "}\n"
            "tower { Tower: {} }\n"
    });
    test_assert(scene != 0);

    test_assert(ecs_has_pair(world, ecs_lookup(world, "tower.top"), EcsIsA,
        ecs_lookup(world, "mats.Hull")));

    test_int(0, ecs_script_reload(world, mats,
        "mats {\n  prefab Hull { Position: {x: 30, y: 40} }\n}\n"));

    ecs_entity_t hull = ecs_lookup(world, "mats.Hull");
    ecs_entity_t top = ecs_lookup(world, "tower.top");
    test_assert(hull != 0);
    test_assert(top != 0);
    test_assert(ecs_has_pair(world, top, EcsIsA, hull));

    const Position *p = ecs_get(world, top, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reload_template_instance_refs_entity_of_instantiating_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code =
            "template Tower {\n"
            "  prop anchor: entity = 0\n"
            "  top { ReloadRef: {target: anchor} }\n"
            "}\n"
    });
    test_assert(lib != 0);

    const char *scene_code =
        "anchor_ent {}\n"
        "tower { Tower: {anchor: anchor_ent} }\n";

    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code = scene_code
    });
    test_assert(scene != 0);

    ecs_entity_t tower_template = ecs_lookup(world, "Tower");
    test_assert(tower_template != 0);

    test_int(0, ecs_script_reload(world, scene, scene_code));

    test_assert(ecs_lookup(world, "Tower") == tower_template);

    ecs_entity_t anchor = ecs_lookup(world, "anchor_ent");
    ecs_entity_t tower = ecs_lookup(world, "tower");
    ecs_entity_t top = ecs_lookup(world, "tower.top");
    test_assert(anchor != 0);
    test_assert(tower != 0);
    test_assert(top != 0);
    test_assert(ecs_has_id(world, tower, tower_template));

    const ReloadRef *r = ecs_get(world, top, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, anchor);

    ecs_fini(world);
}

void Reload_failed_dependent_evaluated_once_after_fix(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);
    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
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
        .events = { EcsOnSet },
        .callback = Reload_count_set,
        .ctx = &count
    });

    ecs_entity_t stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t hud = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "hud_script" }),
        .code =
            "const vx = 1\n"
            "screen {\n"
            "  Velocity: {x: $vx, y: 2}\n"
            "  ReloadRef: {target: window}\n"
            "}\n"
    });
    test_assert(hud != 0);
    test_int(count, 1);

    ecs_log_set_level(-4);
    test_assert(ecs_script_reload(world, stage,
        "window {}\nwindow { ReloadRef: {target: missing_entity} }\n") != 0);
    ecs_log_set_level(-1);

    count = 0;
    test_int(0, ecs_script_reload(world, stage, "window {}\n"));
    test_int(count, 1);

    const EcsScript *s = ecs_get(world, hud, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t window = ecs_lookup(world, "window");
    ecs_entity_t screen = ecs_lookup(world, "screen");
    test_assert(window != 0);
    test_assert(screen != 0);
    const ReloadRef *r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window);

    count = 0;
    test_int(0, ecs_script_reload(world, stage, "window {}\n"));
    test_int(count, 1);

    ecs_entity_t window_2 = ecs_lookup(world, "window");
    test_assert(window_2 != 0);
    test_assert(window_2 == window);
    screen = ecs_lookup(world, "screen");
    test_assert(screen != 0);
    r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window_2);

    ecs_fini(world);
}

void Reload_recreate_deleted_script_w_function(void) {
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
        "fn scale(v: f32) -> f32 {\n  v * 2\n}\n"
        "e { Position: {x: scale(3), y: 0} }\n";

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib.script" }),
        .code = code
    });
    test_assert(lib != 0);

    ecs_delete(world, lib);

    lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib.script" }),
        .code = code
    });
    test_assert(lib != 0);

    const EcsScript *s = ecs_get(world, lib, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t fn = ecs_lookup(world, "scale");
    test_assert(fn != 0);
    test_assert(ecs_has_pair(world, fn, ecs_id(EcsScript), lib));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 6);

    test_int(0, ecs_script_update(world, lib, 0,
        "fn scale(v: f32) -> f32 {\n  v * 4\n}\n"
        "e { Position: {x: scale(3), y: 0} }\n"));

    e = ecs_lookup(world, "e");
    test_assert(e != 0);
    p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 12);

    ecs_fini(world);
}

void Reload_redefine_function_of_deleted_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code = "fn scale(v: f32) -> f32 {\n  v * 2\n}\n"
    });
    test_assert(lib != 0);

    ecs_delete(world, lib);

    ecs_entity_t other = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "other_script" }),
        .code =
            "fn scale(v: f32) -> f32 {\n  v * 3\n}\n"
            "e { Position: {x: scale(3), y: 0} }\n"
    });
    test_assert(other != 0);

    const EcsScript *s = ecs_get(world, other, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t fn = ecs_lookup(world, "scale");
    test_assert(fn != 0);
    test_assert(ecs_has_pair(world, fn, ecs_id(EcsScript), other));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 9);

    ecs_fini(world);
}

void Reload_function_of_deleted_script_is_deleted(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code = "fn scale(v: f32) -> f32 {\n  v * 2\n}\n"
    });
    test_assert(lib != 0);
    test_assert(ecs_lookup(world, "scale") != 0);

    ecs_delete(world, lib);
    test_assert(ecs_lookup(world, "scale") == 0);

    ecs_log_set_level(-4);
    ecs_entity_t scene = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "scene_script" }),
        .code = "e { Position: {x: scale(3), y: 0} }\n"
    });
    ecs_log_set_level(-1);

    if (scene) {
        const EcsScript *s = ecs_get(world, scene, EcsScript);
        test_assert(s != NULL);
        test_assert(s->error != NULL);
    }

    ecs_fini(world);
}

void Reload_redefine_function_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code = "fn scale(v: f32) -> f32 {\n  v * 2\n}\n"
    });
    test_assert(lib != 0);

    ecs_log_set_level(-4);
    ecs_entity_t other = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "other_script" }),
        .code = "fn scale(v: f32) -> f32 {\n  v * 3\n}\n"
    });
    ecs_log_set_level(-1);

    if (other) {
        const EcsScript *s = ecs_get(world, other, EcsScript);
        test_assert(s != NULL);
        test_assert(s->error != NULL);
    }

    ecs_entity_t fn = ecs_lookup(world, "scale");
    test_assert(fn != 0);
    test_assert(ecs_has_pair(world, fn, ecs_id(EcsScript), lib));

    ecs_fini(world);
}

void Reload_recreate_deleted_script_w_template(void) {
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
        "template Tower {\n"
        "  prop height: f32 = 1\n"
        "  top { Position: {x: height, y: 0} }\n"
        "}\n"
        "tower { Tower: {height: 5} }\n";

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib.script" }),
        .code = code
    });
    test_assert(lib != 0);

    ecs_delete(world, lib);

    lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib.script" }),
        .code = code
    });
    test_assert(lib != 0);

    const EcsScript *s = ecs_get(world, lib, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t tower_template = ecs_lookup(world, "Tower");
    test_assert(tower_template != 0);

    ecs_entity_t tower = ecs_lookup(world, "tower");
    test_assert(tower != 0);
    test_assert(ecs_has_id(world, tower, tower_template));

    ecs_entity_t top = ecs_lookup(world, "tower.top");
    test_assert(top != 0);
    const Position *p = ecs_get(world, top, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);

    ecs_fini(world);
}

void Reload_redefine_template_of_deleted_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "lib_script" }),
        .code =
            "template Tower {\n"
            "  prop height: f32 = 1\n"
            "  top { Position: {x: height, y: 0} }\n"
            "}\n"
    });
    test_assert(lib != 0);

    ecs_delete(world, lib);

    ecs_entity_t other = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "other_script" }),
        .code =
            "template Tower {\n"
            "  prop height: f32 = 1\n"
            "  top { Position: {x: height * 3, y: 0} }\n"
            "}\n"
            "tower { Tower: {height: 5} }\n"
    });
    test_assert(other != 0);

    const EcsScript *s = ecs_get(world, other, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t tower_template = ecs_lookup(world, "Tower");
    test_assert(tower_template != 0);

    ecs_entity_t tower = ecs_lookup(world, "tower");
    test_assert(tower != 0);
    test_assert(ecs_has_id(world, tower, tower_template));

    ecs_entity_t top = ecs_lookup(world, "tower.top");
    test_assert(top != 0);
    const Position *p = ecs_get(world, top, Position);
    test_assert(p != NULL);
    test_int(p->x, 15);

    ecs_fini(world);
}

void Reload_delete_script_deletes_its_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t parent = ecs_entity(world, { .name = "overlay" });

    ecs_entity_t lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "script", .parent = parent }),
        .code =
            "fn scale(v: f32) -> f32 {\n  v * 2\n}\n"
            "template Tower {\n"
            "  prop height: f32 = 1\n"
            "  top { Position: {x: height, y: 0} }\n"
            "}\n"
            "tower { Tower: {height: 5} }\n"
            "e { Position: {x: scale(3), y: 0} }\n"
    });
    test_assert(lib != 0);

    ecs_entity_t fn = ecs_lookup(world, "scale");
    ecs_entity_t tmpl = ecs_lookup(world, "Tower");
    ecs_entity_t tower = ecs_lookup(world, "tower");
    ecs_entity_t top = ecs_lookup(world, "tower.top");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(fn != 0);
    test_assert(tmpl != 0);
    test_assert(tower != 0);
    test_assert(top != 0);
    test_assert(e != 0);

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, lib));
    test_assert(!ecs_is_alive(world, fn));
    test_assert(!ecs_is_alive(world, tmpl));
    test_assert(!ecs_is_alive(world, tower));
    test_assert(!ecs_is_alive(world, top));
    test_assert(!ecs_is_alive(world, e));

    parent = ecs_entity(world, { .name = "overlay" });
    lib = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "script", .parent = parent }),
        .code = "fn scale(v: f32) -> f32 {\n  v * 4\n}\n"
            "e { Position: {x: scale(3), y: 0} }\n"
    });
    test_assert(lib != 0);
    test_assert(ecs_get(world, lib, EcsScript)->error == NULL);
    e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_int(ecs_get(world, e, Position)->x, 12);

    ecs_fini(world);
}

void Reload_update_deletes_own_script_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t x = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "x" }),
        .code = "y {}\n"
    });
    test_assert(x != 0);

    ecs_entity_t y = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "y" }),
        .code = "x {}\n"
    });
    test_assert(y != 0);
    test_assert(ecs_has_pair(world, y, ecs_id(EcsScript), x));
    test_assert(ecs_has_pair(world, x, ecs_id(EcsScript), y));

    test_assert(ecs_script_update(world, y, 0, "") != 0);
    test_assert(!ecs_is_alive(world, x));
    test_assert(!ecs_is_alive(world, y));

    ecs_fini(world);
}

void Reload_delete_script_reevaluates_dependents(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, ReloadRef);

    ecs_struct(world, {
        .entity = ecs_id(ReloadRef),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t hud = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "hud_script" }),
        .code = "screen { ReloadRef: {target: window} }\n"
    });
    test_assert(hud != 0);

    ecs_entity_t window = ecs_lookup(world, "window");
    test_assert(window != 0);

    ecs_log_set_level(-4);
    ecs_delete(world, stage);
    ecs_log_set_level(-1);

    test_assert(!ecs_is_alive(world, window));
    test_assert(ecs_is_alive(world, hud));
    ecs_entity_t screen = ecs_lookup(world, "screen");
    test_assert(screen != 0);
    test_assert(ecs_has(world, screen, ReloadRef));
    test_assert(ecs_get(world, hud, EcsScript)->error != NULL);

    stage = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "stage_script" }),
        .code = "window {}\n"
    });
    test_assert(stage != 0);

    ecs_entity_t window_2 = ecs_lookup(world, "window");
    test_assert(window_2 != 0);
    test_uint(ecs_lookup(world, "screen"), screen);
    const ReloadRef *r = ecs_get(world, screen, ReloadRef);
    test_assert(r != NULL);
    test_uint(r->target, window_2);

    const EcsScript *s = ecs_get(world, hud, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_fini(world);
}

void Reload_diamond_dependents(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_script(world, {
        .code = "config { export const speed = 1 }"
    });
    ecs_script(world, { .code = "left { export const a = config.speed * 2 }" });
    ecs_script(world, { .code = "right { export const b = config.speed * 3 }" });
    ecs_script(world, { .code = "out { i32: {left.a + right.b} }" });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_assert(out != 0);
    const ecs_i32_t *sum = ecs_get(world, out, ecs_i32_t);
    test_assert(sum != NULL);
    test_int(*sum, 5);

    test_int(ecs_script_reload(world, config,
        "config { export const speed = 2 }"), 0);

    sum = ecs_get(world, out, ecs_i32_t);
    test_assert(sum != NULL);
    test_int(*sum, 10);

    ecs_fini(world);
}
