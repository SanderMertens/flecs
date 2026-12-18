#include <meta.h>

void ArrayTypes_array_bool_1(void) {
    typedef struct {
        ecs_bool_t x[1];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 1}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 1);

    ecs_fini(world);
}

void ArrayTypes_array_bool_2(void) {
    typedef struct {
        ecs_bool_t x[2];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 2}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 2);

    ecs_fini(world);
}

void ArrayTypes_array_bool_3(void) {
    typedef struct {
        ecs_bool_t x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 3}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 3);

    ecs_fini(world);
}

void ArrayTypes_array_bool_1_before_i32_member(void) {
    typedef struct {
        ecs_bool_t x[1];
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 1},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 1);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void ArrayTypes_array_bool_2_before_i32_member(void) {
    typedef struct {
        ecs_bool_t x[2];
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 2},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 2);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void ArrayTypes_array_bool_3_before_i32_member(void) {
    typedef struct {
        ecs_bool_t x[3];
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 3},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 3);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void ArrayTypes_array_i32_3(void) {
    typedef struct {
        ecs_i32_t x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3},
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 3);

    ecs_fini(world);
}

void ArrayTypes_array_i32_3_before_i32_member(void) {
    typedef struct {
        ecs_i32_t x[3];
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 3);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void ArrayTypes_array_struct_bool_3(void) {
    typedef struct {
        ecs_bool_t x;
    } N1;

    typedef struct {
        N1 n_1[3];
    } T;

    ecs_world_t *world = ecs_init();
    
    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n, 3},
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, n_1, n, 3);

    ecs_fini(world);
}

void ArrayTypes_array_struct_bool_3_before_i32_member(void) {
    typedef struct {
        ecs_bool_t x;
    } N1;

    typedef struct {
        N1 n_1[3];
        int32_t x;
    } T;

    ecs_world_t *world = ecs_init();
    
    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n, 3},
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, n_1, n, 3);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void ArrayTypes_array_struct_array_bool_3(void) {
    typedef struct {
        ecs_bool_t x[2];
    } N1;

    typedef struct {
        N1 n_1[3];
        int32_t x;
    } T;

    ecs_world_t *world = ecs_init();
    
    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 2},
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n, 3},
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, n_1, n, 3);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void ArrayTypes_2_arrays_1_bool_1_i32(void) {
    typedef struct {
        ecs_bool_t x[3];
        ecs_i32_t y[2];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t), 3},
            {"y", ecs_id(ecs_i32_t), 2}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 3);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 2);

    ecs_fini(world);
}

void ArrayTypes_2_arrays_1_i32_1_bool(void) {
    typedef struct {
        ecs_i32_t x[3];
        ecs_bool_t y[2];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3},
            {"y", ecs_id(ecs_bool_t), 2}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 3);
    meta_test_member(world, t, T, y, ecs_id(ecs_bool_t), 2);

    ecs_fini(world);
}

void ArrayTypes_8_arrays_bool_w_padded_member(void) {
    typedef struct {
        ecs_bool_t a[1];
        ecs_i16_t p1;
        ecs_bool_t b[2];
        ecs_bool_t c[3];
        ecs_i32_t p2;
        ecs_bool_t d[4];
        ecs_bool_t e[5];
        ecs_bool_t f[6];
        ecs_bool_t g[7];
        ecs_i64_t p3;
        ecs_bool_t h[8];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"a", ecs_id(ecs_bool_t), 1},
            {"p1", ecs_id(ecs_i16_t), 1},
            {"b", ecs_id(ecs_bool_t), 2},
            {"c", ecs_id(ecs_bool_t), 3},
            {"p2", ecs_id(ecs_i32_t), 1},
            {"d", ecs_id(ecs_bool_t), 4},
            {"e", ecs_id(ecs_bool_t), 5},
            {"f", ecs_id(ecs_bool_t), 6},
            {"g", ecs_id(ecs_bool_t), 7},
            {"p3", ecs_id(ecs_i64_t), 1},
            {"h", ecs_id(ecs_bool_t), 8},
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, a, ecs_id(ecs_bool_t), 1);
    meta_test_member(world, t, T, p1, ecs_id(ecs_i16_t), 1);
    meta_test_member(world, t, T, b, ecs_id(ecs_bool_t), 2);
    meta_test_member(world, t, T, c, ecs_id(ecs_bool_t), 3);
    meta_test_member(world, t, T, p2, ecs_id(ecs_i32_t), 1);
    meta_test_member(world, t, T, d, ecs_id(ecs_bool_t), 4);
    meta_test_member(world, t, T, e, ecs_id(ecs_bool_t), 5);
    meta_test_member(world, t, T, f, ecs_id(ecs_bool_t), 6);
    meta_test_member(world, t, T, g, ecs_id(ecs_bool_t), 7);
    meta_test_member(world, t, T, p3, ecs_id(ecs_i64_t), 1);
    meta_test_member(world, t, T, h, ecs_id(ecs_bool_t), 8);

    ecs_fini(world);
}

