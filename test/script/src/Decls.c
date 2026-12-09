#include <script.h>

void Decls_template(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "// a comment\n"
        "\n"
        "template Lamp {\n"
        "  prop height: f32 = 2.5\n"
        "  prop color: Rgb = {255, 200, 100}\n"
        "  prop lit = false\n"
        "  const half = height / 2\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "lamp.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 1);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_int(decl->kind, EcsScriptDeclTemplate);
    test_str(decl->path, "Lamp");
    test_assert(decl->base == NULL);
    test_int(decl->line, 3);
    test_int(decl->column, 1);
    test_int(ecs_vec_count(&decl->props), 3);
    ecs_script_decl_prop_t *props = ecs_vec_first_t(&decl->props, ecs_script_decl_prop_t);
    test_str(props[0].name, "height");
    test_str(props[0].type, "f32");
    test_str(props[0].value, "2.5");
    test_str(props[1].name, "color");
    test_str(props[1].type, "Rgb");
    test_str(props[1].value, "{255, 200, 100}");
    test_str(props[2].name, "lit");
    test_assert(props[2].type == NULL);
    test_str(props[2].value, "false");
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_template_base(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "template Post {\n"
        "  prop height: f32 = 1\n"
        "}\n"
        "template Fence : Post {\n"
        "  prop rails: i32 = 3\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "fence.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 2);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_str(decl[0].path, "Post");
    test_assert(decl[0].base == NULL);
    test_str(decl[1].path, "Fence");
    test_str(decl[1].base, "Post");
    test_int(decl[1].line, 4);
    test_int(ecs_vec_count(&decl[1].props), 1);
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_prefab(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "prefab Tree {\n"
        "  trunk {}\n"
        "}\n"
        "\n"
        "Rock {\n"
        "  Prefab\n"
        "}\n"
        "\n"
        "Bush {\n"
        "  flecs.core.Prefab\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "nature.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 3);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_int(decl[0].kind, EcsScriptDeclPrefab);
    test_str(decl[0].path, "Tree");
    test_int(decl[0].line, 1);
    test_int(decl[1].kind, EcsScriptDeclPrefab);
    test_str(decl[1].path, "Rock");
    test_int(decl[1].line, 5);
    test_int(decl[2].kind, EcsScriptDeclPrefab);
    test_str(decl[2].path, "Bush");
    test_int(decl[2].line, 9);
    test_int(ecs_vec_count(&decl[0].props), 0);
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_prefab_children_not_found(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "prefab Car {\n"
        "  prefab Wheel {}\n"
        "  template Light {}\n"
        "  wheel : Wheel\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "car.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 1);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_str(decl[0].path, "Car");
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_template_children_not_found(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "template House {\n"
        "  prefab Door {}\n"
        "  roof {\n"
        "    prefab Tile {}\n"
        "  }\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "house.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 1);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_str(decl[0].path, "House");
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_in_entity_scope(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "assets {\n"
        "  template Crate {}\n"
        "  props {\n"
        "    small {\n"
        "      prefab Barrel {}\n"
        "    }\n"
        "  }\n"
        "}\n"
        "prefab Rock {}\n";

    ecs_script_t *script = ecs_script_parse(world, "assets.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 3);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_str(decl[0].path, "assets.Crate");
    test_int(decl[0].line, 2);
    test_int(decl[0].column, 3);
    test_str(decl[1].path, "assets.props.small.Barrel");
    test_int(decl[1].line, 5);
    test_int(decl[1].column, 7);
    test_str(decl[2].path, "Rock");
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_module(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "module game.props\n"
        "template Crate {}\n"
        "shelf {\n"
        "  prefab Book {}\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "props.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 2);
    ecs_script_decl_t *decl = ecs_vec_first_t(&decls.decls, ecs_script_decl_t);
    test_str(decl[0].path, "game.props.Crate");
    test_str(decl[1].path, "game.props.shelf.Book");
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_conditional_not_found(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "const show = true\n"
        "if show {\n"
        "  template A {}\n"
        "} else {\n"
        "  prefab B {}\n"
        "}\n"
        "for i in 0..2 {\n"
        "  prefab C {}\n"
        "}\n"
        "\"e_{1}\" {\n"
        "  template D {}\n"
        "}\n";

    ecs_script_t *script = ecs_script_parse(world, "cond.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 0);
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_includes(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "include parts/wheels\n"
        "include parts/body.flecs\n"
        "template Car {}\n";

    ecs_script_t *script = ecs_script_parse(world, "car.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 1);
    test_int(ecs_vec_count(&decls.includes), 2);
    char **includes = ecs_vec_first_t(&decls.includes, char*);
    test_str(includes[0], "parts/wheels");
    test_str(includes[1], "parts/body.flecs");
    ecs_script_decls_fini(&decls);

    ecs_script_free(script);
    ecs_fini(world);
}

void Decls_creates_no_entities(void) {
    ecs_world_t *world = ecs_init();

    const char *code =
        "template Crate {\n"
        "  prop size: f32 = 1\n"
        "  Size: {size}\n"
        "}\n"
        "prefab Barrel {}\n"
        "crate_1 {}\n";

    ecs_script_t *script = ecs_script_parse(world, "crates.flecs", code, NULL, NULL);
    test_assert(script != NULL);

    ecs_script_decls_t decls;
    test_int(ecs_script_decls_init(script, &decls), 0);
    test_int(ecs_vec_count(&decls.decls), 2);
    ecs_script_decls_fini(&decls);

    test_assert(ecs_lookup(world, "Crate") == 0);
    test_assert(ecs_lookup(world, "Barrel") == 0);
    test_assert(ecs_lookup(world, "crate_1") == 0);
    test_assert(ecs_lookup(world, "Size") == 0);

    ecs_script_free(script);
    ecs_fini(world);
}
