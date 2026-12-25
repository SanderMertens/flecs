#include <meta.h>

void meta_test_vector(
    ecs_world_t *world, 
    ecs_entity_t t, 
    ecs_entity_t elem_type) 
{
    const EcsComponent *ct = ecs_get(world, t, EcsComponent);
    test_assert(ct != NULL);
    test_int(ct->size, ECS_SIZEOF(ecs_vec_t));
    test_int(ct->alignment, ECS_ALIGNOF(ecs_vec_t));

    const EcsType *mt = ecs_get(world, t, EcsType);
    test_assert(mt != NULL);
    test_assert(mt->kind == EcsVectorType);

    const EcsVector *v = ecs_get(world, t, EcsVector);
    test_assert(v != NULL);
    test_assert(v->type == elem_type);
}

void VectorTypes_vector_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector_init(world, &(ecs_vector_desc_t){
        .entity = ecs_entity(world, {.name = "V"}),
        .type = ecs_id(ecs_bool_t)
    });

    test_assert(v != 0);
    test_str(ecs_get_name(world, v), "V");
    
    meta_test_vector(world, v, ecs_id(ecs_bool_t));

    ecs_fini(world);
}

void VectorTypes_vector_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector_init(world, &(ecs_vector_desc_t){
        .entity = ecs_entity(world, {.name = "V"}),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(v != 0);
    test_str(ecs_get_name(world, v), "V");
    
    meta_test_vector(world, v, ecs_id(ecs_i32_t));

    ecs_fini(world);
}

void VectorTypes_vector_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    ecs_entity_t v = ecs_vector_init(world, &(ecs_vector_desc_t){
        .entity = ecs_entity(world, {.name = "V"}),
        .type = t
    });

    test_assert(v != 0);
    test_str(ecs_get_name(world, v), "V");
    
    meta_test_vector(world, v, t);

    ecs_fini(world);
}

void VectorTypes_vector_w_short_notation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_vector(world, {
        .entity = ecs_entity(world, {.name = "V"}),
        .type = ecs_id(ecs_bool_t)
    });

    test_assert(a != 0);
    test_str(ecs_get_name(world, a), "V");
    test_assert(ecs_has(world, a, EcsVector));

    ecs_fini(world);
}

void VectorTypes_remove_vector_unregisters_type(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    test_assert(ecs_has(world, t, EcsType));
    test_assert(ecs_has(world, t, EcsTypeSerializer));

    ecs_remove(world, t, EcsVector);
    test_assert(!ecs_has(world, t, EcsVector));
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    ecs_fini(world);
}

void VectorTypes_remove_struct_used_in_vector(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t v = ecs_vector(world, { .type = t });
    test_assert(ecs_has(world, v, EcsTypeSerializer));

    test_expect_abort();
    ecs_remove(world, t, EcsStruct);
}

void VectorTypes_remove_vector_type_to_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Vec" }),
        .type = ecs_id(ecs_f32_t)
    });

    ecs_remove(world, t, EcsVector);
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    ecs_log_set_level(-4);
    test_assert(ecs_type_to_script(world, t) == NULL);

    ecs_fini(world);
}

void VectorTypes_redefine_same_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, { .type = ecs_id(ecs_f32_t) });

    ecs_entity_t e = ecs_new(world);
    ecs_vec_t *v = ecs_ensure_id(world, e, t, sizeof(ecs_vec_t));
    ecs_vec_append_t(NULL, v, float)[0] = 10;
    ecs_modified_id(world, e, t);

    ecs_set(world, t, EcsVector, { .type = ecs_id(ecs_f32_t) });

    const ecs_vec_t *ptr = ecs_get_id(world, e, t);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(ptr), 1);
    test_flt(ecs_vec_first_t(ptr, float)[0], 10);

    ecs_fini(world);
}

void VectorTypes_vector_wo_element_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_new(world);

    ecs_log_set_level(-4);
    ecs_set(world, t, EcsVector, { .type = 0 });

    test_assert(!ecs_has(world, t, EcsVector));
    test_assert(!ecs_has(world, t, EcsType));

    ecs_fini(world);
}

void VectorTypes_type_kind_vector_wo_element_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_new(world);
    ecs_set(world, t, EcsComponent, { .size = 16, .alignment = 8 });
    ecs_add(world, t, EcsVector);

    ecs_log_set_level(-4);
    ecs_set(world, t, EcsType, { .kind = EcsVectorType });

    test_assert(ecs_get(world, t, EcsVector)->type == 0);

    ecs_fini(world);
}

void VectorTypes_remove_component_of_element_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .members = {{ "x", ecs_id(ecs_f32_t) }}
    });
    test_assert(s != 0);

    ecs_entity_t v = ecs_vector(world, { .type = s });
    test_assert(v != 0);

    ecs_remove(world, s, EcsComponent);
    test_assert(!ecs_has(world, s, EcsType));
    test_assert(!ecs_has(world, s, EcsTypeSerializer));

    ecs_log_set_level(-4);
    ecs_modified(world, v, EcsType);
    test_assert(ecs_has(world, v, EcsVector));

    ecs_fini(world);
}

void VectorTypes_append_to_moved_vector(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    test_assert(t != 0);

    ecs_vec_t *src = ecs_ptr_new(world, t);
    ecs_vec_t *dst = ecs_ptr_new(world, t);
    ecs_vec_append_t(NULL, src, int32_t)[0] = 10;

    test_int(ecs_ptr_move(world, t, dst, src), 0);
    test_int(ecs_vec_count(dst), 1);
    test_int(ecs_vec_get_t(dst, int32_t, 0)[0], 10);

    test_int(ecs_vec_count(src), 0);
    test_int(ecs_vec_size(src), 0);
    ecs_vec_append_t(NULL, src, int32_t)[0] = 20;
    test_int(ecs_vec_count(src), 1);
    test_int(ecs_vec_get_t(src, int32_t, 0)[0], 20);

    ecs_ptr_free(world, t, src);
    ecs_ptr_free(world, t, dst);

    ecs_fini(world);
}

void VectorTypes_change_struct_used_in_vector(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t v = ecs_vector(world, { .type = t });
    test_assert(t != 0);
    test_assert(v != 0);

    ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "x", .type = ecs_id(ecs_i64_t)
    });

    ecs_vec_t *value = ecs_ptr_new(world, v);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, v, value);
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_set_int(&cur, 10), 0);
    test_int(ecs_meta_pop(&cur), 0);
    test_int(ecs_meta_next(&cur), 0);
    test_int(ecs_meta_push(&cur), 0);
    test_int(ecs_meta_set_int(&cur, 20), 0);
    test_int(ecs_meta_pop(&cur), 0);
    test_int(ecs_meta_pop(&cur), 0);

    char *str = ecs_ptr_to_expr(world, v, value);
    test_str(str, "[{x: 10}, {x: 20}]");
    ecs_os_free(str);

    ecs_ptr_free(world, v, value);

    ecs_fini(world);
}