void ArrayTypes_standaline_array_bool_1(void) {
    typedef struct {
        ecs_bool_t x[1];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 1
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", a}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, a, 0);

    ecs_fini(world);
}

void ArrayTypes_standaline_array_bool_2(void) {
    typedef struct {
        ecs_bool_t x[2];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 2
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", a}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, a, 0);

    ecs_fini(world);
}

void ArrayTypes_standaline_array_bool_3(void) {
    typedef struct {
        ecs_bool_t x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 3
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", a}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, a, 0);

    ecs_fini(world);
}

void ArrayTypes_array_of_standaline_array_bool_1(void) {
    typedef ecs_bool_t bool_1[1];
    typedef struct {
        bool_1 x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 1
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", a, 3}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, a, 3);

    ecs_fini(world);
}

void ArrayTypes_array_of_standaline_array_bool_2(void) {
    typedef ecs_bool_t bool_2[2];
    typedef struct {
        bool_2 x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 2
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", a, 3}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, a, 3);

    ecs_fini(world);
}

void ArrayTypes_array_of_standaline_array_bool_3(void) {
    typedef ecs_bool_t bool_2[3];
    typedef struct {
        bool_2 x[4];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 3
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", a, 4}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, a, 4);

    ecs_fini(world);
}

void ArrayTypes_array_w_short_notation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array(world, {
        .entity = ecs_entity(world, {.name = "A"}),
        .type = ecs_id(ecs_bool_t),
        .count = 3
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "A");
    test_assert(ecs_has(world, a, EcsArray));

    ecs_fini(world);
}

void ArrayTypes_direct_cycle(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_component(world, {
        .entity = ecs_entity(world, {.name = "A"}),
        .type.size = ECS_SIZEOF(ecs_i32_t),
        .type.alignment = ECS_ALIGNOF(ecs_i32_t)
    });

    test_expect_abort();

    ecs_array_init(world, &(ecs_array_desc_t){
        .entity = a,
        .type = a,
        .count = 1
    });
}

void ArrayTypes_indirect_cycle(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_component(world, {
        .entity = ecs_entity(world, {.name = "A"}),
        .type.size = ECS_SIZEOF(ecs_i32_t),
        .type.alignment = ECS_ALIGNOF(ecs_i32_t)
    });

    ecs_entity_t b = ecs_component(world, {
        .entity = ecs_entity(world, {.name = "B"}),
        .type.size = ECS_SIZEOF(ecs_i32_t),
        .type.alignment = ECS_ALIGNOF(ecs_i32_t)
    });

    ecs_array_init(world, &(ecs_array_desc_t){
        .entity = a,
        .type = b,
        .count = 1
    });

    test_expect_abort();

    ecs_array_init(world, &(ecs_array_desc_t){
        .entity = b,
        .type = a,
        .count = 1
    });
}

void ArrayTypes_array_count_overflow(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t t = ecs_array(world, {
        .type = ecs_id(ecs_i64_t),
        .count = 536870913
    });
    ecs_log_set_level(-1);

    test_assert(t != 0);
    test_assert(!ecs_has(world, t, EcsComponent));
    test_assert(!ecs_has(world, t, EcsType));

    ecs_fini(world);
}

void ArrayTypes_array_negative_count(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t t = ecs_array(world, {
        .type = ecs_id(ecs_i64_t),
        .count = -1
    });
    ecs_log_set_level(-1);

    test_assert(t != 0);
    test_assert(!ecs_has(world, t, EcsComponent));
    test_assert(!ecs_has(world, t, EcsType));

    ecs_fini(world);
}

void ArrayTypes_array_of_type_wo_reflection(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t elem = ecs_component(world, {
        .type = { .size = 4, .alignment = 4 }
    });

    ecs_log_set_level(-4);
    ecs_entity_t a = ecs_array(world, { .type = elem, .count = 2 });
    test_assert(!ecs_has(world, a, EcsType));

    ecs_entity_t v = ecs_vector(world, { .type = elem });
    test_assert(!ecs_has(world, v, EcsType));

    ecs_fini(world);
}

void ArrayTypes_remove_array_unregisters_type(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 2 });
    test_assert(ecs_has(world, t, EcsType));
    test_assert(ecs_has(world, t, EcsTypeSerializer));

    ecs_remove(world, t, EcsArray);
    test_assert(!ecs_has(world, t, EcsArray));
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    ecs_fini(world);
}

void ArrayTypes_remove_struct_used_in_array(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t a = ecs_array(world, { .type = t, .count = 2 });
    test_assert(ecs_has(world, a, EcsTypeSerializer));

    test_expect_abort();
    ecs_remove(world, t, EcsStruct);
}

void ArrayTypes_remove_array_used_in_struct(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 2 });
    ecs_entity_t s = ecs_struct(world, { .members = {{"a", a}} });
    test_assert(ecs_has(world, s, EcsTypeSerializer));

    test_expect_abort();
    ecs_remove(world, a, EcsArray);
}

void ArrayTypes_redefine_same_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array(world, { .type = ecs_id(ecs_f32_t), .count = 2 });

    ecs_entity_t e = ecs_new(world);
    float v[2] = {1, 2};
    ecs_set_id(world, e, a, sizeof(v), v);

    ecs_set(world, a, EcsArray, { .type = ecs_id(ecs_f32_t), .count = 2 });

    const float *ptr = ecs_get_id(world, e, a);
    test_assert(ptr != NULL);
    test_flt(ptr[0], 1);
    test_flt(ptr[1], 2);

    ecs_fini(world);
}
