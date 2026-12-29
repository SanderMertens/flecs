#include <core.h>
#include "../../../src/private_api.h"

static ECS_COMPONENT_DECLARE(Position);

void NonFragmentingChildOf_delete_parent_w_child_used_as_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t user = ecs_new_w_id(world, child);

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, user));
    test_assert(!ecs_has_id(world, user, child));

    ecs_fini(world);
}

static void CountChildOfOnRemove(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    *count += it->count;
}

void NonFragmentingChildOf_remove_all_parent_w_childof_observer(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t b = ecs_new_w_parent(world, parent, NULL);

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent) }},
        .events = {EcsOnRemove},
        .callback = CountChildOfOnRemove,
        .ctx = &count
    });

    ecs_remove_all(world, ecs_id(EcsParent));

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(!ecs_has(world, a, EcsParent));
    test_assert(!ecs_has(world, b, EcsParent));
    test_int(count, 2);

    ecs_fini(world);
}

void NonFragmentingChildOf_child_count_after_delete_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);
    test_int(world->non_fragmenting_child_count, 1);

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

static int32_t count_children_in_table(
    ecs_world_t *world,
    const ecs_component_record_t *cr,
    ecs_table_t *table)
{
    ecs_entity_t parent = ECS_PAIR_SECOND(flecs_component_get_id(cr));
    ecs_iter_t it = ecs_each(world, EcsParent);
    int32_t count = 0;
    while (ecs_each_next(&it)) {
        if (it.table != table) {
            continue;
        }
        const EcsParent *parents = ecs_field(&it, EcsParent, 0);
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            count += (uint32_t)parents[i].value == parent;
        }
    }
    return count;
}

typedef struct ReproObserverCtx {
    int32_t invoked;
    ecs_entity_t entity;
    ecs_entity_t source;
    Position child_position;
    Position parent_position;
} ReproObserverCtx;

static ReproObserverCtx repro_observer_ctx;

static void ReproDummyObserver(ecs_iter_t *it) {
    test_int(it->count, 1);

    Position *child_position = ecs_field(it, Position, 0);
    Position *parent_position = ecs_field(it, Position, 1);
    test_assert(child_position != NULL);
    test_assert(parent_position != NULL);

    repro_observer_ctx.invoked ++;
    repro_observer_ctx.entity = it->entities[0];
    repro_observer_ctx.source = it->sources[1];
    repro_observer_ctx.child_position = child_position[0];
    repro_observer_ctx.parent_position = parent_position[0];
}

void NonFragmentingChildOf_set_parent_no_ordered_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 1);
    test_int(children.ids[0], child);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_ordered_children_before_set_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);
    test_assert(ecs_has_id(world, parent, EcsOrderedChildren));

    ecs_entity_t child_1 = ecs_new(world);
    ecs_entity_t child_2 = ecs_new(world);
    ecs_set(world, child_2, EcsParent, {parent});
    ecs_set(world, child_1, EcsParent, {parent});

    test_assert(ecs_has_id(world, parent, EcsOrderedChildren));

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 2);
    test_uint(children.ids[0], child_2);
    test_uint(children.ids[1], child_1);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_ordered_children_after_set_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add_id(world, parent, EcsOrderedChildren);

    test_assert(ecs_has_id(world, parent, EcsOrderedChildren));

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 1);
    test_int(children.ids[0], child);

    ecs_fini(world);
}

void NonFragmentingChildOf_set_0_parent(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    test_expect_abort();
    ecs_insert(world, ecs_value(EcsParent, {0}));
}

void NonFragmentingChildOf_set_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { parent });
    
    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 1);
    test_int(children.ids[0], child);

    ecs_fini(world);
}

void NonFragmentingChildOf_insert_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    
    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 1);
    test_int(children.ids[0], child);

    ecs_fini(world);
}

void NonFragmentingChildOf_remove_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child);
    }

    ecs_remove(world, child, EcsParent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_clear_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child);
    }

    ecs_clear(world, child);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child);
    }

    ecs_delete(world, child);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_named_child_recycle_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parents[4], children[4];
    for (int i = 0; i < 4; i ++) {
        parents[i] = ecs_new(world);
        children[i] = ecs_new_w_parent(world, parents[i], "child");
        test_assert(children[i] != 0);
        test_assert(ecs_lookup_child(world, parents[i], "child") == children[i]);
    }

    for (int i = 0; i < 4; i ++) {
        ecs_delete(world, children[i]);
        test_assert(!ecs_is_alive(world, children[i]));
    }

    test_assert(ecs_lookup(world, "child") == 0);

    for (int i = 0; i < 4; i ++) {
        ecs_entity_t child = ecs_new_w_parent(world, parents[i], "child");
        test_assert(child != 0);
        test_assert(child != children[i]);
        test_assert(ecs_is_alive(world, child));
        test_assert(ecs_get_parent(world, child) == parents[i]);
        test_str(ecs_get_name(world, child), "child");
        test_assert(ecs_lookup_child(world, parents[i], "child") == child);
    }

    test_assert(ecs_lookup(world, "child") == 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child);
    } {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_b);
        test_int(children.count, 0);
    }

    ecs_set(world, child, EcsParent, {parent_b});

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 0);
    } {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_b);
        test_int(children.count, 1);
        test_int(children.ids[0], child);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_set_parent_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_remove_parent_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
    }

    ecs_remove(world, child_a, EcsParent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_b);
    }

    ecs_remove(world, child_b, EcsParent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_clear_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
    }

    ecs_clear(world, child_a);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_b);
    }

    ecs_clear(world, child_b);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
    }

    ecs_delete(world, child_a);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_b);
    }

    ecs_delete(world, child_b);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_reparent_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_a });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
    }

    ecs_set(world, child_a, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child_b);
    }
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_b);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_set(world, child_b, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 0);
    }
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_b);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_delete(world, parent_a);

    test_assert(!ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(ecs_is_alive(world, child_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a_1 = ecs_new(world);
    ecs_set(world, child_a_1, EcsParent, { parent_a });
    ecs_entity_t child_a_2 = ecs_new(world);
    ecs_set(world, child_a_2, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a_1);
        test_int(children.ids[1], child_a_2);
    }

    ecs_delete(world, parent_a);

    test_assert(!ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, child_a_1));
    test_assert(!ecs_is_alive(world, child_a_2));
    test_assert(ecs_is_alive(world, child_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_mixed_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);

    ecs_entity_t child_a_1 = ecs_new(world);
    ecs_set(world, child_a_1, EcsParent, { parent_a });
    ecs_entity_t child_a_2 = ecs_new(world);
    ecs_add_pair(world, child_a_2, EcsChildOf, parent_a);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a_1);
        test_int(children.ids[1], child_a_2);
    }

    ecs_delete(world, parent_a);

    test_assert(!ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, child_a_1));
    test_assert(!ecs_is_alive(world, child_a_2));

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_appends(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_b = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_c = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_set(world, child_b, EcsParent, { parent });

    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_c);
        test_int(children.ids[2], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_other_parent_and_back_appends(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);
    ecs_entity_t other = ecs_new(world);

    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_b = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_c = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_set(world, child_b, EcsParent, { other });
    test_uint(ecs_get_parent(world, child_b), other);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_c);
    }

    ecs_set(world, child_b, EcsParent, { parent });
    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_c);
        test_int(children.ids[2], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_set_same_parent_twice_keeps_order(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });
    ecs_entity_t child_c = ecs_new(world);
    ecs_set(world, child_c, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_set(world, child_b, EcsParent, { parent });

    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_add_childof_to_parent_component_appends(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });
    ecs_entity_t child_c = ecs_new(world);
    ecs_set(world, child_c, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_add_pair(world, child_b, EcsChildOf, parent);

    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_c);
        test_int(children.ids[2], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_deferred_set_same_parent_keeps_order(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });
    ecs_entity_t child_c = ecs_new(world);
    ecs_set(world, child_c, EcsParent, { parent });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, child_b, EcsParent, { parent });
    ecs_merge(stage_1);

    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_deferred_convert_childof_to_parent_appends(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_b = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_c = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, child_b, EcsParent, { parent });
    ecs_merge(stage_1);

    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_c);
        test_int(children.ids[2], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_remove_parent_then_add_childof_appends_last(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent });
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent });
    ecs_entity_t child_c = ecs_new(world);
    ecs_set(world, child_c, EcsParent, { parent });

    /* Removing Parent unparents the entity, so adding it back to the same
     * parent is a new parent assignment that appends to the back. */
    ecs_remove(world, child_b, EcsParent);
    ecs_add_pair(world, child_b, EcsChildOf, parent);

    test_uint(ecs_get_parent(world, child_b), parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_c);
        test_int(children.ids[2], child_b);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_reparent_to_other_parent_appends_last(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_a });
    ecs_entity_t existing = ecs_new(world);
    ecs_set(world, existing, EcsParent, { parent_b });

    ecs_set(world, child_a, EcsParent, { parent_b });

    {
        const ecs_entities_t children =
            ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child_b);
    }

    {
        const ecs_entities_t children =
            ecs_get_ordered_children(world, parent_b);
        test_int(children.count, 2);
        test_int(children.ids[0], existing);
        test_int(children.ids[1], child_a);
    }

    ecs_set(world, child_a, EcsParent, { parent_a });

    {
        const ecs_entities_t children =
            ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 2);
        test_int(children.ids[0], child_b);
        test_int(children.ids[1], child_a);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_w_mixed_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a_1 = ecs_new(world);
    ecs_set(world, child_a_1, EcsParent, { parent_a });
    ecs_entity_t child_a_2 = ecs_new(world);
    ecs_add_pair(world, child_a_2, EcsChildOf, parent_a);

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 2);
        test_int(children.ids[0], child_a_1);
        test_int(children.ids[1], child_a_2);
    }

    ecs_delete(world, parent_a);

    test_assert(!ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, child_a_1));
    test_assert(!ecs_is_alive(world, child_a_2));
    test_assert(ecs_is_alive(world, child_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_nested_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_new(world);
    ecs_add_id(world, root, EcsOrderedChildren);
    
    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_set(world, parent_a, EcsParent, { root });

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, root);
        test_int(children.count, 1);
        test_int(children.ids[0], parent_a);
    }
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(ecs_is_alive(world, parent_b));
    test_assert(ecs_is_alive(world, child_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_nested_mixed_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_new(world);
    ecs_add_id(world, root, EcsOrderedChildren);
    
    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_set(world, parent_a, EcsParent, { root });

    ecs_entity_t child_a = ecs_new(world);
    ecs_add_pair(world, child_a, EcsChildOf, parent_a );

    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);
    ecs_add_pair(world, parent_b, EcsChildOf, root);

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, root);
        test_int(children.count, 2);
        test_int(children.ids[0], parent_a);
        test_int(children.ids[1], parent_b);
    }
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }
    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent_b);
        test_int(children.count, 1);
        test_int(children.ids[0], child_b);
    }

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(!ecs_is_alive(world, parent_b));
    test_assert(!ecs_is_alive(world, child_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_remove_ordered_children_trait_w_children(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent } );

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    test_expect_abort();
    ecs_remove_id(world, parent, EcsOrderedChildren);
}

void NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_child(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent } );

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child_a);
    }

    ecs_delete(world, child_a);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }
    
    ecs_remove_id(world, parent, EcsOrderedChildren);

    test_assert(!ecs_has_id(world, parent, EcsOrderedChildren));
    
    ecs_fini(world);
}

void NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_children(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent } );
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent } );
    ecs_entity_t child_c = ecs_new(world);
    ecs_set(world, child_c, EcsParent, { parent } );

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_delete(world, child_a);
    ecs_delete(world, child_b);
    ecs_delete(world, child_c);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }
    
    ecs_remove_id(world, parent, EcsOrderedChildren);

    test_assert(!ecs_has_id(world, parent, EcsOrderedChildren));
    
    ecs_fini(world);
}

void NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_children_reverse(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent } );
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent } );
    ecs_entity_t child_c = ecs_new(world);
    ecs_set(world, child_c, EcsParent, { parent } );

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_int(children.ids[0], child_a);
        test_int(children.ids[1], child_b);
        test_int(children.ids[2], child_c);
    }

    ecs_delete(world, child_c);
    ecs_delete(world, child_b);
    ecs_delete(world, child_a);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 0);
    }
    
    ecs_remove_id(world, parent, EcsOrderedChildren);

    test_assert(!ecs_has_id(world, parent, EcsOrderedChildren));
    
    ecs_fini(world);
}

void NonFragmentingChildOf_clear_parent_w_ordered_children_trait(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { parent } );

    ecs_clear(world, parent);

    test_assert(!ecs_has_id(world, parent, EcsOrderedChildren));
    test_assert(ecs_get_parent(world, child) == parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_int(children.ids[0], child);
    }

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_get_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_parent(world, child_a) == parent_a);
    test_assert(ecs_get_parent(world, child_b) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_parent_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_parent(world, child_a) == parent_a);
    test_assert(ecs_get_parent(world, child_b) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_parent_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t parent_a = ecs_new_w(world, Position);
    ecs_entity_t parent_b = ecs_new_w(world, Position);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_parent(world, child_a) == parent_a);
    test_assert(ecs_get_parent(world, child_b) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_parent_4(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t child_a = ecs_new_w(world, Position);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new_w(world, Position);
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_parent(world, child_a) == parent_a);
    test_assert(ecs_get_parent(world, child_b) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_parent_5(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t child_a = ecs_entity(world, { .name = "a" });
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_entity(world, { .name = "b" });
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_parent(world, child_a) == parent_a);
    test_assert(ecs_get_parent(world, child_b) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_parent_6(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t child_a = ecs_entity(world, { .name = "a" });
    ecs_add(world, child_a, Position);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_entity(world, { .name = "b" });
    ecs_add(world, child_b, Position);
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_parent(world, child_a) == parent_a);
    test_assert(ecs_get_parent(world, child_b) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_add_id(world, parent_a, EcsOrderedChildren);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_add_id(world, parent_b, EcsOrderedChildren);

    ecs_entity_t child_a = ecs_new(world);
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(ecs_get_target(world, child_a, EcsChildOf, 0) == parent_a);
    test_assert(ecs_get_target(world, child_b, EcsChildOf, 0) == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table = ecs_get_table(world, c);
    test_assert(table != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
    test_int(count_children_in_table(world, cr, table), 1);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 1);
    test_uint(entities.ids[0], c);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    ecs_table_t *t1 = ecs_get_table(world, c_1);
    test_assert(t1 == ecs_get_table(world, c_2));

    test_assert(count_children_in_table(world, cr, t1) != 0);
    test_int(count_children_in_table(world, cr, t1), 2);

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_table_t *t2 = ecs_get_table(world, c_1);
    test_assert(t2 == ecs_get_table(world, c_2));
    test_assert(t1 != t2);

    test_assert(count_children_in_table(world, cr, t2) != 0);

    test_int(count_children_in_table(world, cr, t2), 2);
    test_assert(count_children_in_table(world, cr, t1) == 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);

    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_table_t *t3 = ecs_get_table(world, c_1);
    test_assert(t3 == ecs_get_table(world, c_2));
    test_assert(t3 != t2);

    test_assert(count_children_in_table(world, cr, t3) != 0);

    test_int(count_children_in_table(world, cr, t3), 2);
    test_assert(count_children_in_table(world, cr, t1) == 0);
    test_assert(count_children_in_table(world, cr, t2) == 0);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 2);
    test_uint(entities.ids[0], c_1);
    test_uint(entities.ids[1], c_2);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_set_parent_after_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr == NULL);

    ecs_entity_t c = ecs_new_w_id(world, Foo);

    {
        ecs_table_t *table = ecs_get_table(world, c);
        test_assert(table != NULL);
    }

    ecs_set(world, c, EcsParent, {p});

    cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    {
        ecs_table_t *table = ecs_get_table(world, c);
        test_assert(table != NULL);

        test_assert(count_children_in_table(world, cr, table) != 0);

        test_assert(ecs_get_table(world, c) == table);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table), 1);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 1);
    test_uint(entities.ids[0], c);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table_a = ecs_get_table(world, c);
    test_assert(table_a != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    {
        test_assert(count_children_in_table(world, cr, table_a) != 0);

        test_assert(ecs_get_table(world, c) == table_a);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_a), 1);
    }

    ecs_add(world, c, Foo);

    ecs_table_t *table_b = ecs_get_table(world, c);
    test_assert(table_b != NULL);

    {
        test_int(count_children_in_table(world, cr, table_a), 0);
    }

    {
        test_assert(count_children_in_table(world, cr, table_b) != 0);

        test_assert(ecs_get_table(world, c) == table_b);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_b), 1);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 1);
    test_uint(entities.ids[0], c);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w(world, Foo);
    ecs_set(world, c, EcsParent, {p});
    ecs_table_t *table_a = ecs_get_table(world, c);
    test_assert(table_a != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    {
        test_assert(count_children_in_table(world, cr, table_a) != 0);

        test_assert(ecs_get_table(world, c) == table_a);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_a), 1);
    }

    ecs_remove(world, c, Foo);
    test_assert(!ecs_has(world, c, Foo));

    ecs_table_t *table_b = ecs_get_table(world, c);
    test_assert(table_b != NULL);

    {
        test_int(count_children_in_table(world, cr, table_a), 0);
    }

    {
        test_assert(count_children_in_table(world, cr, table_b) != 0);

        test_assert(ecs_get_table(world, c) == table_b);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_b), 1);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 1);
    test_uint(entities.ids[0], c);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_after_remove_all(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w(world, Foo);
    ecs_set(world, c, EcsParent, {p});
    ecs_table_t *table_a = ecs_get_table(world, c);
    test_assert(table_a != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    {
        test_assert(count_children_in_table(world, cr, table_a) != 0);

        test_assert(ecs_get_table(world, c) == table_a);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_a), 1);
    }

    ecs_remove_all(world, Foo);
    test_assert(!ecs_has(world, c, Foo));

    ecs_table_t *table_b = ecs_get_table(world, c);
    test_assert(table_b != NULL);

    {
        test_int(count_children_in_table(world, cr, table_a), 0);
    }

    {
        test_assert(count_children_in_table(world, cr, table_b) != 0);

        test_assert(ecs_get_table(world, c) == table_b);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_b), 1);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 1);
    test_uint(entities.ids[0], c);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w(world, Foo);
    ecs_set(world, c, EcsParent, {p});
    ecs_table_t *table_a = ecs_get_table(world, c);
    test_assert(table_a != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    {
        test_assert(count_children_in_table(world, cr, table_a) != 0);

        test_assert(ecs_get_table(world, c) == table_a);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_a), 1);
    }

    ecs_clear(world, c);

    ecs_table_t *table_b = ecs_get_table(world, c);
    test_assert(table_b != NULL);

    {
        test_int(count_children_in_table(world, cr, table_a), 0);
    }

    {
        test_int(count_children_in_table(world, cr, table_b), 0);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new(world);
    ecs_table_t *root = ecs_get_table(world, c);

    ecs_set(world, c, EcsParent, {p});
    ecs_table_t *table_a = ecs_get_table(world, c);
    test_assert(table_a != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    {
        test_assert(count_children_in_table(world, cr, table_a) != 0);

        test_assert(ecs_get_table(world, c) == table_a);

        test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
        test_int(count_children_in_table(world, cr, table_a), 1);
    }

    ecs_delete(world, c);

    {
        test_int(count_children_in_table(world, cr, table_a), 0);
    }

    {
        test_int(count_children_in_table(world, cr, root), 0);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_n_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table = ecs_get_table(world, c1);
    test_assert(table != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_assert(ecs_get_table(world, c1) == table);
    test_uint((uint32_t)ecs_get_parent(world, c1), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
    test_int(count_children_in_table(world, cr, table), 1);

    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_int(count_children_in_table(world, cr, table), 2);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 2);
    test_uint(entities.ids[0], c1);
    test_uint(entities.ids[1], c2);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_n_children_remove_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table = ecs_get_table(world, c1);
    test_assert(table != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_assert(ecs_get_table(world, c1) == table);
    test_uint((uint32_t)ecs_get_parent(world, c1), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
    test_int(count_children_in_table(world, cr, table), 1);

    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_int(count_children_in_table(world, cr, table), 2);

    ecs_remove(world, c1, EcsParent);

    test_int(count_children_in_table(world, cr, table), 1);

    ecs_remove(world, c2, EcsParent);

    test_assert(count_children_in_table(world, cr, table) == 0);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_n_children_delete_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table = ecs_get_table(world, c1);
    test_assert(table != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_assert(ecs_get_table(world, c1) == table);
    test_uint((uint32_t)ecs_get_parent(world, c1), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
    test_int(count_children_in_table(world, cr, table), 1);

    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_int(count_children_in_table(world, cr, table), 2);

    ecs_delete(world, c1);

    test_int(count_children_in_table(world, cr, table), 1);

    ecs_delete(world, c2);

    test_assert(count_children_in_table(world, cr, table) == 0);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_n_children_remove_parent_reverse(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table = ecs_get_table(world, c1);
    test_assert(table != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_assert(ecs_get_table(world, c1) == table);
    test_uint((uint32_t)ecs_get_parent(world, c1), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
    test_int(count_children_in_table(world, cr, table), 1);

    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_int(count_children_in_table(world, cr, table), 2);

    ecs_remove(world, c2, EcsParent);

    test_int(count_children_in_table(world, cr, table), 1);

    ecs_remove(world, c1, EcsParent);

    test_assert(count_children_in_table(world, cr, table) == 0);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_table_child_count_n_children_delete_children_reverse(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_table_t *table = ecs_get_table(world, c1);
    test_assert(table != NULL);

    const ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_assert(ecs_get_table(world, c1) == table);
    test_uint((uint32_t)ecs_get_parent(world, c1), ECS_PAIR_SECOND(flecs_component_get_id(cr)));
    test_int(count_children_in_table(world, cr, table), 1);

    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_int(count_children_in_table(world, cr, table), 2);

    ecs_delete(world, c2);

    test_int(count_children_in_table(world, cr, table), 1);

    ecs_delete(world, c1);

    test_assert(count_children_in_table(world, cr, table) == 0);

    ecs_entities_t entities = ecs_get_ordered_children(world, p);
    test_int(entities.count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_set(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_nested_parent_set(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_replace(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));

    ecs_set(world, c, EcsParent, {p2});

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_replace_different_depth(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, EcsParent, {p1});

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));

    ecs_set(world, c, EcsParent, {p2});

    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_remove(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, EcsParent, {p1});

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));

    ecs_remove(world, c, EcsParent);

    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(!ecs_has_id(world, c, ecs_pair(EcsParentDepth, EcsWildcard)));

    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 1)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_set_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));

    ecs_set(world, p1, EcsParent, {p2});

    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_remove_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, EcsParent, {p1});
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_remove(world, p2, EcsParent);

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_remove_other_sibling_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);

    ecs_entity_t c1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add_pair(world, c1, EcsChildOf, p);
    ecs_entities_t c1_children = ecs_get_ordered_children(world, c1);
    test_int(c1_children.count, 1);
    ecs_entity_t gc1 = c1_children.ids[0];

    ecs_entity_t c2 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add_pair(world, c2, EcsChildOf, p);
    ecs_entities_t c2_children = ecs_get_ordered_children(world, c2);
    test_int(c2_children.count, 1);
    ecs_entity_t gc2 = c2_children.ids[0];

    test_assert(ecs_has_id(world, gc1, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc2, ecs_value_pair(EcsParentDepth, 2)));

    ecs_remove_pair(world, c2, EcsChildOf, EcsWildcard);

    test_assert(ecs_has_id(world, gc1, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(!ecs_has_id(world, gc1, ecs_value_pair(EcsParentDepth, 1)));

    test_assert(ecs_has_id(world, gc2, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(!ecs_has_id(world, gc2, ecs_value_pair(EcsParentDepth, 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_set_parent_sibling_traversable_no_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c2, EcsOrderedChildren);
    ecs_entity_t gc2 = ecs_insert(world, ecs_value(EcsParent, {c2}));

    /* Make first sibling traversable without creating ChildOf record for it. */
    ecs_new_w_pair(world, EcsIsA, c1);

    ecs_entities_t children = ecs_get_ordered_children(world, p);
    test_int(children.count, 2);
    test_uint(children.ids[0], c1);
    test_uint(children.ids[1], c2);

    test_assert(ecs_has_id(world, c1, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, c2, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc2, ecs_value_pair(EcsParentDepth, 2)));

    ecs_set(world, p, EcsParent, {root});

    test_assert(ecs_has_id(world, c1, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(!ecs_has_id(world, c1, ecs_value_pair(EcsParentDepth, 1)));

    test_assert(ecs_has_id(world, c2, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(!ecs_has_id(world, c2, ecs_value_pair(EcsParentDepth, 1)));

    test_assert(ecs_has_id(world, gc2, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(!ecs_has_id(world, gc2, ecs_value_pair(EcsParentDepth, 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t p3 = ecs_new(world);
    ecs_set(world, p3, EcsParent, {p1});

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p3}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_set(world, p3, EcsParent, {p2});

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_reparent_different_depth(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, EcsParent, {p1});
    ecs_entity_t p3 = ecs_new(world);
    ecs_set(world, p3, EcsParent, {p1});

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p3}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_set(world, p3, EcsParent, {p2});

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 4)));
    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_set_parent_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_add_id(world, gc, EcsOrderedChildren);
    ecs_entity_t ggc = ecs_insert(world, ecs_value(EcsParent, {gc}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_set(world, p1, EcsParent, {p2});

    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    test_assert(!ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 4)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_remove_parent_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, EcsParent, {p1});
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_add_id(world, gc, EcsOrderedChildren);
    ecs_entity_t ggc = ecs_insert(world, ecs_value(EcsParent, {gc}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 4)));

    ecs_remove(world, p2, EcsParent);

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(!ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 4)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_reparent_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t p3 = ecs_new(world);
    ecs_set(world, p3, EcsParent, {p1});

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p3}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_add_id(world, gc, EcsOrderedChildren);
    ecs_entity_t ggc = ecs_insert(world, ecs_value(EcsParent, {gc}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 4)));

    ecs_set(world, p3, EcsParent, {p2});

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 4)));

    ecs_fini(world);
}

void NonFragmentingChildOf_depth_after_parent_reparent_different_depth_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, EcsParent, {p1});
    ecs_entity_t p3 = ecs_new(world);
    ecs_set(world, p3, EcsParent, {p1});

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p3}));
    ecs_add_id(world, c, EcsOrderedChildren);
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_add_id(world, gc, EcsOrderedChildren);
    ecs_entity_t ggc = ecs_insert(world, ecs_value(EcsParent, {gc}));

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    ecs_set(world, p3, EcsParent, {p2});

    test_assert(ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 3)));
    test_assert(!ecs_has_id(world, c, ecs_value_pair(EcsParentDepth, 2)));

    test_assert(ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 4)));
    test_assert(!ecs_has_id(world, gc, ecs_value_pair(EcsParentDepth, 3)));

    test_assert(ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 5)));
    test_assert(!ecs_has_id(world, ggc, ecs_value_pair(EcsParentDepth, 4)));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_delete_parent_and_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p);
    ecs_delete(stage_1, b);
    test_assert(ecs_is_alive(stage_1, p));
    test_assert(ecs_is_alive(stage_1, b));
    test_assert(ecs_is_alive(stage_1, c_1));
    ecs_merge(stage_1);
    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c_1));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_delete_parent_and_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c_1, Bar);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p);
    ecs_delete(stage_1, Bar);
    test_assert(ecs_is_alive(stage_1, p));
    test_assert(ecs_is_alive(stage_1, Bar));
    test_assert(ecs_is_alive(stage_1, c_1));

    ecs_merge(stage_1);
    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, Bar));
    test_assert(!ecs_is_alive(world, c_1));

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_1 = ecs_new_w(world, Foo);
    ecs_entity_t parent_2 = ecs_new_w(world, Foo);
    ecs_entity_t child_1 = ecs_insert(world, ecs_value(EcsParent, {parent_1}));
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_2}));

    ecs_entity_t src = ecs_get_target_for(world, child_1, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_1);

    src = ecs_get_target_for(world, child_2, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_2);

    ecs_fini(world);
}

