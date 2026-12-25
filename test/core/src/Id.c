#include <core.h>
#include "../../../src/private_api.h"

void Id_0_is_wildcard(void) {
    test_assert( !ecs_id_is_wildcard(0) );
}

void Id_wildcard_is_wildcard(void) {
    test_assert( ecs_id_is_wildcard(EcsWildcard) );
}

void Id_any_is_wildcard(void) {
    test_assert( ecs_id_is_wildcard(EcsAny) );
}

void Id_entity_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t e = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(e) );
    ecs_fini(world);
}

void Id_pair_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    ecs_entity_t o = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ecs_pair(r, o)) );
    ecs_fini(world);
}

void Id_pair_w_rel_wildcard_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t o = ecs_new(world);
    test_assert( ecs_id_is_wildcard(ecs_pair(EcsWildcard, o)) );
    ecs_fini(world);
}

void Id_pair_w_obj_wildcard_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( ecs_id_is_wildcard(ecs_pair(r, EcsWildcard)) );
    ecs_fini(world);
}

void Id_pair_w_wildcard_wildcard_is_wildcard(void) {
    test_assert( ecs_id_is_wildcard(ecs_pair(EcsWildcard, EcsWildcard)) );
}

void Id_pair_w_rel_any_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t o = ecs_new(world);
    test_assert( ecs_id_is_wildcard(ecs_pair(EcsAny, o)) );
    ecs_fini(world);
}

void Id_pair_w_obj_any_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( ecs_id_is_wildcard(ecs_pair(r, EcsAny)) );
    ecs_fini(world);
}

void Id_pair_w_any_any_is_wildcard(void) {
    test_assert( ecs_id_is_wildcard(ecs_pair(EcsAny, EcsAny)) );
}

void Id_pair_w_override_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ECS_AUTO_OVERRIDE | ecs_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_pair_w_toggle_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ECS_TOGGLE | ecs_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_tag_id_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t t = ecs_new(world);
    test_assert( ecs_id_is_tag(world, t));
    ecs_fini(world);
}

void Id_component_id_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( !ecs_id_is_tag(world, ecs_id(Position)));
    ecs_fini(world);
}

void Id_pair_id_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    ecs_entity_t o = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ecs_pair(r, o)));
    ecs_fini(world);
}

void Id_pair_id_w_rel_component_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t o = ecs_new(world);
    test_assert( !ecs_id_is_tag(world, ecs_pair(ecs_id(Position), o)));
    ecs_fini(world);
}

void Id_pair_id_w_obj_component_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_tag(world, ecs_pair(r, ecs_id(Position))));
    ecs_fini(world);
}

void Id_pair_id_w_rel_component_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( !ecs_id_is_tag(world, ecs_pair(ecs_id(Position), EcsWildcard)));
    ecs_fini(world);
}

void Id_pair_id_w_tag_property_w_obj_component_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t r = ecs_new_w_id(world, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_pair(r, ecs_id(Position))));
    ecs_fini(world);
}

void Id_pair_id_w_tag_property_w_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t r = ecs_new_w_id(world, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_pair_w_rel_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t o = ecs_new(world);
    test_assert( !ecs_id_is_tag(world, ecs_pair(EcsWildcard, o)));
    ecs_fini(world);
}

void Id_pair_w_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_tag(world, ecs_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_pair_w_rel_tag_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    ecs_add_id(world, r, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_pair_w_wildcard_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( !ecs_id_is_tag(world, ecs_pair(EcsWildcard, EcsWildcard)));
    ecs_fini(world);
}

void Id_pair_w_rel_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t o = ecs_new(world);
    test_assert( !ecs_id_is_tag(world, ecs_pair(EcsAny, o)));
    ecs_fini(world);
}

void Id_pair_w_obj_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_tag(world, ecs_pair(r, EcsAny)));
    ecs_fini(world);
}

void Id_pair_w_rel_tag_obj_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    ecs_add_id(world, r, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_pair(r, EcsAny)));
    ecs_fini(world);
}

void Id_pair_w_any_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( !ecs_id_is_tag(world, ecs_pair(EcsAny, EcsAny)));
    ecs_fini(world);
}

void Id_id_w_override_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( ecs_id_is_tag(world, ECS_AUTO_OVERRIDE | ecs_id(Position)));
    ecs_fini(world);
}

void Id_id_w_toggle_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( ecs_id_is_tag(world, ECS_TOGGLE | ecs_id(Position)));
    ecs_fini(world);
}

void Id_pair_id_override_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t o = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ECS_AUTO_OVERRIDE | ecs_pair(ecs_id(Position), o)));
    ecs_fini(world);
}

void Id_pair_id_toggle_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t o = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ECS_TOGGLE | ecs_pair(ecs_id(Position), o)));
    ecs_fini(world);
}

