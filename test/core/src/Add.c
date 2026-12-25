#include <core.h>
#include <stdlib.h>
#include "../../../src/private_api.h"

void Add_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    
    ecs_fini(world);
}

void Add_component_again(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    
    ecs_fini(world);
}

void Add_2_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_add(world, e, Velocity);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    
    ecs_fini(world);
}

void Add_2_components_again(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    
    ecs_fini(world);
}

void Add_2_components_overlap(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    test_assert(!ecs_has(world, e, Mass));

    ecs_add(world, e, Velocity);
    ecs_add(world, e, Mass);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    test_assert(ecs_has(world, e, Mass));
    
    ecs_fini(world);
}

void Add_component_to_nonempty(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    ecs_add(world, e, Velocity);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Add_component_to_nonempty_again(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Add_component_to_nonempty_overlap(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_add(world, e, Position);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Add_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add_id(world, e, Tag);
    test_assert(ecs_has_id(world, e, Tag));

    ecs_fini(world);
}

void Add_add_entity(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_entity_t f = ecs_new(world);
    test_assert(f != 0);

    ecs_add_id(world, e, f);
    test_assert(ecs_has_id(world, e, f));
    
    ecs_fini(world);
}

void Add_remove_entity(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_entity_t f = ecs_new(world);
    test_assert(f != 0);

    ecs_add_id(world, e, f);
    test_assert(ecs_has_id(world, e, f));

    ecs_remove_id(world, e, f);
    test_assert(!ecs_has_id(world, e, f));
    
    ecs_fini(world);
}

void Add_add_0_entity(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, 0);
}

void Add_remove_0_entity(void) {
    install_test_abort();
    
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    test_expect_abort();

    ecs_remove_id(world, e, 0);
}

void Add_invalid_add_wildcard(void) {
    install_test_abort();
    
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, EcsWildcard);
}

void Add_invalid_add_pair_w_wildcard(void) {
    install_test_abort();
    
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(EcsWildcard, EcsWildcard));
}

void Add_invalid_add_pair_w_wildcard_rel(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(EcsWildcard, Tag));
}

void Add_invalid_add_pair_w_wildcard_obj(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(Tag, EcsWildcard));
}

void Add_invalid_add_any(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, EcsAny);
}

void Add_invalid_add_pair_w_any(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(EcsAny, EcsAny));
}

void Add_invalid_add_pair_w_any_rel(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(EcsAny, Tag));
}

void Add_invalid_add_pair_w_any_obj(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(Tag, EcsAny));
}

void Add_invalid_pair_w_0(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(0, 0));
}

void Add_invalid_pair_w_0_rel(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(0, Tag));
}

void Add_invalid_pair_w_0_obj(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    test_expect_abort();

    ecs_add_id(world, e, ecs_pair(Tag, 0));
}

void Add_add_random_id(void) {
    ecs_world_t *world = ecs_mini();

    for (int i = 0; i < 10; i ++) {
        ecs_entity_t id = rand() % (100 * 1000) + 1000;
        ecs_make_alive(world, id);
        test_assert(ecs_is_alive(world, id));
        ecs_entity_t e = ecs_new_w_id(world, id);
        test_assert(ecs_has_id(world, e, id));
    }

    ecs_fini(world);
}

void Add_table_of_added_not_alive_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, 5000);

    test_assert(ecs_has_id(world, e, 5000));
    test_assert(ecs_is_alive(world, 5000));
    test_assert(ecs_get_table(world, 5000) != NULL);
    test_int(ecs_get_type(world, 5000)->count, 0);

    ecs_fini(world);
}

void Add_table_of_added_not_alive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, 5000, 6000);

    test_assert(ecs_has_pair(world, e, 5000, 6000));

    test_assert(ecs_is_alive(world, 5000));
    test_assert(ecs_get_table(world, 5000) != NULL);
    test_int(ecs_get_type(world, 5000)->count, 0);

    test_assert(ecs_is_alive(world, 6000));
    test_assert(ecs_get_table(world, 6000) != NULL);
    test_int(ecs_get_type(world, 6000)->count, 0);

    ecs_fini(world);
}

