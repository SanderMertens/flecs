#include <script.h>

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Template_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

void Template_instantiate_w_string_prop_no_leak(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template T {"
    LINE "  prop name: string = \"d\""
    LINE "}"
    LINE "T a(name: \"hello\")";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "T b(name: \"world\")", &ir_desc, NULL) == 0);

    int64_t balance_before = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 10; i ++) {
        ecs_entity_t e = ecs_lookup(world, "b");
        ecs_delete(world, e);
        test_assert(ecs_script_run_w_desc(world, NULL,
            "T b(name: \"world\")", &ir_desc, NULL) == 0);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t a = ecs_lookup(world, "a");
    const char **name = ecs_get_id(world, a, t);
    test_assert(name != NULL);
    test_str(name[0], "hello");

    ecs_fini(world);
}

void Template_template_no_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "template Tree";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_no_props(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    HEAD "Foo {}"
    LINE "template Tree {"
    LINE "  Foo"
    LINE "}"
    LINE "Tree ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));

    ecs_fini(world);
}

void Template_template_no_props_as_tag(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Likes {}"
    LINE "template LikesSelf {"
    LINE "  (Likes, this)"
    LINE "}"
    LINE "Bob {"
    LINE "  LikesSelf"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t likes = ecs_lookup(world, "Likes");
    ecs_entity_t likes_self = ecs_lookup(world, "LikesSelf");
    ecs_entity_t bob = ecs_lookup(world, "Bob");
    test_assert(likes != 0);
    test_assert(likes_self != 0);
    test_assert(bob != 0);
    test_assert(ecs_has_id(world, bob, likes_self));
    test_assert(ecs_has_pair(world, bob, likes, bob));

    ecs_fini(world);
}

void Template_template_no_props_add_deferred(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Likes {}"
    LINE "template LikesSelf {"
    LINE "  (Likes, this)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t likes = ecs_lookup(world, "Likes");
    ecs_entity_t likes_self = ecs_lookup(world, "LikesSelf");
    ecs_entity_t bob = ecs_new(world);
    test_assert(likes != 0);
    test_assert(likes_self != 0);

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, bob, likes_self);
    ecs_merge(stage_1);

    test_assert(ecs_has_id(world, bob, likes_self));
    test_assert(ecs_has_pair(world, bob, likes, bob));

    ecs_fini(world);
}

void Template_template_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "template Tree"
    LINE "{"
    LINE "  Foo"
    LINE "}"
    LINE "Tree ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));

    ecs_fini(world);
}

void Template_template_prop(void) {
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
    LINE "template Tree {"
    LINE "  prop height: f32 = 0"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 1);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));

    ecs_fini(world);
}

void Template_template_2_props(void) {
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
    LINE "template Tree {"
    LINE "  prop width: i32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_i32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    ecs_fini(world);
}

void Template_template_w_using(void) {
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
    HEAD "using flecs.meta"
    LINE "Foo {}"
    LINE "template Tree {"
    LINE "  prop width: i32 = 10"
    LINE "  prop height: f32 = 20"
    LINE "  Foo"
    LINE "}"
    LINE "Tree ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_i32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, ent, tree));
    test_assert(ecs_has_id(world, ent, foo));

    const void *ptr = ecs_get_id(world, ent, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 10, height: 20}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Template_template_instance_w_default_values(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 10"
    LINE "  prop height: f32 = 20"
    LINE "}"
    LINE ""
    LINE "e { Tree }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 10, height: 20}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Template_template_instance_w_assign_default_values(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 10"
    LINE "  prop height: f32 = 20"
    LINE "}"
    LINE ""
    LINE "e { Tree: {} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 10, height: 20}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Template_template_instance_w_overridden_values(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 10"
    LINE "  prop height: f32 = 20"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 30, height: 40} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 30, height: 40}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Template_template_w_prop_implicit_type(void) {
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
    LINE "template Tree {"
    LINE "  prop width = 10"
    LINE "  prop height = 20"
    LINE "}"
    LINE ""
    LINE "e { Tree }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_i64_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_i64_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 10, height: 20}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Template_template_w_child(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child { Position: {width * 10 + 1, height * 20 + 2} }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t root_child = ecs_lookup(world, "child");
    test_assert(root_child == 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 1, height: 2}");
    ecs_os_free(str);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 42);

    ecs_fini(world);
}

void Template_template_w_child_parse_script(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child { Position: {width * 10 + 1, height * 20 + 2} }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    }) != 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 1, height: 2}");
    ecs_os_free(str);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 42);

    ecs_fini(world);
}

void Template_template_w_child_parse_script_twice(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child { Position: {width * 10 + 1, height * 20 + 2} }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    }) != 0);

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    }) != 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 1, height: 2}");
    ecs_os_free(str);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 42);

    ecs_fini(world);
}

void Template_template_w_child_update_after_parse(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child { Position: {width * 10 + 1, height * 20 + 2} }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    }) != 0);

    {
        ecs_entity_t tree = ecs_lookup(world, "Tree");
        test_assert(tree != 0);

        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);

        ecs_entity_t child = ecs_lookup(world, "e.child");
        test_assert(child != 0);
    }

    test_assert(!ecs_is_stage(world));

    const char *expr_update =
    LINE "e { Tree: {width: 3, height: 4} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr_update, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 3, height: 4}");
    ecs_os_free(str);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 31);
    test_int(p->y, 82);

    ecs_fini(world);
}

void Template_template_w_nested_child(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child {"
    LINE "    Position: {width, height}"
    LINE "    grand_child { Position: {height, width} }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    ecs_entity_t grand_child = ecs_lookup(world, "e.child.grand_child");
    test_assert(grand_child != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 1, height: 2}");
    ecs_os_free(str);

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    {
        const Position *p = ecs_get(world, grand_child, Position);
        test_assert(p != NULL);
        test_int(p->x, 2);
        test_int(p->y, 1);
    }

    ecs_fini(world);
}

void Template_template_w_prefab(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  Prefab base {"
    LINE "    Velocity: {width * 2, height * 3}"
    LINE "  }"
    LINE "  child : base {"
    LINE "    Position: {width, height}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    ecs_entity_t base = ecs_lookup(world, "e.base");
    test_assert(base != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 1, height: 2}");
    ecs_os_free(str);

    test_assert(ecs_has_pair(world, child, EcsIsA, base));

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    {
        const Velocity *v = ecs_get(world, child, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2);
        test_int(v->y, 6);
    }

    {
        const Velocity *v = ecs_get(world, base, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2);
        test_int(v->y, 6);
    }

    ecs_fini(world);
}

void Template_template_w_prefab_tree(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  Prefab base {"
    LINE "    Velocity: {width * 2, height * 3}"
    LINE "    Prefab child {"
    LINE "      Velocity: {height * 3, width * 2}"
    LINE "    }"
    LINE "  }"
    LINE "  child : base {"
    LINE "    Position: {width, height}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e { Tree: {width: 1, height: 2} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    ecs_entity_t base = ecs_lookup(world, "e.base");
    test_assert(base != 0);

    ecs_entity_t base_child = ecs_lookup(world, "e.base.child");
    test_assert(base_child != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    test_assert(ecs_has_id(world, e, tree));
    const void *ptr = ecs_get_id(world, e, tree);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_assert(str != NULL);
    test_str(str, "{width: 1, height: 2}");
    ecs_os_free(str);

    test_assert(ecs_has_pair(world, child, EcsIsA, base));

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    {
        const Velocity *v = ecs_get(world, child, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2);
        test_int(v->y, 6);
    }

    {
        const Velocity *v = ecs_get(world, base, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2);
        test_int(v->y, 6);
    }

    {
        const Velocity *v = ecs_get(world, base_child, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 6);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Template_template_w_nested_template(void) {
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

    const char *expr =
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child {"
    LINE "    Position: {width, height}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "template Forest {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  tree_1 { Tree: {-width, -height} }"
    LINE "  tree_2 { Tree: {width + 1, height + 1} }"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t forest = ecs_lookup(world, "Forest");
    test_assert(forest != 0);

    test_assert(ecs_lookup(world, "tree_1") == 0);
    test_assert(ecs_lookup(world, "tree_2") == 0);
    test_assert(ecs_lookup(world, "Forest.tree_1.child") == 0);
    test_assert(ecs_lookup(world, "Forest.tree_2.child") == 0);

    {
        const EcsStruct *st = ecs_get(world, tree, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 2);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));
    }

    {
        const EcsStruct *st = ecs_get(world, forest, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 2);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));
    }

    test_assert(!ecs_is_stage(world));

    const char *expr_instance =
    LINE "f { Forest: {10, 20} }"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr_instance, &ir_desc, NULL) == 0);

    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(f != 0);
    ecs_entity_t f_tree_1 = ecs_lookup(world, "f.tree_1");
    test_assert(f_tree_1 != 0);
    ecs_entity_t f_tree_2 = ecs_lookup(world, "f.tree_2");
    test_assert(f_tree_2 != 0);
    ecs_entity_t f_tree_1_child = ecs_lookup(world, "f.tree_1.child");
    test_assert(f_tree_1_child != 0);
    ecs_entity_t f_tree_2_child = ecs_lookup(world, "f.tree_2.child");
    test_assert(f_tree_2_child != 0);

    {
        const void *ptr = ecs_get_id(world, f, forest);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, forest, ptr);
        test_str(str, "{width: 10, height: 20}");
        ecs_os_free(str);
    }
    {
        const void *ptr = ecs_get_id(world, f_tree_1, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{width: -10, height: -20}");
        ecs_os_free(str);
    }
    {
        const void *ptr = ecs_get_id(world, f_tree_2, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{width: 11, height: 21}");
        ecs_os_free(str);
    }

    {
        const Position *p = ecs_get(world, f_tree_1_child, Position);
        test_assert(p != NULL);
        test_int(p->x, -10);
        test_int(p->y, -20);
    }
    {
        const Position *p = ecs_get(world, f_tree_2_child, Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    }

    ecs_fini(world);
}

void Template_instantiate_prefab_w_template(void) {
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
    LINE "template Tree {"
    LINE "  prop width: f32 = 0"
    LINE "  prop height: f32 = 0"
    LINE "  child { Position: {width, height} }"
    LINE "}"
    LINE ""
    LINE "Prefab p { Tree: {width: 10, height: 20} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);
    test_assert(ecs_lookup(world, "p.child") == 0);
    test_assert(ecs_lookup(world, "child") == 0);

    const char *expr_instance =
    LINE "e : p {}"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr_instance, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    test_assert(ecs_lookup(world, "e.child") != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 2);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 1)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 1)->type, ecs_id(ecs_f32_t));

    {
        const void *ptr = ecs_get_id(world, p, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{width: 10, height: 20}");
        ecs_os_free(str);
    }

    test_assert(ecs_has_pair(world, e, EcsIsA, p));

    {
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Template_template_w_prefab_w_template(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "template Tree {"
    LINE "  prop count: f32 = 0"
    LINE "}"
    LINE ""
    LINE "template Forest {"
    LINE "  prop count: f32 = 0"
    LINE ""
    LINE "  Prefab TreePrefab {"
    LINE "    Tree: {count: count}"
    LINE "  }"
    LINE ""
    LINE "  child : TreePrefab {}"
    LINE "}"
    LINE "f { Forest: {10} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t forest = ecs_lookup(world, "Forest");
    test_assert(forest != 0);

    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(f != 0);
    ecs_entity_t child = ecs_lookup(world, "f.child");
    test_assert(child != 0);

    {
        const EcsStruct *st = ecs_get(world, tree, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "count");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }
    
    {
        const EcsStruct *st = ecs_get(world, forest, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "count");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }
    
    {
        const void *ptr = ecs_get_id(world, f, forest);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, forest, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }

    ecs_fini(world);
}

void Template_3_templates(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "template Tree {"
    LINE "  prop t: f32 = 10"
    LINE "}"
    LINE ""
    LINE "template Forest {"
    LINE "  prop f: f32 = 20"
    LINE "}"
    LINE ""
    LINE "template Park {"
    LINE "  prop p: f32 = 30"
    LINE "}"
    LINE ""
    LINE "Tree a()"
    LINE "Forest b()"
    LINE "Park c()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t forest = ecs_lookup(world, "Forest");
    test_assert(forest != 0);
    ecs_entity_t park = ecs_lookup(world, "Park");
    test_assert(park != 0);
    
    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(b != 0);
    ecs_entity_t c = ecs_lookup(world, "c");
    test_assert(c != 0);

    {
        const EcsStruct *st = ecs_get(world, tree, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "t");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }  
    {
        const EcsStruct *st = ecs_get(world, forest, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "f");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }
    {
        const EcsStruct *st = ecs_get(world, park, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "p");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }
    
    {
        const void *ptr = ecs_get_id(world, a, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{t: 10}");
        ecs_os_free(str);
    }
    {
        const void *ptr = ecs_get_id(world, b, forest);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, forest, ptr);
        test_str(str, "{f: 20}");
        ecs_os_free(str);
    }
    {
        const void *ptr = ecs_get_id(world, c, park);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, park, ptr);
        test_str(str, "{p: 30}");
        ecs_os_free(str);
    }

    ecs_fini(world);
}

void Template_template_nested_w_default_var(void) {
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
    LINE "template Tree {"
    LINE "  prop count: f32 = 0"
    LINE "  trunk { Position: {count, count * 2} }"
    LINE "}"
    LINE ""
    LINE "template Forest {"
    LINE "  prop count: f32 = 0"
    LINE "  child { Tree: {count:$} }"
    LINE "}"
    LINE "f { Forest: {10} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t forest = ecs_lookup(world, "Forest");
    test_assert(forest != 0);

    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(f != 0);
    ecs_entity_t child = ecs_lookup(world, "f.child");
    test_assert(child != 0);
    ecs_entity_t trunk = ecs_lookup(world, "f.child.trunk");
    test_assert(trunk != 0);

    {
        const EcsStruct *st = ecs_get(world, tree, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "count");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }
    
    {
        const EcsStruct *st = ecs_get(world, forest, EcsStruct);
        test_assert(st != NULL);
        test_int(st->members.count, 1);
        test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "count");
        test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    }

    {
        const void *ptr = ecs_get_id(world, f, forest);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, forest, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }
    {
        const void *ptr = ecs_get_id(world, child, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }

    {
        const Position *p = ecs_get(world, trunk, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Template_template_w_anonymous(void) {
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
    LINE "template Tree {"
    LINE "  prop count: i32 = 0"
    LINE "  _ { Position: {count, count * 2} }"
    LINE "  _ { Position: {count, count * 2} }"
    LINE "}"
    LINE ""
    LINE "t { Tree: {10} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);

    {
        ecs_query_t *f = ecs_query(world, {
            .terms = {
                { .id = ecs_childof(t) },
                { .id = ecs_id(Position) },
            }
        });

        ecs_iter_t it = ecs_query_iter(world, f);
        test_int(2, ecs_iter_count(&it));
        ecs_query_fini(f);
    }

    ecs_fini(world);
}

void Template_template_w_anonymous_parse_again(void) {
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
    LINE "@tree ChildOf"
    LINE "template Tree {"
    LINE "  prop count: i32 = 0"
    LINE "  _ { Position: {count, count * 2} }"
    LINE "  _ { Position: {count, count * 2} }"
    LINE "}"
    LINE ""
    LINE "t { Tree: {10} }";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    {
        ecs_entity_t tree = ecs_lookup(world, "Tree");
        test_assert(tree != 0);
        ecs_entity_t t = ecs_lookup(world, "t");
        test_assert(t != 0);

        {
            ecs_query_t *f = ecs_query(world, {
                .terms = {
                    { .id = ecs_childof(t) },
                    { .id = ecs_id(Position) },
                }
            });

            ecs_iter_t it = ecs_query_iter(world, f);
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_assert(ecs_get_name(world, it.entities[0]) == NULL);
            Position *p = ecs_field(&it, Position, 1);
            test_int(p[0].x, 10); test_int(p[0].y, 20);
            test_int(p[1].x, 10); test_int(p[1].y, 20);
            test_bool(false, ecs_query_next(&it));
            ecs_query_fini(f);
        }
    }

    const char *expr_again =
    LINE "t { Tree: {10} }";
    test_assert(ecs_script_run_w_desc(world, NULL, expr_again, &ir_desc, NULL) == 0);

    {
        ecs_entity_t tree = ecs_lookup(world, "Tree");
        test_assert(tree != 0);
        ecs_entity_t t = ecs_lookup(world, "t");
        test_assert(t != 0);

        {
            ecs_query_t *f = ecs_query(world, {
                .terms = {
                    { .id = ecs_childof(t) },
                    { .id = ecs_id(Position) },
                }
            });

            ecs_iter_t it = ecs_query_iter(world, f);
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_assert(ecs_get_name(world, it.entities[0]) == NULL);
            Position *p = ecs_field(&it, Position, 1);
            test_int(p[0].x, 10); test_int(p[0].y, 20);
            test_int(p[1].x, 10); test_int(p[1].y, 20);
            test_bool(false, ecs_query_next(&it));
            ecs_query_fini(f);
        }
    }

    ecs_fini(world);
}

void Template_template_w_composite_prop(void) {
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
    LINE "template Tree {"
    LINE "  prop pos: Position = {10, 20}"
    LINE "  child { Position: pos }"
    LINE "}"
    LINE "t { Tree: {pos: {20, 30}} }"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);
    ecs_entity_t t_child = ecs_lookup(world, "t.child");
    test_assert(t_child != 0);

    {
        const void *ptr = ecs_get_id(world, t, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{pos: {x: 20, y: 30}}");
        ecs_os_free(str);
    }

    {
        const Position *p = ecs_get(world, t_child, Position);
        test_assert(p != NULL);
        test_int(p->x, 20);
        test_int(p->y, 30);
    }

    ecs_fini(world);
}

void Template_template_with_with(void) {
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
    HEAD "Foo {}"
    LINE "template Tree {"
    LINE "  prop count: i32 = 0"
    LINE "  with Foo {"
    LINE "    child { Position: {count, count * 2} }"
    LINE "  }"
    LINE "}"
    LINE "t { Tree: {count: 10} }"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);
    ecs_entity_t t_child = ecs_lookup(world, "t.child");
    test_assert(t_child != 0);

    {
        const void *ptr = ecs_get_id(world, t, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }

    {
        const Position *p = ecs_get(world, t_child, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Template_module_w_template(void) {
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
    LINE "template Tree {\n"
    LINE "  prop count: i32 = 0\n"
    LINE "  child { Position: {count, count * 2} }\n"
    LINE "}\n"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const char *expr_inst =
    LINE "t { hello.world.Tree: {10} }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr_inst, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "hello.world.Tree");
    test_assert(tree != 0);
    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);
    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);

    {
        const void *ptr = ecs_get_id(world, t, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }

    test_assert(ecs_has(world, child, Position));

    {
        const Position *ptr = ecs_get(world, child, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Template_module_w_nested_template(void) {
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
    LINE "module hello.world"
    LINE "template Tree {"
    LINE "  prop count: i32 = 0"
    LINE "  child { Position: {count, count * 2} }"
    LINE "}"
    LINE "template Forest {"
    LINE "  prop count: i32 = 0"
    LINE "  t { Tree: {count:$} }"
    LINE "}"
    LINE "";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    const char *expr_inst =
    LINE "f { hello.world.Forest: {10} }\n";
    test_assert(ecs_script_run_w_desc(world, NULL, expr_inst, &ir_desc, NULL) == 0);

    ecs_entity_t forest = ecs_lookup(world, "hello.world.Forest");
    test_assert(forest != 0);
    ecs_entity_t tree = ecs_lookup(world, "hello.world.Tree");
    test_assert(tree != 0);
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(f != 0);
    ecs_entity_t t = ecs_lookup(world, "f.t");
    test_assert(t != 0);
    ecs_entity_t child = ecs_lookup(world, "f.t.child");
    test_assert(child != 0);

    {
        const void *ptr = ecs_get_id(world, f, forest);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, forest, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }
    {
        const void *ptr = ecs_get_id(world, t, tree);
        test_assert(ptr != NULL);
        char *str = ecs_ptr_to_expr(world, tree, ptr);
        test_str(str, "{count: 10}");
        ecs_os_free(str);
    }

    test_assert(ecs_has(world, child, Position));

    {
        const Position *ptr = ecs_get(world, child, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void Template_template_w_pair_w_this_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  (Rel, this)\n"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, ent, Rel, ent));

    ecs_fini(world);
}

void Template_template_w_pair_w_prop_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  prop x: entity = flecs\n"
    LINE "  (Rel, $x)\n"
    LINE "}\n"
    LINE "ent { Foo: {flecs.core} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, ent, Rel, EcsFlecsCore));

    ecs_fini(world);
}

void Template_template_w_pair_w_const_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  const x: entity = flecs\n"
    LINE "  (Rel, $x)\n"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, ent, Rel, EcsFlecs));

    ecs_fini(world);
}

void Template_template_w_pair_scope_w_this_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsPairIsTag);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  (Rel, this) {\n"
    LINE "    child {}"
    LINE "  }"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");
    ecs_entity_t child = ecs_lookup(world, "ent.child");

    test_assert(foo != 0);
    test_assert(ent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, child, Rel, ent));

    ecs_fini(world);
}

void Template_template_w_pair_scope_w_prop_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  prop x: entity = flecs\n"
    LINE "  (Rel, $x) {\n"
    LINE "    child {}"
    LINE "  }"
    LINE "}\n"
    LINE "ent { Foo: {flecs.core} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");
    ecs_entity_t child = ecs_lookup(world, "ent.child");

    test_assert(foo != 0);
    test_assert(ent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, child, Rel, EcsFlecsCore));

    ecs_fini(world);
}

void Template_template_w_pair_scope_w_const_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  prop x: entity = flecs\n"
    LINE "  (Rel, $x) {\n"
    LINE "    child {}"
    LINE "  }"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");
    ecs_entity_t child = ecs_lookup(world, "ent.child");

    test_assert(foo != 0);
    test_assert(ent != 0);
    test_assert(child != 0);

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, child, Rel, EcsFlecs));

    ecs_fini(world);
}

void Template_template_w_this_var_assigned_to_entity_field(void) {
    ecs_world_t *world = ecs_init();

    typedef struct Ref {
        ecs_entity_t e;
    } Ref;

    ECS_COMPONENT(world, Ref);

    ecs_struct(world, {
        .entity = ecs_id(Ref),
        .members = {{ .name = "e", .type = ecs_id(ecs_entity_t) }}
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  Ref: {this}"
    LINE "}"
    LINE "Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));

    const Ref *r = ecs_get(world, ent, Ref);
    test_assert(r != NULL);
    test_assert(r->e == ent);

    ecs_fini(world);
}

void Template_template_w_this_var_in_component_expr(void) {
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
    HEAD "template Foo {"
    LINE "  Velocity: {this[Position].x + 1, this[Position].y + 2}"
    LINE "}"
    LINE "ent {"
    LINE "  Position: {10, 20}"
    LINE "  Foo: {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));

    const Velocity *v = ecs_get(world, ent, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 11);
    test_int(v->y, 22);

    ecs_fini(world);
}

void Template_template_w_const_w_this_kw_in_component_expr(void) {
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
    HEAD "template Foo {"
    LINE "  Position: {10, 20}"
    LINE "  const px = this[Position].x"
    LINE "  Velocity: {px, 0}"
    LINE "}"
    LINE "ent {"
    LINE "  Foo: {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));

    const Velocity *v = ecs_get(world, ent, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 10);
    test_int(v->y, 0);

    ecs_fini(world);
}

void Template_template_w_pair_w_unresolved_var_first(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tgt);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  ($x, Tgt)\n"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_w_pair_w_unresolved_var_second(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  (Rel, $x)\n"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_w_pair_scope_w_unresolved_var_first(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  (Rel, $x) {\n"
    LINE "    child {}"
    LINE "  }"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_w_pair_scope_w_unresolved_var_second(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tgt);

    const char *expr =
    LINE "template Foo {\n"
    LINE "  ($x, Tgt) {\n"
    LINE "    child {}"
    LINE "  }"
    LINE "}\n"
    LINE "ent { Foo: {} }\n"
    LINE "\n";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_prop_without_using_meta(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "template Tree {"
    LINE "  prop height: f32 = 0"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 1);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));

    ecs_fini(world);
}

void Template_hoist_var(void) {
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
    HEAD "using flecs.meta"
    LINE "const v = 10"
    LINE "template Tree {"
    LINE "  prop height: f32 = 0"
    LINE "  Position: {v, height}"
    LINE "}"
    LINE "Tree foo(height: 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoist_non_folded_var(void) {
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
    HEAD "fn value() -> i32 { 10 }"
    LINE "const v = value()"
    LINE "template Tree {"
    LINE "  prop height: f32 = 0"
    LINE "  Position: {v, height}"
    LINE "}"
    LINE "Tree foo(height: 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoist_component_var(void) {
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
    HEAD "source { Position: {10, 20} }"
    LINE "const v = source[Position].x"
    LINE "template Tree {"
    LINE "  prop height: f32 = 0"
    LINE "  Position: {v, height}"
    LINE "}"
    LINE "Tree foo(height: 30)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Template_hoist_vars_nested(void) {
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
    HEAD "const x = 10"
    LINE "parent {"
    LINE "  const y = 20"
    LINE "  template Tree {"
    LINE "    Position: {x, y}"
    LINE "  }"
    LINE "}"
    LINE "parent.Tree foo()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "parent.Tree");
    test_assert(tree != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoist_vars_nested_w_masked(void) {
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
    HEAD "const x = 10"
    LINE "parent {"
    HEAD "  const x = 30"
    LINE "  const y = 20"
    LINE "  template Tree {"
    LINE "    Position: {x, y}"
    LINE "  }"
    LINE "}"
    LINE "parent.Tree foo()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "parent.Tree");
    test_assert(tree != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_anonymous_template_instance(void) {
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
    HEAD "template Tree {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE "Tree() {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_iter_t it = ecs_each_id(world, tree);
    test_bool(true, ecs_each_next(&it));
    test_int(1, it.count);
    ecs_entity_t foo = it.entities[0];
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_anonymous_template_instance_no_scope(void) {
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
    HEAD "template Tree {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE "Tree()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_iter_t it = ecs_each_id(world, tree);
    test_bool(true, ecs_each_next(&it));
    test_int(1, it.count);
    ecs_entity_t foo = it.entities[0];
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_anonymous_template_instance_w_prop(void) {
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
    HEAD "template Tree {"
    LINE "  prop height: f32 = 10"
    LINE "  Position: {height, height * 2}"
    LINE "}"
    LINE "Tree() {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_iter_t it = ecs_each_id(world, tree);
    test_bool(true, ecs_each_next(&it));
    test_int(1, it.count);
    ecs_entity_t foo = it.entities[0];
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_anonymous_template_instance_w_prop_no_scope(void) {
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
    HEAD "template Tree {"
    LINE "  prop height: f32 = 10"
    LINE "  Position: {height, height * 2}"
    LINE "}"
    LINE "Tree()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    ecs_iter_t it = ecs_each_id(world, tree);
    test_bool(true, ecs_each_next(&it));
    test_int(1, it.count);
    ecs_entity_t foo = it.entities[0];
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_with_after_template(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "template Foo {}"
    LINE "with Bar {"
    LINE "  withBar {}"
    LINE "}"
    LINE "withoutBar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t withBar = ecs_lookup(world, "withBar");
    test_assert(withBar != 0);
    ecs_entity_t withoutBar = ecs_lookup(world, "withoutBar");
    test_assert(withoutBar != 0);

    test_assert(ecs_has(world, withBar, Bar));
    test_assert(!ecs_has(world, withoutBar, Bar));

    ecs_fini(world);
}

void Template_with_in_scope_after_template(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "template Foo {}"
    LINE "parent {"
    LINE "  with Bar {"
    LINE "    withBar {}"
    LINE "  }"
    LINE "  withoutBar {}"
    LINE "}"
    LINE "defWithoutBar {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t withBar = ecs_lookup(world, "parent.withBar");
    test_assert(withBar != 0);
    ecs_entity_t withoutBar = ecs_lookup(world, "parent.withoutBar");
    test_assert(withoutBar != 0);
    ecs_entity_t defWithoutBar = ecs_lookup(world, "defWithoutBar");
    test_assert(defWithoutBar != 0);

    test_assert(ecs_has(world, withBar, Bar));
    test_assert(!ecs_has(world, withoutBar, Bar));
    test_assert(!ecs_has(world, defWithoutBar, Bar));

    ecs_fini(world);
}

void Template_prefab_w_template(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "Tag {}"
    LINE ""
    LINE "template Foo {"
    LINE "  Tag"
    LINE "}"
    LINE ""
    LINE "prefab Base {"
    LINE "  Foo: {}"
    LINE "}"
    LINE ""
    LINE "e : Base {}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t base = ecs_lookup(world, "Base");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t tag = ecs_lookup(world, "Tag");

    test_assert(e != 0);
    test_assert(base != 0);
    test_assert(foo != 0);
    test_assert(tag != 0);

    test_assert(ecs_has_id(world, e, tag));
    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has_pair(world, e, EcsIsA, base));

    ecs_fini(world);
}

void Template_template_in_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    LINE "parent {"
    LINE "  template Foo {"
    LINE "  }"
    LINE "}"
    LINE "parent.Foo ent";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") == 0);
    ecs_entity_t foo = ecs_lookup(world, "parent.Foo");
    test_assert(foo != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));

    ecs_fini(world);
}

void Template_nested_templates_in_prefab(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    HEAD "@tree ChildOf"
    LINE "template Frame {"
    LINE "  wall {}"
    LINE "}"
    LINE ""
    LINE "template Room { }"
    LINE ""
    LINE "@tree ChildOf"
    LINE "template House {"
    LINE "  building {"
    LINE "    walls { Frame: {} }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "@tree ChildOf"
    LINE "prefab HousePrefab {"
    LINE "  House: {}"
    LINE "  room {"
    LINE "    Room: {}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e : HousePrefab {}"
    ;

    // ecs_log_set_level(0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t frame = ecs_lookup(world, "Frame");
    test_assert(frame != 0);

    ecs_entity_t room = ecs_lookup(world, "Room");
    test_assert(room != 0);

    ecs_entity_t house = ecs_lookup(world, "House");
    test_assert(house != 0);

    ecs_entity_t house_prefab = ecs_lookup(world, "HousePrefab");
    test_assert(house_prefab != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t e_room = ecs_lookup(world, "e.room");
    test_assert(e_room != 0);

    ecs_entity_t e_building = ecs_lookup(world, "e.building");
    test_assert(e_building != 0);

    ecs_entity_t e_building_walls = ecs_lookup(world, "e.building.walls");
    test_assert(e_building_walls != 0);

    ecs_entity_t e_building_walls_wall = ecs_lookup(world, "e.building.walls.wall");
    test_assert(e_building_walls_wall != 0);

    ecs_fini(world);
}

void Template_entity_w_2_template_instances(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    HEAD "template Foo {"
    LINE "  child_a {}"
    LINE "}"
    LINE ""
    LINE "template Bar {"
    LINE "  child_b {}"
    LINE "}"
    LINE ""
    LINE "e {"
    LINE "  Foo: {}"
    LINE "  Bar: {}"
    LINE "}"
    ;

    // ecs_log_set_level(0);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child_a = ecs_lookup(world, "e.child_a");
    test_assert(child_a != 0);

    ecs_entity_t child_b = ecs_lookup(world, "e.child_b");
    test_assert(child_b != 0);

    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has_id(world, e, bar));

    ecs_fini(world);
}

void Template_template_w_prefab_and_instance(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Foo {"
    LINE "  prefab Base"
    LINE ""
    LINE "  child {"
    LINE "    grand_child : Base {}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e { Foo: {} }"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));

    ecs_entity_t e_child = ecs_lookup(world, "e.child");
    test_assert(e_child != 0);

    ecs_entity_t grand_child = ecs_lookup(world, "e.child.grand_child");
    test_assert(grand_child != 0);

    ecs_entity_t base = ecs_lookup(world, "e.Base");
    test_assert(base != 0);

    test_assert(ecs_has_pair(world, grand_child, EcsIsA, base));

    ecs_fini(world);
}

void Template_template_w_child_w_var(void) {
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
    HEAD "template Foo {"
    LINE "  const pos: Position = {10, 20}"
    LINE "  child {"
    LINE "    Position: pos"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e { Foo: {} }"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_template_w_child_w_prop(void) {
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
    HEAD "template Foo {"
    LINE "  prop pos: Position = {0, 0}"
    LINE "  child {"
    LINE "    Position: pos"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "e { Foo: {{10, 20}} }"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_fold_const(void) {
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
    HEAD "template Foo {"
    LINE "  prop size: i32 = 10"
    LINE "  const size_h = size / 2"
    LINE "  const size_h_2 = size_h + 2"
    LINE "  Position: {size_h, size_h_2}"
    LINE "}"
    LINE ""
    LINE "Foo e1(6)"
    LINE "Foo e2(10)"
    LINE "Foo e3(16)"
    ;

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e1 = ecs_lookup(world, "e1");
    ecs_entity_t e2 = ecs_lookup(world, "e2");
    ecs_entity_t e3 = ecs_lookup(world, "e3");
    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(ecs_has_id(world, e1, foo));
    test_assert(ecs_has_id(world, e2, foo));
    test_assert(ecs_has_id(world, e3, foo));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 3);
        test_int(p->y, 5);
    }

    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 5);
        test_int(p->y, 7);
    }

    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 8);
        test_int(p->y, 10);
    }

    ecs_fini(world);
}

void Template_bulk_create_template(void) {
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
    HEAD "template Position {"
    LINE "  prop x: f32 = 0"
    LINE "  prop y: f32 = 0"
    LINE "  Velocity: {x + 5, y + 5}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    Position p[] = {
        {10, 20},
        {30, 40}
    };

    void *data[] = {p};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t) {
        .count = 2,
        .ids = {ecs_id(Position)},
        .data = data
    });

    test_assert(entities[0] != 0);
    test_assert(entities[1] != 0);

    {
        const Velocity *v = ecs_get(world, entities[0], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 15);
        test_int(v->y, 25);
    }

    {
        const Velocity *v = ecs_get(world, entities[1], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 35);
        test_int(v->y, 45);
    }

    ecs_fini(world);
}

