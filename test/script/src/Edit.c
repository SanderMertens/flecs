#include <script.h>
#include "../../../src/addons/script/script.h"

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Edit_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

void Edit_source_entity(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo {}");
    ecs_os_free(span);

    src = (ecs_script_source_t){0};
    span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "bar"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "bar {}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo {\n  Tag\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_kind(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "Kind foo"
    LINE "Kind bar";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "Kind foo");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_kind_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "Kind foo {"
    LINE "}"
    LINE "Kind bar";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "Kind foo {\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_base(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });
    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Base" });
    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Base2" });

    const char *expr =
    HEAD "Kind foo : Base, Base2"
    LINE "Kind bar";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "Kind foo : Base, Base2");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_base_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Base" });
    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo : Base {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo : Base {\n  Tag\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_paren(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position foo(x: 10, y: 20)"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "Position foo(x: 10, y: 20)");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_paren_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "Position foo(10, 20) {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "Position foo(10, 20) {\n  Tag\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_anonymous_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });


    const char *expr =
    HEAD "{"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_query_t *q = ecs_query(world, { .terms = {{ ecs_id(Position) }}});
    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    ecs_entity_t e = it.entities[0];
    test_bool(false, ecs_query_next(&it));
    ecs_query_fini(q);

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, e, &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "{\n  Position: {10, 20}\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_child_entity(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {"
    LINE "  bar {"
    LINE "    zoo {}"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo.bar.zoo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "zoo {}");
    ecs_os_free(span);

    src = (ecs_script_source_t){0};
    span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo.bar"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "bar {\n    zoo {}\n  }");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_w_trailing_comment(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "// leading"
    LINE "foo {} // trailing"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo {}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_in_with_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "with Tag {"
    LINE "  foo {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo {}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_template_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template Ship {"
    LINE "  prop size: f32 = 10"
    LINE "  child {"
    LINE "    Position: {$size, 0}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Ship foo(size: 20)";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "Ship foo(size: 20)");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_template_body_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template Ship {"
    LINE "  child {"
    LINE "    Position: {10, 20}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Ship foo()";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t child = ecs_lookup(world, "foo.child");
    test_assert(child != 0);

    ecs_script_source_t src = {0};
    test_bool(true, ecs_script_entity_source(script, child, &src));
    test_uint(ecs_lookup(world, "Ship"), src.template_);

    ecs_script_source_t src_1 = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, child, &src_1)) {
        span = ecs_os_malloc(src_1.length + 1);
        ecs_os_memcpy(span, &script->code[src_1.offset], src_1.length);
        span[src_1.length] = '\0';
    }

    test_str(span, "child {\n    Position: {10, 20}\n  }");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_for_loop_entity(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..3 {"
    LINE "  \"e_{i}\" {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t e = ecs_lookup(world, "e_1");
    test_assert(e != 0);
    test_bool(false, ecs_script_entity_source(script, e, NULL));

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_foreign_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, "test", "foo {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t e = ecs_entity(world, { .name = "other" });
    test_bool(false, ecs_script_entity_source(script, e, NULL));

    ecs_script_t *script2 = ecs_script_parse(world, "test", "zoo {}", &ir_desc, NULL);
    test_assert(script2 != NULL);
    test_int(0, ecs_script_eval(script2, &ir_desc, NULL));

    test_bool(false, ecs_script_entity_source(
        script, ecs_lookup(world, "zoo"), NULL));
    test_bool(true, ecs_script_entity_source(
        script2, ecs_lookup(world, "zoo"), NULL));

    ecs_script_free(script2);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_unknown_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, "test", "foo {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    test_bool(false, ecs_script_entity_source(script, 0, NULL));
    test_bool(false, ecs_script_entity_source(script, 100000, NULL));

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_declared_twice(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "TagA" });
    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "TagB" });

    const char *expr =
    HEAD "foo {"
    LINE "  TagA"
    LINE "}"
    LINE "foo {"
    LINE "  TagB"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo {\n  TagA\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

typedef struct edit_file_t {
    const char *name;
    const char *content;
    size_t pos;
} edit_file_t;

static edit_file_t edit_files[4];
static ecs_os_api_fopen_t edit_default_fopen = NULL;
static ecs_os_api_fread_t edit_default_fread = NULL;
static ecs_os_api_fclose_t edit_default_fclose = NULL;

static edit_file_t* edit_file_get(FILE *file) {
    int32_t i;
    for (i = 0; i < 4; i ++) {
        if (file == (FILE*)&edit_files[i]) {
            return &edit_files[i];
        }
    }
    return NULL;
}

static FILE* edit_fopen(const char *file, const char *mode) {
    int32_t i;
    for (i = 0; i < 4; i ++) {
        if (edit_files[i].name && !strcmp(file, edit_files[i].name)) {
            edit_files[i].pos = 0;
            return (FILE*)&edit_files[i];
        }
    }
    return edit_default_fopen(file, mode);
}

static size_t edit_fread(void *ptr, size_t size, size_t count, FILE *file) {
    edit_file_t *f = edit_file_get(file);
    size_t remaining, requested;
    if (!f) {
        return edit_default_fread(ptr, size, count, file);
    }
    remaining = strlen(f->content) - f->pos;
    requested = size * count;
    if (requested > remaining) {
        requested = remaining;
    }
    memcpy(ptr, f->content + f->pos, requested);
    f->pos += requested;
    return requested;
}

static void edit_fclose(FILE *file) {
    if (edit_file_get(file)) {
        return;
    }
    edit_default_fclose(file);
}

void Edit_source_include_entity(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "included.flecs";
    edit_files[0].content = "included_entity {}\n";

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "include included.flecs"
    LINE "own_entity {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    test_assert(ecs_lookup(world, "included_entity") != 0);
    test_assert(ecs_lookup(world, "own_entity") != 0);

    test_bool(true, ecs_script_entity_source(
        script, ecs_lookup(world, "own_entity"), NULL));
    test_bool(false, ecs_script_entity_source(
        script, ecs_lookup(world, "included_entity"), NULL));

    ecs_script_free(script);
    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_source_managed_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .code =
            HEAD "foo {"
            LINE "  bar {}"
            LINE "}"
    });

    test_assert(s != 0);

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);
    test_assert(sc->script != NULL);

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(sc->script, ecs_lookup(world, "foo.bar"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &sc->script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "bar {}");
    ecs_os_free(span);

    ecs_fini(world);
}

