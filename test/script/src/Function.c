#include <script.h>

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Function_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

void Function_simple(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "Foo { Position: {add(2, 3), add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32"
    LINE "{"
    LINE "  a + b"
    LINE "}"
    LINE "Foo { Position: {add(2, 3), add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_newline_before_return_type_operator(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32)"
    LINE "  -> i32 { a + b }"
    LINE "Foo { Position: {add(2, 3), add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_newline_after_return_type_operator(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32) ->"
    LINE "  i32 { a + b }"
    LINE "Foo { Position: {add(2, 3), add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_no_args(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn five() -> i32 { 5 }"
    LINE "Foo { Position: {five(), five()} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 5);

    ecs_fini(world);
}

void Function_with_locals(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn poly(x: i32) -> i32 {"
    LINE "    const x2: i32 = x * x"
    LINE "    const x3: i32 = x2 * x"
    LINE "    x3 + x2"
    LINE "}"
    LINE "Foo { Position: {poly(3), poly(2)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 36);
    test_int(p->y, 12);

    ecs_fini(world);
}

void Function_called_multiple_times(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn dbl(a: i32) -> i32 { a + a }"
    LINE "Foo { Position: {dbl(3), dbl(7)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 6);
    test_int(p->y, 14);

    ecs_fini(world);
}

void Function_missing_return_expr(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn bad(a: i32) -> i32 { const x: i32 = a }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_nested(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "fn add3(a: i32, b: i32, c: i32) -> i32 { add(add(a, b), c) }"
    LINE "Foo { Position: {add3(1, 2, 3), add3(10, 20, 30)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 6);
    test_int(p->y, 60);

    ecs_fini(world);
}

void Function_string_arg(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn len(s: string) -> i32 {"
    LINE "    match s {"
    LINE "        \"a\": 1"
    LINE "        \"ab\": 2"
    LINE "        \"abc\": 3"
    LINE "    }"
    LINE "}"
    LINE "Foo { Position: {len(\"a\"), len(\"abc\")} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 3);

    ecs_fini(world);
}

typedef struct FnStrings {
    char *a;
    char *b;
} FnStrings;

ECS_CTOR(FnStrings, ptr, {
    ptr->a = NULL;
    ptr->b = NULL;
})

ECS_DTOR(FnStrings, ptr, {
    ecs_os_free(ptr->a);
    ecs_os_free(ptr->b);
})

ECS_MOVE(FnStrings, dst, src, {
    ecs_os_free(dst->a);
    ecs_os_free(dst->b);
    dst->a = src->a;
    dst->b = src->b;
    src->a = NULL;
    src->b = NULL;
})

ECS_COPY(FnStrings, dst, src, {
    ecs_os_free(dst->a);
    ecs_os_free(dst->b);
    dst->a = ecs_os_strdup(src->a);
    dst->b = ecs_os_strdup(src->b);
})

void Function_string_return(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnStrings);

    ecs_set_hooks(world, FnStrings, {
        .ctor = ecs_ctor(FnStrings),
        .dtor = ecs_dtor(FnStrings),
        .move = ecs_move(FnStrings),
        .copy = ecs_copy(FnStrings)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnStrings),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "fn pick(i: i32) -> string {"
    LINE "    match i {"
    LINE "        0: \"zero\""
    LINE "        1: \"one\""
    LINE "    }"
    LINE "}"
    LINE "Foo { FnStrings: {pick(0), pick(1)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const FnStrings *p = ecs_get(world, foo, FnStrings);
    test_assert(p != NULL);
    test_str(p->a, "zero");
    test_str(p->b, "one");

    ecs_fini(world);
}

void Function_string_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnStrings);

    ecs_set_hooks(world, FnStrings, {
        .ctor = ecs_ctor(FnStrings),
        .dtor = ecs_dtor(FnStrings),
        .move = ecs_move(FnStrings),
        .copy = ecs_copy(FnStrings)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnStrings),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "fn echo(s: string) -> string { s }"
    LINE "Foo { FnStrings: {echo(\"hello\"), echo(\"world\")} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const FnStrings *p = ecs_get(world, foo, FnStrings);
    test_assert(p != NULL);
    test_str(p->a, "hello");
    test_str(p->b, "world");

    ecs_fini(world);
}

void Function_struct_arg(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn sum(p: Position) -> f32 { p.x + p.y }"
    LINE "const a: Position = {3, 4}"
    LINE "Foo { Position: {sum(a), sum(a) * 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 7);
    test_int(p->y, 14);

    ecs_fini(world);
}

void Function_struct_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn make(x: f32, y: f32) -> Position { {x, y} }"
    LINE "const r = make(10, 20)"
    LINE "Foo { Position: {r.x, r.y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Function_struct_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add_pos(a: Position, b: Position) -> Position {"
    LINE "    {a.x + b.x, a.y + b.y}"
    LINE "}"
    LINE "const a: Position = {1, 2}"
    LINE "const b: Position = {10, 20}"
    LINE "const r = add_pos(a, b)"
    LINE "Foo { Position: {r.x, r.y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 22);

    ecs_fini(world);
}

void Function_match_no_space_before_paren(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn classify(x: i32) -> i32 {"
    LINE "    match(x) {"
    LINE "        0: 100"
    LINE "        1: 200"
    LINE "        2: 300"
    LINE "    }"
    LINE "}"
    LINE "Foo { Position: {classify(0), classify(2)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 100);
    test_int(p->y, 300);

    ecs_fini(world);
}

void Function_recursion(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn factorial(n: i32) -> i32 {"
    LINE "    match n {"
    LINE "        0: 1"
    LINE "        _: factorial(n - 1) * n"
    LINE "    }"
    LINE "}"
    LINE "Foo { Position: {factorial(5), factorial(6)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 120);
    test_int(p->y, 720);

    ecs_fini(world);
}

void Function_undefined_var_in_body(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn bad(a: i32) -> i32 { a + nope }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_runtime_error_propagation(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn pick(i: i32) -> i32 {"
    LINE "    match i {"
    LINE "        1: 10"
    LINE "    }"
    LINE "}"
    LINE "const r = pick(2)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_match_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn classify(x: i32) -> i32 {"
    LINE "    match x {"
    LINE "        0: 100"
    LINE "        1: 200"
    LINE "        2: 300"
    LINE "    }"
    LINE "}"
    LINE "Foo { Position: {classify(0), classify(2)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 100);
    test_int(p->y, 300);

    ecs_fini(world);
}

void Function_missing_arrow(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) i32 { a + b }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_missing_return_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> { a + b }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_missing_colon_in_param(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a i32, b: i32) -> i32 { a + b }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_missing_close_paren(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32 -> i32 { a + b }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_trailing_comma_in_params(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32,) -> i32 { a + b }"
    LINE "Foo { Position: {add(1, 2), add(3, 4)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 7);

    ecs_fini(world);
}

void Function_unclosed_body(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32) -> i32 { a";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_empty_body(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32) -> i32 { }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_non_const_stmt_in_body(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32) -> i32 {"
    LINE "    Foo"
    LINE "    a"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_fn_as_identifier(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fnord {}"
    LINE "myfn {}"
    LINE "fn_var {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "fnord") != 0);
    test_assert(ecs_lookup(world, "myfn") != 0);
    test_assert(ecs_lookup(world, "fn_var") != 0);

    ecs_fini(world);
}

void Function_fn_in_entity_scope(void) {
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
    LINE "    fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "    InScope { Position: {add(1, 2), add(3, 4)} }"
    LINE "}"
    LINE "OutScope { Position: {Foo.add(5, 6), Foo.add(7, 8)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t inscope = ecs_lookup(world, "Foo.InScope");
    test_assert(inscope != 0);
    const Position *p = ecs_get(world, inscope, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 7);

    ecs_entity_t outscope = ecs_lookup(world, "OutScope");
    test_assert(outscope != 0);
    p = ecs_get(world, outscope, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 15);

    ecs_fini(world);
}

void Function_fn_in_template(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Tmpl {"
    LINE "    fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_unresolved_param_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: NoSuchType) -> i32 { 1 }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_unresolved_return_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: i32) -> NoSuchType { 1 }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_duplicate_param(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: i32, a: i32) -> i32 { a }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_const_missing_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: i32) -> i32 {"
    LINE "    const x = "
    LINE "    a"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_const_unresolved_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: i32) -> i32 {"
    LINE "    const x: NoSuchType = 1"
    LINE "    a + x"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_const_redeclared(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: i32) -> i32 {"
    LINE "    const x: i32 = 1"
    LINE "    const x: i32 = 2"
    LINE "    a + x"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_too_many_params(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f("
    LINE "    a0: i32, a1: i32, a2: i32, a3: i32,"
    LINE "    a4: i32, a5: i32, a6: i32, a7: i32,"
    LINE "    a8: i32, a9: i32, a10: i32, a11: i32,"
    LINE "    a12: i32, a13: i32, a14: i32, a15: i32,"
    LINE "    a16: i32"
    LINE ") -> i32 { a0 }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_too_few_args(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "const r = add(1)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_too_many_args(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "const r = add(1, 2, 3)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_wrong_arg_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn echo(s: string) -> string { s }"
    LINE "const r = echo(Foo)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_undefined_fn(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const r = nofn(1, 2)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_forward_reference(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const r = g(1)"
    LINE "fn g(a: i32) -> i32 { a + 1 }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_fn_in_module(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module M"
    LINE "fn add(a: i32, b: i32) -> i32 { a + b }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t add = ecs_lookup(world, "M.add");
    test_assert(add != 0);

    (void)ecs_id(Position);

    ecs_fini(world);
}

void Function_fn_in_module_qualified_call(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module M"
    LINE "fn add(a: i32, b: i32) -> i32 { a + b }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const char *call =
    HEAD "Foo { Position: {M.add(1, 2), M.add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, call, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_fn_in_module_w_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "module M"
    LINE "fn add(a: i32, b: i32) -> i32 { a + b }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const char *call =
    HEAD "using M"
    LINE "Foo { Position: {add(1, 2), add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, call, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_fn_in_namespace_called_from_fn_w_using(void) {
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
    LINE "fn sum(a: i32, b: i32) -> i32 { a + b }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const char *call =
    HEAD "using foo"
    LINE "fn test(a: i32, b: i32) -> i32 { sum(a, b) }"
    LINE "Foo { Position: {test(1, 2), test(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, call, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_fn_in_nested_namespace_called_from_fn_w_using(void) {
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
    LINE "fn sum(a: i32, b: i32) -> i32 { a + b }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const char *call =
    HEAD "using foo"
    LINE "fn test(a: i32, b: i32) -> i32 { bar.sum(a, b) }"
    LINE "Foo { Position: {test(1, 2), test(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, call, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_f32_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn half(a: f32) -> f32 { a / 2 }"
    LINE "Foo { Position: {half(10), half(3)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_flt(p->x, 5.0);
    test_flt(p->y, 1.5);

    ecs_fini(world);
}

void Function_f64_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { double x, y; } PositionD;
    ecs_entity_t ecs_id(PositionD) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionD" }),
        .members = {
            {"x", ecs_id(ecs_f64_t)},
            {"y", ecs_id(ecs_f64_t)}
        }
    });

    const char *expr =
    HEAD "fn dbl(a: f64) -> f64 { a + a }"
    LINE "Foo { PositionD: {dbl(1.5), dbl(2.25)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const PositionD *p = ecs_get_id(world, foo, ecs_id(PositionD));
    test_assert(p != NULL);
    test_flt(p->x, 3.0);
    test_flt(p->y, 4.5);

    ecs_fini(world);
}

void Function_bool_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { bool a, b; } BoolPair;
    ecs_entity_t ecs_id(BoolPair) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "BoolPair" }),
        .members = {
            {"a", ecs_id(ecs_bool_t)},
            {"b", ecs_id(ecs_bool_t)}
        }
    });

    const char *expr =
    HEAD "fn is_zero(i: i32) -> bool { i == 0 }"
    LINE "Foo { BoolPair: {is_zero(0), is_zero(1)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const BoolPair *p = ecs_get_id(world, foo, ecs_id(BoolPair));
    test_assert(p != NULL);
    test_bool(p->a, true);
    test_bool(p->b, false);

    ecs_fini(world);
}

void Function_entity_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { ecs_entity_t a, b; } EntPair;
    ecs_entity_t ecs_id(EntPair) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "EntPair" }),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "Alpha {}"
    LINE "Beta {}"
    LINE "fn identity(e: entity) -> entity { e }"
    LINE "Foo { EntPair: {identity(Alpha), identity(Beta)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t alpha = ecs_lookup(world, "Alpha");
    ecs_entity_t beta = ecs_lookup(world, "Beta");
    test_assert(alpha != 0);
    test_assert(beta != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const EntPair *p = ecs_get_id(world, foo, ecs_id(EntPair));
    test_assert(p != NULL);
    test_uint(p->a, alpha);
    test_uint(p->b, beta);

    ecs_fini(world);
}

void Function_enum_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    typedef enum { Red, Green, Blue } Color;
    ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn to_int(c: Color) -> i32 {"
    LINE "    match c {"
    LINE "        Red: 100"
    LINE "        Green: 200"
    LINE "        Blue: 300"
    LINE "    }"
    LINE "}"
    LINE "Foo { Position: {to_int(Red), to_int(Blue)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 100);
    test_int(p->y, 300);

    ecs_fini(world);
}

void Function_bitmask_arg_and_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_bitmask(world, {
        .entity = ecs_entity(world, { .name = "Toppings" }),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn to_int(t: Toppings) -> i32 { t + 0 }"
    LINE "Foo { Position: {to_int(Lettuce|Bacon), to_int(Tomato)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Function_mixed_int_arg_float_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn to_f32(a: i32) -> f32 { a + 0.5 }"
    LINE "Foo { Position: {to_f32(1), to_f32(4)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_flt(p->x, 1.5);
    test_flt(p->y, 4.5);

    ecs_fini(world);
}

void Function_nested_struct_arg(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t ecs_id(Line) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    const char *expr =
    HEAD "fn pass(l: Line) -> Line { l }"
    LINE "const v: Line = {start: {1, 2}, stop: {3, 4}}"
    LINE "const r = pass(v)"
    LINE "Foo { Line: {start: {r.start.x, r.start.y}, stop: {r.stop.x, r.stop.y}} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Line *l = ecs_get(world, foo, Line);
    test_assert(l != NULL);
    test_flt(l->start.x, 1);
    test_flt(l->start.y, 2);
    test_flt(l->stop.x, 3);
    test_flt(l->stop.y, 4);

    ecs_fini(world);
}

void Function_array_arg(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { float values[3]; } Vec3F;
    ecs_entity_t ecs_id(Vec3F) = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Vec3F" }),
        .type = ecs_id(ecs_f32_t),
        .count = 3
    });

    const char *expr =
    HEAD "fn ident(a: Vec3F) -> Vec3F { a }"
    LINE "const v: Vec3F = [10, 20, 30]"
    LINE "const r = ident(v)"
    LINE "Foo { Vec3F: r }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Vec3F *v = ecs_get_id(world, foo, ecs_id(Vec3F));
    test_assert(v != NULL);
    test_flt(v->values[0], 10);
    test_flt(v->values[1], 20);
    test_flt(v->values[2], 30);

    ecs_fini(world);
}