void Template_template_w_expr_w_self_ref(void) {
    ecs_world_t *world = ecs_init();

    typedef struct Ref {
        ecs_entity_t e;
    } Ref;

    ECS_COMPONENT(world, Ref);

    ecs_struct(world, {
        .entity = ecs_id(Ref),
        .members = {{ .name = "e", .type = ecs_id(ecs_entity_t) }}
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  a {}"
    LINE "  b { Ref: {a} }"
    LINE "}"
    LINE "Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Foo");
    test_assert(tree != 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    ecs_entity_t a = ecs_lookup(world, "ent.a");
    test_assert(a != 0);

    ecs_entity_t b = ecs_lookup(world, "ent.b");
    test_assert(b != 0);

    {
        const Ref *r = ecs_get(world, b, Ref);
        test_assert(r != NULL);
        test_assert(r->e == a);
    }

    ecs_fini(world);
}

void Template_entity_w_assign_with_nested_template(void) {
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

    const char *expr =
    HEAD "template Foo {"
    LINE "}"
    LINE "template Bar {"
    LINE "  Foo child()"
    LINE "}"
    LINE "with Bar() {"
    LINE "  e { Position: {10, 20} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    test_assert(!ecs_has_id(world, e, foo));
    test_assert(ecs_has_id(world, e, bar));
    test_assert(ecs_has(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_assert(ecs_has_id(world, child, foo));
    test_assert(!ecs_has_id(world, child, bar));
    test_assert(!ecs_has(world, child, Position));

    ecs_fini(world);
}

void Template_template_w_for(void) {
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

    const char *expr =
    HEAD "template Foo {"
    LINE "  for i in 0..2 {"
    LINE"     const t = i"
    LINE "    \"child_$i\" { Position: {t, t + 2} }"
    LINE "  }"
    LINE "}"
    LINE "Foo e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child_0 = ecs_lookup(world, "e.child_0");
    test_assert(child_0 != 0);
    ecs_entity_t child_1 = ecs_lookup(world, "e.child_1");
    test_assert(child_1 != 0);

    test_assert(ecs_has_id(world, e, foo));
    test_assert(!ecs_has(world, e, Position));

    test_assert(ecs_has(world, child_0, Position));
    test_assert(ecs_has(world, child_1, Position));

    {
        const Position *p = ecs_get(world, child_0, Position);
        test_assert(p != NULL);
        test_int(p->x, 0);
        test_int(p->y, 2);
    }

    {
        const Position *p = ecs_get(world, child_1, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 3);
    }

    ecs_fini(world);
}

void Template_template_w_component_w_undefined_identifier(void) {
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

    const char *expr =
    HEAD "template Foo {"
    LINE "  Position: P"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_w_child_component_w_undefined_identifier(void) {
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

    const char *expr =
    HEAD "template Foo {"
    LINE "  foo {"
    LINE "    Position: P"
    LINE "  }"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_w_anonymous_child_component_w_undefined_identifier(void) {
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

    const char *expr =
    HEAD "template Foo {"
    LINE "  _ {"
    LINE "    Position: P"
    LINE "  }"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

static int on_foo_invoked = 0;

static void on_foo(ecs_iter_t *it) {
    on_foo_invoked ++;
}

void Template_clear_script_w_template_w_on_remove_observer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = on_foo
    });

    const char *expr =
    HEAD "e { Position: {10, 20} }"
    LINE ""
    LINE "parent {"
    LINE "  template Bar { }"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = expr
    });

    test_assert(s != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);
    ecs_entity_t bar = ecs_lookup(world, "parent.Bar");
    test_assert(bar != 0);
    test_assert(ecs_has(world, e, Position));

    test_int(on_foo_invoked, 0);

    ecs_script_clear(world, s, 0);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, bar));

    test_int(on_foo_invoked, 1);

    ecs_fini(world);
}

void Template_clear_script_w_template_w_on_remove_observer_added_after(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = on_foo
    });

    const char *expr =
    HEAD "e { }"
    LINE ""
    LINE "parent {"
    LINE "  template Bar { }"
    LINE "}";

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .code = expr
    });

    test_assert(s != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);
    ecs_entity_t bar = ecs_lookup(world, "parent.Bar");
    test_assert(bar != 0);

    ecs_add(world, e, Position);

    test_int(on_foo_invoked, 0);

    ecs_script_clear(world, s, 0);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, bar));

    test_int(on_foo_invoked, 1);

    ecs_fini(world);
}

static void Template_delete_instance(ecs_iter_t *it) {
    ecs_entity_t *instance = it->ctx;
    if (*instance) {
        ecs_delete(it->stage, *instance);
        *instance = 0;
    }
}

void Template_delete_instance_in_observer_while_updating(void) {
    test_quarantine("24 Dec 2026");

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
        HEAD "template T {"
        LINE "  prop x: f32 = 0"
        LINE "  for i in 0..10 { \"c{i}\" { Position: {x, i} } }"
        LINE "}"
        LINE "T e()";
    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t ctx = e;
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Template_delete_instance,
        .ctx = &ctx
    });

    ecs_set_id(world, e, t, sizeof(float), &(float){ 10 });

    test_assert(!ecs_is_alive(world, e));
    test_int(ecs_count(world, Position), 0);

    ecs_fini(world);
}

void Template_prop_after_const(void) {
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
    LINE "template Tree {"
    LINE "  const x: i32 = 10"
    LINE "  prop y: f32 = 20"
    LINE "  Position: {x, y}"
    LINE "}"
    LINE "Tree e(30)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_const_from_prop(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    LINE "template Tree {"
    LINE "  prop x = 10"
    LINE "  const y = x"
    LINE "  i32: {y}"
    LINE "}"
    LINE "Tree e(30)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const int32_t *ptr = ecs_get(world, e, ecs_i32_t);
    test_assert(ptr != NULL);
    test_int(*ptr, 30);

    ecs_fini(world);
}

void Template_redefine_nested_template_w_prefab(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    HEAD "template Foo {"
    LINE "  foo_child {}"
    LINE "}"
    LINE ""
    LINE "template Bar {"
    LINE "  prefab Base {"
    LINE "    Foo: {}"
    LINE "  }"
    LINE ""
    LINE "  (IsA, Base)"
    LINE "}"
    LINE ""
    LINE "e { Bar: { } }"
    LINE "e { Bar: { } }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t base = ecs_lookup(world, "e.Base");
    test_assert(base != 0);

    ecs_entity_t foo_child = ecs_lookup(world, "e.foo_child");
    test_assert(foo_child != 0);

    test_assert(ecs_has_id(world, e, bar));
    test_assert(ecs_has_pair(world, e, EcsIsA, base));
    test_assert(ecs_has_id(world, e, foo));

    ecs_fini(world);
}

void Template_redefine_nested_template_w_prefab_2(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    HEAD "template Foo {"
    LINE "}"
    LINE ""
    LINE "template Bar {"
    LINE "  prefab Base {"
    LINE "    Foo: {}"
    LINE "  }"
    LINE ""
    LINE "  child : Base {}"
    LINE "}"
    LINE ""
    LINE "e { Bar: { } }"
    LINE "e { Bar: { } }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t base = ecs_lookup(world, "e.Base");
    test_assert(base != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    test_assert(ecs_has_id(world, e, bar));
    test_assert(ecs_has_pair(world, child, EcsIsA, base));
    test_assert(ecs_has_id(world, child, foo));

    ecs_fini(world);
}

void Template_redefine_nested_template_w_prefab_3(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    const char *expr =
    HEAD "template Foo {"
    LINE "  foo_child {}"
    LINE "}"
    LINE ""
    LINE "template Bar {"
    LINE "  prefab Base {"
    LINE "    Foo: {}"
    LINE "  }"
    LINE ""
    LINE "  child : Base {}"
    LINE "}"
    LINE ""
    LINE "e { Bar: { } }"
    LINE "e { Bar: { } }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t base = ecs_lookup(world, "e.Base");
    test_assert(base != 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    ecs_entity_t foo_child = ecs_lookup(world, "e.child.foo_child");
    test_assert(foo_child != 0);

    test_assert(ecs_has_id(world, e, bar));
    test_assert(ecs_has_pair(world, child, EcsIsA, base));
    test_assert(ecs_has_id(world, child, foo));

    ecs_fini(world);
}

void Template_template_w_script_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Foo {"
    LINE "  prop x: f32 = 0"
    LINE "  prop y: f32 = 0"
    LINE "  Position: {x, y}"
    LINE "}"
    LINE "Foo e(10, 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ECS_COMPONENT(world, Position);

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

void Template_template_w_script_pair_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "Tgt {}"
    LINE "template Foo {"
    LINE "  prop x: f32 = 0"
    LINE "  prop y: f32 = 0"
    LINE "  (Position, Tgt): {x, y}"
    LINE "}"
    LINE "Foo e(10, 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, foo));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));

    const Position *p = ecs_get_pair(world, e, Position, Tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_template_w_prop_and_pair(void) {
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

    const char *expr =
    HEAD "Tag {}"
    LINE ""
    LINE "template Foo {"
    LINE "  prop v = 10"
    LINE "  (Position, Tag): {v, v}"
    LINE "}"
    LINE ""
    LINE "Foo e(10)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Template_template_w_name_annotation(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "@name Some entity"
    LINE "template Bar {"
    LINE "  Foo"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "Bar f {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t Bar = ecs_lookup(world, "Bar");
    test_assert(Bar != 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has(world, e, Foo));
        test_assert(ecs_has_id(world, e, Bar));
        test_str(ecs_doc_get_name(world, e), "Some entity");
    }

    {
        ecs_entity_t e = ecs_lookup(world, "f");
        test_assert(e != 0);
        test_assert(ecs_has(world, e, Foo));
        test_assert(ecs_has_id(world, e, Bar));
        test_str(ecs_doc_get_name(world, e), "Some entity");
    }

    ecs_fini(world);
}

void Template_template_w_name_annotation_update_script(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "@name Some entity"
    LINE "template Bar {"
    LINE "  Foo"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code = expr
    });

    test_assert(script != 0);

    {
        ecs_entity_t Bar = ecs_lookup(world, "Bar");
        test_assert(Bar != 0);

        {
            ecs_entity_t e = ecs_lookup(world, "e");
            test_assert(e != 0);
            test_assert(ecs_has(world, e, Foo));
            test_assert(ecs_has_id(world, e, Bar));
            test_str(ecs_doc_get_name(world, e), "Some entity");
        }
    }

    const char *expr_2 =
    HEAD "@name Some other entity"
    LINE "template Bar {"
    LINE "  Foo"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "";

    ecs_script_update(world, script, 0, expr_2);
    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_str(s->error, NULL);

    {
        ecs_entity_t Bar = ecs_lookup(world, "Bar");
        test_assert(Bar != 0);

        {
            ecs_entity_t e = ecs_lookup(world, "e");
            test_assert(e != 0);
            test_assert(ecs_has(world, e, Foo));
            test_assert(ecs_has_id(world, e, Bar));
            test_str(ecs_doc_get_name(world, e), "Some other entity");
        }
    }

    ecs_fini(world);
}

void Template_template_w_tree_parent(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "@tree Parent"
    LINE "template Bar {"
    LINE "  child {"
    LINE "    Foo"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "Bar f {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t Bar = ecs_lookup(world, "Bar");
    test_assert(Bar != 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Bar));

        ecs_entity_t child = ecs_lookup_child(world, e, "child");
        test_assert(child != 0);
        test_assert(ecs_has(world, child, Foo));

        {
            const EcsParent *p = ecs_get(world, child, EcsParent);
            test_assert(p != NULL);
            test_uint(p->value, e);
        }
    }

    {
        ecs_entity_t e = ecs_lookup(world, "f");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Bar));

        ecs_entity_t child = ecs_lookup_child(world, e, "child");
        test_assert(child != 0);
        test_assert(ecs_has(world, child, Foo));

        {
            const EcsParent *p = ecs_get(world, child, EcsParent);
            test_assert(p != NULL);
            test_uint(p->value, e);
        }
    }

    ecs_fini(world);
}