void Edit_source_line_column(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "Kind foo"
    LINE ""
    LINE "  bar {"
    LINE "  }";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    test_bool(true, ecs_script_entity_source(
        script, ecs_lookup(world, "foo"), &src));
    test_int(1, src.line);
    test_int(1, src.column);
    test_int(0, src.offset);
    test_int(8, src.length);
    test_bool(false, src.has_scope);

    test_bool(true, ecs_script_entity_source(
        script, ecs_lookup(world, "bar"), &src));
    test_int(3, src.line);
    test_int(3, src.column);
    test_bool(true, src.has_scope);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_component_stmt_ends(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE "bar {"
    LINE "  Position: {"
    LINE "    x: 10,"
    LINE "    y: 20"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_source_t src = {0};
    char *span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "foo"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "foo {\n  Position: {10, 20}\n}");
    ecs_os_free(span);

    src = (ecs_script_source_t){0};
    span = NULL;
    if (ecs_script_entity_source(script, ecs_lookup(world, "bar"), &src)) {
        span = ecs_os_malloc(src.length + 1);
        ecs_os_memcpy(span, &script->code[src.offset], src.length);
        span[src.length] = '\0';
    }

    test_str(span, "bar {\n  Position: {\n    x: 10,\n    y: 20\n  }\n}");
    ecs_os_free(span);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_named_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {x: 10, y: 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_positional_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {30, 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_empty_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {30, 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_partial_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {y: 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_multi_line_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {"
    LINE "    x: 10,"
    LINE "    y: 20"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_value_form(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t h = ecs_entity_init(world, &(ecs_entity_desc_t){
        .name = "Health" });
    ecs_primitive_init(world, &(ecs_primitive_desc_t){
        .entity = h, .kind = EcsF32 });

    const char *expr =
    HEAD "foo {"
    LINE "  Health: 10"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    float v = 20;
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), h, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Health: 20"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_collection_form(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_expr(
        edits, ecs_lookup(world, "foo"), p, "[1, 2]"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: [1, 2]"
        LINE "  Tag"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_paren_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "Position foo(x: 10, y: 20)";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "Position foo(x: 30, y: 40)");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_preserves_comments(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "// header comment"
    LINE "foo { // entity comment"
    LINE "  /* before */ Position: {10, 20} // after"
    LINE "  Tag"
    LINE "}"
    LINE "// footer comment";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "// header comment"
        LINE "foo { // entity comment"
        LINE "  /* before */ Position: {30, 40} // after"
        LINE "  Tag"
        LINE "}"
        LINE "// footer comment");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_preserves_blank_lines_and_indent(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD ""
    LINE "foo {"
    LINE ""
    LINE "      Position: {10, 20}"
    LINE ""
    LINE "}"
    LINE "";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD ""
        LINE "foo {"
        LINE ""
        LINE "      Position: {30, 40}"
        LINE ""
        LINE "}"
        LINE "");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_tabs_indent(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t v_id = ecs_id(Velocity);

    const char *expr =
    HEAD "foo {"
    LINE "\tPosition: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    Velocity vel = {1, 2};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), v_id, &vel));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "\tPosition: {30, 40}"
        LINE "\tVelocity: {x: 1, y: 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_to_existing_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Tag"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_to_empty_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_no_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "parent {"
    LINE "  Kind foo"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "parent.foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "parent {"
        LINE "  Kind foo {"
        LINE "    Position: {x: 30, y: 40}"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_w_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t scope = ecs_entity(world, { .name = "game" });
    ecs_entity_t prev = ecs_set_scope(world, scope);

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_set_scope(world, prev);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "using game"
    LINE ""
    LINE "foo {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "using game"
        LINE ""
        LINE "foo {"
        LINE "  Tag"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_w_module(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "module game"
    LINE ""
    LINE "foo {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "game.foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "module game"
        LINE ""
        LINE "foo {"
        LINE "  Tag"
        LINE "  Position: {x: 30, y: 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_expr(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_expr(
        edits, ecs_lookup(world, "foo"), p, "{x: 1, y: 2}"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {x: 1, y: 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_expr_append(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_expr(
        edits, ecs_lookup(world, "foo"), p, "{1, 2}"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Tag"
        LINE "  Position: {1, 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_nested_child(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "a {"
    LINE "  b {"
    LINE "    c {"
    LINE "      Position: {10, 20}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "a.b.c"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a {"
        LINE "  b {"
        LINE "    c {"
        LINE "      Position: {1, 2}"
        LINE "    }"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_anonymous_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "{"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_query_t *q = ecs_query(world, { .terms = {{ p }}});
    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    ecs_entity_t e = it.entities[0];
    ecs_iter_fini(&it);
    ecs_query_fini(q);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(edits, e, p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "{"
        LINE "  Position: {1, 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_in_with_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "with Tag {"
    LINE "  foo {"
    LINE "    Position: {10, 20}"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "with Tag {"
        LINE "  foo {"
        LINE "    Position: {1, 2}"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_float_roundtrip(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {0, 0}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1.0f / 3.0f, -12345.678f};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_assert(result != NULL);

    ecs_world_t *world2 = ecs_init();

    ecs_entity_t p2 = ecs_struct(world2, {
        .entity = ecs_entity(world2, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    test_int(0, ecs_script_run_w_desc(world2, "test", result, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world2, "foo");
    test_assert(foo != 0);
    const Position *ptr = ecs_get_id(world2, foo, p2);
    test_assert(ptr != NULL);
    test_assert(ptr->x == v.x);
    test_assert(ptr->y == v.y);

    ecs_fini(world2);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_template_body_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "template Ship {"
    LINE "  child {"
    LINE "    Position: {10, 20}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Ship foo()";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t child = ecs_lookup(world, "foo.child");
    test_assert(child != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(edits, child, p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "template Ship {"
        LINE "  child {"
        LINE "    Position: {1, 2}"
        LINE "  }"
        LINE "}"
        LINE ""
        LINE "Ship foo()");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_for_loop_entity_fails(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "for i in 0..3 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {10, 20}"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t e = ecs_lookup(world, "e_1");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(-1, ecs_script_edits_set(edits, e, p, &v));
    ecs_log_set_level(-1);

    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_foreign_entity_fails(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_script_t *script = ecs_script_parse(world, "test", "foo {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t other = ecs_entity(world, { .name = "other" });

    ecs_log_set_level(-4);
    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(-1, ecs_script_edits_set(edits, other, p, &v));
    test_int(-1, ecs_script_edits_remove(edits, other, p));
    test_int(-1, ecs_script_edits_delete(edits, other));
    ecs_log_set_level(-1);

    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_twice_same_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v1 = {1, 2};
    Position v2 = {3, 4};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v1));
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v2));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {3, 4}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_remove_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_remove(edits, ecs_lookup(world, "foo"), p));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Tag"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_remove_component_multi_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {"
    LINE "    x: 10,"
    LINE "    y: 20"
    LINE "  }"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_remove(edits, ecs_lookup(world, "foo"), p));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Tag"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_remove_missing_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_remove(edits, ecs_lookup(world, "foo"), p));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, expr);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_remove_tag(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });
    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Other" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "  Other"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_remove(edits,
        ecs_lookup(world, "foo"), ecs_lookup(world, "Tag")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Other"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_first(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "}"
    LINE "bar {}"
    LINE "zoo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "foo")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "bar {}"
        LINE "zoo {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_w_annotation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "@tree ChildOf"
    LINE "prefab Foo {"
    LINE "  Tag"
    LINE "}"
    LINE ""
    LINE "@tree ChildOf"
    LINE "prefab Bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "Foo")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "@tree ChildOf"
        LINE "prefab Bar {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_custom_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "struct Sync(rate: f32)"
    LINE "@Save @Sync(rate: 10)"
    LINE "foo {}"
    LINE "@Sync(rate: 10)"
    LINE "struct Health(@Save @Sync(rate: 10) value: f32)";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t save = ecs_lookup(world, "Save");
    ecs_entity_t sync = ecs_lookup(world, "Sync");
    ecs_entity_t member = ecs_lookup(world, "Health.value");

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    float rate = 20;
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), sync, &rate));
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "Health"), sync, &rate));

    /* Annotations of struct members cannot be edited */
    ecs_log_set_level(-4);
    test_assert(!ecs_script_entity_source(script, member, NULL));
    test_assert(ecs_script_edits_set(edits, member, sync, &rate) != 0);
    test_assert(ecs_script_edits_remove(edits, member, save) != 0);

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "Save {}"
        LINE "struct Sync(rate: f32)"
        LINE "@Save @Sync(rate: 20)"
        LINE "foo {}"
        LINE "@Sync(rate: 20)"
        LINE "struct Health(@Save @Sync(rate: 10) value: f32)");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_w_custom_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "@Save a {}"
    LINE "b {}"
    LINE "@brief Hello"
    LINE "@Save"
    LINE "@Save c {}"
    LINE "d {}"
    LINE "@Save struct E(@Save x: f32)"
    LINE "f {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "b")));
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "c")));
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "E")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "Save {}"
        LINE "@Save a {}"
        LINE "d {}"
        LINE "f {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_function_w_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "@brief Hello"
    LINE "@Save"
    LINE "fn f(x: i32) -> i32 { x }"
    LINE "a {}"
    LINE "@Save fn g(x: i32) -> i32 { x }"
    LINE "b {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    /* Functions cannot be edited, with or without annotations */
    ecs_entity_t f = ecs_lookup(world, "f");
    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    ecs_log_set_level(-4);
    test_assert(!ecs_script_entity_source(script, f, NULL));
    test_assert(ecs_script_edits_delete(edits, f) != 0);

    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "a")));
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "b")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "Save {}"
        LINE "@brief Hello"
        LINE "@Save"
        LINE "fn f(x: i32) -> i32 { x }"
        LINE "@Save fn g(x: i32) -> i32 { x }"
        LINE "");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_remove_component_second_block(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Tag"
    LINE "}"
    LINE ""
    LINE "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    ecs_script_component_source_t src;
    test_bool(true, ecs_script_component_source(script, foo, p, &src));
    test_int(6, src.line);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_remove(edits, foo, p));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Tag"
        LINE "}"
        LINE ""
        LINE "foo {"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_middle(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {}"
    LINE "bar {"
    LINE "  Tag"
    LINE "}"
    LINE "zoo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "bar")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {}"
        LINE "zoo {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_last(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "bar")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "foo {}\n");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_nested_child(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "a {"
    LINE "  b {"
    LINE "    c {}"
    LINE "    d {}"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "a.b.c")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a {"
        LINE "  b {"
        LINE "    d {}"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_entity_w_edits_inside(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "a {"
    LINE "  b {"
    LINE "    Position: {10, 20}"
    LINE "  }"
    LINE "}"
    LINE "c {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "a.b"), p, &v));
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "a")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "c {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_w_trailing_comment(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {} // comment"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "foo")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "bar {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_preserves_preceding_comment(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "// keep me"
    LINE "foo {}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "foo")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "// keep me"
        LINE "bar {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_multiple_edits_one_apply(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t vel = ecs_id(Velocity);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "a {"
    LINE "  Position: {1, 2}"
    LINE "}"
    LINE "b {"
    LINE "  Position: {3, 4}"
    LINE "}"
    LINE "c {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position pa = {10, 20};
    Position pb = {30, 40};
    Velocity vc = {5, 6};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "a"), p, &pa));
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "b"), p, &pb));
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "c"), vel, &vc));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a {"
        LINE "  Position: {10, 20}"
        LINE "}"
        LINE "b {"
        LINE "  Position: {30, 40}"
        LINE "}"
        LINE "c {"
        LINE "  Tag"
        LINE "  Velocity: {x: 5, y: 6}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_apply_twice_same_result(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "a {"
    LINE "  Position: {1, 2}"
    LINE "}"
    LINE "b {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position pa = {10, 20};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "a"), p, &pa));
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "b")));

    char *first = ecs_script_edits_apply(edits);
    char *second = ecs_script_edits_apply(edits);
    test_str(first, second);
    test_str(first,
        HEAD "a {"
        LINE "  Position: {10, 20}"
        LINE "}"
        LINE "");

    ecs_os_free(first);
    ecs_os_free(second);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_apply_result_runs(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "a {"
    LINE "  Position: {1, 2}"
    LINE "}"
    LINE "b {"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position pa = {10, 20};
    Position pb = {30, 40};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "a"), p, &pa));
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "b"), p, &pb));

    char *result = ecs_script_edits_apply(edits);
    test_assert(result != NULL);

    ecs_world_t *world2 = ecs_init();

    ecs_entity_t p2 = ecs_struct(world2, {
        .entity = ecs_entity(world2, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_init(world2, &(ecs_entity_desc_t){ .name = "Tag" });
    test_int(0, ecs_script_run_w_desc(world2, "test", result, &ir_desc, NULL));

    const Position *ptr = ecs_get_id(world2, ecs_lookup(world2, "a"), p2);
    test_assert(ptr != NULL);
    test_int(10, ptr->x);
    test_int(20, ptr->y);

    ptr = ecs_get_id(world2, ecs_lookup(world2, "b"), p2);
    test_assert(ptr != NULL);
    test_int(30, ptr->x);
    test_int(40, ptr->y);

    ecs_fini(world2);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_apply_deleted_entity_gone(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .code =
            HEAD "a {}"
            LINE "b {}"
            LINE "c {}"
    });

    test_assert(s != 0);
    test_assert(ecs_lookup(world, "b") != 0);

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    ecs_script_edits_t *edits = ecs_script_edits_new(sc->script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "b")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "a {}\nc {}");
    ecs_script_edits_free(edits);

    test_int(0, ecs_script_update(world, s, 0, result));

    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_os_free(result);
    ecs_fini(world);
}

