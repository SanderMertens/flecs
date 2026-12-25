/**
 * @file entity.h
 * @brief Internal functions for dealing with entities.
 */

#ifndef FLECS_ENTITY_H
#define FLECS_ENTITY_H

#define ecs_get_low_id(table, r, id)\
    ecs_assert(table->component_map != NULL, ECS_INTERNAL_ERROR, NULL);\
    int16_t column_index = table->component_map[id];\
    if (column_index > 0) {\
        ecs_column_t *column = &table->data.columns[column_index - 1];\
        return ECS_ELEM(column->data, column->ti->size, \
            ECS_RECORD_TO_ROW(r->row));\
    }

typedef struct {
    const ecs_type_info_t *ti;
    void *ptr;
} flecs_component_ptr_t;

flecs_component_ptr_t flecs_table_get_component(
    ecs_table_t *table,
    int32_t column_index,
    int32_t row);

flecs_component_ptr_t flecs_ensure(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component,
    ecs_record_t *r,
    ecs_size_t size);

flecs_component_ptr_t flecs_get_mut(
    const ecs_world_t *world,
    ecs_entity_t id,
    ecs_record_t *r,
    ecs_size_t size);

/* Get component pointer. */
void* flecs_get_component(
    const ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    ecs_component_record_t *cr);

/* Create new entity. */
ecs_entity_t flecs_new_id(
    const ecs_world_t *world);

/* Create new entities in bulk. */
const ecs_entity_t* flecs_bulk_new(
    ecs_world_t *world,
    ecs_table_t *table,
    const ecs_entity_t *entities,
    ecs_type_t *component_ids,
    int32_t count,
    void **c_info,
    bool move,
    int32_t *row_out,
    ecs_table_diff_t *diff);

/* Add new entity id to root table. */
void flecs_add_to_root_table(
    ecs_world_t *world,
    ecs_entity_t e);

/* Add a flag to an entity record (e.g. EcsEntityIsTraversable). */
void flecs_add_flag(
    ecs_world_t *world,
    ecs_entity_t entity,
    uint32_t flag);

/* Same as flecs_add_flag but for ecs_record_t. */
void flecs_record_add_flag(
    ecs_record_t *record,
    uint32_t flag);

void flecs_record_remove_traversable(
    ecs_record_t *record);

/* Compute relationship depth for table. */
int32_t flecs_relation_depth(
    const ecs_world_t *world,
    ecs_entity_t r,
    const ecs_table_t *table);

/* Get component from base entity (follows IsA relationship). */
void* flecs_get_base_component(
    const ecs_world_t *world,
    ecs_table_t *table,
    ecs_id_t id,
    ecs_component_record_t *table_index,
    int32_t recur_depth);

/* Commit entity to (new) table. */
void flecs_commit(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_record_t *record,
    ecs_table_t *dst_table,
    ecs_table_diff_t *diff,
    ecs_id_t emplace_id,
    ecs_flags32_t evt_flags);

/* Like regular modified, but doesn't assert if entity doesn't have component. */
void flecs_modified_id_if(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id);

/* Like regular set, but uses move instead of copy. */
void flecs_set_id_move(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id,
    size_t size,
    void *ptr,
    ecs_cmd_kind_t cmd_kind);

/* Add single component id. */
void flecs_add_id_now(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

void flecs_remove_id_now(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

void flecs_add_id(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id);

/* Run on delete action. */
void flecs_on_delete(
    ecs_world_t *world,
    ecs_id_t id,
    ecs_entity_t action,
    bool delete_id,
    bool force_delete);

/* Delete all entities with id, including prefabs when force_delete is true. */
void flecs_delete_with(
    ecs_world_t *world,
    ecs_id_t id,
    bool force_delete);

/* Remove non-fragmenting components from entity. */
void flecs_entity_remove_non_fragmenting(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_record_t *r);

ecs_table_t* flecs_child_table(
    ecs_world_t *world,
    const ecs_pair_record_t *pr,
    const char *name);

ecs_entity_t flecs_new_w_parent(
    ecs_world_t *world,
    ecs_entity_t parent,
    const char *name,
    ecs_table_t *table);

ecs_table_range_t flecs_range_from_entity(
    const ecs_world_t *world,
    ecs_entity_t e);

#if defined(FLECS_PREFAB) || defined(FLECS_QUERY_PLANS)
static inline ecs_table_range_t flecs_range_from_entities(
    const ecs_world_t *world,
    const ecs_entity_t *entities,
    int32_t count)
{
    ecs_table_range_t range = flecs_range_from_entity(world, entities[0]);
    ecs_assert(range.table != NULL, ECS_INTERNAL_ERROR, NULL);
    const ecs_entity_t *rows = &ecs_table_entities(range.table)[range.offset];
    count = ECS_MIN(count, ecs_table_count(range.table) - range.offset);
    while (range.count < count && entities[range.count] == rows[range.count]) {
        range.count ++;
    }

    return range;
}
#endif

ecs_entity_t flecs_set_identifier(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t tag,
    const char *name);

#endif