void NonFragmentingChildOf_search(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_entity_t src = 0;
    ecs_id_t id = 0;
    ecs_table_record_t *tr = NULL;
    test_assert(
        ecs_search_relation_for_entity(
            world, child, Foo, ecs_pair(EcsChildOf, EcsWildcard), true, 
                NULL, &src, &id, &tr) != -1);

    test_assert(src != 0);
    test_assert(src == parent);
    test_assert(id == Foo);
    test_assert(tr->hdr.table == ecs_get_table(world, parent));

    ecs_fini(world);
}

void NonFragmentingChildOf_search_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_1 = ecs_new_w(world, Foo);
    ecs_entity_t parent_2 = ecs_new_w(world, Foo);
    ecs_entity_t child_1 = ecs_insert(world, ecs_value(EcsParent, {parent_1}));
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_2}));

    ecs_entity_t src = 0;
    ecs_id_t id = 0;
    ecs_table_record_t *tr = NULL;
    test_assert(
        ecs_search_relation_for_entity(
            world, child_1, Foo, ecs_pair(EcsChildOf, EcsWildcard), true, 
                NULL, &src, &id, &tr) != -1);

    test_assert(src != 0);
    test_assert(src == parent_1);
    test_assert(id == Foo);
    test_assert(tr->hdr.table == ecs_get_table(world, parent_1));

    test_assert(
        ecs_search_relation_for_entity(
            world, child_2, Foo, ecs_pair(EcsChildOf, EcsWildcard), true, 
                NULL, &src, &id, &tr) != -1);

    test_assert(src != 0);
    test_assert(src == parent_2);
    test_assert(id == Foo);
    test_assert(tr->hdr.table == ecs_get_table(world, parent_2));

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_2_lvls_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new_w(world, Foo);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_2_lvls_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new_w(world, Foo);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_childof_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new_w(world, Foo);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new_w(world, Foo);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_parent_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new_w(world, Foo);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_parent_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new_w(world, Foo);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_2_lvls_parent_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_add(world, parent_b, Foo);
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_self_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_add(world, child, Foo);

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == child);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_2_lvls_parent_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_2_lvls_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_childof_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_childof_parent_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_parent_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_3_lvls_parent_parent_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for(world, child, EcsChildOf, Foo);
    test_assert(src != 0);
    test_assert(src == base);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard_2_lvls_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent_a = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard_2_lvls_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent_a = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard_3_lvls_childof_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent_a = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard_3_lvls_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent_a = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t parent_b = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard_3_lvls_parent_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent_a = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_target_for_wildcard_3_lvls_parent_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t parent_a = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t parent_c = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t src = ecs_get_target_for_id(
        world, child, EcsChildOf, ecs_pair(Rel, EcsWildcard));
    test_assert(src != 0);
    test_assert(src == parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_parent_has_traversable_flag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_record_t *r = flecs_entities_get(world, parent);
    test_assert(r != NULL);
    test_bool(false, r->row & EcsEntityIsTraversable);

    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_bool(true, r->row & EcsEntityIsTraversable);

    ecs_record_t *child_r = flecs_entities_get(world, child);
    test_assert(child_r != NULL);
    test_bool(false, child_r->row & EcsEntityIsTraversable);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_2_ordered_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root_a = ecs_new(world);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    ecs_entities_t ent = ecs_get_ordered_children(world, root_a);
    test_int(ent.count, 2);
    test_uint(ent.ids[0], e1);
    test_uint(ent.ids[1], e2);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_2_ordered_children_mixed(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root_a = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    ecs_entities_t ent = ecs_get_ordered_children(world, root_a);
    test_int(ent.count, 2);
    test_uint(ent.ids[0], e1);
    test_uint(ent.ids[1], e2);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_2_ordered_children_mixed_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root_a = ecs_new(world);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, root_a);

    ecs_entities_t ent = ecs_get_ordered_children(world, root_a);
    test_int(ent.count, 2);
    test_uint(ent.ids[0], e1);
    test_uint(ent.ids[1], e2);

    ecs_fini(world);
}

void NonFragmentingChildOf_3_levels_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p0 = ecs_new(world);
    ecs_entity_t p1_1 = ecs_insert(world, ecs_value(EcsParent, {p0}));
    ecs_entity_t p1_2 = ecs_insert(world, ecs_value(EcsParent, {p0}));
    ecs_entity_t p2_1 = ecs_insert(world, ecs_value(EcsParent, {p1_1}));
    ecs_entity_t p2_2 = ecs_insert(world, ecs_value(EcsParent, {p1_2}));
    ecs_entity_t p3_1 = ecs_insert(world, ecs_value(EcsParent, {p2_1}));
    ecs_entity_t p3_2 = ecs_insert(world, ecs_value(EcsParent, {p2_2}));

    test_uint(p0, ecs_get_target(world, p1_1, EcsChildOf, 0));
    test_uint(p0, ecs_get_target(world, p1_2, EcsChildOf, 0));
    test_uint(p1_1, ecs_get_target(world, p2_1, EcsChildOf, 0));
    test_uint(p1_2, ecs_get_target(world, p2_2, EcsChildOf, 0));
    test_uint(p2_1, ecs_get_target(world, p3_1, EcsChildOf, 0));
    test_uint(p2_2, ecs_get_target(world, p3_2, EcsChildOf, 0));

    ecs_fini(world);
}

static int delete_count = 0;

static void CheckDeleteOrder(ecs_iter_t *it) {
    test_int(1, it->count);

    /* Make sure entity's parent is still alive */
    ecs_entity_t e = it->entities[0];
    ecs_entity_t parent = ecs_get_parent(it->stage, e);
    test_assert(parent != 0);
    test_assert(ecs_is_alive(it->stage, parent));

    /* Make sure children are deleted before entity */
    ecs_iter_t cit = ecs_children(it->stage, e);
    test_bool(ecs_children_next(&cit), false);

    delete_count ++;
}

void NonFragmentingChildOf_3_levels_2_children_cleanup_order_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p0 = ecs_new(world);
    ecs_entity_t p1_1 = ecs_insert(world, ecs_value(EcsParent, {p0}));
    ecs_entity_t p1_2 = ecs_insert(world, ecs_value(EcsParent, {p0}));
    ecs_entity_t p2_1 = ecs_insert(world, ecs_value(EcsParent, {p1_1}));
    ecs_entity_t p2_2 = ecs_insert(world, ecs_value(EcsParent, {p1_2}));
    ecs_entity_t p3_1 = ecs_insert(world, ecs_value(EcsParent, {p2_1}));
    ecs_entity_t p3_2 = ecs_insert(world, ecs_value(EcsParent, {p2_2}));

    ecs_add(world, p1_1, Foo);
    ecs_add(world, p1_2, Foo);
    ecs_add(world, p2_1, Foo);
    ecs_add(world, p2_2, Foo);
    ecs_add(world, p3_1, Foo);
    ecs_add(world, p3_2, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = {EcsOnRemove},
        .callback = CheckDeleteOrder
    });

    ecs_delete(world, p0);

    test_int(delete_count, 6);

    ecs_fini(world);
}

void NonFragmentingChildOf_3_levels_2_children_cleanup_order_after_fini(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p0 = ecs_new(world);
    ecs_entity_t p1_1 = ecs_insert(world, ecs_value(EcsParent, {p0}));
    ecs_entity_t p1_2 = ecs_insert(world, ecs_value(EcsParent, {p0}));
    ecs_entity_t p2_1 = ecs_insert(world, ecs_value(EcsParent, {p1_1}));
    ecs_entity_t p2_2 = ecs_insert(world, ecs_value(EcsParent, {p1_2}));
    ecs_entity_t p3_1 = ecs_insert(world, ecs_value(EcsParent, {p2_1}));
    ecs_entity_t p3_2 = ecs_insert(world, ecs_value(EcsParent, {p2_2}));

    ecs_add(world, p1_1, Foo);
    ecs_add(world, p1_2, Foo);
    ecs_add(world, p2_1, Foo);
    ecs_add(world, p2_2, Foo);
    ecs_add(world, p3_1, Foo);
    ecs_add(world, p3_2, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = {EcsOnRemove},
        .callback = CheckDeleteOrder
    });

    ecs_fini(world);

    test_int(delete_count, 6);
}

void NonFragmentingChildOf_named_children_same_table_w_same_name(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_entity(world, { .name = "parent_a" });
    ecs_entity_t parent_b = ecs_entity(world, { .name = "parent_b" });

    ecs_entity_t child_a = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child_a, EcsParent, { parent_a });

    ecs_entity_t child_b = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child_b, EcsParent, { parent_b });

    test_assert(child_a != child_b);

    test_assert(ecs_lookup(world, "parent_a") == parent_a);
    test_assert(ecs_lookup(world, "parent_b") == parent_b);
    test_assert(ecs_lookup(world, "parent_a.child") == child_a);
    test_assert(ecs_lookup(world, "parent_b.child") == child_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_parent_to_entity_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w(world, Foo);
    ecs_set(world, c, EcsParent, {p});

    ecs_table_t *table = ecs_get_table(world, c);

    ecs_component_record_t *root_cr = flecs_components_get(world, ecs_childof(0));
    test_assert(root_cr != NULL);

    ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, root_cr, table) == 0);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_int(count_children_in_table(world, cr, table), 1);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));

    ecs_fini(world);
}

void NonFragmentingChildOf_add_parent_to_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, c, EcsParent, {p});

    ecs_table_t *table = ecs_get_table(world, c);

    ecs_component_record_t *root_cr = flecs_components_get(world, ecs_childof(0));
    test_assert(root_cr != NULL);

    ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(p));
    test_assert(cr != NULL);

    test_assert(count_children_in_table(world, root_cr, table) == 0);

    test_assert(count_children_in_table(world, cr, table) != 0);
    test_int(count_children_in_table(world, cr, table), 1);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr)));

    ecs_fini(world);
}

void NonFragmentingChildOf_reparent_to_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_add_id(world, c, EcsPrefab);

    ecs_table_t *table = ecs_get_table(world, c);

    ecs_component_record_t *root_cr = flecs_components_get(world, ecs_childof(0));
    test_assert(root_cr != NULL);

    ecs_component_record_t *cr_1 = flecs_components_get(world, ecs_childof(p_1));
    test_assert(cr_1 != NULL);

    test_assert(count_children_in_table(world, root_cr, table) == 0);

    test_assert(count_children_in_table(world, cr_1, table) != 0);
    test_int(count_children_in_table(world, cr_1, table), 1);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr_1)));

    ecs_set(world, c, EcsParent, {p_2});

    ecs_component_record_t *cr_2 = flecs_components_get(world, ecs_childof(p_2));
    test_assert(cr_2 != NULL);

    test_assert(count_children_in_table(world, cr_2, table) != 0);
    test_int(count_children_in_table(world, cr_2, table), 1);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr_2)));

    test_assert(count_children_in_table(world, cr_1, table) == 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_parent_to_prefab_after_add_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, c, EcsParent, {p_1});

    ecs_table_t *table = ecs_get_table(world, c);

    ecs_component_record_t *root_cr = flecs_components_get(world, ecs_childof(0));
    test_assert(root_cr != NULL);

    ecs_component_record_t *cr_1 = flecs_components_get(world, ecs_childof(p_1));
    test_assert(cr_1 != NULL);

    test_assert(count_children_in_table(world, root_cr, table) == 0);

    test_assert(count_children_in_table(world, cr_1, table) != 0);
    test_int(count_children_in_table(world, cr_1, table), 1);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr_1)));

    ecs_set(world, c, EcsParent, {p_2});

    ecs_component_record_t *cr_2 = flecs_components_get(world, ecs_childof(p_2));
    test_assert(cr_2 != NULL);

    test_assert(count_children_in_table(world, cr_2, table) != 0);
    test_int(count_children_in_table(world, cr_2, table), 1);
    test_assert(ecs_get_table(world, c) == table);
    test_uint((uint32_t)ecs_get_parent(world, c), ECS_PAIR_SECOND(flecs_component_get_id(cr_2)));

    test_assert(count_children_in_table(world, cr_1, table) == 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_create_delete_mixed_tree(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_new_w_pair(world, EcsChildOf, p_1);

    ecs_delete(world, p_1);

    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, c3));
    test_assert(!ecs_is_alive(world, c4));

    ecs_fini(world);
}

void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t p_1 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {c2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {c3}));

    ecs_entity_t e = ecs_new_w_pair(world, Rel, c1);

    ecs_delete(world, p_1);

    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, c3));
    test_assert(!ecs_is_alive(world, c4));

    test_assert(!ecs_has_pair(world, e, Rel, c1));
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));

    ecs_fini(world);
}

void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t p_1 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {c2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {c3}));

    ecs_entity_t e = ecs_new_w_pair(world, Rel, c2);

    ecs_delete(world, p_1);

    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, c3));
    test_assert(!ecs_is_alive(world, c4));

    test_assert(!ecs_has_pair(world, e, Rel, c2));
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));

    ecs_fini(world);
}

void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t p_1 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {c2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {c3}));

    ecs_entity_t e = ecs_new_w_pair(world, Rel, c3);

    ecs_delete(world, p_1);

    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, c3));
    test_assert(!ecs_is_alive(world, c4));

    test_assert(!ecs_has_pair(world, e, Rel, c3));
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));

    ecs_fini(world);
}

void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_4(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t p_1 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {c2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {c3}));

    ecs_entity_t e = ecs_new_w_pair(world, Rel, c4);

    ecs_delete(world, p_1);

    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, c3));
    test_assert(!ecs_is_alive(world, c4));

    test_assert(!ecs_has_pair(world, e, Rel, c4));
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));

    ecs_fini(world);
}