void Function_struct_with_string_return(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnStrings);

    ecs_set_hooks(world, FnStrings, {
        .ctor = ecs_ctor(FnStrings),
        .dtor = ecs_dtor(FnStrings),
        .move = ecs_move(FnStrings),
        .copy = ecs_copy(FnStrings)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnStrings),
        .members = {
            {"a", ecs_id(ecs_string_t)},
            {"b", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "fn make() -> FnStrings { {a: \"hello\", b: \"world\"} }"
    LINE "const r = make()"
    LINE "Foo { FnStrings: {r.a, r.b} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const FnStrings *p = ecs_get(world, foo, FnStrings);
    test_assert(p != NULL);
    test_str(p->a, "hello");
    test_str(p->b, "world");

    ecs_fini(world);
}

void Function_call_in_arithmetic(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn five() -> i32 { 5 }"
    LINE "Foo { Position: {five() + 1, five() * 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 6);
    test_int(p->y, 10);

    ecs_fini(world);
}

void Function_call_in_match_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn ten() -> i32 { 10 }"
    LINE "fn pick(i: i32) -> i32 {"
    LINE "    match i {"
    LINE "        0: ten()"
    LINE "        _: ten() * 2"
    LINE "    }"
    LINE "}"
    LINE "Foo { Position: {pick(0), pick(1)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Function_call_in_if_condition(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn truthy() -> bool { true }"
    LINE "if truthy() {"
    LINE "    Foo { Position: {1, 2} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Function_call_in_for_body(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn val(i: i32) -> i32 { i * 10 }"
    LINE "for i in 0..3 {"
    LINE "    \"e_{i}\" { Position: {val(i), val(i) + 1} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e0 = ecs_lookup(world, "e_0");
    ecs_entity_t e1 = ecs_lookup(world, "e_1");
    ecs_entity_t e2 = ecs_lookup(world, "e_2");
    test_assert(e0 != 0);
    test_assert(e1 != 0);
    test_assert(e2 != 0);

    const Position *p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 21);

    ecs_fini(world);
}

