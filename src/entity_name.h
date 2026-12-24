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

ecs_entity_t flecs_add_path(
    ecs_world_t *world,
    bool defer_suspend,
    ecs_entity_t parent,
    ecs_entity_t entity,
    const char *name);

/* Hook (on_set/on_remove) for updating lookup index for entity names. */
void ecs_on_set(EcsIdentifier)(
    ecs_iter_t *it);

#endif