void Edit_apply_no_edits(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {} // comment"
    LINE ""
    LINE "bar {"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    char *result = ecs_script_edits_apply(edits);
    test_str(result, expr);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_in_module_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t scope = ecs_entity(world, { .name = "game" });
    ecs_entity_t prev = ecs_set_scope(world, scope);

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_set_scope(world, prev);

    const char *expr =
    HEAD "module game"
    LINE ""
    LINE "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "game.foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "module game"
        LINE ""
        LINE "foo {"
        LINE "  Position: {1, 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_replaces_tag_stmt(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {"
    LINE "  Position"
    LINE "  Tag"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {x: 30, y: 40}"
        LINE "  Tag"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_f32_shortest_repr(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_lookup(world, "Position");

    ecs_script_t *script = ecs_script_parse(world, "test", HEAD "foo {"
                LINE "  Position: {0, 0}"
                LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1.2345f, 0.1f};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), p, &v));
    char *result = ecs_script_edits_apply(edits);
    ecs_script_edits_free(edits);
    ecs_script_free(script);

    test_str(result,
        HEAD "foo {"
        LINE "  Position: {1.2345, 0.1}"
        LINE "}");

    ecs_os_free(result);
    ecs_fini(world);
}

void Edit_set_f32_integral_no_fraction(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_lookup(world, "Position");

    ecs_script_t *script = ecs_script_parse(world, "test", HEAD "foo {"
                LINE "  Position: {0, 0}"
                LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1.0f, -0.5f};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), p, &v));
    char *result = ecs_script_edits_apply(edits);
    ecs_script_edits_free(edits);
    ecs_script_free(script);

    test_str(result,
        HEAD "foo {"
        LINE "  Position: {1, -0.5}"
        LINE "}");

    ecs_os_free(result);
    ecs_fini(world);
}

void Edit_set_f32_negative_zero(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_lookup(world, "Position");

    ecs_script_t *script = ecs_script_parse(world, "test", HEAD "foo {"
                LINE "  Position: {1, 1}"
                LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {-0.0f, 0.0f};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), p, &v));
    char *result = ecs_script_edits_apply(edits);
    ecs_script_edits_free(edits);
    ecs_script_free(script);

    test_str(result,
        HEAD "foo {"
        LINE "  Position: {0, 0}"
        LINE "}");

    ecs_os_free(result);
    ecs_fini(world);
}

void Edit_set_f32_third(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    float value = 1.0f / 3.0f;

    ecs_entity_t p = ecs_lookup(world, "Position");

    ecs_script_t *script = ecs_script_parse(world, "test", HEAD "foo {"
                LINE "  Position: {0, 0}"
                LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {value, value};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), p, &v));
    char *result = ecs_script_edits_apply(edits);
    ecs_script_edits_free(edits);
    ecs_script_free(script);

    test_str(result,
        HEAD "foo {"
        LINE "  Position: {0.33333334, 0.33333334}"
        LINE "}");

    test_assert((float)strtod("0.33333334", NULL) == value);

    ecs_os_free(result);
    ecs_fini(world);
}

void Edit_set_f32_small_exponent(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    float value = 1e-7f;

    ecs_entity_t p = ecs_lookup(world, "Position");

    ecs_script_t *script = ecs_script_parse(world, "test", HEAD "foo {"
                LINE "  Position: {0, 0}"
                LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {value, 1.5f};
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), p, &v));
    char *result = ecs_script_edits_apply(edits);
    ecs_script_edits_free(edits);
    ecs_script_free(script);

    test_str(result,
        HEAD "foo {"
        LINE "  Position: {0.0000001, 1.5}"
        LINE "}");

    ecs_os_free(result);
    ecs_fini(world);
}

