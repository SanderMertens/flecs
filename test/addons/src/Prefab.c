#include <addons.h>

void Prefab_set_parent_prefab_w_parent_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t root = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { root });

    ecs_set(world, root, EcsParent, { prefab });

    test_assert(ecs_has_id(world, root, EcsPrefab));
    test_assert(ecs_has_id(world, child, EcsPrefab));
    test_assert(ecs_get_parent(world, root) == prefab);
    test_assert(ecs_get_parent(world, child) == root);

    ecs_fini(world);
}

void Prefab_instantiate_max_depth_tree(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab), cur = p;
    for (int i = 0; i < FLECS_DAG_DEPTH_MAX; i ++) {
        cur = ecs_new_w_pair(world, EcsChildOf, cur);
        ecs_add_id(world, cur, EcsPrefab);
    }

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(inst != 0);

    cur = inst;
    for (int i = 0; i < FLECS_DAG_DEPTH_MAX; i ++) {
        ecs_iter_t it = ecs_children(world, cur);
        test_bool(ecs_children_next(&it), true);
        test_int(it.count, 1);
        cur = it.entities[0];
        ecs_iter_fini(&it);
    }

    test_int(ecs_get_depth(world, cur, EcsChildOf), FLECS_DAG_DEPTH_MAX);

    ecs_fini(world);
}