void Template_template_w_tree_parent_change_value(void) {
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
    HEAD "@tree Parent"
    LINE "template Bar {"
    LINE "  prop v: i32 = 0"
    LINE "  child {"
    LINE "    Position: {v, v * 2}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Bar e(10)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t Bar = ecs_lookup(world, "Bar");
    test_assert(Bar != 0);

    {
        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Bar));

        ecs_entity_t child = ecs_lookup_child(world, e, "child");
        test_assert(child != 0);
        test_assert(ecs_has(world, child, Position));
        
        {
            const Position *p = ecs_get(world, child, Position);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }

        {
            const EcsParent *p = ecs_get(world, child, EcsParent);
            test_assert(p != NULL);
            test_uint(p->value, e);
        }

        {
            int32_t value = 20;
            ecs_set_id(world, e, Bar, sizeof(int32_t), &value);
        }
    }

    {
        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Bar));

        ecs_entity_t child = ecs_lookup_child(world, e, "child");
        test_assert(child != 0);
        test_assert(ecs_has(world, child, Position));
        
        {
            const Position *p = ecs_get(world, child, Position);
            test_assert(p != NULL);
            test_int(p->x, 20);
            test_int(p->y, 40);
        }

        {
            const EcsParent *p = ecs_get(world, child, EcsParent);
            test_assert(p != NULL);
            test_uint(p->value, e);
        }
    }

    ecs_fini(world);
}

void Template_template_default_tree_parent(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "template Bar {"
    LINE "  child {"
    LINE "    grandchild {"
    LINE "      Foo"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup_child(world, e, "child");
    test_assert(child != 0);
    {
        const EcsParent *p = ecs_get(world, child, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    test_assert(ecs_has(world, grandchild, Foo));
    {
        const EcsParent *p = ecs_get(world, grandchild, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, child);
    }

    ecs_fini(world);
}

void Template_template_w_tree_childof(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "@tree ChildOf"
    LINE "template Bar {"
    LINE "  child {"
    LINE "    grandchild {"
    LINE "      Foo"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup_child(world, e, "child");
    test_assert(child != 0);
    test_assert(ecs_has_pair(world, child, EcsChildOf, e));
    test_assert(!ecs_has(world, child, EcsParent));

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    test_assert(ecs_has(world, grandchild, Foo));
    test_assert(ecs_has_pair(world, grandchild, EcsChildOf, child));
    test_assert(!ecs_has(world, grandchild, EcsParent));

    ecs_fini(world);
}

void Template_template_default_tree_parent_nested_childof(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    const char *expr =
    HEAD "template Bar {"
    LINE "  @tree ChildOf"
    LINE "  child {"
    LINE "    grandchild {"
    LINE "      Foo"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Bar e {}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_entity_t child = ecs_lookup_child(world, e, "child");
    test_assert(child != 0);
    {
        const EcsParent *p = ecs_get(world, child, EcsParent);
        test_assert(p != NULL);
        test_uint(p->value, e);
    }

    ecs_entity_t grandchild = ecs_lookup_child(world, child, "grandchild");
    test_assert(grandchild != 0);
    test_assert(ecs_has(world, grandchild, Foo));
    test_assert(ecs_has_pair(world, grandchild, EcsChildOf, child));
    test_assert(!ecs_has(world, grandchild, EcsParent));

    ecs_fini(world);
}

void Template_template_w_nested_template_w_with(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Frame {"
    LINE "}"
    LINE ""
    LINE "template CityBlock {"
    LINE "  Frame frame() { }"
    LINE "}"
    LINE ""
    LINE "template Cross {"
    LINE "  with CityBlock() {"
    LINE "    CityBlock block() { }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Cross city()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t Cross = ecs_lookup(world, "Cross");
    test_assert(Cross != 0);

    ecs_entity_t city = ecs_lookup(world, "city");
    test_assert(city != 0);

    ecs_entity_t block = ecs_lookup_child(world, city, "block");
    test_assert(block != 0);

    ecs_entity_t frame = ecs_lookup_child(world, block, "frame");
    test_assert(frame != 0);

    ecs_fini(world);
}

void Template_template_w_nested_template_w_with_kind_value(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Frame {"
    LINE "}"
    LINE ""
    LINE "template CityBlock {"
    LINE "  prop value: i32 = 0"
    LINE "  Frame frame() { }"
    LINE "}"
    LINE ""
    LINE "template Cross {"
    LINE "  with CityBlock(10) {"
    LINE "    CityBlock block(20) { }"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Cross city()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t CityBlock = ecs_lookup(world, "CityBlock");
    test_assert(CityBlock != 0);

    ecs_entity_t city = ecs_lookup(world, "city");
    test_assert(city != 0);

    ecs_entity_t block = ecs_lookup_child(world, city, "block");
    test_assert(block != 0);

    const int32_t *value = ecs_get_id(world, block, CityBlock);
    test_assert(value != NULL);
    test_int(*value, 20);

    ecs_entity_t frame = ecs_lookup_child(world, block, "frame");
    test_assert(frame != 0);

    ecs_fini(world);
}

void Template_pair_component_w_entity_prop_target(void) {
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
    LINE "template Foo {\n"
    LINE "  prop tgt: entity = flecs\n"
    LINE "  (Position, $tgt): {5, 6}\n"
    LINE "}\n"
    LINE "ent { Foo: {flecs.core} }\n"
    LINE "\n";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t ent = ecs_lookup(world, "ent");

    test_assert(foo != 0);
    test_assert(ent != 0);

    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has_pair(world, ent, ecs_id(Position), EcsFlecsCore));

    const Position *p = ecs_get_pair(world, ent, Position, EcsFlecsCore);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Template_child_name_from_string_prop(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    LINE "template Foo {"
    LINE "  prop suffix: string = \"a\""
    LINE "  \"child_$suffix\" {}"
    LINE "}"
    LINE "ent { Foo: {suffix: \"hello\"} }"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    ecs_entity_t child = ecs_lookup(world, "ent.child_hello");
    test_assert(child != 0);

    ecs_fini(world);
}

void Template_template_w_new_expr_in_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {}"
    LINE "Rel {}"
    LINE "template Tree {"
    LINE "  const helper = new { Foo }"
    LINE "  child {"
    LINE "    (Rel, $helper)"
    LINE "  }"
    LINE "}"
    LINE "Tree e1()"
    LINE "Tree e2()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t rel = ecs_lookup(world, "Rel");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t e1 = ecs_lookup(world, "e1");
    ecs_entity_t e2 = ecs_lookup(world, "e2");
    test_assert(e1 != 0);
    test_assert(e2 != 0);

    ecs_entity_t child_1 = ecs_lookup(world, "e1.child");
    ecs_entity_t child_2 = ecs_lookup(world, "e2.child");
    test_assert(child_1 != 0);
    test_assert(child_2 != 0);

    ecs_entity_t helper_1 = ecs_get_target(world, child_1, rel, 0);
    ecs_entity_t helper_2 = ecs_get_target(world, child_2, rel, 0);
    test_assert(helper_1 != 0);
    test_assert(helper_2 != 0);
    test_assert(helper_1 != helper_2);

    test_assert(ecs_has_id(world, helper_1, foo));
    test_assert(ecs_has_id(world, helper_2, foo));
    test_assert(ecs_has_pair(world, helper_1, EcsChildOf, e1));
    test_assert(ecs_has_pair(world, helper_2, EcsChildOf, e2));

    ecs_fini(world);
}

void Template_template_w_new_expr_w_const_in_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Foo(x: i32)"
    LINE "template T {"
    LINE "  mut v: i32 = 1"
    LINE "  const child = new {"
    LINE "    const a = v + 10"
    LINE "    const b = a + 100"
    LINE "    Foo: {b}"
    LINE "  }"
    LINE "  out { (Foo, $child) }"
    LINE "}"
    LINE "T e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t out = ecs_lookup(world, "e.out");
    test_assert(out != 0);
    ecs_entity_t child = ecs_get_target(world, out, foo, 0);
    test_assert(child != 0);

    const int32_t *x = ecs_get_id(world, child, foo);
    test_assert(x != NULL);
    test_int(*x, 111);

    ecs_fini(world);
}

static Position on_position = {};
static int on_position_count = 0;

static void OnPosition(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    test_int(it->count, 1);
    on_position = *p;
    on_position_count ++;
}

void Template_template_w_existing_observer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template Position {"
    LINE "  prop x: f32 = 0"
    LINE "  prop y: f32 = 0"
    LINE "}"
    LINE ""
    LINE "Position e(10, 20)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_int(on_position_count, 1);
    test_int(on_position.x, 10);
    test_int(on_position.y, 20);

    ecs_fini(world);
}

typedef struct {
    char *value;
} Template_Text;

typedef struct {
    ecs_entity_t instance;
    ecs_entity_t t;
    char *buffers[8];
    int32_t valid;
    int32_t invalid;
} Template_change_prop_ctx;

static void Template_change_prop(ecs_iter_t *it) {
    Template_change_prop_ctx *ctx = it->ctx;
    const Template_Text *text = ecs_get_id(
        it->world, it->entities[0], ecs_field_id(it, 0));

    if (!ecs_os_strcmp(text->value, "second value") ||
        !ecs_os_strcmp(text->value, "a changed value that is a lot longer"))
    {
        ctx->valid ++;
    } else {
        ctx->invalid ++;
    }

    if (ctx->instance) {
        ecs_entity_t instance = ctx->instance;
        ctx->instance = 0;
        ecs_set_id(it->world, instance, ctx->t, sizeof(Template_Text),
            &(Template_Text){ "a changed value that is a lot longer" });
        for (int i = 0; i < 8; i ++) {
            ctx->buffers[i] = ecs_os_strdup("not a value!");
        }
    }
}

void Template_change_string_prop_in_observer_while_updating(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {{ "value", ecs_id(ecs_string_t) }}
    });

    const char *expr =
        HEAD "template T {"
        LINE "  prop value: string = \"first value\""
        LINE "  for i in 0..3 { \"c{i}\" { Text: {value} } }"
        LINE "}"
        LINE "T e()";
    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    Template_change_prop_ctx ctx = {
        .instance = ecs_lookup(world, "e"),
        .t = ecs_lookup(world, "T")
    };
    test_assert(ctx.instance != 0);
    test_assert(ctx.t != 0);
    ecs_entity_t e = ctx.instance;

    ecs_observer(world, {
        .query.terms = {{ .id = text }},
        .events = { EcsOnSet },
        .callback = Template_change_prop,
        .ctx = &ctx
    });

    ecs_set_id(world, e, ctx.t, sizeof(Template_Text),
        &(Template_Text){ "second value" });

    test_assert(ctx.valid >= 3);
    test_int(ctx.invalid, 0);

    const Template_Text *c2 = ecs_get_id(
        world, ecs_lookup(world, "e.c2"), text);
    test_assert(c2 != NULL);
    test_str(c2->value, "a changed value that is a lot longer");

    for (int i = 0; i < 8; i ++) {
        ecs_os_free(ctx.buffers[i]);
    }

    ecs_fini(world);
}

void Template_template_w_prop_w_value_name(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop value: i32 = 0"
    LINE "  e {"
    LINE "    Position: {value, value * 2}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Foo e(10)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e.e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_template_w_var_w_value_name(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop x: i32 = 0"
    LINE "  const value = 20"
    LINE "  child {"
    LINE "    Position: {x, value}"
    LINE "  }"
    LINE "}"
    LINE ""
    LINE "Foo e(10)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_template_w_module_qualified_entity_ref(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module foo"
    LINE ""
    LINE "suburban {"
    LINE "  prefab a {}"
    LINE "}"
    LINE ""
    LINE "template Tree {"
    LINE "  (IsA, foo.suburban.a)"
    LINE "}"
    LINE ""
    LINE "foo.Tree inst()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "foo.suburban.a");
    test_assert(a != 0);

    ecs_entity_t inst = ecs_lookup(world, "foo.inst");
    test_assert(inst != 0);
    test_assert(ecs_has_pair(world, inst, EcsIsA, a));

    ecs_fini(world);
}