void Edit_set_f32_roundtrips_in_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {0, 0}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {3.14159f, 1e-7f};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_assert(result != NULL);
    test_assert(strstr(result, "3.14159") != NULL);
    test_assert(strstr(result, "3.1415901184") == NULL);

    ecs_world_t *world2 = ecs_init();

    ecs_entity_t p2 = ecs_struct(world2, {
        .entity = ecs_entity(world2, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    test_int(0, ecs_script_run_w_desc(world2, "test", result, &ir_desc, NULL));

    const Position *ptr = ecs_get_id(world2, ecs_lookup(world2, "foo"), p2);
    test_assert(ptr != NULL);
    test_assert(ptr->x == v.x);
    test_assert(ptr->y == v.y);
    ecs_fini(world2);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_f64_shortest_repr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t pos = ecs_entity_init(world, &(ecs_entity_desc_t){
        .name = "Point64" });
    ecs_entity_t p = ecs_struct(world, {
        .entity = pos,
        .members = {
            {"x", ecs_id(ecs_f64_t)},
            {"y", ecs_id(ecs_f64_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Point64: {0, 0}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    double v[2] = {0.1, 2.0};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "foo"), p, v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Point64: {0.1, 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_before_and_after(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "bar {}"
    LINE ""
    LINE "zoo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "bar")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {}"
        LINE ""
        LINE "zoo {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_first_in_file(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "foo")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "bar {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_last_in_file(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "bar {}"
    LINE "";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "bar")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "foo {}\n");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_first_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "a {"
    LINE "  b {}"
    LINE ""
    LINE "  c {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "a.b")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a {"
        LINE "  c {}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_last_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "a {"
    LINE "  b {}"
    LINE ""
    LINE "  c {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "a.c")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a {"
        LINE "  b {}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_middle_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "a {"
    LINE "  b {}"
    LINE ""
    LINE "  c {}"
    LINE ""
    LINE "  d {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "a.c")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a {"
        LINE "  b {}"
        LINE ""
        LINE "  d {}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_only_after(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "bar {}"
    LINE ""
    LINE "zoo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "bar")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {}"
        LINE ""
        LINE "zoo {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_delete_blank_line_only_before(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "bar {}"
    LINE "zoo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, ecs_lookup(world, "bar")));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {}"
        LINE ""
        LINE "zoo {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_two_managed_code_scripts(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "a_entity {}" });
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "b_entity {}" });

    test_assert(a != 0);
    test_assert(b != 0);

    const EcsScript *asc = ecs_get(world, a, EcsScript);
    const EcsScript *bsc = ecs_get(world, b, EcsScript);
    test_assert(asc != NULL);
    test_assert(bsc != NULL);

    ecs_entity_t be = ecs_lookup(world, "b_entity");
    test_assert(be != 0);

    test_bool(false, ecs_script_entity_source(asc->script, be, NULL));
    test_bool(true, ecs_script_entity_source(bsc->script, be, NULL));

    ecs_entity_t ae = ecs_lookup(world, "a_entity");
    test_bool(true, ecs_script_entity_source(asc->script, ae, NULL));
    test_bool(false, ecs_script_entity_source(bsc->script, ae, NULL));

    ecs_fini(world);
}

void Edit_edit_two_managed_code_scripts(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "a_entity {"
        LINE "  Position: {1, 2}"
        LINE "}" });
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "b_entity {"
        LINE "  Position: {3, 4}"
        LINE "}" });

    const EcsScript *asc = ecs_get(world, a, EcsScript);
    const EcsScript *bsc = ecs_get(world, b, EcsScript);

    ecs_script_edits_t *edits = ecs_script_edits_new(bsc->script);
    Position v = {10, 20};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "b_entity"), p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "b_entity {"
        LINE "  Position: {10, 20}"
        LINE "}");

    ecs_script_edits_t *a_edits = ecs_script_edits_new(asc->script);
    char *a_result = ecs_script_edits_apply(a_edits);
    test_str(a_result,
        HEAD "a_entity {"
        LINE "  Position: {1, 2}"
        LINE "}");

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_edits_set(
        a_edits, ecs_lookup(world, "b_entity"), p, &v));
    ecs_log_set_level(-1);

    ecs_os_free(a_result);
    ecs_os_free(result);
    ecs_script_edits_free(a_edits);
    ecs_script_edits_free(edits);
    ecs_fini(world);
}

void Edit_source_two_managed_file_scripts(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "a.flecs";
    edit_files[0].content = "a_entity {}\n";
    edit_files[1].name = "b.flecs";
    edit_files[1].content = "b_entity {}\n";

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_script(world, {
        .ir = ir_enabled, .filename = "a.flecs" });
    ecs_entity_t b = ecs_script(world, {
        .ir = ir_enabled, .filename = "b.flecs" });

    test_assert(a != 0);
    test_assert(b != 0);
    test_str("a.flecs", ecs_get_name(world, a));
    test_str("b.flecs", ecs_get_name(world, b));

    const EcsScript *asc = ecs_get(world, a, EcsScript);
    const EcsScript *bsc = ecs_get(world, b, EcsScript);
    test_str("a.flecs", asc->filename);
    test_str("b.flecs", bsc->filename);

    ecs_entity_t be = ecs_lookup(world, "b_entity");
    test_bool(false, ecs_script_entity_source(asc->script, be, NULL));
    test_bool(true, ecs_script_entity_source(bsc->script, be, NULL));

    test_uint(b, ecs_script_entity_owner(world, be));
    test_uint(a, ecs_script_entity_owner(world, ecs_lookup(world, "a_entity")));

    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_include_creates_managed_script(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "scene/child.flecs";
    edit_files[0].content = "included_entity {}\n";
    edit_files[1].name = "scene/parent.flecs";
    edit_files[1].content =
        "include child.flecs\n"
        "own_entity {}\n";

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled, .filename = "scene/parent.flecs" });
    test_assert(s != 0);

    ecs_entity_t inc = ecs_lookup_path_w_sep(
        world, 0, "scene/child.flecs", "/", NULL, false);
    test_assert(inc != 0);
    test_assert(inc != s);
    test_str("child.flecs", ecs_get_name(world, inc));

    const EcsScript *isc = ecs_get(world, inc, EcsScript);
    test_assert(isc != NULL);
    test_assert(isc->script != NULL);
    test_str("scene/child.flecs", isc->filename);

    ecs_entity_t ie = ecs_lookup(world, "included_entity");
    ecs_entity_t oe = ecs_lookup(world, "own_entity");
    test_assert(ie != 0);
    test_assert(oe != 0);

    test_assert(ecs_has_pair(world, ie, ecs_id(EcsScript), inc));
    test_assert(!ecs_has_pair(world, ie, ecs_id(EcsScript), s));
    test_assert(ecs_has_pair(world, oe, ecs_id(EcsScript), s));

    const EcsScript *psc = ecs_get(world, s, EcsScript);
    test_bool(false, ecs_script_entity_source(psc->script, ie, NULL));
    test_bool(true, ecs_script_entity_source(isc->script, ie, NULL));

    test_uint(inc, ecs_script_entity_owner(world, ie));
    test_uint(s, ecs_script_entity_owner(world, oe));

    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_include_resolves_relative_to_script_dir(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "scene/child.flecs";
    edit_files[0].content = "included_entity {}\n";
    edit_files[1].name = "child.flecs";
    edit_files[1].content = "wrong_entity {}\n";
    edit_files[2].name = "scene/parent.flecs";
    edit_files[2].content = "include child.flecs\n";

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled, .filename = "scene/parent.flecs" });
    test_assert(s != 0);

    test_assert(ecs_lookup(world, "included_entity") != 0);
    test_assert(ecs_lookup(world, "wrong_entity") == 0);
    test_assert(ecs_lookup_path_w_sep(
        world, 0, "scene/child.flecs", "/", NULL, false) != 0);

    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_include_edit_applies_to_included_file(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "scene/child.flecs";
    edit_files[0].content =
        "included_entity {\n"
        "  Position: {1, 2}\n"
        "}\n";
    edit_files[1].name = "scene/parent.flecs";
    edit_files[1].content =
        "include child.flecs\n"
        "own_entity {\n"
        "  Position: {3, 4}\n"
        "}\n";

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled, .filename = "scene/parent.flecs" });
    test_assert(s != 0);

    ecs_entity_t ie = ecs_lookup(world, "included_entity");
    ecs_entity_t inc = ecs_script_entity_owner(world, ie);
    test_assert(inc != 0);
    test_assert(inc != s);

    const EcsScript *isc = ecs_get(world, inc, EcsScript);
    ecs_script_edits_t *edits = ecs_script_edits_new(isc->script);
    Position v = {10, 20};
    test_int(0, ecs_script_edits_set(edits, ie, p, &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        "included_entity {\n"
        "  Position: {10, 20}\n"
        "}\n");

    const EcsScript *psc = ecs_get(world, s, EcsScript);
    test_str(psc->script->code, edit_files[1].content);

    test_int(0, ecs_script_update(world, inc, 0, result));

    const float *ptr = ecs_get_id(
        world, ecs_lookup(world, "included_entity"), p);
    test_assert(ptr != NULL);
    test_int(10, ptr[0]);
    test_int(20, ptr[1]);

    ptr = ecs_get_id(world, ecs_lookup(world, "own_entity"), p);
    test_assert(ptr != NULL);
    test_int(3, ptr[0]);
    test_int(4, ptr[1]);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_include_parent_update_keeps_included_script(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "scene/child.flecs";
    edit_files[0].content = "included_entity {}\n";
    edit_files[1].name = "scene/parent.flecs";
    edit_files[1].content =
        "include child.flecs\n"
        "own_entity {}\n";

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled, .filename = "scene/parent.flecs" });
    test_assert(s != 0);

    ecs_entity_t inc = ecs_lookup_path_w_sep(
        world, 0, "scene/child.flecs", "/", NULL, false);
    ecs_entity_t ie = ecs_lookup(world, "included_entity");
    test_assert(inc != 0);
    test_assert(ie != 0);

    test_int(0, ecs_script_update(world, s, 0,
        "include child.flecs\n"
        "own_entity {}\n"
        "new_entity {}\n"));

    test_uint(inc, ecs_lookup_path_w_sep(
        world, 0, "scene/child.flecs", "/", NULL, false));
    test_uint(ie, ecs_lookup(world, "included_entity"));
    test_assert(ecs_lookup(world, "new_entity") != 0);
    test_uint(inc, ecs_script_entity_owner(world, ie));

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_each_pair_t(world, EcsScript, EcsWildcard);
        while (ecs_each_next(&it)) {
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                if (!ecs_os_strcmp(
                    ecs_get_name(world, it.entities[i]), "included_entity"))
                {
                    count ++;
                }
            }
        }
        test_int(1, count);
    }

    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_include_update_included_script(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "scene/child.flecs";
    edit_files[0].content = "included_entity {}\n";
    edit_files[1].name = "scene/parent.flecs";
    edit_files[1].content =
        "include child.flecs\n"
        "own_entity {}\n";

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled, .filename = "scene/parent.flecs" });
    test_assert(s != 0);

    ecs_entity_t inc = ecs_lookup_path_w_sep(
        world, 0, "scene/child.flecs", "/", NULL, false);
    test_assert(inc != 0);

    test_int(0, ecs_script_update(world, inc, 0, "other_entity {}\n"));

    test_assert(ecs_lookup(world, "included_entity") == 0);
    test_assert(ecs_lookup(world, "other_entity") != 0);
    test_assert(ecs_lookup(world, "own_entity") != 0);
    test_uint(inc, ecs_script_entity_owner(
        world, ecs_lookup(world, "other_entity")));

    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_include_clear_parent_keeps_included_script(void) {
    ecs_os_set_api_defaults();
    edit_default_fopen = ecs_os_api.fopen_;
    edit_default_fread = ecs_os_api.fread_;
    edit_default_fclose = ecs_os_api.fclose_;

    ecs_os_api_t api = ecs_os_api;
    api.fopen_ = edit_fopen;
    api.fread_ = edit_fread;
    api.fclose_ = edit_fclose;
    ecs_os_set_api(&api);

    edit_files[0].name = "scene/child.flecs";
    edit_files[0].content = "included_entity {}\n";
    edit_files[1].name = "scene/parent.flecs";
    edit_files[1].content =
        "include child.flecs\n"
        "own_entity {}\n";

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled, .filename = "scene/parent.flecs" });
    test_assert(s != 0);

    ecs_entity_t inc = ecs_lookup_path_w_sep(
        world, 0, "scene/child.flecs", "/", NULL, false);
    test_assert(inc != 0);

    ecs_script_clear(world, s, 0);

    test_assert(ecs_lookup(world, "own_entity") == 0);
    test_assert(ecs_is_alive(world, inc));
    test_assert(ecs_lookup(world, "included_entity") != 0);
    test_uint(inc, ecs_script_entity_owner(
        world, ecs_lookup(world, "included_entity")));

    ecs_script_clear(world, inc, 0);
    test_assert(ecs_lookup(world, "included_entity") == 0);

    ecs_delete(world, s);
    test_assert(!ecs_is_alive(world, inc));

    ecs_fini(world);

    api = ecs_os_api;
    api.fopen_ = edit_default_fopen;
    api.fread_ = edit_default_fread;
    api.fclose_ = edit_default_fclose;
    ecs_os_set_api(&api);
    memset(edit_files, 0, sizeof(edit_files));
}

void Edit_entity_owner_plain(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "foo {"
        LINE "  bar {}"
        LINE "}" });

    test_assert(s != 0);
    test_uint(s, ecs_script_entity_owner(world, ecs_lookup(world, "foo")));
    test_uint(s, ecs_script_entity_owner(world, ecs_lookup(world, "foo.bar")));

    ecs_fini(world);
}

void Edit_entity_owner_no_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });

    test_uint(0, ecs_script_entity_owner(world, e));
    test_uint(0, ecs_script_entity_owner(world, 0));
    test_uint(0, ecs_script_entity_owner(world, 100000));

    ecs_fini(world);
}

void Edit_entity_owner_unmanaged_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, "test", "foo {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    test_uint(0, ecs_script_entity_owner(world, ecs_lookup(world, "foo")));

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_entity_owner_for_loop_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "for i in 0..3 {"
        LINE "  \"e_{i}\" {}"
        LINE "}" });

    test_assert(s != 0);

    ecs_entity_t e = ecs_lookup(world, "e_1");
    test_assert(e != 0);
    test_uint(0, ecs_script_entity_owner(world, e));

    ecs_fini(world);
}