void NonFragmentingChildOf_deep_hierarchy(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_new(world), cur = root;
    for (int i = 0; i < FLECS_DAG_DEPTH_MAX; i ++) {
        ecs_entity_t e = ecs_new(world);
        ecs_set(world, e, EcsParent, {cur});
        cur = e;
    }

    test_int(ecs_count(world, EcsParent), FLECS_DAG_DEPTH_MAX);

    ecs_delete(world, root);

    test_int(ecs_count(world, EcsParent), 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.child") == child);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });
    ecs_entity_t grandchild = ecs_entity(world, {
        .name = "grandchild"
    });
    ecs_set(world, grandchild, EcsParent, { child });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.child") == child);
    test_assert(ecs_lookup(world, "parent.child.grandchild") == grandchild);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_from(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup_from(world, parent, "child") == child);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_from_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });
    ecs_entity_t grandchild = ecs_entity(world, {
        .name = "grandchild"
    });
    ecs_set(world, grandchild, EcsParent, { child });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup_from(world, parent, "child") == child);
    test_assert(ecs_lookup_from(world, parent, "child.grandchild") == grandchild);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_after_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_entity(world, { .name = "parent_a" });
    ecs_entity_t parent_b = ecs_entity(world, { .name = "parent_b" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent_a });

    test_assert(ecs_lookup(world, "parent_a") == parent_a);
    test_assert(ecs_lookup(world, "parent_a.child") == child);
    test_assert(ecs_lookup(world, "parent_b.child") == 0);

    ecs_set(world, child, EcsParent, { parent_b });

    test_assert(ecs_lookup(world, "parent_a.child") == 0);
    test_assert(ecs_lookup(world, "parent_b.child") == child);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_after_reparent_second_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_entity(world, { .name = "parent_a" });
    ecs_entity_t parent_b = ecs_entity(world, { .name = "parent_b" });

    ecs_entity_t child_1 = ecs_new(world);
    ecs_set(world, child_1, EcsParent, { parent_a });
    ecs_set_name(world, child_1, "child_1");

    ecs_entity_t child_2 = ecs_new(world);
    ecs_set(world, child_2, EcsParent, { parent_a });
    ecs_set_name(world, child_2, "child_2");

    ecs_set(world, child_2, EcsParent, { parent_b });

    test_assert(ecs_lookup(world, "parent_a.child_1") == child_1);
    test_assert(ecs_lookup(world, "parent_a.child_2") == 0);
    test_assert(ecs_lookup(world, "parent_b.child_1") == 0);
    test_assert(ecs_lookup(world, "parent_b.child_2") == child_2);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_after_remove_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.child") == child);

    ecs_remove(world, child, EcsParent);

    test_assert(ecs_lookup(world, "parent.child") == 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.child") == child);

    ecs_clear(world, child);

    test_assert(ecs_lookup(world, "parent.child") == 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_lookup_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, {
        .name = "child"
    });
    ecs_set(world, child, EcsParent, { parent });

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.child") == child);

    ecs_delete(world, child);

    test_assert(ecs_lookup(world, "parent.child") == 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_set_name_after_create(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_set_name(world, child, "child");

    test_assert(ecs_lookup(world, "parent") == parent);
    test_assert(ecs_lookup(world, "parent.child") != 0);
    test_assert(ecs_lookup(world, "parent.child") == child);
    test_assert(ecs_lookup_child(world, parent, "child") != 0);
    test_assert(ecs_lookup_child(world, parent, "child") == child);
    
    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_has_prefab_w_insert(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));

    test_assert(ecs_has_id(world, c, EcsPrefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_has_prefab_w_new_child(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    test_assert(ecs_has_id(world, c, EcsPrefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_has_prefab_w_set(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new(world);
    ecs_set(world, c, EcsParent, {p});

    test_assert(ecs_has_id(world, c, EcsPrefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_nested_has_prefab_w_insert(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_assert(ecs_has_id(world, c, EcsPrefab));
    test_assert(ecs_has_id(world, gc, EcsPrefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_nested_has_prefab_w_new_child(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t gc = ecs_new_w_parent(world, c, NULL);

    test_assert(ecs_has_id(world, c, EcsPrefab));
    test_assert(ecs_has_id(world, gc, EcsPrefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_nested_has_prefab_w_set(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new(world);
    ecs_set(world, c, EcsParent, {p});
    ecs_entity_t gc = ecs_new(world);
    ecs_set(world, gc, EcsParent, {p});

    test_assert(ecs_has_id(world, c, EcsPrefab));
    test_assert(ecs_has_id(world, gc, EcsPrefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_variant_w_children(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t base_child = ecs_new_w_parent(world, base, NULL);
    ecs_entity_t variant = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, variant, EcsIsA, base);

    test_assert(ecs_has_id(world, base, EcsPrefab));
    test_assert(ecs_has_id(world, base_child, EcsPrefab));
    test_assert(ecs_has_id(world, variant, EcsPrefab));

    ecs_entities_t entities = ecs_get_ordered_children(world, variant);
    test_int(entities.count, 1);
    test_assert(ecs_has_id(world, entities.ids[0], EcsPrefab));
    test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_variant_w_nested_children(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t base_child = ecs_new_w_parent(world, base, NULL);
    ecs_entity_t base_grandchild = ecs_new_w_parent(world, base_child, NULL);
    ecs_entity_t variant = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, variant, EcsIsA, base);

    test_assert(ecs_has_id(world, base, EcsPrefab));
    test_assert(ecs_has_id(world, base_child, EcsPrefab));
    test_assert(ecs_has_id(world, base_grandchild, EcsPrefab));
    test_assert(ecs_has_id(world, variant, EcsPrefab));

    ecs_entities_t entities = ecs_get_ordered_children(world, variant);
    test_int(entities.count, 1);
    test_assert(ecs_has_id(world, entities.ids[0], EcsPrefab));
    test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));

    ecs_entities_t grand_children = ecs_get_ordered_children(world, entities.ids[0]);
    test_int(grand_children.count, 1);
    test_assert(ecs_has_id(world, grand_children.ids[0], EcsPrefab));
    test_assert(ecs_has_pair(world, grand_children.ids[0], EcsIsA, base_grandchild));

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_1_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    {
        const Position *p = ecs_get(world, i, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    {
        const EcsParent *i_cp = ecs_get(world, i_c, EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    }
    {
        const Position *p = ecs_get(world, i_c, Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
        ecs_entity_t p_c_1 = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c_1, Position, {11, 21});
        ecs_entity_t p_c_2 = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c_2, Position, {12, 22});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 2);
    
    test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, p_c_1));
    test_assert(ecs_has_pair(world, entities.ids[1], EcsIsA, p_c_2));

    {
        const EcsParent *i_cp = ecs_get(world, entities.ids[0], EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    } {
        const EcsParent *i_cp = ecs_get(world, entities.ids[1], EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    }

    {
        const Position *p = ecs_get(world, entities.ids[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    } {
        const Position *p = ecs_get(world, entities.ids[1], Position);
        test_assert(p != NULL);
        test_int(p->x, 12);
        test_int(p->y, 22);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_3_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
        ecs_entity_t p_c_1 = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c_1, Position, {11, 21});
        ecs_entity_t p_c_2 = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c_2, Position, {12, 22});
        ecs_entity_t p_c_3 = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c_3, Position, {13, 23});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 3);
    
    test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, p_c_1));
    test_assert(ecs_has_pair(world, entities.ids[1], EcsIsA, p_c_2));
    test_assert(ecs_has_pair(world, entities.ids[2], EcsIsA, p_c_3));

    {
        const EcsParent *i_cp = ecs_get(world, entities.ids[0], EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    } {
        const EcsParent *i_cp = ecs_get(world, entities.ids[1], EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    } {
        const EcsParent *i_cp = ecs_get(world, entities.ids[2], EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    }

    {
        const Position *p = ecs_get(world, entities.ids[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    } {
        const Position *p = ecs_get(world, entities.ids[1], Position);
        test_assert(p != NULL);
        test_int(p->x, 12);
        test_int(p->y, 22);
    } {
        const Position *p = ecs_get(world, entities.ids[2], Position);
        test_assert(p != NULL);
        test_int(p->x, 13);
        test_int(p->y, 23);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_w_on_set_up_childof_observer_crash(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab, Position, {10, 20});

    ecs_entity_t prefab_child = ecs_new_w_parent(world, prefab, "Child");
    ecs_set(world, prefab_child, Position, {11, 21});

    ecs_os_zeromem(&repro_observer_ctx);

    ecs_observer(world, {
        .query.expr = "Position, Position(up ChildOf)",
        .events = { EcsOnSet },
        .callback = ReproDummyObserver
    });

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(instance != 0);

    ecs_entities_t children = ecs_get_ordered_children(world, instance);
    test_int(children.count, 1);
    ecs_entity_t instance_child = children.ids[0];
    test_assert(instance_child != 0);

    const Position *p = ecs_get(world, instance_child, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 21);

    test_int(repro_observer_ctx.invoked, 1);
    test_uint(repro_observer_ctx.entity, instance_child);
    test_uint(repro_observer_ctx.source, instance);
    test_int(repro_observer_ctx.child_position.x, 11);
    test_int(repro_observer_ctx.child_position.y, 21);
    test_int(repro_observer_ctx.parent_position.x, 10);
    test_int(repro_observer_ctx.parent_position.y, 20);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_w_on_add_childof_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    static Probe foo_ctx = {0}, childof_ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = probe_iter,
        .ctx = &foo_ctx
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsWildcard) }},
        .events = { EcsOnAdd },
        .callback = probe_iter,
        .ctx = &childof_ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, { Foo }, ecs_value(EcsParent, { p }));
    test_assert(p_c != 0);

    ecs_os_zeromem(&foo_ctx);
    ecs_os_zeromem(&childof_ctx);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    test_int(foo_ctx.invoked, 1);
    test_int(childof_ctx.invoked, 1);
    test_uint(childof_ctx.e[0], entities.ids[0]);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_w_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});
        ecs_set(world, p_c, Velocity, {1, 2});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_get_parent(world, i_c) == i);
    test_assert(!ecs_has(world, i_c, Velocity));
    {
        const Position *p = ecs_get(world, entities.ids[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_w_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});
        ecs_set(world, p_c, Velocity, {1, 2});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_get_parent(world, i_c) == i);
    test_assert(ecs_has(world, i_c, Velocity));
    test_assert(!ecs_owns(world, i_c, Velocity));
    {
        const Position *p = ecs_get(world, entities.ids[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    } {
        const Velocity *v = ecs_get(world, entities.ids[0], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_w_auto_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});
        ecs_set(world, p_c, Velocity, {1, 2});
        ecs_auto_override(world, p_c, Velocity);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_get_parent(world, i_c) == i);
    test_assert(ecs_has(world, i_c, Velocity));
    test_assert(ecs_owns(world, i_c, Velocity));
    {
        const Position *p = ecs_get(world, entities.ids[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    } {
        const Velocity *v = ecs_get(world, entities.ids[0], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_w_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Velocity, {1, 2});

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});
        ecs_add_pair(world, p_c, EcsIsA, base);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_get_parent(world, i_c) == i);
    test_assert(ecs_has(world, i_c, Velocity));
    test_assert(!ecs_owns(world, i_c, Velocity));
    test_assert(ecs_has_pair(world, i_c, EcsIsA, base));
    test_assert(!ecs_owns_pair(world, i_c, EcsIsA, base));
    {
        const Position *p = ecs_get(world, entities.ids[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    } {
        const Velocity *v = ecs_get(world, entities.ids[0], Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i1 = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(!ecs_has(world, i1, EcsTreeSpawner));
    {
        {
            const Position *p = ecs_get(world, i1, Position);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }

        ecs_entities_t entities = ecs_get_ordered_children(world, i1);
        test_int(entities.count, 1);
        
        ecs_entity_t i_c = entities.ids[0];
        test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
        {
            const EcsParent *i_cp = ecs_get(world, i_c, EcsParent);
            test_assert(i_cp != NULL);
            test_uint(i_cp->value, i1);
        }
        {
            const Position *p = ecs_get(world, i_c, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 21);
        }
    }

    ecs_entity_t i2 = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(!ecs_has(world, i2, EcsTreeSpawner));
    test_assert(ecs_get_table(world, i1) == ecs_get_table(world, i2));
    {
        {
            const Position *p = ecs_get(world, i2, Position);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }

        ecs_entities_t entities = ecs_get_ordered_children(world, i2);
        test_int(entities.count, 1);
        
        ecs_entity_t i_c = entities.ids[0];
        test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
        {
            const EcsParent *i_cp = ecs_get(world, i_c, EcsParent);
            test_assert(i_cp != NULL);
            test_uint(i_cp->value, i2);
        }
        {
            const Position *p = ecs_get(world, i_c, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 21);
        }
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_twice_different_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i1 = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(!ecs_has(world, i1, EcsTreeSpawner));
    {
        {
            const Position *p = ecs_get(world, i1, Position);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }

        ecs_entities_t entities = ecs_get_ordered_children(world, i1);
        test_int(entities.count, 1);
        
        ecs_entity_t i_c = entities.ids[0];
        test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
        {
            const EcsParent *i_cp = ecs_get(world, i_c, EcsParent);
            test_assert(i_cp != NULL);
            test_uint(i_cp->value, i1);
        }
        {
            const Position *p = ecs_get(world, i_c, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 21);
        }
    }

    ecs_entity_t i2 = ecs_new_w(world, Foo);
    ecs_add_pair(world, i2, EcsIsA, p);
    test_assert(!ecs_has(world, i2, EcsTreeSpawner));
    test_assert(ecs_get_table(world, i1) != ecs_get_table(world, i2));
    {
        {
            const Position *p = ecs_get(world, i2, Position);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }

        ecs_entities_t entities = ecs_get_ordered_children(world, i2);
        test_int(entities.count, 1);
        
        ecs_entity_t i_c = entities.ids[0];
        test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
        {
            const EcsParent *i_cp = ecs_get(world, i_c, EcsParent);
            test_assert(i_cp != NULL);
            test_uint(i_cp->value, i2);
        }
        {
            const Position *p = ecs_get(world, i_c, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 21);
        }
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_at_depth_1_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t i = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_has_id(world, i, ecs_value_pair(EcsParentDepth, 1)));
    test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_bulk_init_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    EcsParent parent_values[] = {
        {parent},
        {parent},
        {parent}
    };
    void *data[] = {parent_values};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(EcsParent)},
        .data = data
    });
    test_assert(entities != NULL);

    ecs_entity_t children[] = {entities[0], entities[1], entities[2]};
    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_assert(ecs_has_id(world, children[i],
            ecs_value_pair(EcsParentDepth, 1)));
    }

    ecs_iter_t it = ecs_children(world, parent);
    int32_t child_count = 0;
    while (ecs_children_next(&it)) {
        child_count += it.count;
    }
    test_int(child_count, 3);

    ecs_delete(world, parent);
    for (i = 0; i < 3; i ++) {
        test_assert(!ecs_is_alive(world, children[i]));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_at_depth_2_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t p2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t i = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_has_id(world, i, ecs_value_pair(EcsParentDepth, 2)));
    test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_at_depth_n_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);
    int32_t depth = FLECS_TREE_SPAWNER_DEPTH_CACHE_SIZE + 1;
    for (int i = 0; i < depth; i ++) {
        p = ecs_insert(world, ecs_value(EcsParent, {p}));
    }
    ecs_entity_t i = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_has_id(world, i, ecs_value_pair(EcsParentDepth, depth + 1)));
    test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, depth + 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_at_depth_1_w_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t i = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_at_depth_2_w_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);
    p = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t i = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 3)));

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_at_depth_n_w_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new(world);
    int32_t depth = FLECS_TREE_SPAWNER_DEPTH_CACHE_SIZE + 1;
    for (int i = 0; i < depth; i ++) {
        p = ecs_insert(world, ecs_value(EcsParent, {p}));
    }
    ecs_entity_t i = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, depth + 2)));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_of_instantiated_tree_w_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t p = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_entity_t i = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_pair(world, i, EcsIsA, base);

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, i));

    ecs_fini(world);
}

void NonFragmentingChildOf_reparent_instantiated_tree_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);

    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 1)));
    }

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, i, EcsParent, {p});

    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 2)));
    }

    ecs_remove(world, i, EcsParent);

    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 1)));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_reparent_instantiated_tree_w_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);

    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 1)));
    }

    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, i, EcsChildOf, p);

    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 2)));
    }

    ecs_remove_pair(world, i, EcsChildOf, EcsWildcard);

    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_assert(ecs_has_id(world, entities.ids[0], ecs_value_pair(EcsParentDepth, 1)));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_instance_after_remove_all_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_add(world, c, Foo);

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 1);
        test_assert(ecs_has(world, entities.ids[0], Foo));

        ecs_remove_all(world, Foo);

        test_assert(!ecs_has(world, entities.ids[0], Foo));
    }

    test_assert(ecs_is_alive(world, c));
    test_assert(ecs_has(world, c, Foo));

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 1);
        test_assert(ecs_has(world, entities.ids[0], Foo));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_instance_after_delete_with_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_add(world, c1, Foo);
    /* ecs_entity_t c2 = */ ecs_insert(world, ecs_value(EcsParent, {base}));

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 2);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[1], Foo));

        ecs_delete_with(world, Foo);

        entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 1);
        test_assert(ecs_is_alive(world, entities.ids[0]));
        test_assert(!ecs_has(world, entities.ids[0], Foo));
    }

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 2);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[1], Foo));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_instance_after_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_add(world, c1, Foo);
    /* ecs_entity_t c2 = */ ecs_insert(world, ecs_value(EcsParent, {base}));

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 2);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[1], Foo));

        ecs_delete(world, i);
    }

    ecs_shrink(world);

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 2);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[1], Foo));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_instance_after_delete_empty_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_add(world, c1, Foo);
    /* ecs_entity_t c2 = */ ecs_insert(world, ecs_value(EcsParent, {base}));

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 2);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[1], Foo));

        ecs_delete(world, i);
    }

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t){ .delete_generation = 1 });

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(entities.count, 2);
        test_assert(ecs_has(world, entities.ids[0], Foo));
        test_assert(!ecs_has(world, entities.ids[1], Foo));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_get_instance_child_from_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_get_target(world, i, c1, 0) == entities.ids[0]);
    test_assert(ecs_get_target(world, i, c2, 0) == entities.ids[1]);
    test_assert(ecs_get_target(world, i, c3, 0) == entities.ids[2]);

    ecs_fini(world);
}

void NonFragmentingChildOf_get_instance_child_from_prefab_variant(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsIsA, base);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_assert(ecs_get_target(world, i, c1, 0) == entities.ids[0]);
    test_assert(ecs_get_target(world, i, c2, 0) == entities.ids[1]);
    test_assert(ecs_get_target(world, i, c3, 0) == entities.ids[2]);

    ecs_fini(world);
}

void NonFragmentingChildOf_named_prefab_hierarchy(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set_name(world, base, "Base");

    ecs_entity_t base_child = ecs_insert(world, ecs_value(EcsParent, {base}));
    ecs_set_name(world, base_child, "BaseChild");

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
    test_assert(ecs_get_name(world, i) == NULL);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(1, entities.count);
    test_assert(ecs_get_name(world, entities.ids[0]) == NULL);

    ecs_fini(world);
}

void NonFragmentingChildOf_named_prefab_variant_hierarchy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set_name(world, base, "Base");

    ecs_entity_t base_child = ecs_new_w_parent(world, base, NULL);
    ecs_set_name(world, base_child, "BaseChild");
    ecs_add(world, base_child, Foo);

    ecs_entity_t variant = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, variant, EcsIsA, base);

    ecs_entity_t variant_child = ecs_new_w_parent(world, variant, NULL);
    ecs_set_name(world, variant_child, "VariantChild");

    ecs_entity_t variant_base_child = ecs_lookup_child(world, variant, "BaseChild");
    test_assert(variant_base_child != 0);
    test_assert(variant_base_child != base_child);
    test_assert(ecs_has(world, variant_base_child, Foo));

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        test_assert(ecs_get_name(world, i) == NULL);

        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(1, entities.count);
        test_assert(ecs_get_name(world, entities.ids[0]) == NULL);
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));
    }

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, variant);
        test_assert(ecs_get_name(world, i) == NULL);

        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(2, entities.count);
        test_assert(ecs_get_name(world, entities.ids[0]) == NULL);
        test_assert(ecs_get_name(world, entities.ids[1]) == NULL);
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));
        test_assert(ecs_has_pair(world, entities.ids[1], EcsIsA, variant_child));
        test_assert(ecs_has(world, entities.ids[0], Foo));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_named_prefab_hierarchy_new_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set_name(world, base, "Base");

    ecs_entity_t base_child = ecs_new_w_parent(world, base, "BaseChild");

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
    test_assert(ecs_get_name(world, i) == NULL);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(1, entities.count);
    test_assert(ecs_get_name(world, entities.ids[0]) == NULL);
    test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));

    ecs_fini(world);
}

