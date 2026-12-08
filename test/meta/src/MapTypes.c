#include <meta.h>

static void meta_test_map(
    ecs_world_t *world,
    ecs_entity_t t,
    ecs_entity_t key_type,
    ecs_entity_t value_type)
{
    const EcsComponent *ct = ecs_get(world, t, EcsComponent);
    test_assert(ct != NULL);
    test_int(ct->size, ECS_SIZEOF(ecs_map_t));
    test_int(ct->alignment, ECS_ALIGNOF(ecs_map_t));

    const EcsType *mt = ecs_get(world, t, EcsType);
    test_assert(mt != NULL);
    test_assert(mt->kind == EcsMapType);

    const EcsMap *m = ecs_get(world, t, EcsMap);
    test_assert(m != NULL);
    test_assert(m->key_type == key_type);
    test_assert(m->type == value_type);
}

void MapTypes_map_i32_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_str(ecs_get_name(world, m), "M");

    meta_test_map(world, m, ecs_id(ecs_i32_t), ecs_id(ecs_i32_t));

    ecs_fini(world);
}

void MapTypes_map_i64_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t)
    });

    test_assert(m != 0);
    test_str(ecs_get_name(world, m), "M");

    meta_test_map(world, m, ecs_id(ecs_i64_t), ecs_id(ecs_string_t));

    ecs_fini(world);
}

void MapTypes_map_entity_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_entity_t),
        .type = t
    });

    test_assert(m != 0);
    test_str(ecs_get_name(world, m), "M");

    meta_test_map(world, m, ecs_id(ecs_entity_t), t);

    ecs_fini(world);
}

void MapTypes_map_w_short_notation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_bool_t)
    });

    test_assert(m != 0);
    test_str(ecs_get_name(world, m), "M");
    test_assert(ecs_has(world, m, EcsMap));

    ecs_fini(world);
}

void MapTypes_map_no_key_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_assert(ecs_get(world, m, EcsType) == NULL);

    ecs_fini(world);
}

void MapTypes_map_no_value_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_assert(ecs_get(world, m, EcsType) == NULL);

    ecs_fini(world);
}

void MapTypes_map_invalid_key_type_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_string_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_assert(ecs_get(world, m, EcsType) == NULL);

    ecs_fini(world);
}

void MapTypes_map_invalid_key_type_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_f32_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_assert(ecs_get(world, m, EcsType) == NULL);

    ecs_fini(world);
}

void MapTypes_map_invalid_key_type_f64(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = ecs_id(ecs_f64_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_assert(ecs_get(world, m, EcsType) == NULL);

    ecs_fini(world);
}

void MapTypes_map_invalid_key_type_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = t,
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_assert(ecs_get(world, m, EcsType) == NULL);

    ecs_fini(world);
}

void MapTypes_map_enum_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    test_assert(c != 0);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_str(ecs_get_name(world, m), "M");

    meta_test_map(world, m, c, ecs_id(ecs_i32_t));

    ecs_fini(world);
}

void MapTypes_map_bitmask_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    test_assert(b != 0);

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "M"}),
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(m != 0);
    test_str(ecs_get_name(world, m), "M");

    meta_test_map(world, m, b, ecs_id(ecs_i32_t));

    ecs_fini(world);
}

void MapTypes_push_without_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t m = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i32_t),
        .type = s
    });

    ecs_map_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, m, &v);
    test_ok(ecs_meta_push(&cur));
    ecs_log_set_level(-4);
    test_fail(ecs_meta_push(&cur));
    test_int(cur.depth, 1);

    ecs_map_fini(&v);
    ecs_fini(world);
}

void MapTypes_remove_map_unregisters_type(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });
    test_assert(ecs_has(world, t, EcsType));
    test_assert(ecs_has(world, t, EcsTypeSerializer));

    ecs_remove(world, t, EcsMap);
    test_assert(!ecs_has(world, t, EcsMap));
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    ecs_fini(world);
}

void MapTypes_remove_constants_from_enum_used_as_map_key(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum(world, { .constants = {{"Red"}, {"Green"}} });
    ecs_entity_t m = ecs_map_type(world, {
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });
    test_assert(ecs_has(world, m, EcsTypeSerializer));

    test_expect_abort();
    ecs_remove(world, c, EcsConstants);
}

void MapTypes_remove_struct_used_as_map_value(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t m = ecs_map_type(world, {
        .key_type = ecs_id(ecs_i32_t),
        .type = t
    });
    test_assert(ecs_has(world, m, EcsTypeSerializer));

    test_expect_abort();
    ecs_remove(world, t, EcsStruct);
}

void MapTypes_delete_enum_used_as_map_key(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum(world, { .constants = {{"Red"}, {"Green"}} });
    ecs_entity_t m = ecs_map_type(world, {
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });
    test_assert(ecs_has(world, m, EcsTypeSerializer));

    ecs_delete(world, c);
    test_assert(!ecs_is_alive(world, c));
    test_assert(ecs_has(world, m, EcsMap));
    test_assert(!ecs_has(world, m, EcsType));
    test_assert(!ecs_has(world, m, EcsTypeSerializer));

    ecs_fini(world);
}

void MapTypes_remove_map_w_enum_key_type_info_to_json(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum(world, { .constants = {{"Red"}, {"Green"}} });
    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "M" }),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_remove(world, m, EcsMap);
    test_assert(!ecs_has(world, m, EcsType));
    test_assert(!ecs_has(world, m, EcsTypeSerializer));

    char *json = ecs_type_info_to_json(world, m);
    test_str(json, "0");
    ecs_os_free(json);

    ecs_fini(world);
}