void Function_call_in_const_rhs(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "const x = add(1, 2)"
    LINE "const y = add(10, 20)"
    LINE "Foo { Position: {x, y} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_call_via_expr_run(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = {0};
    test_assert(ecs_expr_run(world, "add(2, 3)", &v, &desc) != NULL);
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Function_call(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run_w_desc(world, NULL,
        "fn add(a: i32, b: i32) -> i32 { a + b }", &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "add");
    test_assert(function != 0);

    int32_t a = 10;
    int32_t b = 20;
    ecs_value_t argv[] = {
        { ecs_id(ecs_i32_t), &a },
        { ecs_id(ecs_i32_t), &b }
    };
    ecs_value_t result = {0};

    test_int(ecs_function_call(world, function, 2, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 30);

    ecs_value_fini(world, &result);
    ecs_fini(world);
}

void Function_call_w_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t logistics = ecs_entity(world, {
        .name = "foo.logistics"
    });
    ecs_entity_t carrier = ecs_struct(world, {
        .entity = ecs_entity(world, {
            .name = "Carrier",
            .parent = logistics
        }),
        .members = {
            {"home", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "using foo"
    LINE "fn create(parent: entity) -> entity {"
    LINE "    new { logistics.Carrier: { home: parent } }"
    LINE "}";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "create");
    test_assert(function != 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_value_t argv[] = {
        { ecs_id(ecs_entity_t), &parent }
    };
    ecs_value_t result = {0};

    test_int(ecs_function_call(world, function, 1, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_entity_t));
    test_assert(result.ptr != NULL);

    ecs_entity_t spawned = *(ecs_entity_t*)result.ptr;
    const ecs_entity_t *home = ecs_get_id(world, spawned, carrier);
    test_assert(home != NULL);
    test_uint(*home, parent);

    ecs_value_fini(world, &result);
    ecs_fini(world);
}

void Function_call_w_using_nested(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t logistics = ecs_entity(world, {
        .name = "foo.logistics"
    });
    ecs_entity_t carrier = ecs_struct(world, {
        .entity = ecs_entity(world, {
            .name = "Carrier",
            .parent = logistics
        }),
        .members = {
            {"home", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "using foo.logistics"
    LINE "fn create(parent: entity) -> entity {"
    LINE "    new { Carrier: { home: parent } }"
    LINE "}";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "create");
    test_assert(function != 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_value_t argv[] = {
        { ecs_id(ecs_entity_t), &parent }
    };
    ecs_value_t result = {0};

    test_int(ecs_function_call(world, function, 1, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_entity_t));
    test_assert(result.ptr != NULL);

    ecs_entity_t spawned = *(ecs_entity_t*)result.ptr;
    const ecs_entity_t *home = ecs_get_id(world, spawned, carrier);
    test_assert(home != NULL);
    test_uint(*home, parent);

    ecs_value_fini(world, &result);
    ecs_fini(world);
}

void Function_call_w_using_wildcard(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t logistics = ecs_entity(world, {
        .name = "foo.logistics"
    });
    ecs_entity_t carrier = ecs_struct(world, {
        .entity = ecs_entity(world, {
            .name = "Carrier",
            .parent = logistics
        }),
        .members = {
            {"home", ecs_id(ecs_entity_t)}
        }
    });

    const char *expr =
    HEAD "using foo.*"
    LINE "fn create(parent: entity) -> entity {"
    LINE "    new { Carrier: { home: parent } }"
    LINE "}";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "create");
    test_assert(function != 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_value_t argv[] = {
        { ecs_id(ecs_entity_t), &parent }
    };
    ecs_value_t result = {0};

    test_int(ecs_function_call(world, function, 1, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_entity_t));
    test_assert(result.ptr != NULL);

    ecs_entity_t spawned = *(ecs_entity_t*)result.ptr;
    const ecs_entity_t *home = ecs_get_id(world, spawned, carrier);
    test_assert(home != NULL);
    test_uint(*home, parent);

    ecs_value_fini(world, &result);
    ecs_fini(world);
}

void Function_call_from_stage(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run_w_desc(world, NULL,
        "fn add(a: i32, b: i32) -> i32 { a + b }", &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "add");
    test_assert(function != 0);

    int32_t a = 10;
    int32_t b = 20;
    ecs_value_t argv[] = {
        { ecs_id(ecs_i32_t), &a },
        { ecs_id(ecs_i32_t), &b }
    };
    ecs_value_t result = {0};
    ecs_world_t *stage = ecs_get_stage(world, 0);

    test_int(ecs_function_call(stage, function, 2, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 30);

    ecs_value_fini(stage, &result);
    ecs_fini(world);
}

void Function_call_w_new_w_different_args(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { ecs_entity_t value; } EntityRef;
    ecs_entity_t ecs_id(EntityRef) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "EntityRef" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    test_int(ecs_script_run_w_desc(world, NULL,
        "fn create(parent: entity) -> entity {\n"
        "    new _ { EntityRef: {value: parent} }\n"
        "}", &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "create");
    test_assert(function != 0);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t result_a = 0;
    ecs_value_t arg_a = { ecs_id(ecs_entity_t), &parent_a };
    ecs_value_t value_a = { ecs_id(ecs_entity_t), &result_a };
    test_int(ecs_function_call(
        world, function, 1, &arg_a, &value_a), 0);

    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t result_b = 0;
    ecs_value_t arg_b = { ecs_id(ecs_entity_t), &parent_b };
    ecs_value_t value_b = { ecs_id(ecs_entity_t), &result_b };
    test_int(ecs_function_call(
        world, function, 1, &arg_b, &value_b), 0);

    const EntityRef *ref_a = ecs_get(world, result_a, EntityRef);
    const EntityRef *ref_b = ecs_get(world, result_b, EntityRef);
    test_assert(ref_a != NULL);
    test_assert(ref_b != NULL);
    test_uint(ref_a->value, parent_a);
    test_uint(ref_b->value, parent_b);

    ecs_fini(world);
}

void Function_call_w_result(void) {
    ecs_world_t *world = ecs_init();

    test_int(ecs_script_run_w_desc(world, NULL,
        "fn add(a: i32, b: i32) -> i32 { a + b }", &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "add");
    test_assert(function != 0);

    int32_t a = 10;
    int32_t b = 20;
    int32_t value = 0;
    ecs_value_t argv[] = {
        { ecs_id(ecs_i32_t), &a },
        { ecs_id(ecs_i32_t), &b }
    };
    ecs_value_t result = { ecs_id(ecs_i32_t), &value };

    test_int(ecs_function_call(world, function, 2, argv, &result), 0);
    test_int(value, 30);

    ecs_fini(world);
}

static
void Function_method_add_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    test_int(argc, 1);
    *(int32_t*)result->ptr =
        *(int32_t*)argv[0].ptr + *(int32_t*)argv[1].ptr;
}

void Function_method_call(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t method = ecs_method(world, {
        .name = "add",
        .parent = ecs_id(ecs_i32_t),
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "value", ecs_id(ecs_i32_t) }
        },
        .callback = Function_method_add_callback
    });

    int32_t instance_value = 10;
    int32_t arg_value = 20;
    ecs_value_t instance = { ecs_id(ecs_i32_t), &instance_value };
    ecs_value_t argv[] = {
        { ecs_id(ecs_i32_t), &arg_value }
    };
    ecs_value_t result = {0};

    test_int(ecs_method_call(
        world, method, &instance, 1, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 30);

    ecs_value_fini(world, &result);
    ecs_fini(world);
}

void Function_method_call_from_stage(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t method = ecs_method(world, {
        .name = "add",
        .parent = ecs_id(ecs_i32_t),
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "value", ecs_id(ecs_i32_t) }
        },
        .callback = Function_method_add_callback
    });

    int32_t instance_value = 10;
    int32_t arg_value = 20;
    ecs_value_t instance = { ecs_id(ecs_i32_t), &instance_value };
    ecs_value_t argv[] = {
        { ecs_id(ecs_i32_t), &arg_value }
    };
    ecs_value_t result = {0};
    ecs_world_t *stage = ecs_get_stage(world, 0);

    test_int(ecs_method_call(
        stage, method, &instance, 1, argv, &result), 0);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 30);

    ecs_value_fini(stage, &result);
    ecs_fini(world);
}

void Function_to_str_roundtrip(void) {
    ecs_world_t *world = ecs_init();

    const char *src =
    "fn add(a: i32, b: i32) -> i32 { a + b }";

    ecs_script_t *script = ecs_script_parse(world, NULL, src, &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_assert(str != NULL);
    test_assert(strstr(str, "fn") != NULL);
    test_assert(strstr(str, "add") != NULL);
    test_assert(strstr(str, "->") != NULL);
    test_assert(strstr(str, "i32") != NULL);

    ecs_os_free(str);
    ecs_script_free(script);

    ecs_fini(world);
}

void Function_arrow_no_spaces(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32)->i32 { a + b }"
    LINE "Foo { Position: {add(1, 2), add(3, 4)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 7);

    ecs_fini(world);
}

void Function_arrow_split_dash_gt(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) - > i32 { a + b }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_nested_runtime_error(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn inner(i: i32) -> i32 {"
    LINE "    match i {"
    LINE "        1: 10"
    LINE "    }"
    LINE "}"
    LINE "fn outer(i: i32) -> i32 { inner(i) + 1 }"
    LINE "const r = outer(2)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_const_runtime_error(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn fail(i: i32) -> i32 {"
    LINE "    match i {"
    LINE "        1: 10"
    LINE "    }"
    LINE "}"
    LINE "fn caller(i: i32) -> i32 {"
    LINE "    const x: i32 = fail(i)"
    LINE "    x + 1"
    LINE "}"
    LINE "const r = caller(2)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_fn_w_hoisted_var(void) {
    test_quarantine("Aug 13 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const x = 10"
    LINE "fn get_x() -> i64 { x }";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "get_x");
    test_assert(function != 0);

    ecs_value_t result = {0};
    test_int(ecs_function_call(world, function, 0, NULL, &result), 0);
    test_uint(result.type, ecs_id(ecs_i64_t));
    test_assert(result.ptr != NULL);
    test_int(*(int64_t*)result.ptr, 10);

    ecs_value_fini(world, &result);
    ecs_fini(world);
}

static int32_t function_hidden_state = 1;
static int32_t function_scale_invoked = 0;

static void function_scale_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    function_scale_invoked ++;
    *(ecs_i32_t*)result->ptr = 
        *(ecs_i32_t*)argv[0].ptr * function_hidden_state;
}

void Function_memoized_against_args_ignores_hidden_state(void) {
    typedef struct {
        ecs_i32_t i;
    } Ui;

    ecs_world_t *world = ecs_init();

    function_hidden_state = 1;
    function_scale_invoked = 0;

    ecs_entity_t ui = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ui" }),
        .members = {
            {"i", ecs_id(ecs_i32_t)}
        }
    });

    ecs_function(world, {
        .name = "scale",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ .name = "v", .type = ecs_id(ecs_i32_t) }},
        .callback = function_scale_callback
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ui, sizeof(Ui), &(Ui){2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "a { Ui: {scale(source[Ui].i)} }"
    });
    test_assert(script != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    const Ui *v = ecs_get_id(world, a, ui);
    test_assert(v != NULL);
    test_int(v->i, 2);
    test_int(function_scale_invoked, 1);

    function_hidden_state = 10;

    ecs_progress(world, 0);
    ecs_progress(world, 0);
    ecs_progress(world, 0);

    v = ecs_get_id(world, a, ui);
    test_assert(v != NULL);
    test_int(v->i, 2);
    test_int(function_scale_invoked, 1);

    ecs_set_id(world, source, ui, sizeof(Ui), &(Ui){3});

    v = ecs_get_id(world, a, ui);
    test_assert(v != NULL);
    test_int(v->i, 30);
    test_int(function_scale_invoked, 2);

    ecs_fini(world);
}

void Function_fn_w_large_struct_param_no_leak(void) {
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
    HEAD "fn get_x(v: Large) -> i32 { v.x }";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "get_x");
    test_assert(function != 0);

    int32_t *arg = ecs_os_calloc(ECS_SIZEOF(int32_t) * 1025);
    arg[0] = 10;
    ecs_value_t argv[1] = {{ .type = large, .ptr = arg }};

    {
        ecs_value_t result = {0};
        test_int(ecs_function_call(world, function, 1, argv, &result), 0);
        test_assert(result.ptr != NULL);
        test_int(*(int32_t*)result.ptr, 10);
        ecs_value_fini(world, &result);
    }

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 100; i ++) {
        ecs_value_t result = {0};
        test_int(ecs_function_call(world, function, 1, argv, &result), 0);
        test_assert(result.ptr != NULL);
        test_int(*(int32_t*)result.ptr, 10);
        ecs_value_fini(world, &result);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_os_free(arg);
    ecs_fini(world);
}

void Function_entity_lookup_w_null_path(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    test_assert(foo != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "p", ecs_string_t);
    test_assert(var != NULL);
    test_assert(*(char**)var->value.ptr == NULL);

    ecs_expr_eval_desc_t desc = { .vars = vars };

    ecs_value_t result = {0};
    test_assert(ecs_expr_run(world, "Foo.lookup($p)", &result, &desc) != NULL);
    test_assert(result.type == ecs_id(ecs_entity_t));
    test_uint(0, *(ecs_entity_t*)result.ptr);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

static
void Function_redeclare_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    *(int32_t*)result->ptr = *(int32_t*)argv[0].ptr + 1;
}

void Function_redeclare_function_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t f = ecs_function(world, {
        .name = "inc",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) }
        },
        .callback = Function_redeclare_callback
    });
    test_assert(f != 0);

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 100; i ++) {
        test_uint(f, ecs_function(world, {
            .name = "inc",
            .return_type = ecs_id(ecs_i32_t),
            .params = {
                { "a", ecs_id(ecs_i32_t) }
            },
            .callback = Function_redeclare_callback
        }));
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Function_redeclare_method_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_method(world, {
        .name = "inc",
        .parent = ecs_id(ecs_i32_t),
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) }
        },
        .callback = Function_redeclare_callback
    });
    test_assert(m != 0);

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 100; i ++) {
        test_uint(m, ecs_method(world, {
            .name = "inc",
            .parent = ecs_id(ecs_i32_t),
            .return_type = ecs_id(ecs_i32_t),
            .params = {
                { "a", ecs_id(ecs_i32_t) }
            },
            .callback = Function_redeclare_callback
        }));
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void Function_repeated_nested_calls_with_strings(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run_w_desc(world, NULL,
        "fn inner(s: string) -> string { \"{s}!\" }\n"
        "fn outer(s: string) -> string { inner(inner(s)) }",
        &ir_desc, NULL), 0);
    ecs_entity_t function = ecs_lookup(world, "outer");
    test_assert(function != 0);
    for (int i = 0; i < 100; i ++) {
        ecs_string_t text = i % 2 ? "second" : "first";
        ecs_value_t arg = {ecs_id(ecs_string_t), &text};
        ecs_value_t result = {0};
        test_int(ecs_function_call(world, function, 1, &arg, &result), 0);
        test_str(*(char**)result.ptr, i % 2 ? "second!!" : "first!!");
        ecs_value_fini(world, &result);
    }
    ecs_fini(world);
}