void NonFragmentingChildOf_named_prefab_variant_hierarchy_new_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set_name(world, base, "Base");

    ecs_entity_t base_child = ecs_new_w_parent(world, base, "BaseChild");
    ecs_add(world, base_child, Foo);

    ecs_entity_t variant = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, variant, EcsIsA, base);

    ecs_entity_t variant_base_child = ecs_lookup_child(world, variant, "BaseChild");
    test_assert(variant_base_child != 0);
    test_assert(variant_base_child != base_child);
    test_assert(ecs_has(world, variant_base_child, Foo));

    ecs_entity_t variant_child = ecs_new_w_parent(world, variant, "VariantChild");
    test_assert(variant_base_child == ecs_new_w_parent(world, variant, "BaseChild"));

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
        test_assert(ecs_get_name(world, i) == NULL);

        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(1, entities.count);
        test_assert(ecs_get_name(world, entities.ids[0]) == NULL);
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));
    }

    {
        ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, variant);
        test_assert(ecs_get_name(world, i) == NULL);

        ecs_entities_t entities = ecs_get_ordered_children(world, i);
        test_int(2, entities.count);
        test_assert(ecs_get_name(world, entities.ids[0]) == NULL);
        test_assert(ecs_get_name(world, entities.ids[1]) == NULL);
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, base_child));
        test_assert(ecs_has_pair(world, entities.ids[1], EcsIsA, variant_child));
        test_assert(ecs_has(world, entities.ids[0], Foo));
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_delete_with(world, ecs_childof(p));

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_parent_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc1 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc2 = ecs_insert(world, ecs_value(EcsParent, {c2}));

    ecs_delete_with(world, ecs_childof(p));

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(!ecs_is_alive(world, gc2));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_parent_nested_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc1 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc2 = ecs_insert(world, ecs_value(EcsParent, {c2}));

    ecs_delete_with(world, ecs_childof(c1));

    test_assert(ecs_is_alive(world, p));
    test_assert(ecs_is_alive(world, c1));
    test_assert(ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(ecs_is_alive(world, gc2));

    ecs_delete_with(world, ecs_childof(c2));

    test_assert(ecs_is_alive(world, p));
    test_assert(ecs_is_alive(world, c1));
    test_assert(ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(!ecs_is_alive(world, gc2));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_parent_nested_3(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc1 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc2 = ecs_insert(world, ecs_value(EcsParent, {c2}));

    ecs_delete_with(world, ecs_childof(c1));

    test_assert(ecs_is_alive(world, p));
    test_assert(ecs_is_alive(world, c1));
    test_assert(ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(ecs_is_alive(world, gc2));

    ecs_delete_with(world, ecs_childof(p));

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(!ecs_is_alive(world, gc2));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_target_empty_record_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t old = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_delete(world, old);

    ecs_delete_with(world, ecs_pair(EcsWildcard, p));

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_set(world, c, EcsParent, {p2});

    test_assert(ecs_is_alive(world, p));
    test_assert(ecs_is_alive(world, p2));
    test_assert(ecs_is_alive(world, c));
    test_assert(ecs_get_parent(world, c) == p2);

    ecs_iter_t it = ecs_children(world, p);
    test_assert(!ecs_children_next(&it));

    it = ecs_children(world, p2);
    test_assert(ecs_children_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], c);
    test_assert(!ecs_children_next(&it));

    ecs_fini(world);
}

static void DummyObserver(ecs_iter_t *it) { }

void NonFragmentingChildOf_delete_with_parent_w_up_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t p = ecs_new_w(world, Foo);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_delete_with(world, ecs_childof(p));

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_parent_nested_w_up_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t p = ecs_new_w(world, Foo);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc1 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc2 = ecs_insert(world, ecs_value(EcsParent, {c2}));

    ecs_delete_with(world, ecs_childof(p));

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(!ecs_is_alive(world, gc2));

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_nested_w_up_observer_delete_targets(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsDelete);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t e0 = ecs_new_w_id(world, Foo);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e5 = ecs_insert(world, ecs_value(EcsParent, {e3}));
    ecs_entity_t e6 = ecs_new(world);
    ecs_add_pair(world, e6, Rel, e1);
    ecs_entity_t e7 = ecs_insert(world, ecs_value(EcsParent, {e3}));
    ecs_add_pair(world, e7, Rel, e7);
    ecs_entity_t e14 = ecs_new(world);
    ecs_add_pair(world, e14, Rel, e3);

    test_assert(e5 != 0);
    test_assert(e7 != 0);
    test_assert(e14 != 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_stale_up_observer_after_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t e0 = ecs_new_w_id(world, Foo);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {e2}));
    ecs_add_id(world, e4, Foo);
    ecs_entity_t e5 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_add_id(world, e5, Foo);
    ecs_entity_t e6 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_add_id(world, e6, Foo);
    ecs_entity_t e7 = ecs_insert(world, ecs_value(EcsParent, {e6}));
    ecs_entity_t e8 = ecs_insert(world, ecs_value(EcsParent, {e2}));
    ecs_entity_t e9 = ecs_insert(world, ecs_value(EcsParent, {e3}));
    ecs_entity_t e10 = ecs_insert(world, ecs_value(EcsParent, {e8}));
    ecs_entity_t e11 = ecs_insert(world, ecs_value(EcsParent, {e10}));
    ecs_entity_t e12 = ecs_insert(world, ecs_value(EcsParent, {e10}));
    ecs_entity_t e13 = ecs_insert(world, ecs_value(EcsParent, {e9}));
    ecs_entity_t e14 = ecs_insert(world, ecs_value(EcsParent, {e4}));
    ecs_entity_t e15 = ecs_insert(world, ecs_value(EcsParent, {e6}));
    ecs_entity_t e16 = ecs_insert(world, ecs_value(EcsParent, {e10}));
    ecs_entity_t e17 = ecs_insert(world, ecs_value(EcsParent, {e6}));
    ecs_entity_t e18 = ecs_insert(world, ecs_value(EcsParent, {e14}));
    ecs_entity_t e19 = ecs_insert(world, ecs_value(EcsParent, {e13}));
    ecs_entity_t e20 = ecs_insert(world, ecs_value(EcsParent, {e18}));
    ecs_entity_t e21 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e22 = ecs_insert(world, ecs_value(EcsParent, {e18}));
    ecs_entity_t e23 = ecs_insert(world, ecs_value(EcsParent, {e15}));

    ecs_delete_with(world, ecs_pair(EcsWildcard, e3));
    ecs_delete_with(world, ecs_pair(EcsWildcard, e1));
    ecs_delete_with(world, ecs_childof(e15));

    test_assert(e7 != 0);
    test_assert(e11 != 0);
    test_assert(e12 != 0);
    test_assert(e16 != 0);
    test_assert(e17 != 0);
    test_assert(e19 != 0);
    test_assert(e20 != 0);
    test_assert(e21 != 0);
    test_assert(e22 != 0);
    test_assert(e23 != 0);

    ecs_fini(world);
}

typedef struct OwnChildrenObserverCtx {
    int32_t invoked;
    int32_t dead_children_seen;
} OwnChildrenObserverCtx;

static OwnChildrenObserverCtx own_children_observer_ctx;

static void IterateOwnChildrenObserver(ecs_iter_t *it) {
    for (int32_t e = 0; e < it->count; e++) {
        ecs_entity_t entity = it->entities[e];
        own_children_observer_ctx.invoked++;

        ecs_iter_t cit = ecs_children(it->stage, entity);
        while (ecs_children_next(&cit)) {
            for (int32_t i = 0; i < cit.count; i++) {
                ecs_entity_t child = cit.entities[i];
                if (!ecs_is_alive(it->stage, child)) {
                    own_children_observer_ctx.dead_children_seen++;
                }
            }
        }
    }
}

void NonFragmentingChildOf_delete_with_observer_iterates_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_os_zeromem(&own_children_observer_ctx);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = IterateOwnChildrenObserver
    });

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_add(world, gc, Foo);
    ecs_entity_t ggc1 = ecs_insert(world, ecs_value(EcsParent, {gc}));
    ecs_entity_t ggc2 = ecs_insert(world, ecs_value(EcsParent, {gc}));

    ecs_entity_t z = ecs_new(world);
    ecs_add_pair(world, z, Bar, c);

    ecs_delete(world, p);

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, gc));
    test_assert(!ecs_is_alive(world, ggc1));
    test_assert(!ecs_is_alive(world, ggc2));

    test_assert(own_children_observer_ctx.invoked > 0);
    test_int(own_children_observer_ctx.dead_children_seen, 0);

    ecs_fini(world);
}

static void IterateParentChildrenObserver(ecs_iter_t *it) {
    for (int32_t e = 0; e < it->count; e++) {
        ecs_entity_t entity = it->entities[e];
        own_children_observer_ctx.invoked++;

        ecs_entity_t parent = ecs_get_parent(it->stage, entity);
        if (!parent) {
            continue;
        }

        ecs_iter_t cit = ecs_children(it->stage, parent);
        while (ecs_children_next(&cit)) {
            for (int32_t i = 0; i < cit.count; i++) {
                ecs_entity_t child = cit.entities[i];
                if (!ecs_is_alive(it->stage, child)) {
                    own_children_observer_ctx.dead_children_seen++;
                }
            }
        }
    }
}

void NonFragmentingChildOf_delete_with_observer_iterates_siblings(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_os_zeromem(&own_children_observer_ctx);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = IterateParentChildrenObserver
    });

    ecs_entity_t p = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c2, Foo);
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c3, Foo);

    ecs_delete(world, p);

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, c3));

    test_assert(own_children_observer_ctx.invoked > 0);
    test_int(own_children_observer_ctx.dead_children_seen, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_parent_mixed_nested_w_up_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t p = ecs_new_w(world, Foo);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t gc1 = ecs_insert(world, ecs_value(EcsParent, {c1}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t gc2 = ecs_insert(world, ecs_value(EcsParent, {c2}));

    ecs_delete_with(world, ecs_childof(p));

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));
    test_assert(!ecs_is_alive(world, gc1));
    test_assert(!ecs_is_alive(world, gc2));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_tree_1(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, AlsoKill);

    ecs_entity_t container = ecs_new(world);
    ecs_entity_t a = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, EcsParent, {a});
    
    ecs_add_pair(world, a, AlsoKill, e);
    
    ecs_entity_t e_1 = ecs_new(world);
    ecs_set(world, e_1, EcsParent, {e});

    ecs_entity_t e_2 = ecs_new(world);
    ecs_set(world, e_2, EcsParent, {e});

    ecs_entity_t e_3 = ecs_new(world);
    ecs_set(world, e_3, EcsParent, {e});

    ecs_add_pair(world, a, EcsChildOf, container);

    ecs_delete(world, e);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, e_1));
    test_assert(!ecs_is_alive(world, e_2));
    test_assert(!ecs_is_alive(world, e_3));
    
    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, container));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_tree_2(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, AlsoKill);

    ecs_entity_t container = ecs_new(world);
    ecs_entity_t a = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, EcsParent, {a});
    
    ecs_add_pair(world, a, AlsoKill, e);
    
    ecs_entity_t e_1 = ecs_new(world);
    ecs_set(world, e_1, EcsParent, {e});

    ecs_entity_t e_2 = ecs_new(world);
    ecs_set(world, e_2, EcsParent, {e});

    ecs_entity_t e_3 = ecs_new(world);
    ecs_set(world, e_3, EcsParent, {e});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, a, EcsChildOf, container);
    ecs_delete(stage_1, e);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, e_1));
    test_assert(!ecs_is_alive(world, e_2));
    test_assert(!ecs_is_alive(world, e_3));
    
    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, container));

    ecs_fini(world);
}

static void on_remove_rel(ecs_iter_t* it)
{
    const ecs_id_t id = it->ids[0];
    for (int i = 0; i < it->count; i++) {
        ecs_entity_t also_kill_ent = ecs_pair_second(it->stage, id);
        ecs_delete(it->stage, also_kill_ent);
    }
}

void NonFragmentingChildOf_delete_tree_3(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = {EcsOnRemove},
        .callback = on_remove_rel
    });

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t e = ecs_new(world);
    ecs_entity_t e_1 = ecs_new(world);

    ecs_add(world, e, Foo);

    ecs_set(world, e, EcsParent, {a});

    ecs_add_pair(world, a, ecs_id(Rel), e);

    ecs_set(world, e_1, EcsParent, {e});

    ecs_delete(world, e);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, e_1));
    test_assert(ecs_is_alive(world, a));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_tree_4(void) {
    install_test_abort();

    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, EcsParent, {a});

    test_expect_abort(); // cycle
    ecs_set(world, a, EcsParent, {e});
}

void NonFragmentingChildOf_delete_tree_5(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new_w_parent(world, a, NULL);
    ecs_entity_t c = ecs_new_w_parent(world, b, NULL);

    ecs_add_id(world, b, EcsOrderedChildren);

    ecs_delete(world, a);

    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_tree_6(void) {
    ecs_world_t* world = ecs_mini();
    
    ECS_TAG(world, Rel);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new_w_parent(world, a, NULL);
    ecs_add_pair(world, a, Rel, b);

    ecs_entity_t c = ecs_new_w_parent(world, b, NULL);

    ecs_add_id(world, b, EcsOrderedChildren);

    ecs_delete(world, a);

    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));

    ecs_fini(world);
}

static ECS_TAG_DECLARE(Foo);
static ECS_TAG_DECLARE(Bar);

static void observer_on_remove_position_up(ecs_iter_t *it) {
    if (it->sources[0] != 0) {
        ecs_entity_t src = it->sources[0];
        if (ecs_is_alive(it->stage, src) && !ecs_has(it->stage, src, Foo)) {
            ecs_add(it->stage, src, Bar);
        }
    }
}

void NonFragmentingChildOf_delete_tree_7(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG_DEFINE(world, Foo);
    ECS_TAG_DEFINE(world, Bar);

    ecs_observer(world, {
        .query.terms = {{
            .id = ecs_id(Position),
            .src.id = EcsUp,
            .trav = EcsChildOf
        }},
        .events = { EcsOnRemove },
        .callback = observer_on_remove_position_up
    });

    ecs_entity_t G = ecs_new_w(world, Position);
    ecs_entity_t Q = ecs_new_w_parent(world, G, NULL);
    ecs_entity_t P = ecs_new_w_parent(world, G, NULL);

    ecs_add(world, P, Position);

    ecs_entity_t C1 = ecs_new(world);
    ecs_add_pair(world, C1, EcsChildOf, P);
    ecs_add(world, C1, Bar);

    ecs_delete(world, G);

    test_assert(!ecs_is_alive(world, G));
    test_assert(!ecs_is_alive(world, Q));
    test_assert(!ecs_is_alive(world, P));
    test_assert(!ecs_is_alive(world, C1));

    ecs_fini(world);
}