void Template_hoisted_var_from_outer_scope(void) {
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
    HEAD "using flecs.meta"
    LINE "const v = 10"
    LINE "template Tree {"
    LINE "  prop height: f32 = 0"
    LINE "  Position: {v, height}"
    LINE "}"
    LINE "Tree foo(height: 20)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoisted_var_from_outer_scopes(void) {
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
    HEAD "const x = 10"
    LINE "parent {"
    LINE "  const y = 20"
    LINE "  template Tree {"
    LINE "    Position: {x, y}"
    LINE "  }"
    LINE "}"
    LINE "parent.Tree foo()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoisted_masked_var_from_outer_scope(void) {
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
    HEAD "const x = 10"
    LINE "parent {"
    HEAD "  const x = 30"
    LINE "  const y = 20"
    LINE "  template Tree {"
    LINE "    Position: {x, y}"
    LINE "  }"
    LINE "}"
    LINE "parent.Tree foo()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoisted_var_instantiate_after_run(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "const v = 10"
    LINE "template Tree {"
    LINE "  Position: {v, 20}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "Tree foo()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_hoisted_var_w_script_entity(void) {

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    HEAD "tgt {}"
    LINE "const t = tgt"
    LINE "template Tree {"
    LINE "  (Rel, $t)"
    LINE "}"
    LINE "Tree foo()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    ecs_entity_t tgt = ecs_lookup(world, "tgt");
    test_assert(foo != 0);
    test_assert(tgt != 0);

    test_assert(ecs_has_pair(world, foo, Rel, tgt));

    ecs_fini(world);
}

void Template_eval_twice_w_failed_method_call_in_body(void) {

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Likes, Apples);

    const char *expr =
    HEAD "template Foo {"
    LINE "  const b = e.has(pair(Likes, Apples))"
    LINE "}";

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

void Template_eval_twice_w_failed_method_call_in_prop_default(void) {

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Likes, Apples);

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop b: bool = e.has(pair(Likes, Apples))"
    LINE "}";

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

void Template_singleton_scope_w_template(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "$ {"
            LINE "  Position: {1, 2}"
            LINE "}"
            LINE "template Foo {"
            LINE "  Position: {3, 4}"
            LINE "}"
            LINE "Foo inst()"
    });
    test_assert(script != 0);

    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    const Position *p = ecs_get(world, ecs_id(Position), Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);
    p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Template_annotation_in_template(void) {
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
    HEAD "template Foo {"
    LINE "  @brief A description"
    LINE "  child {"
    LINE "    Position: {1, 2}"
    LINE "  }"
    LINE "  sibling {"
    LINE "    Position: {3, 4}"
    LINE "  }"
    LINE "}"
    LINE "Foo inst_a()"
    LINE "Foo inst_b()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t inst_a = ecs_lookup(world, "inst_a");
    test_assert(inst_a != 0);
    ecs_entity_t inst_b = ecs_lookup(world, "inst_b");
    test_assert(inst_b != 0);

    ecs_entity_t child_a = ecs_lookup(world, "inst_a.child");
    test_assert(child_a != 0);
    ecs_entity_t sibling_a = ecs_lookup(world, "inst_a.sibling");
    test_assert(sibling_a != 0);
    ecs_entity_t child_b = ecs_lookup(world, "inst_b.child");
    test_assert(child_b != 0);
    ecs_entity_t sibling_b = ecs_lookup(world, "inst_b.sibling");
    test_assert(sibling_b != 0);

    test_str(ecs_doc_get_brief(world, child_a), "A description");
    test_str(ecs_doc_get_brief(world, child_b), "A description");
    test_str(ecs_doc_get_brief(world, sibling_a), NULL);
    test_str(ecs_doc_get_brief(world, sibling_b), NULL);
    test_str(ecs_doc_get_brief(world, inst_a), NULL);
    test_str(ecs_doc_get_brief(world, inst_b), NULL);

    const Position *p = ecs_get(world, child_a, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    p = ecs_get(world, sibling_a, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Template_annotation_in_for_in_template(void) {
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
    HEAD "template Foo {"
    LINE "  for i in 0..2 {"
    LINE "    @brief A description"
    LINE "    \"child_{i}\" {"
    LINE "      Position: {i, 2}"
    LINE "    }"
    LINE "    \"sibling_{i}\" {"
    LINE "      Position: {i, 3}"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "Foo inst()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child_0 = ecs_lookup(world, "inst.child_0");
    test_assert(child_0 != 0);
    ecs_entity_t child_1 = ecs_lookup(world, "inst.child_1");
    test_assert(child_1 != 0);
    ecs_entity_t sibling_0 = ecs_lookup(world, "inst.sibling_0");
    test_assert(sibling_0 != 0);
    ecs_entity_t sibling_1 = ecs_lookup(world, "inst.sibling_1");
    test_assert(sibling_1 != 0);

    test_str(ecs_doc_get_brief(world, child_0), "A description");
    test_str(ecs_doc_get_brief(world, child_1), "A description");
    test_str(ecs_doc_get_brief(world, sibling_0), NULL);
    test_str(ecs_doc_get_brief(world, sibling_1), NULL);

    const Position *p = ecs_get(world, child_0, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 2);

    p = ecs_get(world, child_1, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Template_annotation_in_if_in_template(void) {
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
    HEAD "template Foo {"
    LINE "  prop v: bool = true"
    LINE "  if v {"
    LINE "    @brief A description"
    LINE "    child {"
    LINE "      Position: {1, 2}"
    LINE "    }"
    LINE "    sibling {"
    LINE "      Position: {3, 4}"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "Foo inst()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    ecs_entity_t sibling = ecs_lookup(world, "inst.sibling");
    test_assert(sibling != 0);

    test_str(ecs_doc_get_brief(world, child), "A description");
    test_str(ecs_doc_get_brief(world, sibling), NULL);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    p = ecs_get(world, sibling, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Template_multiple_templates_dont_leak_child_names(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "module m"
    LINE "template A {"
    LINE "  lamp {}"
    LINE "}"
    LINE "template B {"
    LINE "  bulb {}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "m.A") != 0);
    test_assert(ecs_lookup(world, "m.B") != 0);
    test_assert(ecs_lookup(world, "m.lamp") == 0);
    test_assert(ecs_lookup(world, "m.bulb") == 0);
    test_assert(ecs_lookup(world, "lamp") == 0);
    test_assert(ecs_lookup(world, "bulb") == 0);

    ecs_fini(world);
}

void Template_injected_child_order_w_ordered_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template Cap {"
    LINE "  Position: {0, 0}"
    LINE "  chrome { Position: {1, 1} }"
    LINE "}"
    LINE "row {"
    LINE "  flecs.core.OrderedChildren"
    LINE "  Cap: {}"
    LINE "  a { Position: {0, 0} }"
    LINE "  b { Position: {0, 0} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);

    ecs_entity_t chrome = ecs_lookup(world, "row.chrome");
    ecs_entity_t a = ecs_lookup(world, "row.a");
    ecs_entity_t b = ecs_lookup(world, "row.b");
    test_assert(chrome != 0);
    test_assert(a != 0);
    test_assert(b != 0);

    ecs_entities_t children = ecs_get_ordered_children(world, row);
    test_int(children.count, 3);
    test_uint(children.ids[0], chrome);
    test_uint(children.ids[1], a);
    test_uint(children.ids[2], b);

    ecs_fini(world);
}

void Template_remove_template_w_ordered_children(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    const char *expr =
        HEAD "template T {"
        LINE "  flecs.core.OrderedChildren"
        LINE "  child {}"
        LINE "}"
        LINE "T e()";
    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, EcsOrderedChildren));
    test_assert(ecs_lookup(world, "e.child") != 0);

    ecs_remove_id(world, e, t);

    test_assert(!ecs_has_id(world, e, t));
    test_assert(!ecs_has_id(world, e, EcsOrderedChildren));
    test_assert(ecs_lookup(world, "e.child") == 0);

    ecs_fini(world);
}

void Template_remove_template_after_delete_child_of_two_templates(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
        HEAD "Foo {}"
        LINE "Bar {}"
        LINE "template T {"
        LINE "  for i in 0..2 { \"child_{i}\" { Foo } }"
        LINE "}"
        LINE "template U {"
        LINE "  for i in 0..2 { \"child_{i}\" { Bar } }"
        LINE "}"
        LINE "e {}";
    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t u = ecs_lookup(world, "U");
    test_assert(u != 0);
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_add_id(world, e, t);
    ecs_add_id(world, e, u);

    ecs_entity_t child_0 = ecs_lookup(world, "e.child_0");
    test_assert(child_0 != 0);
    ecs_entity_t child_1 = ecs_lookup(world, "e.child_1");
    test_assert(child_1 != 0);
    test_assert(ecs_has_id(world, child_1, foo));
    test_assert(ecs_has_id(world, child_1, bar));

    ecs_delete(world, child_0);
    ecs_remove_id(world, e, u);

    test_assert(!ecs_has_id(world, e, u));
    test_assert(ecs_is_alive(world, child_1));
    test_assert(ecs_has_id(world, child_1, foo));
    test_assert(!ecs_has_id(world, child_1, bar));

    ecs_fini(world);
}

void Template_template_prop_default_from_const(void) {
    typedef struct {
        ecs_u8_t r;
        ecs_u8_t g;
        ecs_u8_t b;
        ecs_u8_t a;
    } Rgba;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    const char *expr =
    HEAD "const White: Rgba = {255, 255, 255, 255}"
    LINE "template Panel {"
    LINE "  prop color: Rgba = White"
    LINE "}"
    LINE "Panel inst()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "Panel");
    test_assert(panel != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    const Rgba *color = ecs_get_id(world, inst, panel);
    test_assert(color != NULL);
    test_int(color->r, 255);
    test_int(color->g, 255);
    test_int(color->b, 255);
    test_int(color->a, 255);

    ecs_fini(world);
}

void Template_template_root_component_w_string_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  mut label: string = \"a\""
    LINE "  Text: {\"{label}\"}"
    LINE "}"
    LINE "Foo e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t mut = ecs_lookup_child(world, foo, "mut");
    test_assert(mut != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_string_t *value = ecs_get_id(world, e, text);
    test_assert(value != NULL);
    test_str(*value, "a");

    ecs_string_t label = "hello";
    ecs_set_id(world, e, mut, sizeof(ecs_string_t), &label);

    value = ecs_get_id(world, e, text);
    test_assert(value != NULL);
    test_str(*value, "hello");

    ecs_fini(world);
}

void Template_template_root_component_after_component_w_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text_2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text2" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  mut label: string = \"a\""
    LINE "  Text: {\"x\"}"
    LINE "  Text2: {label}"
    LINE "}"
    LINE "Foo e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_string_t *value = ecs_get_id(world, e, text);
    test_assert(value != NULL);
    test_str(*value, "x");

    value = ecs_get_id(world, e, text_2);
    test_assert(value != NULL);
    test_str(*value, "a");

    ecs_fini(world);
}

void Template_template_in_singleton_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop v: f32 = 1"
    LINE "  Mass: {v}"
    LINE "}"
    LINE "$ { T: {v: 5} }";

    ecs_log_set_level(-4);
    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_int(result.line, 5);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Template_template_instantiated_on_itself(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop v: f32 = 1"
    LINE "  Mass: {v}"
    LINE "}"
    LINE "T { T: {v: 5} }";

    ecs_log_set_level(-4);
    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_int(result.line, 5);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Template_template_root_component_w_string_mut_in_nested_if(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text_2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text2" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text_3 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text3" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  mut label: string = \"a\""
    LINE "  prop cond: bool = true"
    LINE "  Text: {\"x\"}"
    LINE "  if cond {"
    LINE "    if cond {"
    LINE "      Text2: {label}"
    LINE "    }"
    LINE "  }"
    LINE "  Text3: {label}"
    LINE "}"
    LINE "Foo e(cond: true)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t mut = ecs_lookup_child(world, foo, "mut");
    test_assert(mut != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_string_t *value = ecs_get_id(world, e, text);
    test_assert(value != NULL);
    test_str(*value, "x");

    value = ecs_get_id(world, e, text_2);
    test_assert(value != NULL);
    test_str(*value, "a");

    value = ecs_get_id(world, e, text_3);
    test_assert(value != NULL);
    test_str(*value, "a");

    ecs_string_t label = "hello";
    ecs_set_id(world, e, mut, sizeof(ecs_string_t), &label);

    value = ecs_get_id(world, e, text_2);
    test_assert(value != NULL);
    test_str(*value, "hello");

    value = ecs_get_id(world, e, text_3);
    test_assert(value != NULL);
    test_str(*value, "hello");

    ecs_fini(world);
}

void Template_template_root_component_w_string_mut_in_match_in_if(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text_2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text2" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text_3 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text3" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  mut label: string = \"a\""
    LINE "  prop kind: i32 = 1"
    LINE "  Text: {\"x\"}"
    LINE "  if kind == 1 {"
    LINE "    Text2: {match kind {"
    LINE "      1: label"
    LINE "      _: \"z\""
    LINE "    }}"
    LINE "  }"
    LINE "  Text3: {label}"
    LINE "}"
    LINE "Foo e(kind: 1)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    ecs_entity_t mut = ecs_lookup_child(world, foo, "mut");
    test_assert(mut != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_string_t *value = ecs_get_id(world, e, text);
    test_assert(value != NULL);
    test_str(*value, "x");

    value = ecs_get_id(world, e, text_2);
    test_assert(value != NULL);
    test_str(*value, "a");

    value = ecs_get_id(world, e, text_3);
    test_assert(value != NULL);
    test_str(*value, "a");

    ecs_string_t label = "hello";
    ecs_set_id(world, e, mut, sizeof(ecs_string_t), &label);

    value = ecs_get_id(world, e, text_2);
    test_assert(value != NULL);
    test_str(*value, "hello");

    value = ecs_get_id(world, e, text_3);
    test_assert(value != NULL);
    test_str(*value, "hello");

    ecs_fini(world);
}

void Template_template_props_set_on_multiple_entities_w_bulk_init(void) {
    typedef struct {
        char *label;
    } FooProps;

    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop label: string = \"?\""
    LINE "  Text: {\"v_{label}\"}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);

    FooProps props[8];
    int32_t i;
    for (i = 0; i < 8; i ++) {
        char buf[8];
        ecs_os_snprintf(buf, 8, "p%d", i);
        props[i].label = ecs_os_strdup(buf);
    }

    void *data[2] = { props, NULL };

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 8,
        .ids = { foo },
        .data = data
    });
    test_assert(entities != NULL);

    ecs_entity_t instances[8];
    ecs_os_memcpy_n(instances, entities, ecs_entity_t, 8);

    for (i = 0; i < 8; i ++) {
        char expect[16];
        ecs_os_snprintf(expect, 16, "v_p%d", i);

        const ecs_string_t *value = ecs_get_id(world, instances[i], text);
        test_assert(value != NULL);
        test_str(*value, expect);
    }

    ecs_fini(world);
}

void Template_template_prop_large_struct_no_leak(void) {
    int64_t balance_before = 0;

    int32_t i;
    for (i = 0; i < 21; i ++) {
        if (i == 1) {
            balance_before = (ecs_os_api_malloc_count +
                ecs_os_api_calloc_count) - ecs_os_api_free_count;
        }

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
        HEAD "template Hud {"
        LINE "  prop v: Large = {x: 10}"
        LINE "  Large: {x: $v.x}"
        LINE "}"
        LINE "inst { Hud: {} }";

        test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

        ecs_entity_t inst = ecs_lookup(world, "inst");
        test_assert(inst != 0);
        test_assert(ecs_get_id(world, inst, large) != NULL);
        test_int(*(int32_t*)ecs_get_id(world, inst, large), 10);

        ecs_fini(world);
    }

    int64_t balance_after = (ecs_os_api_malloc_count +
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);
}

void Template_many_templates_w_props_in_script(void) {
    ecs_world_t *world = ecs_init();

    int32_t t, template_count = 12;

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendlit(&buf, "struct Value(x: f32, y: f32)\n");
    ecs_strbuf_appendlit(&buf, "Prefab Base {}\n");

    for (t = 0; t < template_count; t ++) {
        ecs_strbuf_append(&buf, "template T%d {\n", t);
        ecs_strbuf_appendlit(&buf, "  prop w: f32 = 2\n");
        ecs_strbuf_appendlit(&buf, "  prop d: f32 = 3\n");
        ecs_strbuf_appendlit(&buf, "  prop h: f32 = 4\n");
        ecs_strbuf_appendlit(&buf, "  prop n: i32 = 2\n");
        ecs_strbuf_appendlit(&buf, "  prop kind: i32 = 0\n");
        ecs_strbuf_appendlit(&buf, "  prop lit: f32 = 1\n");
        ecs_strbuf_appendlit(&buf, "  const scale = w * d * h * lit\n");
        ecs_strbuf_appendlit(&buf, "  const sign = match kind {\n");
        ecs_strbuf_appendlit(&buf, "    0: 1\n");
        ecs_strbuf_appendlit(&buf, "    _: -1\n");
        ecs_strbuf_appendlit(&buf, "  }\n");
        ecs_strbuf_appendlit(&buf, "  for i in 0..n {\n");
        ecs_strbuf_appendlit(&buf, "    \"c_{i}\" : Base {\n");
        ecs_strbuf_appendlit(&buf, "      Value: {scale * i, sign}\n");
        ecs_strbuf_appendlit(&buf, "    }\n");
        ecs_strbuf_appendlit(&buf, "  }\n");
        if (t) {
            ecs_strbuf_append(&buf, "  prev { T%d: {w: w, n: n} }\n", t - 1);
        }
        ecs_strbuf_appendlit(&buf, "}\n");
    }

    ecs_strbuf_append(&buf, "inst { T%d: {w: 2, n: 3, kind: 1} }\n",
        template_count - 1);

    char *expr = ecs_strbuf_get(&buf);
    int result = ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL);
    ecs_os_free(expr);
    test_int(result, 0);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);

    ecs_entity_t value = ecs_lookup(world, "Value");
    test_assert(value != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    ecs_entity_t parent = inst;
    for (t = template_count - 1; t >= 0; t --) {
        char name[8];
        int32_t i;
        for (i = 0; i < 3; i ++) {
            ecs_os_snprintf(name, 8, "c_%d", i);
            ecs_entity_t child = ecs_lookup_child(world, parent, name);
            test_assert(child != 0);
            test_assert(ecs_has_pair(world, child, EcsIsA, base));

            const void *ptr = ecs_get_id(world, child, value);
            test_assert(ptr != NULL);
            test_int(((const ecs_f32_t*)ptr)[0], 24 * i);
            test_int(((const ecs_f32_t*)ptr)[1],
                t == (template_count - 1) ? -1 : 1);
        }

        if (t) {
            parent = ecs_lookup_child(world, parent, "prev");
            test_assert(parent != 0);
        }
    }

    ecs_fini(world);
}

void Template_tree_parent_prefab_before_template(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "@tree Parent"
    LINE "prefab Base {"
    LINE "  child { }"
    LINE "}"
    LINE ""
    LINE "template Tpl {"
    LINE "  prop x: f32 = 0"
    LINE "}"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);
    ecs_entity_t child = ecs_lookup_child(world, base, "child");
    test_assert(child != 0);
    test_assert(ecs_has(world, child, EcsParent));

    ecs_fini(world);
}

typedef struct {
    ecs_u8_t r, g, b, a;
} Rgba;

typedef struct {
    ecs_f32_t strength;
    Rgba color;
} Emissive;

typedef struct {
    ecs_f32_t r, g, b, a;
} RgbaF;

typedef struct {
    ecs_f32_t strength;
    RgbaF color;
} EmissiveF;

typedef struct {
    ecs_i32_t x, y;
} TemplatePropDefault;

ECS_CTOR(TemplatePropDefault, ptr, {
    ptr->x = 10;
    ptr->y = 20;
})

void Template_template_prop_struct_assign_whole_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255})"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Rgba *c = ecs_get_id(world, panel, rgba);
    test_assert(c != NULL);
    test_int(c->r, 60);
    test_int(c->g, 220);
    test_int(c->b, 255);
    test_int(c->a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_assign_whole_component_no_dollar(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  panel {"
    LINE "    Rgba: color"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255})"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Rgba *c = ecs_get_id(world, panel, rgba);
    test_assert(c != NULL);
    test_int(c->r, 60);
    test_int(c->g, 220);
    test_int(c->b, 255);
    test_int(c->a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_assign_whole_component_default(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "  }"
    LINE "}"
    LINE "Sign s()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Rgba *c = ecs_get_id(world, panel, rgba);
    test_assert(c != NULL);
    test_int(c->r, 255);
    test_int(c->g, 0);
    test_int(c->b, 0);
    test_int(c->a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_in_nested_struct_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "    Emissive: {strength: $strength, color: $color}"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Rgba *c = ecs_get_id(world, panel, rgba);
    test_assert(c != NULL);
    test_int(c->r, 60);
    test_int(c->g, 220);
    test_int(c->b, 255);
    test_int(c->a, 255);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_in_nested_struct_literal_default(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "    Emissive: {strength: $strength, color: $color}"
    LINE "  }"
    LINE "}"
    LINE "Sign s()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 2);
    test_int(e->color.r, 255);
    test_int(e->color.g, 0);
    test_int(e->color.b, 0);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_in_nested_struct_literal_partial_args(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "    Emissive: {strength: $strength, color: $color}"
    LINE "  }"
    LINE "}"
    LINE "Sign s(strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 255);
    test_int(e->color.g, 0);
    test_int(e->color.b, 0);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_f32_members_in_nested_struct_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RgbaF" }),
        .members = {
            {"r", ecs_id(ecs_f32_t)},
            {"g", ecs_id(ecs_f32_t)},
            {"b", ecs_id(ecs_f32_t)},
            {"a", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "EmissiveF" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: RgbaF = {1, 0, 0, 1}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    RgbaF: $color"
    LINE "    EmissiveF: {strength: $strength, color: $color}"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {0.25, 0.5, 1, 1}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const RgbaF *c = ecs_get_id(world, panel, rgba);
    test_assert(c != NULL);
    test_flt(c->r, 0.25);
    test_flt(c->g, 0.5);
    test_flt(c->b, 1);
    test_flt(c->a, 1);

    const EmissiveF *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_flt(e->strength, 6);
    test_flt(e->color.r, 0.25);
    test_flt(e->color.g, 0.5);
    test_flt(e->color.b, 1);
    test_flt(e->color.a, 1);

    ecs_fini(world);
}

void Template_template_prop_struct_in_struct_literal_same_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  Rgba: $color"
    LINE "  Emissive: {strength: $strength, color: $color}"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t s = ecs_lookup(world, "s");
    test_assert(s != 0);

    const Rgba *c = ecs_get_id(world, s, rgba);
    test_assert(c != NULL);
    test_int(c->r, 60);
    test_int(c->g, 220);
    test_int(c->b, 255);
    test_int(c->a, 255);

    const Emissive *e = ecs_get_id(world, s, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_in_deeply_nested_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    inner {"
    LINE "      Rgba: $color"
    LINE "      Emissive: {strength: $strength, color: $color}"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t inner = ecs_lookup(world, "s.panel.inner");
    test_assert(inner != 0);

    const Rgba *c = ecs_get_id(world, inner, rgba);
    test_assert(c != NULL);
    test_int(c->r, 60);
    test_int(c->g, 220);
    test_int(c->b, 255);
    test_int(c->a, 255);

    const Emissive *e = ecs_get_id(world, inner, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_forwarded_to_nested_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Panel {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  Rgba: $color"
    LINE "  Emissive: {strength: $strength, color: $color}"
    LINE "}"
    LINE "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  Panel panel(color: $color, strength: $strength)"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Rgba *c = ecs_get_id(world, panel, rgba);
    test_assert(c != NULL);
    test_int(c->r, 60);
    test_int(c->g, 220);
    test_int(c->b, 255);
    test_int(c->a, 255);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_no_default(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba"
    LINE "  prop strength: f32"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "    Emissive: {strength: $strength, color: $color}"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_typed_no_default_ctor(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, TemplatePropDefault);

    ecs_set_hooks(world, TemplatePropDefault, {
        .ctor = ecs_ctor(TemplatePropDefault)
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplatePropDefault),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t value_type = ecs_id(TemplatePropDefault);

    const char *expr =
    HEAD "template T {"
    LINE "  prop value: TemplatePropDefault"
    LINE "  child {"
    LINE "    TemplatePropDefault: $value"
    LINE "  }"
    LINE "}"
    LINE "T e()"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const TemplatePropDefault *value = ecs_get_id(world, child, value_type);
    test_assert(value != NULL);
    test_int(value->x, 10);
    test_int(value->y, 20);

    ecs_fini(world);
}

void Template_template_prop_typed_no_default_override(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, TemplatePropDefault);

    ecs_set_hooks(world, TemplatePropDefault, {
        .ctor = ecs_ctor(TemplatePropDefault)
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplatePropDefault),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t value_type = ecs_id(TemplatePropDefault);

    const char *expr =
    HEAD "template T {"
    LINE "  prop value: TemplatePropDefault"
    LINE "  child {"
    LINE "    TemplatePropDefault: $value"
    LINE "  }"
    LINE "}"
    LINE "T e(value: {30, 40})"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    const TemplatePropDefault *value = ecs_get_id(world, child, value_type);
    test_assert(value != NULL);
    test_int(value->x, 30);
    test_int(value->y, 40);

    ecs_fini(world);
}

void Template_template_prop_no_default_missing_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template T {"
    LINE "  prop value:"
    LINE "}"
    LINE "";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_prop_struct_in_nested_struct_literal_w_using(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t scope = ecs_entity(world, { .name = "engine" });
    ecs_entity_t prev = ecs_set_scope(world, scope);

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    ecs_set_scope(world, prev);

    const char *expr =
    HEAD "using engine"
    LINE "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    Rgba: $color"
    LINE "    Emissive: {strength: $strength, color: $color}"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_prop_struct_member_expr_in_struct_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rgba = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });

    ecs_entity_t emissive = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Emissive" }),
        .members = {
            {"strength", ecs_id(ecs_f32_t)},
            {"color", rgba}
        }
    });

    const char *expr =
    HEAD "template Sign {"
    LINE "  prop color: Rgba = {255, 0, 0, 255}"
    LINE "  prop strength: f32 = 2"
    LINE "  panel {"
    LINE "    Emissive: {strength: $strength, color: {$color.r, $color.g, $color.b, $color.a}}"
    LINE "  }"
    LINE "}"
    LINE "Sign s(color: {60, 220, 255, 255}, strength: 6)"
    LINE "";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t panel = ecs_lookup(world, "s.panel");
    test_assert(panel != 0);

    const Emissive *e = ecs_get_id(world, panel, emissive);
    test_assert(e != NULL);
    test_int(e->strength, 6);
    test_int(e->color.r, 60);
    test_int(e->color.g, 220);
    test_int(e->color.b, 255);
    test_int(e->color.a, 255);

    ecs_fini(world);
}

void Template_template_props_no_member_entities(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Tree {"
    LINE "  prop width: i32 = 10"
    LINE "  mut height: f32 = 20"
    LINE "}"
    LINE "Tree ent(width: 30)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 1);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "width");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_i32_t));
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->member, 0);

    ecs_entity_t muts = ecs_lookup_child(world, tree, "mut");
    test_assert(muts != 0);

    const EcsStruct *muts_st = ecs_get(world, muts, EcsStruct);
    test_assert(muts_st != NULL);
    test_int(muts_st->members.count, 1);
    test_str(ecs_vec_get_t(&muts_st->members, ecs_member_t, 0)->name, "height");
    test_uint(ecs_vec_get_t(&muts_st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));
    test_uint(ecs_vec_get_t(&muts_st->members, ecs_member_t, 0)->member, 0);

    test_assert(ecs_lookup_child(world, tree, "width") == 0);
    test_assert(ecs_lookup_child(world, muts, "height") == 0);

    ecs_iter_t it = ecs_children(world, tree);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(!ecs_has(world, it.entities[i], EcsMember));
        }
    }

    it = ecs_children(world, muts);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(!ecs_has(world, it.entities[i], EcsMember));
        }
    }

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    const void *ptr = ecs_get_id(world, ent, tree);
    test_assert(ptr != NULL);

    char *str = ecs_ptr_to_expr(world, tree, ptr);
    test_str(str, "{width: 30}");
    ecs_os_free(str);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, tree, ECS_CONST_CAST(void*, ptr));
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_member(&cur, "width"), 0);
    test_int(ecs_meta_get_int(&cur), 30);
    test_int(ecs_meta_pop(&cur), 0);

    ecs_fini(world);
}

void Template_template_prop_w_component_type_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t existing = ecs_new(world);
    ecs_set(world, existing, Position, {1, 2});

    const char *expr =
    HEAD "template Tree {"
    LINE "  prop pos: Position = {10, 20}"
    LINE "  Position: {$pos.x, $pos.y}"
    LINE "}"
    LINE "Tree ent(pos: {30, 40})";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    const Position *p = ecs_get(world, ent, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_fini(world);
}

void Template_template_prop_w_array_of_component_type_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Positions" }),
        .type = ecs_id(Position),
        .count = 3
    });

    ecs_entity_t existing = ecs_new(world);
    ecs_set(world, existing, Position, {1, 2});

    const char *expr =
    HEAD "template Tree {"
    LINE "  prop points: Positions = [{1, 2}, {3, 4}, {5, 6}]"
    LINE "  Position: {$points[1].x, $points[1].y}"
    LINE "}"
    LINE "Tree ent(points: [{10, 20}, {30, 40}, {50, 60}])";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    const Position *p = ecs_get(world, ent, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_fini(world);
}

typedef struct {
    ecs_f32_t values[3];
} TemplateValues;

void Template_template_prop_w_inline_array_member_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, TemplateValues);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateValues),
        .members = {
            {"values", ecs_id(ecs_f32_t), .count = 3}
        }
    });

    ecs_entity_t existing = ecs_new(world);
    ecs_set(world, existing, TemplateValues, {{1, 2, 3}});

    const char *expr =
    HEAD "template Tree {"
    LINE "  prop v: TemplateValues = {values: [1, 2, 3]}"
    LINE "  Position: {$v.values[0], $v.values[2]}"
    LINE "}"
    LINE "Tree ent(v: {values: [10, 20, 30]})";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);

    const Position *p = ecs_get(world, ent, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 30);

    ecs_fini(world);
}

