#include <script.h>
#include "../../../src/addons/script/script.h"

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};
static int eval_prefab_warn_count = 0;

static void eval_prefab_warn_callback(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)file;
    (void)line;

    if (level == -2 && strstr(msg, "Prefab")) {
        eval_prefab_warn_count ++;
    }
}

static int eval_overwrite_warn_count = 0;

static void eval_overwrite_warn_callback(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)file;
    (void)line;

    if (level == -2 && strstr(msg, "overwrit")) {
        eval_overwrite_warn_count ++;
    }
}

void Eval_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

void Eval_null(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, NULL, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_empty(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_space(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, " ", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_space_newline(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, " \n \n", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_two_empty_newlines(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\n\n", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_three_empty_newlines(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\n\n\n", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_newline_trailing_space(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\n ", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_newline_trailing_spaces(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\n   ", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_multiple_trailing_newlines(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\n\n\n", &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_str(ecs_get_name(world, foo), "Foo");
    test_int(ecs_get_type(world, foo)->count, 1);

    ecs_fini(world);
}

void Eval_space_crlf(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, " \r\n \r\n", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_two_empty_crlfs(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\r\n\r\n", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_three_empty_crlfs(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\r\n\r\n\r\n", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_crlf_trailing_space(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\r\n ", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_crlf_trailing_spaces(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "\r\n   ", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_multiple_trailing_crlfs(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\r\n\r\n\r\n", &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_str(ecs_get_name(world, foo), "Foo");
    test_int(ecs_get_type(world, foo)->count, 1);

    ecs_fini(world);
}

void Eval_entity(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}", &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_str(ecs_get_name(world, foo), "Foo");
    test_int(ecs_get_type(world, foo)->count, 1);

    ecs_fini(world);
}

void Eval_entity_newline(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\n", &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_str(ecs_get_name(world, foo), "Foo");
    test_int(ecs_get_type(world, foo)->count, 1);

    ecs_fini(world);
}

void Eval_entity_crlf(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\r\n", &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_str(ecs_get_name(world, foo), "Foo");
    test_int(ecs_get_type(world, foo)->count, 1);

    ecs_fini(world);
}

void Eval_entity_w_core_name(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "World{}", &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup_child(world, 0, "World");
    test_assert(foo != 0);
    test_assert(foo != EcsWorld);
    test_str(ecs_get_name(world, foo), "World");
    test_int(ecs_get_type(world, foo)->count, 1);

    ecs_fini(world);
}

void Eval_2_entities(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\nBar{}\n", &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "Foo");
    test_assert(e != 0);
    test_str(ecs_get_name(world, e), "Foo");

    ecs_fini(world);
}

void Eval_2_entities_crlf(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\r\nBar{}\r\n", &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "Foo");
    test_assert(e != 0);
    test_str(ecs_get_name(world, e), "Foo");

    ecs_fini(world);
}

void Eval_line_comment(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "// Foo{}\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_fini(world);
}

void Eval_line_comment_before_stmt(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "// Hello\nFoo {}\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_line_comment_after_stmt(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\n// Hello\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_line_comment_between_stmt(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\n// Hello\nBar{}\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_fini(world);
}

void Eval_multiple_line_comment(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "// Hello\n// World\nFoo{}", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup_child(world, 0, "World") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_multiple_line_comment_w_newlines(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "// Hello\n\n// World\n\nFoo{}", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup_child(world, 0, "World") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_line_comment_after_stmt_same_line(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{} // Hello\nBar{}\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_fini(world);
}

void Eval_line_comment_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent // Some Comment()"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Some Comment()"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Some Comment()"
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_multiple_before_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Comment A"
    LINE "// Comment B"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_whitespace_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Some Comment()"
    LINE "   "
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_newline_scope_open_crlf(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        "Parent\r\n"
        "// Some Comment()\r\n"
        "\r\n"
        "{\r\n"
        " Child{}\r\n"
        "}\r\n"
        "Foo{}\r\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_before_multi_line_comment_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Some line comment"
    LINE "/* Some multi line comment */"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_3_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Some Comment()"
    LINE ""
    LINE ""
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_mixed_comment_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Comment A"
    LINE ""
    LINE "/* Comment B */"
    LINE ""
    LINE "// Comment C"
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_multi_line_comment_after_newline_before_mixed_comment_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "/* Comment A */"
    LINE "// Comment B"
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_multi_line_comment_after_newline_before_mixed_comment_newline_scope_open_crlf(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        "Parent\r\n"
        "/* Comment A */\r\n"
        "// Comment B\r\n"
        "\r\n"
        "{\r\n"
        " Child{}\r\n"
        "}\r\n"
        "Foo{}\r\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_mixed_line_endings_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        "Parent\n"
        "// Comment A\r\n"
        "\r\n"
        "/* Comment B */\n"
        "\n"
        "{\r\n"
        " Child{}\n"
        "}\r\n"
        "Foo{}\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_line_comment_after_newline_before_multiple_multi_line_comments_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "// Comment A"
    LINE "/* Comment B */"
    LINE ""
    LINE "/* Comment C */"
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_multi_line_comment(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "/* Foo{} */", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_fini(world);
}

void Eval_multi_line_comment_before_stmt(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "/* Hello */\nFoo {}", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_multi_line_comment_after_stmt(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\n/* Hello */", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_multi_line_comment_between_stmt(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{}\n /* Hello */ Bar{}\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_fini(world);
}

void Eval_multiple_multi_line_comment(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "/* Hello *//* World*/ Foo{}", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup_child(world, 0, "World") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_multiple_multi_line_comment_w_newlines(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "/* Hello */\n/* World */ Foo{}", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup_child(world, 0, "World") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_multi_line_comment_after_stmt_same_line(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "Foo{} /* Hello */\nBar{}\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_fini(world);
}

void Eval_multi_line_comment_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent /* Some Comment() */"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_multi_line_comment_after_newline_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "/* Some Comment() */"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_multi_line_comment_multiple_lines(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "/* Some{}"
    LINE " * Multi Line{}"
    LINE " * Comment{}"
    LINE " */"
    LINE ""
    LINE "Bar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Multi") == 0);
    test_assert(ecs_lookup(world, "Line") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_fini(world);
}

void Eval_hierarchy_1_child(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent {"
    LINE " Child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_hierarchy_2_children(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent {"
    LINE " ChildA{}"
    LINE " ChildB{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "ChildA") == 0);
    test_assert(ecs_lookup(world, "ChildB") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child_a = ecs_lookup(world, "Parent.ChildA");
    ecs_entity_t child_b = ecs_lookup(world, "Parent.ChildB");

    test_assert(parent != 0);
    test_assert(child_a != 0);
    test_assert(child_b != 0);

    test_assert(ecs_has_pair(world, child_a, EcsChildOf, parent));
    test_assert(ecs_has_pair(world, child_b, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_hierarchy_1_child_same_line(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent { Child{} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_entity_after_hierarchy(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent {"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(foo != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, foo, EcsChildOf, EcsWildcard));

    ecs_fini(world);
}

void Eval_newline_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_newline_w_whitespace_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "  {"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_2_newline_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_2_newline_w_whitespace_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE "  "
    LINE " {"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_3_newline_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE ""
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_3_newline_w_comment_before_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent"
    LINE ""
    LINE "// Some Comment()"
    LINE ""
    LINE "{"
    LINE " Child{}"
    LINE "}"
    LINE "Foo{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);
    test_assert(ecs_lookup(world, "Some") == 0);
    test_assert(ecs_lookup(world, "Comment") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    ecs_fini(world);
}

void Eval_hierarchy_2_levels(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent {"
    LINE " Child {"
    LINE "  GrandChild {}"
    LINE " }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);
    test_assert(ecs_lookup(world, "GrandChild") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t grandchild = ecs_lookup(world, "Parent.Child.GrandChild");

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(grandchild != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(ecs_has_pair(world, grandchild, EcsChildOf, child));

    ecs_fini(world);
}

void Eval_hierarchy_2_levels_2_subtrees(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Parent {"
    LINE " ChildA {"
    LINE "  GrandChild {}"
    LINE " }"
    LINE " ChildB {"
    LINE "  GrandChild {}"
    LINE " }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "ChildA") == 0);
    test_assert(ecs_lookup(world, "ChildB") == 0);
    test_assert(ecs_lookup(world, "GrandChild") == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child_a = ecs_lookup(world, "Parent.ChildA");
    ecs_entity_t child_b = ecs_lookup(world, "Parent.ChildB");
    ecs_entity_t grandchild_a = ecs_lookup(world, "Parent.ChildA.GrandChild");
    ecs_entity_t grandchild_b = ecs_lookup(world, "Parent.ChildB.GrandChild");

    test_assert(parent != 0);
    test_assert(child_a != 0);
    test_assert(child_b != 0);
    test_assert(child_a != child_b);
    test_assert(grandchild_a != 0);
    test_assert(grandchild_b != 0);
    test_assert(grandchild_a != grandchild_b);

    test_assert(ecs_has_pair(world, child_a, EcsChildOf, parent));
    test_assert(ecs_has_pair(world, child_b, EcsChildOf, parent));
    test_assert(ecs_has_pair(world, grandchild_a, EcsChildOf, child_a));
    test_assert(ecs_has_pair(world, grandchild_b, EcsChildOf, child_b));

    ecs_fini(world);
}

void Eval_create_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Root);

    ecs_set_scope(world, Root);

    const char *expr =
    HEAD "Parent { Child{} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_get_scope(world) == Root);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_set_scope(world, 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");

    test_assert(parent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_assert(!ecs_has_pair(world, parent, EcsChildOf, Root));

    ecs_fini(world);
}

void Eval_hierarchy_w_pred_subj(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "Foo Bar {"
    LINE " Child{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Child") == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Bar.Child");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);

    test_assert(ecs_has_id(world, bar, foo));
    test_assert(ecs_has_pair(world, child, EcsChildOf, bar));

    ecs_fini(world);
}

void Eval_hierarchy_custom_relation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(Foo, Bar) {"
    LINE " Child{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Child");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);

    test_assert(!ecs_has_id(world, bar, foo));
    test_assert(!ecs_has_id(world, foo, bar));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, foo));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, bar));
    test_assert(ecs_has_pair(world, child, foo, bar));

    ecs_fini(world);
}

void Eval_hierarchy_custom_relation_2_levels(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(Foo, Bar) {"
    LINE "  (Rel, ObjA) {"
    LINE "    Child{}"
    LINE "    ChildA{}"
    LINE "  }"
    LINE "  (Rel, ObjB) {"
    LINE "    Child{}"
    LINE "    ChildB{}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t obj_a = ecs_lookup(world, "ObjA");
    ecs_entity_t obj_b = ecs_lookup(world, "ObjB");
    ecs_entity_t child = ecs_lookup(world, "Child");
    ecs_entity_t child_a = ecs_lookup(world, "ChildA");
    ecs_entity_t child_b = ecs_lookup(world, "ChildB");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(rel != 0);
    test_assert(obj_a != 0);
    test_assert(obj_b != 0);
    test_assert(child != 0);
    test_assert(child_a != 0);
    test_assert(child_b != 0);

    test_assert(!ecs_has_id(world, bar, foo));
    test_assert(!ecs_has_id(world, foo, bar));

    test_assert(!ecs_has_id(world, rel, obj_a));
    test_assert(!ecs_has_id(world, obj_a, rel));

    test_assert(!ecs_has_id(world, rel, obj_b));
    test_assert(!ecs_has_id(world, obj_b, rel));

    test_assert(!ecs_has_pair(world, child, EcsChildOf, foo));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, bar));

    test_assert(ecs_has_pair(world, child, rel, obj_a));
    test_assert(ecs_has_pair(world, child, rel, obj_b));

    test_assert(ecs_has_pair(world, child_a, rel, obj_a));
    test_assert(ecs_has_pair(world, child_b, rel, obj_b));

    ecs_fini(world);
}

void Eval_entity_after_hierarchy_custom_relation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(Foo, Bar) {"
    LINE " Child{}"
    LINE "}"
    LINE "Hello{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Child");
    ecs_entity_t hello = ecs_lookup(world, "Hello");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);
    test_assert(hello != 0);

    test_assert(!ecs_has_id(world, bar, foo));
    test_assert(!ecs_has_id(world, foo, bar));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, foo));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, bar));
    test_assert(ecs_has_pair(world, child, foo, bar));
    test_assert(!ecs_has_pair(world, hello, foo, bar));

    ecs_fini(world);
}

void Eval_entity_after_hierarchy_custom_relation_2_levels(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(Foo, Bar) {"
    LINE "  (Rel, ObjA) {"
    LINE "    Child{}"
    LINE "    ChildA{}"
    LINE "  }"
    LINE "  TestA {}"
    LINE "  (Rel, ObjB) {"
    LINE "    Child{}"
    LINE "    ChildB{}"
    LINE "  }"
    LINE "}"
    LINE "TestB{}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t obj_a = ecs_lookup(world, "ObjA");
    ecs_entity_t obj_b = ecs_lookup(world, "ObjB");
    ecs_entity_t child = ecs_lookup(world, "Child");
    ecs_entity_t child_a = ecs_lookup(world, "ChildA");
    ecs_entity_t child_b = ecs_lookup(world, "ChildB");

    ecs_entity_t test_a = ecs_lookup(world, "TestA");
    ecs_entity_t test_b = ecs_lookup(world, "TestB");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(rel != 0);
    test_assert(obj_a != 0);
    test_assert(obj_b != 0);
    test_assert(child != 0);
    test_assert(child_a != 0);
    test_assert(child_b != 0);

    test_assert(test_a != 0);
    test_assert(test_b != 0);

    test_assert(!ecs_has_id(world, bar, foo));
    test_assert(!ecs_has_id(world, foo, bar));

    test_assert(!ecs_has_id(world, rel, obj_a));
    test_assert(!ecs_has_id(world, obj_a, rel));

    test_assert(!ecs_has_id(world, rel, obj_b));
    test_assert(!ecs_has_id(world, obj_b, rel));

    test_assert(!ecs_has_pair(world, child, EcsChildOf, foo));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, bar));

    test_assert(ecs_has_pair(world, child, rel, obj_a));
    test_assert(ecs_has_pair(world, child, rel, obj_b));

    test_assert(ecs_has_pair(world, child_a, rel, obj_a));
    test_assert(ecs_has_pair(world, child_b, rel, obj_b));

    test_assert(ecs_has_pair(world, test_a, foo, bar));
    test_assert(!ecs_has_pair(world, test_a, rel, EcsWildcard));

    test_assert(!ecs_has_pair(world, test_b, foo, bar));
    test_assert(!ecs_has_pair(world, test_b, rel, EcsWildcard));

    ecs_fini(world);
}

void Eval_hierarchy_custom_relation_apply_to_object(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(Rel, ObjA) {"
    LINE " (Rel, ObjB) {"
    LINE "   ObjC{}"
    LINE " }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t obj_a = ecs_lookup(world, "ObjA");
    ecs_entity_t obj_b = ecs_lookup(world, "ObjB");
    ecs_entity_t obj_c = ecs_lookup(world, "ObjC");

    test_assert(rel != 0);
    test_assert(obj_a != 0);
    test_assert(obj_b != 0);
    test_assert(obj_c != 0);

    test_assert(ecs_has_pair(world, obj_b, rel, obj_a));
    test_assert(ecs_has_pair(world, obj_c, rel, obj_b));
    test_assert(!ecs_has_pair(world, obj_c, rel, obj_a));

    ecs_fini(world);
}

void Eval_hierarchy_custom_relation_apply_to_object_2_levels(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(Rel, ObjA) {"
    LINE " (Rel, ObjB) {"
    LINE "   (Rel, ObjC) {"
    LINE "     ObjD{}"
    LINE "   }"
    LINE " }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t obj_a = ecs_lookup(world, "ObjA");
    ecs_entity_t obj_b = ecs_lookup(world, "ObjB");
    ecs_entity_t obj_c = ecs_lookup(world, "ObjC");
    ecs_entity_t obj_d = ecs_lookup(world, "ObjD");

    test_assert(rel != 0);
    test_assert(obj_a != 0);
    test_assert(obj_b != 0);
    test_assert(obj_c != 0);
    test_assert(obj_d != 0);

    test_assert(ecs_has_pair(world, obj_b, rel, obj_a));
    test_assert(ecs_has_pair(world, obj_c, rel, obj_b));
    test_assert(!ecs_has_pair(world, obj_c, rel, obj_a));
    test_assert(ecs_has_pair(world, obj_d, rel, obj_c));
    test_assert(!ecs_has_pair(world, obj_d, rel, obj_b));
    test_assert(!ecs_has_pair(world, obj_d, rel, obj_a));

    ecs_fini(world);
}

void Eval_with_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "with Tag {"
    LINE "  Foo{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t tag = ecs_lookup(world, "Tag");

    test_assert(foo != 0);
    test_assert(tag != 0);

    test_assert(ecs_has_id(world, foo, tag));

    ecs_fini(world);
}

void Eval_with_many_tags(void) {
    ecs_world_t *world = ecs_init();

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendlit(&buf, "with Tag0");
    ecs_entity(world, { .name = "Tag0" });
    for (int i = 1; i < 300; i ++) {
        char name[16];
        ecs_os_snprintf(name, 16, "Tag%d", i);
        ecs_entity(world, { .name = name });
        ecs_strbuf_append(&buf, ", %s", name);
    }
    ecs_strbuf_appendlit(&buf, " {\n  e {}\n}\n");
    char *expr = ecs_strbuf_get(&buf);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_os_free(expr);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t tag0 = ecs_lookup(world, "Tag0");
    ecs_entity_t tag299 = ecs_lookup(world, "Tag299");
    test_assert(tag0 != 0);
    test_assert(tag299 != 0);
    test_assert(ecs_has_id(world, e, tag0));
    test_assert(ecs_has_id(world, e, tag299));
    test_int(ecs_get_type(world, e)->count, 301);

    ecs_fini(world);
}

void Eval_with_tag_2_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "with Tag {"
    LINE "  Foo{}"
    LINE "  Bar{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t tag = ecs_lookup(world, "Tag");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(tag != 0);

    test_assert(ecs_has_id(world, foo, tag));
    test_assert(ecs_has_id(world, bar, tag));

    ecs_fini(world);
}

void Eval_with_tag_same_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "with Tag { Foo{} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t tag = ecs_lookup(world, "Tag");

    test_assert(foo != 0);
    test_assert(tag != 0);

    test_assert(ecs_has_id(world, foo, tag));

    ecs_fini(world);
}

void Eval_with_tag_2_levels(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    const char *expr =
    HEAD "with TagA {"
    LINE " with TagB {"
    LINE "  Foo {}"
    LINE " }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t tag_a = ecs_lookup(world, "TagA");
    ecs_entity_t tag_b = ecs_lookup(world, "TagB");

    test_assert(foo != 0);
    test_assert(tag_a != 0);
    test_assert(tag_b != 0);

    test_assert(ecs_has_id(world, foo, tag_a));
    test_assert(ecs_has_id(world, foo, tag_b));

    ecs_fini(world);
}

void Eval_with_tag_2_levels_2_subtrees(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    const char *expr =
    HEAD "with TagA {"
    LINE " with TagB {"
    LINE "  Foo {}"
    LINE "  BarA {}"
    LINE " }"
    LINE " with TagC {"
    LINE "  Foo {}"
    LINE "  BarB {}"
    LINE " }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t tag_a = ecs_lookup(world, "TagA");
    ecs_entity_t tag_b = ecs_lookup(world, "TagB");
    ecs_entity_t tag_c = ecs_lookup(world, "TagC");
    ecs_entity_t bar_a = ecs_lookup(world, "BarA");
    ecs_entity_t bar_b = ecs_lookup(world, "BarB");

    test_assert(foo != 0);
    test_assert(tag_a != 0);
    test_assert(tag_b != 0);
    test_assert(bar_a != 0);
    test_assert(bar_b != 0);

    test_assert(ecs_has_id(world, foo, tag_a));
    test_assert(ecs_has_id(world, foo, tag_b));
    test_assert(ecs_has_id(world, foo, tag_c));

    test_assert(ecs_has_id(world, bar_a, tag_a));
    test_assert(ecs_has_id(world, bar_b, tag_a));

    test_assert(ecs_has_id(world, bar_a, tag_b));
    test_assert(ecs_has_id(world, bar_b, tag_c));

    test_assert(!ecs_has_id(world, bar_b, tag_b));
    test_assert(!ecs_has_id(world, bar_a, tag_c));

    ecs_fini(world);
}

void Eval_with_n_tags(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    const char *expr =
    HEAD "with TagA, TagB {"
    LINE " Foo {}"
    LINE " Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t tag_a = ecs_lookup(world, "TagA");
    ecs_entity_t tag_b = ecs_lookup(world, "TagB");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(tag_a != 0);
    test_assert(tag_b != 0);

    test_assert(ecs_has_id(world, foo, tag_a));
    test_assert(ecs_has_id(world, foo, tag_b));

    test_assert(ecs_has_id(world, bar, tag_a));
    test_assert(ecs_has_id(world, bar, tag_b));

    ecs_fini(world);
}

void Eval_with_n_tags_2_levels(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);
    ECS_TAG(world, TagD);
    ECS_TAG(world, TagE);
    ECS_TAG(world, TagF);
    ECS_TAG(world, TagG);
    ECS_TAG(world, TagH);

    const char *expr =
    HEAD "with TagA, TagB {"
    LINE " with TagC, TagD, TagE {"
    LINE "  Foo {}"
    LINE " }"
    LINE " HelloA {}"
    LINE " with TagF, TagG, TagH {"
    LINE "  Bar {}"
    LINE " }"
    LINE " HelloB {}"
    LINE "}"
    LINE "HelloC {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tag_a = ecs_lookup(world, "TagA");
    ecs_entity_t tag_b = ecs_lookup(world, "TagB");
    ecs_entity_t tag_c = ecs_lookup(world, "TagC");
    ecs_entity_t tag_d = ecs_lookup(world, "TagD");
    ecs_entity_t tag_e = ecs_lookup(world, "TagE");
    ecs_entity_t tag_f = ecs_lookup(world, "TagF");
    ecs_entity_t tag_g = ecs_lookup(world, "TagG");
    ecs_entity_t tag_h = ecs_lookup(world, "TagH");

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    ecs_entity_t hello_a = ecs_lookup(world, "HelloA");
    ecs_entity_t hello_b = ecs_lookup(world, "HelloB");
    ecs_entity_t hello_c = ecs_lookup(world, "HelloC");

    test_assert(tag_a != 0);
    test_assert(tag_b != 0);
    test_assert(tag_a != 0);
    test_assert(tag_b != 0);
    test_assert(tag_a != 0);
    test_assert(tag_b != 0);
    test_assert(tag_b != 0);
    test_assert(tag_b != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(hello_a != 0);
    test_assert(hello_b != 0);
    test_assert(hello_c != 0);

    test_assert(ecs_has_id(world, foo, tag_a));
    test_assert(ecs_has_id(world, foo, tag_b));
    test_assert(ecs_has_id(world, foo, tag_c));
    test_assert(ecs_has_id(world, foo, tag_d));
    test_assert(ecs_has_id(world, foo, tag_e));
    test_assert(!ecs_has_id(world, foo, tag_f));
    test_assert(!ecs_has_id(world, foo, tag_g));
    test_assert(!ecs_has_id(world, foo, tag_h));

    test_assert(ecs_has_id(world, bar, tag_a));
    test_assert(ecs_has_id(world, bar, tag_b));
    test_assert(!ecs_has_id(world, bar, tag_c));
    test_assert(!ecs_has_id(world, bar, tag_d));
    test_assert(!ecs_has_id(world, bar, tag_e));
    test_assert(ecs_has_id(world, bar, tag_f));
    test_assert(ecs_has_id(world, bar, tag_g));
    test_assert(ecs_has_id(world, bar, tag_h));

    test_assert(ecs_has_id(world, hello_a, tag_a));
    test_assert(ecs_has_id(world, hello_a, tag_b));
    test_assert(!ecs_has_id(world, hello_a, tag_c));
    test_assert(!ecs_has_id(world, hello_a, tag_d));
    test_assert(!ecs_has_id(world, hello_a, tag_e));
    test_assert(!ecs_has_id(world, hello_a, tag_f));
    test_assert(!ecs_has_id(world, hello_a, tag_g));
    test_assert(!ecs_has_id(world, hello_a, tag_h));

    test_assert(ecs_has_id(world, hello_b, tag_a));
    test_assert(ecs_has_id(world, hello_b, tag_b));
    test_assert(!ecs_has_id(world, hello_b, tag_c));
    test_assert(!ecs_has_id(world, hello_b, tag_d));
    test_assert(!ecs_has_id(world, hello_b, tag_e));
    test_assert(!ecs_has_id(world, hello_b, tag_f));
    test_assert(!ecs_has_id(world, hello_b, tag_g));
    test_assert(!ecs_has_id(world, hello_b, tag_h));

    test_assert(!ecs_has_id(world, hello_c, tag_a));
    test_assert(!ecs_has_id(world, hello_c, tag_b));
    test_assert(!ecs_has_id(world, hello_c, tag_c));
    test_assert(!ecs_has_id(world, hello_c, tag_d));
    test_assert(!ecs_has_id(world, hello_c, tag_e));
    test_assert(!ecs_has_id(world, hello_c, tag_f));
    test_assert(!ecs_has_id(world, hello_c, tag_g));
    test_assert(!ecs_has_id(world, hello_c, tag_h));

    ecs_fini(world);
}

void Eval_with_after_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, E2);
    ECS_TAG(world, E3);

    const char *expr =
    HEAD "E1 { }"
    LINE "with E2 {"
    LINE "  E3 _ { }"
    LINE "  E4 { }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e1 = ecs_lookup(world, "E1");
    ecs_entity_t e2 = ecs_lookup(world, "E2");
    ecs_entity_t e3 = ecs_lookup(world, "E3");
    ecs_entity_t e4 = ecs_lookup(world, "E4");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(e4 != 0);

    test_assert(!ecs_has_pair(world, e2, EcsChildOf, e1));
    test_assert(!ecs_has_pair(world, e3, EcsChildOf, e1));
    test_assert(!ecs_has_pair(world, e4, EcsChildOf, e1));

    test_assert(!ecs_has_id(world, e3, e2));
    test_assert(ecs_has_id(world, e4, e2));

    ecs_fini(world);
}

void Eval_with_after_with(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, E1);
    ECS_TAG(world, E2);
    ECS_TAG(world, E3);

    const char *expr =
    HEAD "with E1 { }"
    LINE "with E2 {"
    LINE "  E3 _ { }"
    LINE "  E4 { }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e1 = ecs_lookup(world, "E1");
    ecs_entity_t e2 = ecs_lookup(world, "E2");
    ecs_entity_t e3 = ecs_lookup(world, "E3");
    ecs_entity_t e4 = ecs_lookup(world, "E4");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(e4 != 0);

    test_assert(!ecs_has_id(world, e2, e1));
    test_assert(!ecs_has_id(world, e3, e1));
    test_assert(!ecs_has_id(world, e4, e1));

    test_assert(!ecs_has_id(world, e3, e2));
    test_assert(ecs_has_id(world, e4, e2));

    ecs_fini(world);
}

void Eval_scope_inside_with_inside_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Planet);
    
    const char *expr =
    HEAD "Sun {"
    LINE "  with Planet {"
    LINE "    Earth {"
    LINE "      Moon {}"
    LINE "    }"
    LINE "    Mars {}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t sun = ecs_lookup(world, "Sun");
    ecs_entity_t planet = ecs_lookup(world, "Planet");
    ecs_entity_t earth = ecs_lookup(world, "Sun.Earth");
    ecs_entity_t moon = ecs_lookup(world, "Sun.Earth.Moon");
    ecs_entity_t mars = ecs_lookup(world, "Sun.Mars");

    test_assert(sun != 0);
    test_assert(planet != 0);
    test_assert(earth != 0);
    test_assert(moon != 0);
    test_assert(mars != 0);

    test_assert(ecs_has_id(world, earth, planet));
    test_assert(ecs_has_id(world, moon, planet));
    test_assert(ecs_has_id(world, mars, planet));

    test_assert(ecs_has_pair(world, earth, EcsChildOf, sun));
    test_assert(ecs_has_pair(world, moon, EcsChildOf, earth));
    test_assert(ecs_has_pair(world, mars, EcsChildOf, sun));

    test_assert(!ecs_has_id(world, earth, sun));
    test_assert(!ecs_has_id(world, moon, earth));
    test_assert(!ecs_has_id(world, mars, sun));

    test_assert(!ecs_has_pair(world, planet, EcsChildOf, sun));

    ecs_fini(world);
}

void Eval_with_tag_core_name(void) {
    ecs_world_t *world = ecs_init();
    
    const char *expr =
    HEAD "with World {"
    LINE "  Hello {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "Hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsWorld));

    ecs_fini(world);
}

void Eval_with_inside_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Continent);
    
    const char *expr =
    HEAD "Earth {"
    LINE "  with Continent {"
    LINE "    Europe {}"
    LINE "  }"
    LINE "  Europe {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t earth = ecs_lookup(world, "Earth");
    ecs_entity_t continent = ecs_lookup(world, "Continent");
    ecs_entity_t europe = ecs_lookup(world, "Earth.Europe");

    test_assert(earth != 0);
    test_assert(continent != 0);
    test_assert(europe != 0);

    test_assert( ecs_has_pair(world, europe, EcsChildOf, earth));
    test_assert( !ecs_has_pair(world, continent, EcsChildOf, earth));
    test_assert( !ecs_has_id(world, europe, earth));
    test_assert( !ecs_has_id(world, continent, earth));

    ecs_fini(world);
}

void Eval_pair_w_target_from_with(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Likes {}"
    LINE "Person {}"
    LINE ""
    LINE "with Person {"
    LINE "  bob {}"
    LINE "}"
    LINE ""
    LINE "alice {"
    LINE "  (Likes, bob)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t likes = ecs_lookup(world, "Likes");
    ecs_entity_t person = ecs_lookup(world, "Person");
    ecs_entity_t bob = ecs_lookup(world, "bob");
    ecs_entity_t alice = ecs_lookup(world, "alice");

    test_assert(likes != 0);
    test_assert(person != 0);
    test_assert(bob != 0);
    test_assert(alice != 0);

    test_assert(ecs_has_id(world, bob, person));
    test_assert(ecs_has_pair(world, alice, likes, bob));

    ecs_fini(world);
}

void Eval_pair_w_target_from_with_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Likes {}"
    LINE "Person {}"
    LINE ""
    LINE "parent {"
    LINE "  with Person {"
    LINE "    bob {}"
    LINE "  }"
    LINE ""
    LINE "  alice {"
    LINE "    (Likes, bob)"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t likes = ecs_lookup(world, "Likes");
    ecs_entity_t person = ecs_lookup(world, "Person");
    ecs_entity_t bob = ecs_lookup(world, "parent.bob");
    ecs_entity_t alice = ecs_lookup(world, "parent.alice");

    test_assert(likes != 0);
    test_assert(person != 0);
    test_assert(bob != 0);
    test_assert(alice != 0);

    test_assert(ecs_has_id(world, bob, person));
    test_assert(ecs_has_pair(world, alice, likes, bob));

    ecs_fini(world);
}

void Eval_inherit(void) {    
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);
    
    const char *expr =
    HEAD "Foo : Bar";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_inherit_newline(void) {    
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);
    
    const char *expr =
    HEAD "Foo : Bar\n";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_inherit_w_colon(void) {    
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);
    
    const char *expr =
    HEAD "Foo : Bar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    test_assert(ecs_has_pair(world, foo, EcsIsA, bar));

    ecs_fini(world);
}

void Eval_inherit_w_colon_w_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);
    
    const char *expr =
    HEAD "Foo : Bar { Child{} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Foo.Child");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);

    test_assert(ecs_has_pair(world, foo, EcsIsA, bar));
    test_assert(ecs_has_pair(world, child, EcsChildOf, foo));

    ecs_fini(world);
}

void Eval_inherit_w_colon_prefab_warns(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_prefab_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_prefab_warn_count = 0;

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo : Prefab {}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(eval_prefab_warn_count, 1);

    ecs_script_free(script);
    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_assign_component_w_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo { Position: {10, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);

    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_assign_tag_in_assign_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);
    
    const char *expr =
    HEAD "Foo {"
    LINE "  Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_has_id(world, foo, bar));

    ecs_fini(world);
}

void Eval_assign_tag_in_assign_scope_same_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);
    
    const char *expr =
    HEAD "Foo { Bar }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_has_id(world, foo, bar));

    ecs_fini(world);
}

void Eval_assign_tag_in_assign_scope_core_name(void) {
    ecs_world_t *world = ecs_init();
    
    const char *expr =
    HEAD "Hello {"
    LINE "  World"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "Hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsWorld));

    ecs_fini(world);
}

void Eval_assign_component_value_in_assign_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);

    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_assign_2_component_values_in_assign_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(Velocity) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Velocity"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE " Position: {10, 20}"
    LINE " Velocity:{1, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    test_assert(ecs_has(world, foo, Velocity));

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    {
    const Velocity *ptr = ecs_get(world, foo, Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1);
    test_int(ptr->y, 2);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position {"
    LINE "  x { member: {f32} }"
    LINE "  y { member: {f32} }"
    LINE "}"
    LINE ""
    LINE "Foo {"
    LINE "  Position: {10, 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(ecs_id(Position) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_w_2_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position {"
    LINE "  x { member: {f32} }"
    LINE "  y { member: {f32} }"
    LINE "}"
    LINE ""
    LINE "Foo {"
    LINE "  Position: {x: 10, y: 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(ecs_id(Position) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_w_3_members(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        float x;
        float y;
        float z;
    } Position3D;

    const char *expr =
    HEAD "struct Position {"
    LINE "  x { member: {f32} }"
    LINE "  y { member: {f32} }"
    LINE "  z { member: {f32} }"
    LINE "}"
    LINE ""
    LINE "Foo {"
    LINE "  Position: {x: 10, y: 20, z: 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Position3D) = ecs_lookup(world, "Position");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(ecs_id(Position3D) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position3D));

    {
    const Position3D *ptr = ecs_get(world, foo, Position3D);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    test_int(ptr->z, 30);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_w_enum(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    typedef struct {
        Color value;
    } SomeType;

    const char *expr =
    HEAD "enum Color {"
    LINE "  flecs.core.constant Red"
    LINE "  flecs.core.constant Green"
    LINE "  flecs.core.constant Blue"
    LINE "}"
    LINE ""
    LINE "struct SomeType {"
    LINE "  value { member: {Color} }"
    LINE "}"
    LINE ""
    LINE "Foo {"
    LINE "  SomeType: {value: Blue}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(SomeType) = ecs_lookup(world, "SomeType");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(ecs_id(SomeType) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, SomeType));

    {
    const SomeType *ptr = ecs_get(world, foo, SomeType);
    test_assert(ptr != NULL);
    test_int(ptr->value, Blue);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_w_enum_using_meta(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    typedef struct {
        Color value;
    } SomeType;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "enum Color {"
    LINE "  constant Red"
    LINE "  constant Green"
    LINE "  constant Blue"
    LINE "}"
    LINE
    LINE "struct SomeType {"
    LINE "  value { member: {Color} }"
    LINE "}"
    LINE
    LINE "Foo { SomeType: {value: Blue} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(SomeType) = ecs_lookup(world, "SomeType");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    /* Make sure no meta entities were created in the root */
    test_assert(ecs_lookup(world, "Enum") == 0);
    test_assert(ecs_lookup(world, "Struct") == 0);
    test_assert(ecs_lookup(world, "Constant") == 0);
    test_assert(ecs_lookup(world, "Red") == 0);
    test_assert(ecs_lookup(world, "Green") == 0);
    test_assert(ecs_lookup(world, "Blue") == 0);

    test_assert(ecs_id(SomeType) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, SomeType));

    {
    const SomeType *ptr = ecs_get(world, foo, SomeType);
    test_assert(ptr != NULL);
    test_int(ptr->value, Blue);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_w_enum_primitive_using_meta(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Color {"
    LINE "  constant Red"
    LINE "  constant Green"
    LINE "  constant Blue"
    LINE "}"
    LINE ""
    LINE "Foo { Color: {Blue} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Color) = ecs_lookup(world, "Color");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    /* Make sure no meta entities were created in the root */
    test_assert(ecs_lookup(world, "Enum") == 0);
    test_assert(ecs_lookup(world, "Struct") == 0);
    test_assert(ecs_lookup(world, "Constant") == 0);
    test_assert(ecs_lookup(world, "Red") == 0);
    test_assert(ecs_lookup(world, "Green") == 0);
    test_assert(ecs_lookup(world, "Blue") == 0);

    test_assert(ecs_id(Color) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Color));

    {
    const Color *ptr = ecs_get(world, foo, Color);
    test_assert(ptr != NULL);
    test_int(*ptr, Blue);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_w_enum_primitive_and_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    const char *expr =
    HEAD "using flecs.meta"
    LINE 
    LINE "struct Position {"
    LINE "  x { member: {f32} }"
    LINE "  y { member: {f32} }"
    LINE "}"
    LINE 
    LINE "enum Color {"
    LINE "  constant Red"
    LINE "  constant Green"
    LINE "  constant Blue"
    LINE "}"
    LINE 
    LINE "Foo {"
    LINE "  Position: {x: 10, y: 20}"
    LINE "  Color: {Green}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");
    ecs_entity_t ecs_id(Color) = ecs_lookup(world, "Color");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    /* Make sure no meta entities were created in the root */
    test_assert(ecs_lookup(world, "Enum") == 0);
    test_assert(ecs_lookup(world, "Struct") == 0);
    test_assert(ecs_lookup(world, "Constant") == 0);
    test_assert(ecs_lookup(world, "Red") == 0);
    test_assert(ecs_lookup(world, "Green") == 0);
    test_assert(ecs_lookup(world, "Blue") == 0);

    test_assert(ecs_id(Position) != 0);
    test_assert(ecs_id(Color) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    test_assert(ecs_has(world, foo, Color));

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    {
    const Color *ptr = ecs_get(world, foo, Color);
    test_assert(ptr != NULL);
    test_int(*ptr, Green);
    }

    ecs_fini(world);
}

void Eval_type_and_assign_in_plecs_nested_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        struct {
            float x;
            float y;
        } start;

        struct {
            float x;
            float y;
        } stop;
    } Line;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Line {"
    LINE "  member start {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "  member stop {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "}"
    LINE
    LINE "l { Line: {start: {x: 10, y: 20}, stop: {x: 30, y: 40}} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Line) = ecs_lookup(world, "Line");
    ecs_entity_t l = ecs_lookup(world, "l");

    test_assert(ecs_id(Line) != 0);
    test_assert(l != 0);

    test_assert( ecs_has(world, ecs_id(Line), EcsComponent));
    test_assert( ecs_has(world, ecs_id(Line), EcsStruct));
    test_assert( ecs_has(world, l, Line));

    const Line *ptr = ecs_get(world, l, Line);
    test_assert(ptr != NULL);
    test_int(ptr->start.x, 10);
    test_int(ptr->start.y, 20);
    test_int(ptr->stop.x, 30);
    test_int(ptr->stop.y, 40);
    
    
    ecs_fini(world);
}

void Eval_dot_assign_nested_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        struct {
            float x;
            float y;
        } start;

        struct {
            float x;
            float y;
        } stop;
    } Line;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Line {"
    LINE "  member start {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "  member stop {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "}"
    LINE
    LINE "l { Line: {start.x: 10, start.y: 20, stop.x: 30, stop.y: 40} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Line) = ecs_lookup(world, "Line");
    ecs_entity_t l = ecs_lookup(world, "l");

    test_assert(ecs_id(Line) != 0);
    test_assert(l != 0);

    test_assert( ecs_has(world, ecs_id(Line), EcsComponent));
    test_assert( ecs_has(world, ecs_id(Line), EcsStruct));
    test_assert( ecs_has(world, l, Line));

    const Line *ptr = ecs_get(world, l, Line);
    test_assert(ptr != NULL);
    test_int(ptr->start.x, 10);
    test_int(ptr->start.y, 20);
    test_int(ptr->stop.x, 30);
    test_int(ptr->stop.y, 40);
    
    ecs_fini(world);
}

void Eval_dot_assign_binary_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        struct {
            float x;
            float y;
        } start;

        struct {
            float x;
            float y;
        } stop;
    } Line;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Line {"
    LINE "  member start {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "  member stop {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "}"
    LINE
    LINE "l { Line: {start.x: 2 + 8, start.y: 5 + 15, stop.x: 10 + 20, stop.y: 15 + 25} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Line) = ecs_lookup(world, "Line");
    ecs_entity_t l = ecs_lookup(world, "l");

    test_assert(ecs_id(Line) != 0);
    test_assert(l != 0);

    test_assert( ecs_has(world, ecs_id(Line), EcsComponent));
    test_assert( ecs_has(world, ecs_id(Line), EcsStruct));
    test_assert( ecs_has(world, l, Line));

    const Line *ptr = ecs_get(world, l, Line);
    test_assert(ptr != NULL);
    test_int(ptr->start.x, 10);
    test_int(ptr->start.y, 20);
    test_int(ptr->stop.x, 30);
    test_int(ptr->stop.y, 40);
    
    
    ecs_fini(world);
}

void Eval_open_scope_no_parent(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "Foo {"
    LINE "  Bar {}"
    LINE "}"
    LINE "{"
    LINE "  Zoo { Tag }"
    LINE "}"
    LINE "Hello {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Foo.Bar");
    ecs_entity_t zoo = ecs_lookup(world, "Zoo");
    ecs_entity_t hello = ecs_lookup(world, "Hello");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(zoo == 0);
    test_assert(hello != 0);

    ecs_iter_t it = ecs_each(world, Tag);
    zoo = ecs_iter_first(&it);
    test_assert(zoo != 0);
    test_str("Zoo", ecs_get_name(world, zoo));

    test_assert(ecs_has_pair(world, bar, EcsChildOf, foo));
    test_assert(ecs_has_pair(world, zoo, EcsChildOf, EcsWildcard));
    test_assert(!ecs_has_pair(world, hello, EcsChildOf, EcsWildcard));

    ecs_fini(world);
}

void Eval_create_subject_in_root_scope_w_resolvable_id(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Tag {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t tag = ecs_lookup_child(world, 0, "Tag");
    test_assert(tag != 0);
    test_assert(tag != EcsPairIsTag);

    ecs_fini(world);
}

void Eval_create_subject_in_scope_w_resolvable_id(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {"
    LINE "  Tag {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t tag = ecs_lookup(world, "Foo.Tag");
    test_assert(tag != 0);
    test_assert(tag != EcsPairIsTag);

    test_assert(ecs_has_pair(world, tag, EcsChildOf, foo));

    ecs_fini(world);
}

void Eval_create_subject_in_scope_w_resolvable_id_using(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Hello);

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar", .parent = foo });

    const char *expr =
    HEAD "using Foo"
    LINE
    LINE "Hello Bar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t root_bar = ecs_lookup(world, "Bar");
    ecs_entity_t hello = ecs_lookup(world, "Hello");

    test_assert(root_bar != 0);
    test_assert(root_bar != bar);
    test_assert(hello != 0);

    test_assert(ecs_has_pair(world, bar, EcsChildOf, foo));

    test_assert(ecs_has_id(world, root_bar, hello));
    test_assert(!ecs_has_id(world, bar, hello));

    ecs_fini(world);
}

void Eval_using_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar", .parent = foo });

    const char *expr =
    HEAD "using Foo"
    LINE "Bar Hello {}"
    LINE "Foo.Bar World {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t not_bar = ecs_lookup(world, "Bar");
    ecs_entity_t hello = ecs_lookup(world, "Hello");
    ecs_entity_t _world = ecs_lookup_child(world, 0, "World");

    test_assert(hello != 0);
    test_assert(_world != 0);
    test_assert(not_bar == 0);

    test_assert(_world != EcsWorld); /* sanity check, verified by other tests */

    test_assert(ecs_has_pair(world, bar, EcsChildOf, foo));
    test_assert(ecs_has_id(world, hello, bar));
    test_assert(ecs_has_id(world, _world, bar));

    ecs_fini(world);
}

void Eval_using_tab_after_keyword(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t bar = ecs_entity(world, {
        .parent = ecs_entity(world, {
            .name = "Foo"
        }),
        .name = "Bar"
    });

    const char *expr =
    HEAD "using\tFoo"
    LINE
    LINE "e {"
    LINE "  Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Eval_using_nested_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar", .parent = foo });
    ecs_entity_t zoo = ecs_entity(world, { .name = "Zoo", .parent = bar });

    const char *expr =
    HEAD "using Foo.Bar"
    LINE "Zoo Hello {}"
    LINE "Foo.Bar.Zoo World {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t not_bar = ecs_lookup(world, "Bar");
    ecs_entity_t not_zoo = ecs_lookup(world, "Zoo");
    ecs_entity_t hello = ecs_lookup(world, "Hello");
    ecs_entity_t _world = ecs_lookup_child(world, 0, "World");

    test_assert(hello != 0);
    test_assert(_world != 0);
    test_assert(not_bar == 0);
    test_assert(not_zoo == 0);

    test_assert(_world != EcsWorld); /* sanity check, verified by other tests */

    test_assert(ecs_has_id(world, hello, zoo));
    test_assert(ecs_has_id(world, _world, zoo));

    ecs_fini(world);
}

void Eval_using_nested_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar", .parent = foo });
    ecs_entity(world, { .name = "Zoo", .parent = bar });

    ecs_log_set_level(-4);

    const char *expr =
    HEAD "{"
    LINE "  using Foo.Bar"
    LINE "  Zoo Hello {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "Hello") == 0);

    ecs_fini(world);
}

void Eval_using_with_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE ""
    LINE "Scope {"
    LINE ""
    LINE "Foo {}"
    LINE ""
    LINE "struct Bar {"
    LINE "  x { member: {f32} }"
    LINE "}"
    LINE ""
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t scope = ecs_lookup(world, "Scope");
    ecs_entity_t foo = ecs_lookup(world, "Scope.Foo");
    ecs_entity_t bar = ecs_lookup(world, "Scope.Bar");
    ecs_entity_t x = ecs_lookup(world, "Scope.Bar.x");

    test_assert(ecs_lookup(world, "Foo") == 0);
    test_assert(ecs_lookup(world, "Bar") == 0);
    test_assert(ecs_lookup(world, "x") == 0);
    test_assert(ecs_lookup(world, "Struct") == 0);
    test_assert(ecs_lookup(world, "Member") == 0);

    test_assert(scope != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(x != 0);

    test_assert(ecs_has_pair(world, foo, EcsChildOf, scope));
    test_assert(ecs_has_pair(world, bar, EcsChildOf, scope));
    test_assert(ecs_has_pair(world, x, EcsChildOf, bar));

    ecs_fini(world);
}

void Eval_using_w_entity_ref_in_value_2_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position {"
    LINE "  x { member: {f32} }" // member type is looked up in flecs.meta
    LINE "  y { member: {f32} }"
    LINE "}"
    LINE ""
    LINE "Foo { Position: {x: 10, y: 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(ecs_id(Position) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_using_w_entity_ref_in_value_3_members(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        float x;
        float y;
        float z;
    } Position3D;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position {"
    LINE "  x { member: {f32} }" // member type is looked up in flecs.meta
    LINE "  y { member: {f32} }"
    LINE "  z { member: {f32} }"
    LINE "}"
    LINE
    LINE "Foo { Position: {x: 10, y: 20, z: 30} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t ecs_id(Position3D) = ecs_lookup(world, "Position");
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(ecs_id(Position3D) != 0);
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position3D));

    {
    const Position3D *ptr = ecs_get(world, foo, Position3D);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    test_int(ptr->z, 30);
    }

    ecs_fini(world);
}

void Eval_script_w_only_using(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL, "using flecs", &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_2_using_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t hello = ecs_entity(world, { .name = "Hello", .parent = foo });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t _world = ecs_entity(world, {
        .name = "TheWorld", .parent = bar });

    const char *expr =
    HEAD "using Foo"
    LINE "using Bar"
    LINE
    LINE "Hello E1 {}"
    LINE "TheWorld E2 {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e1 = ecs_lookup(world, "E1");
    ecs_entity_t e2 = ecs_lookup(world, "E2");

    test_assert(e1 != 0);
    test_assert(e2 != 0);

    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "TheWorld") == 0);

    test_assert(ecs_has_pair(world, hello, EcsChildOf, foo));
    test_assert(ecs_has_pair(world, _world, EcsChildOf, bar));
    test_assert(ecs_has_id(world, e1, hello));
    test_assert(ecs_has_id(world, e2, _world));

    ecs_fini(world);
}

void Eval_2_using_in_different_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity(world, { .name = "Hello", .parent = foo });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity(world, { .name = "TheWorld", .parent = bar });

    ecs_log_set_level(-4);

    const char *expr =
    LINE "E1 {"
    LINE "  using Foo"
    LINE
    LINE "  Hello Child {}"
    LINE "}"
    LINE
    LINE "E2 {"
    LINE "  using Bar"
    LINE
    LINE "  TheWorld Child {}"
    LINE "}"
    LINE;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "E1") == 0);
    test_assert(ecs_lookup(world, "E2") == 0);

    ecs_fini(world);
}

void Eval_scope_after_assign(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position Foo(10, 20) {"
    LINE "  Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Foo.Bar");

    test_assert(ecs_has_pair(world, bar, EcsChildOf, foo));

    {
        const Position *p = ecs_get(world, foo, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Eval_assign_after_inherit(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo : Position {}"
    LINE "Bar { Position: {10, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    test_assert( ecs_has_pair(world, foo, EcsIsA, ecs_id(Position)));
    test_assert( !ecs_has(world, foo, Position));

    test_assert( !ecs_has_pair(world, bar, EcsIsA, ecs_id(Position)));
    test_assert( ecs_has(world, bar, Position));

    const Position *ptr = ecs_get(world, bar, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_multiple_tags_single_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Hello);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Foo { Hello; Bar }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t hello = ecs_lookup(world, "Hello");
    test_assert(hello != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    test_assert( ecs_has_id(world, foo, hello));
    test_assert( ecs_has_id(world, foo, bar));

    ecs_fini(world);
}

void Eval_multiple_pairs_single_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Hello);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Foo { (Rel, Hello); (Rel, Bar) }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    test_assert(rel != 0);

    ecs_entity_t hello = ecs_lookup(world, "Hello");
    test_assert(hello != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    test_assert( ecs_has_pair(world, foo, rel, hello));
    test_assert( ecs_has_pair(world, foo, rel, bar));

    ecs_fini(world);
}

void Eval_multiple_assignments_single_line(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(Velocity) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Velocity"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo { Position: {10, 20}; Velocity: {1, 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    {
    const Velocity *ptr = ecs_get(world, foo, Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1);
    test_int(ptr->y, 2);
    }

    ecs_fini(world);
}

void Eval_var_single_line_no_newline(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: i32 = 10"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_var_single_line_composite_type_no_newline(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: Position = {10, 20}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_multiple_vars_single_line(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(Velocity) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Velocity"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const pos: Position = {10, 20}"
    LINE "const vel: Velocity = {1, 2}"
    LINE "Foo { Position: pos; Velocity: vel }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    {
    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    }

    {
    const Velocity *ptr = ecs_get(world, foo, Velocity);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1);
    test_int(ptr->y, 2);
    }

    ecs_fini(world);
}

void Eval_2_stmts_in_scope_w_no_parent(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "{"
    LINE "Bar { Tag }"
    LINE "Foo { Tag }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(foo == 0);
    test_assert(bar == 0);

    ecs_iter_t it = ecs_each(world, Tag);
    ecs_entity_t p = ecs_iter_first(&it);
    test_assert(p != 0);
    p = ecs_get_target(world, p, EcsChildOf, 0);

    foo = ecs_lookup_from(world, p, "Foo");
    bar = ecs_lookup_from(world, p, "Bar");
    test_assert(foo != 0);
    test_assert(bar != 0);

    test_assert( !ecs_has_id(world, foo, bar));
    test_assert( ecs_has_id(world, foo, Tag));
    test_assert( ecs_has_pair(world, foo, EcsChildOf, p));

    test_assert( !ecs_has_id(world, bar, foo));
    test_assert( ecs_has_id(world, bar, Tag));
    test_assert( ecs_has_pair(world, bar, EcsChildOf, p));

    ecs_fini(world);
}

void Eval_empty_scope_after_using(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "using flecs.meta"
    LINE "{"
    LINE "  Foo { Tag }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert( foo == 0);

    ecs_iter_t it = ecs_each(world, Tag);
    foo = ecs_iter_first(&it);

    test_assert( ecs_has_pair(world, foo, EcsChildOf, EcsWildcard));

    ecs_fini(world);
}

void Eval_assign_tag_to_parent(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Foo {"
    LINE "  Bar"
    LINE "  Child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Foo.Child");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);

    test_assert( ecs_has_id(world, foo, bar));
    test_assert( !ecs_has_id(world, child, bar));
    test_assert( !ecs_has_pair(world, bar, EcsChildOf, foo));
    test_assert( ecs_has_pair(world, child, EcsChildOf, foo));

    ecs_fini(world);
}

void Eval_assign_component_to_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  Position: {10, 20}"
    LINE "  Child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t child = ecs_lookup(world, "Foo.Child");

    test_assert(foo != 0);
    test_assert(child != 0);

    test_assert( ecs_has(world, foo, Position));
    test_assert( !ecs_has(world, child, Position));
    test_assert( !ecs_has_pair(world, ecs_id(Position), EcsChildOf, foo));
    test_assert( ecs_has_pair(world, child, EcsChildOf, foo));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_assign_to_parent_pair_w_new_entities_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Obj);

    const char *expr =
    HEAD "Foo {"
    LINE "  (Rel, Obj)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t obj = ecs_lookup(world, "Obj");

    test_assert(foo != 0);
    test_assert(rel != 0);
    test_assert(obj != 0);

    test_assert( ecs_has_pair(world, foo, rel, obj));
    test_assert( !ecs_has_pair(world, rel, EcsChildOf, EcsWildcard));
    test_assert( !ecs_has_pair(world, obj, EcsChildOf, EcsWildcard));

    ecs_fini(world);
}

void Eval_assign_to_parent_pair_w_existing_entities_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Rel {}"
    LINE "Obj {}"
    LINE "Foo {"
    LINE "  (Rel, Obj)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t obj = ecs_lookup(world, "Obj");

    test_assert(foo != 0);
    test_assert(rel != 0);
    test_assert(obj != 0);

    test_assert( ecs_has_pair(world, foo, rel, obj));
    test_assert( !ecs_has_pair(world, rel, EcsChildOf, EcsWildcard));
    test_assert( !ecs_has_pair(world, obj, EcsChildOf, EcsWildcard));

    ecs_fini(world);
}

void Eval_struct_type_w_default_child_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE "Foo { Position: {x: 10, y: 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");
    ecs_entity_t x = ecs_lookup(world, "Position.x");
    ecs_entity_t y = ecs_lookup(world, "Position.y");

    test_assert(foo != 0);
    test_assert(ecs_id(Position) != 0);
    test_assert(x != 0);
    test_assert(y != 0);

    test_assert( ecs_has(world, ecs_id(Position), EcsStruct));
    test_assert( ecs_has(world, x, EcsMember));
    test_assert( ecs_has(world, y, EcsMember));
    test_assert( !ecs_has_pair(world, x, EcsIsA, ecs_id(ecs_f32_t)));
    test_assert( !ecs_has_pair(world, y, EcsIsA, ecs_id(ecs_f32_t)));

    test_assert( ecs_has(world, foo, Position));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_struct_type_w_default_child_component_nested_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        struct {
            float x;
            float y;
        } start;

        struct {
            float x;
            float y;
        } stop;
    } Line;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Line {"
    LINE "  member start {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "  member stop {"
    LINE "    x { member: {f32} }"
    LINE "    y { member: {f32} }"
    LINE "  }"
    LINE "}"
    LINE
    LINE "Foo { Line: {start: {10, 20}, stop: {30, 40}} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ecs_id(Line) = ecs_lookup(world, "Line");

    test_assert(foo != 0);
    test_assert(ecs_id(Line) != 0);

    test_assert( ecs_has(world, foo, Line));

    const Line *ptr = ecs_get(world, foo, Line);
    test_assert(ptr != NULL);
    test_int(ptr->start.x, 10);
    test_int(ptr->start.y, 20);
    test_int(ptr->stop.x, 30);
    test_int(ptr->stop.y, 40);

    ecs_fini(world);
}

void Eval_enum_type_w_default_child_component(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "enum Color(Red, Green, Blue)"
    LINE
    LINE "Foo { Color: {Green} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ecs_id(Color) = ecs_lookup(world, "Color");

    test_assert(foo != 0);
    test_assert(ecs_id(Color) != 0);

    test_assert( ecs_has(world, foo, Color));

    const Color *ptr = ecs_get(world, foo, Color);
    test_assert(ptr != NULL);
    test_int(*ptr, Green);

    ecs_fini(world);
}

void Eval_enum_type_w_underlying_type(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "enum Color(Red, Green, Blue, {underlying_type: u32})"
    LINE
    LINE "Foo { Color: {Green} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ecs_id(Color) = ecs_lookup(world, "Color");
    ecs_entity_t green = ecs_lookup_child(world, ecs_id(Color), "Green");
    test_assert(green != 0);
    test_assert(ecs_has_pair(world, green, EcsConstant, ecs_id(ecs_u32_t)));

    test_assert(foo != 0);
    test_assert(ecs_id(Color) != 0);

    test_assert( ecs_has(world, foo, Color));

    const Color *ptr = ecs_get(world, foo, Color);
    test_assert(ptr != NULL);
    test_int(*ptr, Green);

    ecs_fini(world);
}

void Eval_scope_w_1_subj_and_2_pairs(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Parent {"
    LINE " Foo { (RelA, Bar) }"
    LINE " Foo { (RelB, Bar) }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t rel_a = ecs_lookup(world, "RelA");
    ecs_entity_t rel_b = ecs_lookup(world, "RelB");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t foo = ecs_lookup(world, "Parent.Foo");

    test_assert(parent != 0);
    test_assert(rel_a != 0);
    test_assert(rel_b != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);

    test_assert( ecs_has_pair(world, foo, rel_a, bar));
    test_assert( ecs_has_pair(world, foo, rel_b, bar));

    ecs_fini(world);
}

void Eval_inherit_from_multiple(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Inst : Foo, Bar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t inst = ecs_lookup(world, "Inst");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(inst != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);

    test_assert(ecs_has_pair(world, inst, EcsIsA, foo));
    test_assert(ecs_has_pair(world, inst, EcsIsA, bar));

    ecs_fini(world);
}

void Eval_assign_pair_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Foo { (Position, Bar): {x: 10, y: 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, foo, ecs_id(Position), bar));

    const Position *ptr = ecs_get_pair(world, foo, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_assign_pair_component_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  (Position, Foo): {x: 10, y: 20}"
    LINE "  (Position, Bar): {x: 20, y: 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, parent, ecs_id(Position), foo));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get_pair(world, parent, Position, foo);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 30);

    ecs_fini(world);
}

void Eval_assign_pair_component_in_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Foo { (Position, Bar): {x: 10, y: 20} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, foo, ecs_id(Position), bar));

    const Position *ptr = ecs_get_pair(world, foo, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_assign_pair_component_in_script_update(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Foo { (Position, Bar): {x: 10, y: 20} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    test_assert(ecs_script_update(world, s, 0, expr) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, foo, ecs_id(Position), bar));

    const Position *ptr = ecs_get_pair(world, foo, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_assign_pair_component_w_newline(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  (Position, Foo): {\nx: 10,\n y: 20\n}"
    LINE "  (Position, Bar): {\nx: 20,\n y: 30\n}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, parent, ecs_id(Position), foo));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get_pair(world, parent, Position, foo);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 30);

    ecs_fini(world);
}

void Eval_assign_pair_component_w_newline_and_spaces(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  (Position, Foo): {\nx: 10,  \n y: 20\n  }"
    LINE "  (Position, Bar): {  \nx: 20,\n y: 30  \n}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, parent, ecs_id(Position), foo));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get_pair(world, parent, Position, foo);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 30);

    ecs_fini(world);
}

void Eval_assign_pair_component_w_empty(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  (Position, Foo): {}"
    LINE "  (Position, Bar): {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, parent, ecs_id(Position), foo));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get_pair(world, parent, Position, foo);
    test_assert(ptr != NULL);
    test_int(ptr->x, 0);
    test_int(ptr->y, 0);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 0);
    test_int(ptr->y, 0);

    ecs_fini(world);
}

void Eval_assign_pair_component_w_newline_empty(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  (Position, Foo): {\n}"
    LINE "  (Position, Bar): {\n}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, parent, ecs_id(Position), foo));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get_pair(world, parent, Position, foo);
    test_assert(ptr != NULL);
    test_int(ptr->x, 0);
    test_int(ptr->y, 0);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 0);
    test_int(ptr->y, 0);

    ecs_fini(world);
}

void Eval_assign_pair_component_w_newline_and_spaces_empty(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  (Position, Foo): { \n}"
    LINE "  (Position, Bar): {\n }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has_pair(world, parent, ecs_id(Position), foo));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get_pair(world, parent, Position, foo);
    test_assert(ptr != NULL);
    test_int(ptr->x, 0);
    test_int(ptr->y, 0);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 0);
    test_int(ptr->y, 0);

    ecs_fini(world);
}

void Eval_assign_pair_component_after_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  Position: {10, 20}"
    LINE "  (Position, Bar): {x: 20, y: 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has(world, parent, Position));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    const Position *
    ptr = ecs_get(world, parent, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ptr = ecs_get_pair(world, parent, Position, bar);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 30);

    ecs_fini(world);
}

void Eval_assign_pair_component_after_int_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  i32: {10}"
    LINE "  (Position, Bar): {x: 20, y: 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has(world, parent, ecs_i32_t));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    {
        const int32_t *ptr = ecs_get(world, parent, ecs_i32_t);
        test_assert(ptr != NULL);
        test_int(*ptr, 10);
    }

    {
        const Position *ptr = ecs_get_pair(world, parent, Position, bar);
        test_assert(ptr != NULL);
        test_int(ptr->x, 20);
        test_int(ptr->y, 30);
    }

    ecs_fini(world);
}

void Eval_assign_pair_component_after_entity_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE
    LINE "Parent {"
    LINE "  entity: {flecs.core}"
    LINE "  (Position, Bar): {x: 20, y: 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");

    test_assert(parent != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(ecs_id(Position) != 0);

    test_assert( ecs_has(world, parent, ecs_entity_t));
    test_assert( ecs_has_pair(world, parent, ecs_id(Position), bar));

    {
        const ecs_entity_t *ptr = ecs_get(world, parent, ecs_entity_t);
        test_assert(ptr != NULL);
        test_int(*ptr, EcsFlecsCore);
    }

    {
        const Position *ptr = ecs_get_pair(world, parent, Position, bar);
        test_assert(ptr != NULL);
        test_int(ptr->x, 20);
        test_int(ptr->y, 30);
    }

    ecs_fini(world);
}

void Eval_set_entity_names(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, foo);

    const char *expr =
    HEAD "foo self {}"
    LINE "foo parent {}"
    LINE "foo cascade {}"
    LINE "foo down {}"
    LINE "foo up {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t self = ecs_lookup(world, "self");
    ecs_entity_t down = ecs_lookup(world, "down");
    ecs_entity_t up = ecs_lookup(world, "up");
    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t cascade = ecs_lookup(world, "cascade");

    test_assert(foo != 0);
    test_assert(self != 0);
    test_assert(down != 0);
    test_assert(up != 0);
    test_assert(parent != 0);
    test_assert(cascade != 0);

    test_assert( ecs_has_id(world, self, foo));
    test_assert( ecs_has_id(world, down, foo));
    test_assert( ecs_has_id(world, up, foo));
    test_assert( ecs_has_id(world, parent, foo));
    test_assert( ecs_has_id(world, cascade, foo));

    ecs_fini(world);
}

void Eval_oneof(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Color {"
    LINE "  flecs.core.constant Red"
    LINE "  flecs.core.constant Green"
    LINE "  flecs.core.constant Blue"
    LINE "}"
    LINE "e { (Color, Green) }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t color = ecs_lookup(world, "Color");
    ecs_entity_t green = ecs_lookup(world, "Color.Green");
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(color != 0);
    test_assert(green != 0);
    test_assert(e != 0);
    test_assert(ecs_lookup(world, "Green") == 0);

    test_assert( ecs_has_id(world, color, EcsOneOf));
    test_assert( ecs_has_id(world, green, EcsConstant));
    test_assert( ecs_has_id(world, e, ecs_pair(color, green)));

    ecs_fini(world);
}

void Eval_brief_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@brief A description"
    LINE "Foo {}"
    LINE "Bar {}"
    LINE ""
    LINE "@brief Another description"
    LINE "Baz {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_brief(world, foo), "A description");
    test_str(ecs_doc_get_brief(world, bar), NULL);
    test_str(ecs_doc_get_brief(world, baz), "Another description");

    ecs_fini(world);
}

void Eval_name_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@name A name"
    LINE "Foo {}"
    LINE "Bar {}"
    LINE ""
    LINE "@name Another name"
    LINE "Baz {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_name(world, foo), "A name");
    test_str(ecs_doc_get_name(world, bar), "Bar");
    test_str(ecs_doc_get_name(world, baz), "Another name");

    ecs_fini(world);
}

void Eval_name_annotation_crlf(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        "@name A name\r\n"
        "Foo {}\r\n"
        "Bar {}\r\n"
        "\r\n"
        "@name Another name\r\n"
        "Baz {}\r\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_name(world, foo), "A name");
    test_str(ecs_doc_get_name(world, bar), "Bar");
    test_str(ecs_doc_get_name(world, baz), "Another name");

    ecs_fini(world);
}

void Eval_link_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@link A link"
    LINE "Foo {}"
    LINE "Bar {}"
    LINE ""
    LINE "@link Another link"
    LINE "Baz {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_link(world, foo), "A link");
    test_str(ecs_doc_get_link(world, bar), NULL);
    test_str(ecs_doc_get_link(world, baz), "Another link");

    ecs_fini(world);
}

void Eval_link_annotation_w_url(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@link https://www.flecs.dev/flecs/md_docs_2FlecsScript.html; see docs"
    LINE "Foo {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    test_str(ecs_doc_get_link(world, foo),
        "https://www.flecs.dev/flecs/md_docs_2FlecsScript.html; see docs");

    ecs_fini(world);
}

void Eval_color_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@color #554433"
    LINE "Foo {}"
    LINE "Bar {}"
    LINE ""
    LINE "@color rgb(10, 20, 30, 1.0)"
    LINE "Baz {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_color(world, foo), "#554433");
    test_str(ecs_doc_get_color(world, bar), NULL);
    test_str(ecs_doc_get_color(world, baz), "rgb(10, 20, 30, 1.0)");

    ecs_fini(world);
}

void Eval_uuid_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@uuid e02cf821-96cf-4a1c-bcfd-94fd0a1343bc"
    LINE "Foo {}"
    LINE "Bar {}"
    LINE ""
    LINE "@uuid 11111111-2222-3333-4444-555555555555"
    LINE "Baz {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_uuid(world, foo), "e02cf821-96cf-4a1c-bcfd-94fd0a1343bc");
    test_str(ecs_doc_get_uuid(world, bar), NULL);
    test_str(ecs_doc_get_uuid(world, baz), "11111111-2222-3333-4444-555555555555");

    ecs_fini(world);
}

void Eval_multiple_annotations(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@brief A description"
    LINE "@name A name"
    LINE "@link A link"
    LINE "@color #554433"
    LINE "@uuid e02cf821-96cf-4a1c-bcfd-94fd0a1343bc"
    LINE "Foo {}"
    LINE "Bar {}"
    LINE ""
    LINE "@brief Another description"
    LINE "@name Another name"
    LINE "Baz {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t baz = ecs_lookup(world, "Baz");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(baz != 0);

    test_str(ecs_doc_get_brief(world, foo), "A description");
    test_str(ecs_doc_get_name(world, foo), "A name");
    test_str(ecs_doc_get_link(world, foo), "A link");
    test_str(ecs_doc_get_color(world, foo), "#554433");
    test_str(ecs_doc_get_uuid(world, foo), "e02cf821-96cf-4a1c-bcfd-94fd0a1343bc");
    test_str(ecs_doc_get_brief(world, bar), NULL);
    test_str(ecs_doc_get_brief(world, baz), "Another description");
    test_str(ecs_doc_get_name(world, baz), "Another name");

    ecs_fini(world);
}

void Eval_annotation_w_trailing_space(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@brief   A description  "
    LINE "Foo {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    test_str(ecs_doc_get_brief(world, foo), "A description");

    ecs_fini(world);
}

typedef struct String {
    char *value;
} String;

void Eval_multiline_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "String"}),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "Foo { String: {value: `start"
    LINE "Hello World"
    LINE "Foo Bar"
    LINE "Special characters }\\{\"\"'',"
    LINE "`}}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, String));

    const String *ptr = ecs_get(world, foo, String);
    test_assert(ptr != NULL);
    test_assert(ptr->value != NULL);
    test_str(ptr->value,
        "start\n"
        "Hello World\n"
        "Foo Bar\n"
        "Special characters }{\"\"'',\n"
    );

    ecs_fini(world);
}

void Eval_annotate_declaration(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "@brief A brief description"
    LINE "Foo Bar";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    test_assert(ecs_has_id(world, bar, foo));

    test_assert(ecs_doc_get_brief(world, foo) == NULL);
    test_assert(ecs_doc_get_brief(world, bar) != NULL);
    test_str(ecs_doc_get_brief(world, bar), "A brief description");

    ecs_fini(world);
}

void Eval_declaration_w_underscore_name(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "Foo _Bar";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "_Bar");
    test_assert(bar != 0);

    test_assert(!ecs_has_id(world, foo, bar));
    test_assert(ecs_has_id(world, bar, foo));

    ecs_fini(world);
}

void Eval_anonymous_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "_ { Foo }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_iter_t it = ecs_each_id(world, foo );
    test_assert(ecs_each_next(&it));
    test_int(it.count, 1);
    ecs_entity_t e = it.entities[0];
    test_assert(e != 0);
    test_str(ecs_get_name(world, e), NULL);
    test_assert(!ecs_each_next(&it));

    ecs_fini(world);
}

void Eval_anonymous_entity_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "Parent {"
    LINE "  _ { Foo }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t parent = ecs_lookup(world, "Parent");
    test_assert(parent != 0);

    ecs_iter_t it = ecs_each_id(world, foo );
    test_assert(ecs_each_next(&it));
    test_int(it.count, 1);
    ecs_entity_t e = it.entities[0];
    test_assert(e != 0);
    test_str(ecs_get_name(world, e), NULL);
    test_assert(ecs_has_pair(world, e, EcsChildOf, parent));
    test_assert(!ecs_each_next(&it));

    ecs_fini(world);
}

void Eval_anonymous_declaration(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "Foo _";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_iter_t it = ecs_each_id(world, foo );
    test_assert(ecs_each_next(&it));
    test_int(it.count, 1);
    ecs_entity_t e = it.entities[0];
    test_assert(e != 0);
    test_str(ecs_get_name(world, e), NULL);
    test_assert(!ecs_each_next(&it));

    ecs_fini(world);
}

void Eval_const_var_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_x = 10"
    LINE "const var_y = 20"
    LINE ""
    LINE "e { Position: {var_x, var_y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_const_var_float(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_x = 10.5"
    LINE "const var_y = 20.5"
    LINE ""
    LINE "e { Position: {var_x, var_y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_flt(p->x, 10.5);
    test_flt(p->y, 20.5);

    ecs_fini(world);
}

void Eval_const_var_bool(void) {
    ecs_world_t *world = ecs_init();

    typedef struct Bools {
        bool x;
        bool y;
    } Bools;

    ecs_entity_t ecs_id(Bools) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Bools"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_bool_t)}
        }
    });

    const char *expr =
    HEAD "const var_x = true"
    LINE "const var_y = false"
    LINE ""
    LINE "e { Bools: {var_x, var_y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Bools));

    const Bools *p = ecs_get(world, e, Bools);
    test_assert(p != NULL);
    test_bool(p->x, true);
    test_bool(p->y, false);

    ecs_fini(world);
}

void Eval_const_bool_w_entity_true(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "const e: entity = foo"
    LINE "const v: bool = e"
    LINE "if v {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_const_bool_w_entity_false(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const e: entity = 0"
    LINE "const v: bool = e"
    LINE "if v {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_const_var_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_x = \"10.5\""
    LINE "const var_y = \"20.5\""
    LINE ""
    LINE "e { Position: {var_x, var_y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_flt(p->x, 10.5);
    test_flt(p->y, 20.5);

    ecs_fini(world);
}

void Eval_const_var_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(Line) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    const char *expr =
    HEAD "const var_start: Point = {10.5, 20.5}"
    LINE "const var_stop: Point = {30.5, 40.5}"
    LINE ""
    LINE "e { Line: {start: var_start, stop: var_stop} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Line));

    const Line *l = ecs_get(world, e, Line);
    test_assert(l != NULL);
    test_flt(l->start.x, 10.5);
    test_flt(l->start.y, 20.5);
    test_flt(l->stop.x, 30.5);
    test_flt(l->stop.y, 40.5);

    ecs_fini(world);
}

void Eval_const_var_scoped(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_x = 10"
    LINE "a { Position: {var_x, var_x} }"
    LINE "a {"
    LINE "  const var_x = 20"
    LINE "  const var_y = 30"
    LINE "  b { Position: {var_x, var_y} }"
    LINE "}"
    LINE "a {"
    LINE "  const var_y = 20"
    LINE "  c { Position: {var_x, var_y} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    ecs_entity_t b = ecs_lookup(world, "a.b");
    test_assert(b != 0);
    ecs_entity_t c = ecs_lookup(world, "a.c");
    test_assert(c != 0);

    test_assert(ecs_has(world, a, Position));
    test_assert(ecs_has(world, b, Position));
    test_assert(ecs_has(world, c, Position));
    const Position *p;

    p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 10);

    p = ecs_get(world, b, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 30);

    p = ecs_get(world, c, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_component_from_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_pos: Position = {10, 20}"
    LINE "a { Position: var_pos }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t var = ecs_lookup(world, "var_pos");
    test_assert(var == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_component_from_var_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_pos: Position = {10, 20}"
    LINE "a {"
    LINE "  Position: var_pos"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t var = ecs_lookup(world, "var_pos");
    test_assert(var == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_scope_w_component_after_const_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  const var = 5"
    LINE "  Position: {x: 10, y: var}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 5);

    ecs_fini(world);
}

void Eval_component_after_const_add_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  const var = 5 + 15"
    LINE "  Position: {x: 10, y: var}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_component_after_const_sub_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  const var = 25 - 5"
    LINE "  Position: {x: 10, y: var}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_component_after_const_mul_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  const var = 2 * 10"
    LINE "  Position: {x: 10, y: var}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_component_after_const_div_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {"
    LINE "  const var = 40 / 2"
    LINE "  Position: {x: 10, y: var}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_component_after_const_paren_expr(void) {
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
    LINE "e {"
    LINE "  const val = (10 + 20)"
    LINE "  Position: {val, val * 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 60);

    ecs_fini(world);
}

void Eval_parse_with_value(void) {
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
    LINE "with Position(10, 20) {"
    LINE "  Foo {}"
    LINE "  Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    {
        const Position *ptr = ecs_get(world, foo, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    
    {
        const Position *ptr = ecs_get(world, bar, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_parse_with_2_values(void) {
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
    LINE "with Position(10, 20), Velocity(1, 2) {"
    LINE "  Foo {}"
    LINE "  Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    {
        const Position *ptr = ecs_get(world, foo, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Position *ptr = ecs_get(world, bar, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    {
        const Velocity *ptr = ecs_get(world, foo, Velocity);
        test_assert(ptr != NULL);
        test_int(ptr->x, 1);
        test_int(ptr->y, 2);
    }
    {
        const Velocity *ptr = ecs_get(world, bar, Velocity);
        test_assert(ptr != NULL);
        test_int(ptr->x, 1);
        test_int(ptr->y, 2);
    }

    ecs_fini(world);
}

void Eval_parse_with_2_nested_values(void) {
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
    LINE "with Position(10, 20) {"
    LINE "  with Velocity(1, 2) {"
    LINE "    Foo {}"
    LINE "    Bar {}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    {
        const Position *ptr = ecs_get(world, foo, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Position *ptr = ecs_get(world, bar, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    {
        const Velocity *ptr = ecs_get(world, foo, Velocity);
        test_assert(ptr != NULL);
        test_int(ptr->x, 1);
        test_int(ptr->y, 2);
    }
    {
        const Velocity *ptr = ecs_get(world, bar, Velocity);
        test_assert(ptr != NULL);
        test_int(ptr->x, 1);
        test_int(ptr->y, 2);
    }

    ecs_fini(world);
}

void Eval_parse_with_value_multiline_scope_open(void) {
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
    LINE "with Position("
    LINE "    x: 10,"
    LINE "    y: 20)"
    LINE "  {"
    LINE "  Foo {}"
    LINE "  Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    {
        const Position *ptr = ecs_get(world, foo, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    {
        const Position *ptr = ecs_get(world, bar, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_parse_with_value_multiline_comment_after_paren(void) {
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
    LINE "with Position("
    LINE "    x: 10,"
    LINE "    y: 20) // comment after paren"
    LINE "  {"
    LINE "  Foo {}"
    LINE "  Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    {
        const Position *ptr = ecs_get(world, foo, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    {
        const Position *ptr = ecs_get(world, bar, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_parse_with_value_multiline_comment_after_scope_open(void) {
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
    LINE "with Position("
    LINE "    x: 10,"
    LINE "    y: 20)"
    LINE "  { // comment after scope open"
    LINE "  Foo {}"
    LINE "  Bar {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");

    test_assert(foo != 0);
    test_assert(bar != 0);

    {
        const Position *ptr = ecs_get(world, foo, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    {
        const Position *ptr = ecs_get(world, bar, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_assign_const_w_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    LINE "const var = 5 + 1"
    LINE "e { Position: {x: var, y: var * 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 6);
    test_int(p->y, 12);

    ecs_fini(world);
}

void Eval_const_w_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    LINE "const var: i32 = 5 / 2"
    LINE "e { Position: {x: var, y: var * 3} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 2);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Eval_assign_narrowing_f64_expr_to_typed_const_w_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    LINE "const x: f64 = 2.5"
    LINE "const y: i32 = x + 1"
    LINE "a { Position: {y, y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(ecs_has(world, a, Position));

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 3);

    ecs_fini(world);
}

void Eval_assign_var_to_typed_const_w_composite_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_pos_a: Position = {10, 20}"
    LINE "const var_pos_b = var_pos_a"
    LINE "a { Position: var_pos_b }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t var = ecs_lookup(world, "var_pos");
    test_assert(var == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_typed_var_to_typed_const_w_composite_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const var_pos_a: Position = {10, 20}"
    LINE "const var_pos_b: Position = var_pos_a"
    LINE "a { Position: {var_pos_b} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_composite_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var_pos: Position = match e[PositionI].x {"
    LINE "  1: {10, 20}"
    LINE "  2: {30, 40}"
    LINE "}"
    LINE "a { Position: var_pos }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_match_w_var_cases_to_typed_const_w_composite_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var_pos_a: Position = {10, 20}"
    LINE "const var_pos_b: Position = {30, 40}"
    LINE "const var_pos: Position = match e[PositionI].x {"
    LINE "  1: var_pos_a"
    LINE "  2: var_pos_b"
    LINE "}"
    LINE "a { Position: var_pos }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const Position *p = ecs_get(world, a, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_bool_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: bool = match e[PositionI].x {"
    LINE "  1: true"
    LINE "  2: false"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_bool_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_bool(*ptr, true);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_char_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: char = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_char_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_byte(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_byte_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: byte = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_byte_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_u8(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: u8 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_u8_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_u16(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_u16_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: u16 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_u16_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_u32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_u32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: u32 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_u32_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_u64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_u64_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: u64 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_u64_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_uptr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_uptr_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: uptr = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_uptr_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i8_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: i8 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_i8_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i16_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: i16 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_i16_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: i32 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_i32_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i64_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: i64 = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_i64_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_iptr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_iptr_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: iptr = match e[PositionI].x {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_iptr_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: f32 = match e[PositionI].x {"
    LINE "  1: 10.5"
    LINE "  2: 20.5"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_f32_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_flt(*ptr, 10.5);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_f64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_f64_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: f64 = match e[PositionI].x {"
    LINE "  1: 10.5"
    LINE "  2: 20.5"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_f64_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_flt(*ptr, 10.5);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: string = match e[PositionI].x {"
    LINE "  1: \"ten\""
    LINE "  2: \"twenty\""
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_string_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_str(*ptr, "ten");

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "bar" });
    test_assert(bar != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: entity = match e[PositionI].x {"
    LINE "  1: foo"
    LINE "  2: bar"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_entity_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_assert(*ptr == foo);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_id_t)}
        }
    });

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "bar" });
    test_assert(bar != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: id = match e[PositionI].x {"
    LINE "  1: foo"
    LINE "  2: bar"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_id_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_assert(*ptr == foo);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_enum(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t color = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", color}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: Color = match e[PositionI].x {"
    LINE "  1: Green"
    LINE "  2: Blue"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const int32_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 1);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_bitmask(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t toppings = ecs_bitmask(world, {
        .entity = ecs_entity(world, { .name = "Toppings" }),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", toppings}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: Toppings = match e[PositionI].x {"
    LINE "  1: Lettuce|Bacon"
    LINE "  2: Tomato"
    LINE "}"
    LINE "a { Val: {var} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const uint32_t *ptr = ecs_get_id(world, a, val);
    test_assert(ptr != NULL);
    test_uint(*ptr, 3);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_array(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t arr = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Arr" }),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: Arr = match e[PositionI].x {"
    LINE "  1: [10, 20, 30]"
    LINE "  2: [40, 50, 60]"
    LINE "}"
    LINE "a { Arr: var }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const int32_t *ptr = ecs_get_id(world, a, arr);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], 20);
    test_int(ptr[2], 30);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t vec = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Vec" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: Vec = match e[PositionI].x {"
    LINE "  1: [10, 20, 30]"
    LINE "  2: [40, 50, 60]"
    LINE "}"
    LINE "a { Vec: var }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_vec_t *ptr = ecs_get_id(world, a, vec);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 3);
    test_int(*ecs_vec_get_t(ptr, int32_t, 0), 10);
    test_int(*ecs_vec_get_t(ptr, int32_t, 1), 20);
    test_int(*ecs_vec_get_t(ptr, int32_t, 2), 30);

    ecs_fini(world);
}

void Eval_assign_match_to_typed_const_w_map(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {1, 0});

    const char *expr =
    HEAD "const var: Map = match e[PositionI].x {"
    LINE "  1: [10: 100, 20: 200]"
    LINE "  2: [30: 300, 40: 400]"
    LINE "}"
    LINE "a { Map: var }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);

    const ecs_map_t *ptr = ecs_get_id(world, a, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    ecs_map_val_t *v = ecs_map_get(ptr, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);
    v = ecs_map_get(ptr, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 200);

    ecs_fini(world);
}

void Eval_using_wildcard(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t p1 = ecs_entity(world, { .name = "foo.p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "foo.p2" });

    ecs_set_scope(world, p1);
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_set_scope(world, p2);
    ECS_COMPONENT(world, Velocity);

    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_set_scope(world, 0);

    const char *expr =
    LINE "using foo.*\n"
    LINE "e { Position: {10, 20} }\n"
    LINE "e { Velocity: {1, 2} }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t pos = ecs_lookup(world, "foo.p1.Position");
    test_assert(pos == ecs_id(Position));
    ecs_entity_t vel = ecs_lookup(world, "foo.p2.Velocity");
    test_assert(vel == ecs_id(Velocity));
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Velocity *ptr = ecs_get(world, e, Velocity);
        test_assert(ptr != NULL);
        test_int(ptr->x, 1);
        test_int(ptr->y, 2);
    }

    ecs_fini(world);
}

void Eval_single_line_comment_in_value(void) {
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
    LINE "e {Position: {\n"
    LINE "  x: 10\n"
    LINE "  //foo\n"
    LINE "  y: 20\n"
    LINE "}}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has(world, e, Position));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_single_line_comment_in_value_after_scope(void) {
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
    LINE "e {Position:{\n"
    LINE "  // foo\n"
    LINE "  x: 10\n"
    LINE "  y: 20\n"
    LINE "}}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has(world, e, Position));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_multi_line_comment_in_value(void) {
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
    LINE "e {Position: {\n"
    LINE "  x: 10\n"
    LINE "  /*\n"
    LINE "   * foo\n"
    LINE "   */\n"
    LINE "  y: 20\n"
    LINE "}}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has(world, e, Position));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_multi_line_comment_in_value_after_scope(void) {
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
    LINE "e {Position: {\n"
    LINE "  /*\n"
    LINE "   * foo\n"
    LINE "   */\n"
    LINE "  x: 10\n"
    LINE "  y: 20\n"
    LINE "}}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has(world, e, Position));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_module_stmt(void) {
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
    LINE "module hello\n"
    LINE "Foo {}\n"
    LINE "e { Position: {10, 20} }\n"
    LINE "e { Foo }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_get_scope(world) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));

    ecs_entity_t e = ecs_lookup(world, "hello.e");
    test_assert(e != 0);
    ecs_entity_t foo = ecs_lookup(world, "hello.Foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has_id(world, e, foo));

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_nested_module_stmt(void) {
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
    LINE "module hello.world\n"
    LINE "Foo {}\n"
    LINE "e { Position: {10, 20} }\n"
    LINE "e { Foo }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));
    ecs_entity_t hello_world = ecs_lookup(world, "hello.world");
    test_assert(hello_world != 0);
    test_assert(ecs_has_id(world, hello_world, EcsModule));

    ecs_entity_t e = ecs_lookup(world, "hello.world.e");
    test_assert(e != 0);
    ecs_entity_t foo = ecs_lookup(world, "hello.world.Foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has_id(world, e, foo));

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Eval_module_stmt_w_component_from_parent_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "game" });
    ecs_add_id(world, parent, EcsModule);

    ecs_set_scope(world, parent);
    ecs_entity_t leg = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Leg" }),
        .members = {
            {"phase", ecs_id(ecs_f32_t)}
        }
    });
    ecs_set_scope(world, 0);

    test_assert(leg != 0);

    const char *expr =
    HEAD "module game.assets"
    LINE "prefab Bunny {"
    LINE "  leg {"
    LINE "    Leg: {phase: 1}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t bunny = ecs_lookup(world, "game.assets.Bunny");
    test_assert(bunny != 0);
    test_assert(ecs_has_id(world, bunny, EcsPrefab));

    ecs_entity_t bunny_leg = ecs_lookup(world, "game.assets.Bunny.leg");
    test_assert(bunny_leg != 0);
    test_assert(ecs_has_id(world, bunny_leg, leg));

    const float *phase = ecs_get_id(world, bunny_leg, leg);
    test_assert(phase != NULL);
    test_flt(phase[0], 1);

    ecs_fini(world);
}

void Eval_module_stmt_w_component_from_parent_module_managed(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "game" });
    ecs_add_id(world, parent, EcsModule);

    ecs_set_scope(world, parent);
    ecs_entity_t leg = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Leg" }),
        .members = {
            {"phase", ecs_id(ecs_f32_t)}
        }
    });
    ecs_set_scope(world, 0);

    test_assert(leg != 0);

    const char *expr =
    HEAD "module game.assets"
    LINE "prefab Bunny {"
    LINE "  leg {"
    LINE "    Leg: {phase: 1}"
    LINE "  }"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled, .code = expr });
    test_assert(s != 0);

    ecs_entity_t bunny = ecs_lookup(world, "game.assets.Bunny");
    test_assert(bunny != 0);
    test_assert(ecs_has_id(world, bunny, EcsPrefab));

    ecs_entity_t bunny_leg = ecs_lookup(world, "game.assets.Bunny.leg");
    test_assert(bunny_leg != 0);
    test_assert(ecs_has_id(world, bunny_leg, leg));

    const float *phase = ecs_get_id(world, bunny_leg, leg);
    test_assert(phase != NULL);
    test_flt(phase[0], 1);

    ecs_fini(world);
}

void Eval_module_stmt_w_scope(void) {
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
    LINE "module hello.world\n"
    LINE "Foo {}\n"
    LINE "parent {\n"
    LINE "  e { Position: {10, 20} }\n"
    LINE "  e { Foo }\n"
    LINE "}\n"
    LINE "f { Position: {30, 40} }\n"
    LINE "f { Foo }\n"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));
    ecs_entity_t hello_world = ecs_lookup(world, "hello.world");
    test_assert(hello_world != 0);
    test_assert(ecs_has_id(world, hello_world, EcsModule));

    ecs_entity_t parent = ecs_lookup(world, "hello.world.parent");
    test_assert(parent != 0);
    ecs_entity_t e = ecs_lookup(world, "hello.world.parent.e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup(world, "hello.world.f");
    test_assert(f != 0);
    ecs_entity_t foo = ecs_lookup(world, "hello.world.Foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has(world, f, Position));
    test_assert(ecs_has_id(world, f, foo));

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Position *ptr = ecs_get(world, f, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 30);
        test_int(ptr->y, 40);
    }

    ecs_fini(world);
}

void Eval_module_stmt_w_nested_scope(void) {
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
    LINE "module hello.world\n"
    LINE "Foo {}\n"
    LINE "parent {\n"
    LINE "  child {\n"
    LINE "    e { Position: {10, 20} }\n"
    LINE "    e { Foo }\n"
    LINE "  }\n"
    LINE "}\n"
    LINE "f { Position: {30, 40} }\n"
    LINE "f { Foo }\n"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));
    ecs_entity_t hello_world = ecs_lookup(world, "hello.world");
    test_assert(hello_world != 0);
    test_assert(ecs_has_id(world, hello_world, EcsModule));

    ecs_entity_t parent = ecs_lookup(world, "hello.world.parent");
    test_assert(parent != 0);
    ecs_entity_t child = ecs_lookup(world, "hello.world.parent.child");
    test_assert(child != 0);
    ecs_entity_t e = ecs_lookup(world, "hello.world.parent.child.e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup(world, "hello.world.f");
    test_assert(f != 0);
    ecs_entity_t foo = ecs_lookup(world, "hello.world.Foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has(world, f, Position));
    test_assert(ecs_has_id(world, f, foo));

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Position *ptr = ecs_get(world, f, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 30);
        test_int(ptr->y, 40);
    }

    ecs_fini(world);
}

void Eval_assign_singleton_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    LINE "$ { Foo }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    test_assert(ecs_has_id(world, foo, foo));

    ecs_fini(world);
}

void Eval_assign_singleton_component(void) {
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
    LINE "$ { Position: {10, 20} }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_has(world, ecs_id(Position), Position));

    const Position *p = ecs_get(world, ecs_id(Position), Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_singleton_tag_w_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    LINE "$ {\n"
    LINE "  Foo\n"
    LINE "}\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    test_assert(ecs_has_id(world, foo, foo));

    ecs_fini(world);
}

void Eval_assign_singleton_2_tags_w_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    LINE "$ {\n"
    LINE "  Foo\n"
    LINE "  Bar\n"
    LINE "}\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    test_assert(ecs_has_id(world, foo, foo));
    test_assert(ecs_has_id(world, bar, bar));

    ecs_fini(world);
}

void Eval_assign_singleton_component_w_scope(void) {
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
    LINE "$ {\n"
    LINE "  Position: {10, 20}\n"
    LINE "}\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_has(world, ecs_id(Position), Position));

    const Position *p = ecs_get(world, ecs_id(Position), Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_singleton_2_components_w_scope(void) {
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
    LINE "$ {\n"
    LINE "  Position: {10, 20}\n"
    LINE "  Velocity: {1, 2}\n"
    LINE "}\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const Position *p = ecs_get(world, ecs_id(Position), Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, ecs_id(Velocity), Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Eval_assign_singleton_component_w_scope_in_managed_script(void) {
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
    LINE "$ {\n"
    LINE "  Position: {10, 20}\n"
    LINE "}\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    const Position *p = ecs_get(world, ecs_id(Position), Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(!ecs_has_pair(world, EcsVariable, ecs_id(EcsScript), s));

    ecs_delete(world, s);

    test_assert(ecs_is_alive(world, EcsVariable));

    ecs_fini(world);
}

void Eval_with_pair_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "Tgt {}\n"
    LINE "Rel {}\n"
    LINE "\n"
    LINE "Parent {\n"
    LINE "  with (Rel, Tgt) {\n"
    LINE "    Child {}\n"
    LINE "  }\n"
    LINE "}\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t tgt = ecs_lookup(world, "Tgt");

    test_assert(!ecs_lookup(world, "Parent.Rel"));
    test_assert(!ecs_lookup(world, "Parent.Tgt"));

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(rel != 0);
    test_assert(tgt != 0);

    test_assert(ecs_has_pair(world, child, rel, tgt));

    ecs_fini(world);
}

void Eval_with_pair_component_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    LINE "Tgt {}\n"
    LINE "\n"
    LINE "Parent {\n"
    LINE "  with (Position, Tgt)(10, 20) {\n"
    LINE "    Child {}\n"
    LINE "  }\n"
    LINE "}\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    ecs_entity_t child = ecs_lookup(world, "Parent.Child");
    ecs_entity_t tgt = ecs_lookup(world, "Tgt");

    test_assert(!ecs_lookup(world, "Parent.Rel"));
    test_assert(!ecs_lookup(world, "Parent.Tgt"));

    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(tgt != 0);

    test_assert(ecs_has_pair(world, child, ecs_id(Position), tgt));

    const Position *pos = ecs_get_pair(world, child, Position, tgt);
    test_assert(pos != NULL);
    test_int(pos->x, 10);
    test_int(pos->y, 20);

    ecs_fini(world);
}

void Eval_pair_w_rel_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr =
    LINE "const rel = Rel\n"
    LINE "ent {\n"
    LINE "  (rel, Tgt)\n"
    LINE "}\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");

    test_assert(ecs_has_pair(world, ent, Rel, Tgt));

    ecs_fini(world);
}

void Eval_pair_w_tgt_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr =
    LINE "const tgt = Tgt\n"
    LINE "ent {\n"
    LINE "  (Rel, tgt)\n"
    LINE "}\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");

    test_assert(ecs_has_pair(world, ent, Rel, Tgt));

    ecs_fini(world);
}

void Eval_array_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_array(world, {
        .entity = ecs_id(Position),
        .type = ecs_id(ecs_f32_t),
        .count = 2
    });

    const char *expr =
    LINE "foo { Position: [10, 20] }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

ECS_CTOR(Position, ptr, {
    ptr->x = 100;
    ptr->y = 200;
})

static int on_set_position_invoked = 0;

static void on_set_position(ecs_iter_t *it) {
    on_set_position_invoked ++;

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
}

static int on_replace_position_invoked = 0;

static void on_replace_position(ecs_iter_t *it) {
    on_replace_position_invoked ++;

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
}

void Eval_on_set_w_kind_paren_no_reflection(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_set = on_set_position
    });

    const char *expr =
    HEAD "Position e()";

    test_int(on_set_position_invoked, 0);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(on_set_position_invoked, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 100);
    test_int(p->y, 200);

    ecs_fini(world);
}

void Eval_on_set_w_kind_paren(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_set = on_set_position
    });

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position e()";

    test_int(on_set_position_invoked, 0);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(on_set_position_invoked, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 100);
    test_int(p->y, 200);

    ecs_fini(world);
}

void Eval_on_set_w_kind_no_paren_no_reflection(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_set = on_set_position
    });

    const char *expr =
    HEAD "Position e";

    test_int(on_set_position_invoked, 0);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(on_set_position_invoked, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 100);
    test_int(p->y, 200);

    ecs_fini(world);
}

void Eval_on_set_w_single_assign_scoped_w_value(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_set = on_set_position
    });

    const char *expr =
    HEAD "e { Position: {} }";

    test_int(on_set_position_invoked, 0);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(on_set_position_invoked, 1);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 100);
    test_int(p->y, 200);

    ecs_fini(world);
}

void Eval_on_set_w_single_assign_scoped_no_value(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_set = on_set_position
    });

    const char *expr =
    HEAD "e { Position }";

    test_int(on_set_position_invoked, 0);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(on_set_position_invoked, 0);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 100);
    test_int(p->y, 200);

    ecs_fini(world);
}

void Eval_on_replace_w_single_assign_scoped_w_value(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_replace = on_replace_position
    });

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e { Position: {10, 20} }";

    on_replace_position_invoked = 0;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(on_replace_position_invoked, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_if_true(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if true {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_true_no_else(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if true {"
    LINE "  a{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);

    ecs_fini(world);
}

void Eval_if_no_space_before_paren(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if(true) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "if") == 0);

    ecs_fini(world);
}

void Eval_if_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if true"
    LINE "{"
    LINE "  a{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);

    ecs_fini(world);
}

void Eval_if_multiline_cond_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if true &&"
    LINE "  true"
    LINE "{"
    LINE "  a{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);

    ecs_fini(world);
}

void Eval_if_newline_before_else(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if false {"
    LINE "  a{}"
    LINE "}"
    LINE "else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_newline_before_else_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if false {"
    LINE "  a{}"
    LINE "}"
    LINE "else if true {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_newline_before_else_and_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if false {"
    LINE "  a{}"
    LINE "}"
    LINE "else"
    LINE "{"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_multiple_newlines_before_else_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if false {"
    LINE "  a{}"
    LINE "} else"
    LINE ""
    LINE ""
    LINE "{"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_false(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if false {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_10(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if 10 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_256(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if 256 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_0(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if 0 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_entity_var_true(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE "const v: entity = foo"
    LINE "if v {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_entity_var_false(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: entity = 0"
    LINE "if v {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_entity_var_and_has_true(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "foo { Foo }"
    LINE "const v: entity = foo"
    LINE "if v && v.has(Foo) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_entity_var_and_has_false(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "foo {}"
    LINE "const v: entity = foo"
    LINE "if v && v.has(Foo) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_entity_var_and_has_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "const v: entity = 0"
    LINE "if v && v.has(Foo) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_entity_var_or_has_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "foo {}"
    LINE "const v: entity = foo"
    LINE "const u: entity = 0"
    LINE "if v || u.has(Foo) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_and_short_circuit_div_by_zero(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const i = 0"
    LINE "if i != 0 && 10 / i > 2 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_or_short_circuit_div_by_zero(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const i = 0"
    LINE "if i == 0 || 10 / i > 2 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_and_rhs_evaluated(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const i = 5"
    LINE "if i != 0 && 10 / i > 1 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_or_rhs_evaluated(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const i = 5"
    LINE "if i == 0 || 10 / i > 100 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_chained_and_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "Bar {}"
    LINE "const v: entity = 0"
    LINE "if v && v.has(Foo) && v.has(Bar) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_chained_or_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "Bar {}"
    LINE "foo {}"
    LINE "const v: entity = foo"
    LINE "const u: entity = 0"
    LINE "if v || u.has(Foo) || u.has(Bar) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_and_or_precedence_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "Bar {}"
    LINE "foo {}"
    LINE "const v: entity = foo"
    LINE "const u: entity = 0"
    LINE "if v || u.has(Foo) && u.has(Bar) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_parens_and_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "Bar {}"
    LINE "const v: entity = 0"
    LINE "if (v && v.has(Foo)) || (v && v.has(Bar)) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_not_and_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "const v: entity = 0"
    LINE "if !(v && v.has(Foo)) {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_const_bool_and_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "const v: entity = 0"
    LINE "const cond: bool = v && v.has(Foo)"
    LINE "if cond {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_const_bool_or_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "foo {}"
    LINE "const v: entity = foo"
    LINE "const u: entity = 0"
    LINE "const cond: bool = v || u.has(Foo)"
    LINE "if cond {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_true_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = true"
    LINE "if v {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_false_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = false"
    LINE "if v {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_fini(world);
}

void Eval_if_true_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "e {"
    LINE "  if true {"
    LINE "    Foo"
    LINE "  } else {"
    LINE "    Bar"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, Foo));

    ecs_fini(world);
}

void Eval_if_false_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "e {"
    LINE "  if false {"
    LINE "    Foo"
    LINE "  } else {"
    LINE "    Bar"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, Bar));

    ecs_fini(world);
}

void Eval_if_false_var_in_scope_after_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Rgb(r: u8, g: u8, b: u8)"
    LINE "struct Emissive(value: f32)"
    LINE ""
    LINE "const isDark = false"
    LINE ""
    LINE "light {"
    LINE "    Rgb: {25, 50, 0}"
    LINE ""
    LINE "    if isDark {"
    LINE "        Emissive: {2}"
    LINE "    }"
    LINE "}";

    ecs_entity_t s = ecs_entity(world, { .name = "main" });
    test_assert(ecs_script_update(world, s, 0, expr) == 0);

    ecs_entity_t light = ecs_lookup(world, "light");
    test_assert(light != 0);
    ecs_entity_t rgb = ecs_lookup(world, "Rgb");
    test_assert(rgb != 0);
    ecs_entity_t emissive = ecs_lookup(world, "Emissive");
    test_assert(emissive != 0);
    test_assert(ecs_has_id(world, light, rgb));
    test_assert(!ecs_has_id(world, light, emissive));

    ecs_fini(world);
}

void Eval_if_lt(void) {
    ecs_world_t *world = ecs_init();

    {
        const char *expr =
        HEAD "if 2.0 > 3.0 {"
        LINE "  a{}"
        LINE "} else {"
        LINE "  b{}"
        LINE "}";

        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
        test_assert(ecs_lookup(world, "a") == 0);
        test_assert(ecs_lookup(world, "b") != 0);
    }

    {
        const char *expr =
        HEAD "if 3.0 > 2.0 {"
        LINE "  c{}"
        LINE "} else {"
        LINE "  d{}"
        LINE "}";

        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
        test_assert(ecs_lookup(world, "c") != 0);
        test_assert(ecs_lookup(world, "d") == 0);
    }

    ecs_fini(world);
}

void Eval_if_lt_const(void) {
    ecs_world_t *world = ecs_init();

    {
        const char *expr =
        HEAD "const v = 2.0"
        LINE "if v > 3.0 {"
        LINE "  a{}"
        LINE "} else {"
        LINE "  b{}"
        LINE "}";

        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
        test_assert(ecs_lookup(world, "a") == 0);
        test_assert(ecs_lookup(world, "b") != 0);
    }

    {
        const char *expr =
        HEAD "const v = 3.0"
        LINE "if v > 2.0 {"
        LINE "  c{}"
        LINE "} else {"
        LINE "  d{}"
        LINE "}";

        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
        test_assert(ecs_lookup(world, "c") != 0);
        test_assert(ecs_lookup(world, "d") == 0);
    }

    ecs_fini(world);
}

void Eval_if_enum_eq_and_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Color(Red, Green, Blue)"
    LINE "const c: Color = Green"
    LINE "const flag = true"
    LINE "if c == Green && flag {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_enum_eq_or_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Color(Red, Green, Blue)"
    LINE "const c: Color = Green"
    LINE "const flag = false"
    LINE "if c == Green || flag {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_enum_eq_and_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Color(Red, Green, Blue)"
    LINE "struct Foo(color: Color, value: i32)"
    LINE "const foo: Foo = {color: Green, value: 5}"
    LINE "if foo.color == Green && foo.value < 10 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_tab_after_keyword(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if\tv == 1 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_if_else(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else if v == 0 {"
    LINE "  b{}"
    LINE "} else {"
    LINE "  c{}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") == 0);

    ecs_fini(world);
}

void Eval_if_else_no_space_before_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else{"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "else") == 0);

    ecs_fini(world);
}

void Eval_if_else_if_and_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "const v: entity = 0"
    LINE "const i = 1"
    LINE "if i == 0 {"
    LINE "  a{}"
    LINE "} else if v && v.has(Foo) {"
    LINE "  b{}"
    LINE "} else {"
    LINE "  c{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_if_else_if_or_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "foo {}"
    LINE "const v: entity = foo"
    LINE "const u: entity = 0"
    LINE "const i = 1"
    LINE "if i == 0 {"
    LINE "  a{}"
    LINE "} else if v || u.has(Foo) {"
    LINE "  b{}"
    LINE "} else {"
    LINE "  c{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);
    test_assert(ecs_lookup(world, "c") == 0);

    ecs_fini(world);
}

void Eval_if_else_if_div_by_zero_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const i = 0"
    LINE "if i == 1 {"
    LINE "  a{}"
    LINE "} else if i != 0 && 10 / i > 1 {"
    LINE "  b{}"
    LINE "} else {"
    LINE "  c{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_if_else_if_chain_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "const v: entity = 0"
    LINE "const i = 0"
    LINE "if v && v.has(Foo) {"
    LINE "  a{}"
    LINE "} else if i != 0 && 10 / i > 1 {"
    LINE "  b{}"
    LINE "} else if i == 0 || 10 / i > 1 {"
    LINE "  c{}"
    LINE "} else {"
    LINE "  d{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);
    test_assert(ecs_lookup(world, "d") == 0);

    ecs_fini(world);
}

void Eval_if_else_if_else_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else if v == 0 {"
    LINE "  b{}"
    LINE "} else if v == 2 {"
    LINE "  c{}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") == 0);

    ecs_fini(world);
}

void Eval_if_else_newline_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else"
    LINE "if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_space_newline_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else "
    LINE "if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_newline_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else // comment on else"
    LINE "// second comment"
    LINE "if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_no_space_newline_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else// comment on else"
    LINE "if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_newline_newline_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else // comment on else"
    LINE ""
    LINE "if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_mixed_comment_newline_if(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else // comment on else"
    LINE "/* comment in between */"
    LINE ""
    LINE "if v == 0 {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else // comment on else"
    LINE ""
    LINE "{"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_mixed_comment_newline_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else // comment on else"
    LINE "/* comment in between */"
    LINE ""
    LINE "{"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_mixed_comment_newline_scope_open_crlf(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        "const v = 1\r\n"
        "if v == 1 {\r\n"
        "  a{}\r\n"
        "} else // comment on else\r\n"
        "/* comment in between */\r\n"
        "\r\n"
        "{\r\n"
        "  b{}\r\n"
        "}\r\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_comment_no_space_scope_open(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else/* comment on else */{"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_if_else_w_stmt_after(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}"
    LINE "c {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_if_else_if_w_stmt_after(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 1"
    LINE "if v == 1 {"
    LINE "  a{}"
    LINE "} else if v == 2 {"
    LINE "  b{}"
    LINE "}"
    LINE "c {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_isa_in_module(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module things"
    LINE "Animal {}"
    LINE "Dog {"
    LINE "  (IsA, Animal)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup_child(world, 0, "IsA") == 0);
    test_assert(ecs_lookup(world, "things.IsA") == 0);

    ecs_entity_t animal = ecs_lookup(world, "things.Animal");
    ecs_entity_t dog = ecs_lookup(world, "things.Dog");

    test_assert(animal != 0);
    test_assert(dog != 0);

    test_assert(ecs_has_pair(world, dog, EcsIsA, animal));

    ecs_fini(world);
}

void Eval_isa_hierarchy(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "(IsA, Thing) {"
    LINE "  (IsA, Organism) {"
    LINE "    (IsA, Animal) {"
    LINE "      Dog {}"
    LINE "      Cat {}"
    LINE "    }"
    LINE "    (IsA, Tree) {"
    LINE "      Oak {}"
    LINE "      Maple {}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup_child(world, 0, "IsA") == 0);

    ecs_entity_t thing = ecs_lookup(world, "Thing");
    ecs_entity_t organism = ecs_lookup(world, "Organism");
    ecs_entity_t animal = ecs_lookup(world, "Animal");
    ecs_entity_t dog = ecs_lookup(world, "Dog");
    ecs_entity_t cat = ecs_lookup(world, "Cat");
    ecs_entity_t tree = ecs_lookup(world, "Tree");
    ecs_entity_t oak = ecs_lookup(world, "Oak");
    ecs_entity_t maple = ecs_lookup(world, "Maple");

    test_assert(thing != 0);
    test_assert(organism != 0);
    test_assert(animal != 0);
    test_assert(dog != 0);
    test_assert(cat != 0);
    test_assert(tree != 0);
    test_assert(oak != 0);
    test_assert(maple != 0);

    test_assert(ecs_has_pair(world, organism, EcsIsA, thing));
    test_assert(ecs_has_pair(world, animal, EcsIsA, organism));
    test_assert(ecs_has_pair(world, dog, EcsIsA, animal));
    test_assert(ecs_has_pair(world, cat, EcsIsA, animal));
    test_assert(ecs_has_pair(world, tree, EcsIsA, organism));
    test_assert(ecs_has_pair(world, oak, EcsIsA, tree));
    test_assert(ecs_has_pair(world, maple, EcsIsA, tree));

    ecs_fini(world);
}

void Eval_isa_hierarchy_in_module(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module things"
    LINE "(IsA, Thing) {"
    LINE "  (IsA, Organism) {"
    LINE "    (IsA, Animal) {"
    LINE "      Dog {}"
    LINE "      Cat {}"
    LINE "    }"
    LINE "    (IsA, Tree) {"
    LINE "      Oak {}"
    LINE "      Maple {}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup_child(world, 0, "IsA") == 0);
    test_assert(ecs_lookup(world, "things.IsA") == 0);

    ecs_entity_t thing = ecs_lookup(world, "things.Thing");
    ecs_entity_t organism = ecs_lookup(world, "things.Organism");
    ecs_entity_t animal = ecs_lookup(world, "things.Animal");
    ecs_entity_t dog = ecs_lookup(world, "things.Dog");
    ecs_entity_t cat = ecs_lookup(world, "things.Cat");
    ecs_entity_t tree = ecs_lookup(world, "things.Tree");
    ecs_entity_t oak = ecs_lookup(world, "things.Oak");
    ecs_entity_t maple = ecs_lookup(world, "things.Maple");

    test_assert(thing != 0);
    test_assert(organism != 0);
    test_assert(animal != 0);
    test_assert(dog != 0);
    test_assert(cat != 0);
    test_assert(tree != 0);
    test_assert(oak != 0);
    test_assert(maple != 0);

    test_assert(ecs_has_pair(world, organism, EcsIsA, thing));
    test_assert(ecs_has_pair(world, animal, EcsIsA, organism));
    test_assert(ecs_has_pair(world, dog, EcsIsA, animal));
    test_assert(ecs_has_pair(world, cat, EcsIsA, animal));
    test_assert(ecs_has_pair(world, tree, EcsIsA, organism));
    test_assert(ecs_has_pair(world, oak, EcsIsA, tree));
    test_assert(ecs_has_pair(world, maple, EcsIsA, tree));

    ecs_fini(world);
}

void Eval_custom_isa_hierarchy_in_module(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module things"
    LINE "IsA {}"
    LINE "(IsA, Thing) {"
    LINE "  (IsA, Organism) {"
    LINE "    (IsA, Animal) {"
    LINE "      Dog {}"
    LINE "      Cat {}"
    LINE "    }"
    LINE "    (IsA, Tree) {"
    LINE "      Oak {}"
    LINE "      Maple {}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup_child(world, 0, "IsA") == 0);

    ecs_entity_t isa = ecs_lookup(world, "things.IsA");
    ecs_entity_t thing = ecs_lookup(world, "things.Thing");
    ecs_entity_t organism = ecs_lookup(world, "things.Organism");
    ecs_entity_t animal = ecs_lookup(world, "things.Animal");
    ecs_entity_t dog = ecs_lookup(world, "things.Dog");
    ecs_entity_t cat = ecs_lookup(world, "things.Cat");
    ecs_entity_t tree = ecs_lookup(world, "things.Tree");
    ecs_entity_t oak = ecs_lookup(world, "things.Oak");
    ecs_entity_t maple = ecs_lookup(world, "things.Maple");

    test_assert(isa != 0);
    test_assert(thing != 0);
    test_assert(organism != 0);
    test_assert(animal != 0);
    test_assert(dog != 0);
    test_assert(cat != 0);
    test_assert(tree != 0);
    test_assert(oak != 0);
    test_assert(maple != 0);

    test_assert(ecs_has_pair(world, organism, isa, thing));
    test_assert(ecs_has_pair(world, animal, isa, organism));
    test_assert(ecs_has_pair(world, dog, isa, animal));
    test_assert(ecs_has_pair(world, cat, isa, animal));
    test_assert(ecs_has_pair(world, tree, isa, organism));
    test_assert(ecs_has_pair(world, oak, isa, tree));
    test_assert(ecs_has_pair(world, maple, isa, tree));

    ecs_fini(world);
}

void Eval_custom_isa_hierarchy_in_subtree(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module things"
    LINE "(IsA, Thing) {"
    LINE "  IsA {}"
    LINE "  (IsA, Organism) {"
    LINE "    (IsA, Animal) {"
    LINE "      Dog {}"
    LINE "      Cat {}"
    LINE "    }"
    LINE "    (IsA, Tree) {"
    LINE "      Oak {}"
    LINE "      Maple {}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup_child(world, 0, "IsA") == 0);

    ecs_entity_t isa = ecs_lookup(world, "things.IsA");
    ecs_entity_t thing = ecs_lookup(world, "things.Thing");
    ecs_entity_t organism = ecs_lookup(world, "things.Organism");
    ecs_entity_t animal = ecs_lookup(world, "things.Animal");
    ecs_entity_t dog = ecs_lookup(world, "things.Dog");
    ecs_entity_t cat = ecs_lookup(world, "things.Cat");
    ecs_entity_t tree = ecs_lookup(world, "things.Tree");
    ecs_entity_t oak = ecs_lookup(world, "things.Oak");
    ecs_entity_t maple = ecs_lookup(world, "things.Maple");

    test_assert(isa != 0);
    test_assert(thing != 0);
    test_assert(organism != 0);
    test_assert(animal != 0);
    test_assert(dog != 0);
    test_assert(cat != 0);
    test_assert(tree != 0);
    test_assert(oak != 0);
    test_assert(maple != 0);

    test_assert(ecs_has_pair(world, isa, EcsIsA, thing));
    test_assert(ecs_has_pair(world, organism, EcsIsA, thing));
    test_assert(ecs_has_pair(world, animal, isa, organism));
    test_assert(ecs_has_pair(world, dog, isa, animal));
    test_assert(ecs_has_pair(world, cat, isa, animal));
    test_assert(ecs_has_pair(world, tree, isa, organism));
    test_assert(ecs_has_pair(world, oak, isa, tree));
    test_assert(ecs_has_pair(world, maple, isa, tree));

    ecs_fini(world);
}

void Eval_inherit_w_kind(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Prefab Foo"
    LINE "Prefab Bar : Foo";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(foo != 0);
    test_assert(bar != 0);
    ecs_has_id(world, foo, EcsPrefab);
    ecs_has_id(world, bar, EcsPrefab);
    test_assert(ecs_has_pair(world, bar, EcsIsA, foo));

    ecs_fini(world);
}

void Eval_inherit_w_kind_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Prefab Foo"
    LINE "Prefab Bar : Foo {"
    LINE "  Child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Bar.Child");
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);
    ecs_has_id(world, foo, EcsPrefab);
    ecs_has_id(world, bar, EcsPrefab);
    test_assert(ecs_has_pair(world, bar, EcsIsA, foo));

    ecs_fini(world);
}

void Eval_inherit_w_kind_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Prefab Foo"
    LINE "Position Bar : Foo (10, 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(foo != 0);
    test_assert(bar != 0);
    ecs_has_id(world, foo, EcsPrefab);
    ecs_has(world, bar, Position);
    test_assert(ecs_has_pair(world, bar, EcsIsA, foo));

    const Position *p = ecs_get(world, bar, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_inherit_w_kind_value_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Prefab Foo"
    LINE "Position Bar : Foo (10, 20) {"
    LINE "  Child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t child = ecs_lookup(world, "Bar.Child");
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(child != 0);
    ecs_has_id(world, foo, EcsPrefab);
    ecs_has(world, bar, Position);
    test_assert(ecs_has_pair(world, bar, EcsIsA, foo));

    const Position *p = ecs_get(world, bar, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_multiple_inherit_w_kind(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Prefab Hello"
    LINE "Prefab World"
    LINE "Prefab Foo : Hello, World";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t hello = ecs_lookup(world, "Hello");
    ecs_entity_t world_ = ecs_lookup(world, "World");
    test_assert(foo != 0);
    test_assert(hello != 0);
    test_assert(world_ != 0);
    test_assert(world_ != EcsWorld);
    ecs_has_id(world, hello, EcsPrefab);
    ecs_has_id(world, world_, EcsPrefab);
    test_assert(ecs_has_pair(world, foo, EcsIsA, hello));
    test_assert(ecs_has_pair(world, foo, EcsIsA, world_));

    ecs_fini(world);
}

void Eval_multiple_inherit_w_kind_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Prefab Hello"
    LINE "Prefab World"
    LINE "Prefab Foo : Hello, World {"
    LINE "  Child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t hello = ecs_lookup(world, "Hello");
    ecs_entity_t world_ = ecs_lookup(world, "World");
    ecs_entity_t child = ecs_lookup(world, "Foo.Child");
    test_assert(foo != 0);
    test_assert(child != 0);
    test_assert(hello != 0);
    test_assert(world_ != 0);
    test_assert(world_ != EcsWorld);
    ecs_has_id(world, hello, EcsPrefab);
    ecs_has_id(world, world_, EcsPrefab);
    test_assert(ecs_has_pair(world, foo, EcsIsA, hello));
    test_assert(ecs_has_pair(world, foo, EcsIsA, world_));

    ecs_fini(world);
}

void Eval_auto_override_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    LINE "Prefab Foo {"
    LINE "  auto_override | Tag"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_has_id(world, foo, EcsPrefab);
    test_assert(ecs_has_id(world, foo, ECS_AUTO_OVERRIDE | Tag));
    test_assert(!ecs_has(world, foo, Tag));

    ecs_fini(world);
}

void Eval_auto_override_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    LINE "Prefab Foo {"
    LINE "  auto_override | Position: {10, 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_has_id(world, foo, EcsPrefab);
    test_assert(ecs_has_id(world, foo, ECS_AUTO_OVERRIDE | ecs_id(Position)));
    test_assert(ecs_has(world, foo, Position));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_auto_override_pair(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr =
    LINE "Prefab Foo {"
    LINE "  auto_override | (Rel, Tgt)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_has_id(world, foo, EcsPrefab);
    test_assert(ecs_has_id(world, foo, ECS_AUTO_OVERRIDE | ecs_pair(Rel, Tgt)));
    test_assert(!ecs_has_pair(world, foo, Rel, Tgt));

    ecs_fini(world);
}

void Eval_auto_override_pair_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ECS_TAG(world, Tgt);

    const char *expr =
    LINE "Prefab Foo {"
    LINE "  auto_override | (Position, Tgt): {10, 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_has_id(world, foo, EcsPrefab);
    test_assert(ecs_has_id(world, foo, ECS_AUTO_OVERRIDE | ecs_pair_t(Position, Tgt)));
    test_assert(ecs_has_pair(world, foo, ecs_id(Position), Tgt));

    const Position *p = ecs_get_pair(world, foo, Position, Tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_lowercase_prefab_kind(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "prefab Foo {"
    LINE "  Tag"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    
    test_assert(ecs_lookup(world, "prefab") == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, EcsPrefab));
    test_assert(ecs_has_id(world, foo, Tag));

    ecs_fini(world);
}

void Eval_assign_component_to_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "const pos = e[Position]"
    LINE "foo {"
    LINE "  Position: {pos.y, pos.x}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 10);

    ecs_fini(world);
}

void Eval_assign_component_member_to_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "const px = e[Position].x"
    LINE "const py = e[Position].y"
    LINE ""
    LINE "foo {"
    LINE "  Position: {py, px}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 10);

    ecs_fini(world);
}

void Eval_const_w_component_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "const pos = e[Position]"
    LINE "foo {"
    LINE "  Position: pos"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_const_w_component_expr_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "parent {"
    LINE "  const pos = e[Position]"
    LINE "  foo {"
    LINE "    Position: pos"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_const_w_component_expr_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "module parent"
    LINE "const pos = e[Position]"
    LINE "foo {"
    LINE "  Position: pos"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_const_w_component_in_scope_expr_in_scope(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position", .parent = parent }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "parent {"
    LINE "  const pos = e[Position]"
    LINE "  foo {"
    LINE "    Position: pos"
    LINE "  }"
    LINE "}";

    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "unresolved reference 'Position'") != NULL);
    ecs_os_free(result.error);

    test_assert(ecs_lookup(world, "parent.foo") == 0);

    ecs_fini(world);
}

void Eval_const_w_component_in_scope_expr_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position", .parent = parent }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "module parent"
    LINE "const pos = e[Position]"
    LINE "foo {"
    LINE "  Position: pos"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_const_w_component_and_entity_in_scope_expr_in_scope(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position", .parent = parent }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e", .parent = parent });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "parent {"
    LINE "  const pos = e[Position]"
    LINE "  foo {"
    LINE "    Position: pos"
    LINE "  }"
    LINE "}";

    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "unresolved reference") != NULL);
    ecs_os_free(result.error);

    test_assert(ecs_lookup(world, "parent.foo") == 0);

    ecs_fini(world);
}

void Eval_const_w_component_and_entity_in_scope_expr_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position", .parent = parent }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e", .parent = parent });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "module parent"
    LINE "const pos = e[Position]"
    LINE "foo {"
    LINE "  Position: pos"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_path_tag_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Hello.World" });
    test_assert(tag != 0);

    const char *expr =
    HEAD "parent {"
    LINE "  foo {"
    LINE "    Hello.World"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "parent.Hello.World") == 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has_id(world, foo, tag));

    ecs_fini(world);
}

void Eval_path_tag_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Hello.World" });
    test_assert(tag != 0);

    const char *expr =
    HEAD "module parent"
    LINE "foo {"
    LINE "  Hello.World"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "parent.Hello.World") == 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has_id(world, foo, tag));

    ecs_fini(world);
}

void Eval_path_tag_in_module_w_module_name(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module foo"
    LINE "Bar {}"
    LINE "e {"
    LINE "  foo.Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tag = ecs_lookup(world, "foo.Bar");
    test_assert(tag != 0);

    ecs_entity_t e = ecs_lookup(world, "foo.e");
    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, tag));

    ecs_fini(world);
}

void Eval_path_tag_in_nested_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Hello.World" });
    test_assert(tag != 0);

    const char *expr =
    HEAD "Hello {"
    LINE "  parent {"
    LINE "    foo {"
    LINE "      Hello.World"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "parent.Hello.World") == 0);

    ecs_entity_t foo = ecs_lookup(world, "Hello.parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has_id(world, foo, tag));

    ecs_fini(world);
}

void Eval_path_tag_in_nested_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Hello.World" });
    test_assert(tag != 0);

    const char *expr =
    HEAD "module Hello.parent"
    LINE "foo {"
    LINE "  Hello.World"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Hello.parent.Hello") == 0);
    test_assert(ecs_lookup(world, "Hello.parent.Hello.World") == 0);

    ecs_entity_t foo = ecs_lookup(world, "Hello.parent.foo");
    test_assert(foo != 0);

    test_assert(ecs_has_id(world, foo, tag));

    ecs_fini(world);
}

void Eval_dont_inherit_script_pair(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "Bar {}"
    LINE "prefab Foo {"
    LINE "  Bar"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(foo != 0);
    test_assert(bar != 0);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, foo);

    test_assert(ecs_has_pair(world, foo, ecs_id(EcsScript), s));
    test_assert(ecs_has_pair(world, bar, ecs_id(EcsScript), s));
    test_assert(!ecs_has_pair(world, e, ecs_id(EcsScript), s));
    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Eval_update_script_w_prefab_child(void) {
    ecs_world_t *world = ecs_init();

    const char *expr_a =
    HEAD "@tree ChildOf"
    LINE "prefab Parent {"
    LINE "  A {}"
    LINE "}";

    const char *expr_b =
    HEAD "@tree ChildOf"
    LINE "prefab Parent {"
    LINE "  B {}"
    LINE "}";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr_a
    });
    test_assert(script != 0);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    test_assert(parent != 0);
    test_assert(ecs_has_id(world, parent, EcsPrefab));

    ecs_entity_t prefab_a = ecs_lookup_child(world, parent, "A");
    test_assert(prefab_a != 0);
    test_assert(ecs_has_id(world, prefab_a, EcsPrefab));

    test_assert(ecs_script_update(world, script, 0, expr_b) == 0);

    parent = ecs_lookup(world, "Parent");
    test_assert(parent != 0);
    test_assert(ecs_lookup_child(world, parent, "A") == 0);

    ecs_entity_t prefab_b = ecs_lookup_child(world, parent, "B");
    test_assert(prefab_b != 0);
    test_assert(ecs_has_id(world, prefab_b, EcsPrefab));

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, parent);
    test_assert(instance != 0);

    ecs_entity_t instance_b = ecs_lookup_child(world, instance, "B");
    test_assert(instance_b != 0);
    test_assert(ecs_lookup_child(world, instance, "A") == 0);

    int32_t child_count = 0;
    ecs_iter_t it = ecs_children(world, instance);
    while (ecs_children_next(&it)) {
        child_count += it.count;
        for (int32_t i = 0; i < it.count; i ++) {
            test_uint(it.entities[i], instance_b);
        }
    }

    test_int(child_count, 1);

    ecs_fini(world);
}

void Eval_update_script_w_anonymous(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "_ { Position: {x: 10, y: 20} }"
    });
    test_assert(s != 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_script_update(world, s, 0, "_ { Position: {x: 30, y: 40} }");

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_fini(world);
}

void Eval_update_script_w_anonymous_paren(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "Position(x: 10, y: 20)"
    });
    test_assert(s != 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_script_update(world, s, 0, "Position(x: 30, y: 40)");

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_fini(world);
}

void Eval_clear_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "e { Position: {x: 10, y: 20} }"
    });
    test_assert(s != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        test_uint(e, it.entities[0]);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_script_clear(world, s, 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_fini(world);
}

void Eval_clear_script_w_anonymous(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "_ { Position: {x: 10, y: 20} }"
    });
    test_assert(s != 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_script_clear(world, s, 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_fini(world);
}

void Eval_clear_script_w_anonymous_paren(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "Position(x: 10, y: 20)"
    });
    test_assert(s != 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(true, ecs_each_next(&it));
        test_int(1, it.count);
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_script_clear(world, s, 0);

    {
        ecs_iter_t it = ecs_each(world, Position);
        test_bool(false, ecs_each_next(&it));
    }

    ecs_fini(world);
}

void Eval_partial_assign(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "Position foo(x: 10); Position foo(y: 20)"
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 20);

    ecs_fini(world);
}

typedef struct Strings {
    char *a;
    char *b;
} Strings;

ECS_CTOR(Strings, ptr, {
    ptr->a = NULL;
    ptr->b = NULL;
})

ECS_DTOR(Strings, ptr, {
    ecs_os_free(ptr->a);
    ecs_os_free(ptr->b);
})

ECS_MOVE(Strings, dst, src, {
    ecs_os_free(dst->a);
    ecs_os_free(dst->b);
    dst->a = src->a;
    dst->b = src->b;
    src->a = NULL;
    src->b = NULL;
})

ECS_COPY(Strings, dst, src, {
    ecs_os_free(dst->a);
    ecs_os_free(dst->b);
    dst->a = ecs_os_strdup(src->a);
    dst->b = ecs_os_strdup(src->b);
})

void Eval_partial_assign_nontrivial(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Strings);

    ecs_set_hooks(world, Strings, {
        .ctor = ecs_ctor(Strings),
        .dtor = ecs_dtor(Strings),
        .move = ecs_move(Strings),
        .copy = ecs_copy(Strings)
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "Strings foo(a: \"hello\", b: \"world\"); Strings foo(b: \"bar\")"
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    
    const Strings *p = ecs_get(world, foo, Strings);
    test_assert(p != NULL);
    test_str(p->a, NULL);
    test_str(p->b, "bar");

    ecs_fini(world);
}

void Eval_partial_assign_with(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "with Position(x: 10) {"
    LINE "  with Position(y: 20) {"
    LINE "     foo {}"
    LINE "  }"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_partial_assign_nontrivial_with(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Strings);

    ecs_set_hooks(world, Strings, {
        .ctor = ecs_ctor(Strings),
        .dtor = ecs_dtor(Strings),
        .move = ecs_move(Strings),
        .copy = ecs_copy(Strings)
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "with Strings(a: \"hello\", b: \"world\") {"
    LINE "  with Strings(b: \"bar\") {"
    LINE "     foo {}"
    LINE "     bar {}"
    LINE "  }"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    {
        ecs_entity_t e = ecs_lookup(world, "foo");
        test_assert(e != 0);
        
        const Strings *p = ecs_get(world, e, Strings);
        test_assert(p != NULL);
        test_str(p->a, NULL);
        test_str(p->b, "bar");
    }
    {
        ecs_entity_t e = ecs_lookup(world, "bar");
        test_assert(e != 0);
        
        const Strings *p = ecs_get(world, e, Strings);
        test_assert(p != NULL);
        test_str(p->a, NULL);
        test_str(p->b, "bar");
    }

    ecs_fini(world);
}

typedef struct LargeArray {
    int8_t values[1000];
} LargeArray;

void Eval_partial_assign_with_large_array(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, LargeArray);

    ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "LargeArray"}),
        .members = {
            {"values", ecs_id(ecs_i8_t), .count = 1000}
        }
    });

    const char *expr =
    HEAD "with LargeArray(values: [1, 2, 3]) {"
    LINE "  foo {}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    
    const LargeArray *p = ecs_get(world, foo, LargeArray);
    test_assert(p != NULL);
    test_int(p->values[0], 1);
    test_int(p->values[1], 2);
    test_int(p->values[2], 3);
    for (int i = 3; i < 1000; i ++) {
        test_int(p->values[i], 0);
    }

    ecs_fini(world);
}

void Eval_partial_assign_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "foo { Position = {y: 30} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Eval_partial_assign_to_new(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position = {y: 30} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_partial_assign_to_existing_nontrivial(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Strings);

    ecs_set_hooks(world, Strings, {
        .ctor = ecs_ctor(Strings),
        .dtor = ecs_dtor(Strings),
        .move = ecs_move(Strings),
        .copy = ecs_copy(Strings)
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "foo { Strings: {a: \"hello\", b: \"world\"} }"
    LINE "foo { Strings = {b: \"bar\"} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Strings *p = ecs_get(world, foo, Strings);
    test_assert(p != NULL);
    test_str(p->a, "hello");
    test_str(p->b, "bar");

    ecs_fini(world);
}

void Eval_partial_assign_to_new_nontrivial(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Strings);

    ecs_set_hooks(world, Strings, {
        .ctor = ecs_ctor(Strings),
        .dtor = ecs_dtor(Strings),
        .move = ecs_move(Strings),
        .copy = ecs_copy(Strings)
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "foo { Strings = {b: \"bar\"} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_partial_assign_to_existing_w_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "const v = 30"
    LINE "foo { Position = {y: v} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Eval_full_assign_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "foo { Position: {30, 40} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_fini(world);
}

void Eval_full_assign_fewer_elems_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "foo { Position: {30} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Eval_full_assign_fewer_elems_w_var_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "const v = 30"
    LINE "foo { Position: {v} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Eval_full_assign_fewer_elems_w_expr_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "bar { Position: {30, 40} }"
    LINE "foo { Position: {bar[Position].x} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Eval_partial_assign_to_existing_w_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "bar { Position: {30, 40} }"
    LINE "foo { Position = {y: bar[Position].x} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Eval_full_assign_empty_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "foo { Position: {} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Eval_partial_assign_paren_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "foo { Position: {10, 20} }"
    LINE "Position foo(y: 30)";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Eval_partial_assign_to_existing_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t eats = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Eats" }),
        .members = {
            {"amount", ecs_id(ecs_f32_t)},
            {"quality", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t apples = ecs_entity(world, { .name = "Apples" });

    const char *expr =
    HEAD "foo { (Eats, Apples): {amount: 10, quality: 20} }"
    LINE "foo { (Eats, Apples) = {quality: 30} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get_id(world, foo, ecs_pair(eats, apples));
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Eval_partial_assign_nested_to_existing(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", ecs_id(Position)},
            {"stop", ecs_id(Position)}
        }
    });

    const char *expr =
    HEAD "foo { Line: {{1, 2}, {3, 4}} }"
    LINE "foo { Line = {start: {y: 10}} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_entity_t line = ecs_lookup(world, "Line");
    test_assert(line != 0);

    const Position *p = ecs_get_id(world, foo, line);
    test_assert(p != NULL);
    test_int(p[0].x, 1);
    test_int(p[0].y, 10);
    test_int(p[1].x, 3);
    test_int(p[1].y, 4);

    ecs_fini(world);
}

void Eval_partial_assign_to_inherited(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    const char *expr =
    HEAD "prefab base { Position: {1, 2} }"
    LINE "inst : base { Position = {y: 10} }";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 10);

    ecs_fini(world);
}

void Eval_non_trivial_var_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Strings);

    ecs_set_hooks(world, Strings, {
        .ctor = ecs_ctor(Strings),
        .dtor = ecs_dtor(Strings),
        .move = ecs_move(Strings),
        .copy = ecs_copy(Strings)
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "const val: Strings = {\"hello\", \"world\"}"
    LINE "foo { Strings: val }"
    LINE "bar { Strings: val }"
    LINE "";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    {
        ecs_entity_t e = ecs_lookup(world, "foo");
        test_assert(e != 0);
        
        const Strings *p = ecs_get(world, e, Strings);
        test_assert(p != NULL);
        test_str(p->a, "hello");
        test_str(p->b, "world");
    }
    {
        ecs_entity_t e = ecs_lookup(world, "bar");
        test_assert(e != 0);
        
        const Strings *p = ecs_get(world, e, Strings);
        test_assert(p != NULL);
        test_str(p->a, "hello");
        test_str(p->b, "world");
    }

    ecs_fini(world);
}

void Eval_update_template_w_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Foo {}"
    LINE
    LINE "template Bar {"
    LINE "  Foo"
    LINE "}"
    LINE
    LINE "Bar e()";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    test_assert(ecs_script_update(world, s, 0, expr) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

static void func_sqr(
    const ecs_function_ctx_t *ctx,
    int argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    int32_t v = *(int32_t*)argv[0].ptr;
    *(int32_t*)result->ptr = v * v;
}

void Eval_assign_call_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_function(world, {
        .name = "sqr",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ "x", ecs_id(ecs_i32_t) }},
        .callback = func_sqr,
    });

    const char *expr =
    HEAD "Foo { Position: {sqr(2), sqr(3)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);

    test_int(ptr->x, 4);
    test_int(ptr->y, 9);

    ecs_fini(world);
}

void Eval_assign_call_scoped_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });

    ecs_function(world, {
        .name = "sqr",
        .parent = parent,
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ "x", ecs_id(ecs_i32_t) }},
        .callback = func_sqr,
    });

    const char *expr =
    HEAD "Foo { Position: {parent.sqr(2), parent.sqr(3)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);

    test_int(ptr->x, 4);
    test_int(ptr->y, 9);

    ecs_fini(world);
}

void Eval_assign_call_scoped_func_w_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });

    ecs_function(world, {
        .name = "sqr",
        .parent = parent,
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ "x", ecs_id(ecs_i32_t) }},
        .callback = func_sqr,
    });

    const char *expr =
    HEAD "using parent"
    LINE "Foo { Position: {sqr(2), sqr(3)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Position));

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);

    test_int(ptr->x, 4);
    test_int(ptr->y, 9);

    ecs_fini(world);
}

void Eval_eval_w_runtime(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_script_runtime_t *rt = ecs_script_runtime_new();
    ecs_script_eval_desc_t desc = { .ir = ir_enabled, .runtime = rt };

    const char *expr =
    LINE "e { Position: {10, 20} }";

    ecs_script_t *s = ecs_script_parse(world, NULL, expr, &desc, NULL);
    test_assert(s != NULL);

    {
        test_int(0, ecs_script_eval(s, &desc, NULL));
        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        Position *p = ecs_get_mut(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        p->x = 0;
        p->y = 0;
    }

    {
        test_int(0, ecs_script_eval(s, &desc, NULL));
        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_script_runtime_free(rt);
    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_component_in_entity_in_with_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {}"
    LINE "with Foo {"
    LINE "  e {"
    LINE "    Position: {10, 20}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_entity_w_string_name(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "\"e\" { }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_fini(world);
}

void Eval_entity_w_interpolated_name(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "\"e_{10 + 20}\" { }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);

    ecs_fini(world);
}

void Eval_entity_w_interpolated_name_w_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const i = 10"
    LINE "\"e_{i + 20}\" { }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);

    ecs_fini(world);
}

void Eval_entity_w_string_name_w_inherit(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "\"e_{10 + 20}\" : Foo";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_entity_w_string_name_w_inherit_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "\"e_{10 + 20}\" : Foo { }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, EcsIsA, Foo));

    ecs_fini(world);
}

void Eval_entity_w_string_name_w_kind(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position \"e_{10 + 20}\"";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Eval_entity_w_string_name_w_kind_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position \"e_{10 + 20}\"(10, 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_entity_w_string_name_w_kind_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position \"e_{10 + 20}\" { }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Eval_entity_w_string_name_w_kind_value_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Position \"e_{10 + 20}\"(10, 20) { }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_30");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_entity_w_interpolated_name_w_var_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "parent {"
    LINE "  const i = 10"
    LINE "  \"e_{i + 20}\" { }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "parent.e_30");
    test_assert(e != 0);

    ecs_fini(world);
}

void Eval_for_range(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in 0..3 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, i * 2}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    ecs_entity_t e_2 = ecs_lookup(world, "e_2");
    ecs_entity_t e_3 = ecs_lookup(world, "e_3");

    test_assert(e_0 != 0);
    test_assert(e_1 != 0);
    test_assert(e_2 != 0);
    test_assert(e_3 == 0);

    {
        const Position *p = ecs_get(world, e_0, Position);
        test_assert(p != NULL);
        test_int(p->x, 0);
        test_int(p->y, 0);
    }

    {
        const Position *p = ecs_get(world, e_1, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    {
        const Position *p = ecs_get(world, e_2, Position);
        test_assert(p != NULL);
        test_int(p->x, 2);
        test_int(p->y, 4);
    }

    ecs_fini(world);
}

void Eval_for_range_vars(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x = 0"
    LINE "const y = 3"
    LINE "for i in x..y {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, i * 2}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    ecs_entity_t e_2 = ecs_lookup(world, "e_2");
    ecs_entity_t e_3 = ecs_lookup(world, "e_3");

    test_assert(e_0 != 0);
    test_assert(e_1 != 0);
    test_assert(e_2 != 0);
    test_assert(e_3 == 0);

    {
        const Position *p = ecs_get(world, e_0, Position);
        test_assert(p != NULL);
        test_int(p->x, 0);
        test_int(p->y, 0);
    }

    {
        const Position *p = ecs_get(world, e_1, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    {
        const Position *p = ecs_get(world, e_2, Position);
        test_assert(p != NULL);
        test_int(p->x, 2);
        test_int(p->y, 4);
    }

    ecs_fini(world);
}

void Eval_for_range_1_4(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in 1..4 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, i * 2}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    ecs_entity_t e_2 = ecs_lookup(world, "e_2");
    ecs_entity_t e_3 = ecs_lookup(world, "e_3");
    ecs_entity_t e_4 = ecs_lookup(world, "e_4");

    test_assert(e_0 == 0);
    test_assert(e_1 != 0);
    test_assert(e_2 != 0);
    test_assert(e_3 != 0);
    test_assert(e_4 == 0);

    {
        const Position *p = ecs_get(world, e_1, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    {
        const Position *p = ecs_get(world, e_2, Position);
        test_assert(p != NULL);
        test_int(p->x, 2);
        test_int(p->y, 4);
    }

    {
        const Position *p = ecs_get(world, e_3, Position);
        test_assert(p != NULL);
        test_int(p->x, 3);
        test_int(p->y, 6);
    }

    ecs_fini(world);
}

void Eval_for_range_min_1_2(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in -1..2 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, i * 2}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_min_1 = ecs_lookup(world, "e_-1");
    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    ecs_entity_t e_2 = ecs_lookup(world, "e_2");

    test_assert(e_min_1 != 0);
    test_assert(e_0 != 0);
    test_assert(e_1 != 0);
    test_assert(e_2 == 0);

    {
        const Position *p = ecs_get(world, e_min_1, Position);
        test_assert(p != NULL);
        test_int(p->x, -1);
        test_int(p->y, -2);
    }

    {
        const Position *p = ecs_get(world, e_0, Position);
        test_assert(p != NULL);
        test_int(p->x, 0);
        test_int(p->y, 0);
    }

    {
        const Position *p = ecs_get(world, e_1, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Eval_for_range_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..2"
    LINE "{"
    LINE "  \"e_{$i}\" {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);

    ecs_fini(world);
}

void Eval_variable_assign_self(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "const v = v"
    LINE ""
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

static void func_is_component(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    test_int(argc, 1);
    test_assert(argv != NULL);

    *(bool*)result->ptr = (*(ecs_entity_t*)argv[0].ptr) == ecs_id(EcsComponent);
}

void Eval_func_w_entity_arg(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, True);
    ECS_TAG(world, False);

    ecs_function(world, {
        .name = "is_component",
        .return_type = ecs_id(ecs_bool_t),
        .params = {
            { "a", ecs_id(ecs_entity_t) }
        },
        .callback = func_is_component
    });

    const char *expr =
    HEAD "e {"
    LINE "  (bool, True): {is_component(flecs.core.Component)}"
    LINE "  (bool, False): {is_component(flecs.core.Relationship)}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, True);
        test_assert(v != NULL);
        test_bool(*v, true);
    }
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, False);
        test_assert(v != NULL);
        test_bool(*v, false);
    }

    ecs_fini(world);
}

void Eval_func_w_entity_arg_w_using(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, True);
    ECS_TAG(world, False);

    ecs_function(world, {
        .name = "is_component",
        .return_type = ecs_id(ecs_bool_t),
        .params = {
            { "a", ecs_id(ecs_entity_t) }
        },
        .callback = func_is_component
    });

    const char *expr =
    HEAD "using flecs"
    LINE "e {"
    LINE "  (bool, True): {is_component(core.Component)}"
    LINE "  (bool, False): {is_component(core.Relationship)}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, True);
        test_assert(v != NULL);
        test_bool(*v, true);
    }
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, False);
        test_assert(v != NULL);
        test_bool(*v, false);
    }

    ecs_fini(world);
}

void Eval_method_w_entity_arg(void) {
   ecs_world_t *world = ecs_init();

    ECS_TAG(world, True);
    ECS_TAG(world, False);

    const char *expr =
    HEAD "e {"
    LINE "  (bool, True): {flecs.core.Component.has(flecs.core.Component)}"
    LINE "  (bool, False): {flecs.core.Component.has(flecs.core.Relationship)}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, True);
        test_assert(v != NULL);
        test_bool(*v, true);
    }
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, False);
        test_assert(v != NULL);
        test_bool(*v, false);
    }

    ecs_fini(world);
}

void Eval_method_w_entity_arg_w_using(void) {
   ecs_world_t *world = ecs_init();

    ECS_TAG(world, True);
    ECS_TAG(world, False);

    const char *expr =
    HEAD "using flecs"
    LINE "e {"
    LINE "  (bool, True): {core.Component.has(core.Component)}"
    LINE "  (bool, False): {core.Component.has(core.Relationship)}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, True);
        test_assert(v != NULL);
        test_bool(*v, true);
    }
    {
        const bool *v = ecs_get_pair(world, e, ecs_bool_t, False);
        test_assert(v != NULL);
        test_bool(*v, false);
    }

    ecs_fini(world);
}

void Eval_assign_id(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_id_t value;
    } Id;

    ecs_entity_t ecs_id(Id) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Id"}),
        .members = {
            {"value", ecs_id(ecs_id_t)}
        }
    });

    const char *expr =
    HEAD "Foo { Id: {flecs.core.Component} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Id));

    const Id *ptr = ecs_get(world, foo, Id);
    test_assert(ptr != NULL);

    test_int(ptr->value, ecs_id(EcsComponent));

    ecs_fini(world);
}

void Eval_assign_id_w_using(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_id_t value;
    } Id;

    ecs_entity_t ecs_id(Id) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Id"}),
        .members = {
            {"value", ecs_id(ecs_id_t)}
        }
    });

    const char *expr =
    HEAD "using flecs"
    LINE "Foo { Id: {core.Component} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");

    test_assert(foo != 0);

    test_assert(ecs_has(world, foo, Id));

    const Id *ptr = ecs_get(world, foo, Id);
    test_assert(ptr != NULL);

    test_int(ptr->value, ecs_id(EcsComponent));

    ecs_fini(world);
}

void Eval_const_assign_empty_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x = {}"
    LINE;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_const_assign_empty_collection_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x = []"
    LINE;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_const_i32_assign_empty_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x: i32 = {}"
    LINE;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_const_i32_assign_empty_collection_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x: i32 = []"
    LINE;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_unknown_annotation(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "@unknown_annotation 1\ne {}", &ir_desc, NULL) != 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "@tree Bogus\ne2 {}", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_custom_annotation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "@Save"
    LINE "foo {}"
    LINE "@Save bar {}"
    LINE "baz {}";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t save = ecs_lookup(world, "Save");
    test_assert(save != 0);
    test_assert(ecs_has_id(world, ecs_lookup(world, "foo"), save));
    test_assert(ecs_has_id(world, ecs_lookup(world, "bar"), save));
    test_assert(!ecs_has_id(world, ecs_lookup(world, "baz"), save));

    ecs_fini(world);
}

void Eval_custom_annotation_w_value(void) {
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
    HEAD "const v = 20"
    LINE "@Position(x: 10, y: $v) // comment"
    LINE "foo {}";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    const Position *p = ecs_get(world, ecs_lookup(world, "foo"), Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_custom_annotation_mixed(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "Config {}"
    LINE "Base {}"
    LINE "@Save"
    LINE "@brief A description"
    LINE ""
    LINE "@Config"
    LINE "foo : Base { child {} }";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    ecs_entity_t child = ecs_lookup(world, "foo.child");
    ecs_entity_t save = ecs_lookup(world, "Save");
    ecs_entity_t config = ecs_lookup(world, "Config");
    test_assert(foo != 0);
    test_assert(child != 0);
    test_assert(ecs_has_id(world, foo, save));
    test_assert(ecs_has_id(world, foo, config));
    test_assert(ecs_has_pair(world, foo, EcsIsA, ecs_lookup(world, "Base")));
    test_str(ecs_doc_get_brief(world, foo), "A description");
    test_assert(!ecs_has_id(world, child, save));

    ecs_fini(world);
}

void Eval_custom_annotation_on_template(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "@Save"
    LINE "template Tree {"
    LINE "  prop height = 10"
    LINE "}"
    LINE "Tree foo()";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t save = ecs_lookup(world, "Save");
    test_assert(ecs_has_id(world, ecs_lookup(world, "foo"), save));
    test_assert(!ecs_has_id(world, ecs_lookup(world, "Tree"), save));

    ecs_fini(world);
}

void Eval_custom_annotation_on_struct_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "Config {}"
    LINE "struct Sync(rate: f32)"
    LINE "@Config"
    LINE "struct Health("
    LINE "  @Save @Sync(rate: 10) value: f32"
    LINE "  @Config"
    LINE "  max: {f32, count: 2},"
    LINE "  shown: f32"
    LINE ")"
    LINE "foo { Health: {10, [20, 30], 40} }";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t save = ecs_lookup(world, "Save");
    ecs_entity_t config = ecs_lookup(world, "Config");
    ecs_entity_t sync = ecs_lookup(world, "Sync");
    ecs_entity_t health = ecs_lookup(world, "Health");
    test_assert(!ecs_has_id(world, health, save));
    test_assert(ecs_has_id(world, health, config));

    const EcsStruct *st = ecs_get(world, health, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 3);
    const ecs_member_t *m = ecs_vec_first(&st->members);
    test_str(m[0].name, "value");
    test_int(m[0].offset, 0);
    test_assert(ecs_has_id(world, m[0].member, save));
    test_assert(!ecs_has_id(world, m[0].member, config));
    test_assert(ecs_has_id(world, m[0].member, sync));
    test_int(*(const float*)ecs_get_id(world, m[0].member, sync), 10);
    test_str(m[1].name, "max");
    test_int(m[1].offset, 4);
    test_int(m[1].count, 2);
    test_assert(!ecs_has_id(world, m[1].member, save));
    test_assert(ecs_has_id(world, m[1].member, config));
    test_str(m[2].name, "shown");
    test_int(m[2].offset, 12);
    test_assert(!ecs_has_id(world, m[2].member, save));
    test_assert(!ecs_has_id(world, m[2].member, config));

    ecs_fini(world);
}

void Eval_custom_annotation_update_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t save = ecs_entity(world, { .name = "Save" });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = "@Save foo {}\nstruct Health(@Save value: f32, max: f32)" });
    test_assert(s != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(ecs_has_id(world, foo, save));
    test_assert(ecs_has_id(world, ecs_lookup(world, "Health.value"), save));
    test_assert(!ecs_has_id(world, ecs_lookup(world, "Health.max"), save));

    test_int(ecs_script_update(world, s, 0,
        "foo {}\nstruct Health(value: f32, @Save max: f32)"), 0);

    test_assert(ecs_lookup(world, "foo") == foo);
    test_assert(!ecs_has_id(world, foo, save));
    test_assert(!ecs_has_id(world, ecs_lookup(world, "Health.value"), save));
    test_assert(ecs_has_id(world, ecs_lookup(world, "Health.max"), save));

    ecs_fini(world);
}

void Eval_custom_annotation_update_struct(void) {
    /* Annotations should not change how a struct is updated */
    const char *update[] = {
        "x: f32, @Save y: f32, z: f32", "x: f32, y: f32, z: f32",
        "y: f32", "@Save y: f32, x: f32", "y: f32, x: f32",
        "@Save x: f32, @Save y: f32"
    };

    int32_t i;
    for (i = 0; i < 6; i ++) {
        ecs_world_t *world = ecs_init();
        ecs_entity_t save = ecs_entity(world, { .name = "Save" });

        ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
            .code = "@Save struct P(@Save x: f32, y: f32)\ne { P: {y: 20} }" });
        test_assert(s != 0);

        char *code = flecs_asprintf(
            "struct P(%s)\ne { P: {y: 30} }", update[i]);
        test_int(ecs_script_update(world, s, 0, code), 0);
        ecs_os_free(code);

        /* Compare with the same struct in a new world */
        ecs_world_t *ref = ecs_init();
        ecs_entity(ref, { .name = "Save" });
        code = flecs_asprintf("struct P(%s)", update[i]);
        test_int(ecs_script_run(ref, NULL, code, NULL), 0);
        ecs_os_free(code);

        ecs_entity_t p = ecs_lookup(world, "P");
        ecs_entity_t ref_p = ecs_lookup(ref, "P");
        const EcsStruct *st = ecs_get(world, p, EcsStruct);
        const EcsStruct *ref_st = ecs_get(ref, ref_p, EcsStruct);
        test_assert(st != NULL);
        test_int(ecs_get(world, p, EcsComponent)->size,
            ecs_get(ref, ref_p, EcsComponent)->size);
        test_int(ecs_vec_count(&st->members), ecs_vec_count(&ref_st->members));
        test_assert(!ecs_has_id(world, p, save));

        const ecs_member_t *m = ecs_vec_first(&st->members);
        const ecs_member_t *ref_m = ecs_vec_first(&ref_st->members);
        ecs_entity_t e = ecs_lookup(world, "e");
        int32_t j;
        for (j = 0; j < ecs_vec_count(&st->members); j ++) {
            test_str(m[j].name, ref_m[j].name);
            test_int(m[j].offset, ref_m[j].offset);
            test_bool(ecs_has_id(world, m[j].member, save),
                ecs_has_id(ref, ref_m[j].member, ecs_lookup(ref, "Save")));
            if (!ecs_os_strcmp(m[j].name, "y")) {
                const void *ptr = ecs_get_id(world, e, p);
                test_assert(ptr != NULL);
                test_int(*(const float*)ECS_OFFSET(ptr, m[j].offset), 30);
            }
        }

        ecs_fini(ref);
        ecs_fini(world);
    }
}

void Eval_custom_annotation_on_function(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Save {}"
    LINE "struct Sync(rate: f32)"
    LINE "@brief First"
    LINE "@Save @Sync(rate: 10)"
    LINE "fn a(x: i32) -> i32 { x + 1 }"
    LINE "@Save"
    LINE "@name Second"
    LINE "@brief Hello"
    LINE "fn b(x: i32) -> i32 { a(x) + 1 }"
    LINE "@brief Third"
    LINE "fn c(x: i32) -> i32 { b(x) + 1 }"
    LINE "parent {"
    LINE "  @Save fn d(x: i32) -> i32 { x + 10 }"
    LINE "}"
    LINE "struct Value(x: i32)"
    LINE "e { Value: {c(10) + parent.d(10)} }";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t save = ecs_lookup(world, "Save");
    ecs_entity_t sync = ecs_lookup(world, "Sync");
    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    ecs_entity_t c = ecs_lookup(world, "c");
    ecs_entity_t d = ecs_lookup(world, "parent.d");
    test_assert(ecs_has(world, a, EcsScriptFunction));
    test_assert(ecs_has(world, b, EcsScriptFunction));
    test_assert(ecs_has(world, c, EcsScriptFunction));
    test_assert(ecs_has(world, d, EcsScriptFunction));

    test_assert(ecs_has_id(world, a, save));
    test_int(*(const float*)ecs_get_id(world, a, sync), 10);
    test_str(ecs_doc_get_brief(world, a), "First");
    test_assert(ecs_has_id(world, b, save));
    test_str(ecs_doc_get_name(world, b), "Second");
    test_str(ecs_doc_get_brief(world, b), "Hello");
    test_assert(!ecs_has_id(world, c, save));
    test_str(ecs_doc_get_brief(world, c), "Third");
    test_assert(ecs_has_id(world, d, save));
    test_assert(!ecs_has_id(world, ecs_lookup(world, "parent"), save));

    const int32_t *v = ecs_get_id(
        world, ecs_lookup(world, "e"), ecs_lookup(world, "Value"));
    test_assert(v != NULL);
    test_int(*v, 33);

    ecs_fini(world);
}

void Eval_custom_annotation_update_function(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t save = ecs_entity(world, { .name = "Save" });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled, .code =
        "struct Value(x: i32)\n"
        "@Save fn f(x: i32) -> i32 { x + 1 }\n"
        "@brief Hello\nfn g(x: i32) -> i32 { x + 1 }\n"
        "e { Value: {f(10) + g(10)} }" });
    test_assert(s != 0);
    test_assert(ecs_has_id(world, ecs_lookup(world, "f"), save));
    test_str(ecs_doc_get_brief(world, ecs_lookup(world, "g")), "Hello");

    /* Change body and parameters */
    test_int(ecs_script_update(world, s, 0,
        "struct Value(x: i32)\n"
        "@Save fn f(x: i32, y: i32) -> i32 { x + y }\n"
        "@Save fn g(x: i32) -> i32 { x + 2 }\n"
        "e { Value: {f(10, 20) + g(10)} }"), 0);
    test_assert(ecs_has_id(world, ecs_lookup(world, "f"), save));
    test_assert(ecs_has_id(world, ecs_lookup(world, "g"), save));
    test_assert(ecs_doc_get_brief(world, ecs_lookup(world, "g")) == NULL);
    const int32_t *v = ecs_get_id(
        world, ecs_lookup(world, "e"), ecs_lookup(world, "Value"));
    test_assert(v != NULL);
    test_int(*v, 42);

    /* Remove annotations */
    test_int(ecs_script_update(world, s, 0,
        "struct Value(x: i32)\n"
        "fn f(x: i32) -> i32 { x }\n"
        "e { Value: {f(10)} }"), 0);
    test_assert(!ecs_has_id(world, ecs_lookup(world, "f"), save));
    test_assert(ecs_lookup(world, "g") == 0);
    v = ecs_get_id(world, ecs_lookup(world, "e"), ecs_lookup(world, "Value"));
    test_int(*v, 10);

    ecs_fini(world);
}

void Eval_custom_annotation_invalid(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    const char *exprs[] = {
        "@Bogus\nfoo {}",
        "struct A(@Bogus x: f32)",
        "Save {}\n@Save",
        "Save {}\n@Save\n@brief Hello",
        "Save {}\n@Save\nconst x = 10",
        "Save {}\nfoo { @Save }",
        "Save {}\nstruct B(@Save)",
        "Save {}\nstruct C(@Save f32)",
        "Save {}\nstruct D(x: {f32, @Save count: 2})",
        "@",
        "struct E(@"
    };

    int32_t i;
    for (i = 0; i < (int32_t)(sizeof(exprs) / sizeof(exprs[0])); i ++) {
        ecs_script_eval_result_t result = {0};
        test_assert(ecs_script_run_w_desc(
            world, NULL, exprs[i], &ir_desc, &result) != 0);
        test_assert(result.error != NULL);
        ecs_os_free(result.error);
    }

    ecs_fini(world);
}

typedef struct {
    int32_t _dummy_1;
    int32_t x;
    int32_t _dummy_2;
    int32_t y;
} OpaqueStruct;

static void* OpaqueStruct_member(void *ptr, const char *member) {
    OpaqueStruct *data = ptr;
    if (!strcmp(member, "x")) {
        return &data->x;
    } else if (!strcmp(member, "y")) {
        return &data->y;
    } else {
        return NULL;
    }
}

void Eval_opaque_struct_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueStruct);

    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueStruct),
        .type.as_type = s,
        .type.ensure_member = OpaqueStruct_member
    });

    const char *expr =
    HEAD "e {"
    LINE "  OpaqueStruct: {10, 20}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const OpaqueStruct *p = ecs_get(world, e, OpaqueStruct);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

typedef struct Opaque_string {
    int32_t len;
    char *value;
} Opaque_string;

static void Opaque_string_set(void *ptr, const char *value) {
    ((Opaque_string*)ptr)->value = ecs_os_strdup(value);
}

void Eval_opaque_string_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_string);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_string),
        .type.as_type = ecs_id(ecs_string_t),
        .type.assign_string = Opaque_string_set
    });

    const char *expr =
    HEAD "e {"
    LINE "  Opaque_string: {\"Hello World\"}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Opaque_string *p = ecs_get(world, e, Opaque_string);
    test_assert(p != NULL);
    test_str(p->value, "Hello World");
    
    ecs_os_free(p->value);

    ecs_fini(world);
}

void Eval_add_component_w_invalid_ctor(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    const char *expr =
    HEAD "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_add_component_pair_w_invalid_ctor(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    const char *expr =
    HEAD "e {"
    LINE "  (Position, Tgt): {10, 20}"
    LINE "}"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_add_component_as_tag_w_invalid_ctor(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    const char *expr =
    HEAD "e {"
    LINE "  Position"
    LINE "}"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_add_component_as_tag_pair_w_invalid_ctor(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_set_hooks(world, Position, {
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    const char *expr =
    HEAD "e {"
    LINE "  (Position, Tgt)"
    LINE "}"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_interpolated_name_w_nested_for_loop(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for x in 0..3 {"
    LINE "  for y in 0..2 {"
    LINE "    \"e_{x}_{y}\" {"
    LINE "      Position: {x, y}"
    LINE "    }"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e_0_0");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_int(p->x, 0);
        test_int(p->y, 0);
    }

    {
        ecs_entity_t e = ecs_lookup(world, "e_0_1");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_int(p->x, 0);
        test_int(p->y, 1);
    }

    test_assert(ecs_lookup(world, "e_0_2") == 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e_1_0");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_int(p->x, 1);
        test_int(p->y, 0);
    }

    {
        ecs_entity_t e = ecs_lookup(world, "e_1_1");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_int(p->x, 1);
        test_int(p->y, 1);
    }

    test_assert(ecs_lookup(world, "e_1_2") == 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e_2_0");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_int(p->x, 2);
        test_int(p->y, 0);
    }

    {
        ecs_entity_t e = ecs_lookup(world, "e_2_1");
        test_assert(e != 0);
        const Position *p = ecs_get(world, e, Position);
        test_int(p->x, 2);
        test_int(p->y, 1);
    }

    test_assert(ecs_lookup(world, "e_2_2") == 0);

    ecs_fini(world);
}

void Eval_interpolated_name_w_nested_for_loop_wrong_dollar_sign(void) {
    ecs_world_t *world = ecs_init();
    const char *expr =
    HEAD "for x in 0..3 {"
    LINE "  for y in 0..2 {"
    LINE "    \"e_${x}_${y}\" { }"
    LINE "  }"
    LINE "}"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_interpolated_string_as_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);

    const char *expr =
    HEAD "e {"
    LINE "  \"Tag_{10}\""
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Tag_10));

    ecs_fini(world);
}

void Eval_interpolated_string_as_relationship(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);
    ECS_TAG(world, Tgt);

    const char *expr =
    HEAD "e {"
    LINE "  (\"Tag_{10}\", Tgt)"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Tag_10, Tgt));

    ecs_fini(world);
}

void Eval_interpolated_string_as_target(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);
    ECS_TAG(world, Rel);

    const char *expr =
    HEAD "e {"
    LINE "  (Rel, \"Tag_{10}\")"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Rel, Tag_10));

    ecs_fini(world);
}

void Eval_interpolated_string_as_relationship_and_target(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);
    ECS_TAG(world, Tag_20);

    const char *expr =
    HEAD "e {"
    LINE "  (\"Tag_{10}\", \"Tag_{20}\")"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Tag_10, Tag_20));

    ecs_fini(world);
}

void Eval_interpolated_string_as_relationship_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  (\"Tag_{10}\", Position): {10, 20}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Tag_10, ecs_id(Position)));

    {
        const Position *p = ecs_get_pair_second(world, e, Tag_10, Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Eval_interpolated_string_as_target_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  (Position, \"Tag_{10}\"): {10, 20}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tag_10));

    {
        const Position *p = ecs_get_pair(world, e, Position, Tag_10);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Eval_interpolated_string_as_relationship_and_target_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_10);
    ECS_TAG(world, Tag_20);

    const char *expr =
    HEAD "e {"
    LINE "  (\"Tag_{10}\", \"Tag_{20}\"): {10, 20}"
    LINE "}"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_dynamic_interpolated_string_as_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_0);
    ECS_TAG(world, Tag_1);

    const char *expr =
    HEAD "for i in 0..2 {"
    LINE "  \"e_{i}\" {"
    LINE "    \"Tag_{i}\""
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    test_assert(e_0 != 0);
    test_assert(ecs_has(world, e_0, Tag_0));

    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    test_assert(e_1 != 0);
    test_assert(ecs_has(world, e_1, Tag_1));

    ecs_fini(world);
}

void Eval_dynamic_interpolated_string_as_relationship(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_0);
    ECS_TAG(world, Tag_1);
    ECS_TAG(world, Tgt);

    const char *expr =
    HEAD "for i in 0..2 {"
    LINE "  \"e_{i}\" {"
    LINE "    (\"Tag_{i}\", Tgt)"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    test_assert(e_0 != 0);
    test_assert(ecs_has_pair(world, e_0, Tag_0, Tgt));

    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    test_assert(e_1 != 0);
    test_assert(ecs_has_pair(world, e_1, Tag_1, Tgt));

    ecs_fini(world);
}

void Eval_dynamic_interpolated_string_as_target(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag_0);
    ECS_TAG(world, Tag_1);
    ECS_TAG(world, Rel);

    const char *expr =
    HEAD "for i in 0..2 {"
    LINE "  \"e_{i}\" {"
    LINE "    (Rel, \"Tag_{i}\")"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e_0 = ecs_lookup(world, "e_0");
    test_assert(e_0 != 0);
    test_assert(ecs_has_pair(world, e_0, Rel, Tag_0));

    ecs_entity_t e_1 = ecs_lookup(world, "e_1");
    test_assert(e_1 != 0);
    test_assert(ecs_has_pair(world, e_1, Rel, Tag_1));

    ecs_fini(world);
}

void Eval_assign_new_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x = new {}"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 0);

    ecs_fini(world);
}

void Eval_assign_new_w_component_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x = new {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 1);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_component_w_vars_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const a = 10"
    LINE "const b = 20"
    LINE "const x = new {"
    LINE "  Position: {a, b}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 1);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_kind_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x = new Position(10, 20)"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 1);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_name_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x = new Foo {}"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_component_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x = new Foo {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_component_w_vars_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const a = 10"
    LINE "const b = 20"
    LINE "const x = new Foo {"
    LINE "  Position: {a, b}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_kind_to_const_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x = new Position Foo(10, 20)"
    LINE ""
    LINE "e {"
    LINE "  entity: {x}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new {} }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 1);
    test_uint(ecs_get_parent(world, x), e);

    ecs_fini(world);
}

void Eval_assign_new_w_component_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new { Position: {10, 20} } }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 2);
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_component_to_entity_member_w_newlines(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  entity: {"
    LINE "    new {"
    LINE "      Position: {10, 20}"
    LINE "    }"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 2);
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_component_w_vars_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const a = 10"
    LINE "const b = 20"
    LINE "e {"
    LINE "  entity: { new { Position: {a, b} } }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 2);
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_kind_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new Position(10, 20) }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_int(ecs_get_type(world, x)->count, 2);
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_new_w_kind_in_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t vec = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Entities" }),
        .type = ecs_id(ecs_entity_t)
    });

    const char *expr =
    HEAD "e {"
    LINE "  Entities: [new Position(10, 20), new Position(30, 40)]"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_vec_t *ptr = ecs_get_id(world, e, vec);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 2);

    ecs_entity_t *entities = ecs_vec_first(ptr);

    {
        const Position *p = ecs_get(world, entities[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    {
        const Position *p = ecs_get(world, entities[1], Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Eval_new_w_kind_and_name_in_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });

    ecs_entity_t vec = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Entities" }),
        .type = ecs_id(ecs_entity_t)
    });

    const char *expr =
    HEAD "e {"
    LINE "  Entities: [new Foo bar, new Foo baz]"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_vec_t *ptr = ecs_get_id(world, e, vec);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 2);

    ecs_entity_t *entities = ecs_vec_first(ptr);
    test_str(ecs_get_name(world, entities[0]), "bar");
    test_str(ecs_get_name(world, entities[1]), "baz");
    test_assert(ecs_has_id(world, entities[0], foo));
    test_assert(ecs_has_id(world, entities[1], foo));

    ecs_fini(world);
}

void Eval_assign_new_w_name_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new Foo {} }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), e);

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_component_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new Foo { Position: {10, 20} } }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_component_w_vars_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const a = 10"
    LINE "const b = 20"
    LINE "e {"
    LINE "  entity: { new Foo { Position: {a, b} } }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_kind_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new Position Foo(10, 20) }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), e);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_assign_new_w_name_w_inheritance_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = ecs_entity(world, { .name = "base" });

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new _ : base {} }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), NULL);
    test_uint(ecs_get_parent(world, x), e);
    test_assert(ecs_has_pair(world, x, EcsIsA, base));

    ecs_fini(world);
}

void Eval_assign_new_w_inheritance_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = ecs_entity(world, { .name = "base" });

    const char *expr =
    HEAD "e {"
    LINE "  entity: { new Foo : base {} }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), e);
    test_assert(ecs_has_pair(world, x, EcsIsA, base));

    ecs_fini(world);
}

void Eval_assign_new_w_child_w_name_to_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x = new Foo {"
    LINE "  Position: {10, 20}"
    LINE "  child {"
    LINE "    Position: {30, 40}"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "child") == 0);

    ecs_entity_t x = ecs_lookup(world, "Foo");
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), 0);

    {
        const Position *p = ecs_get(world, x, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_entity_t child = ecs_lookup_child(world, x, "child");
    test_assert(child != 0);

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Eval_assign_new_w_child_w_name_to_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  entity: {"
    LINE "    new Foo {"
    LINE "      Position: {10, 20}"
    LINE "      child {"
    LINE "        Position: {30, 40}"
    LINE "      }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get(world, e, ecs_entity_t);
    test_assert(ptr != NULL);
    ecs_entity_t x = *ptr;
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");
    test_uint(ecs_get_parent(world, x), e);

    {
        const Position *p = ecs_get(world, x, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_entity_t child = ecs_lookup_child(world, x, "child");
    test_assert(child != 0);

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Eval_assign_new_to_const_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "parent {"
    LINE "  const x = new Foo {"
    LINE "    Position: {10, 20}"
    LINE "    child {"
    LINE "      Position: {30, 40}"
    LINE "    }"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "child") == 0);

    ecs_entity_t x = ecs_lookup(world, "parent.Foo");
    test_assert(x != 0);
    test_assert(ecs_is_alive(world, x));
    test_str(ecs_get_name(world, x), "Foo");

    {
        const Position *p = ecs_get(world, x, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_entity_t child = ecs_lookup_child(world, x, "child");
    test_assert(child != 0);

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Eval_assign_new_to_const_in_for(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, DockedTo);

    const char *expr = 
    HEAD "for i in 0..2 {\n"
    LINE "  const v = new \"Enterprise_{i}\" {}\n"
    LINE "\n"
    LINE "  \"Shuttle_{i}\" {\n"
    LINE "    (DockedTo, v)\n"
    LINE "  }\n"
    LINE "}\n"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e0 = ecs_lookup(world, "Enterprise_0");
    test_assert(e0 != 0);
    ecs_entity_t s0 = ecs_lookup(world, "Shuttle_0");
    test_assert(s0 != 0);
    ecs_entity_t t0 = ecs_get_target(world, s0, DockedTo, 0);
    test_assert(t0 == e0);

    ecs_entity_t e1 = ecs_lookup(world, "Enterprise_1");
    test_assert(e1 != 0);
    ecs_entity_t s1 = ecs_lookup(world, "Shuttle_1");
    test_assert(s1 != 0);
    ecs_entity_t t1 = ecs_get_target(world, s1, DockedTo, 0);
    test_assert(t1 == e1);

    ecs_fini(world);
}

void Eval_implicit_var_as_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, DockedTo);

    const char *expr = 
    HEAD "const v = new foo {}\n"
    LINE "e {\n"
    LINE "  v\n"
    LINE "}\n"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, foo));

    ecs_fini(world);
}

void Eval_implicit_var_as_relationship(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tgt);

    const char *expr = 
    HEAD "const v = new foo {}\n"
    LINE "e {\n"
    LINE "  (v, Tgt)\n"
    LINE "}\n"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has_pair(world, e, foo, Tgt));

    ecs_fini(world);
}

void Eval_implicit_var_as_target(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, DockedTo);

    const char *expr = 
    HEAD "const v = new foo {}\n"
    LINE "e {\n"
    LINE "  (DockedTo, v)\n"
    LINE "}\n"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_assert(ecs_has_pair(world, e, DockedTo, foo));

    ecs_fini(world);
}

void Eval_export_const_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v = 10"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_export_const_var_w_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v: i32 = 10"
    LINE ""
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_export_const_var_w_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "export const v: Position = {10, 20}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(Position));
    Position *p = value.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_const_var_redeclared(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v = 10"
    LINE "export const v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_export_const_var_redeclared_w_local_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 10"
    LINE "export const v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_local_const_var_redeclared_w_export_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v = 10"
    LINE "const v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_export_const_var_used_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "export const x = 10"
    LINE "export const y = 20"
    ;

    const char *expr_2 =
    HEAD "export const v: Position = {x, y}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr_1, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(Position));
    Position *p = value.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_const_var_as_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "export const v: Position = {10, 20}"
    LINE ""
    LINE "e {"
    LINE "  Position: v"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_scoped_const_var_as_component(void) {
    test_quarantine("22 Jul 2025");

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "parent {"
    LINE "  export const v: Position = {10, 20}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  parent.$v"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_const_var_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "parent {"
    LINE "  export const v: i32 = 10"
    LINE "}"
    LINE ""
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "parent.v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_export_scoped_const_var_used_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "parent {"
    LINE "  export const x = 10"
    LINE "  export const y = 20"
    LINE "}"
    ;

    const char *expr_2 =
    HEAD "export const v: Position = {parent.x, parent.y}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr_1, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(Position));
    Position *p = value.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_run_script_w_module_from_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module foo"
    LINE "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    ;

    ecs_entity_t scope = ecs_new(world);
    ecs_set_scope(world, scope);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_set_scope(world, 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup_child(world, foo, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_run_script_w_nested_module_from_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module foo.bar"
    LINE "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    ;

    ecs_entity_t scope = ecs_new(world);
    ecs_set_scope(world, scope);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_set_scope(world, 0);

    ecs_entity_t foo = ecs_lookup(world, "foo.bar");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup_child(world, foo, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_run_script_w_nested_module_from_named_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module foo.bar"
    LINE "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    ;

    ecs_entity_t scope = ecs_entity(world, { .name = "scope" });
    ecs_set_scope(world, scope);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_set_scope(world, 0);

    test_assert(ecs_lookup(world, "scope.foo.bar.e") == 0);
    test_assert(ecs_lookup(world, "scope.foo.bar") == 0);
    test_assert(ecs_lookup(world, "scope.foo") == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo.bar");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup_child(world, foo, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_run_script_w_nested_module_from_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module foo.bar"
    LINE "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    ;

    ecs_entity_t scope = ecs_entity(world, { .name = "scope" });
    ecs_add_id(world, scope, EcsModule);

    ecs_set_scope(world, scope);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_set_scope(world, 0);

    test_assert(ecs_lookup(world, "scope.foo.bar.e") == 0);
    test_assert(ecs_lookup(world, "scope.foo.bar") == 0);
    test_assert(ecs_lookup(world, "scope.foo") == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo.bar");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup_child(world, foo, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_run_script_w_nested_module_from_named_scope_managed(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module foo.bar"
    LINE "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    ;

    ecs_entity_t scope = ecs_entity(world, { .name = "scope" });
    ecs_set_scope(world, scope);
    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = expr
    });
    test_assert(s != 0);
    ecs_set_scope(world, 0);

    test_assert(ecs_lookup(world, "scope.foo.bar.e") == 0);
    test_assert(ecs_lookup(world, "scope.foo.bar") == 0);
    test_assert(ecs_lookup(world, "scope.foo") == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo.bar");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup_child(world, foo, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_vector_i32_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, { 
        .entity = ecs_entity(world, { .name = "Vector" }),
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Vector: [10, 20, 30]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_vec_t *ptr = ecs_get_id(world, e, v);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 3);
    test_int(*ecs_vec_get_t(ptr, int32_t, 0), 10);
    test_int(*ecs_vec_get_t(ptr, int32_t, 1), 20);
    test_int(*ecs_vec_get_t(ptr, int32_t, 2), 30);

    ecs_fini(world);
}

void Eval_vector_string_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, { 
        .entity = ecs_entity(world, { .name = "Vector" }),
        .type = ecs_id(ecs_string_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Vector: [\"Hello\", \"World\", \"Foo\"]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_vec_t *ptr = ecs_get_id(world, e, v);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 3);
    test_str(*ecs_vec_get_t(ptr, char*, 0), "Hello");
    test_str(*ecs_vec_get_t(ptr, char*, 1), "World");
    test_str(*ecs_vec_get_t(ptr, char*, 2), "Foo");

    ecs_fini(world);
}

void Eval_vector_struct_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t v = ecs_vector(world, { 
        .entity = ecs_entity(world, { .name = "Vector" }),
        .type = ecs_id(Position) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Vector: [{10, 20}, {30, 40}, {50, 60}]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_vec_t *ptr = ecs_get_id(world, e, v);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 3);
    test_int(ecs_vec_get_t(ptr, Position, 0)->x, 10);
    test_int(ecs_vec_get_t(ptr, Position, 0)->y, 20);
    test_int(ecs_vec_get_t(ptr, Position, 1)->x, 30);
    test_int(ecs_vec_get_t(ptr, Position, 1)->y, 40);
    test_int(ecs_vec_get_t(ptr, Position, 2)->x, 50);
    test_int(ecs_vec_get_t(ptr, Position, 2)->y, 60);

    ecs_fini(world);
}

void Eval_vector_of_struct_w_array_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_f32_t x;
        ecs_u8_t color[4];
    } Rec;

    ecs_entity_t ecs_id(Rec) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rec" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"color", ecs_id(ecs_u8_t), 4}
        }
    });

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "RecVec" }),
        .type = ecs_id(Rec)
    });

    /* The same array member initializes fine on a plain struct component;
     * inside a vector element it reports "writes past end of target value". */
    const char *expr =
    HEAD "e {"
    LINE " RecVec: [{x: 1, color: [1, 2, 3, 4]}]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_vec_t *ptr = ecs_get_id(world, e, v);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 1);
    test_int(ecs_vec_get_t(ptr, Rec, 0)->x, 1);
    test_int(ecs_vec_get_t(ptr, Rec, 0)->color[0], 1);
    test_int(ecs_vec_get_t(ptr, Rec, 0)->color[1], 2);
    test_int(ecs_vec_get_t(ptr, Rec, 0)->color[2], 3);
    test_int(ecs_vec_get_t(ptr, Rec, 0)->color[3], 4);

    ecs_fini(world);
}

void Eval_vector_struct_field_in_struct_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "PositionVec" }),
        .type = ecs_id(Position)
    });

    /* Outer is a struct component that contains a vector-of-struct field. */
    typedef struct {
        ecs_f32_t scale;
        ecs_vec_t points;
    } Outer;

    ecs_entity_t ecs_id(Outer) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Outer" }),
        .members = {
            {"scale", ecs_id(ecs_f32_t)},
            {"points", v}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " Outer: { scale: 2, points: [{10, 20}, {30, 40}] }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Outer *outer = ecs_get_id(world, e, ecs_id(Outer));
    test_assert(outer != NULL);
    test_int(outer->scale, 2);
    test_int(ecs_vec_count(&outer->points), 2);
    test_int(ecs_vec_get_t(&outer->points, Position, 0)->x, 10);
    test_int(ecs_vec_get_t(&outer->points, Position, 0)->y, 20);
    test_int(ecs_vec_get_t(&outer->points, Position, 1)->x, 30);
    test_int(ecs_vec_get_t(&outer->points, Position, 1)->y, 40);

    ecs_fini(world);
}

void Eval_vector_field_in_nested_struct_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "PositionVec" }),
        .type = ecs_id(Position)
    });

    typedef struct {
        ecs_f32_t scale;
        ecs_vec_t points;
    } Inner;

    ecs_entity_t ecs_id(Inner) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Inner" }),
        .members = {
            {"scale", ecs_id(ecs_f32_t)},
            {"points", v}
        }
    });

    typedef struct {
        ecs_i32_t pad;
        Inner inner;
    } Outer;

    ecs_entity_t ecs_id(Outer) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Outer" }),
        .members = {
            {"pad", ecs_id(ecs_i32_t)},
            {"inner", ecs_id(Inner)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " Outer: { pad: 7, inner: { scale: 3, points: [{1,2},{3,4}] } }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Outer *outer = ecs_get_id(world, e, ecs_id(Outer));
    test_assert(outer != NULL);
    test_int(outer->pad, 7);
    test_int(outer->inner.scale, 3);
    test_int(ecs_vec_count(&outer->inner.points), 2);
    test_int(ecs_vec_get_t(&outer->inner.points, Position, 0)->x, 1);
    test_int(ecs_vec_get_t(&outer->inner.points, Position, 0)->y, 2);
    test_int(ecs_vec_get_t(&outer->inner.points, Position, 1)->x, 3);
    test_int(ecs_vec_get_t(&outer->inner.points, Position, 1)->y, 4);

    ecs_fini(world);
}

void Eval_vector_field_followed_by_scalar(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Vec" }),
        .type = ecs_id(ecs_i32_t)
    });

    typedef struct {
        ecs_vec_t values;
        ecs_i32_t trailing;
    } Outer;

    ecs_entity_t ecs_id(Outer) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Outer" }),
        .members = {
            {"values", v},
            {"trailing", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " Outer: { values: [10, 20, 30], trailing: 99 }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Outer *outer = ecs_get_id(world, e, ecs_id(Outer));
    test_assert(outer != NULL);
    test_int(outer->trailing, 99);
    test_int(ecs_vec_count(&outer->values), 3);
    test_int(*ecs_vec_get_t(&outer->values, ecs_i32_t, 0), 10);
    test_int(*ecs_vec_get_t(&outer->values, ecs_i32_t, 1), 20);
    test_int(*ecs_vec_get_t(&outer->values, ecs_i32_t, 2), 30);

    ecs_fini(world);
}

void Eval_two_vector_fields_in_struct_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v_i32 = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "VecI32" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t v_f32 = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "VecF32" }),
        .type = ecs_id(ecs_f32_t)
    });

    typedef struct {
        ecs_vec_t a;
        ecs_vec_t b;
    } Outer;

    ecs_entity_t ecs_id(Outer) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Outer" }),
        .members = {
            {"a", v_i32},
            {"b", v_f32}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " Outer: { a: [1, 2], b: [10.5, 20.5] }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Outer *outer = ecs_get_id(world, e, ecs_id(Outer));
    test_assert(outer != NULL);
    test_int(ecs_vec_count(&outer->a), 2);
    test_int(*ecs_vec_get_t(&outer->a, ecs_i32_t, 0), 1);
    test_int(*ecs_vec_get_t(&outer->a, ecs_i32_t, 1), 2);
    test_int(ecs_vec_count(&outer->b), 2);
    test_flt(*ecs_vec_get_t(&outer->b, ecs_f32_t, 0), 10.5);
    test_flt(*ecs_vec_get_t(&outer->b, ecs_f32_t, 1), 20.5);

    ecs_fini(world);
}

void Eval_vector_of_struct_with_vector_field(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_vec_t inner;
    } Element;

    ecs_entity_t v_i32 = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "VecI32" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t ecs_id(Element) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Element" }),
        .members = {
            {"inner", v_i32}
        }
    });

    ecs_entity_t v_elem = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "VecElement" }),
        .type = ecs_id(Element)
    });

    typedef struct {
        ecs_vec_t outer;
    } Container;

    ecs_entity_t ecs_id(Container) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Container" }),
        .members = {
            {"outer", v_elem}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " Container: { outer: [{inner: [1, 2]}, {inner: [3]}] }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Container *c = ecs_get_id(world, e, ecs_id(Container));
    test_assert(c != NULL);
    test_int(ecs_vec_count(&c->outer), 2);
    Element *e0 = ecs_vec_get_t(&c->outer, Element, 0);
    Element *e1 = ecs_vec_get_t(&c->outer, Element, 1);
    test_int(ecs_vec_count(&e0->inner), 2);
    test_int(*ecs_vec_get_t(&e0->inner, ecs_i32_t, 0), 1);
    test_int(*ecs_vec_get_t(&e0->inner, ecs_i32_t, 1), 2);
    test_int(ecs_vec_count(&e1->inner), 1);
    test_int(*ecs_vec_get_t(&e1->inner, ecs_i32_t, 0), 3);

    ecs_fini(world);
}

void Eval_vector_i32_export_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Vector" }),
        .type = ecs_id(ecs_i32_t)
    });

    const char *expr =
    HEAD "export const v: Vector = [10, 20, 30]";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "v");
    test_assert(e != 0);

    ecs_value_t value = ecs_const_var_get(world, e);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, v);

    const ecs_vec_t *ptr = value.ptr;
    test_int(ecs_vec_count(ptr), 3);
    test_int(*ecs_vec_get_t(ptr, int32_t, 0), 10);
    test_int(*ecs_vec_get_t(ptr, int32_t, 1), 20);
    test_int(*ecs_vec_get_t(ptr, int32_t, 2), 30);

    ecs_fini(world);
}

void Eval_vector_string_export_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, { 
        .entity = ecs_entity(world, { .name = "Vector" }),
        .type = ecs_id(ecs_string_t) 
    });

    const char *expr =
    HEAD "export const v: Vector = [\"Hello\", \"World\"]";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "v");
    test_assert(e != 0);

    ecs_value_t value = ecs_const_var_get(world, e);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, v);

    const ecs_vec_t *ptr = value.ptr;
    test_int(ecs_vec_count(ptr), 2);
    test_str(*ecs_vec_get_t(ptr, char*, 0), "Hello");
    test_str(*ecs_vec_get_t(ptr, char*, 1), "World");

    ecs_fini(world);
}

void Eval_vector_struct_export_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t v = ecs_vector(world, { 
        .entity = ecs_entity(world, { .name = "Vector" }),
        .type = ecs_id(Position) 
    });

    const char *expr =
    HEAD "export const v: Vector = [{10, 20}, {30, 40}]";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "v");
    test_assert(e != 0);

    ecs_value_t value = ecs_const_var_get(world, e);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, v);

    const ecs_vec_t *ptr = value.ptr;
    test_int(ecs_vec_count(ptr), 2);
    test_int(ecs_vec_get_t(ptr, Position, 0)->x, 10);
    test_int(ecs_vec_get_t(ptr, Position, 0)->y, 20);
    test_int(ecs_vec_get_t(ptr, Position, 1)->x, 30);
    test_int(ecs_vec_get_t(ptr, Position, 1)->y, 40);

    ecs_fini(world);
}

typedef struct IntVec {
    bool _dummy; // make sure type doesn't accidentally line up with ecs_vec_t 
    size_t count;
    int32_t *array;
} IntVec;

static size_t IntVec_count(const void *ptr) {
    const IntVec *data = ptr;
    return data->count;
}

static void* IntVec_ensure(void *ptr, size_t index) {
    IntVec *data = ptr;
    test_assert(data != NULL);
    if (data->count <= index) {
        data->count = index + 1;
        data->array = ecs_os_realloc_n(data->array, int32_t, data->count);
    }
    return &data->array[index];
}

static void IntVec_resize(void *ptr, size_t size) {
    IntVec *data = ptr;
    test_assert(data != NULL);
    if (data->count != size) {
        data->count = size;
        if (!data->count) {
            ecs_os_free(data->array);
            data->array = NULL;
        } else {
            data->array = ecs_os_realloc_n(data->array, int32_t, size);
        }
    }
}

void Eval_opaque_vector_i32_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_entity_t v = ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    const char *expr =
    HEAD "e {"
    LINE " IntVec: [10, 20, 30]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const IntVec *ptr = ecs_get_id(world, e, v);
    test_assert(ptr != NULL);
    test_int(ptr->count, 3);
    test_int(ptr->array[0], 10);
    test_int(ptr->array[1], 20);
    test_int(ptr->array[2], 30);

    ecs_os_free(ptr->array);

    ecs_fini(world);
}

void Eval_opaque_vector_i32_export_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    const char *expr =
    HEAD "export const v: IntVec = [10, 20, 30]";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "v");
    test_assert(e != 0);

    ecs_value_t value = ecs_const_var_get(world, e);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(IntVec));

    const IntVec *ptr = value.ptr;
    test_int(ptr->count, 3);
    test_int(ptr->array[0], 10);
    test_int(ptr->array[1], 20);
    test_int(ptr->array[2], 30);

    ecs_os_free(ptr->array);

    ecs_fini(world);
}

void Eval_pair_after_const_int(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr = 
    HEAD "e {"
    LINE "  const x = 10"
    LINE "  (Rel, Tgt)"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Eval_pair_after_const_string(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr = 
    HEAD "e {"
    LINE "  const x = \"Hello\""
    LINE "  (Rel, Tgt)"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Eval_pair_after_const_identifier(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr = 
    HEAD "e {"
    LINE "  const a = 10"
    LINE "  const b = a"
    LINE "  (Rel, Tgt)"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Eval_tree_parent(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f { }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);

    test_assert(ecs_has_pair(world, f, EcsChildOf, e));
    test_assert(ecs_has(world, f, EcsParent));

    const EcsParent *p = ecs_get(world, f, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, e);

    ecs_fini(world);
}

void Eval_tree_parent_nested(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    g {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, g, EcsParent));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    ecs_fini(world);
}

void Eval_tree_parent_nested_childof(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  @tree ChildOf"
    LINE "  f {"
    LINE "    g {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    test_assert(ecs_has_pair(world, g, EcsChildOf, f));

    ecs_fini(world);
}

void Eval_tree_childof_nested_parent(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree ChildOf"
    LINE "e {"
    LINE "  @tree Parent"
    LINE "  f {"
    LINE "    g {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);

    test_assert(ecs_has_pair(world, f, EcsChildOf, e));

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, g, EcsParent));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    ecs_fini(world);
}

void Eval_tree_parent_existing_child(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    Foo"
    LINE "  }"
    LINE "  f {"
    LINE "    Bar"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);

    test_assert(ecs_has(world, f, Foo));
    test_assert(ecs_has(world, f, Bar));

    {
        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    ecs_fini(world);
}

void Eval_tree_parent_existing_child_2(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    Foo"
    LINE "  }"
    LINE "}"
    LINE "e {"
    LINE "  f {"
    LINE "    Bar"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);

    test_assert(ecs_has(world, f, Foo));
    test_assert(ecs_has(world, f, Bar));

    {
        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    ecs_fini(world);
}

void Eval_tree_prefab_override_child(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr = 
    HEAD "@tree Parent"
    LINE "prefab p {"
    LINE "  child {"
    LINE "    Foo"
    LINE "  }"
    LINE "}"
    LINE "prefab q : p {"
    LINE "  child {"
    LINE "    Bar"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e : p {}"
    LINE "f : q {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t P = ecs_lookup(world, "p");
    test_assert(P != 0);

    ecs_entity_t P_child = ecs_lookup_child(world, P, "child");
    test_assert(P_child != 0);
    test_assert(ecs_has(world, P_child, Foo));
    test_assert(!ecs_has(world, P_child, Bar));

    ecs_entity_t Q = ecs_lookup(world, "q");
    test_assert(Q != 0);
    test_assert(ecs_has_pair(world, Q, EcsIsA, P));

    ecs_entity_t Q_child = ecs_lookup_child(world, Q, "child");
    test_assert(Q_child != 0);
    test_assert(ecs_has(world, Q_child, Foo));
    test_assert(ecs_has(world, Q_child, Bar));
    test_assert(ecs_has_pair(world, Q_child, EcsIsA, P_child));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, EcsIsA, P));
    {
        ecs_entities_t entities = ecs_get_ordered_children(world, e);
        test_int(entities.count, 1);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[0], Bar));
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, P_child));
    }

    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(f != 0);
    test_assert(ecs_has_pair(world, f, EcsIsA, Q));
    {
        ecs_entities_t entities = ecs_get_ordered_children(world, f);
        test_int(entities.count, 1);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(ecs_has(world, entities.ids[0], Bar));
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, P_child));
    }

    ecs_fini(world);
}

void Eval_tree_parent_nested_w_if_scope(void) {
    ecs_world_t *world = ecs_init();

    bool v = true;

    test_assert(0 != ecs_const_var(world, {
        .name = "foo",
        .type = ecs_id(ecs_bool_t),
        .value = &v
    }));

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    if foo {"
    LINE "      g {"
    LINE "        h { }"
    LINE "      }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);
    ecs_entity_t h = ecs_lookup_child(world, g, "h");
    test_assert(h != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    {
        test_assert(ecs_has_pair(world, g, EcsChildOf, f));
        test_assert(ecs_has(world, g, EcsParent));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    {
        test_assert(ecs_has_pair(world, h, EcsChildOf, g));
        test_assert(ecs_has(world, h, EcsParent));

        const EcsParent *p = ecs_get(world, h, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, g);
    }

    ecs_fini(world);
}

void Eval_tree_parent_nested_w_if_else_scope(void) {
    ecs_world_t *world = ecs_init();

    bool v = true;

    test_assert(0 != ecs_const_var(world, {
        .name = "foo",
        .type = ecs_id(ecs_bool_t),
        .value = &v
    }));

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    if !foo {"
    LINE "      i {"
    LINE "        j { }"
    LINE "      }"
    LINE "    } else {"
    LINE "      g {"
    LINE "        h { }"
    LINE "      }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);
    ecs_entity_t h = ecs_lookup_child(world, g, "h");
    test_assert(h != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    {
        test_assert(ecs_has_pair(world, g, EcsChildOf, f));
        test_assert(ecs_has(world, g, EcsParent));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    {
        test_assert(ecs_has_pair(world, h, EcsChildOf, g));
        test_assert(ecs_has(world, h, EcsParent));

        const EcsParent *p = ecs_get(world, h, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, g);
    }

    ecs_fini(world);
}

void Eval_tree_parent_nested_w_for_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    for i in 0..1 {"
    LINE "      g {"
    LINE "        h { }"
    LINE "      }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);
    ecs_entity_t h = ecs_lookup_child(world, g, "h");
    test_assert(h != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    {
        test_assert(ecs_has_pair(world, g, EcsChildOf, f));
        test_assert(ecs_has(world, g, EcsParent));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    {
        test_assert(ecs_has_pair(world, h, EcsChildOf, g));
        test_assert(ecs_has(world, h, EcsParent));

        const EcsParent *p = ecs_get(world, h, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, g);
    }

    ecs_fini(world);
}

void Eval_tree_parent_nested_w_pair_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    (Rel, Tgt) {"
    LINE "      g {"
    LINE "        h { }"
    LINE "      }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);
    ecs_entity_t h = ecs_lookup_child(world, g, "h");
    test_assert(h != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    {
        test_assert(ecs_has_pair(world, g, EcsChildOf, f));
        test_assert(ecs_has(world, g, EcsParent));
        test_assert(ecs_has_pair(world, g, Rel, EcsWildcard));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    {
        test_assert(ecs_has_pair(world, h, EcsChildOf, g));
        test_assert(ecs_has(world, h, EcsParent));
        test_assert(ecs_has_pair(world, h, Rel, EcsWildcard));

        const EcsParent *p = ecs_get(world, h, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, g);
    }

    ecs_fini(world);
}

void Eval_tree_parent_nested_w_with_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr = 
    HEAD "@tree Parent"
    LINE "e {"
    LINE "  f {"
    LINE "    with Foo {"
    LINE "      g {"
    LINE "        h { }"
    LINE "      }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);
    ecs_entity_t g = ecs_lookup_child(world, f, "g");
    test_assert(g != 0);
    ecs_entity_t h = ecs_lookup_child(world, g, "h");
    test_assert(h != 0);

    {
        test_assert(ecs_has_pair(world, f, EcsChildOf, e));
        test_assert(ecs_has(world, f, EcsParent));

        const EcsParent *p = ecs_get(world, f, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    {
        test_assert(ecs_has_pair(world, g, EcsChildOf, f));
        test_assert(ecs_has(world, g, EcsParent));
        test_assert(ecs_has(world, g, Foo));

        const EcsParent *p = ecs_get(world, g, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, f);
    }

    {
        test_assert(ecs_has_pair(world, h, EcsChildOf, g));
        test_assert(ecs_has(world, h, EcsParent));
        test_assert(ecs_has(world, h, Foo));

        const EcsParent *p = ecs_get(world, h, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, g);
    }

    ecs_fini(world);
}

void Eval_update_after_add_remove_tree_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 = 
        "@tree Parent\n"
        "template Tree {  \n"
        "  {\n"
        "    Position: {}\n"
        "  }\n"
        "}\n"
        "\n"
        "@tree Parent\n"
        "template Pavement {\n"
        "  Tree t1() {}\n"
        "  Tree t2() {}\n"
        "}\n"
        "\n"
        "Pavement p()\n";

    const char *expr_2 = 
        "template Tree {  \n"
        "  {\n"
        "    Position: {}\n"
        "  }\n"
        "}\n"
        "\n"
        "@tree Parent\n"
        "template Pavement {\n"
        "  Tree t1() {}\n"
        "  Tree t2() {}\n"
        "}\n"
        "\n"
        "Pavement p()\n";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = expr_1
    });

    test_assert(s != 0);

    ecs_script_update(world, s, 0, expr_2);
    ecs_script_update(world, s, 0, expr_1);

    ecs_script_update(world, s, 0, expr_1);
    ecs_script_update(world, s, 0, expr_1);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(EcsParent) }}
    });

    test_assert(q != NULL);
    
    int32_t found = 0;

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        EcsParent *p = ecs_field(&it, EcsParent, 0);
        for (int i = 0; i < it.count; i ++) {
            test_assert(p[i].value != 0);
            test_assert(ecs_is_alive(world, p[i].value));
            found ++;
        }
    }

    test_int(found, 4);

    ecs_query_fini(q);
    
    {
        ecs_entities_t entities = ecs_get_entities(world);
        for (int i = 0; i < entities.count; i ++) {
            ecs_entity_t p = entities.ids[i];
            if (p != EcsWildcard && p != EcsAny && p != EcsVariable) {
                ecs_iter_t it = ecs_children(world, p);
                while (ecs_children_next(&it)) {
                    for (int c = 0; c < it.count; c ++) {
                        test_assert(ecs_is_alive(world, it.entities[c]));
                    }
                }
            }
        }
    }

    ecs_fini(world);
}

void Eval_prefab_default_tree_parent(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "prefab p {"
    LINE "  child {"
    LINE "    grandchild {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);
    test_assert(ecs_has_id(world, p, EcsPrefab));
    test_assert(!ecs_has(world, p, EcsParent));

    ecs_entity_t child = ecs_lookup_child(world, p, "child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, EcsPrefab));
    {
        const EcsParent *ptr = ecs_get(world, child, EcsParent);
        test_assert(ptr != NULL);
        test_uint(ptr->value, p);
    }

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    test_assert(ecs_has_id(world, grandchild, EcsPrefab));
    {
        const EcsParent *ptr = ecs_get(world, grandchild, EcsParent);
        test_assert(ptr != NULL);
        test_uint(ptr->value, child);
    }

    ecs_fini(world);
}

void Eval_prefab_tree_childof(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree ChildOf"
    LINE "prefab p {"
    LINE "  child {"
    LINE "    grandchild {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);
    test_assert(ecs_has_id(world, p, EcsPrefab));

    ecs_entity_t child = ecs_lookup_child(world, p, "child");
    test_assert(child != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, p));
    test_assert(!ecs_has(world, child, EcsParent));

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    test_assert(ecs_has_pair(world, grandchild, EcsChildOf, child));
    test_assert(!ecs_has(world, grandchild, EcsParent));

    ecs_fini(world);
}

void Eval_prefab_tree_childof_nested_parent(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree ChildOf"
    LINE "prefab p {"
    LINE "  @tree Parent"
    LINE "  child {"
    LINE "    grandchild {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);

    ecs_entity_t child = ecs_lookup_child(world, p, "child");
    test_assert(child != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, p));
    test_assert(!ecs_has(world, child, EcsParent));

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    {
        const EcsParent *ptr = ecs_get(world, grandchild, EcsParent);
        test_assert(ptr != NULL);
        test_uint(ptr->value, child);
    }

    ecs_fini(world);
}

void Eval_prefab_default_tree_parent_nested_childof(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "prefab p {"
    LINE "  @tree ChildOf"
    LINE "  child {"
    LINE "    grandchild {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);

    ecs_entity_t child = ecs_lookup_child(world, p, "child");
    test_assert(child != 0);
    {
        const EcsParent *ptr = ecs_get(world, child, EcsParent);
        test_assert(ptr != NULL);
        test_uint(ptr->value, p);
    }

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    test_assert(ecs_has_pair(world, grandchild, EcsChildOf, child));
    test_assert(!ecs_has(world, grandchild, EcsParent));

    ecs_fini(world);
}

void Eval_prefab_in_tree_childof_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree ChildOf"
    LINE "parent {"
    LINE "  prefab p {"
    LINE "    child {}"
    LINE "  }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);

    ecs_entity_t p = ecs_lookup_child(world, parent, "p");
    test_assert(p != 0);
    test_assert(ecs_has_id(world, p, EcsPrefab));
    test_assert(ecs_has_pair(world, p, EcsChildOf, parent));

    ecs_entity_t child = ecs_lookup_child(world, p, "child");
    test_assert(child != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, p));
    test_assert(!ecs_has(world, child, EcsParent));

    ecs_fini(world);
}

void Eval_prefab_default_tree_parent_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr = 
    HEAD "prefab p {"
    LINE "  child {"
    LINE "    Foo"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e : p {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);

    ecs_entity_t p_child = ecs_lookup_child(world, p, "child");
    test_assert(p_child != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, EcsIsA, p));

    ecs_entities_t entities = ecs_get_ordered_children(world, e);
    test_int(entities.count, 1);
    test_assert(ecs_has(world, entities.ids[0], Foo));
    test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, p_child));
    {
        const EcsParent *ptr = ecs_get(world, entities.ids[0], EcsParent);
        test_assert(ptr != NULL);
        test_uint(ptr->value, e);
    }

    ecs_fini(world);
}

void Eval_assign_eq_enum_to_component(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        bool value;
    } SomeType;

    ecs_entity_t ecs_id(SomeType) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "SomeType" }),
        .members = {{ "value", ecs_id(ecs_bool_t) }}
    });

    const char *expr =
    HEAD "enum Color(Red, Green, Blue)"
    LINE ""
    LINE "const c: Color = Red"
    LINE ""
    LINE "e1 {"
    LINE "  SomeType: {value: c == Red}"
    LINE "}"
    LINE "e2 {"
    LINE "  SomeType: {value: c == Green}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    
    {
        ecs_entity_t e = ecs_lookup(world, "e1");
        test_assert(e != 0);
        test_assert(ecs_has(world, e, SomeType));

        const SomeType *ptr = ecs_get(world, e, SomeType);
        test_assert(ptr != NULL);
        test_int(ptr->value, true);
    }

    {
        ecs_entity_t e = ecs_lookup(world, "e2");
        test_assert(e != 0);
        test_assert(ecs_has(world, e, SomeType));

        const SomeType *ptr = ecs_get(world, e, SomeType);
        test_assert(ptr != NULL);
        test_int(ptr->value, false);
    }

    ecs_fini(world);
}

void Eval_assign_eq_enum_to_const(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        bool value;
    } SomeType;

    ecs_entity_t ecs_id(SomeType) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "SomeType" }),
        .members = {{ "value", ecs_id(ecs_bool_t) }}
    });

    const char *expr =
    HEAD "enum Color(Red, Green, Blue)"
    LINE ""
    LINE "const c: Color = Red"
    LINE "const r1 = c == Red"
    LINE "const r2 = c == Green"
    LINE ""
    LINE "e1 {"
    LINE "  SomeType: {value: r1}"
    LINE "}"
    LINE "e2 {"
    LINE "  SomeType: {value: r2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    
    {
        ecs_entity_t e = ecs_lookup(world, "e1");
        test_assert(e != 0);
        test_assert(ecs_has(world, e, SomeType));

        const SomeType *ptr = ecs_get(world, e, SomeType);
        test_assert(ptr != NULL);
        test_int(ptr->value, true);
    }

    {
        ecs_entity_t e = ecs_lookup(world, "e2");
        test_assert(e != 0);
        test_assert(ecs_has(world, e, SomeType));

        const SomeType *ptr = ecs_get(world, e, SomeType);
        test_assert(ptr != NULL);
        test_int(ptr->value, false);
    }

    ecs_fini(world);
}

void Eval_using_w_comment(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t bar = ecs_entity(world, {
        .parent = ecs_entity(world, {
            .name = "Foo"
        }),
        .name = "Bar"
    });

    const char *expr =
    HEAD "using Foo // import Foo"
    LINE
    LINE "e {"
    LINE "  Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Eval_using_comment_no_space_after_keyword(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t bar = ecs_entity(world, {
        .parent = ecs_entity(world, {
            .name = "Foo"
        }),
        .name = "Bar"
    });

    const char *expr =
    HEAD "using/* import Foo */Foo"
    LINE
    LINE "e {"
    LINE "  Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Eval_2_using_w_comment(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t bar = ecs_entity(world, {
        .parent = ecs_entity(world, {
            .name = "Foo"
        }),
        .name = "Bar"
    });

    const char *expr =
    HEAD "using Foo // import Foo"
    LINE "using Foo.Bar"
    LINE
    LINE "e {"
    LINE "  Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Eval_using_wildcard_w_comment(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t bar = ecs_entity(world, {
        .parent = ecs_entity(world, {
            .name = "Foo",
            .parent = ecs_entity(world, {
                .name = "Hello"
            })
        }),
        .name = "Bar"
    });

    const char *expr =
    HEAD "using Hello.* // import Hello"
    LINE
    LINE "e {"
    LINE "  Bar"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");

    test_assert(e != 0);

    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Eval_module_stmt_w_comment(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module hello // set module"
    LINE "Foo {}"
    LINE "e { Foo }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));

    ecs_entity_t foo = ecs_lookup(world, "hello.Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "hello.e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));

    ecs_fini(world);
}

void Eval_module_stmt_w_comment_crlf(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        "module hello // set module\r\n"
        "Foo {}\r\n"
        "e { Foo }\r\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));

    ecs_entity_t foo = ecs_lookup(world, "hello.Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "hello.e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));

    ecs_fini(world);
}

void Eval_template_stmt_w_comment(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "template Tree { Foo } // define Tree"
    LINE "template Bush { Foo }"
    LINE "e {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Tree") != 0);
    test_assert(ecs_lookup(world, "Bush") != 0);
    test_assert(ecs_lookup(world, "e") != 0);

    ecs_fini(world);
}

void Eval_const_var_expr_w_comment(void) {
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
    HEAD "const x = 10 // x coordinate"
    LINE "const y = 20"
    LINE "e { Position: {x, y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_const_var_initializer_w_comment(void) {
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
    HEAD "const pos: Position = {10, 20} // reusable position"
    LINE "e { Position: pos }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_const_var_w_comment(void) {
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
    HEAD "export const x = 10 // exported x"
    LINE "const y = 20"
    LINE "e { Position: {x, y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_auto_override_tag_w_comment(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    const char *expr =
    HEAD "Prefab Foo {"
    LINE "  auto_override | TagA // override TagA"
    LINE "  TagB"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, ECS_AUTO_OVERRIDE | TagA));
    test_assert(!ecs_has(world, foo, TagA));
    test_assert(ecs_has(world, foo, TagB));

    ecs_fini(world);
}

void Eval_pair_tag_w_comment(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "e {"
    LINE "  (Rel, Tgt) // add pair tag"
    LINE "  Tag"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Rel, Tgt));
    test_assert(ecs_has(world, e, Tag));

    ecs_fini(world);
}

void Eval_negative_hex_and_binary_literals(void) {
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
    HEAD "const hx = -0xA"
    LINE "const by = -0b10"
    LINE "e { Position: {hx, by} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, -10);
    test_int(p->y, -2);

    ecs_fini(world);
}

void Eval_scientific_notation_negative_exponent(void) {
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
    HEAD "const v = 1e-2"
    LINE "e { Position: {v, 0} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p->x > 0.0099);
    test_assert(p->x < 0.0101);
    test_flt(p->y, 0.0);

    ecs_fini(world);
}

void Eval_scientific_notation_positive_exponent_sign(void) {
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
    HEAD "const v = 1e+2"
    LINE "e { Position: {v, 0} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_flt(p->x, 100.0);
    test_flt(p->y, 0.0);

    ecs_fini(world);
}

void Eval_const_var_w_new_expr_two_tags(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "const x = new {"
    LINE "    foo"
    LINE "    flecs"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_iter_t it = ecs_each_id(world, foo);
    test_bool(true, ecs_each_next(&it));
    test_int(1, it.count);
    test_assert(ecs_has_id(world, it.entities[0], EcsFlecs));
    test_bool(false, ecs_each_next(&it));

    ecs_fini(world);
}

void Eval_const_var_w_new_expr_tag_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}"
    LINE ""
    LINE "const x = new {"
    LINE "    foo"
    LINE "    i32: {10}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    ecs_iter_t it = ecs_each_id(world, foo);
    test_bool(true, ecs_each_next(&it));
    test_int(1, it.count);
    test_assert(ecs_has_id(world, it.entities[0], ecs_id(ecs_i32_t)));
    {
        const int32_t *ptr = ecs_get(world, it.entities[0], ecs_i32_t);
        test_assert(ptr != NULL);
        test_int(*ptr, 10);
    }
    test_bool(false, ecs_each_next(&it));

    ecs_fini(world);
}

void Eval_empty_entity_kind(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "\"\" foo {}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_component_expr_scalar(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  i32: 10"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get(world, e, ecs_i32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_component_expr_binary(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  i32: 10 + 20"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get(world, e, ecs_i32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 30);

    ecs_fini(world);
}

void Eval_component_expr_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: i32 = 10"
    LINE "e {"
    LINE "  i32: v"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get(world, e, ecs_i32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_component_expr_function(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "e {"
    LINE "  i32: add(10, 20)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get(world, e, ecs_i32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 30);

    ecs_fini(world);
}

void Eval_pair_component_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });

    const char *expr =
    HEAD "e {"
    LINE "  (i32, Tgt): 10"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get_id(
        world, e, ecs_pair(ecs_id(ecs_i32_t), Tgt));
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_assign_w_component_expr(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e { i32: 10 }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get(world, e, ecs_i32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_component_expr_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    test_assert(ecs_id(Position) != 0);

    const char *expr =
    HEAD "const v: Position = {10, 20}"
    LINE "e {"
    LINE "  f32: v.x"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_f32_t *ptr = ecs_get(world, e, ecs_f32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_component_expr_swizzle(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "e {"
    LINE "  Vec3: pos.xyz"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Vec3 *ptr = ecs_get(world, e, Vec3);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    test_int(ptr->z, 30);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_reorder(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "e {"
    LINE "  Vec3: pos.zyx"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Vec3 *ptr = ecs_get(world, e, Vec3);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 20);
    test_int(ptr->z, 10);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_repeat(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "e {"
    LINE "  Vec3: pos.yyy"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Vec3 *ptr = ecs_get(world, e, Vec3);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 20);
    test_int(ptr->z, 20);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_subset(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    test_assert(ecs_id(Position) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "e {"
    LINE "  Position: pos.zy"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_rgb(void) {
    typedef struct { float r; float g; float b; } RGB;
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(RGB) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RGB" }),
        .members = {
            {"r", ecs_id(ecs_f32_t)},
            {"g", ecs_id(ecs_f32_t)},
            {"b", ecs_id(ecs_f32_t)}
        }
    });
    test_assert(ecs_id(RGB) != 0);

    const char *expr =
    HEAD "const c: RGB = {1, 2, 3}"
    LINE "e {"
    LINE "  RGB: c.bgr"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const RGB *ptr = ecs_get(world, e, RGB);
    test_assert(ptr != NULL);
    test_int(ptr->r, 3);
    test_int(ptr->g, 2);
    test_int(ptr->b, 1);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_no_target_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "const flipped = pos.zyx"
    LINE "e {"
    LINE "  Vec3: flipped"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Vec3 *ptr = ecs_get(world, e, Vec3);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 20);
    test_int(ptr->z, 10);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_incompatible_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    test_assert(ecs_id(Position) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "e {"
    LINE "  Position: pos.xyz"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_component_expr_unresolved_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t ecs_id(Vec3) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec3" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Vec3) != 0);

    const char *expr =
    HEAD "const pos: Vec3 = {10, 20, 30}"
    LINE "e {"
    LINE "  f32: pos.w"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_initializer_r(void) {
    typedef struct { float r; float g; float b; float a; } Rgba;
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Rgba) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_f32_t)},
            {"g", ecs_id(ecs_f32_t)},
            {"b", ecs_id(ecs_f32_t)},
            {"a", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Rgba) != 0);

    const char *expr =
    HEAD "const color: Rgba = {1, 2, 3, 4}"
    LINE "e {"
    LINE "  Rgba: {color.r, 20, 30, 255}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Rgba *ptr = ecs_get(world, e, Rgba);
    test_assert(ptr != NULL);
    test_int(ptr->r, 1);
    test_int(ptr->g, 20);
    test_int(ptr->b, 30);
    test_int(ptr->a, 255);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_initializer_rg(void) {
    typedef struct { float r; float g; float b; float a; } Rgba;
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Rgba) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_f32_t)},
            {"g", ecs_id(ecs_f32_t)},
            {"b", ecs_id(ecs_f32_t)},
            {"a", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Rgba) != 0);

    const char *expr =
    HEAD "const color: Rgba = {1, 2, 3, 4}"
    LINE "e {"
    LINE "  Rgba: {color.rg, 30, 255}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Rgba *ptr = ecs_get(world, e, Rgba);
    test_assert(ptr != NULL);
    test_int(ptr->r, 1);
    test_int(ptr->g, 2);
    test_int(ptr->b, 30);
    test_int(ptr->a, 255);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_initializer_rgb(void) {
    typedef struct { float r; float g; float b; float a; } Rgba;
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Rgba) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_f32_t)},
            {"g", ecs_id(ecs_f32_t)},
            {"b", ecs_id(ecs_f32_t)},
            {"a", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Rgba) != 0);

    const char *expr =
    HEAD "const color: Rgba = {1, 2, 3, 4}"
    LINE "e {"
    LINE "  Rgba: {color.rgb, 255}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Rgba *ptr = ecs_get(world, e, Rgba);
    test_assert(ptr != NULL);
    test_int(ptr->r, 1);
    test_int(ptr->g, 2);
    test_int(ptr->b, 3);
    test_int(ptr->a, 255);

    ecs_fini(world);
}

void Eval_component_expr_swizzle_initializer_rgba(void) {
    typedef struct { float r; float g; float b; float a; } Rgba;
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Rgba) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_f32_t)},
            {"g", ecs_id(ecs_f32_t)},
            {"b", ecs_id(ecs_f32_t)},
            {"a", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_id(Rgba) != 0);

    const char *expr =
    HEAD "const color: Rgba = {1, 2, 3, 4}"
    LINE "e {"
    LINE "  Rgba: {color.rgba}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Rgba *ptr = ecs_get(world, e, Rgba);
    test_assert(ptr != NULL);
    test_int(ptr->r, 1);
    test_int(ptr->g, 2);
    test_int(ptr->b, 3);
    test_int(ptr->a, 4);

    ecs_fini(world);
}

void Eval_component_expr_member_no_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "v {"
    LINE "  export const x = 10"
    LINE "  export const y = 20"
    LINE "}"
    LINE "e {"
    LINE "  f32: v.x"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_f32_t *ptr = ecs_get(world, e, ecs_f32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

void Eval_map_i64_i32_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [10: 100, 20: 200]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    ecs_map_val_t *v = ecs_map_get(ptr, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);
    v = ecs_map_get(ptr, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 200);

    ecs_fini(world);
}

void Eval_map_i64_string_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [10: \"Hello\", 20: \"World\"]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    ecs_map_val_t *v = ecs_map_get(ptr, 10);
    test_assert(v != NULL);
    test_str(*(char**)v, "Hello");
    v = ecs_map_get(ptr, 20);
    test_assert(v != NULL);
    test_str(*(char**)v, "World");

    ecs_fini(world);
}

void Eval_map_entity_struct_component(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t r, g, b;
    } Color;

    ecs_entity_t color = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .members = {
            {"r", ecs_id(ecs_i32_t)},
            {"g", ecs_id(ecs_i32_t)},
            {"b", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Colors" }),
        .key_type = ecs_id(ecs_entity_t),
        .type = color
    });

    const char *expr =
    HEAD "Red {}"
    LINE "Green {}"
    LINE "e {"
    LINE " Colors: [Red: {255, 0, 0}, Green: {0, 255, 0}]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t red = ecs_lookup(world, "Red");
    ecs_entity_t green = ecs_lookup(world, "Green");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(red != 0);
    test_assert(green != 0);
    test_assert(e != 0);

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    Color *c = ecs_map_get_deref(ptr, Color, red);
    test_assert(c != NULL);
    test_int(c->r, 255);
    test_int(c->g, 0);
    test_int(c->b, 0);
    c = ecs_map_get_deref(ptr, Color, green);
    test_assert(c != NULL);
    test_int(c->g, 255);
    test_int(c->r, 0);
    test_int(c->b, 0);

    ecs_fini(world);
}

void Eval_map_component_empty(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: []"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 0);

    ecs_fini(world);
}

void Eval_map_component_object_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t) 
    });

    test_assert(m != 0);

    const char *expr =
    HEAD "e {"
    LINE " Map: {10: 100}"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_map_enum_i32_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    test_assert(c != 0);

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = c,
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [Red: 10, Green: 20]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    ecs_map_val_t *v = ecs_map_get(ptr, 0);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(ptr, 1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_fini(world);
}

void Eval_map_bitmask_i32_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    test_assert(b != 0);

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = b,
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [Lettuce: 10, Bacon: 20]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    ecs_map_val_t *v = ecs_map_get(ptr, 1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(ptr, 2);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_fini(world);
}

void Eval_map_bitmask_i32_component_w_expr_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    test_assert(b != 0);

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = b,
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [Lettuce|Tomato: 100]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 1);
    ecs_map_val_t *v = ecs_map_get(ptr, 5);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);

    ecs_fini(world);
}

void Eval_map_i64_i32_component_w_expr_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [10 + 20: 30]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 1);
    ecs_map_val_t *v = ecs_map_get(ptr, 30);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 30);

    ecs_fini(world);
}

void Eval_map_i64_i32_component_w_var_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t) 
    });

    const char *expr =
    HEAD "const k = 10"
    LINE "e {"
    LINE " Map: [k: 100, k + 10: 200]"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");

    const ecs_map_t *ptr = ecs_get_id(world, e, m);
    test_assert(ptr != NULL);
    test_int(ecs_map_count(ptr), 2);
    ecs_map_val_t *v = ecs_map_get(ptr, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);
    v = ecs_map_get(ptr, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 200);

    ecs_fini(world);
}

void Eval_map_component_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, { 
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t) 
    });

    test_assert(m != 0);

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " Map: [10: 100, 20: 200]"
    LINE "}"
    LINE "const v = e[Map][20]"
    LINE "o {"
    LINE " Val: {v}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t o = ecs_lookup(world, "o");
    test_assert(o != 0);

    const int32_t *ptr = ecs_get_id(world, o, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 200);

    ecs_fini(world);
}

void Eval_map_export_var_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t k = ecs_entity(world, { .name = "k1" });
    test_assert(k != 0);

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "Map" }),
        .key_type = ecs_id(ecs_entity_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "export const totals: Map = [k1: 100]"
    LINE "o {"
    LINE " Val: {x: totals[k1]}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t o = ecs_lookup(world, "o");
    test_assert(o != 0);

    const int32_t *ptr = ecs_get_id(world, o, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 100);

    ecs_fini(world);
}

void Eval_struct_export_var_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t point = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(point != 0);

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "export const p: Point = {10, 20}"
    LINE "o {"
    LINE " Val: {x: p.y}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t o = ecs_lookup(world, "o");
    test_assert(o != 0);

    const int32_t *ptr = ecs_get_id(world, o, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 20);

    ecs_fini(world);
}

void Eval_array_export_var_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t arr = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Arr" }),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    test_assert(arr != 0);

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "export const a: Arr = [10, 20, 30]"
    LINE "o {"
    LINE " Val: {x: a[1]}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t o = ecs_lookup(world, "o");
    test_assert(o != 0);

    const int32_t *ptr = ecs_get_id(world, o, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 20);

    ecs_fini(world);
}

void Eval_vector_export_var_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t vec = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Vec" }),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(vec != 0);

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "export const v: Vec = [10, 20, 30]"
    LINE "o {"
    LINE " Val: {x: v[1]}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t o = ecs_lookup(world, "o");
    test_assert(o != 0);

    const int32_t *ptr = ecs_get_id(world, o, val);
    test_assert(ptr != NULL);
    test_int(*ptr, 20);

    ecs_fini(world);
}

void Eval_struct_w_value_member(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  S: {v: 10}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const S *s = ecs_get_id(world, e, ecs_id(S));
    test_assert(s != NULL);
    test_uint(s->v.type, ecs_id(ecs_i64_t));
    test_assert(s->v.ptr != NULL);
    test_int(*(int64_t*)s->v.ptr, 10);

    ecs_fini(world);
}

void Eval_struct_w_value_member_w_type(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  S: {v: {u16: 10}}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const S *s = ecs_get_id(world, e, ecs_id(S));
    test_assert(s != NULL);
    test_uint(s->v.type, ecs_id(ecs_u16_t));
    test_assert(s->v.ptr != NULL);
    test_uint(*(uint16_t*)s->v.ptr, 10);

    ecs_fini(world);
}

void Eval_struct_w_value_member_w_struct_at_offset(void) {
    typedef struct {
        int64_t a;
        ecs_value_t v;
    } S;

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    ecs_world_t *world = ecs_init();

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
    HEAD "e {"
    LINE "  S: {a: 1, v: {Point: {x: 10, y: 20}}}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const S *s = ecs_get_id(world, e, ecs_id(S));
    test_assert(s != NULL);
    test_int(s->a, 1);
    test_uint(s->v.type, ecs_id(Point));
    test_assert(s->v.ptr != NULL);
    test_int(((Point*)s->v.ptr)->x, 10);
    test_int(((Point*)s->v.ptr)->y, 20);

    ecs_fini(world);
}

void Eval_struct_w_value_member_reassign(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    test_assert(ecs_script_run_w_desc(world, NULL,
        "e { S: {v: \"Hello World\"} }", &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const S *s = ecs_get_id(world, e, ecs_id(S));
    test_assert(s != NULL);
    test_uint(s->v.type, ecs_id(ecs_string_t));
    test_str(*(char**)s->v.ptr, "Hello World");

    test_assert(ecs_script_run_w_desc(world, NULL,
        "e { S: {v: 10} }", &ir_desc, NULL) == 0);

    s = ecs_get_id(world, e, ecs_id(S));
    test_assert(s != NULL);
    test_uint(s->v.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)s->v.ptr, 10);

    ecs_fini(world);
}

void Eval_value_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  value: {u32: 10}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_value_t *v = ecs_get_id(world, e, ecs_id(ecs_value_t));
    test_assert(v != NULL);
    test_uint(v->type, ecs_id(ecs_u32_t));
    test_assert(v->ptr != NULL);
    test_uint(*(uint32_t*)v->ptr, 10);

    ecs_fini(world);
}

void Eval_value_const_var(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    const char *expr =
    HEAD "const x = 10"
    LINE "e {"
    LINE "  S: {v: x}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const S *s = ecs_get_id(world, e, ecs_id(S));
    test_assert(s != NULL);
    test_uint(s->v.type, ecs_id(ecs_i64_t));
    test_assert(s->v.ptr != NULL);
    test_int(*(int64_t*)s->v.ptr, 10);

    ecs_fini(world);
}

void Eval_var_w_value_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const value = 10"
    LINE "e {"
    LINE "  Position: {10, 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_component_expr_free_w_deleted_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Vec(x: f32, y: f32)"
    LINE ""
    LINE "e {"
    LINE "  Vec: {10, 20}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t vec = ecs_lookup(world, "Vec");
    test_assert(vec != 0);
    ecs_delete(world, vec);

    ecs_fini(world);

    test_assert(true);
}

void Eval_component_expr_free_w_type_deleted_by_script_update(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s_a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "script_a" }),
        .code =
            HEAD "struct Vec(x: f32, y: f32)"
    });
    test_assert(s_a != 0);

    ecs_entity_t s_b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "script_b" }),
        .code =
            HEAD "e {"
            LINE "  Vec: {10, 20}"
            LINE "}"
    });
    test_assert(s_b != 0);

    test_assert(ecs_script_update(world, s_a, 0, "x {}") == 0);

    ecs_fini(world);

    test_assert(true);
}

void Eval_component_expr_free_w_deleted_type_w_string(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Named(name: string, value: i32)"
    LINE ""
    LINE "e {"
    LINE "  Named: {\"hello world\", 10}"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(s != 0);

    ecs_entity_t named = ecs_lookup(world, "Named");
    test_assert(named != 0);
    ecs_delete(world, named);

    ecs_fini(world);

    test_assert(true);
}

void Eval_script_expr(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const s = script { Foo {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_entity_t s_var = ecs_lookup(world, "s");
    test_assert(s_var != 0);
    ecs_value_t value = ecs_const_var_get(world, s_var);
    test_uint(value.type, ecs_id(ecs_entity_t));
    test_assert(value.ptr != NULL);

    ecs_entity_t s = *(ecs_entity_t*)value.ptr;
    test_assert(s != 0);
    test_assert(ecs_is_alive(world, s));
    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->script != NULL);
    test_assert(script->code != NULL);

    test_assert(ecs_script_eval(script->script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_script_expr_empty(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const s = script {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t s_var = ecs_lookup(world, "s");
    test_assert(s_var != 0);
    ecs_value_t value = ecs_const_var_get(world, s_var);
    test_uint(value.type, ecs_id(ecs_entity_t));
    test_assert(value.ptr != NULL);

    ecs_entity_t s = *(ecs_entity_t*)value.ptr;
    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->script != NULL);
    test_assert(ecs_script_eval(script->script, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_script_expr_multiline(void) {
    typedef struct {
        char *value;
    } String;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "export const s = script {"
    LINE "  Foo {"
    LINE "    String: {value: `a } \\{ value`}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "s"));
    ecs_entity_t s = *(ecs_entity_t*)value.ptr;
    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script->script, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const String *str = ecs_get(world, foo, String);
    test_assert(str != NULL);
    test_str(str->value, "a } { value");

    ecs_fini(world);
}

void Eval_script_expr_nested(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const outer = script {"
    LINE "  export const inner = script { Foo {} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "inner") == 0);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_value_t outer_value = ecs_const_var_get(
        world, ecs_lookup(world, "outer"));
    ecs_entity_t outer = *(ecs_entity_t*)outer_value.ptr;
    const EcsScript *outer_script = ecs_get(world, outer, EcsScript);
    test_assert(outer_script != NULL);
    test_assert(ecs_script_eval(outer_script->script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_entity_t inner_var = ecs_lookup(world, "inner");
    test_assert(inner_var != 0);
    ecs_value_t inner_value = ecs_const_var_get(world, inner_var);
    ecs_entity_t inner = *(ecs_entity_t*)inner_value.ptr;
    const EcsScript *inner_script = ecs_get(world, inner, EcsScript);
    test_assert(inner_script != NULL);
    test_assert(ecs_script_eval(inner_script->script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_script_expr_hoist_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ns = ecs_entity(world, { .name = "ns" });
    ecs_set_scope(world, ns);
    ECS_TAG(world, Tag);
    ecs_set_scope(world, 0);

    const char *expr =
    HEAD "using ns"
    LINE "export const s = script { e { Tag } }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "e") == 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "s"));
    ecs_entity_t s = *(ecs_entity_t*)value.ptr;
    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script->script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Tag));

    ecs_fini(world);
}

void Eval_script_expr_hoist_wildcard_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ns = ecs_entity(world, { .name = "ns" });
    ecs_entity_t types = ecs_entity(world, { .name = "ns.types" });
    ecs_set_scope(world, types);
    ECS_TAG(world, Tag);
    ecs_set_scope(world, 0);
    test_assert(ecs_has_pair(world, types, EcsChildOf, ns));

    const char *expr =
    HEAD "using ns.*"
    LINE "export const s = script { e { Tag } }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "s"));
    ecs_entity_t s = *(ecs_entity_t*)value.ptr;
    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script->script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Tag));

    ecs_fini(world);
}

void Eval_script_expr_followed_by_stmt(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const s = script { Foo {} }"
    LINE "Bar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") == 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_fini(world);
}

void Eval_script_expr_invalid_body(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const s = script { Foo + }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "s") == 0);

    ecs_fini(world);
}

void Eval_script_expr_unterminated(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const s = script { Foo {}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "s") == 0);

    ecs_fini(world);
}

void Eval_struct_w_member_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "struct Arr(values: {type: f32, count: 3})";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t arr = ecs_lookup(world, "Arr");
    ecs_entity_t values = ecs_lookup(world, "Arr.values");
    test_assert(arr != 0);
    test_assert(values != 0);

    const EcsMember *m = ecs_get(world, values, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, ecs_id(ecs_f32_t));
    test_int(m->count, 3);

    const EcsComponent *c = ecs_get(world, arr, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 12);

    ecs_fini(world);
}

void Eval_enum_w_constant_values(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Prio(Low: 10, High: 20)"
    LINE "e { Prio: {High} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t prio = ecs_lookup(world, "Prio");
    ecs_entity_t low = ecs_lookup(world, "Prio.Low");
    ecs_entity_t high = ecs_lookup(world, "Prio.High");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(prio != 0);
    test_assert(low != 0);
    test_assert(high != 0);
    test_assert(e != 0);

    const int32_t *lv = ecs_get_id(world, low,
        ecs_pair(EcsConstant, ecs_id(ecs_i32_t)));
    test_assert(lv != NULL);
    test_int(*lv, 10);

    const int32_t *hv = ecs_get_id(world, high,
        ecs_pair(EcsConstant, ecs_id(ecs_i32_t)));
    test_assert(hv != NULL);
    test_int(*hv, 20);

    const int32_t *v = ecs_get_id(world, e, prio);
    test_assert(v != NULL);
    test_int(*v, 20);

    ecs_fini(world);
}

void Eval_enum_w_underlying_type_and_values(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Big(A: 1, B: 2, {underlying_type: u64})"
    LINE "e { Big: {B} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t big = ecs_lookup(world, "Big");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(big != 0);
    test_assert(e != 0);

    const EcsEnum *ep = ecs_get(world, big, EcsEnum);
    test_assert(ep != NULL);
    test_uint(ep->underlying_type, ecs_id(ecs_u64_t));

    const uint64_t *v = ecs_get_id(world, e, big);
    test_assert(v != NULL);
    test_uint(*v, 2);

    ecs_fini(world);
}

void Eval_bitmask_w_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "bitmask Toppings(Bacon, Lettuce, Tomato)"
    LINE "s { Toppings: {Bacon | Tomato} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t toppings = ecs_lookup(world, "Toppings");
    ecs_entity_t bacon = ecs_lookup(world, "Toppings.Bacon");
    ecs_entity_t s = ecs_lookup(world, "s");
    test_assert(toppings != 0);
    test_assert(bacon != 0);
    test_assert(s != 0);

    test_assert(ecs_has_id(world, bacon, EcsConstant));

    const uint32_t *v = ecs_get_id(world, s, toppings);
    test_assert(v != NULL);
    test_uint(*v, 5);

    ecs_fini(world);
}

static int custom_visitor_invoked = 0;

static int Eval_custom_visitor_callback(const ecs_script_visitor_ctx_t *ctx) {
    custom_visitor_invoked ++;
    test_assert(ctx->world != NULL);
    test_assert(ctx->entity != 0);
    test_assert(ctx->kind != 0);
    test_assert(ctx->initializer != NULL);
    test_assert(ctx->ctx == (void*)&custom_visitor_invoked);

    ecs_entity_t child = ecs_entity(ctx->world, {
        .name = "visited",
        .parent = ctx->entity
    });
    test_assert(child != 0);
    return 0;
}

void Eval_custom_script_visitor(void) {
    ecs_world_t *world = ecs_init();

    custom_visitor_invoked = 0;

    ecs_entity_t kind = ecs_entity(world, { .name = "Widget" });
    ecs_set(world, kind, EcsScriptVisitor, {
        .visit = Eval_custom_visitor_callback,
        .ctx = &custom_visitor_invoked
    });

    const char *expr =
    HEAD "Widget my_widget(label: \"hello\")";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(custom_visitor_invoked, 1);

    ecs_entity_t w = ecs_lookup(world, "my_widget");
    test_assert(w != 0);
    test_assert(ecs_has_id(world, w, kind));
    test_assert(ecs_lookup(world, "my_widget.visited") != 0);

    ecs_fini(world);
}

void Eval_enum_w_underlying_type_first(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Big({underlying_type: u64}, A: 1, B: 2)"
    LINE "e { Big: {B} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t big = ecs_lookup(world, "Big");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(big != 0);
    test_assert(e != 0);

    const EcsEnum *ep = ecs_get(world, big, EcsEnum);
    test_assert(ep != NULL);
    test_uint(ep->underlying_type, ecs_id(ecs_u64_t));

    const uint64_t *v = ecs_get_id(world, e, big);
    test_assert(v != NULL);
    test_uint(*v, 2);

    ecs_fini(world);
}

void Eval_enum_w_underlying_type_in_middle(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Big(A: 1, {underlying_type: u64}, B: 2)"
    LINE "e { Big: {B} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t big = ecs_lookup(world, "Big");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(big != 0);
    test_assert(e != 0);

    const EcsEnum *ep = ecs_get(world, big, EcsEnum);
    test_assert(ep != NULL);
    test_uint(ep->underlying_type, ecs_id(ecs_u64_t));

    const uint64_t *v = ecs_get_id(world, e, big);
    test_assert(v != NULL);
    test_uint(*v, 2);

    ecs_fini(world);
}

typedef struct IntVecHolder {
    int32_t number;
    IntVec elems;
} IntVecHolder;

void Eval_opaque_vector_member_at_offset(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);
    ECS_COMPONENT(world, IntVecHolder);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    ecs_struct(world, {
        .entity = ecs_id(IntVecHolder),
        .members = {
            {"number", ecs_id(ecs_i32_t)},
            {"elems", ecs_id(IntVec)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE " IntVecHolder: {elems: [10, 20, 30], number: 1}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const IntVecHolder *ptr = ecs_get(world, e, IntVecHolder);
    test_assert(ptr != NULL);
    test_int(ptr->number, 1);
    test_int(ptr->elems.count, 3);
    test_int(ptr->elems.array[0], 10);
    test_int(ptr->elems.array[1], 20);
    test_int(ptr->elems.array[2], 30);

    ecs_os_free(ptr->elems.array);

    ecs_fini(world);
}

typedef struct VecElem {
    ecs_entity_t target;
    int32_t value;
} VecElem;

typedef struct VecElemVec {
    bool _dummy;
    size_t count;
    VecElem *array;
} VecElemVec;

typedef struct VecElemHolder {
    int32_t number;
    VecElemVec elems;
} VecElemHolder;

static size_t VecElemVec_count(const void *ptr) {
    const VecElemVec *data = ptr;
    return data->count;
}

static void* VecElemVec_ensure(void *ptr, size_t index) {
    VecElemVec *data = ptr;
    test_assert(data != NULL);
    if (data->count <= index) {
        data->count = index + 1;
        data->array = ecs_os_realloc_n(data->array, VecElem, data->count);
    }
    return &data->array[index];
}

static void VecElemVec_resize(void *ptr, size_t size) {
    VecElemVec *data = ptr;
    test_assert(data != NULL);
    if (data->count != size) {
        data->count = size;
        if (!data->count) {
            ecs_os_free(data->array);
            data->array = NULL;
        } else {
            data->array = ecs_os_realloc_n(data->array, VecElem, size);
        }
    }
}

void Eval_opaque_vector_of_structs_member_at_offset(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, VecElem);
    ECS_COMPONENT(world, VecElemVec);
    ECS_COMPONENT(world, VecElemHolder);

    ecs_struct(world, {
        .entity = ecs_id(VecElem),
        .members = {
            {"target", ecs_id(ecs_entity_t)},
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(VecElemVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(VecElem) }),
        .type.ensure_element = VecElemVec_ensure,
        .type.count = VecElemVec_count,
        .type.resize = VecElemVec_resize
    });

    ecs_struct(world, {
        .entity = ecs_id(VecElemHolder),
        .members = {
            {"number", ecs_id(ecs_i32_t)},
            {"elems", ecs_id(VecElemVec)}
        }
    });

    const char *expr =
    HEAD "Foo {}"
    LINE "e {"
    LINE " VecElemHolder: {elems: [{target: Foo, value: 10}, {target: Foo, value: 20}], number: 1}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const VecElemHolder *ptr = ecs_get(world, e, VecElemHolder);
    test_assert(ptr != NULL);
    test_int(ptr->number, 1);
    test_int(ptr->elems.count, 2);
    test_uint(ptr->elems.array[0].target, foo);
    test_int(ptr->elems.array[0].value, 10);
    test_uint(ptr->elems.array[1].target, foo);
    test_int(ptr->elems.array[1].value, 20);

    ecs_os_free(ptr->elems.array);

    ecs_fini(world);
}

void Eval_opaque_vector_of_structs_member_at_offset_zero(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, VecElem);
    ECS_COMPONENT(world, VecElemVec);

    ecs_struct(world, {
        .entity = ecs_id(VecElem),
        .members = {
            {"target", ecs_id(ecs_entity_t)},
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(VecElemVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(VecElem) }),
        .type.ensure_element = VecElemVec_ensure,
        .type.count = VecElemVec_count,
        .type.resize = VecElemVec_resize
    });

    ecs_entity_t holder = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "VecHolderZero" }),
        .members = {
            {"elems", ecs_id(VecElemVec)},
            {"number", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "Foo {}"
    LINE "e {"
    LINE " VecHolderZero: {number: 1, elems: [{target: Foo, value: 10}, {target: Foo, value: 20}]}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const void *ptr = ecs_get_id(world, e, holder);
    test_assert(ptr != NULL);

    const VecElemVec *elems = ptr;
    test_int(elems->count, 2);
    test_uint(elems->array[0].target, foo);
    test_int(elems->array[0].value, 10);
    test_uint(elems->array[1].target, foo);
    test_int(elems->array[1].value, 20);
    test_int(*(const int32_t*)ECS_OFFSET(ptr, sizeof(VecElemVec)), 1);

    ecs_os_free(elems->array);

    ecs_fini(world);
}

typedef struct OpaqueStructHolder {
    int32_t number;
    OpaqueStruct value;
} OpaqueStructHolder;

void Eval_opaque_struct_member_at_offset(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueStruct);
    ECS_COMPONENT(world, OpaqueStructHolder);

    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueStruct),
        .type.as_type = s,
        .type.ensure_member = OpaqueStruct_member
    });

    ecs_struct(world, {
        .entity = ecs_id(OpaqueStructHolder),
        .members = {
            {"number", ecs_id(ecs_i32_t)},
            {"value", ecs_id(OpaqueStruct)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  OpaqueStructHolder: {value: {x: 10, y: 20}, number: 1}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const OpaqueStructHolder *p = ecs_get(world, e, OpaqueStructHolder);
    test_assert(p != NULL);
    test_int(p->number, 1);
    test_int(p->value.x, 10);
    test_int(p->value.y, 20);

    ecs_fini(world);
}

void Eval_eval_twice_w_failed_method_call(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Likes, Apples);

    const char *expr =
    HEAD "const b = e.has(pair(Likes, Apples))";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_using_cleared_after_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar", .parent = foo });

    const char *expr_1 =
    HEAD "using Foo"
    LINE "e1 { Bar }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr_1, &ir_desc, NULL) == 0);

    ecs_entity_t e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);
    test_assert(ecs_has_id(world, e1, bar));

    ecs_log_set_level(-4);

    const char *expr_2 =
    HEAD "e2 { Bar }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr_2, &ir_desc, NULL) != 0);

    ecs_entity_t e2 = ecs_lookup(world, "e2");
    test_assert(e2 == 0 || !ecs_has_id(world, e2, bar));

    ecs_fini(world);
}

void Eval_export_mut_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v = 10"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_export_mut_var_w_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v: i32 = 10"
    LINE ""
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_export_mut_var_w_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "export mut v: Position = {10, 20}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(Position));
    Position *p = value.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_mut_var_redeclared(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v = 10"
    LINE "export mut v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_export_mut_var_redeclared_w_local_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v = 10"
    LINE "export mut v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_local_const_var_redeclared_w_export_mut_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v = 10"
    LINE "const v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_export_mut_var_used_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "export mut x = 10"
    LINE "export mut y = 20"
    ;

    const char *expr_2 =
    HEAD "export mut v: Position = {x, y}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr_1, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(Position));
    Position *p = value.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_mut_var_as_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "export mut v: Position = {10, 20}"
    LINE ""
    LINE "e {"
    LINE "  Position: v"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_scoped_mut_var_as_component(void) {
    test_quarantine("22 Jul 2025");

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "parent {"
    LINE "  export mut v: Position = {10, 20}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  parent.$v"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_mut_var_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "parent {"
    LINE "  export mut v: i32 = 10"
    LINE "}"
    LINE ""
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "parent.v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_export_scoped_mut_var_used_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "parent {"
    LINE "  export mut x = 10"
    LINE "  export mut y = 20"
    LINE "}"
    ;

    const char *expr_2 =
    HEAD "export mut v: Position = {parent.x, parent.y}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr_1, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(Position));
    Position *p = value.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_mut_var_w_comment(void) {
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
    HEAD "export mut x = 10 // exported x"
    LINE "const y = 20"
    LINE "e { Position: {x, y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_export_mut_var_modified_from_c(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v: i32 = 10"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_mut_var_get(world, v);
    test_assert(value.ptr != NULL);
    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    *(ecs_i32_t*)value.ptr = 20;
    ecs_mut_var_modified(world, v);

    value = ecs_mut_var_get(world, v);
    test_assert(value.ptr != NULL);
    test_int(*(ecs_i32_t*)value.ptr, 20);

    ecs_fini(world);
}

void Eval_export_const_var_redeclared_w_export_mut_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v = 10"
    LINE "export mut v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_export_mut_var_redeclared_w_export_const_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v = 10"
    LINE "export const v = 20"
    ;

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_export_const_var_is_not_mut_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v: i32 = 10"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    test_assert(ecs_const_var_get(world, v).ptr != NULL);
    test_assert(ecs_mut_var_get(world, v).ptr == NULL);

    ecs_fini(world);
}

void Eval_export_mut_var_is_not_const_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v: i32 = 10"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    test_assert(ecs_mut_var_get(world, v).ptr != NULL);
    test_assert(ecs_const_var_get(world, v).ptr == NULL);

    ecs_fini(world);
}

void Eval_expr_path_to_local_entity(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "parent {"
    LINE "  child {}"
    LINE "}"
    LINE "e {"
    LINE "  entity: parent.child"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "parent.child");
    test_assert(child != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get_id(world, e, ecs_id(ecs_entity_t));
    test_assert(ptr != NULL);
    test_uint(*ptr, child);

    ecs_fini(world);
}

void Eval_expr_path_to_nested_local_entity(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "parent {"
    LINE "  child {"
    LINE "    grand_child {}"
    LINE "  }"
    LINE "}"
    LINE "e {"
    LINE "  entity: parent.child.grand_child"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t grand_child = ecs_lookup(world, "parent.child.grand_child");
    test_assert(grand_child != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_entity_t *ptr = ecs_get_id(world, e, ecs_id(ecs_entity_t));
    test_assert(ptr != NULL);
    test_uint(*ptr, grand_child);

    ecs_fini(world);
}

void Eval_eval_twice_w_failed_method_call_on_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Likes, Apples);

    const char *expr =
    HEAD "const v = e"
    LINE "const b = $v.has(pair(Likes, Apples))";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_method_call_on_call_result(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Likes, Apples);

    const char *expr =
    HEAD "const b = e.parent().has(pair(Likes, Apples))";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_method_call_on_var_call_result(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Likes, Apples);

    const char *expr =
    HEAD "const v = e"
    LINE "const b = $v.parent().has(pair(Likes, Apples))";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'pair'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_after_method_call(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, Likes);

    const char *expr =
    HEAD "const b = e.has(Likes) && nope";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_after_component_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "const b = e[Position].x + nope";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_in_if_stmt(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, Likes);

    const char *expr =
    HEAD "if e.has(Likes) && nope {"
    LINE "}";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_in_for_stmt(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {3, 4});

    const char *expr =
    HEAD "for i in 0..e[PositionI].x + nope {"
    LINE "}";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_in_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "ent {"
    LINE "  Position: {e[Position].x, nope}"
    LINE "}";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_in_initializer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    const char *expr =
    HEAD "const c: Position = {e[Position].x, nope}";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_in_match(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, PositionI, {3, 4});

    const char *expr =
    HEAD "const b = match e[PositionI].x {"
    LINE "  0: 1"
    LINE "  1: nope"
    LINE "}";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved reference 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_eval_twice_w_failed_expr_in_interpolated_string(void) {

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const n = 5"
    LINE "const s = \"n is {n} and {nope}\"";

    ecs_log_set_level(-4);

    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, &parse_result);
    test_assert(script != NULL);
    test_assert(parse_result.error == NULL);

    ecs_script_eval_result_t result_1 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_1) != 0);
    test_assert(result_1.error != NULL);
    test_assert(strstr(result_1.error, "unresolved identifier 'nope'") != NULL);
    ecs_os_free(result_1.error);

    ecs_script_eval_result_t result_2 = {0};
    test_assert(ecs_script_eval(script, &ir_desc, &result_2) != 0);
    test_assert(result_2.error != NULL);
    test_assert(strstr(result_2.error, "unresolved identifier 'nope'") != NULL);
    ecs_os_free(result_2.error);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_const_var_w_identifier_value_wo_newline(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "const c = Foo";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Eval_pair_scope_new_target_eval_twice(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Rel {}"
    LINE "(Rel, NewTarget) {"
    LINE "  child_a {}"
    LINE "}"
    LINE "later_entity {}"
    ;

    ecs_script_t *s = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(s != NULL);

    test_int(0, ecs_script_eval(s, &ir_desc, NULL));
    test_int(0, ecs_script_eval(s, &ir_desc, NULL));

    test_assert(ecs_lookup(world, "NewTarget") != 0);
    test_assert(ecs_lookup(world, "later_entity") != 0);

    ecs_script_free(s);
    ecs_fini(world);
}

void Eval_for_loop_named_child_in_interpolated_parent(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..2 {"
    LINE "  \"parent_$i\" {"
    LINE "    Child {}"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "parent_0") != 0);
    test_assert(ecs_lookup(world, "parent_1") != 0);
    test_assert(ecs_lookup(world, "parent_0.Child") != 0);
    test_assert(ecs_lookup(world, "parent_1.Child") != 0);

    ecs_fini(world);
}

void Eval_entity_scope_after_export_const_same_name(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const Foo = 10"
    LINE "Foo {"
    LINE "  Bar {}"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_lookup(world, "Foo.Bar") != 0);

    ecs_fini(world);
}

void Eval_existing_child_of_reopened_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "Parent" });
    ecs_entity_t child = ecs_entity(world, { .name = "child", .parent = parent });

    const char *expr =
    HEAD "Rel {}"
    LINE "Parent {"
    LINE "  other {}"
    LINE "}"
    LINE "e {"
    LINE "  (Rel, Parent.child)"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    test_assert(rel != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, rel, child));

    ecs_fini(world);
}

void Eval_pair_scope_target_shadowed_by_root_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t red_root = ecs_entity(world, { .name = "Red" });

    const char *expr =
    HEAD "Palette {"
    LINE "  (Color, Red) {"
    LINE "    Crimson {}"
    LINE "  }"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t palette_red = ecs_lookup(world, "Palette.Red");
    test_assert(palette_red != 0);
    ecs_entity_t color = ecs_lookup(world, "Palette.Color");
    test_assert(color != 0);
    ecs_entity_t crimson = ecs_lookup(world, "Palette.Crimson");
    test_assert(crimson != 0);
    test_assert(ecs_has_pair(world, crimson, color, palette_red));
    test_assert(!ecs_has_pair(world, crimson, color, red_root));

    ecs_fini(world);
}

void Eval_pair_scope_predeclared_entity_export_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Likes {}"
    LINE "(Likes, Bob) {"
    LINE "}"
    LINE "Bob {"
    LINE "  export const X = 10"
    LINE "}"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Bob.X") != 0);
    test_assert(ecs_lookup(world, "X") == 0);

    ecs_fini(world);
}

void Eval_has_expr_pair_w_enum_constant(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t state = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "State" }),
        .constants = {
            {"Playing"}, {"Paused"}
        }
    });

    test_assert(state != 0);
    ecs_entity_t playing = ecs_lookup(world, "State.Playing");
    test_assert(playing != 0);

    ecs_add_pair(world, state, state, playing);

    const char *expr =
    HEAD "const playing = $?[(State, Playing)]"
    LINE "if playing {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_has_expr_in_if(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    const char *expr =
    HEAD "if e?[Position] {"
    LINE "  a{}"
    LINE "} else {"
    LINE "  b{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") != 0);

    ecs_delete(world, ecs_lookup(world, "b"));
    ecs_set(world, e, Position, {10, 20});

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_const_bool_from_optional_component(void) {
    typedef struct {
        ecs_f32_t watts;
    } Draw;

    ecs_world_t *world = ecs_init();

    ecs_entity_t draw = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Draw" }),
        .members = {
            {"watts", ecs_id(ecs_f32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t drill = ecs_entity(world, { .name = "Drill" });
    ecs_set_id(world, drill, draw, sizeof(Draw), &(Draw){75});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const has = Drill?[Draw]"
            LINE "d { Text: {text: \"{has}\"} }"
    });
    test_assert(script != 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t d = ecs_lookup(world, "d");
    test_assert(d != 0);
    const void *text = ecs_get_id(world, d, ecs_lookup(world, "Text"));
    test_assert(text != NULL);
    test_str(*(char**)text, "true");

    ecs_fini(world);
}

static ecs_entity_t func_add_tag_id = 0;

static void func_add_tag(
    const ecs_function_ctx_t *ctx,
    int argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = *(ecs_entity_t*)argv[0].ptr;
    ecs_add_id(ctx->world, e, func_add_tag_id);
    *(ecs_f32_t*)result->ptr = 7;
}

static void func_on_replace(ecs_iter_t *it) {
    (void)it;
}

static void func_add_tag_i32(
    const ecs_function_ctx_t *ctx,
    int argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = *(ecs_entity_t*)argv[0].ptr;
    ecs_add_id(ctx->world, e, func_add_tag_id);
    *(ecs_i32_t*)result->ptr = 2;
}

void Eval_component_initializer_w_function_that_moves_entity(void) {
    typedef struct {
        ecs_f32_t y;
        char *s;
        ecs_f32_t x;
    } Probe;

    ecs_world_t *world = ecs_init();

    func_add_tag_id = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t probe = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Probe" }),
        .members = {
            {"y", ecs_id(ecs_f32_t)},
            {"s", ecs_id(ecs_string_t)},
            {"x", ecs_id(ecs_f32_t)}
        }
    });

    ecs_function(world, {
        .name = "add_tag",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ "e", ecs_id(ecs_entity_t) }},
        .callback = func_add_tag
    });

    const char *expr =
    HEAD "e {"
    LINE "  Probe: {y: add_tag(e), s: \"hello\", x: 42}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, func_add_tag_id));

    const Probe *ptr = ecs_get_id(world, e, probe);
    test_assert(ptr != NULL);
    test_int(ptr->y, 7);
    test_str(ptr->s, "hello");
    test_int(ptr->x, 42);

    ecs_fini(world);
}

void Eval_component_initializer_w_function_that_moves_entity_w_on_replace(void) {
    typedef struct {
        ecs_f32_t y;
        char *s;
        ecs_f32_t x;
    } Probe;

    ecs_world_t *world = ecs_init();

    func_add_tag_id = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t probe = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Probe" }),
        .members = {
            {"y", ecs_id(ecs_f32_t)},
            {"s", ecs_id(ecs_string_t)},
            {"x", ecs_id(ecs_f32_t)}
        }
    });

    ecs_set_hooks_id(world, probe, &(ecs_type_hooks_t){
        .on_replace = func_on_replace
    });

    ecs_function(world, {
        .name = "add_tag",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ "e", ecs_id(ecs_entity_t) }},
        .callback = func_add_tag
    });

    const char *expr =
    HEAD "e {"
    LINE "  Probe: {y: add_tag(e), s: \"hello\", x: 42}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, func_add_tag_id));

    const Probe *ptr = ecs_get_id(world, e, probe);
    test_assert(ptr != NULL);
    test_int(ptr->y, 7);
    test_str(ptr->s, "hello");
    test_int(ptr->x, 42);

    ecs_fini(world);
}

void Eval_struct_member_initializer_w_function_that_moves_member(void) {
    ecs_world_t *world = ecs_init();

    func_add_tag_id = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t x = ecs_entity(world, { .name = "x", .parent = foo });

    ecs_function(world, {
        .name = "add_tag",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ "e", ecs_id(ecs_entity_t) }},
        .callback = func_add_tag_i32
    });

    const char *expr =
    HEAD "using flecs.meta"
    LINE "struct Foo(x: {type: f32, count: add_tag(Foo.x)})";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_has_id(world, x, func_add_tag_id));

    const EcsMember *m = ecs_get(world, x, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, ecs_id(ecs_f32_t));
    test_int(m->count, 2);

    ecs_fini(world);
}

void Eval_enum_constant_w_function_that_moves_constant(void) {
    ecs_world_t *world = ecs_init();

    func_add_tag_id = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t color = ecs_entity(world, { .name = "Color" });
    ecs_entity_t red = ecs_entity(world, { .name = "Red", .parent = color });

    ecs_function(world, {
        .name = "add_tag",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ "e", ecs_id(ecs_entity_t) }},
        .callback = func_add_tag_i32
    });

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Color(Red: add_tag(Color.Red), Green: 5)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_has_id(world, red, func_add_tag_id));

    const int32_t *v = ecs_get_id(world, red,
        ecs_pair(EcsConstant, ecs_id(ecs_i32_t)));
    test_assert(v != NULL);
    test_int(*v, 2);

    ecs_fini(world);
}

static ecs_entity_t script_entity_under_update = 0;
static ecs_entity_t script_update_marker = 0;
static int script_update_on_remove_invoked = 0;

static void script_update_on_remove(ecs_iter_t *it) {
    script_update_on_remove_invoked += it->count;

    if (script_entity_under_update &&
        ecs_is_alive(it->stage, script_entity_under_update))
    {
        ecs_add_id(it->stage,
            script_entity_under_update, script_update_marker);
    }
}

void Eval_script_update_w_on_remove_observer_that_moves_script_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    script_entity_under_update = 0;
    script_update_on_remove_invoked = 0;
    script_update_marker = ecs_entity(world, { .name = "Marker" });

    ecs_observer(world, {
        .query.terms = {{ .id = Tag }},
        .events = { EcsOnRemove },
        .callback = script_update_on_remove
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "old { Tag }\n"
    });
    test_assert(s != 0);
    test_assert(ecs_lookup(world, "old") != 0);

    script_entity_under_update = s;

    test_assert(ecs_script_update(world, s, 0, "e { Tag }\nf { Tag }\n") == 0);

    test_assert(script_update_on_remove_invoked > 0);
    test_assert(ecs_has_id(world, s, script_update_marker));

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(e != 0);
    test_assert(f != 0);
    test_assert(ecs_has_id(world, e, Tag));
    test_assert(ecs_has_id(world, f, Tag));

    const EcsScript *ptr = ecs_get(world, s, EcsScript);
    test_assert(ptr != NULL);
    test_assert(ptr->error == NULL);

    script_entity_under_update = 0;

    ecs_fini(world);
}

void Eval_struct_member_w_forward_declared_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "struct Foo(x: Bar)"
    LINE "struct Bar(y: f32)";

    ecs_log_set_level(-4);
    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_int(result.line, 2);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Eval_enum_constant_w_forward_declared_value(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Color(Red: Later, Green: 5)"
    LINE "const Later = 3";

    ecs_log_set_level(-4);
    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_int(result.line, 2);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Eval_stmt_after_comment_w_comment_open(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "a1 {}\n/* /* */ b1 {}", &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a1") != 0);
    test_assert(ecs_lookup(world, "b1") != 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "a2{}\n/*/* */ b2{}", &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "b2") != 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "a3 {}\n/* y */ /* /* */ b3 {}", &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "b3") != 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "a4 {}\n/* /* /* */ b4 {}", &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "b4") != 0);

    ecs_fini(world);
}

void Eval_stmt_after_newline_w_vertical_tab(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "e1 {}\n\vf1 {}", &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "e1") != 0);
    test_assert(ecs_lookup(world, "f1") != 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "e2 {}\n\ff2 {}", &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "f2") != 0);

    ecs_fini(world);
}

void Eval_assign_inline_array_member_from_array_expr(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct F4(lanes: i32, lane: {type: f32, count: 4})"
    LINE "src { F4: {lanes: 1, lane: [1, 2, 3, 4]} }"
    LINE "dst { F4: {lanes: 2, lane: src[F4].lane} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t f4 = ecs_lookup(world, "F4");
    ecs_entity_t dst = ecs_lookup(world, "dst");
    test_assert(f4 != 0);
    test_assert(dst != 0);

    const void *ptr = ecs_get_id(world, dst, f4);
    test_assert(ptr != NULL);
    test_int(*(const int32_t*)ptr, 2);
    const float *lane = ECS_OFFSET(ptr, 4);
    test_flt(lane[0], 1);
    test_flt(lane[1], 2);
    test_flt(lane[2], 3);
    test_flt(lane[3], 4);

    ecs_fini(world);
}

void Eval_component_expr_w_type_from_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct W(a: f32)"
    LINE "e { W: {1} }"
    LINE "const x = e[W].a"
    LINE "f { W: {$x + 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t w = ecs_lookup(world, "W");
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(w != 0);
    test_assert(f != 0);

    const float *v = ecs_get_id(world, f, w);
    test_assert(v != NULL);
    test_flt(v[0], 2);

    ecs_fini(world);
}

void Eval_delete_managed_script_shared_table_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_script(world, { .ir = ir_enabled, .code = "e1 {}" });
    ecs_entity_t s2 = ecs_script(world, { .ir = ir_enabled, .code = "e2 {}" });
    test_assert(s1 != 0);
    test_assert(s2 != 0);
    ecs_delete(world, s1);
    ecs_delete(world, s2);

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 10; i ++) {
        s1 = ecs_script(world, { .ir = ir_enabled, .code = "e1 {}" });
        s2 = ecs_script(world, { .ir = ir_enabled, .code = "e2 {}" });
        test_assert(s1 != 0);
        test_assert(s2 != 0);
        ecs_delete(world, s1);
        ecs_delete(world, s2);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Eval_const_var_large_struct_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t large = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Large" }),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "pad", .type = ecs_id(ecs_i32_t), .count = 1024 }
        }
    });
    test_assert(large != 0);

    const char *expr =
    HEAD "const v: Large = {x: 10}"
    LINE "e { }";

    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    for (i = 0; i < 100; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Eval_const_var_from_large_component_no_leak(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t pad[1024];
    } Large;

    ecs_entity_t large = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Large" }),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "pad", .type = ecs_id(ecs_i32_t), .count = 1024 }
        }
    });
    test_assert(large != 0);

    Large value = {0};
    value.x = 10;

    ecs_entity_t arr = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "LargeArray" }),
        .type = large,
        .count = 2
    });
    test_assert(arr != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set_id(world, e, large, sizeof(Large), &value);

    const char *expr =
    HEAD "const v: LargeArray = [e[Large], e[Large]]"
    LINE "f { }";

    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    for (i = 0; i < 100; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Eval_const_var_from_large_component_member_no_leak(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t pad[1024];
    } Large;

    ecs_entity_t large = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Large" }),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "pad", .type = ecs_id(ecs_i32_t), .count = 1024 }
        }
    });
    test_assert(large != 0);

    Large value = {0};
    value.x = 10;

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set_id(world, e, large, sizeof(Large), &value);

    const char *expr =
    HEAD "const v = e[Large].x"
    LINE "f { }";

    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    for (i = 0; i < 100; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Eval_const_var_from_large_array_element_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t large = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Large" }),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "pad", .type = ecs_id(ecs_i32_t), .count = 1024 }
        }
    });
    test_assert(large != 0);

    ecs_entity_t arr = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "LargeArray" }),
        .type = large,
        .count = 2
    });
    test_assert(arr != 0);

    const char *expr =
    HEAD "const a: LargeArray = [{x: 10}, {x: 20}]"
    LINE "const v = a[0].x"
    LINE "f { }";

    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    for (i = 0; i < 100; i ++) {
        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Eval_update_script_that_declares_script_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_entity(world, { .name = "foo" });

    test_assert(ecs_script_update(world, s, 0,
        HEAD "foo {"
        LINE "  child {}"
        LINE "}") == 0);

    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_lookup(world, "foo.child") != 0);

    test_assert(ecs_script_update(world, s, 0,
        HEAD "foo {"
        LINE "  child {}"
        LINE "}") == 0);

    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_lookup(world, "foo.child") != 0);

    ecs_fini(world);
}

void Eval_update_script_that_declares_parent_of_script_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t s = ecs_entity(world, { .name = "parent.foo" });

    test_assert(ecs_script_update(world, s, 0,
        HEAD "parent {"
        LINE "  child {}"
        LINE "}") == 0);

    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_lookup(world, "parent.child") != 0);

    test_assert(ecs_script_update(world, s, 0,
        HEAD "parent {"
        LINE "  child {}"
        LINE "}") == 0);

    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_lookup(world, "parent.child") != 0);

    ecs_fini(world);
}

void Eval_update_script_that_declares_struct_w_script_entity_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_entity(world, { .name = "Position" });

    const char *code =
    HEAD "struct Position {"
    LINE "  x { member: {f32} }"
    LINE "  y { member: {f32} }"
    LINE "}";

    test_assert(ecs_script_update(world, s, 0, code) == 0);
    test_assert(ecs_is_alive(world, s));

    test_assert(ecs_script_update(world, s, 0, code) == 0);
    test_assert(ecs_is_alive(world, s));

    test_assert(ecs_script_update(world, s, 0, "") == 0);
    test_assert(ecs_is_alive(world, s));

    ecs_fini(world);
}

void Eval_update_script_that_declares_enum_w_script_entity_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_entity(world, { .name = "Color" });

    const char *code =
    HEAD "enum Color {"
    LINE "  flecs.core.constant Red"
    LINE "  flecs.core.constant Green"
    LINE "  flecs.core.constant Blue"
    LINE "}";

    test_assert(ecs_script_update(world, s, 0, code) == 0);
    test_assert(ecs_is_alive(world, s));

    test_assert(ecs_script_update(world, s, 0, code) == 0);
    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_has(world, s, EcsEnum));
    test_assert(ecs_lookup(world, "Color.Red") != 0);
    test_assert(ecs_lookup(world, "Color.Green") != 0);
    test_assert(ecs_lookup(world, "Color.Blue") != 0);

    test_assert(ecs_script_update(world, s, 0, "") == 0);
    test_assert(ecs_is_alive(world, s));

    int32_t value = 1;
    char *str = ecs_ptr_to_expr(world, s, &value);
    test_str(str, "Green");
    ecs_os_free(str);

    ecs_fini(world);
}

void Eval_script_refers_to_script_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Mass) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ECS_TAG(world, Rel);

    ecs_entity_t s = ecs_entity(world, { .name = "main" });

    const char *expr =
    HEAD "main {"
    LINE "  Mass: {10}"
    LINE "}"
    LINE "const self = main"
    LINE "e {"
    LINE "  Mass: {main[Mass].value}"
    LINE "  (Rel, main)"
    LINE "  (Rel, $self)"
    LINE "}";

    test_assert(ecs_script_update(world, s, 0, expr) == 0);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->error == NULL);

    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_lookup(world, "main") == s);

    const Mass *m = ecs_get(world, s, Mass);
    test_assert(m != NULL);
    test_int(m->value, 10);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Rel, s));

    m = ecs_get(world, e, Mass);
    test_assert(m != NULL);
    test_int(m->value, 10);

    test_assert(ecs_script_update(world, s, 0, expr) == 0);

    script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->error == NULL);

    test_assert(ecs_is_alive(world, s));
    test_assert(ecs_lookup(world, "main") == s);

    m = ecs_get(world, s, Mass);
    test_assert(m != NULL);
    test_int(m->value, 10);

    e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, Rel, s));

    m = ecs_get(world, e, Mass);
    test_assert(m != NULL);
    test_int(m->value, 10);

    ecs_fini(world);
}

void Eval_module_scope_takes_precedence_over_using(void) {
    ecs_world_t *world = ecs_init();

    const char *assets =
    HEAD "module a.b"
    LINE "prefab X {}";

    test_assert(ecs_script_run_w_desc(world, NULL, assets, &ir_desc, NULL) == 0);

    ecs_entity_t a_x = ecs_entity(world, { .name = "a.X" });
    ecs_entity_t a_b_x = ecs_lookup(world, "a.b.X");
    test_assert(a_x != 0);
    test_assert(a_b_x != 0);
    test_assert(a_x != a_b_x);

    const char *expr =
    HEAD "module a.b"
    LINE "using a"
    LINE "e : X {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "a.b.e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, EcsIsA, a_b_x));
    test_assert(!ecs_has_pair(world, e, EcsIsA, a_x));

    ecs_fini(world);
}

void Eval_module_scope_takes_precedence_over_using_same_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a_x = ecs_entity(world, { .name = "a.X" });
    test_assert(a_x != 0);

    const char *expr =
    HEAD "module a.b"
    LINE "using a"
    LINE "prefab X {}"
    LINE "e : X {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a_b_x = ecs_lookup(world, "a.b.X");
    test_assert(a_b_x != 0);
    test_assert(a_b_x != a_x);

    ecs_entity_t e = ecs_lookup(world, "a.b.e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, EcsIsA, a_b_x));
    test_assert(!ecs_has_pair(world, e, EcsIsA, a_x));

    ecs_fini(world);
}

void Eval_if_f64_eq_f64(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: f64 = 1.5"
    LINE "const w: f64 = 1.5"
    LINE "const x: f64 = 2.5"
    LINE "if v == w {"
    LINE "  a{}"
    LINE "}"
    LINE "if v == x {"
    LINE "  b{}"
    LINE "}"
    LINE "if v != x {"
    LINE "  c{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_if_f64_eq_flt_literal(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: f64 = 1.5"
    LINE "if v == 1.5 {"
    LINE "  a{}"
    LINE "}"
    LINE "if v == 2.5 {"
    LINE "  b{}"
    LINE "}"
    LINE "if 1.5 == v {"
    LINE "  c{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_if_f32_eq_flt_literal(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: f32 = 1.5"
    LINE "if v == 1.5 {"
    LINE "  a{}"
    LINE "}"
    LINE "if v == 2.5 {"
    LINE "  b{}"
    LINE "}"
    LINE "if v != 2.5 {"
    LINE "  c{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") == 0);
    test_assert(ecs_lookup(world, "c") != 0);

    ecs_fini(world);
}

void Eval_if_f32_eq_inexact_flt_literal(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const v: f32 = 0.1"
    LINE "if v == 0.1 {"
    LINE "  a{}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "a") != 0);

    ecs_fini(world);
}

void Eval_if_flt_literal_eq_flt_literal_fails(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if 1.5 == 1.5 {"
    LINE "  a{}"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);
    test_assert(ecs_lookup(world, "a") == 0);

    ecs_fini(world);
}

void Eval_for_continue(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..5 {"
    LINE "  if i == 2 {"
    LINE "    continue"
    LINE "  }"
    LINE "  \"e_{i}\" {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    test_assert(ecs_lookup(world, "e_2") == 0);
    test_assert(ecs_lookup(world, "e_3") != 0);
    test_assert(ecs_lookup(world, "e_4") != 0);

    ecs_fini(world);
}

void Eval_for_continue_same_line(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..3 { if i == 1 { continue }; \"e_{i}\" {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") == 0);
    test_assert(ecs_lookup(world, "e_2") != 0);

    ecs_fini(world);
}

void Eval_for_continue_nested_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "parent {"
    LINE "  for i in 0..3 {"
    LINE "    \"a_{i}\" {"
    LINE "      if i == 1 {"
    LINE "        continue"
    LINE "      }"
    LINE "      child {}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "parent.a_0") != 0);
    test_assert(ecs_lookup(world, "parent.a_1") != 0);
    test_assert(ecs_lookup(world, "parent.a_2") != 0);
    test_assert(ecs_lookup(world, "parent.a_0.child") != 0);
    test_assert(ecs_lookup(world, "parent.a_1.child") == 0);
    test_assert(ecs_lookup(world, "parent.a_2.child") != 0);

    ecs_fini(world);
}

void Eval_for_continue_nested_for(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..2 {"
    LINE "  for j in 0..3 {"
    LINE "    if j == 1 {"
    LINE "      continue"
    LINE "    }"
    LINE "    \"e_{i}_{j}\" {}"
    LINE "  }"
    LINE "  \"done_{i}\" {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e_0_0") != 0);
    test_assert(ecs_lookup(world, "e_0_1") == 0);
    test_assert(ecs_lookup(world, "e_0_2") != 0);
    test_assert(ecs_lookup(world, "e_1_0") != 0);
    test_assert(ecs_lookup(world, "e_1_1") == 0);
    test_assert(ecs_lookup(world, "e_1_2") != 0);
    test_assert(ecs_lookup(world, "done_0") != 0);
    test_assert(ecs_lookup(world, "done_1") != 0);

    ecs_fini(world);
}

void Eval_for_continue_in_template(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template T {"
    LINE "  for i in 0..3 {"
    LINE "    if i == 1 {"
    LINE "      continue"
    LINE "    }"
    LINE "    \"e_{i}\" {}"
    LINE "  }"
    LINE "}"
    LINE "inst { T: {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "inst.e_0") != 0);
    test_assert(ecs_lookup(world, "inst.e_1") == 0);
    test_assert(ecs_lookup(world, "inst.e_2") != 0);

    ecs_fini(world);
}

void Eval_for_continue_updates_managed_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr_1 =
    HEAD "for i in 0..4 {"
    LINE "  if i == 1 {"
    LINE "    continue"
    LINE "  }"
    LINE "  \"e_{i}\" {}"
    LINE "}";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr_1
    });

    test_assert(script != 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") == 0);
    test_assert(ecs_lookup(world, "e_2") != 0);
    test_assert(ecs_lookup(world, "e_3") != 0);

    const char *expr_2 =
    HEAD "for i in 0..4 {"
    LINE "  if i == 2 {"
    LINE "    continue"
    LINE "  }"
    LINE "  \"e_{i}\" {}"
    LINE "}";

    test_assert(ecs_script_update(world, script, 0, expr_2) == 0);

    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    test_assert(ecs_lookup(world, "e_2") == 0);
    test_assert(ecs_lookup(world, "e_3") != 0);

    ecs_fini(world);
}

void Eval_for_continue_outside_for_fails(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {}"
    LINE "continue";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_for_continue_in_template_in_for_fails(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in 0..2 {"
    LINE "  template T {"
    LINE "    continue"
    LINE "  }"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_2_components_same_line_w_semicolon(void) {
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
    HEAD "e { Position: {10, 20}; Velocity: {1, 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Eval_2_entities_same_line_w_semicolon(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "foo {}; bar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "foo") != 0);
    test_assert(ecs_lookup(world, "bar") != 0);

    ecs_fini(world);
}

void Eval_rerun_script_w_enum_type_w_underlying_type_in_use(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "enum Color({underlying_type: u8}, Red, Green, Blue)"
    LINE "Foo { Color: Green }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t color = ecs_lookup(world, "Color");
    test_assert(color != 0);

    const EcsEnum *e = ecs_get(world, color, EcsEnum);
    test_assert(e != NULL);
    test_uint(e->underlying_type, ecs_id(ecs_u8_t));

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, color));

    ecs_fini(world);
}

void Eval_enum_w_float_underlying_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "enum Color({underlying_type: f32}, Red, Green)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_enum_w_struct_underlying_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Point(x: f32, y: f32)"
    LINE "enum Color({underlying_type: Point}, Red, Green)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_struct_w_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Node(next: Node)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_struct_w_inline_array_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "struct Node(next: {type: Node, count: 2})";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_struct_w_32_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "struct T {"
    LINE "  m0 { member: {i32} }"
    LINE "  m1 { member: {i32} }"
    LINE "  m2 { member: {i32} }"
    LINE "  m3 { member: {i32} }"
    LINE "  m4 { member: {i32} }"
    LINE "  m5 { member: {i32} }"
    LINE "  m6 { member: {i32} }"
    LINE "  m7 { member: {i32} }"
    LINE "  m8 { member: {i32} }"
    LINE "  m9 { member: {i32} }"
    LINE "  m10 { member: {i32} }"
    LINE "  m11 { member: {i32} }"
    LINE "  m12 { member: {i32} }"
    LINE "  m13 { member: {i32} }"
    LINE "  m14 { member: {i32} }"
    LINE "  m15 { member: {i32} }"
    LINE "  m16 { member: {i32} }"
    LINE "  m17 { member: {i32} }"
    LINE "  m18 { member: {i32} }"
    LINE "  m19 { member: {i32} }"
    LINE "  m20 { member: {i32} }"
    LINE "  m21 { member: {i32} }"
    LINE "  m22 { member: {i32} }"
    LINE "  m23 { member: {i32} }"
    LINE "  m24 { member: {i32} }"
    LINE "  m25 { member: {i32} }"
    LINE "  m26 { member: {i32} }"
    LINE "  m27 { member: {i32} }"
    LINE "  m28 { member: {i32} }"
    LINE "  m29 { member: {i32} }"
    LINE "  m30 { member: {i32} }"
    LINE "  m31 { member: {i32} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 32);

    ecs_member_t *m = ecs_vec_get_t(&st->members, ecs_member_t, 31);
    test_str(m->name, "m31");
    test_int(m->offset, 124);

    const EcsComponent *c = ecs_get(world, t, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 128);

    ecs_fini(world);
}

void Eval_struct_w_64_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "struct T {"
    LINE "  m0 { member: {i32} }"
    LINE "  m1 { member: {i32} }"
    LINE "  m2 { member: {i32} }"
    LINE "  m3 { member: {i32} }"
    LINE "  m4 { member: {i32} }"
    LINE "  m5 { member: {i32} }"
    LINE "  m6 { member: {i32} }"
    LINE "  m7 { member: {i32} }"
    LINE "  m8 { member: {i32} }"
    LINE "  m9 { member: {i32} }"
    LINE "  m10 { member: {i32} }"
    LINE "  m11 { member: {i32} }"
    LINE "  m12 { member: {i32} }"
    LINE "  m13 { member: {i32} }"
    LINE "  m14 { member: {i32} }"
    LINE "  m15 { member: {i32} }"
    LINE "  m16 { member: {i32} }"
    LINE "  m17 { member: {i32} }"
    LINE "  m18 { member: {i32} }"
    LINE "  m19 { member: {i32} }"
    LINE "  m20 { member: {i32} }"
    LINE "  m21 { member: {i32} }"
    LINE "  m22 { member: {i32} }"
    LINE "  m23 { member: {i32} }"
    LINE "  m24 { member: {i32} }"
    LINE "  m25 { member: {i32} }"
    LINE "  m26 { member: {i32} }"
    LINE "  m27 { member: {i32} }"
    LINE "  m28 { member: {i32} }"
    LINE "  m29 { member: {i32} }"
    LINE "  m30 { member: {i32} }"
    LINE "  m31 { member: {i32} }"
    LINE "  m32 { member: {i32} }"
    LINE "  m33 { member: {i32} }"
    LINE "  m34 { member: {i32} }"
    LINE "  m35 { member: {i32} }"
    LINE "  m36 { member: {i32} }"
    LINE "  m37 { member: {i32} }"
    LINE "  m38 { member: {i32} }"
    LINE "  m39 { member: {i32} }"
    LINE "  m40 { member: {i32} }"
    LINE "  m41 { member: {i32} }"
    LINE "  m42 { member: {i32} }"
    LINE "  m43 { member: {i32} }"
    LINE "  m44 { member: {i32} }"
    LINE "  m45 { member: {i32} }"
    LINE "  m46 { member: {i32} }"
    LINE "  m47 { member: {i32} }"
    LINE "  m48 { member: {i32} }"
    LINE "  m49 { member: {i32} }"
    LINE "  m50 { member: {i32} }"
    LINE "  m51 { member: {i32} }"
    LINE "  m52 { member: {i32} }"
    LINE "  m53 { member: {i32} }"
    LINE "  m54 { member: {i32} }"
    LINE "  m55 { member: {i32} }"
    LINE "  m56 { member: {i32} }"
    LINE "  m57 { member: {i32} }"
    LINE "  m58 { member: {i32} }"
    LINE "  m59 { member: {i32} }"
    LINE "  m60 { member: {i32} }"
    LINE "  m61 { member: {i32} }"
    LINE "  m62 { member: {i32} }"
    LINE "  m63 { member: {i32} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 64);

    ecs_member_t *m = ecs_vec_get_t(&st->members, ecs_member_t, 63);
    test_str(m->name, "m63");
    test_int(m->offset, 252);

    const EcsComponent *c = ecs_get(world, t, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 256);

    ecs_fini(world);
}

void Eval_enum_w_duplicate_constant_values(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "enum Color(Red: 1, Green: 1)"
    LINE "e { Color: Green }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_bitmask_w_duplicate_constant_values(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE
    LINE "bitmask Toppings(Bacon: 2, Lettuce: 2)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_kind_entity_before_scope_close_same_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Spaceship);

    const char *expr =
    HEAD "parent { Spaceship enterprise }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);

    ecs_entity_t e = ecs_lookup(world, "parent.enterprise");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, Spaceship));

    ecs_fini(world);
}

void Eval_auto_override_before_scope_close_same_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "Prefab Foo { auto_override | Tag }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, ECS_AUTO_OVERRIDE | Tag));

    ecs_fini(world);
}

void Eval_kind_entity_w_base_before_scope_close_same_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Spaceship);
    ECS_TAG(world, Base);

    const char *expr =
    HEAD "parent { Spaceship enterprise : Base }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "parent.enterprise");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, Spaceship));
    test_assert(ecs_has_pair(world, e, EcsIsA, Base));

    ecs_fini(world);
}

void Eval_auto_override_pair_before_scope_close_same_line(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    const char *expr =
    HEAD "Prefab Foo { auto_override | (Rel, Tgt) }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo,
        ECS_AUTO_OVERRIDE | ecs_pair(Rel, Tgt)));

    ecs_fini(world);
}

void Eval_module_stmt_w_semicolon(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module hello; Foo {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_get_scope(world) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));

    test_assert(ecs_lookup(world, "hello.Foo") != 0);

    ecs_fini(world);
}

void Eval_module_stmt_at_end_of_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module hello";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_get_scope(world) == 0);

    ecs_entity_t hello = ecs_lookup(world, "hello");
    test_assert(hello != 0);
    test_assert(ecs_has_id(world, hello, EcsModule));

    ecs_fini(world);
}

void Eval_ir_managed_script_desc(void) {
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
    HEAD "const v = 10"
    LINE "e { Position: {$v, $v * 2} }";

    ecs_entity_t s = ecs_script(world, {
        .code = expr,
        .ir = true
    });
    test_assert(s != 0);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_bool(script->ir, true);
    test_assert(script->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_ir_eval_desc(void) {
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
    HEAD "e { Position: {1, 2} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_eval_desc_t desc = { .ir = true };
    test_assert(ecs_script_eval(script, &desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_script_free(script);

    ecs_fini(world);
}

void Eval_ir_to_str(void) {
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
    HEAD "const v = 10"
    LINE "e { Position: {$v, 20} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    char *str = ecs_script_ir_to_str(script);
    test_assert(str != NULL);
    test_assert(strstr(str, "EntityEnter") != NULL);
    test_assert(strstr(str, "ComponentBegin") != NULL);
    test_assert(strstr(str, "ConstEnd") != NULL);
    test_assert(strstr(str, "ComponentEnd") != NULL);
    ecs_os_free(str);

    ecs_script_free(script);

    ecs_fini(world);
}

void Eval_ir_managed_script_update_keeps_runtime(void) {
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
        .code = "e { Position: {1, 2} }",
        .ir = true
    });
    test_assert(s != 0);

    test_assert(ecs_script_update(world, s, 0,
        "e { Position: {3, 4} }\nf { Position: {5, 6} }") == 0);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_bool(script->ir, true);
    test_assert(script->script != NULL);
    test_bool(flecs_script_impl(script->script)->ir_enabled, true);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(e != 0);
    test_assert(f != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);
    p = ecs_get(world, f, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Eval_string_interpolation_of_scalar_types(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const b: bool = true"
    LINE "const c: char = 'x'"
    LINE "const i8v: i8 = -5"
    LINE "const u16v: u16 = 65535"
    LINE "const i64v: i64 = -1234567890123"
    LINE "const u64v: u64 = 18446744073709551615"
    LINE "const f32v: f32 = 1.5"
    LINE "const f64v: f64 = 2.25"
    LINE "const s = \"$b $c $i8v $u16v $i64v $u64v $f32v $f64v\""
    LINE "e { Label: {$s} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0],
        "true x -5 65535 -1234567890123 18446744073709551615 "
        "1.5 2.25");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_const_parts(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const p0 = \"<svg viewBox=\\\"0 0 8 8\\\">\""
    LINE "const p1 = \"<defs><mask id=\\\"m\\\">\""
    LINE "const p2 = \"<rect width=\\\"8\\\" height=\\\"8\\\"/>\""
    LINE "const p3 = \"</mask></defs>\""
    LINE "const p4 = \"<g mask=\\\"url(#m)\\\">\""
    LINE "const p5 = \"<path d=\\\"M0 0 L8 8\\\"/>\""
    LINE "const p6 = \"</g>\""
    LINE "const p7 = \"<g><circle cx=\\\"4\\\" cy=\\\"4\\\" r=\\\"2\\\"/></g>\""
    LINE "e { Label: {\"{p0}{p1}{p2}{p3}{p4}{p5}{p6}{p7}</svg>\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0],
        "<svg viewBox=\"0 0 8 8\">"
        "<defs><mask id=\"m\">"
        "<rect width=\"8\" height=\"8\"/>"
        "</mask></defs>"
        "<g mask=\"url(#m)\">"
        "<path d=\"M0 0 L8 8\"/>"
        "</g>"
        "<g><circle cx=\"4\" cy=\"4\" r=\"2\"/></g>"
        "</svg>");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_const_parts_w_leading_literal(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const p0 = \"one\""
    LINE "const p1 = \"two\""
    LINE "const p2 = \"three\""
    LINE "e { Label: {\"start{p0}{p1}{p2}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "startonetwothree");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_vector(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const v = [1, 2, 3]"
    LINE "e { Label: {\"{v} $v\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[1, 2, 3] [1, 2, 3]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_vector_of_strings(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const v = [\"a\", \"b\"]"
    LINE "e { Label: {\"{v}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[\"a\", \"b\"]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_vector_of_vectors(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const v = [[1, 2], [3]]"
    LINE "e { Label: {\"{v}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[[1, 2], [3]]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_array(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const v: f32[3] = [1, 2.5, 3]"
    LINE "e { Label: {\"{v}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[1, 2.5, 3]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_map(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "const v: map(i32, string) = [1: \"a\"]"
    LINE "e { Label: {\"{v}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[1: \"a\"]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_struct(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "struct Position(x: f32, y: f32)"
    LINE "const v: Position = {1, 2}"
    LINE "e { Label: {\"{v} $v\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "{x: 1, y: 2} {x: 1, y: 2}");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_nested_struct(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "struct Position(x: f32, y: f32)"
    LINE "struct Line(start: Position, stop: Position)"
    LINE "const v: Line = {{1, 2}, {3, 4}}"
    LINE "e { Label: {\"{v}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "{start: {x: 1, y: 2}, stop: {x: 3, y: 4}}");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_enum(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "enum Color(Red, Green, Blue)"
    LINE "const v: Color = Green"
    LINE "e { Label: {\"<{v}>\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "<Green>");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_bitmask(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "bitmask Toppings(Bacon, Lettuce, Tomato)"
    LINE "const v: Toppings = Bacon|Tomato"
    LINE "e { Label: {\"{v}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "Tomato|Bacon");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_collection_expr(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "e { Label: {\"{[0..3].map((i) -> { i * i })}\"} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[0, 1, 4]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_string_interpolation_of_collection_in_function(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Label(text: string)"
    LINE "fn f(n: i32) -> string { \"{[0..n].map((i) -> { i * 2 })}\" }"
    LINE "e { Label: {f(3)} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(label != 0);
    const char **text = ecs_get_id(world, e, label);
    test_assert(text != NULL);
    test_str(text[0], "[0, 2, 4]");

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_interpolated_name_w_collection_literal(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "\"e_{[1, 2]}\" {}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e_[1, 2]") != 0);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_interpolated_name_w_vector_in_for(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "for i in [0..2] {"
    LINE "  const v = [i, i]"
    LINE "  \"e_{v}\" {}"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e_[0, 0]") != 0);
    test_assert(ecs_lookup(world, "e_[1, 1]") != 0);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_semicolon_after_scope_close(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {}; f {}";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    test_assert(ecs_lookup(world, "e") != 0);
    test_assert(ecs_lookup(world, "f") != 0);

    ecs_fini(world);
}

void Eval_semicolon_after_scope_close_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "p {"
    LINE "  e {}; f {}"
    LINE "}";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    test_assert(ecs_lookup(world, "p.e") != 0);
    test_assert(ecs_lookup(world, "p.f") != 0);

    ecs_fini(world);
}

void Eval_semicolon_after_if_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "if true { e { Tag } }; f {}";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Tag));
    test_assert(ecs_lookup(world, "f") != 0);

    ecs_fini(world);
}

void Eval_semicolon_after_with_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "with Tag { e {} }; f {}";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(e != 0);
    test_assert(f != 0);
    test_assert(ecs_has(world, e, Tag));
    test_assert(!ecs_has(world, f, Tag));

    ecs_fini(world);
}

static ecs_script_future_t *eval_futures[8];
static int32_t eval_future_count;
static int32_t eval_cancel_count;
static int32_t eval_args[8];

static void eval_fetch_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    if (argc) {
        eval_args[eval_future_count] = *(int32_t*)argv[0].ptr;
    }
    eval_futures[eval_future_count ++] = future;
}

static void eval_cancel_callback(
    const ecs_function_ctx_t *ctx,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)future;
    eval_cancel_count ++;
}

void Eval_while_count(void) {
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
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  child { Position: {i, i * 2} }"
            LINE "  async {"
            LINE "    while i < 3 {"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 0);

    ecs_entity_t inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const Position *p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->x, 0);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->x, 3);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->y, 6);

    test_int(ecs_script_tasks_progress(world), 0);

    ecs_fini(world);
}

void Eval_while_count_vars(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "const x = 0"
            LINE "const y = 3"
            LINE "template T {"
            LINE "  mut i = x"
            LINE "  mut sum = 0"
            LINE "  async {"
            LINE "    while i < y {"
            LINE "      sum = sum + i"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    ecs_fini(world);
}

void Eval_while_count_1_4(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 1"
            LINE "  mut sum = 0"
            LINE "  async {"
            LINE "    while i < 4 {"
            LINE "      sum = sum + i"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 4);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 6);

    ecs_fini(world);
}

void Eval_while_count_min_1_2(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = -1"
            LINE "  mut sum = 0"
            LINE "  async {"
            LINE "    while i < 2 {"
            LINE "      sum = sum + i"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 0);

    ecs_fini(world);
}

void Eval_while_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while i < 3"
            LINE "    {"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    ecs_fini(world);
}

void Eval_while_paren_cond(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while (i < 3) {"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    ecs_fini(world);
}

void Eval_while_no_space_before_paren(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while(i < 3) {"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    ecs_fini(world);
}

void Eval_while_false(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 10"
            LINE "  mut ran = false"
            LINE "  async {"
            LINE "    while i < 3 {"
            LINE "      ran = true"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 10);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "ran"), 0);
    test_bool(*(bool*)ecs_meta_get_ptr(&cur), false);

    ecs_fini(world);
}

void Eval_while_bool_cond(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut go = true"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while go {"
            LINE "      i = i + 1"
            LINE "      if i == 4 {"
            LINE "        go = false"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 4);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "go"), 0);
    test_bool(*(bool*)ecs_meta_get_ptr(&cur), false);

    ecs_fini(world);
}

void Eval_while_continue(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  mut sum = 0"
            LINE "  async {"
            LINE "    while i < 5 {"
            LINE "      i = i + 1"
            LINE "      if i == 2 {"
            LINE "        continue"
            LINE "      }"
            LINE "      sum = sum + i"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 5);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 13);

    ecs_fini(world);
}

void Eval_while_continue_same_line(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  mut sum = 0"
            LINE "  async {"
            LINE "    while i < 3 { i = i + 1; if i == 2 { continue }; sum = sum + i }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 4);

    ecs_fini(world);
}

void Eval_while_continue_nested_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  mut sum = 0"
            LINE "  async {"
            LINE "    while i < 3 {"
            LINE "      i = i + 1"
            LINE "      if i > 0 {"
            LINE "        if i == 2 {"
            LINE "          continue"
            LINE "        }"
            LINE "        sum = sum + i"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 4);

    ecs_fini(world);
}

void Eval_while_continue_nested_while(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  mut j = 0"
            LINE "  mut sum = 0"
            LINE "  mut done = 0"
            LINE "  async {"
            LINE "    while i < 2 {"
            LINE "      i = i + 1"
            LINE "      j = 0"
            LINE "      while j < 3 {"
            LINE "        j = j + 1"
            LINE "        if j == 2 {"
            LINE "          continue"
            LINE "        }"
            LINE "        sum = sum + j"
            LINE "      }"
            LINE "      done = done + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "j"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 8);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "done"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    ecs_fini(world);
}

void Eval_while_continue_nested_for(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  mut sum = 0"
            LINE "  mut done = 0"
            LINE "  async {"
            LINE "    while i < 2 {"
            LINE "      i = i + 1"
            LINE "      for j in 0..3 {"
            LINE "        if j == 1 {"
            LINE "          continue"
            LINE "        }"
            LINE "        sum = sum + j"
            LINE "      }"
            LINE "      done = done + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 4);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "done"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    ecs_fini(world);
}

void Eval_for_continue_nested_while(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut j = 0"
            LINE "  mut sum = 0"
            LINE "  mut done = 0"
            LINE "  async {"
            LINE "    for i in 0..2 {"
            LINE "      j = 0"
            LINE "      while j < 3 {"
            LINE "        j = j + 1"
            LINE "        if j == 2 {"
            LINE "          continue"
            LINE "        }"
            LINE "        sum = sum + j"
            LINE "      }"
            LINE "      if i == 0 {"
            LINE "        continue"
            LINE "      }"
            LINE "      done = done + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "sum"), 0);
    test_int(ecs_meta_get_int(&cur), 8);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "done"), 0);
    test_int(ecs_meta_get_int(&cur), 1);

    ecs_fini(world);
}

void Eval_while_w_await(void) {
    ecs_world_t *world = ecs_init();

    eval_future_count = 0;
    eval_cancel_count = 0;
    ecs_os_zeromem(eval_futures);
    ecs_os_zeromem(eval_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"v", ecs_id(ecs_i32_t)}},
        .callback = eval_fetch_callback,
        .cancel = eval_cancel_callback
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while i < 2 {"
            LINE "      const r = await fetch(i)"
            LINE "      i = r"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);
    test_int(eval_future_count, 1);
    test_int(eval_args[0], 0);

    ecs_value_t v = ecs_value(ecs_i32_t, {1});
    test_int(ecs_script_future_resolve(eval_futures[0], &v), 0);
    ecs_script_future_release(eval_futures[0]);

    test_int(ecs_script_tasks_progress(world), 1);
    test_int(eval_future_count, 2);
    test_int(eval_args[1], 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 1);

    v = ecs_value(ecs_i32_t, {2});
    test_int(ecs_script_future_resolve(eval_futures[1], &v), 0);
    ecs_script_future_release(eval_futures[1]);

    test_int(ecs_script_tasks_progress(world), 1);
    test_int(eval_future_count, 2);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    test_int(ecs_script_tasks_progress(world), 0);

    ecs_fini(world);
}

void Eval_while_true_in_script_block(void) {
    ecs_world_t *world = ecs_init();

    eval_future_count = 0;
    eval_cancel_count = 0;
    ecs_os_zeromem(eval_futures);
    ecs_os_zeromem(eval_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"v", ecs_id(ecs_i32_t)}},
        .callback = eval_fetch_callback,
        .cancel = eval_cancel_callback
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "async {"
            LINE "  while true {"
            LINE "    await fetch(1)"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_int(ecs_script_tasks_progress(world), 1);
        test_int(eval_future_count, i + 1);

        ecs_value_t v = ecs_value(ecs_i32_t, {0});
        test_int(ecs_script_future_resolve(eval_futures[i], &v), 0);
        ecs_script_future_release(eval_futures[i]);

    }

    test_int(ecs_script_tasks_progress(world), 1);
    test_int(eval_future_count, 4);
    ecs_script_future_release(eval_futures[3]);

    test_int(eval_cancel_count, 0);
    ecs_delete(world, script);
    test_int(eval_cancel_count, 1);
    test_int(ecs_script_tasks_progress(world), 0);

    ecs_fini(world);
}

void Eval_while_updates_managed_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while i < 3 {"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    test_int(ecs_script_update(world, script, 0,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  async {"
        LINE "    while i < 5 {"
        LINE "      i = i + 1"
        LINE "    }"
        LINE "  }"
        LINE "}"
        LINE "T e"), 0);

    e = ecs_lookup(world, "e");
    test_assert(e != 0);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 0);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 5);

    ecs_fini(world);
}

void Eval_while_two_instances(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  prop max = 1"
            LINE "  mut i = 0"
            LINE "  async {"
            LINE "    while i < max {"
            LINE "      i = i + 1"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "a { T: {max: 2} }"
            LINE "b { T: {max: 5} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(ecs_script_tasks_progress(world), 2);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, a, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, b, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "i"), 0);
    test_int(ecs_meta_get_int(&cur), 5);

    ecs_fini(world);
}

void Eval_while_cond_struct_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut p: Position = {1, 2}"
        LINE "  async {"
        LINE "    while p {"
        LINE "      p = {3, 4}"
        LINE "    }"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_outside_async_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  while i < 3 {"
        LINE "    e {}"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_in_script_root_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "const i = 0"
        LINE "while i < 3 {"
        LINE "  e {}"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_in_entity_scope_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "const i = 0"
        LINE "parent {"
        LINE "  while i < 3 {"
        LINE "    child {}"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_in_for_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "for i in 0..2 {"
        LINE "  while i < 3 {"
        LINE "    e {}"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_missing_scope_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_parse(world, NULL,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  async {"
        LINE "    while i < 3"
        LINE "    i = i + 1"
        LINE "  }"
        LINE "}", &ir_desc, NULL) == NULL);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_missing_cond_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_parse(world, NULL,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  async {"
        LINE "    while {"
        LINE "      i = i + 1"
        LINE "    }"
        LINE "  }"
        LINE "}", &ir_desc, NULL) == NULL);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_continue_outside_loop_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  async {"
        LINE "    i = 1"
        LINE "    continue"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_entity_in_body_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  async {"
        LINE "    while i < 3 {"
        LINE "      i = i + 1"
        LINE "      \"e_{i}\" {}"
        LINE "    }"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_while_to_str(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "template T {"
        LINE "  mut i = 0"
        LINE "  async {"
        LINE "    while i < 3 {"
        LINE "      i = i + 1"
        LINE "    }"
        LINE "  }"
        LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_assert(str != NULL);
    test_assert(strstr(str, "while: (@i < 3) {") != NULL);
    test_assert(strstr(str, "assign: i = (@i + 1)") != NULL);
    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_mut_assign_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 1"
            LINE "  async {"
            LINE "    m = 10"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 1);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 10);

    ecs_fini(world);
}

void Eval_mut_assign_typed_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m: i32 = 1"
            LINE "  async {"
            LINE "    m = 10"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(*(int32_t*)ecs_meta_get_ptr(&cur), 10);

    ecs_fini(world);
}

void Eval_mut_assign_f32_from_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m: f32 = 1"
            LINE "  async {"
            LINE "    m = 10"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_flt(*(float*)ecs_meta_get_ptr(&cur), 10);

    ecs_fini(world);
}

void Eval_mut_assign_f32_from_f64_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m: f32 = 1"
            LINE "  async {"
            LINE "    m = 2.5 * 2"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_flt(*(float*)ecs_meta_get_ptr(&cur), 5);

    ecs_fini(world);
}

void Eval_mut_assign_int_from_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 1"
            LINE "  mut f: f32 = 2.5"
            LINE "  async {"
            LINE "    m = f * 2"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 5);

    ecs_fini(world);
}

void Eval_mut_assign_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = false"
            LINE "  async {"
            LINE "    m = true"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_bool(*(bool*)ecs_meta_get_ptr(&cur), false);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_bool(*(bool*)ecs_meta_get_ptr(&cur), true);

    ecs_fini(world);
}

void Eval_mut_assign_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = \"hello\""
            LINE "  async {"
            LINE "    m = \"world\""
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_str(*(char**)ecs_meta_get_ptr(&cur), "hello");

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_str(*(char**)ecs_meta_get_ptr(&cur), "world");

    ecs_fini(world);
}

void Eval_mut_assign_string_interpolated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  prop v = 5"
            LINE "  mut m = \"\""
            LINE "  async {"
            LINE "    m = \"value_{v}\""
            LINE "  }"
            LINE "}"
            LINE "e { T: {v: 7} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_str(*(char**)ecs_meta_get_ptr(&cur), "value_7");

    ecs_fini(world);
}

void Eval_mut_assign_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "Foo {}"
            LINE "Bar {}"
            LINE "template T {"
            LINE "  mut m = Foo"
            LINE "  async {"
            LINE "    m = Bar"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(e != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_uint(*(ecs_entity_t*)ecs_meta_get_ptr(&cur), foo);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_uint(*(ecs_entity_t*)ecs_meta_get_ptr(&cur), bar);

    ecs_fini(world);
}

void Eval_mut_assign_this(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m: entity = 0"
            LINE "  async {"
            LINE "    m = this"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_uint(*(ecs_entity_t*)ecs_meta_get_ptr(&cur), 0);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_uint(*(ecs_entity_t*)ecs_meta_get_ptr(&cur), e);

    ecs_fini(world);
}

void Eval_mut_assign_struct(void) {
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
        .code = HEAD "template T {"
            LINE "  mut m: Position = {1, 2}"
            LINE "  child { Position: m }"
            LINE "  async {"
            LINE "    m = {3, 4}"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    {
        ecs_entity_t t = ecs_lookup(world, "T");
        test_assert(t != 0);
        ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
        test_assert(mut != 0);
        const void *ptr = ecs_get_id(world, e, mut);
        test_assert(ptr != NULL);
        ecs_meta_cursor_t cur = ecs_meta_cursor(
            world, mut, ECS_CONST_CAST(void*, ptr));
        test_int(ecs_meta_push(&cur), 0);
        test_int(ecs_meta_member(&cur, "m"), 0);
        const Position *p = ecs_meta_get_ptr(&cur);

        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    test_int(ecs_script_tasks_progress(world), 1);
    {
        ecs_entity_t t = ecs_lookup(world, "T");
        test_assert(t != 0);
        ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
        test_assert(mut != 0);
        const void *ptr = ecs_get_id(world, e, mut);
        test_assert(ptr != NULL);
        ecs_meta_cursor_t cur = ecs_meta_cursor(
            world, mut, ECS_CONST_CAST(void*, ptr));
        test_int(ecs_meta_push(&cur), 0);
        test_int(ecs_meta_member(&cur, "m"), 0);
        const Position *p = ecs_meta_get_ptr(&cur);

        test_int(p->x, 3);
        test_int(p->y, 4);
    }

    ecs_entity_t inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const Position *pv = ecs_get_id(world, inst, pos);
    test_assert(pv != NULL);
    test_int(pv->x, 3);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    pv = ecs_get_id(world, inst, pos);
    test_assert(pv != NULL);
    test_int(pv->y, 4);

    ecs_fini(world);
}

void Eval_mut_assign_struct_from_var(void) {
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
        .code = HEAD "const p: Position = {3, 4}"
            LINE "template T {"
            LINE "  mut m: Position = {1, 2}"
            LINE "  async {"
            LINE "    m = p"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    const Position *p = ecs_meta_get_ptr(&cur);

    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Eval_mut_assign_from_prop(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  prop v = 1"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    m = v * 2"
            LINE "  }"
            LINE "}"
            LINE "e { T: {v: 5} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 10);

    ecs_fini(world);
}

void Eval_mut_assign_from_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut a = 3"
            LINE "  mut b = 0"
            LINE "  async {"
            LINE "    b = a + 1"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "a"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "b"), 0);
    test_int(ecs_meta_get_int(&cur), 4);

    ecs_fini(world);
}

void Eval_mut_assign_from_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "const g = 100"
            LINE "template T {"
            LINE "  prop v = 1"
            LINE "  mut m = 0"
            LINE "  const c = v * 3"
            LINE "  async {"
            LINE "    m = g + c"
            LINE "  }"
            LINE "}"
            LINE "e { T: {v: 2} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 106);

    ecs_fini(world);
}

void Eval_mut_assign_from_local_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    const x = 5"
            LINE "    const y = x * 2"
            LINE "    m = y + 1"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 11);

    ecs_fini(world);
}

void Eval_mut_assign_twice(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 1"
            LINE "  async {"
            LINE "    m = m + 1"
            LINE "    m = m * 10"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 20);

    ecs_fini(world);
}

void Eval_mut_assign_two_muts(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut a = 1"
            LINE "  mut b = 2"
            LINE "  async {"
            LINE "    a = 10"
            LINE "    b = 20"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "a"), 0);
    test_int(ecs_meta_get_int(&cur), 10);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "b"), 0);
    test_int(ecs_meta_get_int(&cur), 20);

    ecs_fini(world);
}

void Eval_mut_assign_updates_child(void) {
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
        .code = HEAD "template T {"
            LINE "  prop v = 1"
            LINE "  mut m = 0"
            LINE "  child { Position: {v, m} }"
            LINE "  async {"
            LINE "    m = 7"
            LINE "  }"
            LINE "}"
            LINE "e { T: {v: 5} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const Position *p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->x, 5);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->y, 0);

    test_int(ecs_script_tasks_progress(world), 1);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->x, 5);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->y, 7);

    ecs_fini(world);
}

void Eval_mut_assign_updates_conditional(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut hover = false"
            LINE "  if hover {"
            LINE "    on {}"
            LINE "  } else {"
            LINE "    off {}"
            LINE "  }"
            LINE "  async {"
            LINE "    hover = true"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    test_assert(ecs_lookup(world, "e.on") == 0);
    test_assert(ecs_lookup(world, "e.off") != 0);

    test_int(ecs_script_tasks_progress(world), 1);
    test_assert(ecs_lookup(world, "e.on") != 0);
    test_assert(ecs_lookup(world, "e.off") == 0);

    ecs_fini(world);
}

void Eval_mut_assign_same_value_no_update(void) {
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
        .code = HEAD "template T {"
            LINE "  mut m = 5"
            LINE "  child { Position: {m, 0} }"
            LINE "  async {"
            LINE "    m = 5"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    ecs_entity_t pos = ecs_lookup(world, "Position");
    const Position *before = ecs_get_id(world, child, pos);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 5);

    test_assert(ecs_lookup(world, "e.child") == child);
    test_assert(ecs_get_id(world, child, pos) == before);

    ecs_entity_t inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    ecs_entity_t pos_1 = ecs_lookup(world, "Position");
    test_assert(pos_1 != 0);
    const Position *p = ecs_get_id(world, inst, pos_1);
    test_assert(p != NULL);
    test_int(p->x, 5);

    ecs_fini(world);
}

void Eval_mut_assign_after_await(void) {
    ecs_world_t *world = ecs_init();

    eval_future_count = 0;
    eval_cancel_count = 0;
    ecs_os_zeromem(eval_futures);
    ecs_os_zeromem(eval_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"v", ecs_id(ecs_i32_t)}},
        .callback = eval_fetch_callback,
        .cancel = eval_cancel_callback
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    const r = await fetch(1)"
            LINE "    m = r * 2"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 0);

    ecs_value_t v = ecs_value(ecs_i32_t, {21});
    test_int(ecs_script_future_resolve(eval_futures[0], &v), 0);
    ecs_script_future_release(eval_futures[0]);

    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 42);

    ecs_fini(world);
}

void Eval_mut_assign_in_if(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  prop v = 1"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    if v > 3 {"
            LINE "      m = 1"
            LINE "    } else {"
            LINE "      m = 2"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "a { T: {v: 5} }"
            LINE "b { T: {v: 1} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(ecs_script_tasks_progress(world), 2);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, a, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, b, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 2);

    ecs_fini(world);
}

void Eval_mut_assign_in_for(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    for i in 1..4 {"
            LINE "      m = m + i"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 6);

    ecs_fini(world);
}

void Eval_mut_assign_in_try_catch(void) {
    ecs_world_t *world = ecs_init();

    eval_future_count = 0;
    eval_cancel_count = 0;
    ecs_os_zeromem(eval_futures);
    ecs_os_zeromem(eval_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"v", ecs_id(ecs_i32_t)}},
        .callback = eval_fetch_callback,
        .cancel = eval_cancel_callback
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    try {"
            LINE "      m = 1"
            LINE "      await fetch(1)"
            LINE "      m = 2"
            LINE "    } catch {"
            LINE "      m = 3"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 1);

    test_int(ecs_script_future_reject(eval_futures[0], "failed"), 0);
    ecs_script_future_release(eval_futures[0]);
    test_int(ecs_script_tasks_progress(world), 1);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, e, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 3);

    ecs_fini(world);
}

void Eval_mut_assign_two_instances(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "template T {"
            LINE "  prop v = 1"
            LINE "  mut m = 0"
            LINE "  async {"
            LINE "    m = v * 10"
            LINE "  }"
            LINE "}"
            LINE "a { T: {v: 1} }"
            LINE "b { T: {v: 2} }"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    test_int(ecs_script_tasks_progress(world), 2);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    const void *ptr = ecs_get_id(world, a, mut);
    test_assert(ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 10);

    t = ecs_lookup(world, "T");
    test_assert(t != 0);
    mut = ecs_lookup_child(world, t, "mut");
    test_assert(mut != 0);
    ptr = ecs_get_id(world, b, mut);
    test_assert(ptr != NULL);
    cur = ecs_meta_cursor(
        world, mut, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "m"), 0);
    test_int(ecs_meta_get_int(&cur), 20);

    ecs_fini(world);
}

void Eval_mut_assign_then_set_from_c(void) {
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
        .code = HEAD "template T {"
            LINE "  mut m: i32 = 0"
            LINE "  child { Position: {m, 0} }"
            LINE "  async {"
            LINE "    m = 7"
            LINE "  }"
            LINE "}"
            LINE "T e"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    test_int(ecs_script_tasks_progress(world), 1);

    ecs_entity_t inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const Position *p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->x, 7);

    ecs_entity_t mut = ecs_lookup(world, "T.mut");
    test_assert(mut != 0);
    int32_t v = 9;
    ecs_set_id(world, e, mut, sizeof(int32_t), &v);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    p = ecs_get_id(world, inst, pos);
    test_assert(p != NULL);
    test_int(p->x, 9);

    ecs_fini(world);
}

void Eval_mut_assign_to_str(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "template T {"
        LINE "  mut m = 0"
        LINE "  async {"
        LINE "    m = 10 + 2"
        LINE "  }"
        LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_assert(str != NULL);
    test_assert(strstr(str, "assign: m = (10 + 2)") != NULL);
    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_mut_assign_to_prop_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  prop v = 1"
        LINE "  async {"
        LINE "    v = 2"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_to_const_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  const c = 1"
        LINE "  async {"
        LINE "    c = 2"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_to_local_const_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut m = 1"
        LINE "  async {"
        LINE "    const c = 1"
        LINE "    c = 2"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_to_this_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "Foo {}"
        LINE "template T {"
        LINE "  mut m = 1"
        LINE "  async {"
        LINE "    this = Foo"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_outside_async_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut m = 1"
        LINE "  m = 2"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_in_script_root_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "const m = 1"
        LINE "m = 2", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_in_script_async(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = HEAD "export mut m = 1"
            LINE "async {"
            LINE "  m = 2"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t m = ecs_lookup(world, "m");
    test_assert(m != 0);

    ecs_script_tasks_progress(world);

    ecs_value_t v = ecs_mut_var_get(world, m);
    test_assert(v.ptr != NULL);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, v.type, v.ptr);
    test_int(ecs_meta_get_int(&cur), 2);

    ecs_fini(world);
}

void Eval_mut_assign_unknown_var_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut m = 1"
        LINE "  async {"
        LINE "    unknown = 2"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_member_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut m: Position = {1, 2}"
        LINE "  async {"
        LINE "    m.z = 5"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_string_to_int_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut m = 1"
        LINE "  async {"
        LINE "    m = \"hello\""
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_int_to_string_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template T {"
        LINE "  mut m = \"hello\""
        LINE "  async {"
        LINE "    m = 10"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_struct_to_int_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "const p: Position = {1, 2}"
        LINE "template T {"
        LINE "  mut m = 1"
        LINE "  async {"
        LINE "    m = p"
        LINE "  }"
        LINE "}", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_mut_assign_missing_expr_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_parse(world, NULL,
        HEAD "template T {"
        LINE "  mut m = 1"
        LINE "  async {"
        LINE "    m ="
        LINE "  }"
        LINE "}", &ir_desc, NULL) == NULL);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_struct_wo_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Facade()"
    LINE "e { Facade }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t facade = ecs_lookup(world, "Facade");
    test_assert(facade != 0);

    const EcsStruct *st = ecs_get(world, facade, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 0);

    const EcsComponent *c = ecs_get(world, facade, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 1);
    test_int(c->alignment, 1);

    const EcsType *t = ecs_get(world, facade, EcsType);
    test_assert(t != NULL);
    test_assert(t->kind == EcsStructType);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, facade));

    char dummy = 0;
    char *str = ecs_ptr_to_expr(world, facade, &dummy);
    test_str(str, "{}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Eval_typed_var_w_semicolon(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 = 10; Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_semicolon_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo { const v: f32 = 10; Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_before_scope_close(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "Foo { Position: {10, 20}; const v: f32 = 30 }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_trailing_whitespace(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 = 10  "
    LINE "Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_trailing_comment(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 = 10 // comment"
    LINE "Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_trailing_multiline_comment(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 = 10 /* comment */"
    LINE "Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_crlf(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 = 10\r\n"
    HEAD "Foo { Position: {v, 20} }\r\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_export_typed_var_w_semicolon(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const v: i32 = 10; Foo {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_entity_t v = ecs_lookup(world, "v");
    test_assert(v != 0);

    ecs_value_t value = ecs_const_var_get(world, v);
    test_assert(value.type != 0);
    test_assert(value.ptr != NULL);

    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_new_entity_members_newline_separated(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Color(r: u8, g: u8, b: u8)"
    LINE "struct TrafficLight(red: entity, orange: entity)"
    LINE "e {"
    LINE "  TrafficLight: {"
    LINE "    red: new { Color: {255, 0, 0} }"
    LINE "    orange: new { Color: {255, 128, 0} }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t light = ecs_lookup(world, "TrafficLight");
    test_assert(light != 0);

    const ecs_entity_t *ptr = ecs_get_id(world, e, light);
    test_assert(ptr != NULL);
    test_assert(ptr[0] != 0);
    test_assert(ptr[1] != 0);
    test_assert(ptr[0] != ptr[1]);

    ecs_fini(world);
}

void Eval_newline_separated_numbers(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: f32, y: f32)"
    LINE "e {"
    LINE "  Point: {"
    LINE "    10"
    LINE "    20"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t point = ecs_lookup(world, "Point");
    test_assert(point != 0);

    const float *ptr = ecs_get_id(world, e, point);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], 20);

    ecs_fini(world);
}

void Eval_newline_separated_negative_numbers(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: f32, y: f32)"
    LINE "e {"
    LINE "  Point: {"
    LINE "    10"
    LINE "    -20"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t point = ecs_lookup(world, "Point");
    test_assert(point != 0);

    const float *ptr = ecs_get_id(world, e, point);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], -20);

    ecs_fini(world);
}

void Eval_newline_separated_vector_numbers(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: f32, y: f32)"
    LINE "const v = ["
    LINE "  10"
    LINE "  20"
    LINE "]"
    LINE "e { Point: {v[0], v[1]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t point = ecs_lookup(world, "Point");
    test_assert(point != 0);

    const float *ptr = ecs_get_id(world, e, point);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], 20);

    ecs_fini(world);
}

void Eval_newline_separated_nested_vectors(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: f32, y: f32)"
    LINE "const v = ["
    LINE "  [10, 20]"
    LINE "  [30]"
    LINE "]"
    LINE "e { Point: {v[0][1], v[1][0]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t point = ecs_lookup(world, "Point");
    test_assert(point != 0);

    const float *ptr = ecs_get_id(world, e, point);
    test_assert(ptr != NULL);
    test_int(ptr[0], 20);
    test_int(ptr[1], 30);

    ecs_fini(world);
}

void Eval_newline_separated_array_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Segment(start: {f32, count: 2}, stop: {f32, count: 2})"
    LINE "e {"
    LINE "  Segment: {"
    LINE "    [10, 20]"
    LINE "    [30, 40]"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t segment = ecs_lookup(world, "Segment");
    test_assert(segment != 0);

    const float *ptr = ecs_get_id(world, e, segment);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], 20);
    test_int(ptr[2], 30);
    test_int(ptr[3], 40);

    ecs_fini(world);
}

void Eval_newline_separated_template_args(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "}"
    LINE "Tree e("
    LINE "  10"
    LINE "  20"
    LINE ")";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const float *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    test_int(ptr[0], 10);
    test_int(ptr[1], 20);

    ecs_fini(world);
}

void Eval_newline_separated_function_args(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn sub(a: f32, b: f32) -> f32 { a - b }"
    LINE "struct Value(x: f32)"
    LINE "e {"
    LINE "  Value: {sub("
    LINE "    30"
    LINE "    10"
    LINE "  )}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t value = ecs_lookup(world, "Value");
    test_assert(value != 0);

    const float *ptr = ecs_get_id(world, e, value);
    test_assert(ptr != NULL);
    test_int(ptr[0], 20);

    ecs_fini(world);
}

void Eval_multiline_string_escaped_backslash(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "String"}),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "Foo { String: {value: `a\\\\`} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const String *ptr = ecs_get(world, foo, String);
    test_assert(ptr != NULL);
    test_str(ptr->value, "a\\");

    ecs_fini(world);
}

void Eval_multiline_string_escaped_backtick(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "String"}),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "Foo { String: {value: `a\\`b`} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const String *ptr = ecs_get(world, foo, String);
    test_assert(ptr != NULL);
    test_str(ptr->value, "a`b");

    ecs_fini(world);
}

void Eval_with_newline_after_comma(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    const char *expr =
    HEAD "with TagA,"
    LINE "     TagB {"
    LINE "  Foo {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, TagA));
    test_assert(ecs_has(world, foo, TagB));

    ecs_fini(world);
}

void Eval_pair_scope_open_on_next_line(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Rel {}"
    LINE "Tgt {}"
    LINE "(Rel, Tgt)"
    LINE "{"
    LINE "  child {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t tgt = ecs_lookup(world, "Tgt");
    ecs_entity_t child = ecs_lookup(world, "child");
    test_assert(rel != 0);
    test_assert(tgt != 0);
    test_assert(child != 0);
    test_assert(ecs_has_pair(world, child, rel, tgt));

    ecs_fini(world);
}

void Eval_if_not_wo_space(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const t = false"
    LINE "if!$t {"
    LINE "  Foo {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_fini(world);
}

void Eval_keyword_member_w_space_before_colon(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t in;
    } KwRange;

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "KwRange"}),
        .members = {
            {"in", ecs_id(ecs_i32_t)}
        }
    });

    const char *expr =
    HEAD "const r: KwRange = {in : 2}"
    LINE "e { KwRange: {in: $r.in + 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const KwRange *ptr = ecs_get_id(world, e, t);
    test_assert(ptr != NULL);
    test_int(ptr->in, 3);

    ecs_fini(world);
}

void Eval_using_wildcard_long_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "abcdefghijklmn" });
    ecs_entity_t mod = ecs_entity(world, { .name = "Mod", .parent = parent });
    ecs_entity_t foo = ecs_entity(world, { .name = "Foo", .parent = mod });

    const char *expr =
    HEAD "using abcdefghijklmn.*"
    LINE "e { Foo }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));

    ecs_fini(world);
}

void Eval_ir_to_str_before_eval(void) {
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
    HEAD "const v = 10"
    LINE "e { Position: {$v, 20} }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ir_to_str(script);
    test_assert(str != NULL);
    test_assert(strstr(str, "ComponentBegin") != NULL);
    ecs_os_free(str);

    test_assert(ecs_lookup(world, "e") == 0);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_script_free(script);

    ecs_fini(world);
}

void Eval_ir_to_str_w_async_block(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "async {"
    LINE "  const x = 10"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    char *str = ecs_script_ir_to_str(script);
    test_assert(str != NULL);
    test_assert(strstr(str, "async block") != NULL);
    ecs_os_free(str);

    ecs_script_free(script);

    ecs_fini(world);
}

void Eval_tree_parent_w_annot_before_entity(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD "@tree Parent"
    LINE "@brief hello"
    LINE "e {"
    LINE "  f { }"
    LINE "  export const x = 10"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t f = ecs_lookup_child(world, e, "f");
    test_assert(f != 0);

    test_assert(ecs_has_pair(world, f, EcsChildOf, e));
    test_assert(ecs_has(world, f, EcsParent));

    const EcsParent *p = ecs_get(world, f, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, e);

    ecs_fini(world);
}

static ecs_entity_t update_from_system_script = 0;

static void UpdateScriptSystem(ecs_iter_t *it) {
    test_int(ecs_script_update(
        it->world, update_from_system_script, 0, "Foo {}\ne { Foo }"), 0);
}

void Eval_update_script_from_system(void) {
    ecs_world_t *world = ecs_init();

    update_from_system_script = ecs_script(world, {
        .code = "f {}",
        .ir = ir_enabled
    });
    test_assert(update_from_system_script != 0);
    test_assert(ecs_lookup(world, "f") != 0);

    ECS_SYSTEM(world, UpdateScriptSystem, EcsOnUpdate, 0);

    ecs_progress(world, 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_lookup(world, "f") == 0);

    ecs_fini(world);
}

void Eval_struct_member_w_vector_type_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "vector Points(type: f32)"
    LINE "struct Body(trail: Points)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t points = ecs_lookup(world, "Points");
    test_assert(points != 0);
    const EcsVector *vec = ecs_get(world, points, EcsVector);
    test_assert(vec != NULL);
    test_uint(vec->type, ecs_id(ecs_f32_t));

    ecs_entity_t body = ecs_lookup(world, "Body");
    test_assert(body != 0);
    ecs_entity_t trail = ecs_lookup(world, "Body.trail");
    test_assert(trail != 0);
    const EcsMember *m = ecs_get(world, trail, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, points);

    const EcsComponent *c = ecs_get(world, body, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(ecs_vec_t));

    ecs_fini(world);
}

void Eval_struct_member_w_array_type_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "array Points(type: f32, count: 3)"
    LINE "struct Body(trail: Points)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t points = ecs_lookup(world, "Points");
    test_assert(points != 0);
    const EcsArray *arr = ecs_get(world, points, EcsArray);
    test_assert(arr != NULL);
    test_uint(arr->type, ecs_id(ecs_f32_t));
    test_int(arr->count, 3);

    ecs_entity_t body = ecs_lookup(world, "Body");
    test_assert(body != 0);
    ecs_entity_t trail = ecs_lookup(world, "Body.trail");
    test_assert(trail != 0);
    const EcsMember *m = ecs_get(world, trail, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, points);

    const EcsComponent *c = ecs_get(world, body, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 3 * ECS_SIZEOF(float));

    ecs_fini(world);
}

void Eval_vector_type_w_member_struct_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "Elem { x { member: {type: f32} } }"
    LINE "Points { vector: {type: Elem} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t elem = ecs_lookup(world, "Elem");
    test_assert(elem != 0);
    ecs_entity_t points = ecs_lookup(world, "Points");
    test_assert(points != 0);
    const EcsVector *vec = ecs_get(world, points, EcsVector);
    test_assert(vec != NULL);
    test_uint(vec->type, elem);

    ecs_fini(world);
}

void Eval_vector_type_decl_as_component_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "vector Points(type: f32)"
    LINE "e { Points: [1, 2, 3] }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t points = ecs_lookup(world, "Points");
    test_assert(points != 0);
    const EcsVector *vec = ecs_get(world, points, EcsVector);
    test_assert(vec != NULL);
    test_uint(vec->type, ecs_id(ecs_f32_t));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const ecs_vec_t *v = ecs_get_id(world, e, points);
    test_assert(v != NULL);
    test_int(ecs_vec_count(v), 3);
    const float *elems = ecs_vec_first(v);
    test_flt(elems[0], 1);
    test_flt(elems[1], 2);
    test_flt(elems[2], 3);

    ecs_fini(world);
}

void Eval_array_type_decl_as_component_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "array Points(type: f32, count: 3)"
    LINE "e { Points: [1, 2, 3] }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t points = ecs_lookup(world, "Points");
    test_assert(points != 0);
    const EcsArray *arr = ecs_get(world, points, EcsArray);
    test_assert(arr != NULL);
    test_uint(arr->type, ecs_id(ecs_f32_t));
    test_int(arr->count, 3);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const float *elems = ecs_get_id(world, e, points);
    test_assert(elems != NULL);
    test_flt(elems[0], 1);
    test_flt(elems[1], 2);
    test_flt(elems[2], 3);

    ecs_fini(world);
}

void Eval_struct_member_w_map_type_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "map Lookup(key_type: i32, type: f32)"
    LINE "struct Body(values: Lookup)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t lookup = ecs_lookup(world, "Lookup");
    test_assert(lookup != 0);
    const EcsMap *map = ecs_get(world, lookup, EcsMap);
    test_assert(map != NULL);
    test_uint(map->key_type, ecs_id(ecs_i32_t));
    test_uint(map->type, ecs_id(ecs_f32_t));

    ecs_entity_t body = ecs_lookup(world, "Body");
    test_assert(body != 0);
    ecs_entity_t values = ecs_lookup(world, "Body.values");
    test_assert(values != 0);
    const EcsMember *m = ecs_get(world, values, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, lookup);

    const EcsComponent *c = ecs_get(world, body, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(ecs_map_t));

    ecs_fini(world);
}

void Eval_struct_member_w_primitive_type_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "primitive Float(kind: F64)"
    LINE "struct Body(mass: Float)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t flt = ecs_lookup(world, "Float");
    test_assert(flt != 0);
    const EcsPrimitive *p = ecs_get(world, flt, EcsPrimitive);
    test_assert(p != NULL);
    test_int(p->kind, EcsF64);

    ecs_entity_t body = ecs_lookup(world, "Body");
    test_assert(body != 0);
    ecs_entity_t mass = ecs_lookup(world, "Body.mass");
    test_assert(mass != 0);
    const EcsMember *m = ecs_get(world, mass, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, flt);

    const EcsComponent *c = ecs_get(world, body, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(double));

    ecs_fini(world);
}

void Eval_map_type_w_member_struct_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "Elem { x { member: {type: f32} } }"
    LINE "Lookup { map: {key_type: i32, type: Elem} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t elem = ecs_lookup(world, "Elem");
    test_assert(elem != 0);
    ecs_entity_t lookup = ecs_lookup(world, "Lookup");
    test_assert(lookup != 0);
    const EcsMap *map = ecs_get(world, lookup, EcsMap);
    test_assert(map != NULL);
    test_uint(map->key_type, ecs_id(ecs_i32_t));
    test_uint(map->type, elem);

    ecs_fini(world);
}

void Eval_map_type_decl_as_component_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "map Lookup(key_type: i32, type: f32)"
    LINE "e { Lookup: [10: 1, 20: 2] }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t lookup = ecs_lookup(world, "Lookup");
    test_assert(lookup != 0);
    const EcsMap *map = ecs_get(world, lookup, EcsMap);
    test_assert(map != NULL);
    test_uint(map->key_type, ecs_id(ecs_i32_t));
    test_uint(map->type, ecs_id(ecs_f32_t));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const ecs_map_t *v = ecs_get_id(world, e, lookup);
    test_assert(v != NULL);
    test_int(ecs_map_count(v), 2);
    ecs_map_val_t *elem = ecs_map_get(v, 10);
    test_assert(elem != NULL);
    test_flt(*(float*)elem, 1);
    elem = ecs_map_get(v, 20);
    test_assert(elem != NULL);
    test_flt(*(float*)elem, 2);

    ecs_fini(world);
}

void Eval_primitive_type_decl_as_component_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "primitive Float(kind: F32)"
    LINE "e { Float: 10.5 }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t flt = ecs_lookup(world, "Float");
    test_assert(flt != 0);
    const EcsPrimitive *p = ecs_get(world, flt, EcsPrimitive);
    test_assert(p != NULL);
    test_int(p->kind, EcsF32);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const float *v = ecs_get_id(world, e, flt);
    test_assert(v != NULL);
    test_flt(*v, 10.5);

    ecs_fini(world);
}

void Eval_primitive_type_w_kind_u64_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "primitive Big(kind: U64)"
    LINE "primitive Ptr(kind: UPtr)"
    LINE "struct Body(a: Big, b: Ptr)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t big = ecs_lookup(world, "Big");
    test_assert(big != 0);
    const EcsPrimitive *p = ecs_get(world, big, EcsPrimitive);
    test_assert(p != NULL);
    test_int(p->kind, EcsU64);

    ecs_entity_t ptr = ecs_lookup(world, "Ptr");
    test_assert(ptr != 0);
    p = ecs_get(world, ptr, EcsPrimitive);
    test_assert(p != NULL);
    test_int(p->kind, EcsUPtr);

    ecs_entity_t body = ecs_lookup(world, "Body");
    test_assert(body != 0);
    const EcsComponent *c = ecs_get(world, body, EcsComponent);
    test_assert(c != NULL);
    typedef struct { uint64_t a; uintptr_t b; } Body;
    test_int(c->size, ECS_SIZEOF(Body));

    ecs_fini(world);
}

void Eval_reopen_entity_overwrite_component_warns(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  Position: {10, 20}"
    LINE "  Velocity: {1, 2}"
    LINE "}"
    LINE "e {"
    LINE "  Position: {20, 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 1);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_reopen_entity_different_component_no_warn(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE "e {"
    LINE "  Velocity: {1, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 0);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_reopen_entity_overwrite_pair_warns(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "e {"
    LINE "  (Position, Rel): {10, 20}"
    LINE "  (Position, Tgt): {10, 20}"
    LINE "}"
    LINE "e {"
    LINE "  (Position, Tgt): {20, 30}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 1);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_named_entity_in_for_loop_warns(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in 0..10 {"
    LINE "  e {"
    LINE "    Position: {20, 30}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 1);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_named_child_in_for_loop_warns(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in 0..10 {"
    LINE "  parent {"
    LINE "    child {"
    LINE "      Position: {i, 30}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 1);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_interpolated_name_in_for_loop_no_warn(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in 0..10 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, 30}"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 0);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_child_of_interpolated_name_in_for_loop_no_warn(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "for i in 0..10 {"
    LINE "  \"parent_{i}\" {"
    LINE "    child {"
    LINE "      Position: {i, 30}"
    LINE "    }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 0);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_named_entity_w_tag_in_for_loop_no_warn(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = eval_overwrite_warn_callback;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-2);
    eval_overwrite_warn_count = 0;

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "for i in 0..10 {"
    LINE "  e {"
    LINE "    Tag"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(eval_overwrite_warn_count, 0);

    ecs_fini(world);

    ecs_os_set_api_defaults();
    ecs_log_set_level(-1);
}

void Eval_fini_w_prefab_hierarchy_w_inherited_child(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "a { prefab A {} }"
    LINE "b {"
    LINE "  prefab B { c {} }"
    LINE "  prefab C : b.B {}"
    LINE "}"
    LINE "x : b.C {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "b.B.c") != 0);
    test_assert(ecs_lookup(world, "x") != 0);

    ecs_fini(world);
}

void Eval_typed_var_w_multiline_binary_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 = 10 +"
    LINE "  5 *"
    LINE "  2"
    LINE "Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_multiline_conditional(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const s: i32 = 1"
    LINE "const v: f32 = s == 0 ? 10 :"
    LINE "  s == 1 ? 30 : 40"
    LINE "Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_typed_var_w_newline_after_assign(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const v: f32 ="
    LINE "  10"
    LINE "Foo { Position: {v, 20} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Eval_redefine_struct_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });

    test_assert(ecs_script_update(world, a, 0, "struct S(x: f32)") == 0);

    ecs_entity_t s = ecs_lookup(world, "S");
    test_assert(s != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, b, 0,
        "struct S(x: f32, y: f64[4096])") != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "S.y") == 0);

    const EcsStruct *st = ecs_get(world, s, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 1);

    const EcsComponent *c = ecs_get(world, s, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(float));

    ecs_fini(world);
}

void Eval_redefine_struct_w_scope_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "struct S { x { member: {f32} } }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t s = ecs_lookup(world, "S");
    test_assert(s != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "struct S { x { member: {f32} } y { member: {f64} } }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_lookup(world, "S.y") == 0);

    const EcsStruct *st = ecs_get(world, s, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 1);

    const EcsComponent *c = ecs_get(world, s, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(float));

    ecs_fini(world);
}

void Eval_redefine_enum_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "enum E(Red, Green)"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "E");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "enum E(Red, Green, Blue)"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_lookup(world, "E.Blue") == 0);

    test_assert(ecs_has(world, e, EcsEnum));
    const EcsConstants *constants = ecs_get(world, e, EcsConstants);
    test_assert(constants != NULL);
    test_int(ecs_vec_count(&constants->ordered_constants), 2);

    ecs_fini(world);
}

void Eval_redefine_bitmask_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "bitmask B(Bacon, Lettuce)"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "B");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "bitmask B(Bacon, Lettuce, Tomato)"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_lookup(world, "B.Tomato") == 0);

    test_assert(ecs_has(world, e, EcsBitmask));
    const EcsConstants *constants = ecs_get(world, e, EcsConstants);
    test_assert(constants != NULL);
    test_int(ecs_vec_count(&constants->ordered_constants), 2);

    ecs_fini(world);
}

void Eval_add_tag_to_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_pair(world, e, ecs_id(EcsScript), a));

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "e { Bar }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_lookup(world, "e") == e);
    test_assert(ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Bar));
    test_assert(ecs_has_pair(world, e, ecs_id(EcsScript), a));
    test_assert(!ecs_has_pair(world, e, ecs_id(EcsScript), b));

    ecs_fini(world);
}

void Eval_add_pair_to_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "e { (Rel, Tgt) }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_has(world, e, Foo));
    test_assert(!ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Eval_set_component_on_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Position: {10, 20} }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "e { Position: {30, 40} }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_add_component_to_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "e { Position: {30, 40} }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Eval_add_base_to_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_entity(world, { .name = "base" });

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "e : base {}"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_has(world, e, Foo));
    test_assert(!ecs_has_pair(world, e, EcsIsA, base));

    ecs_fini(world);
}

void Eval_set_kind_of_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "Prefab e {}"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    ecs_iter_t it = ecs_each_id(world, EcsPrefab);
    test_bool(ecs_iter_is_true(&it), false);
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Eval_annotate_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "@brief A description\ne {}"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_has(world, e, Foo));
    test_str(ecs_doc_get_brief(world, e), NULL);

    ecs_fini(world);
}

void Eval_with_tag_on_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "with Bar { e {} }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Eval_add_tag_to_child_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "p { c { Foo } }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t c = ecs_lookup(world, "p.c");
    test_assert(c != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "p { c { Bar } }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_lookup(world, "p.c") == c);
    test_assert(ecs_has(world, c, Foo));
    test_assert(!ecs_has(world, c, Bar));

    ecs_fini(world);
}

void Eval_add_tag_in_if_to_entity_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "e { Foo }"
    });
    test_assert(a != 0);
    test_assert(ecs_get(world, a, EcsScript)->error == NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "b" }),
        .code = "const x = 10\ne { if $x > 5 { Bar } }"
    });
    ecs_log_set_level(-1);
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    test_assert(ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Eval_retype_member_of_struct_owned_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });

    test_assert(ecs_script_update(world, a, 0, "struct S(x: u64)") == 0);

    ecs_entity_t x = ecs_lookup(world, "S.x");
    test_assert(x != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, b, 0,
        "S { x { flecs.meta.member: {type: flecs.meta.string} } }") != 0);
    ecs_log_set_level(-1);

    const EcsMember *m = ecs_get(world, x, EcsMember);
    test_assert(m != NULL);
    test_uint(m->type, ecs_id(ecs_u64_t));

    ecs_fini(world);
}

void Eval_retype_member_of_builtin_struct(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_entity(world, { .name = "a" });

    ecs_log_set_level(-4);
    ecs_script_update(world, a, 0,
        "flecs { meta { array { type { "
        "flecs.meta.member: {type: flecs.meta.string} } } } }");
    ecs_log_set_level(-1);

    const EcsStruct *st = ecs_get(world, ecs_id(EcsArray), EcsStruct);
    test_assert(st != NULL);
    const ecs_member_t *m = ecs_vec_first_t(&st->members, ecs_member_t);
    test_str(m[0].name, "type");
    test_uint(m[0].type, ecs_id(ecs_entity_t));

    ecs_entity_t t = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 2 });
    char *json = ecs_ptr_to_json(world, ecs_id(EcsArray),
        ecs_get(world, t, EcsArray));
    test_str(json, "{\"type\":\"flecs.meta.i32\", \"count\":2}");
    ecs_os_free(json);

    ecs_fini(world);
}

void Eval_match_on_struct_value(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: f32, y: f32)"
    LINE "const p: Point = {1, 2}"
    LINE "const t = match p { {1, 2}: 1; _: 2 }"
    LINE "";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_update_script_w_existing_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ecs_entity_t e = ecs_entity(world, { .name = "Player" });
    ecs_entity_t s = ecs_entity(world, { .name = "s" });

    test_assert(ecs_script_update(world, s, 0, "Player { Foo }") == 0);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_script_update(world, s, 0, "") == 0);
    test_assert(ecs_is_alive(world, e));

    ecs_fini(world);
}

void Eval_ir_template_mut_fn_call(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_script_eval_desc_t desc = { .ir = true };
    test_assert(ecs_script_run_w_desc(world, "test",
        "fn strf(x: string) -> string { x }\n"
        "template T {\n"
        "  mut y: bool = strf(\"a\") == \"x\"\n"
        "}\n"
        "t { T: {} }\n"
        "e { Position: {--0.5, 2} }\n", &desc, NULL) == 0);

    ecs_entity_t tmpl = ecs_lookup(world, "T");
    test_assert(tmpl != 0);
    ecs_entity_t mut = ecs_lookup_child(world, tmpl, "mut");
    test_assert(mut != 0);
    const EcsStruct *st = ecs_get(world, mut, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 1);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "y");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type,
        ecs_id(ecs_bool_t));
    test_int(ecs_vec_get_t(&st->members, ecs_member_t, 0)->offset, 0);

    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);
    const bool *y = ecs_get_id(world, t, mut);
    test_assert(y != NULL);
    test_bool(*y, false);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_flt(p->x, 0.5);
    test_flt(p->y, 2);

    ecs_fini(world);
}

static void eval_abort_invalid_parameter(void) {
    test_str(ecs_strerror(ecs_log_last_error()),
        ecs_strerror(ECS_INVALID_PARAMETER));
    test_abort();
}

void Eval_script_clear_not_alive_instance(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.abort_ = eval_abort_invalid_parameter;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-5);

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "e {}"
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_new(world);
    ecs_delete(world, inst);

    test_expect_abort();
    ecs_script_clear(world, s, inst);
}

void Eval_script_update_not_alive_instance(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.abort_ = eval_abort_invalid_parameter;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-5);

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "e {}"
    });
    test_assert(s != 0);

    ecs_entity_t inst = ecs_new(world);
    ecs_delete(world, inst);

    test_expect_abort();
    ecs_script_update(world, s, inst, "e {}");
}

void Eval_script_init_wo_code(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.abort_ = eval_abort_invalid_parameter;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-5);

    ecs_world_t *world = ecs_init();

    test_expect_abort();
    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" })
    });
}

void Eval_component_larger_than_stack(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Big(v: array(f64, 2000000))"
    LINE "e { Big: {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t big = ecs_lookup(world, "Big");
    test_assert(big != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const double *v = ecs_get_id(world, e, big);
    test_assert(v != NULL);
    test_assert(v[0] == 0);
    test_assert(v[1999999] == 0);

    ecs_fini(world);
}

void Eval_set_component_size_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    const char *expr =
    HEAD "Position { flecs.core.Component: {size: 4096, alignment: 8} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    const EcsComponent *c = ecs_get(world, ecs_id(Position), EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(Position));
    test_int(c->alignment, ECS_ALIGNOF(Position));

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(Position));
    test_assert(ti != NULL);
    test_int(ti->size, ECS_SIZEOF(Position));
    test_int(ti->alignment, ECS_ALIGNOF(Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Eval_add_relationship_as_tag(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e { ChildOf }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_eval_function_deleted_after_parse(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .code = "fn f() -> i32 { 5 }"
    });
    test_assert(s != 0);

    const char *expr =
    HEAD "const x = f()";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_script_update(world, s, 0, "") == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Eval_eval_module_deleted_after_parse(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, {
        .code = "foo {}"
    });
    test_assert(s != 0);

    const char *expr =
    HEAD "module foo"
    LINE "e {}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_script_update(world, s, 0, "") == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

typedef struct { char value; } OpaqueChar;

static void OpaqueChar_assign_char(void *ptr, char value) {
    ((OpaqueChar*)ptr)->value = value;
}

void Eval_opaque_assign_char_out_of_signed_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueChar);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueChar),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = OpaqueChar_assign_char
    });

    test_assert(ecs_script_run_w_desc(world, NULL, "e { OpaqueChar: 200 }", &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const OpaqueChar *v = ecs_get(world, e, OpaqueChar);
    test_assert(v != NULL);
    test_int((unsigned char)v->value, 200);

    ecs_fini(world);
}

void Eval_value_member_w_not_alive_entity(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_value_t v;
    } S;

    const char *expr =
    HEAD "struct S(v: value)"
    LINE "const x: entity = 5000"
    LINE "e { S: {v: x} }";

    ecs_log_set_level(-4);
    if (ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0) {
        ecs_entity_t e = ecs_lookup(world, "e");
        ecs_entity_t s = ecs_lookup(world, "S");
        test_assert(e != 0);
        test_assert(s != 0);
        const S *ptr = ecs_get_id(world, e, s);
        test_assert(ptr != NULL);
        test_uint(ptr->v.type, ecs_id(ecs_entity_t));
        test_assert(ptr->v.ptr != NULL);
        test_uint(*(ecs_entity_t*)ptr->v.ptr, 5000);
    }

    ecs_fini(world);
}

void Eval_using_entity_deleted_between_evals(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t bar = ecs_entity(world, { .name = "Bar", .parent = foo });

    const char *expr =
    HEAD "using Foo"
    LINE "const n = \"Bar\""
    LINE "e { \"{n}\" }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, bar));

    ecs_delete(world, foo);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_redeclare_struct_in_use(void) {
    test_quarantine("9 Dec 2026");
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "struct S(x: f32)\n"
        "e { S: {1} }\n"
        "struct S(x: f32, y: f32)\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t s = ecs_lookup(world, "S");
    test_assert(s != 0);
    const EcsComponent *c = ecs_get(world, s, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 4);

    ecs_fini(world);
}

void Eval_reeval_method_on_replaced_left_after_type_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_script_parse(world, NULL,
        "const x = i32[2].foo()", NULL, NULL);
    test_assert(s != NULL);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    ecs_log_set_level(-1);
    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_reeval_template_after_failed_compile_deleted_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *s = ecs_script_parse(world, NULL,
        "template T {}\n"
        "const x = nope\n", NULL, NULL);
    test_assert(s != NULL);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_delete(world, t);

    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_script_visitor_wo_callback(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "Foo { flecs.script.ScriptVisitor }", &ir_desc, NULL) != 0);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "e { Foo: {} }", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_script_visitor_wo_callback_dynamic_id(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "const v = flecs.script.ScriptVisitor\n"
        "Foo { $v }", &ir_desc, NULL) == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "e { Foo: {} }", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_component_initializer_non_copyable_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t nc = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "NonCopyable" }),
        .members = {{ .name = "x", .type = ecs_id(ecs_i32_t) }}
    });

    ecs_set_hooks_id(world, nc, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_COPY_ILLEGAL
    });

    const char *expr =
    HEAD "struct W(sc: NonCopyable, n: i32)"
    LINE "e { W: {n: 10} }";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    ecs_entity_t w = ecs_lookup(world, "W");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(w != 0);
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, w));

    ecs_fini(world);
}

void Eval_script_replaces_own_script_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "main { flecs.script.Script: {} }"
    });
    ecs_log_set_level(-1);
    test_assert(s != 0);

    ecs_fini(world);
}

void Eval_reeval_collection_mutate_call_after_type_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *s = ecs_script_parse(world, NULL,
        "const v = [1, 2]\n"
        "const x = v.push(3)\n", NULL, NULL);
    test_assert(s != NULL);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_reeval_collection_mutate_call_on_invalid_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *s = ecs_script_parse(world, NULL,
        "const v = [1, 2]\n"
        "async {\n"
        "  const x = v[0..1].pop()\n"
        "}\n", NULL, NULL);
    test_assert(s != NULL);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_redefine_struct_in_use_as_vector(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct S(x: i32)"
    LINE "e { S: {1} }"
    LINE "S { flecs.meta.vector: {type: flecs.meta.i32} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t s = ecs_lookup(world, "S");
    test_assert(s != 0);
    test_assert(!ecs_has(world, s, EcsVector));
    const EcsComponent *c = ecs_get(world, s, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 4);

    ecs_fini(world);
}

void Eval_reactive_query_var_src_only(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, tag);

    ecs_log_set_level(-4);
    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag($x) }"
            LINE "for v in q {"
            LINE "  \"m_{v.name()}\" {}"
            LINE "}"
    });

    test_assert(ecs_is_alive(world, e));

    ecs_fini(world);
}

void Eval_clear_script_w_on_delete_panic_constraint(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "Foo { (OnDelete, Panic) }\n"
            "e { Foo }\n"
    });
    test_assert(s != 0);

    ecs_script_update(world, s, 0, "");
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_redeclare_struct_in_use_as_bitmask(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct S(x: i32)"
    LINE "e { S: {1} }"
    LINE "bitmask S(A, B)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t s = ecs_lookup(world, "S");
    test_assert(s != 0);
    test_assert(!ecs_has(world, s, EcsBitmask));

    ecs_fini(world);
}

void Eval_redeclare_enum_in_use_as_bitmask(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum E(A, B)"
    LINE "e { E: {B} }"
    LINE "bitmask E(C)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "E");
    test_assert(e != 0);
    test_assert(!ecs_has(world, e, EcsBitmask));
    test_assert(ecs_lookup(world, "E.C") == 0);

    ecs_fini(world);
}

void Eval_new_unresolved_entity_name_reeval(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_script_parse(world, NULL,
        "const x = new { \"a{10}$x\" {} }", NULL, NULL);
    test_assert(s != NULL);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    ecs_log_set_level(-1);
    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_interpolated_name_unresolved_var_reeval(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_script_parse(world, NULL,
        "\"a{10}$x\" {}", NULL, NULL);
    test_assert(s != NULL);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    test_assert(ecs_script_eval(s, NULL, NULL) != 0);
    ecs_log_set_level(-1);
    test_assert(ecs_lookup(world, "a10") == 0);
    ecs_script_free(s);

    ecs_fini(world);
}

void Eval_to_constant_w_enum_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const v: Room = to_constant(Room.Reactor)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t room = ecs_lookup(world, "Room");
    test_assert(room != 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, room);
    test_int(*(int32_t*)value.ptr, 2);

    ecs_fini(world);
}

void Eval_to_constant_wo_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const v = to_constant(Room.Reactor)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t room = ecs_lookup(world, "Room");
    test_assert(room != 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, room);
    test_int(*(int32_t*)value.ptr, 2);

    ecs_fini(world);
}

void Eval_to_constant_w_explicit_values(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Prio(Low: 1, Medium: 5, High: 10)"
    LINE "export const v = to_constant(Prio.High)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t prio = ecs_lookup(world, "Prio");
    test_assert(prio != 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, prio);
    test_int(*(int32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Eval_to_constant_w_entity_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const e: entity = Room.Engineering"
    LINE "export const v = to_constant(e)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t room = ecs_lookup(world, "Room");
    test_assert(room != 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, room);
    test_int(*(int32_t*)value.ptr, 1);

    ecs_fini(world);
}

void Eval_to_constant_not_a_constant(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "const v = to_constant(Foo)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_qualified_enum_constant_wo_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const v = Room.Reactor";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t reactor = ecs_lookup(world, "Room.Reactor");
    test_assert(reactor != 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, ecs_id(ecs_entity_t));
    test_uint(*(ecs_entity_t*)value.ptr, reactor);

    ecs_fini(world);
}

void Eval_qualified_enum_constant_w_entity_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const v: entity = Room.Reactor";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t reactor = ecs_lookup(world, "Room.Reactor");
    test_assert(reactor != 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, ecs_id(ecs_entity_t));
    test_uint(*(ecs_entity_t*)value.ptr, reactor);

    ecs_fini(world);
}

void Eval_to_constant_compare_w_int(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const i = 2"
    LINE "export const v = i == to_constant(Room.Reactor)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, ecs_id(ecs_bool_t));
    test_bool(*(bool*)value.ptr, true);

    ecs_fini(world);
}

void Eval_to_constant_as_index(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.meta"
    LINE "enum Room(Bridge, Engineering, Reactor)"
    LINE "export const names: string[] = [\"bridge\", \"engineering\", \"reactor\"]"
    LINE "export const v = names[to_constant(Room.Reactor)]";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "v"));
    test_uint(value.type, ecs_id(ecs_string_t));
    test_str(*(char**)value.ptr, "reactor");

    ecs_fini(world);
}

void Eval_entity_as_index(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const names: string[] = [\"a\", \"b\"]"
    LINE "Foo {}"
    LINE "const v = names[Foo]";

    ecs_log_set_level(-4);
    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_int(result.line, 3);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Eval_entity_as_index_in_export_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .code = HEAD "export const names: string[] = [\"a\", \"b\"]"
            LINE "Foo {}"
            LINE "export const v = names[Foo]",
        .ir = ir_desc.ir
    });
    test_assert(s != 0);

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);
    test_assert(sc->error != NULL);
    test_assert(strstr(sc->error, "3:") != NULL);

    ecs_fini(world);
}

void Eval_const_w_conditional_initializers(void) {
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
    HEAD "export const c = true"
    LINE "export const a: Position = c ? {1, 2} : {3, 4}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t value = ecs_const_var_get(world, ecs_lookup(world, "a"));
    test_uint(value.type, ecs_id(Position));
    test_int(((Position*)value.ptr)->x, 1);
    test_int(((Position*)value.ptr)->y, 2);

    ecs_fini(world);
}

void Eval_const_w_conditional_value_and_initializer(void) {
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
    HEAD "export const c = false"
    LINE "export const ps: Position[] = [{5, 6}]"
    LINE "export const a: Position = c ? ps[0] : {3, 4}"
    LINE "export const b: Position = !c ? ps[0] : {3, 4}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t a = ecs_const_var_get(world, ecs_lookup(world, "a"));
    test_uint(a.type, ecs_id(Position));
    test_int(((Position*)a.ptr)->x, 3);
    test_int(((Position*)a.ptr)->y, 4);

    ecs_value_t b = ecs_const_var_get(world, ecs_lookup(world, "b"));
    test_uint(b.type, ecs_id(Position));
    test_int(((Position*)b.ptr)->x, 5);
    test_int(((Position*)b.ptr)->y, 6);

    ecs_fini(world);
}

void Eval_member_initializer_for_enum_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .code = HEAD "enum Color(Red, Green)"
            LINE "e {"
            LINE "  Color: {x: 10}"
            LINE "}",
        .ir = ir_desc.ir
    });
    test_assert(s != 0);

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);
    test_assert(sc->error != NULL);
    test_assert(strstr(sc->error, "3:") != NULL);

    ecs_fini(world);
}

void Eval_typed_var_w_newline_in_parens_of_conditional_branch(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const s: i32 = 12"
    LINE "const v: f32 = s < 0 ? 10 : (s < 6 ? 20 : ("
    LINE "  s < 18 ? 30 : 40))"
    LINE "const w: f32 = s < 0 ? 10 : ("
    LINE "  50"
    LINE ")"
    LINE "Foo { Position: {v, w} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 50);

    ecs_fini(world);
}

void Eval_multiline_collection_literal_as_right_operand(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const a: i32[] = [1]"
    LINE "const b: i32[] = a + [2,"
    LINE "  3]"
    LINE "const c: i32[] = a + ["
    LINE "  4"
    LINE "  5"
    LINE "]"
    LINE "Foo { Position: {b.sum() + c.sum() * 100, b.count() + c.count() * 10} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    const Position *ptr = ecs_get(world, foo, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1006);
    test_int(ptr->y, 33);

    ecs_fini(world);
}

void Eval_pair_w_tgt_dollar_var_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t root = ecs_entity(world, { .name = "Root" });
    ecs_entity_t root_world = ecs_entity(world, { .name = "world" });
    ecs_add_id(world, root_world, root);
    ecs_entity_t box_world = ecs_entity(world, { .name = "box.world" });

    const char *expr =
    HEAD "module box.editor"
    LINE "query roots { Root }"
    LINE "for r in roots {"
    LINE "  a { (Rel, $r) }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "box.editor.a");
    test_assert(a != 0);
    test_assert(ecs_has_pair(world, a, rel, root_world));
    test_assert(!ecs_has_pair(world, a, rel, box_world));

    ecs_fini(world);
}

void Eval_pair_w_rel_dollar_var_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_entity_t root = ecs_entity(world, { .name = "Root" });
    ecs_entity_t root_rel = ecs_entity(world, { .name = "rel" });
    ecs_add_id(world, root_rel, root);
    ecs_entity_t box_rel = ecs_entity(world, { .name = "box.rel" });

    const char *expr =
    HEAD "module box.editor"
    LINE "query roots { Root }"
    LINE "for r in roots {"
    LINE "  a { ($r, Tgt) }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "box.editor.a");
    test_assert(a != 0);
    test_assert(ecs_has_pair(world, a, root_rel, tgt));
    test_assert(!ecs_has_pair(world, a, box_rel, tgt));

    ecs_fini(world);
}

void Eval_const_w_conditional_values(void) {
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
    HEAD "export const c = false"
    LINE "export const ps: Position[] = [{1, 2}, {3, 4}]"
    LINE "export const a: Position = c ? ps[0] : ps[1]"
    LINE "export const b: Position = !c ? ps[0] : ps[1]";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t a = ecs_const_var_get(world, ecs_lookup(world, "a"));
    test_uint(a.type, ecs_id(Position));
    test_int(((Position*)a.ptr)->x, 3);
    test_int(((Position*)a.ptr)->y, 4);

    ecs_value_t b = ecs_const_var_get(world, ecs_lookup(world, "b"));
    test_uint(b.type, ecs_id(Position));
    test_int(((Position*)b.ptr)->x, 1);
    test_int(((Position*)b.ptr)->y, 2);

    ecs_fini(world);
}

void Eval_const_w_positional_list_wo_braces(void) {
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
    HEAD "export const a: Position = 1, 2";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "a") == 0);

    ecs_fini(world);
}

void Eval_const_w_member_list_wo_braces(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "export const a: Position = x: 1, y: 2", &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "a") == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "export const b: Position = y: 3", &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_const_w_match_value(void) {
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
    HEAD "export const i = 2"
    LINE "export const ps: Position[] = [{1, 2}, {3, 4}]"
    LINE "export const a: Position = match i { 1: ps[0]; 2: ps[1] }"
    LINE "export const b: Position = match i { 1: {5, 6}; 2: ps[0] }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t a = ecs_const_var_get(world, ecs_lookup(world, "a"));
    test_uint(a.type, ecs_id(Position));
    test_int(((Position*)a.ptr)->x, 3);
    test_int(((Position*)a.ptr)->y, 4);

    ecs_value_t b = ecs_const_var_get(world, ecs_lookup(world, "b"));
    test_uint(b.type, ecs_id(Position));
    test_int(((Position*)b.ptr)->x, 1);
    test_int(((Position*)b.ptr)->y, 2);

    ecs_fini(world);
}

void Eval_const_w_function_value(void) {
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
    HEAD "fn pos(v: f32) -> Position { {v, v * 2} }"
    LINE "export const c = true"
    LINE "export const a: Position = pos(3)"
    LINE "export const b: Position = c ? pos(4) : pos(5)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t a = ecs_const_var_get(world, ecs_lookup(world, "a"));
    test_uint(a.type, ecs_id(Position));
    test_int(((Position*)a.ptr)->x, 3);
    test_int(((Position*)a.ptr)->y, 6);

    ecs_value_t b = ecs_const_var_get(world, ecs_lookup(world, "b"));
    test_uint(b.type, ecs_id(Position));
    test_int(((Position*)b.ptr)->x, 4);
    test_int(((Position*)b.ptr)->y, 8);

    ecs_fini(world);
}

void Eval_prop_w_conditional_values(void) {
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
    HEAD "const c = false"
    LINE "const ps: Position[] = [{1, 2}, {3, 4}]"
    LINE "template Tree {"
    LINE "  prop p: Position = c ? ps[0] : ps[1]"
    LINE "  Position: p"
    LINE "}"
    LINE "Tree t()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);
    const Position *p = ecs_get(world, t, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Eval_component_w_single_value_for_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "e { Position: 10 }", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_const_w_single_value_for_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "const p: Position = 10", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_component_w_single_value_for_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "e { Ints: 1 }", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_const_w_single_value_for_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "const v: Ints = 1", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_component_and_const_w_single_value_of_type(void) {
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
    HEAD "const ps: Position[] = [{1, 2}, {3, 4}]"
    LINE "const c = false"
    LINE "const p: Position = c ? ps[0] : ps[1]"
    LINE "e { Position: c ? ps[0] : ps[1] }"
    LINE "f { Position: p }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Position *ep = ecs_get(world, e, Position);
    test_assert(ep != NULL);
    test_int(ep->x, 3);
    test_int(ep->y, 4);

    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(f != 0);
    const Position *fp = ecs_get(world, f, Position);
    test_assert(fp != NULL);
    test_int(fp->x, ep->x);
    test_int(fp->y, ep->y);

    ecs_fini(world);
}

void Eval_export_const_from_export_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: i32 = 10"
    LINE "export const b: i32 = a * 2";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t b = ecs_const_var_get(world, ecs_lookup(world, "b"));
    test_uint(b.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)b.ptr, 20);

    ecs_fini(world);
}

void Eval_export_mut_from_export_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: i32 = 10"
    LINE "export mut b: i32 = a * 2";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t b = ecs_mut_var_get(world, ecs_lookup(world, "b"));
    test_uint(b.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)b.ptr, 20);

    ecs_fini(world);
}

void Eval_export_const_from_local_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const a: i32 = 10"
    LINE "export const b: i32 = a * 2";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_export_const_from_local_const_collection(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const a: i32[] = [1, 2]"
    LINE "export const v: i32[] = a + [3]";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "v") == 0);

    ecs_fini(world);
}

void Eval_export_const_from_local_const_in_initializer(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "const x: f32 = 10"
    LINE "export const p: Position = {x, 20}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "p") == 0);

    ecs_fini(world);
}

void Eval_export_mut_from_local_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const a: i32 = 10"
    LINE "export mut b: i32 = a";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "b") == 0);

    ecs_fini(world);
}

void Eval_export_const_from_local_const_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "parent {"
    LINE "  const a: i32 = 10"
    LINE "  export const b: i32 = a"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "parent.b") == 0);

    ecs_fini(world);
}

void Eval_export_const_from_template_prop(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template T {"
    LINE "  prop p: i32 = 10"
    LINE "  export const v: i32 = p"
    LINE "}"
    LINE "T t()";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "t.v") == 0);

    ecs_fini(world);
}

void Eval_export_const_from_template_mut(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template T {"
    LINE "  mut m: i32 = 10"
    LINE "  export const v: i32 = m"
    LINE "}"
    LINE "T t()";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "t.v") == 0);

    ecs_fini(world);
}

void Eval_pair_scope_isa_creates_cycle(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "(IsA, Tree) { (s, Tree) {} }", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    test_assert(!ecs_has_pair(world, tree, EcsIsA, tree));

    ecs_fini(world);
}

void Eval_struct_member_unit_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "struct(v:{type,7,44})", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_redeclare_base_struct_w_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "struct Base\n"
        "struct e : Base\n"
        "struct Base(x: i32)\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);
    test_int(ecs_get(world, base, EcsStruct)->members.count, 0);

    ecs_fini(world);
}

void Eval_template_redefines_component_in_use(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { float x, y; } Position;
    ECS_COMPONENT(world, Position);
    ecs_struct(world, { .entity = ecs_id(Position), .members = {
        {"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)} } });
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "template Position {}", NULL) != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Eval_type_component_on_non_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "type Foo", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_template_child_w_relationship_tag(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "template T { { ChildOf } }\n"
        "e { T }\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_redefine_instantiated_prefab_w_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "prefab Base { {} }\n"
        "s : Base {}\n"
        "prefab Base { {} }\n", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_redeclare_struct_after_failed_managed_script(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { float x, y; } Position;
    ECS_COMPONENT(world, Position);
    ecs_struct(world, { .entity = ecs_id(Position), .members = {
        {"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)} } });

    ecs_log_set_level(-4);
    ecs_script(world, {
        .entity = ecs_entity(world, { .name = "a" }),
        .code = "struct Position(z: f32, 2)"
    });
    ecs_log_set_level(-1);

    test_assert(ecs_script_run(world, NULL,
        "struct Position(y: f32)", NULL) == 0);

    ecs_fini(world);
}

void Eval_template_child_named_variable_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_script_run_w_desc(world, NULL,
        "template Tree { $ {} }\n"
        "e { Tree }\n", &ir_desc, NULL);
    ecs_log_set_level(-1);

    test_assert(ecs_is_alive(world, EcsVariable));

    ecs_fini(world);
}

void Eval_template_adds_singleton_to_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ecs_add_id(world, Foo, EcsSingleton);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "template T { Foo }\n"
        "e { T }\n", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "e");
    if (e) {
        test_assert(!ecs_has(world, e, Foo));
    }

    ecs_fini(world);
}

void Eval_struct_member_type_not_alive_in_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "str { { m { member: {232} } } }", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_template_on_pair_target_w_other_pairs(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, Tgt);
    ecs_add_pair(world, e, Likes, Apples);

    ecs_log_set_level(-4);
    ecs_script_run(world, NULL, "template Apples {}", NULL);
    ecs_log_set_level(-1);

    test_assert(ecs_has_pair(world, e, Rel, Tgt));
    test_assert(ecs_has_pair(world, e, Likes, Apples));

    ecs_fini(world);
}

void Eval_redeclare_struct_in_tree_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@tree Parent"
    LINE "{"
    LINE "  struct Def"
    LINE "  struct Def"
    LINE "}";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    ecs_fini(world);
}

void Eval_query_loop_creates_children_of_iterated_parent(void) {
    const char *expr =
    HEAD "template Children {"
    LINE "  query q { (flecs.core.ChildOf, $t), ?flecs }"
    LINE "  for e in q {"
    LINE "    {}"
    LINE "  }"
    LINE "}"
    LINE "n { Children }";

    /* The loop body appends to the children vector the query iterates. Repeat
     * so the reallocated vector is reused by another allocation. */
    int w;
    for (w = 0; w < 20; w ++) {
        ecs_world_t *world = ecs_init();

        ecs_entity_t n = ecs_entity(world, { .name = "n" });
        int i;
        for (i = 0; i < 5000; i ++) {
            ecs_new_w_parent(world, n, NULL);
        }

        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

        ecs_fini(world);
    }
}

void Eval_struct_member_type_element_w_untyped_index(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity(world, { .name = "f" });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "const N = r\n"
        "struct A(a: f[N + 1])", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_template_in_for_w_unknown_range_skip_unknown(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_eval_desc_t desc = { .skip_unknown = true };
    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "for i in K { template G {} }", &desc, NULL) == 0);
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "G") == 0);

    ecs_fini(world);
}

void Eval_template_instantiates_itself_in_anonymous_child_eval_twice(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Bar {"
    LINE "  { { } }"
    LINE "  { Bar }"
    LINE "}"
    LINE "{ Bar }";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, NULL, NULL);
    test_assert(script != NULL);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, NULL, NULL) != 0);
    test_assert(ecs_script_eval(script, NULL, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_script_free(script);
    ecs_fini(world);
}

void Eval_enum_w_constant_named_as_enum(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "enum Big { Big }", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_enum_used_by_child_in_own_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "enum Big { Child { Big } }", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_template_on_existing_entity_to_str_after_failed_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "s" }),
        .code =
            "template Tree {}\n"
            "template e { Tree t() }\n"
            "unresolved\n"
    });
    ecs_log_set_level(-1);
    test_assert(s != 0);

    test_assert(ecs_is_alive(world, e));
    const EcsScript *sc = ecs_get(world, e, EcsScript);
    if (sc) {
        char *str = ecs_ptr_to_str(world, ecs_id(EcsScript), sc);
        test_assert(str != NULL);
        ecs_os_free(str);
    }

    ecs_fini(world);
}

void Eval_function_in_builtin_scope_fails_type_check(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "fn flecs.core.A() { 1 }", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_function_in_builtin_parent_scope_fails_type_check(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "flecs { core { fn A() { 1 } } }", NULL) != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "flecs.core.A") == 0);

    ecs_fini(world);
}

void Eval_event_named_as_builtin_variable_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "event $", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_query_loop_childof_var_exceeds_hierarchy_depth(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t leaf = ecs_new(world);
    for (int i = 0; i < FLECS_DAG_DEPTH_MAX; i ++) {
        leaf = ecs_new_w_pair(world, EcsChildOf, leaf);
    }
    ecs_add(world, leaf, Tag);

    const char *expr =
    HEAD "query parents { Tag }"
    LINE "for p in parents {"
    LINE "  k { (ChildOf, $p) }"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_struct_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", ecs_id(ecs_i32_t) }}
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "S {\n"
        "  x { member: {S} }\n"
        "}\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_export_const_named_as_builtin_any_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_script(world, {
        .entity = ecs_entity(world, { .name = "s" }),
        .code = "export const _: u16 = 20\n"
    });
    ecs_log_set_level(-1);

    test_assert(s != 0);
    ecs_script_clear(world, s, 0);
    test_assert(ecs_is_alive(world, EcsAny));

    const EcsScript *sc = ecs_get(world, s, EcsScript);
    test_assert(sc != NULL);
    test_assert(sc->error != NULL);

    ecs_fini(world);
}

void Eval_vector_named_as_builtin_variable_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, "vector $", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_struct_member_of_type_that_contains_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", ecs_id(ecs_i32_t) }}
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ "s", s }}
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "S {\n"
        "  x { member: {T} }\n"
        "}\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Eval_target_kind_trait(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run(world, NULL,
        "Rel { (TargetKind, EntityTarget) }", NULL) == 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    test_assert(rel != 0);
    test_assert(ecs_has_pair(world, rel, EcsTargetKind, EcsEntityTarget));

    ecs_fini(world);
}

void Eval_instantiate_prefab_w_symmetric_child(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "prefab q { child { Symmetric } }"
    LINE "e : q {}";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_iter_t it = ecs_children(world, e);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);
    test_assert(ecs_has_id(world, it.entities[0], EcsSymmetric));
    test_bool(false, ecs_children_next(&it));

    ecs_fini(world);
}

typedef struct {
    int64_t header;
    int32_t elems[3];
} OpaqueArray;

static size_t OpaqueArray_count(const void *ptr) {
    (void)ptr;
    return 3;
}

static void* OpaqueArray_ensure(void *ptr, size_t elem) {
    return &((OpaqueArray*)ptr)->elems[elem];
}

void Eval_opaque_array_element(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, {
            .type = ecs_id(ecs_i32_t), .count = 3
        }),
        .type.ensure_element = OpaqueArray_ensure,
        .type.count = OpaqueArray_count
    });

    const char *expr =
    HEAD "struct Result(value: i32)"
    LINE "const v: OpaqueArray = [10, 20, 30]"
    LINE "e { Result: {v[1]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t result = ecs_lookup(world, "Result");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(result != 0);
    test_assert(e != 0);

    const int32_t *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    test_int(*ptr, 20);

    ecs_fini(world);
}

void Eval_opaque_vector_element(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    int32_t elems[] = {10, 20, 30};
    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set(world, src, IntVec, {false, 3, elems});

    const char *expr =
    HEAD "struct Result(value: i32)"
    LINE "e { Result: {src[IntVec][1]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t result = ecs_lookup(world, "Result");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(result != 0);
    test_assert(e != 0);

    const int32_t *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    test_int(*ptr, 20);

    ecs_fini(world);
}

typedef struct {
    ecs_vec_t items[2];
} VectorArrayMember;

void Eval_inline_array_member_w_vectors(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, VectorArrayMember);

    ecs_entity_t ints = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    ecs_struct(world, {
        .entity = ecs_id(VectorArrayMember),
        .members = {{ "items", ints, .count = 2 }}
    });

    const char *expr =
    HEAD "e { VectorArrayMember: {items: [[10, 20], [30]]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const VectorArrayMember *ptr = ecs_get(world, e, VectorArrayMember);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(&ptr->items[0]), 2);
    test_int(ecs_vec_get_t(&ptr->items[0], int32_t, 0)[0], 10);
    test_int(ecs_vec_get_t(&ptr->items[0], int32_t, 1)[0], 20);
    test_int(ecs_vec_count(&ptr->items[1]), 1);
    test_int(ecs_vec_get_t(&ptr->items[1], int32_t, 0)[0], 30);

    ecs_fini(world);
}

typedef struct {
    int64_t header;
    int32_t elems[3];
} OpaqueArrayElem;

typedef struct {
    OpaqueArrayElem items[2];
} OpaqueArrayMember;

static void* OpaqueArrayElem_ensure(void *ptr, size_t elem) {
    return &((OpaqueArrayElem*)ptr)->elems[elem];
}

void Eval_inline_array_member_w_opaque_arrays(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArrayElem);
    ECS_COMPONENT(world, OpaqueArrayMember);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArrayElem),
        .type.as_type = ecs_array(world, {
            .type = ecs_id(ecs_i32_t), .count = 3
        }),
        .type.ensure_element = OpaqueArrayElem_ensure
    });

    ecs_struct(world, {
        .entity = ecs_id(OpaqueArrayMember),
        .members = {{ "items", ecs_id(OpaqueArrayElem), .count = 2 }}
    });

    const char *expr =
    HEAD "e { OpaqueArrayMember: {items: [[10, 20, 30], [40, 50, 60]]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const OpaqueArrayMember *ptr = ecs_get(world, e, OpaqueArrayMember);
    test_assert(ptr != NULL);
    test_int(ptr->items[0].elems[0], 10);
    test_int(ptr->items[0].elems[1], 20);
    test_int(ptr->items[0].elems[2], 30);
    test_int(ptr->items[1].elems[0], 40);
    test_int(ptr->items[1].elems[1], 50);
    test_int(ptr->items[1].elems[2], 60);

    ecs_fini(world);
}

void Eval_error_member_out_of_range_int(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: u32)"
    LINE "fn get(v: i32) -> i32 { v }"
    LINE "e { Result: {get(-1)} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_error_const_out_of_range_int(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: i32)"
    LINE "fn get(v: u32) -> u32 { v }"
    LINE "const v: i32 = get(4294967295)"
    LINE "e { Result: {v} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Eval_assign_member_after_delete_type(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "struct S(x: i32)\n"
        "struct Foo(v: S)\n", &ir_desc, NULL) == 0);

    ecs_delete(world, ecs_lookup(world, "S"));

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "e { Foo: {v: {5}} }\n", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

static void Eval_delete_entity(ecs_iter_t *it) {
    for (int i = 0; i < it->count; i ++) {
        ecs_delete(it->stage, it->entities[i]);
    }
}

void Eval_child_of_entity_deleted_by_observer(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ .id = Foo }},
        .events = { EcsOnAdd },
        .callback = Eval_delete_entity
    });

    const char *expr =
        "parent {\n"
        "  Foo\n"
        "  child {}\n"
        "}\n";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "parent") == 0);
    test_assert(ecs_lookup(world, "child") == 0);

    ecs_fini(world);
}

void Eval_singleton_component_on_other_entity(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
        "struct Foo(x: i32)\n"
        "Foo { flecs.core.Singleton }\n"
        "e { Foo: {1} }\n";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(foo != 0);
    test_assert(e != 0);
    test_assert(!ecs_has_id(world, e, foo));

    ecs_fini(world);
}

static void Eval_remove_foo(ecs_iter_t *it) {
    for (int i = 0; i < it->count; i ++) {
        ecs_remove_id(it->stage, it->entities[i], *(ecs_id_t*)it->ctx);
    }
}

void Eval_kind_removed_by_observer(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "struct Foo(x: i32)\n", &ir_desc, NULL) == 0);

    ecs_id_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = Bar }},
        .events = { EcsOnAdd },
        .callback = Eval_remove_foo,
        .ctx = &foo
    });

    test_assert(ecs_script_run_w_desc(world, NULL,
        "Foo e { Bar }\n", &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Bar));
    test_assert(!ecs_has_id(world, e, foo));

    ecs_fini(world);
}

void Eval_entity_with_kind_deleted_by_observer(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    test_assert(ecs_script_run_w_desc(world, NULL,
        "struct Foo(x: i32)\n", &ir_desc, NULL) == 0);

    ecs_observer(world, {
        .query.terms = {{ .id = Bar }},
        .events = { EcsOnAdd },
        .callback = Eval_delete_entity
    });

    test_assert(ecs_script_run_w_desc(world, NULL,
        "Foo e { Bar }\n", &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e") == 0);

    ecs_fini(world);
}