void NonFragmentingChildOf_add_parent_to_childof_child(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent_a);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, parent_b));

    ecs_set(world, child, EcsParent, { parent_b });

    test_assert(!ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_b));
    test_assert(ecs_has_pair(world, child, EcsParentDepth, EcsWildcard));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent_b);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_childof_to_parent_child(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, NULL);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(!ecs_has_pair(world, child, EcsChildOf, parent_b));

    ecs_add_pair(world, child, EcsChildOf, parent_b);

    test_assert(!ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_b));
    test_assert(!ecs_has_pair(world, child, EcsParentDepth, EcsWildcard));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p == NULL);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_parent_to_childof_child_same_parent(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent_a);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(!ecs_has(world, child, EcsParent));

    ecs_set(world, child, EcsParent, { parent_a });

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(ecs_has_pair(world, child, EcsParentDepth, EcsWildcard));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_add_childof_to_parent_child_same_parent(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, NULL);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(ecs_has(world, child, EcsParent));

    ecs_add_pair(world, child, EcsChildOf, parent_a);

    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(!ecs_has_pair(world, child, EcsParentDepth, EcsWildcard));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p == NULL);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_new_w_parent(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t child = ecs_new_w_parent(stage_1, parent, NULL);
    test_assert(child != 0);
    ecs_merge(stage_1);

    test_assert(ecs_has(world, child, EcsParent));
    
    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_new_w_parent_w_name(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t child = ecs_new_w_parent(stage_1, parent, "foo");
    test_assert(child != 0);
    ecs_merge(stage_1);

    test_assert(ecs_has(world, child, EcsParent));
    test_str(ecs_get_name(world, child), "foo");
    
    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_new_w_parent_w_same_name_twice(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t child = ecs_new_w_parent(stage_1, parent, "foo");
    test_assert(child != 0);
    test_assert(child == ecs_new_w_parent(stage_1, parent, "foo"));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, child, EcsParent));
    test_str(ecs_get_name(world, child), "foo");
    
    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_w_same_name_twice(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_entity_t child = ecs_new_w_parent(world, parent, "foo");
    test_assert(child != 0);
    test_assert(child == ecs_new_w_parent(world, parent, "foo"));
    
    test_str(ecs_get_name(world, child), "foo");
    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_named_after_delete(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_entity_t child = ecs_new_w_parent(world, parent,
        "a_name_that_is_long_enough_to_land_in_its_own_allocation_class");
    test_assert(child != 0);
    ecs_delete(world, child);

    ecs_entity_t other = ecs_new_w_parent(world, parent, "bar");
    test_assert(other != 0);
    test_assert(other != child);
    test_str(ecs_get_name(world, other), "bar");
    test_assert(ecs_lookup_child(world, parent, "bar") == other);

    const EcsParent *p = ecs_get(world, other, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_from_stage(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *s = ecs_get_stage(world, 0);
    test_assert(s != NULL);
    test_assert(s != world);

    ecs_entity_t child = ecs_new_w_parent(s, parent, NULL);

    test_assert(!ecs_has(world, child, EcsParent));
    ecs_merge(s);

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_w_name_from_stage(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *s = ecs_get_stage(world, 0);
    test_assert(s != NULL);
    test_assert(s != world);

    ecs_entity_t child = ecs_new_w_parent(s, parent, "foo");

    test_assert(!ecs_has(world, child, EcsParent));
    ecs_merge(s);

    test_str(ecs_get_name(world, child), "foo");
    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_instance_w_dont_fragment_tag(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t base_child = ecs_new_w_parent(world, base, NULL);
    ecs_add(world, base_child, Foo);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    test_assert(ecs_has(world, entities.ids[0], Foo));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_instance_w_dont_fragment_component(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t base_child = ecs_new_w_parent(world, base, NULL);
    ecs_set(world, base_child, Position, {10, 20});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    test_assert(ecs_owns(world, entities.ids[0], Position));

    const Position *p = ecs_get(world, entities.ids[0], Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_instance_w_inherit_dont_fragment_component(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t base_child = ecs_new_w_parent(world, base, NULL);
    ecs_set(world, base_child, Position, {10, 20});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    test_assert(!ecs_owns(world, entities.ids[0], Position));
    test_assert(ecs_has(world, entities.ids[0], Position));

    const Position *p = ecs_get(world, entities.ids[0], Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_recycled_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);

    ecs_entity_t prefab2 = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t prefab21 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab21, EcsParent, { prefab2 });
    ecs_add(world, prefab21, Foo);
    ecs_entity_t prefab22 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab22, EcsParent, { prefab2 });
    ecs_add(world, prefab22, Bar);

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, prefab2);
    ecs_entities_t entities = ecs_get_ordered_children(world, instance);
    test_int(entities.count, 2);
    test_assert(ecs_has(world, entities.ids[0], Foo));
    test_assert(ecs_has(world, entities.ids[1], Bar));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e2, Foo);
    ecs_set(stage_1, e2, EcsParent, {e1});
    ecs_set(stage_1, e3, EcsParent, {e2});
    ecs_merge(stage_1);

    test_assert(ecs_get_parent(world, e2) == e1);
    test_assert(ecs_get_parent(world, e3) == e2);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_new_w_parent_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t e2 = ecs_new_w_parent(stage_1, e1, NULL);
    ecs_add(stage_1, e2, Foo);
    ecs_set(stage_1, e2, EcsParent, {e1});
    ecs_set(stage_1, e3, EcsParent, {e2});
    ecs_merge(stage_1);

    test_assert(ecs_get_parent(world, e2) == e1);
    test_assert(ecs_get_parent(world, e3) == e2);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_after_remove_instance(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);

    ecs_add_pair(world, b, EcsIsA, p);

    ecs_set(world, b, EcsParent, {a});
    test_assert(ecs_get_parent(world, b) == a);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_remove(stage_1, b, EcsParent);
        ecs_set(stage_1, b, EcsParent, {a});
    ecs_merge(stage_1);

    test_assert(ecs_has_pair(world, b, EcsIsA, p));
    test_assert(ecs_get_parent(world, b) == a);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_w_n_children_after_delete_1_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t child_b = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t child_c = ecs_new_w_parent(world, parent, NULL);

    ecs_delete(world, child_a);
    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(!ecs_is_alive(world, child_b));
    test_assert(!ecs_is_alive(world, child_c));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_1_child_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_2_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_3_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_2_children_2_types_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_3_children_3_types_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Zoo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Zoo);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_2_children_2_types_reverse_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c2, Bar);
    ecs_add(world, c1, Foo);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_3_children_3_types_reverse_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Zoo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c3, Zoo);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_2_lvl_nested_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, c1, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, ic1, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_3_lvl_nested_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, c1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, c2, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, ic1, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, ic2, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_recycled_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_delete(world, ecs_new(world));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    test_assert(p != (uint32_t)p);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - (uint32_t)p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_recycled_instance_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_delete(world, ecs_new(world));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(i != (uint32_t)i);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - p) == ((uint32_t)ic - (uint32_t)i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_children_recycled_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c != (uint32_t)c);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert(((uint32_t)c - p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_recycled_children_recycled_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_delete(world, ecs_new(world));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    test_assert(p != (uint32_t)p);

    ecs_delete(world, ecs_new(world));

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c != (uint32_t)c);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert(((uint32_t)c - (uint32_t)p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_recycled_children_recycled_offset_id_different_generation(void) {
    ecs_world_t *world = ecs_mini();

    ecs_delete(world, ecs_new(world));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    test_assert(p != (uint32_t)p);

    ecs_delete(world, ecs_new(world));
    ecs_delete(world, ecs_new(world));

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c != (uint32_t)c);
    test_assert((c >> 32) != (p >> 32));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert(((uint32_t)c - (uint32_t)p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_1_child_offset_id_occupied(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new(world);
    ecs_entity_t x = ecs_new(world); // Occupy instance child id

    test_assert((c - p) == (x - i));

    ecs_add_pair(world, i, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);
    test_assert(ic != x);

    test_assert((c - p) != (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_1_child_offset_id_recycled_occupied(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new(world);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t x = ecs_new(world); // Occupy instance child id

    test_assert((c - p) == ((uint32_t)x - i));

    ecs_add_pair(world, i, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);
    test_assert(ic != x);
    test_assert((uint32_t)ic != (uint32_t)x);

    test_assert((c - p) != (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_child_offset_w_smaller_child_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_delete(world, a);
    ecs_delete(world, b);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c < p);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - p) != (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_2_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_3_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_2_children_2_types_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_3_children_3_types_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Zoo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Zoo);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_2_children_2_types_reverse_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c2, Bar);
    ecs_add(world, c1, Foo);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_3_children_3_types_reverse_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Zoo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_add(world, c3, Zoo);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_2_lvl_nested_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, c1, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, ic1, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_3_lvl_nested_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, c1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, c2, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic1 = ecs_get_target(world, i, c1, 0);
    test_assert(ic1 != 0);
    test_assert((c1 - p) == (ic1 - i));

    ecs_entity_t ic2 = ecs_get_target(world, ic1, c2, 0);
    test_assert(ic2 != 0);
    test_assert((c2 - p) == (ic2 - i));

    ecs_entity_t ic3 = ecs_get_target(world, ic2, c3, 0);
    test_assert(ic3 != 0);
    test_assert((c3 - p) == (ic3 - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_recycled_children_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_delete(world, ecs_new(world));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    test_assert(p != (uint32_t)p);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - (uint32_t)p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_recycled_instance_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_delete(world, ecs_new(world));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(i != (uint32_t)i);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - p) == ((uint32_t)ic - (uint32_t)i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_children_recycled_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c != (uint32_t)c);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert(((uint32_t)c - p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_recycled_children_recycled_offset_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_delete(world, ecs_new(world));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    test_assert(p != (uint32_t)p);

    ecs_delete(world, ecs_new(world));

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c != (uint32_t)c);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert(((uint32_t)c - (uint32_t)p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_recycled_children_recycled_offset_id_different_generation(void) {
    ecs_world_t *world = ecs_mini();

    ecs_delete(world, ecs_new(world));

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    test_assert(p != (uint32_t)p);

    ecs_delete(world, ecs_new(world));
    ecs_delete(world, ecs_new(world));

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c != (uint32_t)c);
    test_assert((c >> 32) != (p >> 32));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert(((uint32_t)c - (uint32_t)p) == (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id_occupied(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new(world);
    ecs_entity_t x = ecs_new(world); // Occupy instance child id

    test_assert((c - p) == (x - i));

    ecs_add_pair(world, i, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);
    test_assert(ic != x);

    test_assert((c - p) != (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id_recycled_occupied(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new(world);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t x = ecs_new(world); // Occupy instance child id

    test_assert((c - p) == ((uint32_t)x - i));

    ecs_add_pair(world, i, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);
    test_assert(ic != x);
    test_assert((uint32_t)ic != (uint32_t)x);

    test_assert((c - p) != (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_ordered_children_child_offset_w_smaller_child_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_delete(world, a);
    ecs_delete(world, b);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, EcsOrderedChildren);

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    test_assert(c < p);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t ic = ecs_get_target(world, i, c, 0);
    test_assert(ic != 0);

    test_assert((c - p) != (ic - i));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_children_w_gap_id(void) {
    ecs_world_t* world = ecs_init();

    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t prefab_child_1 = ecs_new_w_parent(world, prefab, NULL);
    ecs_entity_t gap_1 = ecs_new(world);
    ecs_entity_t prefab_child_2 = ecs_new_w_parent(world, prefab, NULL);
    ecs_entity_t gap_2 = ecs_new(world);
    ecs_entity_t prefab_child_3 = ecs_new_w_parent(world, prefab, NULL);

    test_assert(ecs_is_alive(world, prefab_child_1));
    test_assert(ecs_is_alive(world, prefab_child_2));
    test_assert(ecs_is_alive(world, prefab_child_3));
    test_assert(ecs_has_id(world, prefab_child_1, ecs_id(EcsParent)));
    test_assert(ecs_has_id(world, prefab_child_2, ecs_id(EcsParent)));
    test_assert(ecs_has_id(world, prefab_child_3, ecs_id(EcsParent)));

    uint32_t offset_1 = prefab_child_1 - prefab;
    uint32_t offset_2 = prefab_child_2 - prefab;
    uint32_t offset_3 = prefab_child_3 - prefab;
    test_assert(offset_2 != (offset_1 + 1));

    ecs_entity_t instance = ecs_new(world);
    ecs_add_pair(world, instance, EcsIsA, prefab);

    ecs_entities_t children = ecs_get_ordered_children(world, instance);
    test_int(children.count, 3);

    uint32_t instance_offset_1 = children.ids[0] - instance;
    uint32_t instance_offset_2 = children.ids[1] - instance;
    uint32_t instance_offset_3 = children.ids[2] - instance;

    test_int(offset_1, instance_offset_1);
    test_int(offset_2, instance_offset_2);
    test_int(offset_3, instance_offset_3);

    test_assert(ecs_is_alive(world, children.ids[0]));
    test_assert(ecs_is_alive(world, children.ids[1]));
    test_assert(ecs_is_alive(world, children.ids[2]));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_to_deleted(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent);
    ecs_set(stage_1, child, EcsParent, {parent});
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_to_deleted_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent);
    ecs_add(stage_1, child, Foo);
    ecs_set(stage_1, child, EcsParent, {parent});
    ecs_add(stage_1, child, Bar);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_to_deleted_w_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add(world, child, Foo);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent);
    ecs_set(stage_1, child, EcsParent, {parent});
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_to_deleted_batched_w_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent);
    ecs_add(stage_1, child, Foo);
    ecs_set(stage_1, child, EcsParent, {parent});
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_existing_parent_to_deleted(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world); 
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, NULL);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent_b);
    ecs_set(stage_1, child, EcsParent, {parent_b});
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, parent_b));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_existing_parent_to_deleted_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world); 
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, NULL);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent_b);
    ecs_add(stage_1, child, Foo);
    ecs_set(stage_1, child, EcsParent, {parent_b});
    ecs_add(stage_1, child, Bar);
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, parent_b));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_reparent_to_deleted_parent_two_stages(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, NULL);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_delete(stage, parent_b);
    ecs_set(stage, child, EcsParent, {parent_b});
    ecs_merge(stage);

    test_assert(ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, parent_b));
    test_assert(!ecs_is_alive(world, child));

    ecs_delete(world, parent_a);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_reparent_to_deleted_parent_two_stages_batched(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, NULL);
    ecs_entity_t sibling = ecs_new_w_parent(world, parent_a, NULL);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_delete(stage, parent_b);
    ecs_add(stage, child, Foo);
    ecs_set(stage, child, EcsParent, {parent_b});
    ecs_add(stage, child, Bar);
    ecs_merge(stage);

    test_assert(ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, parent_b));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, sibling));

    ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
    test_int(children.count, 1);
    test_uint(children.ids[0], sibling);

    const ecs_component_record_t *cr = flecs_components_get(
        world, ecs_childof(parent_a));

    test_assert(count_children_in_table(world, cr, ecs_get_table(world, sibling)) != 0);
    test_int(count_children_in_table(world, cr, ecs_get_table(world, sibling)), 1);

    ecs_delete(world, parent_a);
    test_assert(!ecs_is_alive(world, sibling));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_reparent_named_child_to_deleted_parent_two_stages(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent_a, "child");
    ecs_entity_t sibling = ecs_new_w_parent(world, parent_a, "sibling");

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_delete(stage, parent_b);
    ecs_set(stage, child, EcsParent, {parent_b});
    ecs_merge(stage);

    test_assert(ecs_is_alive(world, parent_a));
    test_assert(!ecs_is_alive(world, parent_b));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, sibling));
    test_assert(ecs_lookup_child(world, parent_a, "child") == 0);
    test_uint(ecs_lookup_child(world, parent_a, "sibling"), sibling);

    ecs_entities_t children = ecs_get_ordered_children(world, parent_a);
    test_int(children.count, 1);
    test_uint(children.ids[0], sibling);

    ecs_entity_t replacement = ecs_new_w_parent(world, parent_a, "child");
    test_assert(ecs_is_alive(world, replacement));
    test_uint(ecs_lookup_child(world, parent_a, "child"), replacement);

    ecs_delete(world, parent_a);
    test_assert(!ecs_is_alive(world, sibling));
    test_assert(!ecs_is_alive(world, replacement));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_remove_set_parent_different_stages(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ecs_world_t *stage_a = ecs_get_stage(world, 0);
    ecs_world_t *stage_b = ecs_get_stage(world, 1);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, {parent});

    ecs_readonly_begin(world, true);
    ecs_remove(stage_a, child, EcsParent);
    ecs_set(stage_b, child, EcsParent, {parent});
    ecs_readonly_end(world);

    test_assert(ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, child));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_remove_set_parent_different_stages_batched(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_world_t *stage_a = ecs_get_stage(world, 0);
    ecs_world_t *stage_b = ecs_get_stage(world, 1);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, {parent});

    ecs_readonly_begin(world, false);
    ecs_add(stage_a, child, Foo);
    ecs_remove(stage_a, child, EcsParent);
    ecs_add(stage_b, child, Bar);
    ecs_set(stage_b, child, EcsParent, {parent});
    ecs_readonly_end(world);

    test_assert(ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, child));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_remove_set_parent_different_stages_w_observer(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ecs_world_t *stage_a = ecs_get_stage(world, 0);
    ecs_world_t *stage_b = ecs_get_stage(world, 1);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(EcsParent) }},
        .events = { EcsOnSet },
        .callback = DummyObserver
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, {parent});

    ecs_readonly_begin(world, false);
    ecs_remove(stage_a, child, EcsParent);
    ecs_set(stage_b, child, EcsParent, {parent});
    ecs_readonly_end(world);

    test_assert(ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, child));

    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_reparent_to_deleted_parent(void) {
    ecs_world_t* world = ecs_mini();

    ecs_observer(world, {
        .query.terms = {{ ecs_id(EcsParent) }},
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t parent2 = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, child, EcsParent, {parent2});
    ecs_remove(stage_1, child, EcsParent);
    ecs_delete(stage_1, parent);
    ecs_set(stage_1, child, EcsParent, {parent});
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, parent2));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_remove_set_parent_cycle(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_set(world, child, EcsParent, {parent});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, parent, EcsParent, {child});
    ecs_remove(stage_1, parent, EcsParent);
    ecs_set(stage_1, parent, EcsParent, {child});

    test_expect_abort();
    ecs_merge(stage_1);
}

void NonFragmentingChildOf_delete_mixed_tree_1(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t child_b = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t gchild_a = ecs_new_w_pair(world, EcsChildOf, child_a);
    ecs_entity_t gchild_b = ecs_new_w_pair(world, EcsChildOf, child_b);

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(!ecs_is_alive(world, child_b));
    test_assert(!ecs_is_alive(world, gchild_a));
    test_assert(!ecs_is_alive(world, gchild_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_mixed_tree_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t child_b = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t gchild_a = ecs_new_w_parent(world, child_a, NULL);
    ecs_entity_t gchild_b = ecs_new_w_parent(world, child_b, NULL);

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(!ecs_is_alive(world, child_b));
    test_assert(!ecs_is_alive(world, gchild_a));
    test_assert(!ecs_is_alive(world, gchild_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_mixed_tree_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t root = ecs_new(world);
    ecs_add(world, root, Foo);
    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, EcsParent, {root});
    ecs_add_pair(world, parent, EcsIsA, prefab);

    ecs_entity_t child_a = ecs_new(world);
    ecs_add_pair(world, child_a, EcsChildOf, parent);
    
    ecs_entity_t child_b = ecs_new(world);
    ecs_set(world, child_b, EcsParent, {parent});

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child_a));
    test_assert(!ecs_is_alive(world, child_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_mixed_tree_4(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, EcsParent, {a});

    ecs_entity_t c = ecs_new(world);
    ecs_add_pair(world, c, EcsIsA, b);
    test_assert(!ecs_has(world, c, EcsParent));

    ecs_entity_t d = ecs_new(world);
    ecs_add_pair(world, d, EcsChildOf, c);

    ecs_delete(world, a);
    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_has_pair(world, c, EcsIsA, EcsWildcard));

    test_assert(ecs_is_alive(world, c));
    test_assert(ecs_is_alive(world, d));
    ecs_add(world, d, Foo);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_mixed_tree_5(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, SimulatedBy);
    ecs_add_pair(world, ecs_id(SimulatedBy), EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t sim = ecs_new(world);
    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_entity_t c = ecs_new(world);

    ecs_add_pair(world, b, SimulatedBy, sim);
    ecs_set(world, b, EcsParent, {a});

    ecs_add_pair(world, a, EcsChildOf, sim);
    ecs_add_pair(world, a, SimulatedBy, sim);

    ecs_set(world, c, EcsParent, {b});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_delete(stage_1, sim);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, sim));
    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));

    ecs_fini(world);
}

void NonFragmentingChildOf_add_prefab_tag_after_hierarchy_creation(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t mom = ecs_new(world);
    ecs_entity_t daughter = ecs_new(world);
    ecs_entity_t granddaughter = ecs_new(world);

    ecs_add_id(world, mom, EcsOrderedChildren);
    ecs_add_id(world, daughter, EcsOrderedChildren);

    ecs_set(world, daughter, EcsParent, {mom});
    ecs_set(world, granddaughter, EcsParent, {daughter});

    ecs_add_id(world, mom, EcsPrefab);

    ecs_entity_t a = ecs_new(world);
    ecs_add_pair(world, a, EcsIsA, mom);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, a);
        test_int(children.count, 1);
        ecs_entity_t a_child = children.ids[0];
        test_assert(ecs_has_pair(world, a_child, EcsIsA, daughter));
        test_int(ecs_get_target(world, a_child, EcsParentDepth, 0), 1);

        ecs_entities_t gchildren = ecs_get_ordered_children(world, a_child);
        test_int(gchildren.count, 1);
        ecs_entity_t a_gchild = gchildren.ids[0];
        test_assert(ecs_has_pair(world, a_gchild, EcsIsA, granddaughter));
        test_int(ecs_get_target(world, a_gchild, EcsParentDepth, 0), 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_add_prefab_tag_after_hierarchy_creation(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t mom = ecs_new(world);
    ecs_entity_t daughter = ecs_new(world);
    ecs_entity_t granddaughter = ecs_new(world);

    ecs_add_id(world, mom, EcsOrderedChildren);
    ecs_add_id(world, daughter, EcsOrderedChildren);

    ecs_set(world, daughter, EcsParent, {mom});
    ecs_set(world, granddaughter, EcsParent, {daughter});

    ecs_add_id(world, mom, EcsPrefab);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t a = ecs_new(stage_1);
    ecs_add_pair(stage_1, a, EcsIsA, mom);
    ecs_merge(stage_1);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, a);
        test_int(children.count, 1);
        ecs_entity_t a_child = children.ids[0];
        test_assert(ecs_has_pair(world, a_child, EcsIsA, daughter));
        test_int(ecs_get_target(world, a_child, EcsParentDepth, 0), 1);

        ecs_entities_t gchildren = ecs_get_ordered_children(world, a_child);
        test_int(gchildren.count, 1);
        ecs_entity_t a_gchild = gchildren.ids[0];
        test_assert(ecs_has_pair(world, a_gchild, EcsIsA, granddaughter));
        test_int(ecs_get_target(world, a_gchild, EcsParentDepth, 0), 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_add_prefab_tag_after_hierarchy_creation_2(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t mom = ecs_new(world);
    ecs_entity_t daughter = ecs_new_w(world, Foo);
    ecs_entity_t granddaughter = ecs_new_w(world, Bar);

    ecs_add_id(world, mom, EcsOrderedChildren);
    ecs_add_id(world, daughter, EcsOrderedChildren);

    ecs_set(world, daughter, EcsParent, {mom});
    ecs_set(world, granddaughter, EcsParent, {daughter});

    ecs_add_id(world, mom, EcsPrefab);

    ecs_entity_t a = ecs_new(world);
    ecs_add_pair(world, a, EcsIsA, mom);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, a);
        test_int(children.count, 1);
        ecs_entity_t a_child = children.ids[0];
        test_assert(ecs_has_pair(world, a_child, EcsIsA, daughter));
        test_assert(ecs_has(world, a_child, Foo));
        test_int(ecs_get_target(world, a_child, EcsParentDepth, 0), 1);

        ecs_entities_t gchildren = ecs_get_ordered_children(world, a_child);
        test_int(gchildren.count, 1);
        ecs_entity_t a_gchild = gchildren.ids[0];
        test_assert(ecs_has_pair(world, a_gchild, EcsIsA, granddaughter));
        test_assert(ecs_has(world, a_gchild, Bar));
        test_int(ecs_get_target(world, a_gchild, EcsParentDepth, 0), 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_add_prefab_tag_after_hierarchy_creation_2(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t mom = ecs_new(world);
    ecs_entity_t daughter = ecs_new_w(world, Foo);
    ecs_entity_t granddaughter = ecs_new_w(world, Bar);

    ecs_add_id(world, mom, EcsOrderedChildren);
    ecs_add_id(world, daughter, EcsOrderedChildren);

    ecs_set(world, daughter, EcsParent, {mom});
    ecs_set(world, granddaughter, EcsParent, {daughter});

    ecs_add_id(world, mom, EcsPrefab);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t a = ecs_new(stage_1);
    ecs_add_pair(stage_1, a, EcsIsA, mom);
    ecs_merge(stage_1);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, a);
        test_int(children.count, 1);
        ecs_entity_t a_child = children.ids[0];
        test_assert(ecs_has_pair(world, a_child, EcsIsA, daughter));
        test_assert(ecs_has(world, a_child, Foo));
        test_int(ecs_get_target(world, a_child, EcsParentDepth, 0), 1);

        ecs_entities_t gchildren = ecs_get_ordered_children(world, a_child);
        test_int(gchildren.count, 1);
        ecs_entity_t a_gchild = gchildren.ids[0];
        test_assert(ecs_has_pair(world, a_gchild, EcsIsA, granddaughter));
        test_assert(ecs_has(world, a_gchild, Bar));
        test_int(ecs_get_target(world, a_gchild, EcsParentDepth, 0), 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_and_remove_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t root_pf = ecs_new(world);
    ecs_add_id(world, root_pf, EcsPrefab);
    ecs_add_id(world, root_pf, EcsOrderedChildren);

    ecs_entity_t child_pf = ecs_new(world);
    ecs_add_id(world, child_pf, EcsPrefab);
    ecs_set(world, child_pf, EcsParent, {root_pf});

    ecs_entity_t grandparent = ecs_new(world);
    ecs_add_id(world, grandparent, EcsOrderedChildren);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, EcsParent, {grandparent});
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t inst = ecs_new(world);
    ecs_add_pair(world, inst, EcsIsA, child_pf);
    ecs_add_id(world, inst, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_set(stage_1, inst, EcsParent, {parent});
        ecs_remove_id(stage_1, inst, TagA);
    ecs_merge(stage_1);

    test_assert(ecs_get_parent(world, inst) == parent);
    test_assert(!ecs_has_id(world, inst, TagA));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_set_parent_to_deleted_entity(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t dont_fragment = ecs_new(world);
    ecs_add_id(world, dont_fragment, EcsDontFragment);

    ecs_entity_t deleted = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_entity_t other = ecs_new(world);
    ecs_entity_t grandchild = ecs_new(world);
    ecs_delete(world, deleted);

    test_assert(!ecs_is_alive(world, deleted));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    test_expect_abort();
    ecs_set(stage_1, child, EcsParent, {deleted});
    ecs_add_id(stage_1, other, dont_fragment);
    ecs_remove_pair(stage_1, grandchild, EcsChildOf, child);
    ecs_merge(stage_1);

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_reparent_to_deleted_entity_w_sparse(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t sparse = ecs_new(world);
    ecs_add_id(world, sparse, EcsSparse);

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t deleted = ecs_new(world);
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_add_id(world, deleted, tag);
    ecs_set(world, child, EcsParent, {parent});
    ecs_delete_with(world, tag);

    test_assert(ecs_get_parent(world, child) == parent);
    test_assert(!ecs_is_alive(world, deleted));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_id(stage_1, child, sparse);
    test_expect_abort();
    ecs_set(stage_1, child, EcsParent, {deleted});
    ecs_merge(stage_1);

    ecs_fini(world);
}

void NonFragmentingChildOf_set_parent_to_deleted_entity_w_ordered_child(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t deleted = ecs_new(world);
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_delete(world, deleted);

    ecs_add_id(world, child, EcsOrderedChildren);
    ecs_add_pair(world, child, EcsChildOf, parent);

    test_assert(ecs_get_parent(world, child) == parent);
    test_assert(!ecs_is_alive(world, deleted));

    test_expect_abort();
    ecs_set(world, parent, EcsParent, {deleted});

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_component_of_prefab_child(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_id(world, child, tag);
    ecs_set(world, child, EcsParent, {prefab});

    ecs_entity_t inst_a = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_entities_t children_a = ecs_get_ordered_children(world, inst_a);
    test_int(1, children_a.count);
    test_assert(ecs_has_id(world, children_a.ids[0], tag));

    test_expect_abort();
    ecs_delete(world, tag);

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_delete_component_of_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_id(world, child, tag);
    ecs_set(world, child, EcsParent, {prefab});

    ecs_entity_t inst_a = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_entities_t children_a = ecs_get_ordered_children(world, inst_a);
    test_int(1, children_a.count);
    test_assert(ecs_has_id(world, children_a.ids[0], tag));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_pair_of_prefab_child(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, rel, tgt);
    ecs_set(world, child, EcsParent, {prefab});

    ecs_entity_t inst_a = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_entities_t children_a = ecs_get_ordered_children(world, inst_a);
    test_int(1, children_a.count);
    test_assert(ecs_has_pair(world, children_a.ids[0], rel, tgt));

    test_expect_abort();
    ecs_delete(world, rel);

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_delete_pair_of_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, rel, tgt);
    ecs_set(world, child, EcsParent, {prefab});

    ecs_entity_t inst_a = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_entities_t children_a = ecs_get_ordered_children(world, inst_a);
    test_int(1, children_a.count);
    test_assert(ecs_has_pair(world, children_a.ids[0], rel, tgt));

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_w_mixed_childof_different_parents(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_a = ecs_new(world);
    ecs_entity_t child_b = ecs_new(world);

    ecs_add_pair(world, child_b, EcsChildOf, parent_a);
    ecs_set(world, child_a, EcsParent, {parent_a});
    ecs_set(world, child_b, EcsParent, {parent_b});

    ecs_entities_t children_a = ecs_get_ordered_children(world, parent_a);
    test_int(1, children_a.count);
    test_uint(child_a, children_a.ids[0]);

    ecs_entities_t children_b = ecs_get_ordered_children(world, parent_b);
    test_int(1, children_b.count);
    test_uint(child_b, children_b.ids[0]);

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_w_ordered_child_w_up_traversable(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_add_id(world, rel, EcsTraversable);
    ecs_add_pair(world, rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t grandparent = ecs_new(world);
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t other = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_add_pair(world, other, rel, grandparent);
    ecs_add_pair(world, child, EcsChildOf, parent);
    ecs_add_id(world, parent, EcsOrderedChildren);
    ecs_set(world, parent, EcsParent, {grandparent});

    test_assert(ecs_get_parent(world, parent) == grandparent);
    test_assert(ecs_get_parent(world, child) == parent);

    ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(1, children.count);
    test_uint(child, children.ids[0]);

    ecs_delete(world, grandparent);

    test_assert(!ecs_is_alive(world, grandparent));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, other));
    test_assert(!ecs_has_pair(world, other, rel, grandparent));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_reparent_mixed_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, parent_b, EcsParent, {parent_a});
    ecs_add_pair(stage_1, child, EcsChildOf, parent_a);
    ecs_set(stage_1, child, EcsParent, {parent_b});
    ecs_merge(stage_1);

    test_assert(ecs_get_parent(world, parent_b) == parent_a);
    test_assert(ecs_get_parent(world, child) == parent_b);
    test_assert(!ecs_has_pair(world, child, EcsChildOf, parent_a));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_b));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_parent_w_mixed_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_a = ecs_new(world);
    ecs_entity_t child_b = ecs_new(world);

    ecs_set(world, child_b, EcsParent, {parent});
    ecs_add_id(world, parent, EcsPrefab);
    ecs_add_pair(world, child_a, EcsChildOf, parent);

    test_assert(ecs_has_id(world, child_a, EcsPrefab));
    test_assert(ecs_has_id(world, child_b, EcsPrefab));

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, parent);
    test_assert(instance != 0);

    {
        ecs_entity_t i_b = ecs_get_target(world, instance, child_b, 0);
        test_assert(i_b != 0);
        test_assert(ecs_has_pair(world, i_b, EcsIsA, child_b));
        test_assert(ecs_get_parent(world, i_b) == instance);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_after_add_child(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_a = ecs_new_w_parent(world, p, "child_a");

    ecs_entity_t i1 = ecs_new_w_pair(world, EcsIsA, p);
    {
        ecs_entities_t entities = ecs_get_ordered_children(world, i1);
        test_int(entities.count, 1);
        test_assert(ecs_has_pair(world, entities.ids[0], EcsIsA, p_a));
    }

    test_expect_abort();
    ecs_new_w_parent(world, p, "child_b");
}

static int childof_w_wildcard_event_observer_invoked = 0;

static void ChildOfPairObserver(ecs_iter_t *it) {
    childof_w_wildcard_event_observer_invoked += it->count;
}

static void DummyWildcardEventObserver(ecs_iter_t *it) {
    (void)it;
}

void NonFragmentingChildOf_set_parent_w_childof_observer_and_wildcard_event_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsWildcard },
        .callback = DummyWildcardEventObserver
    });

    ecs_entity_t parent = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsChildOf, parent) }},
        .events = { EcsOnAdd },
        .callback = ChildOfPairObserver
    });

    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { parent });
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));

    test_int(childof_w_wildcard_event_observer_invoked, 1);

    ecs_fini(world);
}

