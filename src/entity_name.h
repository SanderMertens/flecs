/**
 * @file entity_name.h
 * @brief Utilities for looking up entities by name.
 */

#ifndef FLECS_ENTITY_NAME_H
#define FLECS_ENTITY_NAME_H

#include "private_api.h"

/* Called during bootstrap to register entity name observers with world. */
/* Update lookup index for entity names. */
void flecs_reparent_name_index(
    ecs_world_t *world,
    ecs_table_t *dst,
    ecs_table_t *src, 
    int32_t offset,
    int32_t count);

void flecs_unparent_name_index(
    ecs_world_t *world,
    ecs_table_t *src,
    ecs_table_t *dst,
    int32_t offset,
    int32_t count);

/* Add parent and name to an entity. An entity without a name moves to the
 * table with both in one batch, so observers see the entity with its name. */
void flecs_add_path_now(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t parent,
    const char *name);

/* Hook (on_set/on_remove) for updating lookup index for entity names. */
void ecs_on_set(EcsIdentifier)(
    ecs_iter_t *it);

#endif