void Function_repeated_calls_after_error(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run_w_desc(world, NULL,
        "fn pick(i: i32) -> string { match i { 1: \"ok\" } }",
        &ir_desc, NULL), 0);
    ecs_entity_t function = ecs_lookup(world, "pick");
    test_assert(function != 0);
    ecs_log_set_level(-4);
    for (int i = 0; i < 100; i ++) {
        int32_t input = i % 2;
        ecs_value_t arg = {ecs_id(ecs_i32_t), &input};
        ecs_value_t result = {0};
        int status = ecs_function_call(world, function, 1, &arg, &result);
        if (input) {
            test_int(status, 0);
            test_str(*(char**)result.ptr, "ok");
        } else {
            test_assert(status != 0);
        }
        ecs_value_fini(world, &result);
    }
    ecs_fini(world);
}

void Function_semicolon_separated_body(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { const c = a + b; const d = c * 2; d }"
    LINE "Foo { Position: {add(2, 3), add(10, 20)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 60);

    ecs_fini(world);
}

void Function_member_of_call_result(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn make(x: f32, y: f32) -> Position { {x, y} }"
    LINE "Foo { Position: {make(10, 20).y, make(30, 40).x} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Function_fn_after_nested_template_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "if false {"
    LINE "  x {}"
    LINE "}"
    LINE "parent {"
    LINE "  template Foo {"
    LINE "    a {"
    LINE "      b {}"
    LINE "    }"
    LINE "  }"
    LINE "  fn f(v: i32) -> i32 {"
    LINE "    v + 1"
    LINE "  }"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "parent.Foo") != 0);
    test_assert(ecs_lookup(world, "parent.f") != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Function_fn_body_unresolved_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: i32) -> i32 {"
    LINE "  const x = Unknown"
    LINE "  a"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "f") == 0);

    ecs_fini(world);
}