void Add_validate_add_type_to_non_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    char *err = flecs_validate_add(world, e, ecs_id(EcsType));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_add_enum_to_tag_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_new(world);
    ecs_add_id(world, ecs_new(world), tag);

    char *err = flecs_validate_add(world, tag, ecs_id(EcsEnum));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_set_member_w_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t dead = ecs_new(world);
    ecs_delete(world, dead);

    char *err = flecs_validate_set(world, e, ecs_id(EcsMember),
        &(EcsMember){ .type = dead });
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_set_member_w_type_of_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_component(world, {
        .entity = ecs_new(world),
        .type = { .size = 4, .alignment = 4 }
    });
    ecs_entity_t m = ecs_new_w_pair(world, EcsChildOf, s);

    char *err = flecs_validate_set(world, m, ecs_id(EcsMember),
        &(EcsMember){ .type = s });
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_set_member_w_type_that_contains_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_component(world, {
        .entity = ecs_new(world),
        .type = { .size = 4, .alignment = 4 }
    });
    ecs_entity_t t = ecs_struct(world, {
        .members = {{ "s", s }}
    });
    ecs_entity_t m = ecs_new_w_pair(world, EcsChildOf, s);

    char *err = flecs_validate_set(world, m, ecs_id(EcsMember),
        &(EcsMember){ .type = t });
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_set_type_kind_wo_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_component(world, {
        .entity = ecs_new(world),
        .type = { .size = 4, .alignment = 4 }
    });

    char *err = flecs_validate_set(world, c, ecs_id(EcsType),
        &(EcsType){ .kind = EcsStructType });
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_add_on_delete_invalid_target_to_component_in_use(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t c = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);
    ecs_add_id(world, ecs_new(world), c);

    char *err = flecs_validate_add(world, c, ecs_pair(EcsOnDelete, tgt));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_add_on_delete_target_invalid_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t c = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    char *err = flecs_validate_add(world, c, ecs_pair(EcsOnDeleteTarget, tgt));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_add_on_instantiate_invalid_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t c = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    char *err = flecs_validate_add(world, c, ecs_pair(EcsOnInstantiate, tgt));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_set_struct_w_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_new(world);

    EcsStruct value = {0};
    ecs_vec_init_t(NULL, &value.members, ecs_member_t, 1);
    ecs_vec_append_t(NULL, &value.members, ecs_member_t)[0] =
        (ecs_member_t){ .name = "x", .type = s };

    char *err = flecs_validate_set(world, s, ecs_id(EcsStruct), &value);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_vec_fini_t(NULL, &value.members, ecs_member_t);

    ecs_fini(world);
}

void Add_validate_set_struct_w_member_wo_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_new(world);

    EcsStruct value = {0};
    ecs_vec_init_t(NULL, &value.members, ecs_member_t, 1);
    ecs_vec_append_t(NULL, &value.members, ecs_member_t)[0] =
        (ecs_member_t){ .name = "x" };

    char *err = flecs_validate_set(world, s, ecs_id(EcsStruct), &value);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_vec_fini_t(NULL, &value.members, ecs_member_t);

    ecs_fini(world);
}

void Add_validate_set_struct_w_member_wo_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_new(world);

    EcsStruct value = {0};
    ecs_vec_init_t(NULL, &value.members, ecs_member_t, 1);
    ecs_vec_append_t(NULL, &value.members, ecs_member_t)[0] =
        (ecs_member_t){ .type = ecs_id(ecs_i32_t) };

    char *err = flecs_validate_set(world, s, ecs_id(EcsStruct), &value);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_vec_fini_t(NULL, &value.members, ecs_member_t);

    ecs_fini(world);
}

void Add_validate_set_struct_w_member_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_new(world);

    EcsStruct value = {0};
    ecs_vec_init_t(NULL, &value.members, ecs_member_t, 1);
    ecs_vec_append_t(NULL, &value.members, ecs_member_t)[0] =
        (ecs_member_t){ .name = "x", .type = 8400 };

    char *err = flecs_validate_set(world, s, ecs_id(EcsStruct), &value);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_vec_fini_t(NULL, &value.members, ecs_member_t);

    ecs_fini(world);
}

void Add_validate_add_childof_exceeds_max_depth(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    for (int32_t i = 0; i < FLECS_DAG_DEPTH_MAX; i ++) {
        parent = ecs_new_w_pair(world, EcsChildOf, parent);
    }

    ecs_entity_t e = ecs_new(world);
    char *err = flecs_validate_add(world, e, ecs_childof(parent));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_set_enum_w_underlying_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t dead = ecs_new(world);
    ecs_delete(world, dead);

    char *err = flecs_validate_set(world, e, ecs_id(EcsEnum),
        &(EcsEnum){ .underlying_type = dead });
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_add_parent_to_builtin_entity(void) {
    ecs_world_t *world = ecs_mini();

    char *err = flecs_validate_add(world, EcsPrefab, ecs_id(EcsParent));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void Add_validate_add_singleton_to_other_entity(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSingleton);

    test_assert(flecs_validate_add(
        world, ecs_id(Position), ecs_id(Position)) == NULL);

    char *err = flecs_validate_add(world, ecs_new(world), ecs_id(Position));
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}