void Edit_delete_recorded_before_entity_deleted(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, foo));

    ecs_delete(world, foo);
    test_assert(!ecs_is_alive(world, foo));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, "bar {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_clear_delete_after_entity_deleted(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_delete(edits, foo));
    test_int(1, ecs_script_edits_count(edits));

    ecs_delete(world, foo);

    test_int(0, ecs_script_edits_clear(edits, foo, 0));
    test_int(0, ecs_script_edits_count(edits));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, expr);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_clear_set(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(edits, foo, p, &v));
    test_int(1, ecs_script_edits_count(edits));

    test_int(0, ecs_script_edits_clear(edits, foo, p));
    test_int(0, ecs_script_edits_count(edits));

    char *result = ecs_script_edits_apply(edits);
    test_str(result, expr);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_clear_unknown_edit(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(-1, ecs_script_edits_clear(edits, foo, 0));
    test_int(-1, ecs_script_edits_clear(edits, foo, p));

    Position v = {1, 2};
    test_int(0, ecs_script_edits_set(edits, foo, p, &v));
    test_int(-1, ecs_script_edits_clear(edits, foo, 0));
    test_int(1, ecs_script_edits_count(edits));

    test_int(0, ecs_script_edits_clear(edits, foo, p));
    test_int(-1, ecs_script_edits_clear(edits, foo, p));

    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_after_clear(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v1 = {1, 2};
    test_int(0, ecs_script_edits_set(edits, foo, p, &v1));
    test_int(0, ecs_script_edits_clear(edits, foo, p));

    Position v2 = {3, 4};
    test_int(0, ecs_script_edits_set(edits, foo, p, &v2));
    test_int(1, ecs_script_edits_count(edits));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {3, 4}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_count_edits(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t v = ecs_id(Velocity);

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "  Velocity: {1, 2}"
    LINE "}"
    LINE "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    ecs_entity_t bar = ecs_lookup(world, "bar");
    test_assert(foo != 0);
    test_assert(bar != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_count(edits));

    Position pv = {1, 2};
    test_int(0, ecs_script_edits_set(edits, foo, p, &pv));
    test_int(1, ecs_script_edits_count(edits));

    test_int(0, ecs_script_edits_set(edits, foo, p, &pv));
    test_int(1, ecs_script_edits_count(edits));

    test_int(0, ecs_script_edits_remove(edits, foo, v));
    test_int(2, ecs_script_edits_count(edits));

    test_int(0, ecs_script_edits_delete(edits, bar));
    test_int(3, ecs_script_edits_count(edits));

    test_int(0, ecs_script_edits_clear(edits, foo, v));
    test_int(2, ecs_script_edits_count(edits));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {1, 2}"
        LINE "  Velocity: {1, 2}"
        LINE "}"
        LINE "");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_for_recreated_entity_after_clear(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t p = ecs_id(Position);

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "foo {"
        LINE "  Position: {10, 20}"
        LINE "}" });

    test_assert(s != 0);

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(sc->script);
    test_int(0, ecs_script_edits_delete(edits, foo));
    test_int(1, ecs_script_edits_count(edits));

    ecs_delete(world, foo);
    test_assert(!ecs_is_alive(world, foo));

    test_int(0, ecs_script_edits_clear(edits, foo, 0));
    test_int(0, ecs_script_edits_count(edits));

    char *unchanged = ecs_script_edits_apply(edits);
    test_assert(unchanged != NULL);
    ecs_script_edits_free(edits);

    test_int(0, ecs_script_update(world, s, 0, unchanged));
    ecs_os_free(unchanged);

    ecs_entity_t new_foo = ecs_lookup(world, "foo");
    test_assert(new_foo != 0);
    test_assert(new_foo != foo);

    sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);

    ecs_script_edits_t *edits2 = ecs_script_edits_new(sc->script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(edits2, new_foo, p, &v));
    test_int(1, ecs_script_edits_count(edits2));

    char *result = ecs_script_edits_apply(edits2);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {30, 40}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits2);
    ecs_fini(world);
}

