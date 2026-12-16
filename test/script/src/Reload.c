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