typedef struct {
    ecs_f32_t offset;
} TemplateLane;

typedef struct {
    ecs_i32_t lanes;
    TemplateLane lane[4];
} TemplateLight;

void Template_template_base_w_inline_array_member_elem_in_if(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, TemplateLane);
    ECS_COMPONENT(world, TemplateLight);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLane),
        .members = {
            {"offset", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLight),
        .members = {
            {"lanes", ecs_id(ecs_i32_t)},
            {"lane", ecs_id(TemplateLane), .count = 4}
        }
    });

    const char *expr =
    HEAD "template Light : TemplateLight {"
    LINE "  if lane[0].offset > 0 {"
    LINE "    positive {}"
    LINE "  }"
    LINE "}"
    LINE "Light a(lanes: 1, lane: [{10}, {20}, {30}, {40}])"
    LINE "Light b(lanes: 1, lane: [{0}, {20}, {30}, {40}])";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "a") != 0);
    test_assert(ecs_lookup(world, "b") != 0);
    test_assert(ecs_lookup(world, "a.positive") != 0);
    test_assert(ecs_lookup(world, "b.positive") == 0);

    ecs_fini(world);
}

void Template_template_base_w_inline_array_member_elem_in_for(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, TemplateLane);
    ECS_COMPONENT(world, TemplateLight);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLane),
        .members = {
            {"offset", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLight),
        .members = {
            {"lanes", ecs_id(ecs_i32_t)},
            {"lane", ecs_id(TemplateLane), .count = 4}
        }
    });

    const char *expr =
    HEAD "template Light : TemplateLight {"
    LINE "  for i in 0..lanes {"
    LINE "    \"c_{i}\" { Position: {lane[i].offset, i} }"
    LINE "  }"
    LINE "}"
    LINE "Light a(lanes: 3, lane: [{10}, {20}, {30}, {40}])";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t c0 = ecs_lookup(world, "a.c_0");
    ecs_entity_t c1 = ecs_lookup(world, "a.c_1");
    ecs_entity_t c2 = ecs_lookup(world, "a.c_2");
    test_assert(c0 != 0);
    test_assert(c1 != 0);
    test_assert(c2 != 0);
    test_assert(ecs_lookup(world, "a.c_3") == 0);

    const Position *p = ecs_get(world, c0, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 0);

    p = ecs_get(world, c1, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 1);

    p = ecs_get(world, c2, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Template_template_base_w_inline_array_member_reassign(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, TemplateLane);
    ECS_COMPONENT(world, TemplateLight);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLane),
        .members = {
            {"offset", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLight),
        .members = {
            {"lanes", ecs_id(ecs_i32_t)},
            {"lane", ecs_id(TemplateLane), .count = 4}
        }
    });

    const char *expr =
    HEAD "template Light : TemplateLight {"
    LINE "  child { Position: {lane[1].offset, lanes} }"
    LINE "}"
    LINE "Light a(lanes: 2, lane: [{10}, {20}, {30}, {40}])";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "a.child");
    test_assert(child != 0);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 2);

    const char *update =
    HEAD "Light a(lanes: 3, lane: [{10}, {50}, {30}, {40}])";

    test_assert(ecs_script_run_w_desc(world, NULL, update, &ir_desc, NULL) == 0);

    child = ecs_lookup(world, "a.child");
    test_assert(child != 0);

    p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 50);
    test_int(p->y, 3);

    ecs_fini(world);
}

void Template_template_base_w_inline_array_member_reassign_no_index(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, TemplateLane);
    ECS_COMPONENT(world, TemplateLight);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLane),
        .members = {
            {"offset", ecs_id(ecs_f32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(TemplateLight),
        .members = {
            {"lanes", ecs_id(ecs_i32_t)},
            {"lane", ecs_id(TemplateLane), .count = 4}
        }
    });

    const char *expr =
    HEAD "template Light : TemplateLight {"
    LINE "  child { Position: {lanes, 0} }"
    LINE "}"
    LINE "Light a(lanes: 1, lane: [{10}, {20}, {30}, {40}])";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "a.child");
    test_assert(child != 0);

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);

    const char *update =
    HEAD "Light a(lanes: 4, lane: [{50}, {20}, {30}, {40}])";

    test_assert(ecs_script_run_w_desc(world, NULL, update, &ir_desc, NULL) == 0);

    child = ecs_lookup(world, "a.child");
    test_assert(child != 0);

    p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 4);

    ecs_fini(world);
}

void Template_template_instantiates_itself(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop x: f32 = 10"
    LINE "  Foo child(1)"
    LINE "}"
    LINE "Foo e()";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Template_template_instantiates_itself_w_stop_condition(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop x: i32 = 0"
    LINE "  if $x > 0 {"
    LINE "    Foo child($x - 1)"
    LINE "  }"
    LINE "}"
    LINE "Foo e(3)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e.child") != 0);
    test_assert(ecs_lookup(world, "e.child.child") != 0);
    test_assert(ecs_lookup(world, "e.child.child.child") != 0);
    test_assert(ecs_lookup(world, "e.child.child.child.child") == 0);

    ecs_fini(world);
}

typedef struct { float a; float b; } ReactionAB;

void Template_computed_const_skips_dependents_when_unchanged(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    const char *expr =
    HEAD "template T {"
    LINE "  prop dusk: f32 = 0.25"
    LINE "  const on = source[Mass].value < dusk"
    LINE "  const lit = on * 2"
    LINE "  lens { Position: {lit, 1} }"
    LINE "}"
    LINE "e { T: {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(on_position_count, 1);
    ecs_entity_t lens = ecs_lookup(world, "e.lens");
    test_assert(lens != 0);
    {
        const Position *p = ecs_get(world, lens, Position);
        test_flt(p->x, 0);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.9});
    test_int(on_position_count, 1);
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.8});
    test_int(on_position_count, 1);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.1});
    test_int(on_position_count, 2);
    {
        const Position *p = ecs_get(world, lens, Position);
        test_flt(p->x, 2);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.2});
    test_int(on_position_count, 2);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.9});
    test_int(on_position_count, 3);
    {
        const Position *p = ecs_get(world, lens, Position);
        test_flt(p->x, 0);
    }
    test_uint(ecs_lookup(world, "e.lens"), lens);

    ecs_fini(world);
}

void Template_computed_const_prop_change(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  const half = a / 2"
    LINE "  const quarter = half / 2"
    LINE "  x { Position: {quarter, 0} }"
    LINE "  y { Position: {b, half} }"
    LINE "}"
    LINE "e { T: {a: 4, b: 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(on_position_count, 2);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    ecs_entity_t y = ecs_lookup(world, "e.y");
    test_assert(e && t && x && y);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){8, 1});
    test_int(on_position_count, 4);
    {
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 2);
        p = ecs_get(world, y, Position);
        test_flt(p->x, 1);
        test_flt(p->y, 4);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){8, 3});
    test_int(on_position_count, 5);
    {
        const Position *p = ecs_get(world, y, Position);
        test_flt(p->x, 3);
        test_flt(p->y, 4);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){8.5, 3});
    test_int(on_position_count, 7);
    {
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 2.125);
        p = ecs_get(world, y, Position);
        test_flt(p->y, 4.25);
    }

    ecs_fini(world);
}

void Template_computed_const_in_entity_scope(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x {"
    LINE "    const big = a > 10"
    LINE "    const scale = big * 2"
    LINE "    Position: {scale, b}"
    LINE "    inner { Position: {scale, 0} }"
    LINE "  }"
    LINE "}"
    LINE "e { T: {a: 5, b: 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(on_position_count, 2);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    ecs_entity_t inner = ecs_lookup(world, "e.x.inner");
    test_assert(e && t && x && inner);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){6, 1});
    test_int(on_position_count, 2);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){6, 2});
    test_int(on_position_count, 3);
    {
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 0);
        test_flt(p->y, 2);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){11, 2});
    test_int(on_position_count, 5);
    {
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 2);
        p = ecs_get(world, inner, Position);
        test_flt(p->x, 2);
    }

    ecs_fini(world);
}

void Template_computed_const_not_cached_in_branch(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  if b > 0 {"
    LINE "    const big = a > 10"
    LINE "    x { Position: {big * 2, 0} }"
    LINE "  }"
    LINE "}"
    LINE "e { T: {a: 5, b: 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    test_assert(e && t && x);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){5, 0});
    test_assert(ecs_lookup(world, "e.x") == 0);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){20, 0});
    test_assert(ecs_lookup(world, "e.x") == 0);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){20, 1});
    x = ecs_lookup(world, "e.x");
    test_assert(x != 0);
    {
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 2);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){3, 1});
    test_uint(ecs_lookup(world, "e.x"), x);
    {
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 0);
    }

    ecs_fini(world);
}

void Template_computed_const_string(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {{"text", ecs_id(ecs_string_t)}}
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  const kind = \"{a > 10}\""
    LINE "  const msg = \"big {kind}\""
    LINE "  x { Label: {msg}; Position: {b, 0} }"
    LINE "}"
    LINE "e { T: {a: 5, b: 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    ecs_entity_t label = ecs_lookup(world, "Label");
    test_assert(e && t && x && label);
    {
        const char **l = ecs_get_id(world, x, label);
        test_str(l[0], "big false");
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){6, 1});
    {
        const char **l = ecs_get_id(world, x, label);
        test_str(l[0], "big false");
    }
    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){20, 1});
    {
        const char **l = ecs_get_id(world, x, label);
        test_str(l[0], "big true");
    }
    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){20, 2});
    {
        const char **l = ecs_get_id(world, x, label);
        test_str(l[0], "big true");
        const Position *p = ecs_get(world, x, Position);
        test_flt(p->x, 2);
    }

    ecs_fini(world);
}

void Template_computed_const_instance_deleted(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {{"text", ecs_id(ecs_string_t)}}
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  const msg = \"value {a}\""
    LINE "  x { Label: {msg}; Position: {b, 0} }"
    LINE "}"
    LINE "e { T: {a: 5, b: 1} }"
    LINE "f { T: {a: 6, b: 1} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(e && f && t);

    ecs_delete(world, e);
    ecs_set_id(world, f, t, sizeof(ReactionAB), &(ReactionAB){7, 1});
    ecs_entity_t fx = ecs_lookup(world, "f.x");
    ecs_entity_t label = ecs_lookup(world, "Label");
    {
        const char **l = ecs_get_id(world, fx, label);
        test_str(l[0], "value 7");
    }
    ecs_remove_id(world, f, t);
    test_assert(ecs_lookup(world, "f.x") == 0);

    ecs_fini(world);
}

void Template_deferred_updates_batched(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { Position: {a, b} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }"
    LINE "f { T: {a: 2, b: 2} }"
    LINE "g { T: {a: 3, b: 3} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(on_position_count, 3);
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    ecs_entity_t g = ecs_lookup(world, "g");
    ecs_entity_t ex = ecs_lookup(world, "e.x");
    ecs_entity_t fx = ecs_lookup(world, "f.x");
    test_assert(t && e && f && g && ex && fx);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set_id(stage_1, e, t, sizeof(ReactionAB), &(ReactionAB){10, 1});
    ecs_set_id(stage_1, f, t, sizeof(ReactionAB), &(ReactionAB){20, 2});
    ecs_set_id(stage_1, e, t, sizeof(ReactionAB), &(ReactionAB){11, 1});
    ecs_delete(stage_1, g);
    ecs_set_id(stage_1, g, t, sizeof(ReactionAB), &(ReactionAB){30, 3});
    test_int(on_position_count, 3);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, g));
    test_uint(ecs_lookup(world, "e.x"), ex);
    test_uint(ecs_lookup(world, "f.x"), fx);
    {
        const Position *p = ecs_get(world, ex, Position);
        test_flt(p->x, 11);
        p = ecs_get(world, fx, Position);
        test_flt(p->x, 20);
    }

    ecs_world_t *stage_2 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set_id(stage_2, e, t, sizeof(ReactionAB), &(ReactionAB){12, 1});
    ecs_merge(stage_2);
    {
        const Position *p = ecs_get(world, ex, Position);
        test_flt(p->x, 12);
    }

    ecs_fini(world);
}

void Template_deferred_update_nested_template(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template Inner {"
    LINE "  prop v: f32 = 0"
    LINE "  leaf { Position: {v, 0} }"
    LINE "}"
    LINE "template Outer {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  child { Inner: {a} }"
    LINE "}"
    LINE "e { Outer: {a: 1, b: 1} }"
    LINE "f { Outer: {a: 2, b: 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t t = ecs_lookup(world, "Outer");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    ecs_entity_t eleaf = ecs_lookup(world, "e.child.leaf");
    ecs_entity_t fleaf = ecs_lookup(world, "f.child.leaf");
    test_assert(t && e && f && eleaf && fleaf);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set_id(stage_1, e, t, sizeof(ReactionAB), &(ReactionAB){10, 1});
    ecs_set_id(stage_1, f, t, sizeof(ReactionAB), &(ReactionAB){20, 2});
    ecs_merge(stage_1);

    test_uint(ecs_lookup(world, "e.child.leaf"), eleaf);
    test_uint(ecs_lookup(world, "f.child.leaf"), fleaf);
    {
        const Position *p = ecs_get(world, eleaf, Position);
        test_flt(p->x, 10);
        p = ecs_get(world, fleaf, Position);
        test_flt(p->x, 20);
    }

    ecs_fini(world);
}

void Template_deferred_update_from_system(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { Position: {a, b} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }"
    LINE "f { T: {a: 2, b: 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(t && e && f);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set_id(stage_1, e, t, sizeof(ReactionAB), &(ReactionAB){5, 1});
    ecs_set_id(stage_1, f, t, sizeof(ReactionAB), &(ReactionAB){6, 2});
    {
        const Position *p = ecs_get(stage_1, ecs_lookup(stage_1, "e.x"), Position);
        test_flt(p->x, 1);
    }
    ecs_merge(stage_1);
    {
        const Position *p = ecs_get(world, ecs_lookup(world, "e.x"), Position);
        test_flt(p->x, 5);
        p = ecs_get(world, ecs_lookup(world, "f.x"), Position);
        test_flt(p->x, 6);
    }

    ecs_fini(world);
}

static int on_pair_count = 0;

static void OnPair(ecs_iter_t *it) {
    on_pair_count += it->count;
}

void Template_pair_on_set_observer_exact(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    on_pair_count = 0;

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { (Rel, Position): {a, b} }"
    LINE "  y { Position: {b, 0} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }";

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(rel, ecs_id(Position)) }},
        .events = { EcsOnSet },
        .callback = OnPair
    });

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    test_assert(e && t && x);
    int32_t after_create = on_pair_count;
    test_assert(after_create >= 1);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 1});
    test_int(on_pair_count, after_create + 1);
    {
        const Position *p = ecs_get_id(world, x, ecs_pair(rel, ecs_id(Position)));
        test_assert(p != NULL);
        test_flt(p->x, 2);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 5});
    test_int(on_pair_count, after_create + 2);

    ecs_fini(world);
}

void Template_pair_on_set_observer_rel_wildcard(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    on_pair_count = 0;

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { (Rel, Position): {a, b} }"
    LINE "  y { Position: {b, 0} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }";

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(rel, EcsWildcard) }},
        .events = { EcsOnSet },
        .callback = OnPair
    });

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    test_assert(e && t && x);
    int32_t after_create = on_pair_count;
    test_assert(after_create >= 1);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 1});
    test_int(on_pair_count, after_create + 1);
    {
        const Position *p = ecs_get_id(world, x, ecs_pair(rel, ecs_id(Position)));
        test_assert(p != NULL);
        test_flt(p->x, 2);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 5});
    test_int(on_pair_count, after_create + 2);

    ecs_fini(world);
}

void Template_pair_on_set_observer_tgt_wildcard(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    on_pair_count = 0;

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { (Rel, Position): {a, b} }"
    LINE "  y { Position: {b, 0} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }";

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, ecs_id(Position)) }},
        .events = { EcsOnSet },
        .callback = OnPair
    });

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    test_assert(e && t && x);
    int32_t after_create = on_pair_count;
    test_assert(after_create >= 1);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 1});
    test_int(on_pair_count, after_create + 1);
    {
        const Position *p = ecs_get_id(world, x, ecs_pair(rel, ecs_id(Position)));
        test_assert(p != NULL);
        test_flt(p->x, 2);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 5});
    test_int(on_pair_count, after_create + 2);

    ecs_fini(world);
}

void Template_pair_on_set_observer_wildcard_pair(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    on_pair_count = 0;

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { (Rel, Position): {a, b} }"
    LINE "  y { Position: {b, 0} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }";

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, EcsWildcard) }},
        .events = { EcsOnSet },
        .callback = OnPair
    });

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t x = ecs_lookup(world, "e.x");
    test_assert(e && t && x);
    int32_t after_create = on_pair_count;
    test_assert(after_create >= 1);

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 1});
    test_int(on_pair_count, after_create + 1);
    {
        const Position *p = ecs_get_id(world, x, ecs_pair(rel, ecs_id(Position)));
        test_assert(p != NULL);
        test_flt(p->x, 2);
    }

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 5});
    test_int(on_pair_count, after_create + 2);

    ecs_fini(world);
}

void Template_component_on_set_observer_any(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    on_position_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnPosition
    });

    on_pair_count = 0;

    const char *expr =
    HEAD "template T {"
    LINE "  prop a: f32 = 0"
    LINE "  prop b: f32 = 0"
    LINE "  x { Position: {a, b} }"
    LINE "}"
    LINE "e { T: {a: 1, b: 1} }";

    ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = { EcsOnSet },
        .callback = OnPair
    });

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(e && t);
    int32_t after_create = on_pair_count;

    ecs_set_id(world, e, t, sizeof(ReactionAB), &(ReactionAB){2, 1});
    test_assert(on_pair_count > after_create);

    ecs_fini(world);
}

void Template_prop_as_isa_pair_target(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "prefab Concrete {}"
    LINE "prefab Brick {}"
    LINE "template Building {"
    LINE "  prop wall: entity = Concrete"
    LINE "  mass { (IsA, wall) }"
    LINE "}"
    LINE "Building b(wall: Brick)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t concrete = ecs_lookup(world, "Concrete");
    ecs_entity_t brick = ecs_lookup(world, "Brick");
    ecs_entity_t mass = ecs_lookup(world, "b.mass");
    test_assert(concrete != 0);
    test_assert(brick != 0);
    test_assert(mass != 0);

    test_assert(ecs_has_pair(world, mass, EcsIsA, brick));
    test_assert(!ecs_has_pair(world, mass, EcsIsA, concrete));

    ecs_fini(world);
}

void Template_prop_as_pair_target(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    const char *expr =
    HEAD "Concrete {}"
    LINE "Brick {}"
    LINE "template Building {"
    LINE "  prop wall: entity = Concrete"
    LINE "  mass { (Rel, wall) }"
    LINE "}"
    LINE "Building b(wall: Brick)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t concrete = ecs_lookup(world, "Concrete");
    ecs_entity_t brick = ecs_lookup(world, "Brick");
    ecs_entity_t mass = ecs_lookup(world, "b.mass");
    test_assert(concrete != 0);
    test_assert(brick != 0);
    test_assert(mass != 0);

    test_assert(ecs_has_pair(world, mass, Rel, brick));
    test_assert(!ecs_has_pair(world, mass, Rel, concrete));

    ecs_fini(world);
}

void Template_prop_as_pair_target_update(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "prefab Concrete {}"
    LINE "prefab Brick {}"
    LINE "template Building {"
    LINE "  prop wall: entity = Concrete"
    LINE "  mass { (IsA, wall) }"
    LINE "}"
    LINE "Building b(wall: Brick)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t concrete = ecs_lookup(world, "Concrete");
    ecs_entity_t brick = ecs_lookup(world, "Brick");
    ecs_entity_t mass = ecs_lookup(world, "b.mass");
    test_assert(concrete != 0);
    test_assert(brick != 0);
    test_assert(mass != 0);

    test_assert(ecs_has_pair(world, mass, EcsIsA, brick));
    test_assert(!ecs_has_pair(world, mass, EcsIsA, concrete));

    test_assert(ecs_script_run_w_desc(world, NULL,
        "b { Building: {wall: Concrete} }", &ir_desc, NULL) == 0);

    mass = ecs_lookup(world, "b.mass");
    test_assert(mass != 0);
    test_assert(ecs_has_pair(world, mass, EcsIsA, concrete));
    test_assert(!ecs_has_pair(world, mass, EcsIsA, brick));

    ecs_fini(world);
}