static void prefab_get_target_abort(void) {
    test_int(ecs_log_last_error(), ECS_INVALID_OPERATION);
    test_abort();
}

void NonFragmentingChildOf_prefab_get_target_after_delete_instance_child(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_get_api();
    os_api.abort_ = prefab_get_target_abort;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-5);

    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    (void)c1;

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    test_assert(ic2 != 0);

    ecs_delete(world, ic2);

    test_expect_abort();
    ecs_get_target(world, i, c2, 0);
}

void NonFragmentingChildOf_defer_remove_add_batched_w_sibling_in_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t q = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, q, NULL);

    ecs_set(world, c1, Position, {1, 1});
    ecs_set(world, c2, Position, {2, 2});
    ecs_set(world, c3, Position, {3, 3});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, c1, Position);
    ecs_add(stage_1, c1, Velocity);
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, c2));
    test_assert(ecs_has(world, c2, Position));
    test_assert(ecs_get_parent(world, c2) == p);

    ecs_query_t *qry = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_childof(p) }
        }
    });

    ecs_iter_t it = ecs_query_iter(world, qry);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(qry);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_after_rename_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child = ecs_new_w_parent(world, p, "OriginalChildName");

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(i != 0);

    ecs_set_name(world, child, "Renamed_Child_With_A_Much_Longer_Name_AAAAAAAA");

    ecs_entity_t p2 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p2, EcsIsA, p);

    ecs_entities_t children = ecs_get_ordered_children(world, p2);
    test_int(children.count, 1);
    test_str(ecs_get_name(world, children.ids[0]),
        "Renamed_Child_With_A_Much_Longer_Name_AAAAAAAA");

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_w_instantiated_prefab_non_fragmenting_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {base}));

    ecs_entity_t t = ecs_new(world);
    ecs_add_pair(world, child, Rel, t);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    test_assert(inst != 0);
    ecs_delete(world, inst);

    ecs_fini(world);

    test_assert(true);
}

void NonFragmentingChildOf_delete_instantiated_prefab_non_fragmenting_child(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {prefab}));
    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, prefab);

    ecs_delete(world, instance);
    ecs_delete(world, prefab);

    test_assert(!ecs_is_alive(world, prefab));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_instanced_prefab_non_fragmenting_child(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {prefab}));
    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, prefab);

    test_assert(ecs_is_alive(world, instance));

    ecs_delete(world, prefab);

    test_assert(!ecs_is_alive(world, prefab));
    test_assert(!ecs_is_alive(world, child));

    test_assert(ecs_is_alive(world, instance));
    test_assert(!ecs_has_pair(world, instance, EcsIsA, prefab));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_instanced_nested_prefab_non_fragmenting_child(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t outer = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t inner = ecs_insert(world, ecs_value(EcsParent, {outer}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {inner}));

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, inner);
    ecs_entity_t outer_instance = ecs_new_w_pair(world, EcsIsA, outer);

    test_assert(ecs_is_alive(world, instance));

    ecs_delete(world, outer);

    test_assert(!ecs_is_alive(world, outer));
    test_assert(!ecs_is_alive(world, inner));
    test_assert(!ecs_is_alive(world, child));

    test_assert(ecs_is_alive(world, instance));
    test_assert(!ecs_has_pair(world, instance, EcsIsA, inner));

    test_assert(ecs_is_alive(world, outer_instance));
    test_assert(!ecs_has_pair(world, outer_instance, EcsIsA, outer));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_nested_prefab_after_delete_instance_and_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t outer = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t inner = ecs_insert(world, ecs_value(EcsParent, {outer}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {inner}));
    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, inner);

    ecs_delete(world, instance);
    /* Remove the empty IsA table so inner's non-fragmenting children */
    /* are deleted through the optimized recursive path. */
    ecs_shrink(world);

    ecs_delete(world, outer);

    test_assert(!ecs_is_alive(world, outer));
    test_assert(!ecs_is_alive(world, inner));
    test_assert(!ecs_is_alive(world, child));
    test_assert(!ecs_is_alive(world, instance));

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_set(world, child, EcsParent, { parent });

    test_uint(ecs_get_parent(world, child), parent);

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 1);
    test_uint(children.ids[0], child);

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_3_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_1 = ecs_new(world);
    ecs_add_pair(world, child_1, EcsChildOf, parent);
    ecs_entity_t child_2 = ecs_new(world);
    ecs_add_pair(world, child_2, EcsChildOf, parent);
    ecs_entity_t child_3 = ecs_new(world);
    ecs_add_pair(world, child_3, EcsChildOf, parent);

    ecs_set(world, child_1, EcsParent, { parent });
    ecs_set(world, child_2, EcsParent, { parent });
    ecs_set(world, child_3, EcsParent, { parent });

    test_uint(ecs_get_parent(world, child_1), parent);
    test_uint(ecs_get_parent(world, child_2), parent);
    test_uint(ecs_get_parent(world, child_3), parent);

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 3);

    int32_t i, found_1 = 0, found_2 = 0, found_3 = 0;
    for (i = 0; i < children.count; i ++) {
        found_1 += children.ids[i] == child_1;
        found_2 += children.ids[i] == child_2;
        found_3 += children.ids[i] == child_3;
    }

    test_int(found_1, 1);
    test_int(found_2, 1);
    test_int(found_3, 1);

    int32_t count = 0;
    ecs_iter_t it = ecs_children(world, parent);
    while (ecs_children_next(&it)) {
        count += it.count;
    }
    test_int(count, 3);

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_3_children_remove_childof_first(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_1 = ecs_new(world);
    ecs_add_pair(world, child_1, EcsChildOf, parent);
    ecs_entity_t child_2 = ecs_new(world);
    ecs_add_pair(world, child_2, EcsChildOf, parent);
    ecs_entity_t child_3 = ecs_new(world);
    ecs_add_pair(world, child_3, EcsChildOf, parent);

    ecs_remove_pair(world, child_1, EcsChildOf, EcsWildcard);
    ecs_set(world, child_1, EcsParent, { parent });
    ecs_remove_pair(world, child_2, EcsChildOf, EcsWildcard);
    ecs_set(world, child_2, EcsParent, { parent });
    ecs_remove_pair(world, child_3, EcsChildOf, EcsWildcard);
    ecs_set(world, child_3, EcsParent, { parent });

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 3);

    int32_t i, found_1 = 0, found_2 = 0, found_3 = 0;
    for (i = 0; i < children.count; i ++) {
        found_1 += children.ids[i] == child_1;
        found_2 += children.ids[i] == child_2;
        found_3 += children.ids[i] == child_3;
    }

    test_int(found_1, 1);
    test_int(found_2, 1);
    test_int(found_3, 1);

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_3_children_w_ordered_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_entity_t child_1 = ecs_new(world);
    ecs_add_pair(world, child_1, EcsChildOf, parent);
    ecs_entity_t child_2 = ecs_new(world);
    ecs_add_pair(world, child_2, EcsChildOf, parent);
    ecs_entity_t child_3 = ecs_new(world);
    ecs_add_pair(world, child_3, EcsChildOf, parent);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
        test_uint(children.ids[0], child_1);
        test_uint(children.ids[1], child_2);
        test_uint(children.ids[2], child_3);
    }

    ecs_set(world, child_1, EcsParent, { parent });
    ecs_set(world, child_2, EcsParent, { parent });
    ecs_set(world, child_3, EcsParent, { parent });

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 3);
    test_uint(children.ids[0], child_1);
    test_uint(children.ids[1], child_2);
    test_uint(children.ids[2], child_3);

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_entity_t grand_child_1 = ecs_new(world);
    ecs_add_pair(world, grand_child_1, EcsChildOf, child);
    ecs_entity_t grand_child_2 = ecs_new(world);
    ecs_add_pair(world, grand_child_2, EcsChildOf, child);

    ecs_set(world, grand_child_1, EcsParent, { child });
    ecs_set(world, grand_child_2, EcsParent, { child });
    ecs_set(world, child, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_uint(children.ids[0], child);
    }

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, child);
        test_int(children.count, 2);

        int32_t i, found_1 = 0, found_2 = 0;
        for (i = 0; i < children.count; i ++) {
            found_1 += children.ids[i] == grand_child_1;
            found_2 += children.ids[i] == grand_child_2;
        }

        test_int(found_1, 1);
        test_int(found_2, 1);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_convert_childof_to_parent_w_named_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child_1 = ecs_entity(world, { .name = "child_1" });
    ecs_add_pair(world, child_1, EcsChildOf, parent);
    ecs_entity_t child_2 = ecs_entity(world, { .name = "child_2" });
    ecs_add_pair(world, child_2, EcsChildOf, parent);

    ecs_set(world, child_1, EcsParent, { parent });
    ecs_set(world, child_2, EcsParent, { parent });

    const ecs_entities_t children = ecs_get_ordered_children(world, parent);
    test_int(children.count, 2);

    test_uint(ecs_lookup_child(world, parent, "child_1"), child_1);
    test_uint(ecs_lookup_child(world, parent, "child_2"), child_2);

    ecs_fini(world);
}

void NonFragmentingChildOf_remove_childof_after_convert_sibling(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_1 = ecs_new(world);
    ecs_add_pair(world, child_1, EcsChildOf, parent);
    ecs_entity_t child_2 = ecs_new(world);
    ecs_add_pair(world, child_2, EcsChildOf, parent);
    ecs_entity_t child_3 = ecs_new(world);
    ecs_add_pair(world, child_3, EcsChildOf, parent);

    ecs_set(world, child_1, EcsParent, { parent });

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 3);
    }

    ecs_remove_pair(world, child_2, EcsChildOf, EcsWildcard);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 2);

        int32_t i, found_2 = 0;
        for (i = 0; i < children.count; i ++) {
            found_2 += children.ids[i] == child_2;
        }
        test_int(found_2, 0);
    }

    ecs_delete(world, child_3);

    {
        const ecs_entities_t children = ecs_get_ordered_children(world, parent);
        test_int(children.count, 1);
        test_uint(children.ids[0], child_1);
    }

    ecs_fini(world);
}

static int up_not_observer_invoked = 0;

static void UpNotObserver(ecs_iter_t *it) {
    up_not_observer_invoked += it->count;
}

void NonFragmentingChildOf_up_not_observer_defer_remove_add_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, TagA);

    up_not_observer_invoked = 0;

    ecs_observer(world, {
        .query.terms = {
            { .id = Tag, .src.id = EcsUp, .trav = EcsChildOf },
            { .id = TagA, .oper = EcsNot }
        },
        .events = { EcsOnAdd },
        .callback = UpNotObserver
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add_id(world, child, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_id(stage_1, child, TagA);
    ecs_add_id(stage_1, child, Tag);
    ecs_merge(stage_1);

    test_assert(ecs_has_id(world, child, Tag));
    test_assert(!ecs_has_id(world, child, TagA));
    test_uint(ecs_get_parent(world, child), parent);

    test_int(up_not_observer_invoked, 0);

    ecs_fini(world);
}

typedef struct MultiTermUpCtx {
    int32_t count;
    ecs_entity_t entities[16];
} MultiTermUpCtx;

static MultiTermUpCtx multi_term_up_ctx;

static void MultiTermUpObserver(ecs_iter_t *it) {
    for (int32_t i = 0; i < it->count; i ++) {
        if (multi_term_up_ctx.count < 16) {
            multi_term_up_ctx.entities[multi_term_up_ctx.count] =
                it->entities[i];
        }
        multi_term_up_ctx.count ++;
    }
}

static bool multi_term_up_visited(ecs_entity_t e) {
    for (int32_t i = 0; i < multi_term_up_ctx.count && i < 16; i ++) {
        if (multi_term_up_ctx.entities[i] == e) {
            return true;
        }
    }
    return false;
}

void NonFragmentingChildOf_multi_term_up_observer_visits_all_siblings(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);

    ecs_os_zeromem(&multi_term_up_ctx);

    ecs_observer(world, {
        .query.terms = {
            { .id = Tag, .src.id = EcsUp, .trav = EcsChildOf },
            { .id = Foo }
        },
        .events = { EcsOnAdd },
        .callback = MultiTermUpObserver
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child_1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t child_3 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);

    ecs_add(world, parent, Tag);

    test_int(multi_term_up_ctx.count, 3);
    test_assert(multi_term_up_visited(child_1));
    test_assert(multi_term_up_visited(child_2));
    test_assert(multi_term_up_visited(child_3));

    ecs_fini(world);
}

static void MultiTermUpPropagateObserver(ecs_iter_t *it) {
    ecs_id_t tag = *(ecs_id_t*)it->ctx;

    for (int32_t i = 0; i < it->count; i ++) {
        if (!ecs_has_id(it->stage, it->entities[i], tag)) {
            ecs_add_id(it->stage, it->entities[i], tag);
        }
    }
}

void NonFragmentingChildOf_multi_term_up_observer_propagates_to_subtree(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);

    ecs_id_t tag = Tag;

    ecs_observer(world, {
        .query.terms = {
            { .id = Tag, .src.id = EcsUp, .trav = EcsChildOf },
            { .id = Tag, .oper = EcsNot }
        },
        .events = { EcsOnAdd },
        .callback = MultiTermUpPropagateObserver,
        .ctx = &tag
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t children[3], grandchildren[6];

    for (int32_t c = 0; c < 3; c ++) {
        children[c] = ecs_insert(world, ecs_value(EcsParent, {parent}));
        ecs_add(world, children[c], Foo);

        for (int32_t g = 0; g < 2; g ++) {
            ecs_entity_t grandchild = ecs_insert(
                world, ecs_value(EcsParent, {children[c]}));
            ecs_add(world, grandchild, Foo);
            grandchildren[c * 2 + g] = grandchild;
        }
    }

    ecs_add(world, parent, Tag);

    for (int32_t c = 0; c < 3; c ++) {
        test_assert(ecs_has(world, children[c], Tag));

        for (int32_t g = 0; g < 2; g ++) {
            test_assert(ecs_has(world, grandchildren[c * 2 + g], Tag));
        }
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_readonly_new_table(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *s = ecs_get_stage(world, 0);
    ecs_entity_t child = ecs_new_w_parent(s, parent, NULL);
    test_assert(child != 0);
    ecs_readonly_end(world);

    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    const EcsParent *p = ecs_get(world, child, EcsParent);
    test_assert(p != NULL);
    test_uint(p->value, parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_w_name_readonly_new_table(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parent = ecs_entity(world, { .name = "p" });

    ecs_readonly_begin(world, false);
    ecs_world_t *s = ecs_get_stage(world, 0);
    ecs_entity_t child = ecs_new_w_parent(s, parent, "c");
    test_assert(child != 0);
    ecs_readonly_end(world);

    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_str(ecs_get_name(world, child), "c");
    test_uint(ecs_lookup(world, "p.c"), child);

    ecs_readonly_begin(world, false);
    ecs_entity_t again = ecs_new_w_parent(s, parent, "c");
    ecs_readonly_end(world);
    test_uint(again, child);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_named_child_not_last_row(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t a = ecs_new_w_parent(world, p1, "a");
    ecs_entity_t b = ecs_new_w_parent(world, p2, "b");
    ecs_entity_t c = ecs_new_w_parent(world, p1, "c");
    test_assert(a && b && c);
    test_assert(ecs_get_table(world, a) == ecs_get_table(world, b));
    test_assert(ecs_get_table(world, b) == ecs_get_table(world, c));
    test_uint(ecs_lookup(world, "p1.a"), a);
    test_uint(ecs_lookup(world, "p2.b"), b);
    test_uint(ecs_lookup(world, "p1.c"), c);

    ecs_delete(world, b);
    test_assert(!ecs_is_alive(world, b));
    test_uint(ecs_lookup(world, "p2.b"), 0);
    test_uint(ecs_lookup(world, "p1.a"), a);
    test_uint(ecs_lookup(world, "p1.c"), c);
    test_str(ecs_get_name(world, c), "c");

    ecs_entity_t b2 = ecs_new_w_parent(world, p2, "b");
    test_assert(b2 != 0);
    test_assert(b2 != b);
    test_assert(ecs_is_alive(world, b2));
    test_uint(ecs_lookup(world, "p2.b"), b2);

    ecs_delete(world, a);
    test_uint(ecs_lookup(world, "p1.a"), 0);
    test_uint(ecs_lookup(world, "p1.c"), c);
    test_uint(ecs_lookup(world, "p2.b"), b2);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_w_named_children(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t a = ecs_new_w_parent(world, p1, "a");
    ecs_entity_t x = ecs_new_w_parent(world, p2, "x");
    ecs_entity_t b = ecs_new_w_parent(world, p1, "b");
    ecs_entity_t y = ecs_new_w_parent(world, p2, "y");
    test_assert(a && x && b && y);

    ecs_delete(world, p1);
    test_assert(!ecs_is_alive(world, p1));
    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, x));
    test_assert(ecs_is_alive(world, y));
    test_uint(ecs_lookup(world, "p2.x"), x);
    test_uint(ecs_lookup(world, "p2.y"), y);

    ecs_entity_t x2 = ecs_new_w_parent(world, p2, "x");
    test_uint(x2, x);
    ecs_entity_t z = ecs_new_w_parent(world, p2, "z");
    test_uint(ecs_lookup(world, "p2.z"), z);

    ecs_fini(world);
}

void NonFragmentingChildOf_fini_w_named_children(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parents[16];
    int32_t i, j;
    for (i = 0; i < 16; i ++) {
        char name[8];
        ecs_os_snprintf(name, 8, "p%d", i);
        parents[i] = ecs_entity(world, { .name = name });
    }
    for (j = 0; j < 4; j ++) {
        char name[8];
        ecs_os_snprintf(name, 8, "c%d", j);
        for (i = 0; i < 16; i ++) {
            ecs_entity_t c = ecs_new_w_parent(world, parents[i], name);
            test_assert(c != 0);
        }
    }
    test_uint(ecs_lookup(world, "p3.c2"),
        ecs_lookup_child(world, parents[3], "c2"));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parents_w_named_children(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t parents[16];
    ecs_entity_t children[16][4];
    int32_t i, j;
    for (i = 0; i < 16; i ++) {
        char name[8];
        ecs_os_snprintf(name, 8, "p%d", i);
        parents[i] = ecs_entity(world, { .name = name });
    }
    for (j = 0; j < 4; j ++) {
        char name[8];
        ecs_os_snprintf(name, 8, "c%d", j);
        for (i = 0; i < 16; i ++) {
            children[i][j] = ecs_new_w_parent(world, parents[i], name);
            test_assert(children[i][j] != 0);
        }
    }

    for (i = 0; i < 16; i += 2) {
        ecs_delete(world, parents[i]);
    }

    for (i = 0; i < 16; i ++) {
        for (j = 0; j < 4; j ++) {
            char name[8];
            ecs_os_snprintf(name, 8, "c%d", j);
            if (i & 1) {
                test_assert(ecs_is_alive(world, children[i][j]));
                test_uint(ecs_lookup_child(world, parents[i], name),
                    children[i][j]);
            } else {
                test_assert(!ecs_is_alive(world, children[i][j]));
            }
        }
    }

    for (i = 1; i < 16; i += 2) {
        ecs_entity_t c = ecs_new_w_parent(world, parents[i], "c9");
        test_uint(ecs_lookup_child(world, parents[i], "c9"), c);
        test_uint(ecs_lookup_child(world, parents[i], "c0"), children[i][0]);
    }

    ecs_fini(world);
}

static int new_w_parent_on_add_invoked = 0;

static void NewWParentOnAdd(ecs_iter_t *it) {
    new_w_parent_on_add_invoked += it->count;
}

void NonFragmentingChildOf_new_w_parent_childof_on_add_observer(void) {
    ecs_world_t *world = ecs_mini();

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_pair(EcsChildOf, EcsWildcard) }},
        .events = { EcsOnAdd },
        .callback = NewWParentOnAdd
    });

    ecs_entity_t parent = ecs_new(world);

    new_w_parent_on_add_invoked = 0;
    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);
    test_int(new_w_parent_on_add_invoked, 1);
    test_uint(ecs_get_parent(world, child), parent);

    new_w_parent_on_add_invoked = 0;
    ecs_entity_t named = ecs_new_w_parent(world, parent, "child");
    test_int(new_w_parent_on_add_invoked, 1);
    test_uint(ecs_get_parent(world, named), parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_new_w_parent_childof_up_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_pair(EcsChildOf, EcsWildcard) },
            { .id = ecs_id(Position), .src.id = EcsUp, .inout = EcsIn }
        },
        .events = { EcsOnAdd },
        .callback = NewWParentOnAdd
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});

    new_w_parent_on_add_invoked = 0;
    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);
    test_int(new_w_parent_on_add_invoked, 1);
    test_uint(ecs_get_parent(world, child), parent);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_prefab_child_w_nested_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_entity(world, { .name = "Root" });
    ecs_add_id(world, root, EcsPrefab);
    ecs_entity_t b = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_set_name(world, b, "B");
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {b}));
    ecs_set_name(world, c, "C");
    ecs_entity_t d = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_set_name(world, d, "D");

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, b);
    test_assert(inst != 0);

    ecs_entities_t inst_children = ecs_get_ordered_children(world, inst);
    test_int(inst_children.count, 1);
    ecs_entity_t inst_c = inst_children.ids[0];
    test_assert(ecs_has_pair(world, inst_c, EcsIsA, c));

    inst_children = ecs_get_ordered_children(world, inst_c);
    test_int(inst_children.count, 1);
    ecs_entity_t inst_d = inst_children.ids[0];
    test_assert(ecs_has_pair(world, inst_d, EcsIsA, d));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_root_of_instantiated_prefab_child_w_nested_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_entity(world, { .name = "Root" });
    ecs_add_id(world, root, EcsPrefab);
    ecs_entity_t b = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_set_name(world, b, "B");
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {b}));
    ecs_set_name(world, c, "C");
    ecs_entity_t d = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_set_name(world, d, "D");

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, b);
    test_assert(inst != 0);

    ecs_entities_t inst_children = ecs_get_ordered_children(world, inst);
    test_int(inst_children.count, 1);
    ecs_entity_t inst_c = inst_children.ids[0];

    inst_children = ecs_get_ordered_children(world, inst_c);
    test_int(inst_children.count, 1);
    ecs_entity_t inst_d = inst_children.ids[0];

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, d));

    test_assert(ecs_is_alive(world, inst));
    test_assert(ecs_is_alive(world, inst_c));
    test_assert(ecs_is_alive(world, inst_d));
    test_assert(!ecs_has_pair(world, inst, EcsIsA, b));
    test_assert(!ecs_has_pair(world, inst_c, EcsIsA, c));
    test_assert(!ecs_has_pair(world, inst_d, EcsIsA, d));
    test_uint(ecs_get_parent(world, inst_c), inst);
    test_uint(ecs_get_parent(world, inst_d), inst_c);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_root_of_prefab_child_w_mixed_children_and_other_targets(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t root = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t b = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {b}));
    ecs_entity_t d = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, b);

    ecs_entity_t x = ecs_new(world);
    ecs_add_pair(world, x, Rel, b);
    ecs_add_pair(world, x, Rel, c);

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, d));
    test_assert(!ecs_is_alive(world, e));

    test_assert(ecs_is_alive(world, x));
    test_assert(!ecs_has_pair(world, x, Rel, b));
    test_assert(!ecs_has_pair(world, x, Rel, c));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_root_of_child_w_mixed_children_and_other_targets_cleanup_order(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t b = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {b}));
    ecs_entity_t d = ecs_insert(world, ecs_value(EcsParent, {c}));
    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, b);

    ecs_add(world, b, Foo);
    ecs_add(world, c, Foo);
    ecs_add(world, d, Foo);
    ecs_add(world, e, Foo);

    ecs_entity_t x = ecs_new(world);
    ecs_add_pair(world, x, Rel, b);
    ecs_add_pair(world, x, Rel, c);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = {EcsOnRemove},
        .callback = CheckDeleteOrder
    });

    ecs_delete(world, root);

    test_int(delete_count, 4);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, d));
    test_assert(!ecs_is_alive(world, e));

    test_assert(ecs_is_alive(world, x));
    test_assert(!ecs_has_pair(world, x, Rel, b));
    test_assert(!ecs_has_pair(world, x, Rel, c));

    ecs_fini(world);
}