void Function_fn_return_unresolved(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f() -> i32 {"
    LINE "  Unknown"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "f") == 0);

    ecs_fini(world);
}

void Function_method_call_collection_count(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t vec_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });

    ecs_entity_t method = ecs_lookup(world, "flecs.script.collection.count");
    test_assert(method != 0);

    ecs_vec_t vec;
    ecs_vec_init_t(NULL, &vec, int32_t, 3);
    ecs_vec_append_t(NULL, &vec, int32_t)[0] = 10;
    ecs_vec_append_t(NULL, &vec, int32_t)[0] = 20;
    ecs_vec_append_t(NULL, &vec, int32_t)[0] = 30;

    ecs_value_t instance = { vec_type, &vec };
    ecs_value_t result = {0};

    test_int(ecs_method_call(
        world, method, &instance, 0, NULL, &result), 0);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 3);

    ecs_value_fini(world, &result);
    ecs_vec_fini_t(NULL, &vec, int32_t);
    ecs_fini(world);
}

typedef struct FnTrivialMove {
    char *a;
} FnTrivialMove;

ECS_CTOR(FnTrivialMove, ptr, {
    ptr->a = NULL;
})

ECS_DTOR(FnTrivialMove, ptr, {
    ecs_os_free(ptr->a);
})

ECS_COPY(FnTrivialMove, dst, src, {
    ecs_os_free(dst->a);
    dst->a = ecs_os_strdup(src->a);
})

void Function_struct_return_w_dtor_no_move(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnTrivialMove);

    ecs_set_hooks(world, FnTrivialMove, {
        .ctor = ecs_ctor(FnTrivialMove),
        .dtor = ecs_dtor(FnTrivialMove),
        .copy = ecs_copy(FnTrivialMove)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnTrivialMove),
        .members = {
            {"a", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "fn make(s: string) -> FnTrivialMove { {s} }"
    LINE "Foo { FnTrivialMove: {make(\"hello\").a} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const FnTrivialMove *p = ecs_get(world, foo, FnTrivialMove);
    test_assert(p != NULL);
    test_str(p->a, "hello");

    ecs_fini(world);
}

void Function_struct_component_from_fn_w_dtor_no_move(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnTrivialMove);

    ecs_set_hooks(world, FnTrivialMove, {
        .ctor = ecs_ctor(FnTrivialMove),
        .dtor = ecs_dtor(FnTrivialMove),
        .copy = ecs_copy(FnTrivialMove)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnTrivialMove),
        .members = {
            {"a", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "fn make(s: string) -> FnTrivialMove { {s} }"
    LINE "Foo { FnTrivialMove: make(\"hello\") }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const FnTrivialMove *p = ecs_get(world, foo, FnTrivialMove);
    test_assert(p != NULL);
    test_str(p->a, "hello");

    ecs_fini(world);
}

void Function_match_struct_w_dtor_no_move(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnTrivialMove);

    ecs_set_hooks(world, FnTrivialMove, {
        .ctor = ecs_ctor(FnTrivialMove),
        .dtor = ecs_dtor(FnTrivialMove),
        .copy = ecs_copy(FnTrivialMove)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnTrivialMove),
        .members = {
            {"a", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop c: i32 = 1"
    LINE "  FnTrivialMove: match $c {"
    LINE "    1: {\"hello\"}"
    LINE "    2: {\"world\"}"
    LINE "  }"
    LINE "}"
    LINE "Foo { T }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const FnTrivialMove *p = ecs_get(world, foo, FnTrivialMove);
    test_assert(p != NULL);
    test_str(p->a, "hello");

    ecs_fini(world);
}

void Function_struct_member_from_fn_w_dtor_no_move(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, FnTrivialMove);

    ecs_set_hooks(world, FnTrivialMove, {
        .ctor = ecs_ctor(FnTrivialMove),
        .dtor = ecs_dtor(FnTrivialMove),
        .copy = ecs_copy(FnTrivialMove)
    });

    ecs_struct(world, {
        .entity = ecs_id(FnTrivialMove),
        .members = {
            {"a", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "struct Outer(inner: FnTrivialMove)"
    LINE "fn make(s: string) -> FnTrivialMove { {s} }"
    LINE "Foo { Outer: {inner: make(\"hello\")} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t outer = ecs_lookup(world, "Outer");
    test_assert(outer != 0);
    const FnTrivialMove *p = ecs_get_id(world, foo, outer);
    test_assert(p != NULL);
    test_str(p->a, "hello");

    ecs_fini(world);
}

static void Function_optional_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    int32_t sum = argc * 100;
    int32_t i;
    for (i = 0; i < argc; i ++) {
        sum += *(int32_t*)argv[i].ptr;
    }
    *(int32_t*)result->ptr = sum;
}

static int32_t Function_void_invoked = 0;

static void Function_void_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    test_assert(result != NULL);
    test_assert(result->ptr == NULL);
    Function_void_invoked ++;
}

void Function_optional_params(void) {
    ecs_world_t *world = ecs_init();

    ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t), true, "Second value" },
            { "c", ecs_id(ecs_i32_t), true }
        },
        .callback = Function_optional_callback
    });

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "a { Position: {sum(1), sum(1, 2)} }"
    LINE "b { Position: {sum(1, 2, 3), 0} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const Position *p = ecs_get(world, ecs_lookup(world, "a"), Position);
    test_assert(p != NULL);
    test_int(p->x, 101);
    test_int(p->y, 203);

    p = ecs_get(world, ecs_lookup(world, "b"), Position);
    test_assert(p != NULL);
    test_int(p->x, 306);

    ecs_fini(world);
}

void Function_optional_params_missing_required(void) {
    ecs_world_t *world = ecs_init();

    ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t), true }
        },
        .callback = Function_optional_callback
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const v = sum()", &ir_desc, NULL) != 0);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const v = sum(1, 2, 3)", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_optional_params_call(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t function = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t), true }
        },
        .callback = Function_optional_callback
    });

    const EcsScriptFunction *f = ecs_get(world, function, EcsScriptFunction);
    test_assert(f != NULL);
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    test_bool(params[0].optional, false);
    test_bool(params[1].optional, true);

    int32_t a = 5;
    ecs_value_t argv[] = {{ .type = ecs_id(ecs_i32_t), .ptr = &a }};
    int32_t v = 0;
    ecs_value_t result = { .type = ecs_id(ecs_i32_t), .ptr = &v };
    test_int(ecs_function_call(world, function, 1, argv, &result), 0);
    test_int(v, 105);

    ecs_fini(world);
}

void Function_param_brief(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t function = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t), false, "First value" },
            { "b", ecs_id(ecs_i32_t) }
        },
        .callback = Function_optional_callback
    });

    const EcsScriptFunction *f = ecs_get(world, function, EcsScriptFunction);
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    test_str(params[0].brief, "First value");
    test_str(params[1].brief, NULL);

    ecs_entity_t copy = ecs_clone(world, 0, function, true);
    f = ecs_get(world, copy, EcsScriptFunction);
    test_assert(f != NULL);
    params = ecs_vec_first(&f->params);
    test_str(params[0].brief, "First value");
    test_str(params[0].name, "a");

    ecs_fini(world);
}