void Template_prop_as_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Concrete {}"
    LINE "Brick {}"
    LINE "template Building {"
    LINE "  prop wall: entity = Concrete"
    LINE "  mass { wall }"
    LINE "}"
    LINE "Building b(wall: Brick)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t concrete = ecs_lookup(world, "Concrete");
    ecs_entity_t brick = ecs_lookup(world, "Brick");
    ecs_entity_t mass = ecs_lookup(world, "b.mass");
    test_assert(concrete != 0);
    test_assert(brick != 0);
    test_assert(mass != 0);

    test_assert(ecs_has_id(world, mass, brick));
    test_assert(!ecs_has_id(world, mass, concrete));

    ecs_fini(world);
}

void Template_instance_w_props_scope_same_line(void) {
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
    HEAD "template Building {"
    LINE "  prop stories: i32 = 1"
    LINE "}"
    LINE "Building x(stories: 3) {"
    LINE "  Position: {1, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Template_instance_w_props_scope_newline(void) {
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
    HEAD "template Building {"
    LINE "  prop stories: i32 = 1"
    LINE "}"
    LINE "Building x(stories: 3)"
    LINE "{"
    LINE "  Position: {1, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Template_instance_wo_props_scope_newline(void) {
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
    HEAD "template Building {"
    LINE "  prop stories: i32 = 1"
    LINE "}"
    LINE "Building x"
    LINE "{"
    LINE "  Position: {1, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);

    const Position *p = ecs_get(world, x, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Template_anonymous_instance_w_props_scope_newline(void) {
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
    HEAD "template Building {"
    LINE "  prop stories: i32 = 1"
    LINE "}"
    LINE "Building(stories: 3)"
    LINE "{"
    LINE "  Position: {1, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t building = ecs_lookup(world, "Building");
    test_assert(building != 0);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ building }, { ecs_id(Position) }}
    });

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 1);
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_int(p[i].x, 1);
            test_int(p[i].y, 2);
            count ++;
        }
    }

    test_int(count, 1);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Template_manual_instantiation(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t t = ecs_entity(world, { .name = "T" });
    ecs_add_id(world, t, EcsScriptTemplateManual);
    test_int(ecs_script_run_w_desc(world, NULL,
        "template T { prop x: i32 = 10\n child { Position: {x, 20} } }\n"
        "a { T: {x: 30} }\nb { T: {x: 40} }", &ir_desc, NULL), 0);
    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(!ecs_lookup(world, "a.child"));
    test_assert(ecs_has_pair(world, a, EcsScriptTemplatePending, t));
    test_int(ecs_script_template_update(world, a, t), 0);
    test_assert(!ecs_has_pair(world, a, EcsScriptTemplatePending, t));
    const Position *p = ecs_get(world, ecs_lookup(world, "a.child"), Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_assert(!ecs_lookup(world, "b.child"));
    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_set_id(stage_1, b, t, sizeof(ecs_i32_t), &(ecs_i32_t){50});
    ecs_merge(stage_1);
    test_assert(!ecs_lookup(world, "b.child"));
    test_int(ecs_script_template_update(world, b, t), 0);
    p = ecs_get(world, ecs_lookup(world, "b.child"), Position);
    test_int(p->x, 50);
    ecs_fini(world);
}

void Template_manual_update_and_remove(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    test_int(ecs_script_run_w_desc(world, NULL,
        "template T { prop name: string = \"first\"\n \"{name}\" { Position: {10, 20} } }",
        &ir_desc, NULL), 0);
    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_add_id(world, t, EcsScriptTemplateManual);
    test_int(ecs_script_run_w_desc(world, NULL,
        "a { T: {name: \"before\"} }", &ir_desc, NULL), 0);
    ecs_entity_t a = ecs_lookup(world, "a");
    test_int(ecs_script_run_w_desc(world, NULL,
        "a { T: {name: \"after\"} }", &ir_desc, NULL), 0);
    test_int(ecs_script_template_update(world, a, t), 0);
    test_assert(ecs_lookup(world, "a.after"));
    test_assert(!ecs_lookup(world, "a.before"));
    test_int(ecs_script_run_w_desc(world, NULL,
        "a { T: {name: \"last\"} }", &ir_desc, NULL), 0);
    test_assert(ecs_lookup(world, "a.after"));
    test_assert(ecs_has_pair(world, a, EcsScriptTemplatePending, t));
    test_int(ecs_script_template_update(world, a, t), 0);
    test_assert(ecs_lookup(world, "a.last"));
    test_assert(!ecs_lookup(world, "a.after"));
    ecs_modified_id(world, a, t);
    ecs_remove_id(world, a, t);
    test_assert(!ecs_has_pair(world, a, EcsScriptTemplatePending, t));
    test_assert(!ecs_lookup(world, "a.last"));
    test_int(ecs_script_template_update(world, a, t), -1);
    ecs_fini(world);
}

void Template_manual_managed_script_clear(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t t = ecs_entity(world, { .name = "T" });
    ecs_add_id(world, t, EcsScriptTemplateManual);
    ecs_entity_t script = ecs_script(world, {
        .code = "template T { child { Position: {10, 20} } }\na { T }\nb { T }",
        .ir = ir_enabled
    });
    test_assert(script != 0);
    ecs_entity_t a = ecs_lookup(world, "a");
    test_int(ecs_script_template_update(world, a, t), 0);
    test_assert(ecs_lookup(world, "a.child"));
    ecs_script_clear(world, script, 0);
    test_assert(!ecs_lookup(world, "a"));
    test_assert(!ecs_lookup(world, "a.child"));
    test_assert(!ecs_lookup(world, "b"));
    ecs_fini(world);
}

void Template_template_w_props_as_tag(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Brick {"
    LINE "  prop height: f32 = 5"
    LINE "  Position: {0, $height}"
    LINE "  child { Position: {1, $height} }"
    LINE "}"
    LINE "template NoProp {"
    LINE "  Position: {2, 2}"
    LINE "}"
    LINE "x { Brick }"
    LINE "y { NoProp }"
    LINE "z { Brick: {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, brick));
    const float *xv = ecs_get_id(world, x, brick);
    test_assert(xv != NULL);
    test_flt(*xv, 5);

    ecs_entity_t e = ecs_lookup(world, "x");
    test_assert(e != 0);
    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 5);

    e = ecs_lookup(world, "x.child");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    e = ecs_lookup(world, "y");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 2);
    test_flt(p->y, 2);

    e = ecs_lookup(world, "z");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 5);

    e = ecs_lookup(world, "z.child");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    ecs_fini(world);
}

void Template_template_w_props_as_tag_from_c(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Brick {"
    LINE "  prop height: f32 = 5"
    LINE "  Position: {0, $height}"
    LINE "  child { Position: {1, $height} }"
    LINE "}"
    LINE "template NoProp {"
    LINE "  Position: {2, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, brick);

    ecs_entity_t inst = ecs_lookup(world, "e");
    test_assert(inst != 0);
    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 5);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    ecs_fini(world);
}

void Template_template_w_props_as_tag_from_c_deferred(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Brick {"
    LINE "  prop height: f32 = 5"
    LINE "  Position: {0, $height}"
    LINE "  child { Position: {1, $height} }"
    LINE "}"
    LINE "template NoProp {"
    LINE "  Position: {2, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, e, brick);
    ecs_merge(stage_1);

    ecs_entity_t inst = ecs_lookup(world, "e");
    test_assert(inst != 0);
    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 5);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    ecs_fini(world);
}

void Template_template_w_props_add_twice(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Brick {"
    LINE "  prop height: f32 = 5"
    LINE "  Position: {0, $height}"
    LINE "  child { Position: {1, $height} }"
    LINE "}"
    LINE "template NoProp {"
    LINE "  Position: {2, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(brick != 0);
    test_assert(position != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, brick);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    Position marker = {42, 42};
    ecs_set_id(world, child, position, sizeof(Position), &marker);

    ecs_add_id(world, e, brick);

    ecs_entity_t inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    ecs_entity_t pos_id = ecs_lookup(world, "Position");
    test_assert(pos_id != 0);
    const Position *p = ecs_get_id(world, inst, pos_id);
    test_assert(p != NULL);
    test_flt(p->x, 42);
    test_flt(p->y, 42);

    test_assert(ecs_lookup(world, "e.child") == child);

    ecs_fini(world);
}

void Template_template_w_props_add_then_set(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Brick {"
    LINE "  prop height: f32 = 5"
    LINE "  Position: {0, $height}"
    LINE "  child { Position: {1, $height} }"
    LINE "}"
    LINE "template NoProp {"
    LINE "  Position: {2, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, brick);

    ecs_entity_t inst = ecs_lookup(world, "e");
    test_assert(inst != 0);
    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 5);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);

    float height = 10;
    ecs_set_id(world, e, brick, sizeof(float), &height);

    inst = ecs_lookup(world, "e");
    test_assert(inst != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 10);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 10);

    test_assert(ecs_lookup(world, "e.child") == child);

    ecs_fini(world);
}

void Template_template_w_props_set_after_add_deferred(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "template Brick {"
    LINE "  prop height: f32 = 5"
    LINE "  Position: {0, $height}"
    LINE "  child { Position: {1, $height} }"
    LINE "}"
    LINE "template NoProp {"
    LINE "  Position: {2, 2}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    float height = 10;

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, e, brick);
    ecs_set_id(stage_1, e, brick, sizeof(float), &height);
    ecs_merge(stage_1);

    ecs_entity_t inst = ecs_lookup(world, "e");
    test_assert(inst != 0);
    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 10);

    inst = ecs_lookup(world, "e.child");
    test_assert(inst != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, inst, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 10);

    ecs_fini(world);
}

typedef struct {
    float x, y;
} Vec2Value;

static int deferred_instantiate_count = 0;
static int deferred_error_count = 0;

static void deferred_instantiate_observer(ecs_iter_t *it) {
    deferred_instantiate_count += it->count;
}

static void deferred_error_log_callback(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)file;
    (void)line;
    (void)msg;
    if (level <= -3) {
        deferred_error_count ++;
    }
}

void Template_template_w_vector_prop_set_deferred(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "template Roof {"
        LINE "  prop footprint: vecVec2 = [{1, 2}]"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template FlatRoof {"
        LINE "  prop footprint: vecVec2 = []"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_entity_t roof = ecs_lookup(world, "Roof");
    ecs_entity_t flat_roof = ecs_lookup(world, "FlatRoof");
    test_assert(roof != 0);
    test_assert(flat_roof != 0);

    ecs_vec_t footprint, flat_footprint;

    ecs_vec_init_t(NULL, &footprint, Vec2Value, 3);
    ecs_vec_set_count_t(NULL, &footprint, Vec2Value, 3);
    Vec2Value *elems = ecs_vec_first_t(&footprint, Vec2Value);
    elems[0] = (Vec2Value){0, 0};
    elems[1] = (Vec2Value){0, 10};
    elems[2] = (Vec2Value){10, 10};

    ecs_vec_init_t(NULL, &flat_footprint, Vec2Value, 3);
    ecs_vec_set_count_t(NULL, &flat_footprint, Vec2Value, 3);
    elems = ecs_vec_first_t(&flat_footprint, Vec2Value);
    elems[0] = (Vec2Value){0, 0};
    elems[1] = (Vec2Value){0, 10};
    elems[2] = (Vec2Value){10, 10};

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_entity_t a = ecs_entity(stage_1, { .name = "a" });
    ecs_entity_t b = ecs_entity(stage_1, { .name = "b" });
    ecs_set_id(stage_1, a, roof, sizeof(ecs_vec_t), &footprint);
    ecs_set_id(stage_1, b, flat_roof, sizeof(ecs_vec_t), &flat_footprint);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 2);

    ecs_entity_t e = ecs_lookup(world, "a");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    e = ecs_lookup(world, "b");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    ecs_vec_fini_t(NULL, &footprint, Vec2Value);
    ecs_vec_fini_t(NULL, &flat_footprint, Vec2Value);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_w_vector_prop_add_set_deferred(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "template Roof {"
        LINE "  prop footprint: vecVec2 = [{1, 2}]"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template FlatRoof {"
        LINE "  prop footprint: vecVec2 = []"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_entity_t roof = ecs_lookup(world, "Roof");
    ecs_entity_t flat_roof = ecs_lookup(world, "FlatRoof");
    test_assert(roof != 0);
    test_assert(flat_roof != 0);

    ecs_vec_t footprint, flat_footprint;

    ecs_vec_init_t(NULL, &footprint, Vec2Value, 3);
    ecs_vec_set_count_t(NULL, &footprint, Vec2Value, 3);
    Vec2Value *elems = ecs_vec_first_t(&footprint, Vec2Value);
    elems[0] = (Vec2Value){0, 0};
    elems[1] = (Vec2Value){0, 10};
    elems[2] = (Vec2Value){10, 10};

    ecs_vec_init_t(NULL, &flat_footprint, Vec2Value, 3);
    ecs_vec_set_count_t(NULL, &flat_footprint, Vec2Value, 3);
    elems = ecs_vec_first_t(&flat_footprint, Vec2Value);
    elems[0] = (Vec2Value){0, 0};
    elems[1] = (Vec2Value){0, 10};
    elems[2] = (Vec2Value){10, 10};

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, a, roof);
    ecs_set_id(stage_1, a, roof, sizeof(ecs_vec_t), &footprint);
    ecs_add_id(stage_1, b, flat_roof);
    ecs_set_id(stage_1, b, flat_roof, sizeof(ecs_vec_t), &flat_footprint);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 2);

    ecs_entity_t e = ecs_lookup(world, "a");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    e = ecs_lookup(world, "b");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    ecs_vec_fini_t(NULL, &footprint, Vec2Value);
    ecs_vec_fini_t(NULL, &flat_footprint, Vec2Value);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_w_vector_prop_script_kind_deferred(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "template Roof {"
        LINE "  prop footprint: vecVec2 = [{1, 2}]"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template FlatRoof {"
        LINE "  prop footprint: vecVec2 = []"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "Roof a(footprint: [{0,0},{0,10},{10,10}])"
        LINE "FlatRoof b(footprint: [{0,0},{0,10},{10,10}])",
        &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 2);

    ecs_entity_t e = ecs_lookup(world, "a");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    e = ecs_lookup(world, "b");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    ecs_entity_t roof = ecs_lookup(world, "Roof");
    ecs_entity_t flat_roof = ecs_lookup(world, "FlatRoof");
    test_assert(roof != 0);
    test_assert(flat_roof != 0);

    ecs_vec_t footprint, flat_footprint;

    ecs_vec_init_t(NULL, &footprint, Vec2Value, 2);
    ecs_vec_set_count_t(NULL, &footprint, Vec2Value, 2);
    Vec2Value *elems = ecs_vec_first_t(&footprint, Vec2Value);
    elems[0] = (Vec2Value){5, 6};
    elems[1] = (Vec2Value){7, 8};

    ecs_vec_init_t(NULL, &flat_footprint, Vec2Value, 2);
    ecs_vec_set_count_t(NULL, &flat_footprint, Vec2Value, 2);
    elems = ecs_vec_first_t(&flat_footprint, Vec2Value);
    elems[0] = (Vec2Value){9, 10};
    elems[1] = (Vec2Value){11, 12};

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_set_id(stage_1, ecs_lookup(world, "a"), roof,
        sizeof(ecs_vec_t), &footprint);
    ecs_set_id(stage_1, ecs_lookup(world, "b"), flat_roof,
        sizeof(ecs_vec_t), &flat_footprint);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);

    p = ecs_get_id(world, ecs_lookup(world, "a"), position);
    test_assert(p != NULL);
    test_flt(p->x, 5);
    test_flt(p->y, 6);

    p = ecs_get_id(world, ecs_lookup(world, "b"), position);
    test_assert(p != NULL);
    test_flt(p->x, 9);
    test_flt(p->y, 10);

    ecs_vec_fini_t(NULL, &footprint, Vec2Value);
    ecs_vec_fini_t(NULL, &flat_footprint, Vec2Value);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_w_vector_prop_script_component_deferred(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "template Roof {"
        LINE "  prop footprint: vecVec2 = [{1, 2}]"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template FlatRoof {"
        LINE "  prop footprint: vecVec2 = []"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "a { Roof: {footprint: [{0,0},{0,10},{10,10}]} }"
        LINE "b { FlatRoof: {footprint: [{0,0},{0,10},{10,10}]} }",
        &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 2);

    ecs_entity_t e = ecs_lookup(world, "a");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    e = ecs_lookup(world, "b");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 0);

    ecs_entity_t roof = ecs_lookup(world, "Roof");
    ecs_entity_t flat_roof = ecs_lookup(world, "FlatRoof");
    test_assert(roof != 0);
    test_assert(flat_roof != 0);

    ecs_vec_t footprint, flat_footprint;

    ecs_vec_init_t(NULL, &footprint, Vec2Value, 2);
    ecs_vec_set_count_t(NULL, &footprint, Vec2Value, 2);
    Vec2Value *elems = ecs_vec_first_t(&footprint, Vec2Value);
    elems[0] = (Vec2Value){5, 6};
    elems[1] = (Vec2Value){7, 8};

    ecs_vec_init_t(NULL, &flat_footprint, Vec2Value, 2);
    ecs_vec_set_count_t(NULL, &flat_footprint, Vec2Value, 2);
    elems = ecs_vec_first_t(&flat_footprint, Vec2Value);
    elems[0] = (Vec2Value){9, 10};
    elems[1] = (Vec2Value){11, 12};

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_set_id(stage_1, ecs_lookup(world, "a"), roof,
        sizeof(ecs_vec_t), &footprint);
    ecs_set_id(stage_1, ecs_lookup(world, "b"), flat_roof,
        sizeof(ecs_vec_t), &flat_footprint);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);

    p = ecs_get_id(world, ecs_lookup(world, "a"), position);
    test_assert(p != NULL);
    test_flt(p->x, 5);
    test_flt(p->y, 6);

    p = ecs_get_id(world, ecs_lookup(world, "b"), position);
    test_assert(p != NULL);
    test_flt(p->x, 9);
    test_flt(p->y, 10);

    ecs_vec_fini_t(NULL, &footprint, Vec2Value);
    ecs_vec_fini_t(NULL, &flat_footprint, Vec2Value);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_add_deferred_instantiates_once(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "template Roof {"
        LINE "  prop footprint: vecVec2 = [{1, 2}]"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template FlatRoof {"
        LINE "  prop footprint: vecVec2 = []"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t a = ecs_entity(world, { .name = "a" });

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, a, brick);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "a");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_add_remove_deferred_no_instantiate(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "template Roof {"
        LINE "  prop footprint: vecVec2 = [{1, 2}]"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template FlatRoof {"
        LINE "  prop footprint: vecVec2 = []"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_entity_t brick = ecs_lookup(world, "Brick");
    test_assert(brick != 0);

    ecs_entity_t a = ecs_entity(world, { .name = "a" });

    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, a, brick);
    ecs_remove_id(stage_1, a, brick);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 0);
    test_assert(!ecs_has_id(world, a, brick));

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_in_scope_instantiates_once(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template FlatRoofProbe {"
        LINE "  FlatRoof: {footprint: [{10, 20}, {30, 40}]}"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "probe { FlatRoofProbe: {} }", &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 20);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_in_scope_instantiates_once_deferred(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template FlatRoofProbe {"
        LINE "  FlatRoof: {footprint: [{10, 20}, {30, 40}]}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t probe_template = ecs_lookup(world, "FlatRoofProbe");
    test_assert(probe_template != 0);

    ecs_entity_t probe = ecs_entity(world, { .name = "probe" });
    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, probe, probe_template);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 20);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_w_prop_in_scope_instantiates_once(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template BrickProbe {"
        LINE "  Brick: {height: 7}"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "probe { BrickProbe: {} }", &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 7);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_as_tag_in_scope_instantiates_once(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template BrickTagProbe {"
        LINE "  Brick"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "probe { BrickTagProbe: {} }", &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 5);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_interface_prop_in_scope_instantiates_once(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template Building {"
        LINE "  prop roof: value(Roof) = FlatRoof"
        LINE "  roof { roof: {footprint: [{10, 20}, {30, 40}]} }"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template BuildingProbe {"
        LINE "  Building: {roof: FlatRoof}"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "probe { BuildingProbe: {} }", &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe.roof");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 20);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_interface_prop_in_scope_instantiates_once_deferred(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template Building {"
        LINE "  prop roof: value(Roof) = FlatRoof"
        LINE "  roof { roof: {footprint: [{10, 20}, {30, 40}]} }"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template BuildingProbe {"
        LINE "  Building: {roof: FlatRoof}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t probe_template = ecs_lookup(world, "BuildingProbe");
    test_assert(probe_template != 0);

    ecs_entity_t probe = ecs_entity(world, { .name = "probe" });
    ecs_world_t *stage_1 = ecs_get_stage(world, 0);
    ecs_add_id(stage_1, probe, probe_template);
    ecs_merge(stage_1);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe.roof");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 20);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_template_vector_interface_prop_in_scope_instantiates_once(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = deferred_error_log_callback;
    ecs_os_set_api(&os_api);
    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vec2 = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Vec2" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "vecVec2" }),
        .type = vec2
    });

    test_assert(ecs_script_run_w_desc(
        world, NULL,
        HEAD "struct Position(x: f32, y: f32)"
        LINE "struct Roof(footprint: vecVec2)"
        LINE "template FlatRoof : Roof {"
        LINE "  Position: {footprint[0].x, footprint[0].y}"
        LINE "}"
        LINE "template Brick {"
        LINE "  prop height: f32 = 5"
        LINE "  Position: {1, $height}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_observer(world, {
        .query.terms = {{ .id = position }},
        .events = { EcsOnSet },
        .callback = deferred_instantiate_observer
    });

    deferred_instantiate_count = 0;
    deferred_error_count = 0;

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template Building {"
        LINE "  prop roofs: value(Roof)[] = [FlatRoof]"
        LINE "  roof { roofs[0]: {footprint: [{10, 20}, {30, 40}]} }"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "template BuildingProbe {"
        LINE "  Building: {roofs: [FlatRoof]}"
        LINE "}", &ir_desc, NULL) == 0);

    test_assert(ecs_script_run_w_desc(world, NULL,
        HEAD "probe { BuildingProbe: {} }", &ir_desc, NULL) == 0);

    test_int(deferred_error_count, 0);
    test_int(deferred_instantiate_count, 1);

    ecs_entity_t e = ecs_lookup(world, "probe.roof");
    test_assert(e != 0);
    position = ecs_lookup(world, "Position");
    test_assert(position != 0);
    const Position *p = ecs_get_id(world, e, position);
    test_assert(p != NULL);
    test_flt(p->x, 10);
    test_flt(p->y, 20);

    ecs_fini(world);
    ecs_os_set_api_defaults();
}

void Template_for_entity_w_child_w_template(void) {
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
    HEAD "template T { Position: {1, 2} }"
    LINE "for i in 0..3 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, 0}"
    LINE "    child { Position: {0, i} }"
    LINE "  }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_0");
    test_assert(e != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const float *ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_0.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_1");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 1);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_1.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 1);

    e = ecs_lookup(world, "e_2");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 2);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_2.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 2);

    ecs_fini(world);
}

void Template_for_entity_w_child_w_template_after(void) {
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
    HEAD "for i in 0..3 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, 0}"
    LINE "    child { Position: {0, i} }"
    LINE "  }"
    LINE "}"
    LINE "template T { Position: {1, 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_0");
    test_assert(e != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const float *ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_0.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_1");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 1);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_1.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 1);

    e = ecs_lookup(world, "e_2");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 2);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_2.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 2);

    ecs_fini(world);
}