static void RemoveAllChildOf(bool wildcard) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, parent, "a");
    ecs_entity_t b = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t nested = ecs_new_w_parent(world, a, "nested");
    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent) }},
        .events = {EcsOnRemove},
        .callback = CountChildOfOnRemove,
        .ctx = &count
    });

    ecs_remove_all(world, wildcard ? ecs_pair(EcsWildcard, parent) :
        ecs_childof(parent));

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, nested));
    test_assert(!ecs_has(world, a, EcsParent));
    test_assert(!ecs_has_pair(world, b, EcsChildOf, parent));
    test_uint(ecs_get_parent(world, a), 0);
    test_uint(ecs_get_parent(world, nested), a);
    test_uint(ecs_lookup(world, "a"), a);
    test_int(ecs_get_ordered_children(world, parent).count, 0);
    test_int(world->non_fragmenting_child_count, 1);
    test_int(count, 2);
    ecs_fini(world);
}

void NonFragmentingChildOf_remove_all_childof_mixed(void) {
    RemoveAllChildOf(false);
}

void NonFragmentingChildOf_remove_all_target_mixed(void) {
    RemoveAllChildOf(true);
}

static void CleanupChildOfPreservesPrefabs(bool delete, bool wildcard) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t b = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t c = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t d = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add_id(world, c, EcsPrefab);
    ecs_add_id(world, d, EcsPrefab);
    ecs_entity_t nested = ecs_new_w_parent(world, a, NULL);
    ecs_id_t id = wildcard ? ecs_pair(EcsWildcard, parent) : ecs_childof(parent);
    if (delete) {
        ecs_delete_with(world, id);
    } else {
        ecs_remove_all(world, id);
    }

    test_assert(ecs_is_alive(world, c));
    test_assert(ecs_is_alive(world, d));
    test_uint(ecs_get_parent(world, c), parent);
    test_uint(ecs_get_parent(world, d), parent);
    test_bool(ecs_is_alive(world, a), !delete);
    test_bool(ecs_is_alive(world, b), !delete);
    test_bool(ecs_is_alive(world, nested), !delete);
    if (!delete) {
        test_uint(ecs_get_parent(world, a), 0);
        test_uint(ecs_get_parent(world, b), 0);
        test_uint(ecs_get_parent(world, nested), a);
    }
    test_int(ecs_get_ordered_children(world, parent).count, 2);
    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, d));
    ecs_fini(world);
}

void NonFragmentingChildOf_remove_all_childof_preserves_prefabs(void) {
    CleanupChildOfPreservesPrefabs(false, false);
}

void NonFragmentingChildOf_remove_all_target_preserves_prefabs(void) {
    CleanupChildOfPreservesPrefabs(false, true);
}

void NonFragmentingChildOf_delete_with_childof_preserves_prefabs(void) {
    CleanupChildOfPreservesPrefabs(true, false);
}

void NonFragmentingChildOf_delete_with_target_preserves_prefabs(void) {
    CleanupChildOfPreservesPrefabs(true, true);
}

static void ConvertChildOfStorage(bool deferred, bool reparent) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t old_parent = ecs_entity(world, { .name = "old" });
    ecs_entity_t root = ecs_entity(world, { .name = "root" });
    ecs_entity_t new_parent = reparent ?
        ecs_new_w_pair(world, EcsChildOf, root) : old_parent;
    if (reparent) {
        ecs_set_name(world, new_parent, "new");
    }
    ecs_add_id(world, old_parent, EcsOrderedChildren);
    ecs_add_id(world, new_parent, EcsOrderedChildren);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, old_parent);
    ecs_set_name(world, child, "child");
    ecs_entity_t sibling = ecs_new_w_pair(world, EcsChildOf, old_parent);
    ecs_entity_t nested = ecs_new_w_parent(world, child, NULL);
    ecs_world_t *stage = deferred ? ecs_get_stage(world, 0) : world;
    ecs_set(stage, child, EcsParent, {new_parent});
    if (deferred) {
        ecs_merge(stage);
    }

    test_uint(ecs_get_parent(world, child), new_parent);
    test_uint(ecs_get_parent(world, nested), child);
    test_int(world->non_fragmenting_child_count, 2);
    test_uint(ecs_lookup_child(world, new_parent, "child"), child);
    if (reparent) {
        test_uint(ecs_lookup_child(world, old_parent, "child"), 0);
    }
    ecs_entities_t children = ecs_get_ordered_children(world, old_parent);
    test_int(children.count, reparent ? 1 : 2);
    test_uint(children.ids[0], sibling);
    if (!reparent) {
        test_uint(children.ids[1], child);
    }

    ecs_add_pair(stage, child, EcsChildOf, new_parent);
    if (deferred) {
        ecs_merge(stage);
    }
    test_assert(!ecs_has(world, child, EcsParent));
    test_uint(ecs_get_parent(world, child), new_parent);
    test_int(world->non_fragmenting_child_count, 1);
    children = ecs_get_ordered_children(world, new_parent);
    test_uint(children.ids[reparent ? 0 : 1], child);
    test_int(children.count, reparent ? 1 : 2);
    ecs_fini(world);
}

void NonFragmentingChildOf_convert_storage_keeps_membership(void) {
    ConvertChildOfStorage(false, false);
}

void NonFragmentingChildOf_defer_convert_storage_keeps_membership(void) {
    ConvertChildOfStorage(true, false);
}

void NonFragmentingChildOf_convert_storage_reparents(void) {
    ConvertChildOfStorage(false, true);
}

void NonFragmentingChildOf_defer_convert_storage_reparents(void) {
    ConvertChildOfStorage(true, true);
}

void NonFragmentingChildOf_convert_storage_childof_observer(void) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    int32_t add_count = 0, remove_count = 0, wildcard_count = 0;
    ecs_observer(world, {
        .query.terms = {{ecs_childof(parent)}},
        .events = {EcsOnAdd},
        .callback = CountChildOfOnRemove,
        .ctx = &add_count
    });
    ecs_observer(world, {
        .query.terms = {{ecs_childof(parent)}},
        .events = {EcsOnRemove},
        .callback = CountChildOfOnRemove,
        .ctx = &remove_count
    });
    ecs_observer(world, {
        .query.terms = {{EcsWildcard}},
        .events = {EcsWildcard},
        .callback = CountChildOfOnRemove,
        .ctx = &wildcard_count
    });
    ecs_set(world, child, EcsParent, {parent});
    test_int(add_count, 1);
    test_int(remove_count, 1);
    test_int(world->non_fragmenting_child_count, 1);
    ecs_fini(world);
}

static void RecordChildOfOnRemove(ecs_iter_t *it) {
    ecs_entity_t *records = it->ctx;
    ecs_entity_t parent = ecs_pair_second(it->world, ecs_field_id(it, 0));
    int32_t i;
    for (i = 0; i < it->count; i ++) {
        int32_t index = (int32_t)records[0] * 2 + 1;
        records[index] = it->entities[i];
        records[index + 1] = parent;
        records[0] ++;
    }
}

void NonFragmentingChildOf_delete_target_of_children_w_different_parents_childof_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Within);
    ecs_add_pair(world, Within, EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t records[5] = {0};
    ecs_entity_t observer = ecs_observer(world, {
        .query.terms = {{ .id = ecs_pair(EcsChildOf, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = RecordChildOfOnRemove,
        .ctx = records
    });

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t box = ecs_new(world);

    ecs_entity_t a = ecs_new_w_pair(world, Within, box);
    ecs_set(world, a, EcsParent, { p1 });
    ecs_entity_t b = ecs_new_w_pair(world, Within, box);
    ecs_set(world, b, EcsParent, { p2 });

    ecs_delete(world, box);

    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, p1));
    test_assert(ecs_is_alive(world, p2));

    test_uint(records[0], 2);
    test_uint(records[1], a);
    test_uint(records[2], p1);
    test_uint(records[3], b);
    test_uint(records[4], p2);

    ecs_delete(world, observer);

    ecs_fini(world);
}

static ecs_entity_t reentrant_siblings[2];
static ecs_entity_t reentrant_new_parent;
static bool reentrant_invoked;

static void ReentrantSiblingObserver(ecs_iter_t *it) {
    int32_t i;
    for (i = 0; i < it->count; i ++) {
        if (reentrant_invoked) {
            return;
        }

        reentrant_invoked = true;

        ecs_entity_t e = it->entities[i];
        ecs_entity_t other = e == reentrant_siblings[0]
            ? reentrant_siblings[1] : reentrant_siblings[0];
        test_assert(ecs_is_alive(it->world, other));

        if (reentrant_new_parent) {
            ecs_set(it->world, other, EcsParent, {reentrant_new_parent});
        } else {
            ecs_delete(it->stage, other);
        }
    }
}

void NonFragmentingChildOf_delete_parent_w_observer_deleting_sibling(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = ReentrantSiblingObserver
    });

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t b = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, a, Foo);
    ecs_add(world, b, Foo);

    reentrant_siblings[0] = a;
    reentrant_siblings[1] = b;
    reentrant_new_parent = 0;
    reentrant_invoked = false;

    ecs_delete(world, p);

    test_assert(reentrant_invoked);
    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_w_observer_reparenting_sibling(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = ReentrantSiblingObserver
    });

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t q = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t b = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, a, Foo);
    ecs_add(world, b, Foo);

    reentrant_siblings[0] = a;
    reentrant_siblings[1] = b;
    reentrant_new_parent = q;
    reentrant_invoked = false;

    ecs_delete(world, p);

    test_assert(reentrant_invoked);
    test_assert(!ecs_is_alive(world, p));
    test_assert(ecs_is_alive(world, a) != ecs_is_alive(world, b));

    ecs_entity_t survivor = ecs_is_alive(world, a) ? a : b;
    test_uint(ecs_get_parent(world, survivor), q);
    test_int(world->non_fragmenting_child_count, 1);

    ecs_entities_t children = ecs_get_ordered_children(world, q);
    test_int(children.count, 1);
    test_uint(children.ids[0], survivor);

    ecs_delete(world, q);
    test_assert(!ecs_is_alive(world, survivor));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_used_as_target_w_observer_deleting_sibling(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = ReentrantSiblingObserver
    });

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t b = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, a, Foo);
    ecs_add(world, b, Foo);
    ecs_entity_t e = ecs_new_w_pair(world, Rel, p);

    reentrant_siblings[0] = a;
    reentrant_siblings[1] = b;
    reentrant_new_parent = 0;
    reentrant_invoked = false;

    ecs_delete(world, p);

    test_assert(reentrant_invoked);
    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, a));
    test_assert(!ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, e));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_used_as_target_w_observer_reparenting_sibling(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = ReentrantSiblingObserver
    });

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t q = ecs_new(world);
    ecs_entity_t a = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t b = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, a, Foo);
    ecs_add(world, b, Foo);
    ecs_entity_t e = ecs_new_w_pair(world, Rel, p);

    reentrant_siblings[0] = a;
    reentrant_siblings[1] = b;
    reentrant_new_parent = q;
    reentrant_invoked = false;

    ecs_delete(world, p);

    test_assert(reentrant_invoked);
    test_assert(!ecs_is_alive(world, p));
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, a) != ecs_is_alive(world, b));

    ecs_entity_t survivor = ecs_is_alive(world, a) ? a : b;
    test_uint(ecs_get_parent(world, survivor), q);
    test_int(world->non_fragmenting_child_count, 1);

    ecs_entities_t children = ecs_get_ordered_children(world, q);
    test_int(children.count, 1);
    test_uint(children.ids[0], survivor);

    ecs_delete(world, q);
    test_assert(!ecs_is_alive(world, survivor));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_mixed_hierarchy_w_on_remove_up_observer(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t ancestor = ecs_new(world);
    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_pair(EcsChildOf, EcsWildcard) },
            { .id = ancestor, .src.id = EcsUp }
        },
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    ecs_entity_t root = ecs_new_w_id(world, ancestor);
    ecs_entity_t parent = ecs_new_w_parent(world, root, NULL);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_root_w_parent_table_cleared_before_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t p_1 = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_entity_t p_2 = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_add_pair(world, p_2, Rel, p_1);
    ecs_add(world, p_1, Foo);

    ecs_entity_t child = ecs_new_w_parent(world, p_2, NULL);
    ecs_entity_t e = ecs_new_w_pair(world, Rel, p_2);

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, p_2));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_root_w_ordered_parent_table_cleared_before_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t p_1 = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_entity_t p_2 = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_add_id(world, p_2, EcsOrderedChildren);
    ecs_add_pair(world, p_2, Rel, p_1);
    ecs_add(world, p_1, Foo);

    ecs_entity_t child = ecs_new_w_parent(world, p_2, NULL);
    ecs_entity_t e = ecs_new_w_pair(world, Rel, p_2);

    ecs_delete(world, root);

    test_assert(!ecs_is_alive(world, root));
    test_assert(!ecs_is_alive(world, p_1));
    test_assert(!ecs_is_alive(world, p_2));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));
    test_int(world->non_fragmenting_child_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});
    ecs_add(world, p_c, Foo);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(!ecs_has_pair(world, i, EcsOnInstantiateChildren, EcsWildcard));

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    ecs_entity_t i_c = entities.ids[0];
    test_assert(i_c != p_c);
    test_assert(!ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(!ecs_has_id(world, i_c, EcsPrefab));
    test_assert(ecs_has(world, i_c, Foo));
    test_assert(ecs_get_parent(world, i_c) == i);
    {
        const EcsParent *i_cp = ecs_get(world, i_c, EcsParent);
        test_assert(i_cp != NULL);
        test_uint(i_cp->value, i);
    }
    {
        test_assert(ecs_owns(world, i_c, Position));
        const Position *p = ecs_get(world, i_c, Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    }

    test_assert(ecs_get_target(world, i, p_c, 0) == i_c);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_w_inherited_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    ecs_entity_t i_c = entities.ids[0];
    test_assert(!ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_owns(world, i_c, Position));
    const Position *ptr = ecs_get(world, i_c, Position);
    test_assert(ptr != NULL);
    test_assert(ptr != ecs_get(world, p_c, Position));
    test_int(ptr->x, 11);
    test_int(ptr->y, 21);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_w_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    ecs_entity_t i_c = entities.ids[0];
    test_assert(!ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_owns(world, i_c, Position));
    const Position *ptr = ecs_get(world, i_c, Position);
    test_assert(ptr != NULL);
    test_assert(ptr != ecs_get(world, p_c, Position));
    test_int(ptr->x, 11);
    test_int(ptr->y, 21);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_w_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t b = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, b, Velocity, {1, 2});

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_add_pair(world, p_c, EcsIsA, b);
    ecs_set(world, p_c, Position, {11, 21});
    ecs_set(world, p_c, Velocity, {3, 4});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    ecs_entity_t i_c = entities.ids[0];
    test_assert(!ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_has_pair(world, i_c, EcsIsA, b));
    {
        const Position *ptr = ecs_get(world, i_c, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 11);
        test_int(ptr->y, 21);
    }
    {
        const Velocity *ptr = ecs_get(world, i_c, Velocity);
        test_assert(ptr != NULL);
        test_int(ptr->x, 3);
        test_int(ptr->y, 4);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_w_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = probe_iter,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});
    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], entities.ids[0]);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_nested(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_add_pair(world, p_c, EcsOnInstantiateChildren, EcsCopy);
    ecs_set(world, p_c, Position, {11, 21});
    ecs_entity_t p_gc = ecs_insert(world, ecs_value(EcsParent, { p_c }));
    ecs_set(world, p_gc, Position, {12, 22});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    ecs_entity_t i_c = entities.ids[0];
    test_assert(!ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(!ecs_has_pair(world, i_c, EcsOnInstantiateChildren, EcsWildcard));
    {
        const Position *ptr = ecs_get(world, i_c, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 11);
        test_int(ptr->y, 21);
    }

    entities = ecs_get_ordered_children(world, i_c);
    test_int(entities.count, 1);
    ecs_entity_t i_gc = entities.ids[0];
    test_assert(!ecs_has_pair(world, i_gc, EcsIsA, p_gc));
    test_assert(ecs_get_parent(world, i_gc) == i_c);
    {
        const Position *ptr = ecs_get(world, i_gc, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 12);
        test_int(ptr->y, 22);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_nested_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_entity_t p_gc = ecs_insert(world, ecs_value(EcsParent, { p_c }));
    ecs_set(world, p_gc, Position, {12, 22});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);
    ecs_entity_t i_c = entities.ids[0];
    test_assert(!ecs_has_pair(world, i_c, EcsIsA, p_c));

    entities = ecs_get_ordered_children(world, i_c);
    test_int(entities.count, 1);
    ecs_entity_t i_gc = entities.ids[0];
    test_assert(ecs_has_pair(world, i_gc, EcsIsA, p_gc));
    {
        const Position *ptr = ecs_get(world, i_gc, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 12);
        test_int(ptr->y, 22);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_copy_prefab_variant(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base, EcsOnInstantiateChildren, EcsCopy);
    ecs_entity_t base_child = ecs_new_w_parent(world, base, "child");
    ecs_set(world, base_child, Position, {10, 20});

    ecs_entity_t variant = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, variant, EcsIsA, base);
    test_assert(!ecs_has_pair(world, variant, EcsOnInstantiateChildren, EcsWildcard));

    ecs_entity_t variant_child = ecs_lookup_child(world, variant, "child");
    test_assert(variant_child != 0);
    test_assert(variant_child != base_child);
    test_assert(ecs_has_id(world, variant_child, EcsPrefab));
    test_assert(!ecs_has_pair(world, variant_child, EcsIsA, base_child));
    {
        const Position *ptr = ecs_get(world, variant_child, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsInherit);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_get_parent(world, i_c) == i);
    {
        const Position *ptr = ecs_get(world, i_c, Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 11);
        test_int(ptr->y, 21);
    }

    test_assert(ecs_get_target(world, i, p_c, 0) == i_c);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
    ecs_add_pair(world, p, EcsOnInstantiateChildren, EcsDontInherit);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(!ecs_has_pair(world, i, EcsOnInstantiateChildren, EcsWildcard));

    ecs_iter_t it = ecs_children(world, i);
    test_bool(false, ecs_children_next(&it));

    const Position *ptr = ecs_get(world, i, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_children_dont_inherit_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_add_pair(world, p_c, EcsOnInstantiateChildren, EcsDontInherit);
    ecs_insert(world, ecs_value(EcsParent, { p_c }));
    ecs_entity_t p_c2 = ecs_insert(world, ecs_value(EcsParent, { p }));

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 2);
    ecs_entity_t i_c = entities.ids[0];
    ecs_entity_t i_c2 = entities.ids[1];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_has_pair(world, i_c2, EcsIsA, p_c2));

    ecs_iter_t it = ecs_children(world, i_c);
    test_bool(false, ecs_children_next(&it));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_after_remove_all_wildcard_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t a = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_remove_all(world, ecs_pair(EcsWildcard, p));
    test_assert(!ecs_has_pair(world, a, EcsChildOf, p));

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, EcsParent, {p});
    ecs_delete(world, p);
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