void Function_void_return_call(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t function = ecs_function(world, {
        .name = "noop",
        .callback = Function_void_callback
    });

    ecs_value_t result = {0};
    test_int(ecs_function_call(world, function, 0, NULL, &result), 0);
    test_int(Function_void_invoked, 1);
    test_uint(result.type, 0);
    test_assert(result.ptr == NULL);

    ecs_fini(world);
}

void Function_void_call_statement(void) {
    ecs_world_t *world = ecs_init();

    ecs_function(world, {
        .name = "notify",
        .callback = Function_void_callback,
        .is_mut = true
    });

    const char *code =
        HEAD "fn relay() { notify() }"
        LINE "relay()"
        LINE "parent { relay() }";

    test_int(ecs_script_run_w_desc(world, NULL, code, &ir_desc, NULL), 0);
    test_int(Function_void_invoked, 2);

    ecs_fini(world);
}

void Function_void_return_in_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_function(world, {
        .name = "noop",
        .callback = Function_void_callback
    });

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const v = noop()", &ir_desc, NULL) != 0);
    test_int(Function_void_invoked, 0);

    ecs_fini(world);
}

void Function_query_as_bool_arg(void) {
    ecs_world_t *world = ecs_init();

    typedef struct { bool a, b; } BoolPair;
    ecs_entity_t ecs_id(BoolPair) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "BoolPair" }),
        .members = {
            {"a", ecs_id(ecs_bool_t)},
            {"b", ecs_id(ecs_bool_t)}
        }
    });

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity(world, { .name = "Other" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, tag);

    const char *expr =
    HEAD "fn negate(b: bool) -> bool { !b }"
    LINE "query q { Tag }"
    LINE "query r { Other }"
    LINE "Foo { BoolPair: {negate(q), negate(r)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const BoolPair *p = ecs_get_id(world, foo, ecs_id(BoolPair));
    test_assert(p != NULL);
    test_bool(p->a, false);
    test_bool(p->b, true);

    ecs_fini(world);
}

void Function_query_in_fn_body(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity(world, { .name = "Tag" });

    const char *expr =
    HEAD "fn has_tags() -> bool {"
    LINE "  query q { Tag }"
    LINE "  q"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_control_flow_w_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn sum_to(n: i32) -> i32 {"
    LINE "  mut total: i32 = 0"
    LINE "  for i in 0..n {"
    LINE "    if i == 2 {"
    LINE "      continue"
    LINE "    }"
    LINE "    total += i"
    LINE "  }"
    LINE "  mut k: i32 = 0"
    LINE "  while k < 2 {"
    LINE "    k += 1"
    LINE "    total *= 2"
    LINE "  }"
    LINE "  total"
    LINE "}"
    LINE "Foo { Position: {sum_to(4), sum_to(5)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "sum_to"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, false);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 16);
    test_int(p->y, 32);

    ecs_fini(world);
}

void Function_return_local_from_if(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn clamp(v: i32, max: i32) -> i32 {"
    LINE "  mut r = v"
    LINE "  if v > max {"
    LINE "    r = max"
    LINE "  }"
    LINE "  r"
    LINE "}"
    LINE "Foo { Position: {clamp(5, 10), clamp(20, 10)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 10);

    ecs_fini(world);
}

void Function_read_mut_var_is_not_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "export mut m: i32 = 7"
    LINE "fn get() -> i32 { m * 2 }"
    LINE "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "Foo { Position: {get(), add(1, 2)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "get"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, false);

    f = ecs_get(world, ecs_lookup(world, "add"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, false);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 14);
    test_int(p->y, 3);

    ecs_fini(world);
}

void Function_assign_mut_var_is_mut(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut m: i32 = 0"
    LINE "fn set(v: i32) { m = v }"
    LINE "fn set_local(v: i32) -> i32 {"
    LINE "  mut l = v"
    LINE "  l = l + 1"
    LINE "  l"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "set"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    f = ecs_get(world, ecs_lookup(world, "set_local"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, false);

    ecs_fini(world);
}

void Function_assign_component_is_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .code = HEAD "e { Position: {1, 2} }"
            LINE "fn move(t: entity, x: f32) { t[Position].x = x }"
            LINE "async { move(e, 10) }",
        .ir = ir_enabled
    });
    test_assert(s != 0);
    const EcsScript *comp = ecs_get(world, s, EcsScript);
    test_assert(comp != NULL);
    test_assert(comp->error == NULL);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "move"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    ecs_script_tasks_progress(world);

    const Position *p = ecs_get(world, ecs_lookup(world, "e"), Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Function_call_mut_fn_is_mut(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut m: i32 = 0"
    LINE "fn set(v: i32) { m = v }"
    LINE "fn set_twice(v: i32) -> i32 {"
    LINE "  set(v)"
    LINE "  set(v * 2)"
    LINE "  v"
    LINE "}"
    LINE "fn nested(v: i32) -> i32 { set_twice(v) + 1 }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "set_twice"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    f = ecs_get(world, ecs_lookup(world, "nested"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    ecs_fini(world);
}

void Function_emit_is_mut(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "event E"
    LINE "fn send() { emit E }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "send"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    ecs_fini(world);
}

void Function_no_return_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn nothing(a: i32) { const b = a }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const EcsScriptFunction *f = ecs_get(
        world, ecs_lookup(world, "nothing"), EcsScriptFunction);
    test_assert(f != NULL);
    test_uint(f->return_type, 0);
    test_bool(f->is_mut, false);

    ecs_fini(world);
}

void Function_no_return_type_in_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "fn nothing() { }\nconst v = nothing()", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

static int32_t Function_mut_invoked = 0;

static void Function_mut_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    Function_mut_invoked ++;
    *(int32_t*)result->ptr = Function_mut_invoked;
}

void Function_native_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t function = ecs_function(world, {
        .name = "bump",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Function_mut_callback,
        .is_mut = true
    });

    const EcsScriptFunction *f = ecs_get(world, function, EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "export const x = bump()", &ir_desc, NULL) != 0);
    test_int(Function_mut_invoked, 0);

    ecs_entity_t s = ecs_script(world, {
        .code = HEAD "fn bump_twice() {"
            LINE "  bump()"
            LINE "  bump()"
            LINE "}"
            LINE "async { bump_twice() }",
        .ir = ir_enabled
    });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    f = ecs_get(world, ecs_lookup(world, "bump_twice"), EcsScriptFunction);
    test_assert(f != NULL);
    test_bool(f->is_mut, true);

    ecs_script_tasks_progress(world);
    test_int(Function_mut_invoked, 2);

    ecs_fini(world);
}

void Function_redeclare_fn(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "fn add(a: i32, b: i32) -> i32 { a - b }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_redeclare_native_fn(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t function = ecs_function(world, {
        .name = "bump",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Function_mut_callback
    });

    const char *expr =
    HEAD "fn bump() -> i32 { 10 }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    const EcsScriptFunction *f = ecs_get(world, function, EcsScriptFunction);
    test_assert(f != NULL);
    test_assert(f->callback == Function_mut_callback);

    ecs_fini(world);
}

void Function_redeclare_fn_in_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "parent {"
    LINE "  fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "  fn add(a: i32, b: i32) -> i32 { a - b }"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_same_fn_name_in_different_scopes(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
    LINE "parent {"
    LINE "  fn add(a: i32, b: i32) -> i32 { a - b }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "add") != 0);
    test_assert(ecs_lookup(world, "parent.add") != 0);
    test_assert(ecs_lookup(world, "add") != ecs_lookup(world, "parent.add"));

    ecs_fini(world);
}

void Function_update_script_w_fn(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .code = HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
            LINE "Foo { Position: {add(2, 3), add(10, 20)} }",
        .ir = ir_enabled
    });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 30);

    test_int(ecs_script_update(world, s, 0,
        HEAD "fn add(a: i32, b: i32) -> i32 { a - b }"
        LINE "Foo { Position: {add(2, 3), add(10, 20)} }"), 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, -1);
    test_int(p->y, -10);

    ecs_fini(world);
}

