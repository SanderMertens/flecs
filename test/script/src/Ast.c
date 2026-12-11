#include <script.h>

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Ast_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

void Ast_root(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "Foo {"
    LINE "  Bar"
    LINE "}"
    LINE "Hello";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_assert(root != NULL);
    test_int(root->node.kind, EcsAstScope);
    test_assert(root->parent == NULL);
    test_int(ecs_vec_count(&root->stmts), 2);

    ecs_script_node_t **stmts = ecs_vec_first(&root->stmts);
    test_int(stmts[0]->kind, EcsAstEntity);
    test_int(stmts[1]->kind, EcsAstTag);
    test_str(ecs_script_ast_node_kind_str(stmts[0]), "entity");
    test_str(ecs_script_ast_node_kind_str(stmts[1]), "tag");

    ecs_script_entity_t *foo = (ecs_script_entity_t*)stmts[0];
    test_str(foo->name, "Foo");
    test_assert(foo->scope != NULL);
    test_assert(foo->scope->parent == root);
    test_int(ecs_vec_count(&foo->scope->stmts), 1);

    ecs_script_tag_t *bar = ecs_vec_first_t(
        &foo->scope->stmts, ecs_script_tag_t*)[0];
    test_int(bar->node.kind, EcsAstTag);
    test_str(bar->id.first, "Bar");
    test_assert(bar->id.second == NULL);

    ecs_script_tag_t *hello = (ecs_script_tag_t*)stmts[1];
    test_str(hello->id.first, "Hello");

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_inspect_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  Position: {10, 20}"
    LINE "  (Likes, Apples)"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_int(ecs_vec_count(&root->stmts), 1);

    ecs_script_entity_t *e = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];
    test_int(e->node.kind, EcsAstEntity);
    test_str(e->name, "e");
    test_int(ecs_vec_count(&e->scope->stmts), 2);

    ecs_script_node_t **stmts = ecs_vec_first(&e->scope->stmts);
    test_int(stmts[0]->kind, EcsAstComponent);
    test_int(stmts[1]->kind, EcsAstTag);

    ecs_script_component_t *c = (ecs_script_component_t*)stmts[0];
    test_str(c->id.first, "Position");
    test_assert(c->id.second == NULL);
    test_assert(c->expr != NULL);

    char *str = ecs_script_ast_expr_to_str(script, c->expr, false);
    test_str(str, "{10, 20}");
    ecs_os_free(str);

    ecs_script_tag_t *t = (ecs_script_tag_t*)stmts[1];
    test_str(t->id.first, "Likes");
    test_str(t->id.second, "Apples");

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_node_to_str(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e {"
    LINE "  Foo"
    LINE "}";

    ecs_script_t *script = ecs_script_parse(world, NULL, expr, &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *e = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];
    ecs_script_node_t *foo = ecs_vec_first_t(
        &e->scope->stmts, ecs_script_node_t*)[0];

    char *str = ecs_script_ast_node_to_str(script, foo, false);
    test_str(str, "tag: Foo\n");
    ecs_os_free(str);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_append(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_int(ecs_script_ast_parse(script, root, 1, "Bar {}\nHello {}"), 2);
    test_int(ecs_vec_count(&root->stmts), 3);

    ecs_script_entity_t **stmts = ecs_vec_first(&root->stmts);
    test_str(stmts[0]->name, "Foo");
    test_str(stmts[1]->name, "Bar");
    test_str(stmts[2]->name, "Hello");
    test_assert(stmts[1]->scope->parent == root);
    test_assert(stmts[2]->scope->parent == root);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);
    test_assert(ecs_lookup(world, "Hello") != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_prepend(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Foo {}\nBar {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_int(ecs_script_ast_parse(script, root, 0, "Hello {}\nWorld {}"), 2);
    test_int(ecs_vec_count(&root->stmts), 4);

    ecs_script_entity_t **stmts = ecs_vec_first(&root->stmts);
    test_str(stmts[0]->name, "Hello");
    test_str(stmts[1]->name, "World");
    test_str(stmts[2]->name, "Foo");
    test_str(stmts[3]->name, "Bar");

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t hello = ecs_lookup(world, "Hello");
    ecs_entity_t world_e = ecs_lookup(world, "World");
    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t bar = ecs_lookup(world, "Bar");
    test_assert(hello != 0);
    test_assert(world_e != 0);
    test_assert(foo != 0);
    test_assert(bar != 0);
    test_assert(hello < world_e);
    test_assert(world_e < foo);
    test_assert(foo < bar);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_insert_middle(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Foo {}\nBar {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_int(ecs_script_ast_parse(script, root, 1, "Hello {}"), 1);
    test_int(ecs_vec_count(&root->stmts), 3);

    ecs_script_entity_t **stmts = ecs_vec_first(&root->stmts);
    test_str(stmts[0]->name, "Foo");
    test_str(stmts[1]->name, "Hello");
    test_str(stmts[2]->name, "Bar");

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_into_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "e {\n  child {}\n}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *e = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];

    test_int(ecs_script_ast_parse(script, e->scope, 0,
        "Position: {10, 20}"), 1);
    test_int(ecs_vec_count(&e->scope->stmts), 2);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "e");
    test_assert(ent != 0);
    test_assert(ecs_lookup(world, "e.child") != 0);

    const Position *p = ecs_get(world, ent, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_nested_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "e {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *e = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];

    test_int(ecs_script_ast_parse(script, e->scope, 0,
        "parent {\n  child {}\n}"), 1);

    ecs_script_entity_t *parent = ecs_vec_first_t(
        &e->scope->stmts, ecs_script_entity_t*)[0];
    test_str(parent->name, "parent");
    test_assert(parent->scope->parent == e->scope);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    test_assert(ecs_lookup(world, "e.parent.child") != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_empty(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_int(ecs_script_ast_parse(script, root, 0, ""), 0);
    test_int(ecs_vec_count(&root->stmts), 1);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Foo {}\nBar {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);

    ecs_log_set_level(-4);
    test_int(ecs_script_ast_parse(script, root, 1, "Hello {}\nUnclosed {"), -1);
    test_int(ecs_vec_count(&root->stmts), 2);

    ecs_script_entity_t **stmts = ecs_vec_first(&root->stmts);
    test_str(stmts[0]->name, "Foo");
    test_str(stmts[1]->name, "Bar");

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") != 0);
    test_assert(ecs_lookup(world, "Hello") == 0);
    test_assert(ecs_lookup(world, "Unclosed") == 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_after_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_script_scope_t *root = ecs_script_ast_root(script);

    ecs_log_set_level(-4);
    test_int(ecs_script_ast_parse(script, root, 0, "Bar {}"), -1);
    test_int(ecs_vec_count(&root->stmts), 1);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_remove(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Foo {}\nBar {\n  child {}\n}\nHello {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    test_int(ecs_script_ast_remove(script, root, 1), 0);
    test_int(ecs_vec_count(&root->stmts), 2);

    ecs_script_entity_t **stmts = ecs_vec_first(&root->stmts);
    test_str(stmts[0]->name, "Foo");
    test_str(stmts[1]->name, "Hello");

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") == 0);
    test_assert(ecs_lookup(world, "Hello") != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_remove_after_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Foo {}\nBar {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_script_scope_t *root = ecs_script_ast_root(script);

    ecs_log_set_level(-4);
    test_int(ecs_script_ast_remove(script, root, 0), -1);
    test_int(ecs_vec_count(&root->stmts), 2);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_detach_insert(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "parent {}\nchild {\n  grandchild {}\n}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *parent = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];

    ecs_script_node_t *child = ecs_script_ast_detach(script, root, 1);
    test_assert(child != NULL);
    test_int(child->kind, EcsAstEntity);
    test_int(ecs_vec_count(&root->stmts), 1);

    test_int(ecs_script_ast_insert(script, parent->scope, 0, child), 0);
    test_int(ecs_vec_count(&parent->scope->stmts), 1);
    test_assert(((ecs_script_entity_t*)child)->scope->parent == parent->scope);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "parent.child") != 0);
    test_assert(ecs_lookup(world, "parent.child.grandchild") != 0);
    test_assert(ecs_lookup(world, "child") == 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_detach_free(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Foo {}\nBar {\n  child {}\n}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_node_t *bar = ecs_script_ast_detach(script, root, 1);
    test_assert(bar != NULL);
    ecs_script_ast_node_free(script, bar);

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") != 0);
    test_assert(ecs_lookup(world, "Bar") == 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_replace_expr(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "e {\n  Position: {10, 20}\n}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *e = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];
    ecs_script_component_t *c = ecs_vec_first_t(
        &e->scope->stmts, ecs_script_component_t*)[0];
    test_int(c->node.kind, EcsAstComponent);

    ecs_expr_node_t *expr = ecs_script_ast_parse_expr(script, "{x: 30, y: 10 + 30}");
    test_assert(expr != NULL);

    ecs_script_ast_expr_free(script, c->expr);
    c->expr = expr;

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_entity_t ent = ecs_lookup(world, "e");
    test_assert(ent != 0);
    const Position *p = ecs_get(world, ent, Position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_expr_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_log_set_level(-4);
    test_assert(ecs_script_ast_parse_expr(script, "10 +") == NULL);
    test_assert(ecs_script_ast_parse_expr(script, "10 20") == NULL);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_parse_expr_after_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);

    ecs_log_set_level(-4);
    test_assert(ecs_script_ast_parse_expr(script, "10") == NULL);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_rename_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *foo = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];

    char name[] = "Bar";
    foo->name = ecs_script_ast_strdup(script, name);
    name[0] = 'X';
    test_str(foo->name, "Bar");

    test_assert(ecs_script_eval(script, &ir_desc, NULL) == 0);
    test_assert(ecs_lookup(world, "Foo") == 0);
    test_assert(ecs_lookup(world, "Bar") != 0);

    ecs_script_free(script);

    ecs_fini(world);
}

void Ast_mutate_then_ast_to_str(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL, "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_scope_t *root = ecs_script_ast_root(script);
    ecs_script_entity_t *foo = ecs_vec_first_t(
        &root->stmts, ecs_script_entity_t*)[0];
    test_int(ecs_script_ast_parse(script, foo->scope, 0, "Hello"), 1);

    char *str = ecs_script_ast_to_str(script, false);
    test_assert(str != NULL);
    test_assert(strstr(str, "entity: Foo") != NULL);
    test_assert(strstr(str, "tag: Hello") != NULL);
    ecs_os_free(str);

    ecs_script_free(script);

    ecs_fini(world);
}
