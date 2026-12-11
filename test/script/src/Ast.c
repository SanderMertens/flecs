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

    ecs_script_tag_t *t = (ecs_script_tag_t*)stmts[1];
    test_str(t->id.first, "Likes");
    test_str(t->id.second, "Apples");

    ecs_script_free(script);

    ecs_fini(world);
}