void Function_update_script_w_fn_twice(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t s = ecs_script(world, {
        .code = HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
            LINE "Foo { Position: {add(2, 3), add(10, 20)} }",
        .ir = ir_enabled
    });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0,
        HEAD "fn add(a: i32, b: i32) -> i32 { a + b }"
        LINE "fn add(a: i32, b: i32) -> i32 { a - b }"
        LINE "Foo { Position: {add(2, 3), add(10, 20)} }") != 0);
    ecs_log_set_level(-1);

    test_int(ecs_script_update(world, s, 0,
        HEAD "fn add(a: i32, b: i32) -> i32 { a * b }"
        LINE "Foo { Position: {add(2, 3), add(10, 20)} }"), 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 6);
    test_int(p->y, 200);

    ecs_fini(world);
}

void Function_match_case_w_multiline_binary_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "fn f(s: i32) -> i32 {"
    LINE "  match s {"
    LINE "    0: (2 +"
    LINE "      3)"
    LINE "    _: 4"
    LINE "  }"
    LINE "}"
    LINE "Foo { Position: {f(0), f(1)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Function_vector_param(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: f32)"
    LINE "fn total(v: f32[]) -> f32 { v.sum() }"
    LINE "e { Result: {total([1, 2, 3])} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 6}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_array_param(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: i32)"
    LINE "fn second(v: i32[3]) -> i32 { v[1] }"
    LINE "const a: i32[3] = [10, 20, 30]"
    LINE "e { Result: {second(a)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 20}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_struct_vector_param(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: f32, y: f32)"
    LINE "struct Result(v: f32)"
    LINE "fn sum_x(v: Point[]) -> f32 { v.sum((el) -> { el.x }) }"
    LINE "const points: Point[] = [{1, 2}, {3, 4}]"
    LINE "e { Result: {sum_x(points)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 4}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_vector_return(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: vector(i32))"
    LINE "fn twice(v: i32[]) -> i32[] { v.map((el) -> { el * 2 }) }"
    LINE "e { Result: {twice([1, 2, 3])} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: [2, 4, 6]}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_array_return(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(count: i32, v: f32)"
    LINE "fn three() -> f32[3] { [1, 2, 3] }"
    LINE "const r = three()"
    LINE "e { Result: {r.count(), r[1] / 4} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{count: 3, v: 0.5}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_vector_param_no_leak(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn total(v: i32[]) -> i32 { v.sum() }"
    LINE "export const values: i32[] = [1, 2, 3]";

    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t function = ecs_lookup(world, "total");
    test_assert(function != 0);

    ecs_value_t values = ecs_const_var_get(world, ecs_lookup(world, "values"));
    test_assert(values.ptr != NULL);
    ecs_value_t argv[1] = {values};

    {
        ecs_value_t result = {0};
        test_int(ecs_function_call(world, function, 1, argv, &result), 0);
        test_assert(result.ptr != NULL);
        test_int(*(int32_t*)result.ptr, 6);
        ecs_value_fini(world, &result);
    }

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 100; i ++) {
        ecs_value_t result = {0};
        test_int(ecs_function_call(world, function, 1, argv, &result), 0);
        test_assert(result.ptr != NULL);
        test_int(*(int32_t*)result.ptr, 6);
        ecs_value_fini(world, &result);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(balance_after, balance_before);

    ecs_fini(world);
}

void Function_type_args_param(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: f32)"
    LINE "fn total(v: vector(f32)) -> f32 { v.sum() }"
    LINE "e { Result: {total([1, 2, 3])} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 6}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_type_args_param_w_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: f32)"
    LINE "const N = 2"
    LINE "fn second(v: array(f32, N)) -> f32 { v[1] }"
    LINE "e { Result: {second([10, 20])} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 20}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_type_args_param_w_dims(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: string)"
    LINE "fn second(v: map(i32, string)[]) -> string { v[1][2] }"
    LINE "e { Result: {second([[1: \"a\"], [2: \"b\"]])} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: \"b\"}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_type_args_return(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: vector(i32))"
    LINE "fn twice(v: i32[]) -> vector(i32) { v.map((el) -> { el * 2 }) }"
    LINE "e { Result: {twice([1, 2, 3])} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: [2, 4, 6]}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Function_type_args_invalid_param_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "fn f(a: f32(1)) -> f32 { a }",
        &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_type_args_to_str(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "fn f(a: vector(f32)[], b: map(i32, string)) -> array(f32, 2)[] { [] }",
        NULL, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_str(str,
    HEAD "{"
    LINE "  fn: f(a: vector(@f32)[], b: map(@i32, @string)) -> array(@f32, 2)[] {"
    LINE "    return: {}"
    LINE "  }"
    LINE "  "
    LINE "}"
    LINE "");
    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

static void Function_noop_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx; (void)argc; (void)argv; (void)result;
}

void Function_copy_preserves_is_mut_is_event(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t fn = ecs_function(world, {
        .name = "f",
        .callback = Function_noop_callback,
        .is_mut = true
    });
    test_assert(fn != 0);

    EcsScriptFunction *f = ecs_get_mut(world, fn, EcsScriptFunction);
    test_assert(f != NULL);
    f->is_event = true;

    ecs_entity_t clone = ecs_clone(world, 0, fn, true);
    test_assert(clone != 0);

    const EcsScriptFunction *c = ecs_get(world, clone, EcsScriptFunction);
    test_assert(c != NULL);
    test_assert(c->callback == Function_noop_callback);
    test_bool(c->is_mut, true);
    test_bool(c->is_event, true);

    ecs_fini(world);
}

void Function_call_component_wo_callback(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t f = ecs_entity(world, { .name = "f" });
    EcsScriptFunction *ptr = ecs_ensure(world, f, EcsScriptFunction);
    ptr->return_type = ecs_id(ecs_i32_t);
    ecs_modified(world, f, EcsScriptFunction);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const v = f()", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_fn_param_non_copyable_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f(a: flecs.script.Script) -> i32 {"
    LINE "  1"
    LINE "}"
    LINE "const x = f({})";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Function_error_fails_script(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.script"
    LINE "const limit = 10"
    LINE "core.error(\"value out of range: {limit}\")"
    LINE "Foo {}";

    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "value out of range: 10") != NULL);
    ecs_os_free(result.error);

    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_fini(world);
}

void Function_error_in_script_function(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.script"
    LINE "fn checked(v: i32) -> i32 {"
    LINE "  if v < 0 {"
    LINE "    core.error(\"negative value {v}\")"
    LINE "  }"
    LINE "  v * 2"
    LINE "}"
    LINE "const a = checked(3)"
    LINE "const b = checked(-4)"
    LINE "Bar {}";

    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "negative value -4") != NULL);
    ecs_os_free(result.error);

    test_assert(ecs_lookup(world, "Bar") == 0);

    ecs_fini(world);
}

void Function_error_skips_rest_of_function(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });
    ecs_set(world, foo, Position, {1, 2});

    const char *expr =
    HEAD "using flecs.script"
    LINE "fn move(x: f32) -> f32 {"
    LINE "  if x < 0 {"
    LINE "    core.error(\"cannot move to {x}\")"
    LINE "  }"
    LINE "  Foo[Position].x = x"
    LINE "  x"
    LINE "}";

    ecs_script_t *s = ecs_script_parse(world, NULL, expr, NULL, NULL);
    test_assert(s != NULL);
    test_assert(ecs_script_eval(s, &ir_desc, NULL) == 0);

    ecs_entity_t move = ecs_lookup(world, "move");
    test_assert(move != 0);

    float arg = 5, out = 0;
    ecs_value_t argv = { ecs_id(ecs_f32_t), &arg };
    ecs_value_t result = { ecs_id(ecs_f32_t), &out };
    test_assert(ecs_function_call(world, move, 1, &argv, &result) == 0);

    arg = -1;
    ecs_log_set_level(-4);
    test_assert(ecs_function_call(world, move, 1, &argv, &result) != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 2);

    ecs_script_free(s);
    ecs_fini(world);
}

void Function_error_call_after_error(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "using flecs.script"
    LINE "fn checked(v: i32) -> i32 {"
    LINE "  if v < 0 {"
    LINE "    core.error(\"negative value {v}\")"
    LINE "  }"
    LINE "  v"
    LINE "}";

    ecs_script_t *s = ecs_script_parse(world, NULL, expr, NULL, NULL);
    test_assert(s != NULL);
    test_assert(ecs_script_eval(s, &ir_desc, NULL) == 0);

    ecs_entity_t checked = ecs_lookup(world, "checked");
    test_assert(checked != 0);

    int32_t arg = -1, out = 0;
    ecs_value_t argv = { ecs_id(ecs_i32_t), &arg };
    ecs_value_t result = { ecs_id(ecs_i32_t), &out };

    ecs_log_set_level(-4);
    test_assert(ecs_function_call(world, checked, 1, &argv, &result) != 0);

    arg = 7;
    test_assert(ecs_function_call(world, checked, 1, &argv, &result) == 0);
    test_int(out, 7);

    ecs_script_free(s);
    ecs_fini(world);
}