void Id_make_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_entity_t t = ecs_new(world);
    ecs_id_t id = ecs_make_pair(r, t);

    test_assert( ecs_pair_first(world, id) == r);
    test_assert( ecs_pair_second(world, id) == t);

    ecs_fini(world);
}

void Id_make_pair_of_pair(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_entity_t t = ecs_new(world);
    ecs_id_t id = ecs_make_pair(r, t);

    test_expect_abort();
    ecs_make_pair(id, t);
}

void Id_make_pair_of_pair_tgt(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_entity_t t = ecs_new(world);
    ecs_id_t id = ecs_make_pair(r, t);

    test_expect_abort();
    ecs_make_pair(r, id);
}

void Id_0_entity(void) {
    ecs_world_t *world = ecs_mini();

    ecs_id_t id = ecs_id_from_str(world, "#0");
    test_assert(id == 0);

    ecs_fini(world);
}

void Id_entity_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_id_t id = ecs_id_from_str(world, "Foo");
    test_assert(id != 0);
    test_assert(id == Foo);

    ecs_fini(world);
}

void Id_unresolved_entity_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ecs_id_t id = ecs_id_from_str(world, "Foo");
    test_assert(id == 0);

    ecs_fini(world);
}

void Id_scoped_entity_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, {.name = "Parent"});
    ecs_entity_t child = ecs_entity(world, {.name = "Child", .parent = parent});

    ecs_id_t id = ecs_id_from_str(world, "Parent.Child");
    test_assert(id != 0);
    test_assert(id == child);

    ecs_fini(world);
}

void Id_template_entity_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t foo = ecs_entity(world, {.name = "Foo<Bar>"});

    ecs_id_t id = ecs_id_from_str(world, "Foo<Bar>");
    test_assert(id != 0);
    test_assert(id == foo);

    ecs_fini(world);
}

void Id_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, Tgt)");
    test_assert(id != 0);
    test_assert(id == ecs_pair(Rel, Tgt));

    ecs_fini(world);
}

void Id_unresolved_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, Tgt)");
    test_assert(id == 0);

    ecs_fini(world);
}

void Id_wildcard_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, *)");
    test_assert(id != 0);
    test_assert(id == ecs_pair(Rel, EcsWildcard));

    ecs_fini(world);
}

void Id_any_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, _)");
    test_assert(id != 0);
    test_assert(id == ecs_pair(Rel, EcsAny));

    ecs_fini(world);
}

void Id_invalid_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, Tgt");
    test_assert(id == 0);

    ecs_fini(world);
}

void Id_pair_from_str_too_many_args(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Obj);

    ecs_log_set_level(-4);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, Tgt, Obj)");
    test_assert(id == 0);

    ecs_fini(world);
}

void Id_value_pair_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ecs_value_pair(r, 10)) );
    ecs_fini(world);
}

void Id_value_pair_w_rel_wildcard_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( ecs_id_is_wildcard(ecs_value_pair(EcsWildcard, 10)) );
    ecs_fini(world);
}

void Id_value_pair_w_obj_wildcard_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ecs_value_pair(r, EcsWildcard)) );
    ecs_fini(world);
}

void Id_value_pair_w_wildcard_wildcard_is_wildcard(void) {
    test_assert( ecs_id_is_wildcard(ecs_value_pair(EcsWildcard, EcsWildcard)) );
}

void Id_value_pair_w_rel_any_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( ecs_id_is_wildcard(ecs_value_pair(EcsAny, 10)) );
    ecs_fini(world);
}

void Id_value_pair_w_obj_any_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ecs_value_pair(r, EcsAny)) );
    ecs_fini(world);
}

void Id_value_pair_w_any_any_is_wildcard(void) {
    test_assert( ecs_id_is_wildcard(ecs_value_pair(EcsAny, EcsAny)) );
}

void Id_value_pair_w_override_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ECS_AUTO_OVERRIDE | ecs_value_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_value_pair_w_toggle_is_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( !ecs_id_is_wildcard(ECS_TOGGLE | ecs_value_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_value_pair_id_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, 10)));
    ecs_fini(world);
}

void Id_value_pair_id_w_rel_component_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( !ecs_id_is_tag(world, ecs_value_pair(ecs_id(Position), 10)));
    ecs_fini(world);
}

void Id_value_pair_id_w_obj_component_is_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, 1)));
    ecs_fini(world);
}

void Id_value_pair_id_w_rel_component_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( !ecs_id_is_tag(world, ecs_value_pair(ecs_id(Position), EcsWildcard)));
    ecs_fini(world);
}

void Id_value_pair_id_w_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_value_pair_id_w_tag_property_w_obj_component_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t r = ecs_new_w_id(world, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, 10)));
    ecs_fini(world);
}

void Id_value_pair_id_w_tag_property_w_obj_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ecs_entity_t r = ecs_new_w_id(world, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, EcsWildcard)));
    ecs_fini(world);
}