void Edit_set_positional_enum_map(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t color = ecs_enum(world, {
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {{"Red"}, {"Green"}}
    });
    ecs_entity_t map_type = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = color, .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t type = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Container"}),
        .members = {{"values", map_type}}
    });

    ecs_script_t *script = ecs_script_parse(world, "test", "foo { Container: {[Red: 10]} }", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    ecs_map_t map;
    ecs_map_init(&map, NULL);
    *ecs_map_ensure(&map, 0) = 20;
    test_int(ecs_script_edits_set(edits, ecs_lookup(world, "foo"), type, &map), 0);
    char *result = ecs_script_edits_apply(edits);
    test_str(result, "foo { Container: {[Red: 20]} }");
    test_int(ecs_script_run(world, NULL, result, NULL), 0);
    ecs_os_free(result);
    ecs_map_fini(&map);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_from_scene_no_changes(void) {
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
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    const char *code_before = sc->code;
    ecs_script_t *script_before = sc->script;

    test_int(0, ecs_script_from_scene(world, s));

    sc = ecs_get(world, s, EcsScript);
    test_assert(sc->code == code_before);
    test_assert(sc->script == script_before);
    test_str(sc->code, code);

    ecs_fini(world);
}

void Edit_from_scene_no_changes_float_literal(void) {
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
    HEAD "foo {"
    LINE "  Position: {10.0, 20.50}"
    LINE "}"
    LINE "bar {"
    LINE "  Position: {x: 0.1, y: -1.25}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    test_int(0, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code, code);

    ecs_fini(world);
}

void Edit_from_scene_changed_value(void) {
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
        .code =
            HEAD "foo {"
            LINE "  Position: {10, 20}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {30, 40});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "foo {"
        LINE "  Position: {30, 40}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_changed_value_named(void) {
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
        .code =
            HEAD "foo {"
            LINE "  Position: {x: 10, y: 20}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {1.5, 20});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "foo {"
        LINE "  Position: {x: 1.5, y: 20}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_preserves_layout(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .code =
            HEAD "// The foo entity"
            LINE "foo {"
            LINE "    Tag"
            LINE "    Position: {10, 20} // position"
            LINE "}"
            LINE ""
            LINE "/* bar */"
            LINE "bar {"
            LINE "    Position: {1, 2}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {11, 20});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "// The foo entity"
        LINE "foo {"
        LINE "    Tag"
        LINE "    Position: {11, 20} // position"
        LINE "}"
        LINE ""
        LINE "/* bar */"
        LINE "bar {"
        LINE "    Position: {1, 2}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_changed_child(void) {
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
        .code =
            HEAD "parent {"
            LINE "  Position: {1, 2}"
            LINE "  child {"
            LINE "    Position: {3, 4}"
            LINE "  }"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t child = ecs_lookup(world, "parent.child");
    test_assert(child != 0);
    ecs_set(world, child, Position, {5, 6});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "parent {"
        LINE "  Position: {1, 2}"
        LINE "  child {"
        LINE "    Position: {5, 6}"
        LINE "  }"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_multiple_entities(void) {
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

    ecs_entity_t s = ecs_script(world, {
        .code =
            HEAD "a {"
            LINE "  Position: {1, 2}"
            LINE "  Velocity: {3, 4}"
            LINE "}"
            LINE "b {"
            LINE "  Position: {5, 6}"
            LINE "}"
            LINE "c {"
            LINE "  Velocity: {7, 8}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t c = ecs_lookup(world, "c");
    test_assert(a != 0);
    test_assert(c != 0);
    ecs_set(world, a, Velocity, {30, 40});
    ecs_set(world, c, Velocity, {70, 80});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "a {"
        LINE "  Position: {1, 2}"
        LINE "  Velocity: {30, 40}"
        LINE "}"
        LINE "b {"
        LINE "  Position: {5, 6}"
        LINE "}"
        LINE "c {"
        LINE "  Velocity: {70, 80}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_partial_initializer(void) {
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
    HEAD "foo {"
    LINE "  Position: {x: 10}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    test_int(0, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, code);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {10, 20});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "foo {"
        LINE "  Position: {x: 10, y: 20}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_updates_entities(void) {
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
        .code =
            HEAD "foo {"
            LINE "  Position: {10, 20}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {30, 40});

    test_int(1, ecs_script_from_scene(world, s));
    foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_script_source_t src = {0};
    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(ecs_script_entity_source(sc->script, foo, &src));
    test_int(src.line, 1);

    const char *code_before = sc->code;
    test_int(0, ecs_script_from_scene(world, s));
    test_assert(ecs_get(world, s, EcsScript)->code == code_before);

    ecs_set(world, foo, Position, {50, 60});
    test_int(1, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code,
        HEAD "foo {"
        LINE "  Position: {50, 60}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_skip_variable_expr(void) {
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
    HEAD "const v = 10"
    LINE "foo {"
    LINE "  Position: {$v, 20}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {30, 40});

    test_int(0, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, code);

    ecs_fini(world);
}

void Edit_from_scene_skip_removed_component(void) {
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
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_remove(world, foo, Position);

    test_int(0, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, code);

    ecs_fini(world);
}

void Edit_from_scene_skip_added_component(void) {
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

    const char *code =
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Velocity, {1, 2});

    test_int(0, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, code);

    ecs_fini(world);
}

void Edit_from_scene_skip_deleted_component(void) {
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
    HEAD "foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    ecs_delete(world, ecs_id(Position));

    test_int(0, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, code);

    ecs_fini(world);
}

void Edit_from_scene_skip_template_body(void) {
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
    HEAD "template Tree {"
    LINE "  trunk {"
    LINE "    Position: {1, 2}"
    LINE "  }"
    LINE "}"
    LINE "tree {"
    LINE "  Tree: {}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .code = code, .ir = ir_enabled });
    test_assert(s != 0);

    ecs_entity_t trunk = ecs_lookup(world, "tree.trunk");
    test_assert(trunk != 0);
    ecs_set(world, trunk, Position, {3, 4});

    test_int(0, ecs_script_from_scene(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, code);

    ecs_fini(world);
}

void Edit_from_scene_pair(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .code =
            HEAD "foo {"
            LINE "  (Position, Tgt): {10, 20}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set_pair(world, foo, Position, Tgt, {30, 40});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "foo {"
        LINE "  (Position, Tgt): {30, 40}"
        LINE "}");

    ecs_fini(world);
}

void Edit_from_scene_not_a_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_from_scene(world, e));

    ecs_fini(world);
}

void Edit_save(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *filename = "edit_save_test.flecs";
    FILE *f = fopen(filename, "w");
    test_assert(f != NULL);
    fputs(
        HEAD "// comment"
        LINE "foo {"
        LINE "  Position: {10, 20}"
        LINE "}"
        LINE, f);
    fclose(f);

    ecs_entity_t s = ecs_script(world, {
        .filename = filename, .ir = ir_enabled });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Position, {30, 40});

    test_int(1, ecs_script_from_scene(world, s));
    test_int(0, ecs_script_save(world, s));

    f = ecs_os_fopen(filename, "r");
    test_assert(f != NULL);
    char saved[256];
    size_t read = ecs_os_fread(saved, 1, sizeof(saved) - 1, f);
    saved[read] = '\0';
    ecs_os_fclose(f);
    test_str(saved,
        HEAD "// comment"
        LINE "foo {"
        LINE "  Position: {30, 40}"
        LINE "}"
        LINE);

    remove(filename);

    ecs_fini(world);
}

void Edit_save_no_filename(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .code = "foo {}", .ir = ir_enabled });
    test_assert(s != 0);

    test_int(0, ecs_script_save(world, s));
    test_str(ecs_get(world, s, EcsScript)->code, "foo {}");

    ecs_fini(world);
}

void Edit_save_not_a_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_int(-1, ecs_script_save(world, e));

    ecs_fini(world);
}

void Edit_set_append_no_scope_two_components(void) {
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

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "parent {"
    LINE "  Kind foo"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position p = {30, 40};
    Velocity v = {1, 2};
    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_int(0, ecs_script_edits_set(edits, foo, ecs_id(Position), &p));
    test_int(0, ecs_script_edits_set(edits, foo, ecs_id(Velocity), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "parent {"
        LINE "  Kind foo {"
        LINE "    Position: {x: 30, y: 40}"
        LINE "    Velocity: {x: 1, y: 2}"
        LINE "  }"
        LINE "}");

    ecs_script_t *reparsed = ecs_script_parse(world, "test", result, NULL, NULL);
    test_assert(reparsed != NULL);
    ecs_script_free(reparsed);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_to_one_line_scope_two_components(void) {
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

    const char *expr =
    HEAD "bar {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position p = {30, 40};
    Velocity v = {1, 2};
    ecs_entity_t bar = ecs_lookup(world, "bar");
    test_int(0, ecs_script_edits_set(edits, bar, ecs_id(Position), &p));
    test_int(0, ecs_script_edits_set(edits, bar, ecs_id(Velocity), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "bar {"
        LINE "  Position: {x: 30, y: 40}"
        LINE "  Velocity: {x: 1, y: 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_null_entity_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_entity_t a;
        ecs_entity_t b;
    } Refs;

    ECS_COMPONENT(world, Refs);

    ecs_struct(world, {
        .entity = ecs_id(Refs),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "bar {}"
    LINE "foo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t bar = ecs_lookup(world, "bar");
    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(bar != 0);
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Refs v = {0, bar};
    test_int(0, ecs_script_edits_set(edits, foo, ecs_id(Refs), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "bar {}"
        LINE "foo {"
        LINE "  Refs: {a: 0, b: bar}"
        LINE "}");

    ecs_script_free(script);
    script = ecs_script_parse(world, "test", result, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    const Refs *r = ecs_get(world, foo, Refs);
    test_assert(r != NULL);
    test_uint(r->a, 0);
    test_uint(r->b, bar);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_null_entity_positional(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_entity_t a;
        ecs_id_t b;
    } Refs;

    ECS_COMPONENT(world, Refs);

    ecs_struct(world, {
        .entity = ecs_id(Refs),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_id_t)}
        }
    });

    const char *expr =
    HEAD "bar {}"
    LINE "foo {"
    LINE "  Refs: {bar, bar}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Refs v = {0, 0};
    test_int(0, ecs_script_edits_set(edits, foo, ecs_id(Refs), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "bar {}"
        LINE "foo {"
        LINE "  Refs: {0, 0}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_id_is_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_entity_t a;
        ecs_entity_t b;
    } Refs;

    ECS_COMPONENT(world, Refs);

    ecs_struct(world, {
        .entity = ecs_id(Refs),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "bar {}"
    LINE "foo {"
    LINE "  Refs: {a: #0, b: bar}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_component_source_t src;
    test_bool(true, ecs_script_component_source(script, foo, ecs_id(Refs), &src));
    test_bool(true, src.constant);

    test_bool(true, ecs_script_member_source(script, foo, ecs_id(Refs), "a", &src));
    test_bool(true, src.constant);

    test_bool(true, ecs_script_member_source(script, foo, ecs_id(Refs), "b", &src));
    test_bool(true, src.constant);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_entity_id_expr_not_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_entity_t a;
    } Refs;

    ECS_COMPONENT(world, Refs);

    ecs_struct(world, {
        .entity = ecs_id(Refs),
        .members = {
            {"a", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "bar { child {} }"
    LINE "foo {"
    LINE "  Refs: {a: #0.lookup(\"bar.child\")}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_component_source_t src;
    test_bool(true, ecs_script_member_source(script, foo, ecs_id(Refs), "a", &src));
    test_bool(false, src.constant);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_of_vector_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            {"name", ecs_id(ecs_string_t)},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t items = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            {"items", items}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Bag: {items: [{name: \"a\", count: 1}, {name: \"b\", count: 2}]}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, foo, ecs_id(Bag), "items[1].name",
        "\"c\""));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Bag: {items: [{name: \"a\", count: 1}, {name: \"c\", count: 2}]}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_no_scope_four_spaces(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "parent {"
    LINE "    Kind foo"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "parent.foo"), ecs_id(Position), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "parent {"
        LINE "    Kind foo {"
        LINE "        Position: {x: 30, y: 40}"
        LINE "    }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_append_no_scope_tabs(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Kind" });

    const char *expr =
    HEAD "parent {"
    LINE "\tKind foo"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Position v = {30, 40};
    test_int(0, ecs_script_edits_set(
        edits, ecs_lookup(world, "parent.foo"), ecs_id(Position), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "parent {"
        LINE "\tKind foo {"
        LINE "\t\tPosition: {x: 30, y: 40}"
        LINE "\t}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_through_value(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        int64_t a;
        ecs_value_t v;
    } S;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {
            { "a", ecs_id(ecs_i64_t) },
            { "v", ecs_id(ecs_value_t) }
        }
    });

    const char *expr =
    HEAD "a { S: {a: 1, v: {Point: {x: 10, y: 20}}} }"
    LINE "b { S: {a: 1, v: 4} }"
    LINE "c { S: {a: 1} }";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    ecs_entity_t c = ecs_lookup(world, "c");

    ecs_script_component_source_t src;
    test_bool(true, ecs_script_member_source(script, a, ecs_id(S), "v.Point.y", &src));
    test_bool(true, src.constant);
    test_bool(false, ecs_script_member_source(script, b, ecs_id(S), "v.f32", &src));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, a, ecs_id(S), "v.Point.y", "5"));
    test_int(0, ecs_script_edits_set_member(edits, b, ecs_id(S), "v.f32", "2.5"));
    test_int(0, ecs_script_edits_set_member(edits, c, ecs_id(S), "v.Point.x", "3"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "a { S: {a: 1, v: {Point: {x: 10, y: 5}}} }"
        LINE "b { S: {a: 1, v: {f32: 2.5}} }"
        LINE "c { S: {a: 1, v: {Point: {x: 3}}} }");

    ecs_script_free(script);
    script = ecs_script_parse(world, "test", result, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    const S *sb = ecs_get_id(world, b, ecs_id(S));
    test_uint(sb->v.type, ecs_id(ecs_f32_t));
    test_flt(*(float*)sb->v.ptr, 2.5);
    const S *sc = ecs_get_id(world, c, ecs_id(S));
    test_uint(sc->v.type, ecs_id(Point));
    test_int(((Point*)sc->v.ptr)->x, 3);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_f32_member_shortest(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        float x;
        float y;
        float z;
    } Size;

    ECS_COMPONENT(world, Size);

    ecs_struct(world, {
        .entity = ecs_id(Size),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Size: {60, 1, 60}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    Size v = {6.8f, 0.2f, 5.6f};
    test_int(0, ecs_script_edits_set(edits, foo, ecs_id(Size), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Size: {6.8, 0.2, 5.6}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_long_value_one_line(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *name;
        int32_t count;
    } Item;

    typedef struct {
        ecs_vec_t items;
    } Bag;

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            { "name", ecs_id(ecs_string_t) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t items_t = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            { "items", items_t }
        }
    });

    Item list[] = {
        { "the first item in the bag", 1 },
        { "the second item in the bag", 2 },
        { "the third item in the bag", 3 }
    };
    Bag v = { .items = { .array = list, .count = 3, .size = 3 } };

    const char *expr =
    HEAD "foo {"
    LINE "  Bag: {items: []}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), ecs_id(Bag), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Bag: {items: [{name: \"the first item in the bag\", count: 1}, "
            "{name: \"the second item in the bag\", count: 2}, "
            "{name: \"the third item in the bag\", count: 3}]}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_wraps_long_value(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *name;
        int32_t count;
    } Item;

    typedef struct {
        ecs_vec_t items;
    } Bag;

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            { "name", ecs_id(ecs_string_t) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t items_t = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            { "items", items_t }
        }
    });

    Item list[] = {
        { "the first item in the bag", 1 },
        { "the second item in the bag", 2 },
        { "the third item in the bag", 3 }
    };
    Bag v = { .items = { .array = list, .count = 3, .size = 3 } };
    Bag small = { .items = { .array = list, .count = 1, .size = 1 } };

    const char *expr =
    HEAD "foo {"
    LINE "  Bag: {items: []}"
    LINE "}"
    LINE "bar {}"
    LINE "baz { Bag: {items: []} }";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    ecs_script_edits_set_width(edits, 80);
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), ecs_id(Bag), &v));
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "bar"), ecs_id(Bag), &v));
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "baz"), ecs_id(Bag), &small));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Bag: {"
        LINE "    items: ["
        LINE "      {name: \"the first item in the bag\", count: 1},"
        LINE "      {name: \"the second item in the bag\", count: 2},"
        LINE "      {name: \"the third item in the bag\", count: 3}"
        LINE "    ]"
        LINE "  }"
        LINE "}"
        LINE "bar {"
        LINE "  Bag: {"
        LINE "    items: ["
        LINE "      {name: \"the first item in the bag\", count: 1},"
        LINE "      {name: \"the second item in the bag\", count: 2},"
        LINE "      {name: \"the third item in the bag\", count: 3}"
        LINE "    ]"
        LINE "  }"
        LINE "}"
        LINE "baz { Bag: {items: [{name: \"the first item in the bag\", count: 1}]} }");

    ecs_script_free(script);
    script = ecs_script_parse(world, "test", result, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));
    const Bag *bag = ecs_get_id(world, ecs_lookup(world, "bar"), ecs_id(Bag));
    test_assert(bag != NULL);
    test_int(ecs_vec_count(&bag->items), 3);

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_wraps_nested_value(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *name;
        int32_t count;
    } Item;

    typedef struct {
        ecs_vec_t items;
    } Bag;

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            { "name", ecs_id(ecs_string_t) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t items_t = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            { "items", items_t }
        }
    });

    Item list[] = {
        { "the first item in the bag", 1 },
        { "the second item in the bag", 2 },
        { "the third item in the bag", 3 }
    };
    Bag v = { .items = { .array = list, .count = 3, .size = 3 } };

    const char *expr =
    HEAD "foo {"
    LINE "    Bag: {items: []}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    ecs_script_edits_set_width(edits, 58);
    test_int(0, ecs_script_edits_set(edits, ecs_lookup(world, "foo"), ecs_id(Bag), &v));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "    Bag: {"
        LINE "        items: ["
        LINE "            {name: \"the first item in the bag\", count: 1},"
        LINE "            {"
        LINE "                name: \"the second item in the bag\","
        LINE "                count: 2"
        LINE "            },"
        LINE "            {name: \"the third item in the bag\", count: 3}"
        LINE "        ]"
        LINE "    }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_wraps_long_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            { "name", ecs_id(ecs_string_t) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t items_t = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            { "items", items_t }
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Bag: {items: [{name: \"the first item in the bag\", count: 1}]}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    ecs_script_edits_set_width(edits, 80);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Bag), "items", "[{name: \"the first item in the bag\", count: 1}, "
            "{name: \"the second item in the bag\", count: 2}]"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Bag: {"
        LINE "    items: ["
        LINE "      {name: \"the first item in the bag\", count: 1},"
        LINE "      {name: \"the second item in the bag\", count: 2}"
        LINE "    ]"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_wraps_in_multi_line_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            { "name", ecs_id(ecs_string_t) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t items_t = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            { "items", items_t }
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Bag: {"
    LINE "    items: []"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    ecs_script_edits_set_width(edits, 80);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Bag), "items", "[{name: \"the first item in the bag\", count: 1}, "
            "{name: \"the second item in the bag\", count: 2}]"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Bag: {"
        LINE "    items: ["
        LINE "      {name: \"the first item in the bag\", count: 1},"
        LINE "      {name: \"the second item in the bag\", count: 2}"
        LINE "    ]"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Range) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Range" }),
        .members = {
            { "min", ecs_id(ecs_f32_t) },
            { "max", ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t ecs_id(Ranges) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ranges" }),
        .members = {
            { "size", ecs_id(Range) },
            { "speed", ecs_id(Range) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Ranges: {"
    LINE "    size: {min: 1, max: 2}"
    LINE "    speed: {min: 3, max: 4}"
    LINE "    count: 5"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Ranges), "size.max", "7"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Ranges: {"
        LINE "    size: {min: 1, max: 7}"
        LINE "    speed: {min: 3, max: 4}"
        LINE "    count: 5"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);

    edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Ranges), "speed", "{min: 8, max: 9}"));

    result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Ranges: {"
        LINE "    size: {min: 1, max: 2}"
        LINE "    speed: {min: 8, max: 9}"
        LINE "    count: 5"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_positional(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Position: {"
    LINE "    10"
    LINE "    20"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Position), "y", "30"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {"
        LINE "    10"
        LINE "    30"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_array(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Item) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            {"name", ecs_id(ecs_string_t)},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t items = ecs_vector(world, { .type = ecs_id(Item) });

    ecs_entity_t ecs_id(Bag) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Bag" }),
        .members = {
            {"items", items}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Bag: {items: ["
    LINE "    {name: \"a\", count: 1}"
    LINE "    {name: \"b\", count: 2}"
    LINE "  ]}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Bag), "items[1].count", "3"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Bag: {items: ["
        LINE "    {name: \"a\", count: 1}"
        LINE "    {name: \"b\", count: 3}"
        LINE "  ]}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_negative(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_vec_t values;
    } Ints;

    ecs_entity_t values = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });

    ecs_entity_t ecs_id(Ints) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .members = {
            {"values", values}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Ints: {values: ["
    LINE "    1"
    LINE "    -2"
    LINE "    3"
    LINE "  ]}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    const Ints *ints = ecs_get(world, foo, Ints);
    test_assert(ints != NULL);
    test_int(3, ecs_vec_count(&ints->values));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, foo,
        ecs_id(Ints), "values[1]", "5"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Ints: {values: ["
        LINE "    1"
        LINE "    5"
        LINE "    3"
        LINE "  ]}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_operator(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a;
        int32_t b;
        int32_t c;
    } Vals;

    ECS_COMPONENT(world, Vals);

    ecs_struct(world, {
        .entity = ecs_id(Vals),
        .members = {
            {"a", ecs_id(ecs_i32_t)},
            {"b", ecs_id(ecs_i32_t)},
            {"c", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Vals: {"
    LINE "    a: 1 +"
    LINE "      2"
    LINE "    b: 3"
    LINE "      * 4"
    LINE "    c: 5"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    const Vals *v = ecs_get(world, foo, Vals);
    test_assert(v != NULL);
    test_int(3, v->a);
    test_int(12, v->b);
    test_int(5, v->c);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, foo,
        ecs_id(Vals), "b", "7"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Vals: {"
        LINE "    a: 1 +"
        LINE "      2"
        LINE "    b: 7"
        LINE "    c: 5"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Label) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"text", ecs_id(ecs_string_t)},
            {"n", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Label: {"
    LINE "    text: `a"
    LINE "    n: 1`"
    LINE "    n: 2"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Label), "n", "3"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Label: {"
        LINE "    text: `a"
        LINE "    n: 1`"
        LINE "    n: 3"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_nested(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Range) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Range" }),
        .members = {
            { "min", ecs_id(ecs_f32_t) },
            { "max", ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t ecs_id(Ranges) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ranges" }),
        .members = {
            { "size", ecs_id(Range) },
            { "count", ecs_id(ecs_i32_t) }
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Ranges: {"
    LINE "    size: {"
    LINE "      min: 1"
    LINE "      max: 2"
    LINE "    }"
    LINE "    count: 5"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Ranges), "size.min", "7"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Ranges: {"
        LINE "    size: {"
        LINE "      min: 7"
        LINE "      max: 2"
        LINE "    }"
        LINE "    count: 5"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);

    edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Ranges), "count", "6"));

    result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Ranges: {"
        LINE "    size: {"
        LINE "      min: 1"
        LINE "      max: 2"
        LINE "    }"
        LINE "    count: 6"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_comment(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a;
        int32_t b;
        int32_t c;
    } Vals;

    ECS_COMPONENT(world, Vals);

    ecs_struct(world, {
        .entity = ecs_id(Vals),
        .members = {
            {"a", ecs_id(ecs_i32_t)},
            {"b", ecs_id(ecs_i32_t)},
            {"c", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Vals: {"
    LINE "    a: 1 // first, a"
    LINE "    b: 2 /* it's b */"
    LINE "    c: 3"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Vals), "b", "5"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Vals: {"
        LINE "    a: 1 // first, a"
        LINE "    b: 5 /* it's b */"
        LINE "    c: 3"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_add(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a;
        int32_t b;
        int32_t c;
    } Vals;

    ECS_COMPONENT(world, Vals);

    ecs_struct(world, {
        .entity = ecs_id(Vals),
        .members = {
            {"a", ecs_id(ecs_i32_t)},
            {"b", ecs_id(ecs_i32_t)},
            {"c", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Vals: {"
    LINE "    a: 1"
    LINE "    b: 2 // second"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Vals), "c", "3"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Vals: {"
        LINE "    a: 1"
        LINE "    b: 2 // second"
        LINE "    c: 3"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_add_after_comment(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a;
        int32_t b;
        int32_t c;
    } Vals;

    ECS_COMPONENT(world, Vals);

    ecs_struct(world, {
        .entity = ecs_id(Vals),
        .members = {
            {"a", ecs_id(ecs_i32_t)},
            {"b", ecs_id(ecs_i32_t)},
            {"c", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Vals: {"
    LINE "    a: 1,"
    LINE "    b: 2 // second"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Vals), "c", "3"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Vals: {"
        LINE "    a: 1,"
        LINE "    b: 2, // second"
        LINE "    c: 3"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_vector_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t values = ecs_vector(world, { .type = ecs_id(ecs_f32_t) });
    ecs_entity_t points = ecs_vector(world, { .type = ecs_id(Point) });

    ecs_entity_t ecs_id(Lists) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Lists" }),
        .members = {
            {"count", ecs_id(ecs_i32_t)},
            {"values", values},
            {"points", points}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Lists: {"
    LINE "    count: 2"
    LINE "    values: [1, 2, 3]"
    LINE "    points: [{x: 0, y: 0}, {x: 1, y: 1}]"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Lists), "values[1]", "5"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Lists: {"
        LINE "    count: 2"
        LINE "    values: [1, 5, 3]"
        LINE "    points: [{x: 0, y: 0}, {x: 1, y: 1}]"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_newline_separated_vector_struct_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t values = ecs_vector(world, { .type = ecs_id(ecs_f32_t) });
    ecs_entity_t points = ecs_vector(world, { .type = ecs_id(Point) });

    ecs_entity_t ecs_id(Lists) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Lists" }),
        .members = {
            {"count", ecs_id(ecs_i32_t)},
            {"values", values},
            {"points", points}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Lists: {"
    LINE "    count: 2"
    LINE "    values: [1, 2, 3]"
    LINE "    points: [{x: 0, y: 0}, {x: 1, y: 1}]"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Lists), "points[0].y", "2"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Lists: {"
        LINE "    count: 2"
        LINE "    values: [1, 2, 3]"
        LINE "    points: [{x: 0, y: 2}, {x: 1, y: 1}]"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_source_char_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char symbol;
        int32_t n;
    } Tile;

    ECS_COMPONENT(world, Tile);

    ecs_struct(world, {
        .entity = ecs_id(Tile),
        .members = {
            {"symbol", ecs_id(ecs_char_t)},
            {"n", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Tile: {symbol: '.', n: 1}"
    LINE "}"
    LINE "bar {"
    LINE "  Tile: {symbol: '\\'', n: 2}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_entity_t bar = ecs_lookup(world, "bar");
    test_assert(bar != 0);

    ecs_script_component_source_t src;
    test_bool(true, ecs_script_component_source(script, foo, ecs_id(Tile), &src));
    test_bool(true, src.constant);

    test_bool(true, ecs_script_member_source(script, foo, ecs_id(Tile), "symbol", &src));
    test_bool(true, src.constant);

    test_bool(true, ecs_script_component_source(script, bar, ecs_id(Tile), &src));
    test_bool(true, src.constant);

    test_bool(true, ecs_script_member_source(script, bar, ecs_id(Tile), "symbol", &src));
    test_bool(true, src.constant);

    test_bool(true, ecs_script_member_source(script, bar, ecs_id(Tile), "n", &src));
    test_bool(true, src.constant);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_after_char_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char symbol;
        int32_t n;
    } Tile;

    ECS_COMPONENT(world, Tile);

    ecs_struct(world, {
        .entity = ecs_id(Tile),
        .members = {
            {"symbol", ecs_id(ecs_char_t)},
            {"n", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Tile: {symbol: ',', n: 1}"
    LINE "}"
    LINE "bar {"
    LINE "  Tile: {symbol: '}', n: 2}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Tile), "symbol", "'.'"));
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "bar"),
        ecs_id(Tile), "n", "3"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Tile: {symbol: '.', n: 1}"
        LINE "}"
        LINE "bar {"
        LINE "  Tile: {symbol: '}', n: 3}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_from_scene_changed_value_w_char_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char symbol;
        int32_t n;
    } Tile;

    ECS_COMPONENT(world, Tile);

    ecs_struct(world, {
        .entity = ecs_id(Tile),
        .members = {
            {"symbol", ecs_id(ecs_char_t)},
            {"n", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .code =
            HEAD "foo {"
            LINE "  Tile: {symbol: '$', n: 1}"
            LINE "}",
        .ir = ir_enabled
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    ecs_set(world, foo, Tile, {'$', 2});

    test_int(1, ecs_script_from_scene(world, s));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_str(sc->code,
        HEAD "foo {"
        LINE "  Tile: {symbol: \"\\$\", n: 2}"
        LINE "}");

    ecs_fini(world);
}

void Edit_rename_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "bar {"
    LINE "  // The bar"
    LINE "  Tag"
    LINE "}"
    LINE ""
    LINE "zoo {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_rename(edits, ecs_lookup(world, "bar"), "baz"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {}"
        LINE ""
        LINE "baz {"
        LINE "  // The bar"
        LINE "  Tag"
        LINE "}"
        LINE ""
        LINE "zoo {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_rename_entity_w_kind(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_init(world, &(ecs_entity_desc_t){ .name = "Tag" });

    const char *expr =
    HEAD "parent {"
    LINE "  Tag bar {}"
    LINE "  Tag bars {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_rename(
        edits, ecs_lookup(world, "parent.bar"), "baz"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "parent {"
        LINE "  Tag baz {}"
        LINE "  Tag bars {}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_rename_instance(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "prefab Base {}"
    LINE "bar : Base {}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_rename(edits, ecs_lookup(world, "bar"), "baz"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "prefab Base {}"
        LINE "baz : Base {}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_member_empty_path_on_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    const char *expr =
    HEAD "foo {"
    LINE "  Position"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_member(edits, ecs_lookup(world, "foo"),
        ecs_id(Position), "", "{y: 2}"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "foo {"
        LINE "  Position: {y: 2}"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_lookup_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a_x = ecs_entity(world, { .name = "a.X" });
    ecs_entity_t b_x = ecs_entity(world, { .name = "b.X" });
    test_assert(a_x != 0);

    const char *expr =
    HEAD "using a"
    LINE "using b"
    LINE "player {"
    LINE "  view {"
    LINE "    gtao {}"
    LINE "  }"
    LINE "  camera {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t view = ecs_lookup(world, "player.view");
    ecs_entity_t gtao = ecs_lookup(world, "player.view.gtao");
    ecs_entity_t camera = ecs_lookup(world, "player.camera");
    test_assert(view != 0);
    test_assert(gtao != 0);
    test_assert(camera != 0);

    test_uint(ecs_script_lookup(script, view, "gtao"), gtao);
    test_uint(ecs_script_lookup(script, view, "camera"), camera);
    test_uint(ecs_script_lookup(script, view, "player.camera"), camera);
    test_uint(ecs_script_lookup(script, 0, "gtao"), 0);
    test_uint(ecs_script_lookup(script, 0, "X"), b_x);
    test_uint(ecs_script_lookup(script, view, "f32"), ecs_id(ecs_f32_t));

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_id_str_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a_x = ecs_entity(world, { .name = "a.X" });
    ecs_entity_t deep = ecs_entity(world, { .name = "a.inner.Deep" });
    ecs_entity_t b_x = ecs_entity(world, { .name = "b.X" });

    const char *expr =
    HEAD "using a"
    LINE "using b"
    LINE "player {"
    LINE "  view {"
    LINE "    gtao {}"
    LINE "  }"
    LINE "  camera {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_entity_t player = ecs_lookup(world, "player");
    ecs_entity_t view = ecs_lookup(world, "player.view");
    ecs_entity_t gtao = ecs_lookup(world, "player.view.gtao");
    ecs_entity_t camera = ecs_lookup(world, "player.camera");

    char *str = ecs_script_id_str(script, view, gtao);
    test_str(str, "gtao");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, camera);
    test_str(str, "camera");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, view);
    test_str(str, "view");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, player);
    test_str(str, "player");
    ecs_os_free(str);

    str = ecs_script_id_str(script, 0, gtao);
    test_str(str, "player.view.gtao");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, b_x);
    test_str(str, "X");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, a_x);
    test_str(str, "a.X");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, deep);
    test_str(str, "inner.Deep");
    ecs_os_free(str);

    str = ecs_script_id_str(script, view, ecs_pair(EcsChildOf, camera));
    test_str(str, "(ChildOf, camera)");
    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_set_names_component_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t health = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "player.Health" }),
        .members = {
            { "value", ecs_id(ecs_f32_t) }
        }
    });

    const char *expr =
    HEAD "player {"
    LINE "  view {"
    LINE "    gtao {}"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, "test", expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(0, ecs_script_eval(script, &ir_desc, NULL));

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    test_int(0, ecs_script_edits_set_expr(edits,
        ecs_lookup(world, "player.view"), health, "{value: 10}"));

    char *result = ecs_script_edits_apply(edits);
    test_str(result,
        HEAD "player {"
        LINE "  view {"
        LINE "    gtao {}"
        LINE "    Health: {value: 10}"
        LINE "  }"
        LINE "}");

    ecs_os_free(result);
    ecs_script_edits_free(edits);
    ecs_script_free(script);
    ecs_fini(world);
}

void Edit_add_child_to_prefab_not_owned_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_add_id(world, p, EcsPrefab);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled,
        .code = "prefab p { cld {} }\n"
                "prefab q : p { child {} }\n"
    });
    ecs_log_set_level(-1);
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error != NULL);
    test_assert(ecs_is_alive(world, p));
    test_assert(ecs_lookup(world, "p.cld") == 0);
    test_assert(ecs_lookup(world, "q") == 0);

    ecs_fini(world);
}

void Edit_set_parent_to_prefab_not_owned_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_add_id(world, p, EcsPrefab);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .ir = ir_enabled,
        .code = "x { Parent: {p} }\n"
                "prefab q : p {}\n"
    });
    ecs_log_set_level(-1);
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error != NULL);
    test_assert(ecs_is_alive(world, p));
    test_assert(ecs_lookup(world, "x") == 0);
    test_assert(ecs_lookup(world, "q") == 0);

    ecs_fini(world);
}