void Template_for_entity_w_named_child_w_template_after(void) {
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
    HEAD "for i in 0..3 {"
    LINE "  \"e_{i}\" {"
    LINE "    Position: {i, 0}"
    LINE "    \"c_{i}\" { Position: {0, i} }"
    LINE "  }"
    LINE "}"
    LINE "template T { Position: {1, 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e_0");
    test_assert(e != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const float *ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_0.c_0");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_1");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 1);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_1.c_1");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 1);

    e = ecs_lookup(world, "e_2");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 2);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "e_2.c_2");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 2);

    ecs_fini(world);
}

void Template_for_entity_w_child_in_scope_w_template_after(void) {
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
    HEAD "grp {"
    LINE "  for i in 0..3 {"
    LINE "    \"e_{i}\" {"
    LINE "      Position: {i, 0}"
    LINE "      child { Position: {0, i} }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "template T { Position: {1, 2} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "grp.e_0");
    test_assert(e != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const float *ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_0.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_1");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 1);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_1.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 1);

    e = ecs_lookup(world, "grp.e_2");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 2);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_2.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 2);

    ecs_fini(world);
}

void Template_for_entity_w_child_in_template_w_template_after(void) {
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
    HEAD "template T {"
    LINE "  for i in 0..3 {"
    LINE "    \"e_{i}\" {"
    LINE "      Position: {i, 0}"
    LINE "      child { Position: {0, i} }"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "template U { Position: {9, 9} }"
    LINE "grp { T: {} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "grp.e_0");
    test_assert(e != 0);
    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const float *ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_0.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_1");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 1);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_1.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 1);

    e = ecs_lookup(world, "grp.e_2");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 2);
    test_flt(ptr[1], 0);

    e = ecs_lookup(world, "grp.e_2.child");
    test_assert(e != 0);
    pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    ptr = ecs_get_id(world, e, pos);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 0);
    test_flt(ptr[1], 2);

    ecs_fini(world);
}

static void template_add_to_other_entity(ecs_iter_t *it) {
    ecs_entity_t target = *(ecs_entity_t*)it->ctx;
    if (it->entities[0] != target) {
        ecs_add_id(it->stage, target, ecs_field_id(it, 0));
    }
}

void Template_on_add_instantiates_other_entity(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run_w_desc(
        world, NULL, "template T { child {} }", &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t target = ecs_entity(world, { .name = "b" });
    ecs_observer(world, {
        .query.terms = {{ .id = t }},
        .events = { EcsOnAdd },
        .callback = template_add_to_other_entity,
        .ctx = &target
    });

    test_int(ecs_script_run_w_desc(
        world, NULL, "T a()", &ir_desc, NULL), 0);
    test_assert(ecs_lookup(world, "a.child") != 0);
    test_assert(ecs_has_id(world, target, t));
    test_assert(ecs_lookup(world, "b.child") != 0);

    ecs_fini(world);
}

void Template_on_add_instantiates_other_entity_w_props(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run_w_desc(
        world, NULL, "template T { prop n: i32 = 10\n child {} }", &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t target = ecs_entity(world, { .name = "b" });
    ecs_observer(world, {
        .query.terms = {{ .id = t }},
        .events = { EcsOnAdd },
        .callback = template_add_to_other_entity,
        .ctx = &target
    });

    test_int(ecs_script_run_w_desc(
        world, NULL, "T a(n: 20)", &ir_desc, NULL), 0);
    test_assert(ecs_lookup(world, "a.child") != 0);
    test_assert(ecs_has_id(world, target, t));
    test_assert(ecs_lookup(world, "b.child") != 0);

    ecs_fini(world);
}

void Template_on_add_instantiates_other_entity_in_scope(void) {
    ecs_world_t *world = ecs_init();
    test_int(ecs_script_run_w_desc(
        world, NULL, "template T { prop n: i32 = 10\n child {} }\n"
            "template Outer { T: {n: 20} }", &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t target = ecs_entity(world, { .name = "b" });
    ecs_observer(world, {
        .query.terms = {{ .id = t }},
        .events = { EcsOnAdd },
        .callback = template_add_to_other_entity,
        .ctx = &target
    });

    test_int(ecs_script_run_w_desc(
        world, NULL, "Outer a()", &ir_desc, NULL), 0);
    test_assert(ecs_lookup(world, "a.child") != 0);
    test_assert(ecs_has_id(world, target, t));
    test_assert(ecs_lookup(world, "b.child") != 0);

    ecs_fini(world);
}

void Template_typed_prop_single_line(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Tree { prop height: f32 = 10 }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 1);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));

    ecs_fini(world);
}

void Template_typed_prop_w_semicolon(void) {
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
    HEAD "template Tree {"
    LINE "  prop height: f32 = 10; Position: {height, 20}"
    LINE "}"
    LINE "Tree t";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "t");
    test_assert(t != 0);

    const Position *p = ecs_get(world, t, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Template_typed_prop_w_trailing_comment(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Tree {"
    LINE "  prop height: f32 = 10 // comment"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    test_assert(tree != 0);

    const EcsStruct *st = ecs_get(world, tree, EcsStruct);
    test_assert(st != NULL);
    test_int(st->members.count, 1);
    test_str(ecs_vec_get_t(&st->members, ecs_member_t, 0)->name, "height");
    test_uint(ecs_vec_get_t(&st->members, ecs_member_t, 0)->type, ecs_id(ecs_f32_t));

    ecs_fini(world);
}

static int redefine_set_count = 0;
static ecs_entity_t redefine_inst = 0;

static void RedefineOnSetPosition(ecs_iter_t *it) {
    for (int i = 0; i < it->count; i ++) {
        if (it->entities[i] == redefine_inst) {
            redefine_set_count ++;
        }
    }
}

void Template_redefine_w_ref_observer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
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

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = RedefineOnSetPosition
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Mass, {10});

    const char *expr =
    HEAD "template Bar {"
    LINE "  Position: {e[Mass].value, 0}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, "s1", expr, &ir_desc, NULL) == 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    redefine_inst = ecs_new(world);
    ecs_add_id(world, redefine_inst, bar);

    test_assert(ecs_script_run_w_desc(world, "s2", expr, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, "s3", expr, &ir_desc, NULL) == 0);

    {
        const Position *p = ecs_get(world, redefine_inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    redefine_set_count = 0;
    ecs_set(world, e, Mass, {20});
    test_int(redefine_set_count, 1);

    {
        const Position *p = ecs_get(world, redefine_inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 20);
    }

    ecs_fini(world);
}

void Template_redefine_w_ref_observer_add_remove_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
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

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Mass, {10});

    const char *expr =
    HEAD "template Bar {"
    LINE "  Position: {e[Mass].value, 0}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, "s1", expr, &ir_desc, NULL) == 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t inst_1 = ecs_new(world);
    ecs_add_id(world, inst_1, bar);

    test_assert(ecs_script_run_w_desc(world, "s2", expr, &ir_desc, NULL) == 0);

    ecs_entity_t inst_2 = ecs_new(world);
    ecs_add_id(world, inst_2, bar);
    ecs_remove_id(world, inst_2, bar);

    ecs_set(world, e, Mass, {20});

    const Position *p = ecs_get(world, inst_1, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    ecs_fini(world);
}

void Template_for_removed_component_is_reapplied(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {{ "value", ecs_id(ecs_string_t) }}
    });

    const char *expr =
        HEAD "template T {"
        LINE "  prop x: i32 = 0"
        LINE "  for i in 0..1 {"
        LINE "    \"c{i}\" {"
        LINE "      Text: {\"hello\"}"
        LINE "      \"child_{x}\" {}"
        LINE "    }"
        LINE "  }"
        LINE "}"
        LINE "T e()";
    test_int(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL), 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t c = ecs_lookup(world, "e.c0");
    test_assert(c != 0);
    test_assert(ecs_has_id(world, c, text));

    ecs_remove_id(world, c, text);
    ecs_set_id(world, e, t, sizeof(int32_t), &(int32_t){ 1 });
    test_assert(ecs_lookup(world, "e.c0.child_1") != 0);

    char *const *value = ecs_get_id(world, c, text);
    test_assert(value != NULL);
    test_str(*value, "hello");

    ecs_fini(world);
}

void Template_redefine_w_conditional_existing_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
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

    test_assert(ecs_script_run_w_desc(world, "s1",
        HEAD "template Bar {"
        LINE "  prop v: i32 = 0"
        LINE "  Position: {1, 2}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(bar != 0);

    ecs_entity_t old = ecs_new(world);
    ecs_add_id(world, old, bar);

    test_assert(ecs_script_run_w_desc(world, "s2",
        HEAD "template Bar {"
        LINE "  prop v: i32 = 0"
        LINE "  if v == 1 {"
        LINE "    Mass: {3}"
        LINE "  }"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_entity_t fresh = ecs_new(world);
    ecs_add_id(world, fresh, bar);

    ecs_set_id(world, old, bar, sizeof(int32_t), &(int32_t){1});
    ecs_set_id(world, fresh, bar, sizeof(int32_t), &(int32_t){1});
    test_assert(ecs_has(world, old, Mass));
    test_assert(ecs_has(world, fresh, Mass));

    ecs_set_id(world, old, bar, sizeof(int32_t), &(int32_t){0});
    ecs_set_id(world, fresh, bar, sizeof(int32_t), &(int32_t){0});
    test_assert(!ecs_has(world, fresh, Mass));
    test_assert(!ecs_has(world, old, Mass));

    ecs_fini(world);
}

void Template_manual_derived_base_ref_change(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Mass, {10});

    test_int(ecs_script_run_w_desc(world, NULL,
        HEAD "template Base {"
        LINE "  Position: {e[Mass].value, 0}"
        LINE "}"
        LINE "template Derived : Base {}", &ir_desc, NULL), 0);

    ecs_entity_t derived = ecs_lookup(world, "Derived");
    test_assert(derived != 0);
    ecs_add_id(world, derived, EcsScriptTemplateManual);

    ecs_entity_t inst = ecs_new(world);
    ecs_add_id(world, inst, derived);
    test_assert(ecs_has_pair(world, inst, EcsScriptTemplatePending, derived));
    test_assert(!ecs_has(world, inst, Position));

    test_int(ecs_script_template_update(world, inst, derived), 0);
    test_assert(!ecs_has_pair(world, inst, EcsScriptTemplatePending, EcsWildcard));
    {
        const Position *p = ecs_get(world, inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    ecs_set(world, e, Mass, {20});
    test_assert(ecs_has_pair(world, inst, EcsScriptTemplatePending, derived));
    {
        const Position *p = ecs_get(world, inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    test_int(ecs_script_template_update(world, inst, derived), 0);
    test_assert(!ecs_has_pair(world, inst, EcsScriptTemplatePending, EcsWildcard));
    {
        const Position *p = ecs_get(world, inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 20);
    }

    ecs_fini(world);
}

void Template_manual_base_derived_base_ref_change(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Mass, {10});

    test_int(ecs_script_run_w_desc(world, NULL,
        HEAD "template Base {"
        LINE "  Position: {e[Mass].value, 0}"
        LINE "}"
        LINE "template Derived : Base {}", &ir_desc, NULL), 0);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);
    ecs_entity_t derived = ecs_lookup(world, "Derived");
    test_assert(derived != 0);
    ecs_add_id(world, base, EcsScriptTemplateManual);

    ecs_entity_t inst = ecs_new(world);
    ecs_add_id(world, inst, derived);
    test_int(ecs_script_template_update(world, inst, derived), 0);
    test_assert(!ecs_has_pair(world, inst, EcsScriptTemplatePending, EcsWildcard));
    {
        const Position *p = ecs_get(world, inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    ecs_set(world, e, Mass, {20});

    test_int(ecs_script_template_update(world, inst, derived), 0);
    test_assert(!ecs_has_pair(world, inst, EcsScriptTemplatePending, EcsWildcard));
    {
        const Position *p = ecs_get(world, inst, Position);
        test_assert(p != NULL);
        test_int(p->x, 20);
    }

    ecs_remove_id(world, inst, derived);
    test_assert(!ecs_has_pair(world, inst, EcsScriptTemplatePending, EcsWildcard));

    ecs_fini(world);
}

void Template_ref_change_readds_annotation_w_shared_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Mass, {10});

    test_int(ecs_script_run_w_desc(world, NULL,
        HEAD "@brief A description"
        LINE "template T {"
        LINE "  prop x: f32 = 0"
        LINE "  if e[Mass].value > 10 {"
        LINE "    child { Position: {$x, 0} }"
        LINE "  }"
        LINE "}"
        LINE "i1 { T: {x: 1} }"
        LINE "i2 { T: {x: 2} }"
        LINE "i3 { T: {x: 3} }", &ir_desc, NULL), 0);

    ecs_entity_t i1 = ecs_lookup(world, "i1");
    ecs_entity_t i2 = ecs_lookup(world, "i2");
    test_assert(i1 != 0);
    test_assert(i2 != 0);
    test_assert(ecs_lookup(world, "i1.child") == 0);

    ecs_remove_pair(world, i1, ecs_id(EcsDocDescription), EcsDocBrief);
    ecs_remove_pair(world, i2, ecs_id(EcsDocDescription), EcsDocBrief);

    ecs_set(world, e, Mass, {20});

    {
        ecs_entity_t child = ecs_lookup(world, "i1.child");
        test_assert(child != 0);
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
    }
    {
        ecs_entity_t child = ecs_lookup(world, "i2.child");
        test_assert(child != 0);
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 2);
    }
    {
        ecs_entity_t child = ecs_lookup(world, "i3.child");
        test_assert(child != 0);
        const Position *p = ecs_get(world, child, Position);
        test_assert(p != NULL);
        test_int(p->x, 3);
    }

    test_str(ecs_doc_get_brief(world, i1), "A description");

    ecs_fini(world);
}

void Template_template_string_w_escape_and_interpolation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "template Foo {"
    LINE "  prop n: i32 = 3"
    LINE "  Text: {\"\\$PATH/{n}.json\"}"
    LINE "}"
    LINE "Foo e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const ecs_string_t *value = ecs_get_id(world, e, text);
    test_assert(value != NULL);
    test_str(*value, "$PATH/3.json");

    ecs_fini(world);
}

void Template_template_in_entity_scope(void) {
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
    HEAD "Foo {"
    LINE "  Position: {10, 20}"
    LINE ""
    LINE "  template {"
    LINE "    Velocity: {1, 2}"
    LINE "  }"
    LINE "}"
    LINE "Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, EcsComponent));
    test_assert(!ecs_has(world, foo, Velocity));

    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));
    test_assert(!ecs_has(world, ent, Position));

    const Velocity *v = ecs_get(world, ent, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Template_template_in_entity_scope_w_props(void) {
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
    HEAD "Foo {"
    LINE "  template {"
    LINE "    prop x: f32 = 10"
    LINE "    prop y: f32 = 20"
    LINE "    Position: {x, y}"
    LINE "  }"
    LINE "}"
    LINE "Foo a()"
    LINE "Foo b(x: 30, y: 40)";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, EcsComponent));

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    {
        const Position *p = ecs_get(world, a, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(b != 0);
    {
        const Position *p = ecs_get(world, b, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Template_template_in_entity_scope_w_children(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {"
    LINE "  Bar {}"
    LINE "  template {"
    LINE "    Baz {}"
    LINE "  }"
    LINE "  Qux {}"
    LINE "}"
    LINE "Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, EcsComponent));

    test_assert(ecs_lookup(world, "Foo.Bar") != 0);
    test_assert(ecs_lookup(world, "Foo.Qux") != 0);
    test_assert(ecs_lookup(world, "Foo.Baz") == 0);

    test_assert(ecs_lookup(world, "ent") != 0);
    test_assert(ecs_lookup(world, "ent.Baz") != 0);
    test_assert(ecs_lookup(world, "ent.Bar") == 0);
    test_assert(ecs_lookup(world, "ent.Qux") == 0);

    ecs_fini(world);
}

void Template_template_in_nested_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "parent {"
    LINE "  Foo {"
    LINE "    template {"
    LINE "      Tag"
    LINE "    }"
    LINE "  }"
    LINE "}"
    LINE "parent.Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_entity_t foo = ecs_lookup(world, "parent.Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, EcsComponent));
    test_assert(!ecs_has(world, foo, Tag));

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has_id(world, ent, foo));
    test_assert(ecs_has(world, ent, Tag));

    ecs_fini(world);
}

void Template_template_in_entity_scope_newline_before_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "Foo {"
    LINE "  template"
    LINE "  {"
    LINE "    Tag"
    LINE "  }"
    LINE "}"
    LINE "Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, EcsComponent));

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has(world, ent, Tag));

    ecs_fini(world);
}

void Template_template_in_kind_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Kind);

    const char *expr =
    HEAD "Kind Foo {"
    LINE "  template {"
    LINE "    Tag"
    LINE "  }"
    LINE "}"
    LINE "Foo ent()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Kind));
    test_assert(ecs_has(world, foo, EcsComponent));
    test_assert(!ecs_has(world, foo, Tag));

    ecs_entity_t ent = ecs_lookup(world, "ent");
    test_assert(ent != 0);
    test_assert(ecs_has(world, ent, Tag));

    ecs_fini(world);
}

void Template_template_in_root_scope_no_name(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "template {"
    LINE "  Tag"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_in_anonymous_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "_ {"
    LINE "  template {"
    LINE "    Tag"
    LINE "  }"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_in_interpolated_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "const i = 10"
    LINE "\"Foo_{i}\" {"
    LINE "  template {"
    LINE "    Tag"
    LINE "  }"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_in_if_scope_in_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    const char *expr =
    HEAD "Foo {"
    LINE "  if true {"
    LINE "    template {"
    LINE "      Tag"
    LINE "    }"
    LINE "  }"
    LINE "}";

    ecs_log_set_level(-4);

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_prop_runtime_enum(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t color = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = { { .name = "Red" }, { .name = "Green" } }
    });
    test_assert(color != 0);

    test_int(ecs_set_rtt_equals(world, color), 0);

    const char *expr =
    HEAD "template Probe {"
    LINE "  prop value: Color = Red"
    LINE "}"
    LINE "p { Probe(value: Green) }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Template_template_prop_runtime_bitmask(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t flags = ecs_bitmask(world, {
        .entity = ecs_entity(world, { .name = "Flags" }),
        .constants = { { .name = "A", .value = 1 }, { .name = "B", .value = 2 } }
    });
    test_assert(flags != 0);

    test_int(ecs_set_rtt_equals(world, flags), 0);

    const char *expr =
    HEAD "template Probe {"
    LINE "  prop value: Flags = A"
    LINE "}"
    LINE "p { Probe(value: B) }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_fini(world);
}

void Template_read_component_of_nested_instance(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Position(x: f32, y: f32)"
    LINE "struct Result(v: f32)"
    LINE "template Inner {"
    LINE "  Position: {10, 20}"
    LINE "}"
    LINE "template Outer {"
    LINE "  Inner inner()"
    LINE "  const p = inner[Position]"
    LINE "  Result: {p.x + p.y}"
    LINE "}"
    LINE "Outer e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(e != 0);
    test_assert(result != 0);
    const void *ptr = ecs_get_id(world, e, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 30}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Template_define_template_used_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t u = ecs_entity(world, { .name = "user" });
    test_assert(ecs_script_update(world, u, 0, "e { T: {x: 5} }") != 0);
    ecs_log_set_level(-1);

    ecs_entity_t t = ecs_entity(world, { .name = "tmpl" });
    test_assert(ecs_script_update(world, t, 0,
        "template T { prop x: f32 = 1 }") == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, ecs_lookup(world, "T")));

    ecs_fini(world);
}

void Template_define_template_w_run_used_by_other_script(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t u = ecs_entity(world, { .name = "user" });
    test_assert(ecs_script_update(world, u, 0, "e { T: {x: 5} }") != 0);
    ecs_log_set_level(-1);

    test_assert(ecs_script_run(world, "tmpl",
        "template T { prop x: f32 = 1 }", NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, ecs_lookup(world, "T")));

    ecs_fini(world);
}