void Id_value_pair_w_rel_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( !ecs_id_is_tag(world, ecs_value_pair(EcsWildcard, 10)));
    ecs_fini(world);
}

void Id_value_pair_w_wildcard_wildcard_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( !ecs_id_is_tag(world, ecs_value_pair(EcsWildcard, EcsWildcard)));
    ecs_fini(world);
}

void Id_value_pair_w_rel_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( !ecs_id_is_tag(world, ecs_pair(EcsAny, 10)));
    ecs_fini(world);
}

void Id_value_pair_w_obj_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, EcsAny)));
    ecs_fini(world);
}

void Id_value_pair_w_rel_tag_obj_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t r = ecs_new(world);
    ecs_add_id(world, r, EcsPairIsTag);
    test_assert( ecs_id_is_tag(world, ecs_value_pair(r, EcsAny)));
    ecs_fini(world);
}

void Id_value_pair_w_any_any_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    test_assert( !ecs_id_is_tag(world, ecs_value_pair(EcsAny, EcsAny)));
    ecs_fini(world);
}

void Id_value_pair_id_override_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( ecs_id_is_tag(world, ECS_AUTO_OVERRIDE | ecs_value_pair(ecs_id(Position), 10)));
    ecs_fini(world);
}

void Id_value_pair_id_toggle_is_tag(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    test_assert( ecs_id_is_tag(world, ECS_TOGGLE | ecs_value_pair(ecs_id(Position), 10)));
    ecs_fini(world);
}

void Id_value_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, @10)");
    test_assert(id != 0);
    test_assert(id == ecs_value_pair(Rel, 10));

    ecs_fini(world);
}

void Id_value_wildcard_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, @*)");
    test_assert(id != 0);
    test_assert(id == ecs_value_pair(Rel, EcsWildcard));

    ecs_fini(world);
}

void Id_value_any_pair_from_str(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_id_t id = ecs_id_from_str(world, "(Rel, @_)");
    test_assert(id != 0);
    test_assert(id == ecs_value_pair(Rel, EcsAny));

    ecs_fini(world);
}

void Id_value_pair_match_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    test_assert(!ecs_id_match(ecs_pair(Rel, Tgt), ecs_value_pair(Rel, Tgt)));

    ecs_fini(world);
}

void Id_value_wildcard_pair_match_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    test_assert(!ecs_id_match(ecs_pair(Rel, Tgt), ecs_value_pair(Rel, EcsWildcard)));

    ecs_fini(world);
}

void Id_pair_match_value_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    test_assert(!ecs_id_match(ecs_value_pair(Rel, Tgt), ecs_pair(Rel, Tgt)));

    ecs_fini(world);
}

void Id_wildcard_pair_match_value_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    test_assert(ecs_id_match(ecs_value_pair(Rel, Tgt), ecs_pair(Rel, EcsWildcard)));

    ecs_fini(world);
}

void Id_long_entity_from_str(void) {
    ecs_world_t *world = ecs_init();

    char buf[400];
    memset(buf, 'A', sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    ecs_id_t id = ecs_id_from_str(world, buf);
    test_assert(id == 0);

    ecs_fini(world);
}

void Id_toggle_id_is_valid(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    test_assert(ecs_id_is_valid(world, ECS_TOGGLE | e));

    ecs_fini(world);
}

void Id_toggle_id_w_not_alive_entity_is_valid(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_id_is_valid(world, ECS_TOGGLE | e));

    ecs_fini(world);
}

void Id_in_use_from_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_world_t *stage = ecs_stage_new(world);
    test_bool(ecs_id_in_use(stage, ecs_id(Position)), false);

    ecs_insert(world, ecs_value(Position, {10, 20}));
    test_bool(ecs_id_in_use(stage, ecs_id(Position)), true);

    ecs_stage_free(stage);
    ecs_fini(world);
}

void Id_get_flags_from_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new_w_id(world, EcsExclusive);
    ecs_entity_t tgt = ecs_new(world);
    ecs_add_pair(world, ecs_new(world), rel, tgt);

    ecs_world_t *stage = ecs_stage_new(world);
    ecs_flags32_t flags = ecs_id_get_flags(stage, ecs_pair(rel, tgt));
    test_assert(flags & EcsIdExclusive);
    test_uint(flags, ecs_id_get_flags(world, ecs_pair(rel, tgt)));

    ecs_stage_free(stage);
    ecs_fini(world);
}

void Id_validate_set_value_checked_component(void) {
    test_assert(flecs_validate_set_value_checked(ecs_id(EcsComponent)));
}

void Id_pair_from_str_from_stage(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_id_t id = ecs_id_from_str(stage, "(Rel, Tgt)");
    test_assert(id != 0);
    test_assert(id == ecs_pair(Rel, Tgt));

    ecs_fini(world);
}
