/**
 * @file component_actions.h
 * @brief Logic executed after adding/removing a component.
 */

#ifndef FLECS_COMPONENT_ACTIONS_H
#define FLECS_COMPONENT_ACTIONS_H

#include "private_api.h"

/* Invoke component hook. */
void flecs_invoke_hook(
    ecs_world_t *world,
    ecs_table_t *table,
    ecs_table_t *other_table,
    const ecs_component_record_t *cr,
    int16_t column,
    int32_t count,
    int32_t row,
    const ecs_entity_t *entities,
    ecs_id_t id,
    const ecs_type_info_t *ti,
    ecs_entity_t event,
    ecs_iter_action_t hook,
    void *ptr);

/* Invoke replace hook. */
void flecs_invoke_replace_hook(
    ecs_world_t *world,
    ecs_table_t *table,
    ecs_entity_t entity,
    ecs_id_t id,
    const void *old_ptr,
    const void *new_ptr,
    const ecs_type_info_t *ti);

/* Add action for sparse components. */
bool flecs_sparse_on_add(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    int32_t count,
    const ecs_type_t *added,
    ecs_id_t emplace_id);

/* Add action for single sparse component. */
bool flecs_sparse_on_add_cr(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    ecs_component_record_t *cr,
    bool construct,
    void **ptr_out);

void flecs_dont_fragment_emit(
    ecs_world_t *world,
    ecs_entity_t event,
    ecs_component_record_t *cr,
    ecs_table_t *table,
    ecs_table_t *other_table,
    int32_t row);

/* Run actions for creating new entity in table. */
void flecs_actions_new(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    int32_t count,
    const ecs_table_diff_t *diff,
    ecs_flags32_t flags,
    bool sparse,
    ecs_id_t emplace_id);

/* Run actions for deleting an entity and its children. */
void flecs_actions_delete_tree(
    ecs_world_t *world,
    ecs_table_t *table,
    const ecs_record_t *record,
    const ecs_table_diff_t *diff);

/* Run actions for added components in table move. */
void flecs_actions_move_add(
    ecs_world_t *world,
    ecs_table_t *table,
    ecs_table_t *other_table,
    int32_t row,
    int32_t count,
    const ecs_table_diff_t *diff,
    ecs_flags32_t flags,
    bool sparse,
    ecs_id_t emplace_id);

/* Run actions for removed components in table move. */
void flecs_actions_move_remove(
    ecs_world_t *world,
    ecs_table_t *table,
    ecs_table_t *other_table,
    int32_t row,
    int32_t count,
    const ecs_table_diff_t *diff,
    ecs_flags32_t evt_flags);

/* Run on_set actions. */
void flecs_notify_on_set(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    ecs_id_t id,
    bool invoke_hook,
    void *ptr);

/* Same as flecs_notify_on_set, but with a known component record. */
void flecs_notify_on_set_w_cr(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    ecs_id_t id,
    ecs_component_record_t *cr,
    bool invoke_hook,
    void *ptr);

/* Same as flecs_notify_on_set but for multiple component ids. */
void flecs_notify_on_set_ids(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    int32_t count,
    ecs_type_t *ids);

#endif
