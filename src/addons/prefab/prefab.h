/**
 * @file instantiate.h
 * @brief Functions for instantiating prefabs (IsA relationship).
 */

#ifndef FLECS_INSTANTIATE_H
#define FLECS_INSTANTIATE_H

typedef struct ecs_instantiate_ctx_t {
    ecs_entity_t root_prefab;
    ecs_entity_t root_instance;
} ecs_instantiate_ctx_t;

void flecs_instantiate(
    ecs_world_t *world,
    ecs_entity_t base,
    ecs_entity_t instance,
    const ecs_instantiate_ctx_t *ctx,
    int32_t depth);

ecs_entity_t flecs_get_prefab_instance_child(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t prefab_child);

#ifdef FLECS_DEBUG
void flecs_tree_spawner_assert_not_instantiated(
    ecs_world_t *world,
    ecs_entity_t parent);
#else
#define flecs_tree_spawner_assert_not_instantiated(world, parent)
#endif

/* Called during bootstrap to register spawner entities with the world. */
void flecs_bootstrap_prefab(
    ecs_world_t *world);

/* Called during world fini to delete all spawners in the world. */
void flecs_fini_prefab(
    ecs_world_t *world);

#ifdef FLECS_PREFAB

ecs_entity_t flecs_get_on_instantiate_children(
    const ecs_world_t *world,
    const ecs_table_t *table);

void flecs_instantiate_dont_fragment(
    ecs_world_t *world,
    ecs_entity_t base,
    ecs_entity_t instance);

void flecs_instantiate_sparse(
    ecs_world_t *world,
    const ecs_table_range_t *base_child_range,
    const ecs_entity_t *base_children,
    ecs_table_t *instance_table,
    const ecs_entity_t *instance_children,
    int32_t row_offset,
    bool emit_non_sparse);

ecs_entity_t flecs_instantiate_alloc_child_id(
    ecs_world_t *world,
    ecs_entity_t prefab_child,
    ecs_entity_t root_prefab,
    ecs_entity_t root_instance);

EcsTreeSpawner* flecs_prefab_spawner_build(
    ecs_world_t *world,
    ecs_entity_t base);

void flecs_spawner_instantiate(
    ecs_world_t *world,
    EcsTreeSpawner *spawner,
    ecs_entity_t base,
    ecs_entity_t instance,
    const ecs_instantiate_ctx_t *ctx);

void flecs_tree_spawner_fini(
    ecs_world_t *world,
    ecs_entity_t parent);

/* Drop the tree spawners of the ancestors of prefab entities whose type
 * changed, so the next instantiation builds them from the new types. */
void flecs_tree_spawner_invalidate(
    ecs_world_t *world,
    const ecs_table_t *table,
    const ecs_entity_t *entities,
    int32_t count);

bool flecs_tree_spawner_is_empty(
    const EcsTreeSpawner *ts);

void EcsTreeSpawner_free(
    EcsTreeSpawner *ptr);

#else
#define flecs_tree_spawner_fini(world, parent)
#define flecs_tree_spawner_invalidate(world, table, entities, count)
#endif


#endif