void Template_define_template_w_type_error_used_by_other_script(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t u = ecs_entity(world, { .name = "user" });
    test_assert(ecs_script_update(world, u, 0, "e { T: {x: 5} }") != 0);

    test_assert(ecs_script_run(world, "tmpl",
        "template T { prop x: f32 = 1 }\n"
        "const c = $undefined_var\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, ecs_lookup(world, "T")));

    ecs_fini(world);
}

void Template_template_in_dynamic_scope_in_for(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "for i in 0..2 { \"e_{i}\" { template T {} } }",
        &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_using_entity_deleted_by_template_reinstance(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "template T {\n"
        "  prop x = 1\n"
        "  if $x == 1 { c {} }\n"
        "}\n"
        "e { T }\n", &ir_desc, NULL) == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "using e.c\n"
        "const ee: entity = e\n"
        "const n = \"Tag\"\n"
        "$ee { T: {x: 2} }\n"
        "f { \"{n}\" }\n", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_using_wildcard_child_deleted_by_template_reinstance(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "template T {\n"
        "  prop x = 1\n"
        "  if $x == 1 { c {} }\n"
        "}\n"
        "e { T }\n", &ir_desc, NULL) == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "using e.*\n"
        "const ee: entity = e\n"
        "const n = \"Tag\"\n"
        "$ee { T: {x: 2} }\n"
        "f { \"{n}\" }\n", &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_template_w_other_base_in_other_script(void) {
    ecs_world_t *world = ecs_init();

    const char *one =
    LINE "template A {"
    LINE "  prop a: i32 = 1"
    LINE "}"
    LINE ""
    LINE "template T : A {"
    LINE "}"
    LINE ""
    LINE "e { T: {} }"
    LINE "";

    const char *two =
    LINE "template B {"
    LINE "  prop b: i32 = 2"
    LINE "}"
    LINE ""
    LINE "template T : B {"
    LINE "}"
    LINE "";

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "one" }),
        .code = one
    }) != 0);

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "two" }),
        .code = two
    });
    test_assert(script != 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    test_assert(ecs_has_pair(world, t, EcsIsA, ecs_lookup(world, "A")));
    test_assert(!ecs_has_pair(world, t, EcsIsA, ecs_lookup(world, "B")));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, t));

    ecs_fini(world);
}

void Template_redefine_template_w_other_base_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    const char *before =
    LINE "template A {"
    LINE "  prop a: i32 = 1"
    LINE "}"
    LINE ""
    LINE "template B {"
    LINE "  prop b: i32 = 2"
    LINE "}"
    LINE ""
    LINE "template T : A {"
    LINE "}"
    LINE ""
    LINE "e { T: {} }"
    LINE "";

    const char *after =
    LINE "template A {"
    LINE "  prop a: i32 = 1"
    LINE "}"
    LINE ""
    LINE "template B {"
    LINE "  prop b: i32 = 2"
    LINE "}"
    LINE ""
    LINE "template T : B {"
    LINE "}"
    LINE ""
    LINE "e { T: {} }"
    LINE "";

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = before
    }) != 0);

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = after
    }) != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    test_assert(ecs_has_pair(world, t, EcsIsA, ecs_lookup(world, "B")));
    test_assert(!ecs_has_pair(world, t, EcsIsA, ecs_lookup(world, "A")));

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has_id(world, e, t));

    ecs_fini(world);
}

void Template_script_entity_same_as_template_failed_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_entity(world, { .name = "T" });

    ecs_log_set_level(-4);
    test_assert(ecs_script(world, {
        .entity = s,
        .code = "f\ntemplate T {}"
    }) == s);
    ecs_log_set_level(-1);

    test_assert(ecs_has(world, s, EcsScript));

    ecs_fini(world);
}

void Template_script_entity_same_as_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_entity(world, { .name = "T" });

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, s, 0, "template T {}") != 0);
    ecs_log_set_level(-1);

    const EcsScript *script = ecs_get(world, s, EcsScript);
    test_assert(script != NULL);
    test_assert(script->template_ == NULL);

    ecs_fini(world);
}

void Template_failed_update_deletes_template_and_prop_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_entity(world, { .name = "s" });
    test_assert(ecs_script(world, { .entity = s, .code = "" }) == s);

    ecs_log_set_level(-4);
    test_assert(ecs_script(world, {
        .entity = s,
        .code =
            "struct Rgb(r: u8)\n"
            "template Myod {\n"
            "  prop color: Rgb = {}\n"
            "}\n"
            "lue"
    }) == s);
    ecs_log_set_level(-1);

    test_assert(ecs_has(world, s, EcsScript));

    ecs_fini(world);
}

void Template_redeclare_base_template_w_prop(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run(world, NULL,
        "template Base {}\n"
        "template Derived : Base {}\n", NULL) == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL,
        "template Base {\n"
        "  prop x: f32 = 5\n"
        "}\n", NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t base = ecs_lookup(world, "Base");
    test_assert(base != 0);
    test_int(ecs_get(world, base, EcsStruct)->members.count, 0);

    ecs_fini(world);
}

void Template_redefine_template_in_use_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .entity = s1, .code =
        "template Outer {\n"
        "  prop x: f32 = 1\n"
        "}\n"
        "e { Outer: {x: 5} }\n" }) == s1);

    ecs_entity_t s2 = ecs_entity(world, { .name = "s2" });
    ecs_log_set_level(-4);
    ecs_script(world, { .entity = s2, .code =
        "template Outer {\n"
        "  prop x: f64 = 1\n"
        "}\n" });
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "e") != 0);

    ecs_fini(world);
}

void Template_redefine_template_in_use_by_other_script_same_size(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .entity = s1, .code =
        "template Outer {\n"
        "  prop x: f32 = 1\n"
        "}\n"
        "e { Outer: {x: 5} }\n" }) == s1);

    ecs_entity_t s2 = ecs_entity(world, { .name = "s2" });
    ecs_log_set_level(-4);
    ecs_script(world, { .entity = s2, .code =
        "template Outer {\n"
        "  prop x: i32 = 1\n"
        "}\n" });
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t outer = ecs_lookup(world, "Outer");
    test_assert(outer != 0);
    const ecs_member_t *m = ecs_struct_get_member(world, outer, "x");
    test_assert(m != NULL);
    test_uint(m->type, ecs_id(ecs_f32_t));

    ecs_fini(world);
}

void Template_template_adds_singleton_pair_to_instance(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ecs_add_id(world, Rel, EcsSingleton);

    const char *expr =
    HEAD "template T { (Rel, Tgt) }"
    LINE "e { T }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "e");
    if (e) {
        test_assert(!ecs_has_pair(world, e, Rel, Tgt));
    }

    ecs_fini(world);
}

void Template_template_instantiates_itself_exceeds_hierarchy_depth(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Bar {"
    LINE "  { a { Bar e {} } }"
    LINE "}"
    LINE "Bar e {}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Template_redefine_base_template_in_use_by_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .entity = s1, .code =
        "template A {\n"
        "  prop a: i32 = 1\n"
        "}\n"
        "template T : A {}\n"
        "e { T: {} }\n" }) == s1);

    ecs_entity_t s2 = ecs_entity(world, { .name = "s2" });
    ecs_log_set_level(-4);
    ecs_script(world, { .entity = s2, .code =
        "template A {\n"
        "  prop a: i64 = 1\n"
        "}\n" });
    ecs_log_set_level(-1);

    test_assert(ecs_lookup(world, "e") != 0);

    ecs_fini(world);
}

void Template_template_named_as_builtin_variable_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "template $ {}\n"
            "unresolved\n"
    });
    ecs_log_set_level(-1);

    test_assert(ecs_is_alive(world, EcsVariable));
    test_assert(!ecs_has(world, EcsVariable, EcsScript));

    ecs_fini(world);
}

void Template_redefine_template_in_use_by_other_script_add_mut(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .ir = ir_enabled, .entity = s1, .code =
        "template A {}\n"
        "e { A }\n" }) == s1);

    ecs_entity_t s2 = ecs_entity(world, { .name = "s2" });
    ecs_log_set_level(-4);
    ecs_script(world, { .ir = ir_enabled, .entity = s2, .code =
        "template A {\n"
        "  mut y = 2\n"
        "}\n" });
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t a = ecs_lookup(world, "A");
    test_assert(a != 0);
    test_assert(ecs_has_id(world, e, a));

    ecs_fini(world);
}

void Template_redefine_template_in_use_by_unmanaged_script_add_mut(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run_w_desc(world, NULL,
        "template A {}\n"
        "e { A }\n", &ir_desc, NULL) == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL,
        "template A {\n"
        "  mut y = 2\n"
        "}\n", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t a = ecs_lookup(world, "A");
    test_assert(a != 0);
    test_assert(ecs_has_id(world, e, a));

    ecs_fini(world);
}

void Template_template_on_entity_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .ir = ir_enabled, .entity = s1, .code =
        "A {}\n" }) == s1);

    ecs_entity_t s2 = ecs_entity(world, { .name = "s2" });
    ecs_log_set_level(-4);
    ecs_script(world, { .ir = ir_enabled, .entity = s2, .code =
        "template A {}\n" });
    ecs_log_set_level(-1);

    const EcsScript *s = ecs_get(world, s2, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);

    ecs_entity_t a = ecs_lookup(world, "A");
    test_assert(a != 0);
    test_assert(!ecs_has(world, a, EcsScript));

    ecs_fini(world);
}

void Template_redefine_template_of_other_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .ir = ir_enabled, .entity = s1, .code =
        "template A {}\n" }) == s1);

    ecs_entity_t s2 = ecs_entity(world, { .name = "s2" });
    ecs_log_set_level(-4);
    ecs_script(world, { .ir = ir_enabled, .entity = s2, .code =
        "template A {}\n" });
    ecs_log_set_level(-1);

    const EcsScript *s = ecs_get(world, s2, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);

    ecs_fini(world);
}

void Template_redefine_template_of_managed_script_from_unmanaged_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_entity(world, { .name = "s1" });
    test_assert(ecs_script(world, { .ir = ir_enabled, .entity = s1, .code =
        "template A {}\n" }) == s1);

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(
        world, NULL, "template A {}\n", &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Template_template_inherits_queried_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = "template v: enum {}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_ast_to_str_after_template_updated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "template T { prop x: f32 = 1 }"
    });
    test_assert(s != 0);

    ecs_script_t *script = ecs_script_parse(world, "other",
        "e { T: {x: 2} }", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    test_int(ecs_script_update(world, s, 0,
        "template T { prop x: f32 = 3 }"), 0);

    char *str = ecs_script_ast_to_str(script, false);
    ecs_os_free(str);

    ecs_script_free(script);

    ecs_fini(world);
}

static void* Template_poison_malloc(ecs_size_t size) {
    int64_t *ptr = malloc(16 + (size_t)size);
    ptr[0] = size;
    return &ptr[2];
}

static void* Template_poison_calloc(ecs_size_t size) {
    void *ptr = Template_poison_malloc(size);
    memset(ptr, 0, (size_t)size);
    return ptr;
}

static void *Template_poison_freed = NULL;

static void Template_poison_free(void *ptr) {
    if (ptr) {
        memset(ptr, 0xFF, (size_t)((int64_t*)ptr)[-2]);
        ((void**)ptr)[-1] = Template_poison_freed;
        Template_poison_freed = ptr;
    }
}

static void* Template_poison_realloc(void *ptr, ecs_size_t size) {
    void *result = Template_poison_malloc(size);
    if (ptr) {
        int64_t old_size = ((int64_t*)ptr)[-2];
        memcpy(result, ptr, (size_t)(old_size < size ? old_size : size));
        Template_poison_free(ptr);
    }
    return result;
}

void Template_eval_parsed_script_after_template_updated(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.malloc_ = Template_poison_malloc;
    os_api.calloc_ = Template_poison_calloc;
    os_api.realloc_ = Template_poison_realloc;
    os_api.free_ = Template_poison_free;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "template T { prop x: i32 = 1 }"
    });
    test_assert(s != 0);

    ecs_script_t *script = ecs_script_parse(world, "other",
        "const t = T(3)", &ir_desc, NULL);
    test_assert(script != NULL);
    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    test_int(ecs_script_update(world, s, 0,
        "template T { prop x: i32 = 2 }"), 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);
    ecs_log_set_level(-1);

    ecs_script_free(script);

    ecs_fini(world);

    ecs_os_set_api_defaults();

    while (Template_poison_freed) {
        void *ptr = Template_poison_freed;
        Template_poison_freed = ((void**)ptr)[-1];
        free((int64_t*)ptr - 2);
    }
}

void Template_error_prop_default_value_out_of_range_int(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: u8)"
    LINE "fn get(v: i32) -> i32 { v }"
    LINE "template T {"
    LINE "  prop p: u8 = get(300)"
    LINE "  Result: {p}"
    LINE "}"
    LINE "e { T: {} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_error_prop_value_out_of_range_int(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: u32)"
    LINE "fn get(v: i32) -> i32 { v }"
    LINE "template T {"
    LINE "  prop p: u32 = 1"
    LINE "  Result: {p}"
    LINE "}"
    LINE "e { T: {p: get(-1)} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Template_delete_type_of_prop(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct S(x: i32)"
    LINE "template T {"
    LINE "  prop v: S = {1}"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t s = ecs_lookup(world, "S");
    test_assert(s != 0);
    ecs_delete(world, s);
    test_assert(!ecs_is_alive(world, s));

    ecs_fini(world);
}

void Template_change_prop_after_delete_type(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct S(x: i32)"
    LINE "template T {"
    LINE "  prop v: S = {1}"
    LINE "}"
    LINE "T e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_delete(world, ecs_lookup(world, "S"));
    ecs_set_id(world, e, t, sizeof(int32_t), &(int32_t){ 2 });

    const int32_t *v = ecs_get_id(world, e, t);
    test_assert(v != NULL);
    test_int(*v, 2);

    ecs_fini(world);
}

void Template_change_mut_after_delete_type_of_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct S(x: i32)"
    LINE "struct Out(x: i32)"
    LINE "template T {"
    LINE "  mut v: i32 = 1"
    LINE "  const s: S = {v}"
    LINE "  out { Out: {s.x} }"
    LINE "}"
    LINE "T e()";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t out = ecs_lookup(world, "Out");
    test_assert(out != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    ecs_entity_t e_out = ecs_lookup(world, "e.out");
    test_assert(e_out != 0);
    ecs_entity_t mut = ecs_lookup(world, "T.mut");
    test_assert(mut != 0);

    ecs_delete(world, ecs_lookup(world, "S"));

    ecs_log_set_level(-4);
    ecs_set_id(world, e, mut, sizeof(int32_t), &(int32_t){ 2 });

    const int32_t *v = ecs_get_id(world, e_out, out);
    test_assert(v != NULL);
    test_int(*v, 1);

    ecs_fini(world);
}

void Template_redefine_w_other_mut_order_and_type(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  mut a: i32 = 1"
    LINE "  mut b: i32 = 2"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  mut b: i32 = 2"
    LINE "  mut a: i64 = 1"
    LINE "  child { Position: {a, b} }"
    LINE "}"
    LINE "Foo inst";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 1);
    test_int(child_pos->y, 2);

    ecs_fini(world);
}

void Template_redefine_w_other_prop_order_and_smaller_type(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i64 = 1"
    LINE "  prop b: i32 = 2"
    LINE "  child { Position: {b, 0} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  prop b: i32 = 2"
    LINE "  prop a: i32 = 1"
    LINE "  child { Position: {b, 0} }"
    LINE "}"
    LINE "Foo inst";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 2);
    test_int(child_pos->y, 0);

    ecs_fini(world);
}

void Template_redefine_w_other_prop_order(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  prop b: i32 = 2"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  prop b: i32 = 2"
    LINE "  prop a: i32 = 1"
    LINE "  child { Position: {a, b} }"
    LINE "}"
    LINE "Foo inst";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 1);
    test_int(child_pos->y, 2);

    ecs_fini(world);
}

void Template_redefine_w_other_prop_order_set_props(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  prop b: i32 = 2"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  prop b: i32 = 2"
    LINE "  prop a: i32 = 1"
    LINE "  child { Position: {a, b} }"
    LINE "}"
    LINE "Foo inst(a: 10, b: 20)";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 10);
    test_int(child_pos->y, 20);

    ecs_fini(world);
}

void Template_redefine_w_other_prop_order_w_string(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  prop b: string = \"x\""
    LINE "  child { Position: {a, b == \"y\" ? 2 : 0} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  prop b: string = \"y\""
    LINE "  prop a: i32 = 1"
    LINE "  child { Position: {a, b == \"y\" ? 2 : 0} }"
    LINE "}"
    LINE "Foo inst";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 1);
    test_int(child_pos->y, 2);

    ecs_fini(world);
}

void Template_derive_from_template_redefined_w_other_prop_order(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  prop b: i32 = 2"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  prop b: i32 = 2"
    LINE "  prop a: i32 = 1"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    const char *expr_3 =
    HEAD "template Bar : Foo {"
    LINE "  derived { Position: {a, b} }"
    LINE "}"
    LINE "Bar inst";

    test_assert(ecs_script_run_w_desc(
        world, "s3", expr_3, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 1);
    test_int(child_pos->y, 2);

    ecs_entity_t derived = ecs_lookup(world, "inst.derived");
    test_assert(derived != 0);
    const Position *derived_pos = ecs_get(world, derived, Position);
    test_assert(derived_pos != NULL);
    test_int(derived_pos->x, 1);
    test_int(derived_pos->y, 2);

    ecs_fini(world);
}

void Template_add_prop_to_template_used_by_other_template(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  child { Position: {a, 0} }"
    LINE "}"
    LINE "template Bar {"
    LINE "  prop x: i32 = 5"
    LINE "  Foo foo(a: x)"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    const char *expr_2 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  prop b: i32 = 2"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    const char *expr_3 =
    HEAD "Bar inst";

    test_assert(ecs_script_run_w_desc(
        world, "s3", expr_3, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.foo.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 5);
    test_int(child_pos->y, 2);

    ecs_fini(world);
}

void Template_change_type_of_prop_w_struct_add_member(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    const char *expr_1 =
    HEAD "template Foo {"
    LINE "  prop a: i32 = 1"
    LINE "  prop b: i32 = 2"
    LINE "  child { Position: {a, b} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_struct_add_member(world, foo, &(ecs_member_t){
        .name = "a", .type = ecs_id(ecs_i64_t)
    }) == 0);

    const char *expr_2 =
    HEAD "Foo inst(a: 10, b: 20)";

    test_assert(ecs_script_run_w_desc(
        world, "s2", expr_2, &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Position *child_pos = ecs_get(world, child, Position);
    test_assert(child_pos != NULL);
    test_int(child_pos->x, 10);
    test_int(child_pos->y, 20);

    ecs_fini(world);
}

void Template_struct_redefined_after_initializer(void) {
    test_quarantine("25 Dec 2026");

    typedef struct {
        int64_t a;
        int32_t b;
    } Foo;

    ecs_world_t *world = ecs_init();

    const char *expr_1 =
    HEAD "struct Foo(a: i32, b: i32)"
    LINE "template Bar {"
    LINE "  prop v: i32 = 5"
    LINE "  child { Foo: {a: v, b: v} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(
        world, "s1", expr_1, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(
        world, "s2", "struct Foo(a: i64, b: i32)", &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(
        world, "s3", "Bar inst", &ir_desc, NULL) == 0);

    ecs_entity_t child = ecs_lookup(world, "inst.child");
    test_assert(child != 0);
    const Foo *value = ecs_get_id(world, child, ecs_lookup(world, "Foo"));
    test_assert(value != NULL);
    test_int(value->a, 5);
    test_int(value->b, 5);

    ecs_fini(world);
}

void Template_set_pair_w_mut_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "template Tree {"
    LINE "  mut size: i32 = 5"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t mut = ecs_lookup(world, "Tree.mut");
    test_assert(mut != 0);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t e = ecs_new(world);
    int32_t size = 10;
    ecs_set_id(world, e, ecs_pair(mut, tgt), sizeof(int32_t), &size);

    const int32_t *ptr = ecs_get_id(world, e, ecs_pair(mut, tgt));
    test_assert(ptr != NULL);
    test_int(*ptr, 10);

    ecs_fini(world);
}

static bool Template_on_validate_max_100(
    ecs_world_t *world,
    ecs_entity_t entity,
    void *ptr)
{
    return *(int32_t*)ptr <= 100;
}

void Template_set_mut_w_value_rejected_by_on_validate(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(value: i32)"
    LINE "template Tree {"
    LINE "  mut size: i32 = 5"
    LINE "  child { Result: {size} }"
    LINE "}";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t tree = ecs_lookup(world, "Tree");
    ecs_entity_t mut = ecs_lookup(world, "Tree.mut");
    ecs_entity_t result = ecs_lookup(world, "Result");
    test_assert(tree != 0);
    test_assert(mut != 0);
    test_assert(result != 0);

    ecs_set_hooks_id(world, mut, &(ecs_type_hooks_t){
        .on_validate = Template_on_validate_max_100
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_id(world, e, tree);
    ecs_entity_t child = ecs_lookup(world, "e.child");
    test_assert(child != 0);
    test_int(*(const int32_t*)ecs_get_id(world, child, result), 5);

    int32_t size = 10;
    ecs_set_id(world, e, mut, sizeof(int32_t), &size);
    test_int(*(const int32_t*)ecs_get_id(world, child, result), 10);

    size = 200;
    ecs_set_id(world, e, mut, sizeof(int32_t), &size);
    test_int(*(const int32_t*)ecs_get_id(world, child, result), 10);

    size = 20;
    ecs_set_id(world, e, mut, sizeof(int32_t), &size);
    test_int(*(const int32_t*)ecs_get_id(world, child, result), 20);

    ecs_fini(world);
}