static void NonFragmentingChildOf_add_isa_to_parent(ecs_iter_t *it) {
    ecs_entity_t *ents = it->ctx;
    ecs_add_pair(it->world, ents[0], EcsIsA, ents[1]);
}

void NonFragmentingChildOf_on_remove_add_isa_to_deleted_parent(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t ents[2];
    ents[1] = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, ents[1], "child");
    ecs_set(world, child, Position, {1, 2});
    ents[0] = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = NonFragmentingChildOf_add_isa_to_parent,
        .ctx = ents
    });

    test_expect_abort_code(ECS_INVALID_OPERATION);
    ecs_delete(world, ents[1]);
}

static void NonFragmentingChildOf_add_isa_to_parent_stage(ecs_iter_t *it) {
    ecs_entity_t *ents = it->ctx;
    ecs_add_pair(it->stage, ents[0], EcsIsA, ents[1]);
}

void NonFragmentingChildOf_on_remove_add_isa_to_deleted_parent_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t ents[2];
    ents[1] = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, ents[1], "child");
    ecs_set(world, child, Position, {1, 2});
    ents[0] = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = NonFragmentingChildOf_add_isa_to_parent_stage,
        .ctx = ents
    });

    ecs_delete(world, ents[1]);

    test_assert(!ecs_is_alive(world, ents[1]));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, ents[0]));
    test_assert(!ecs_has_pair(world, ents[0], EcsIsA, ents[1]));

    ecs_fini(world);
}

static int velocity_on_set_invoked = 0;

static void Velocity_on_set(ecs_iter_t *it) {
    velocity_on_set_invoked += it->count;
}

void NonFragmentingChildOf_instantiate_w_inherit_on_set_hook(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_set_hooks(world, Velocity, {
        .on_set = Velocity_on_set
    });

    velocity_on_set_invoked = 0;

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
        ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
        ecs_set(world, p_c, Position, {11, 21});
        ecs_set(world, p_c, Velocity, {1, 2});

    test_int(velocity_on_set_invoked, 1);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_get_parent(world, i_c) == i);
    test_assert(ecs_has(world, i_c, Velocity));
    test_assert(!ecs_owns(world, i_c, Velocity));
    test_int(velocity_on_set_invoked, 1);
    {
        const Position *p = ecs_get(world, i_c, Position);
        test_assert(p != NULL);
        test_int(p->x, 11);
        test_int(p->y, 21);
    } {
        const Velocity *v = ecs_get(world, i_c, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_w_override_on_set_hook(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Velocity, {
        .on_set = Velocity_on_set
    });

    velocity_on_set_invoked = 0;

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Velocity, {1, 2});

    test_int(velocity_on_set_invoked, 1);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i);
    test_int(entities.count, 1);

    test_assert(ecs_owns(world, entities.ids[0], Velocity));
    test_int(velocity_on_set_invoked, 2);

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_get_target_after_delete_instance_children(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_get_api();
    os_api.abort_ = prefab_get_target_abort;
    ecs_os_set_api(&os_api);
    ecs_log_set_level(-5);

    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entity_t ic2 = ecs_get_target(world, i, c2, 0);
    ecs_entity_t ic3 = ecs_get_target(world, i, c3, 0);
    ecs_delete(world, ic2);
    ecs_delete(world, ic3);
    test_assert(ecs_get_target(world, i, c1, 0) != 0);

    test_expect_abort();
    ecs_get_target(world, i, c3, 0);
}

void NonFragmentingChildOf_id_creates_cycle_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t gc = ecs_insert(world, ecs_value(EcsParent, {c}));

    test_bool(true, flecs_id_creates_cycle(world, p, ecs_childof(p)));
    test_bool(true, flecs_id_creates_cycle(world, p, ecs_childof(gc)));
    test_bool(false, flecs_id_creates_cycle(world, gc, ecs_childof(p)));

    ecs_fini(world);
}

void NonFragmentingChildOf_defer_add_childof_then_set_parent_to_prev_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, b);
    ecs_set_name(world, c, "child");

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add_pair(stage, c, EcsChildOf, a);
    ecs_set(stage, c, EcsParent, {b});
    ecs_merge(stage);

    test_assert(ecs_has(world, c, EcsParent));
    test_uint(ecs_get_parent(world, c), b);
    test_uint(ecs_lookup_child(world, b, "child"), c);
    test_uint(ecs_lookup_child(world, 0, "child"), 0);

    ecs_iter_t it = ecs_children(world, b);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_bool(false, ecs_children_next(&it));

    ecs_delete(world, b);
    test_assert(!ecs_is_alive(world, c));

    ecs_fini(world);
}

void NonFragmentingChildOf_cached_childof_term_match_new_parent_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t p = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(p) }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, c, Bar);
    ecs_add(world, c, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], c);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_cached_childof_term_delete_parent_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t TagA = ecs_new(world);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    ecs_add_id(world, c, TagA);
    ecs_add(world, c, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(p) }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_delete(world, c);
    ecs_delete(world, TagA);
    ecs_new_w(world, Bar);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

static int32_t prefab_child_on_set_count = 0;

static void PrefabChildOnSet(ecs_iter_t *it) {
    prefab_child_on_set_count += it->count;
}

void NonFragmentingChildOf_instantiate_tree_after_add_to_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Velocity, { .on_set = PrefabChildOnSet });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});

    ecs_entity_t i1 = ecs_new_w_pair(world, EcsIsA, p);
    test_int(ecs_get_ordered_children(world, i1).count, 1);

    ecs_set(world, p_c, Velocity, {1, 2});
    prefab_child_on_set_count = 0;

    ecs_entity_t i2 = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i2);
    test_int(entities.count, 1);
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_has_pair(world, i_c, EcsIsA, p_c));
    test_assert(ecs_owns(world, i_c, Position));
    test_assert(ecs_owns(world, i_c, Velocity));
    const Velocity *v = ecs_get(world, i_c, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
    test_assert(prefab_child_on_set_count != 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_after_remove_from_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Velocity, { .on_set = PrefabChildOnSet });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set(world, p_c, Position, {11, 21});
    ecs_set(world, p_c, Velocity, {1, 2});

    ecs_entity_t i1 = ecs_new_w_pair(world, EcsIsA, p);
    test_int(ecs_get_ordered_children(world, i1).count, 1);

    ecs_remove(world, p_c, Velocity);
    prefab_child_on_set_count = 0;

    ecs_entity_t i2 = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t entities = ecs_get_ordered_children(world, i2);
    test_int(entities.count, 1);
    ecs_entity_t i_c = entities.ids[0];
    test_assert(ecs_owns(world, i_c, Position));
    test_assert(!ecs_has(world, i_c, Velocity));
    test_int(prefab_child_on_set_count, 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_after_add_to_nested_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Velocity, { .on_set = PrefabChildOnSet });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_entity_t p_gc = ecs_insert(world, ecs_value(EcsParent, { p_c }));
    ecs_set(world, p_gc, Position, {11, 21});

    ecs_entity_t i1 = ecs_new_w_pair(world, EcsIsA, p);
    test_int(ecs_get_ordered_children(world, i1).count, 1);

    ecs_set(world, p_gc, Velocity, {1, 2});
    prefab_child_on_set_count = 0;

    ecs_entity_t i2 = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t children = ecs_get_ordered_children(world, i2);
    test_int(children.count, 1);
    ecs_entities_t grandchildren = ecs_get_ordered_children(world, children.ids[0]);
    test_int(grandchildren.count, 1);
    ecs_entity_t i_gc = grandchildren.ids[0];
    test_assert(ecs_has_pair(world, i_gc, EcsIsA, p_gc));
    test_assert(ecs_owns(world, i_gc, Velocity));
    test_assert(prefab_child_on_set_count != 0);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_tree_w_recycled_component_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t comp = ecs_new(world);
    while (ECS_GENERATION(comp) != (uint32_t)EcsParentDepth) {
        ecs_delete(world, comp);
        comp = ecs_new(world);
    }

    comp = ecs_component_init(world, &(ecs_component_desc_t){
        .entity = comp,
        .type.size = ECS_SIZEOF(Position),
        .type.alignment = ECS_ALIGNOF(Position)
    });
    test_assert(comp != 0);
    test_uint(ECS_GENERATION(comp), EcsParentDepth);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_insert(world, ecs_value(EcsParent, { p }));
    ecs_set_id(world, p_c, comp, sizeof(Position), &(Position){11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entities_t children = ecs_get_ordered_children(world, i);
    test_int(children.count, 1);
    ecs_entity_t i_c = children.ids[0];
    test_assert(ecs_owns_id(world, i_c, comp));
    const Position *v = ecs_get_id(world, i_c, comp);
    test_assert(v != NULL);
    test_int(v->x, 11);
    test_int(v->y, 21);

    ecs_fini(world);
}

void NonFragmentingChildOf_instantiate_childof_tree_w_recycled_dont_inherit_id(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t comp = ecs_new(world);
    while (ECS_GENERATION(comp) != (uint32_t)EcsChildOf) {
        ecs_delete(world, comp);
        comp = ecs_new(world);
    }

    comp = ecs_component_init(world, &(ecs_component_desc_t){
        .entity = comp,
        .type.size = ECS_SIZEOF(Position),
        .type.alignment = ECS_ALIGNOF(Position)
    });
    test_assert(comp != 0);
    ecs_add_pair(world, comp, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t p_c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set_id(world, p_c, comp, sizeof(Position), &(Position){11, 21});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(it.count, 1);
    ecs_entity_t i_c = it.entities[0];
    test_bool(false, ecs_children_next(&it));
    test_assert(!ecs_owns_id(world, i_c, comp));
    test_assert(!ecs_has_id(world, i_c, comp));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_w_childof_grandchild_cleanup_order(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t g = ecs_new_w_pair(world, EcsChildOf, c);

    ecs_add(world, c, Foo);
    ecs_add(world, g, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = {EcsOnRemove},
        .callback = CheckDeleteOrder
    });

    ecs_delete(world, p);

    test_int(delete_count, 2);
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, g));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_parent_w_mixed_children_w_childof_grandchild_cleanup_order(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t pc = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t g = ecs_new_w_pair(world, EcsChildOf, c);

    ecs_add(world, c, Foo);
    ecs_add(world, g, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = {EcsOnRemove},
        .callback = CheckDeleteOrder
    });

    ecs_delete(world, p);

    test_int(delete_count, 2);
    test_assert(!ecs_is_alive(world, c));
    test_assert(!ecs_is_alive(world, pc));
    test_assert(!ecs_is_alive(world, g));

    ecs_fini(world);
}

void NonFragmentingChildOf_validate_children_of_instantiated_prefab(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_insert(world, ecs_value(EcsParent, {prefab}));
    ecs_new_w_pair(world, EcsIsA, prefab);

    char *err = flecs_validate_children(world, prefab, 0);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void NonFragmentingChildOf_validate_children_of_instantiated_prefab_child(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {prefab}));
    ecs_new_w_pair(world, EcsIsA, prefab);

    char *err = flecs_validate_children(world, child, 0);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_fini(world);
}

void NonFragmentingChildOf_validate_children_of_prefab_w_owner(void) {
    ecs_world_t* world = ecs_mini();

    ecs_entity_t owner = ecs_new(world);
    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);

    char *err = flecs_validate_children(world, prefab, owner);
    test_assert(err != NULL);
    ecs_os_free(err);

    ecs_add_id(world, prefab, owner);
    test_assert(flecs_validate_children(world, prefab, owner) == NULL);

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_get_target_after_delete_prefab_child_before_instantiate(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);
    ecs_delete(world, c1);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);

    ecs_entities_t children = ecs_get_ordered_children(world, i);
    test_int(children.count, 2);
    test_assert(ecs_has_pair(world, children.ids[0], EcsIsA, c2));
    test_assert(ecs_has_pair(world, children.ids[1], EcsIsA, c3));

    test_uint(children.ids[0], ecs_get_target(world, i, c2, 0));
    test_uint(children.ids[1], ecs_get_target(world, i, c3, 0));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_tree_w_on_delete_target_pairs_to_child(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t grandchild = ecs_insert(world, ecs_value(EcsParent, {child}));
    ecs_add_pair(world, parent, Rel, child);
    ecs_add_pair(world, child, Rel, grandchild);

    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(!ecs_is_alive(world, grandchild));

    ecs_fini(world);
}

void NonFragmentingChildOf_delete_with_pair_to_child_of_matched_entity(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_add_pair(world, rel, EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, e1, NULL);
    ecs_add_pair(world, e1, rel, child);
    ecs_add_pair(world, e2, rel, child);

    ecs_delete_with(world, ecs_pair(rel, EcsWildcard));
    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

static void NewChildOnRemove(ecs_iter_t *it) {
    ecs_new_w_parent(it->stage, it->entities[0], NULL);
}

void NonFragmentingChildOf_delete_after_new_w_parent_in_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = NewChildOnRemove
    });

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_remove(world, parent, Foo);
    test_assert(ecs_is_alive(world, parent));
    test_assert(!ecs_has(world, parent, Foo));

    ecs_iter_t it = ecs_children(world, parent);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);
    ecs_entity_t child = it.entities[0];
    test_bool(false, ecs_children_next(&it));

    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void NonFragmentingChildOf_bulk_init_w_parent_value(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    const ecs_entity_t *ids = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = { ecs_id(EcsParent), Foo },
        .data = (void*[]){
            (EcsParent[]){{ p }, { p }, { p }},
            NULL
        }
    });
    test_assert(ids != NULL);

    ecs_entity_t children[3];
    for (int32_t i = 0; i < 3; i ++) {
        children[i] = ids[i];
        test_uint(p, ecs_get_parent(world, children[i]));
    }

    ecs_iter_t it = ecs_children(world, p);
    test_bool(true, ecs_children_next(&it));
    test_int(3, it.count);
    test_uint(children[0], it.entities[0]);
    test_uint(children[1], it.entities[1]);
    test_uint(children[2], it.entities[2]);
    test_bool(false, ecs_children_next(&it));

    ecs_delete(world, p);
    test_bool(false, ecs_is_alive(world, children[0]));
    test_bool(false, ecs_is_alive(world, children[1]));
    test_bool(false, ecs_is_alive(world, children[2]));

    ecs_fini(world);
}

void NonFragmentingChildOf_clone_child_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);

    ecs_entity_t clone = ecs_clone(world, 0, child, true);
    test_assert(clone != 0);
    test_uint(parent, ecs_get_parent(world, clone));

    ecs_iter_t it = ecs_children(world, parent);
    test_bool(true, ecs_children_next(&it));
    test_int(2, it.count);
    test_uint(child, it.entities[0]);
    test_uint(clone, it.entities[1]);
    test_bool(false, ecs_children_next(&it));

    ecs_delete(world, parent);
    test_bool(false, ecs_is_alive(world, child));
    test_bool(false, ecs_is_alive(world, clone));

    ecs_fini(world);
}

void NonFragmentingChildOf_clone_prefab_w_child_after_instantiate(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab, Position, {10, 20});
    ecs_new_w_parent(world, prefab, NULL);

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(instance != 0);

    ecs_entity_t clone = ecs_clone(world, 0, prefab, true);
    test_assert(clone != 0);
    test_assert(ecs_has_id(world, clone, EcsPrefab));

    const Position *p = ecs_get(world, clone, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_iter_t it = ecs_children(world, clone);
    test_bool(false, ecs_children_next(&it));

    ecs_fini(world);
}

void NonFragmentingChildOf_prefab_get_target_w_childof_child_before_parent_child(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, prefab);
    ecs_entity_t child_b = ecs_new_w_parent(world, prefab, NULL);
    ecs_entity_t child_c = ecs_new_w_parent(world, prefab, NULL);
    test_uint(ecs_get_parent(world, child_a), prefab);

    ecs_entity_t instance = ecs_new_w_pair(world, EcsIsA, prefab);

    ecs_entity_t i_b = ecs_get_target(world, instance, child_b, 0);
    test_assert(i_b != 0);
    test_assert(ecs_has_pair(world, i_b, EcsIsA, child_b));
    test_uint(ecs_get_parent(world, i_b), instance);

    ecs_entity_t i_c = ecs_get_target(world, instance, child_c, 0);
    test_assert(i_c != 0);
    test_assert(ecs_has_pair(world, i_c, EcsIsA, child_c));
    test_uint(ecs_get_parent(world, i_c), instance);

    ecs_fini(world);
}

static int on_remove_parent_invoked = 0;
static ecs_entity_t on_remove_parent = 0;

static void OnRemoveGetParent(ecs_iter_t *it) {
    test_int(1, it->count);
    on_remove_parent_invoked ++;
    test_bool(true, ecs_is_alive(it->world, on_remove_parent));
    test_uint(on_remove_parent, ecs_get_parent(it->world, it->entities[0]));
}

void NonFragmentingChildOf_fini_child_of_entity_w_parent_component_wo_value(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .on_remove = OnRemoveGetParent
    });

    ecs_entity_t parent = ecs_new_w(world, EcsParent);
    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);
    ecs_set(world, child, Position, {10, 20});
    on_remove_parent = parent;

    ecs_fini(world);

    test_int(1, on_remove_parent_invoked);
}