static void Function_twice(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    *(int32_t*)result->ptr = *(int32_t*)argv[0].ptr * 2;
}

void Function_function_shadowed_by_root_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_function(world, {
        .name = "twice",
        .parent = ecs_entity(world, { .name = "lib" }),
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ .name = "a", .type = ecs_id(ecs_i32_t) }},
        .callback = Function_twice
    });

    ecs_entity(world, { .name = "twice" });

    const char *expr =
    HEAD "module game"
    LINE "using lib"
    LINE "Foo { Position: {twice(2), twice(5)} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_function_shadowed_by_parent_scope_entity_qualified(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_function(world, {
        .name = "twice",
        .parent = ecs_entity(world, { .name = "lib" }),
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ .name = "a", .type = ecs_id(ecs_i32_t) }},
        .callback = Function_twice
    });

    ecs_entity(world, { .name = "game.twice" });

    const char *expr =
    HEAD "module game.ui"
    LINE "using lib"
    LINE "Foo { Position: {lib.twice(2), lib.twice(5)} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "game.ui.Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 4);
    test_int(p->y, 10);

    ecs_fini(world);
}

void Function_export_const_from_call(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn twice(v: f32) -> f32 { v * 2 }"
    LINE "export const c = true"
    LINE "export const a: f32 = twice(3)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "twice") != 0);

    ecs_entity_t c = ecs_lookup(world, "c");
    test_assert(c != 0);
    ecs_value_t cv = ecs_const_var_get(world, c);
    test_uint(cv.type, ecs_id(ecs_bool_t));
    test_bool(*(bool*)cv.ptr, true);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    ecs_value_t av = ecs_const_var_get(world, a);
    test_uint(av.type, ecs_id(ecs_f32_t));
    test_flt(*(float*)av.ptr, 6);

    ecs_fini(world);
}

void Function_fn_param_type_not_a_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, "Foo {}", &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "fn f(a: Foo) -> i32 { a }", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Function_error_return_out_of_range_int(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: i64)"
    LINE "fn to_i64(v: u64) -> i64 { v }"
    LINE "e { Result: {to_i64(18446744073709551615)} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_error_assign_out_of_range_int(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: i32)"
    LINE "fn to_i8(v: i32) -> i32 {"
    LINE "  mut r: i8 = 1"
    LINE "  r = v"
    LINE "  r"
    LINE "}"
    LINE "e { Result: {to_i8(300)} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_call_result_component_assigned_in_function(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Numbers(v: vector(i32))"
    LINE "e { Numbers: {[7, 8]} }"
    LINE "fn change() -> i32 {"
    LINE "  e[Numbers].v = [10, 11, 12, 13, 14, 15, 16, 17, 18, 19]"
    LINE "  1"
    LINE "}"
    LINE "fn make() -> Numbers { {[change(), 2, 3]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t numbers = ecs_lookup(world, "Numbers");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t make = ecs_lookup(world, "make");
    test_assert(numbers != 0);
    test_assert(e != 0);
    test_assert(make != 0);

    ecs_value_t result = {
        .type = numbers,
        .ptr = ecs_get_mut_id(world, e, numbers)
    };
    test_assert(result.ptr != NULL);
    test_int(ecs_function_call(world, make, 0, NULL, &result), 0);

    const ecs_vec_t *v = ecs_get_id(world, e, numbers);
    test_assert(v != NULL);
    test_int(ecs_vec_count(v), 3);
    test_int(ecs_vec_get_t(v, int32_t, 0)[0], 1);
    test_int(ecs_vec_get_t(v, int32_t, 1)[0], 2);
    test_int(ecs_vec_get_t(v, int32_t, 2)[0], 3);

    ecs_fini(world);
}

void Function_call_result_nested_struct_assigned_in_function(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Point(x: i32, y: i32)"
    LINE "struct Points(v: vector(Point))"
    LINE "e { Points: {[{7, 8}]} }"
    LINE "fn change() -> i32 {"
    LINE "  e[Points].v = [{10, 11}, {12, 13}, {14, 15}, {16, 17}]"
    LINE "  1"
    LINE "}"
    LINE "fn make() -> Points { {[{3, change()}]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t points = ecs_lookup(world, "Points");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t make = ecs_lookup(world, "make");
    test_assert(points != 0);
    test_assert(e != 0);
    test_assert(make != 0);

    ecs_value_t result = {
        .type = points,
        .ptr = ecs_get_mut_id(world, e, points)
    };
    test_assert(result.ptr != NULL);
    test_int(ecs_function_call(world, make, 0, NULL, &result), 0);

    typedef struct { int32_t x, y; } Point;

    const ecs_vec_t *v = ecs_get_id(world, e, points);
    test_assert(v != NULL);
    test_int(ecs_vec_count(v), 1);
    test_int(ecs_vec_get_t(v, Point, 0)->x, 3);
    test_int(ecs_vec_get_t(v, Point, 0)->y, 1);

    ecs_fini(world);
}

static void CallFunction(ecs_iter_t *it) {
    ecs_entity_t *function = it->ctx;
    ecs_value_t result = {0};
    test_int(ecs_function_call(it->world, function[0], 0, NULL, &result), 0);
}

void Function_component_assigned_in_function_called_from_system(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "e { Position: {10, 20} }"
    LINE "fn change() {"
    LINE "  e[Position].x = 30"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t change = ecs_lookup(world, "change");
    test_assert(position != 0);
    test_assert(e != 0);
    test_assert(change != 0);

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .callback = CallFunction,
        .ctx = &change
    });

    ecs_progress(world, 0);

    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 30);
    test_flt(p->y, 20);

    ecs_fini(world);
}

void Function_error_for_range_out_of_i32_range(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: i64)"
    LINE "fn last(from: i64, to: i64) -> i64 {"
    LINE "  mut r: i64 = 0"
    LINE "  for i in from..to { r = i }"
    LINE "  r"
    LINE "}"
    LINE "e { Result: {last(4294967296, 4294967299)} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Function_component_operand_before_call_that_creates_entities(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: i64)"
    LINE "const a = new { Result: {10} }"
    LINE "fn spawn() -> i64 {"
    LINE "  for i in 0..40 {"
    LINE "    const e = new { Result: {1} }"
    LINE "  }"
    LINE "  2"
    LINE "}"
    LINE "r { Result: {a[Result].value + spawn()} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t result = ecs_lookup(world, "Result");
    ecs_entity_t r = ecs_lookup(world, "r");
    test_assert(result != 0);
    test_assert(r != 0);

    const int64_t *value = ecs_get_id(world, r, result);
    test_assert(value != NULL);
    test_int(*value, 12);

    ecs_fini(world);
}

void Function_element_operand_before_call_that_replaces_vector(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut numbers: vector(i64) = [10, 20]"
    LINE "fn extend() -> i64 {"
    LINE "  numbers = [10, 20, 30, 40, 50, 60, 70, 80]"
    LINE "  2"
    LINE "}"
    LINE "fn run() -> i64 { numbers[0] + extend() }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t run = ecs_lookup(world, "run");
    test_assert(run != 0);

    int64_t result = 0;
    test_assert(ecs_function_call(world, run, 0, NULL,
        &ecs_value_ptr(ecs_i64_t, &result)) == 0);
    test_int(result, 12);

    ecs_fini(world);
}

void Function_slice_to_call_that_replaces_vector(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut numbers: vector(i64) = [10, 20]"
    LINE "fn extend() -> i64 {"
    LINE "  numbers = [10, 20, 30, 40, 50, 60, 70, 80]"
    LINE "  2"
    LINE "}"
    LINE "fn run() -> i64 { numbers[0..extend()].sum() }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t run = ecs_lookup(world, "run");
    test_assert(run != 0);

    int64_t result = 0;
    test_assert(ecs_function_call(world, run, 0, NULL,
        &ecs_value_ptr(ecs_i64_t, &result)) == 0);
    test_int(result, 30);

    ecs_fini(world);
}
