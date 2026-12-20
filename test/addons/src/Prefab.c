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
