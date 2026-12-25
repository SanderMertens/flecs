/**
 * @file addons/script/reactivity/state.h
 * @brief Utilities for managing script state.
 */

#ifndef FLECS_SCRIPT_STATE_H
#define FLECS_SCRIPT_STATE_H

typedef struct flecs_script_dep_word_t {
    uint64_t bits;
    uint64_t next;
    int32_t index;
} flecs_script_dep_word_t;

typedef struct ecs_script_slot_counts_t {
    int32_t scope_count;
    int32_t component_count;
    int32_t for_count;
    int32_t query_count;
    int32_t computed_count;
} ecs_script_slot_counts_t;

/* Storage for slots inside of for loops */
typedef struct ecs_script_for_component_t {
    ecs_id_t component;
    int64_t visit;
} ecs_script_for_component_t;

typedef struct ecs_script_for_entry_t {
    ecs_entity_t entity;
    ecs_entity_t parent;
    uint64_t table_id;
    int64_t visit;
    int64_t eval_visit;
    int32_t repeat_count;
    uint64_t key;
    ecs_vec_t components; /* vec<ecs_script_for_component_t> */
    struct ecs_script_for_entry_t *next;
    struct ecs_script_for_entry_t **end;
} ecs_script_for_entry_t;

typedef struct ecs_script_for_slot_t {
    ecs_map_t entries;
    ecs_map_t keys;
    ecs_map_t conditions;
    ecs_script_for_entry_t *head;
    ecs_script_for_entry_t **tail;
    struct ecs_script_for_slot_t *outer;
    uint64_t iter;
    uint64_t key;
    int32_t scope_slot;
    int64_t visit;
    int64_t invalid_visit;
} ecs_script_for_slot_t;

typedef struct EcsScriptQuery {
    const struct ecs_script_query_node_t *node;
    ecs_entity_t binds[FLECS_SCRIPT_QUERY_BIND_MAX];
} EcsScriptQuery;

typedef struct ecs_script_query_slot_t {
    EcsScriptQuery value;
    ecs_world_t *world;
    ecs_entity_t observers[2];
} ecs_script_query_slot_t;

/* Stores reference to entity in same script */
typedef struct ecs_script_symbol_slot_t {
    ecs_entity_t entity;
    uint64_t table_id;
    int32_t scope_slot;
} ecs_script_symbol_slot_t;

/* Stores reference to component in same script */
typedef struct ecs_script_component_slot_t {
    int32_t entity_slot;
    int32_t scope_slot;
    ecs_id_t component;
    uint64_t table_id;
} ecs_script_component_slot_t;

/* Stores value of const variable so it can be diffed in reactive update */
typedef struct ecs_script_computed_t {
    ecs_value_t value;
    const ecs_world_t *world;
    bool valid;
} ecs_script_computed_t;

typedef struct ecs_script_state_t {
    ecs_vec_t symbol_slots;
    ecs_vec_t component_slots;
    ecs_vec_t scope_slots;
    ecs_vec_t for_slots;
    ecs_vec_t query_slots;
    ecs_vec_t computed;
    ecs_vec_t changed;
    int64_t visit;
    bool initialized;
} ecs_script_state_t;

void flecs_script_slots_reset(
    ecs_vec_t *slots,
    ecs_size_t size,
    int32_t count);

#define flecs_script_slots_reset_t(slots, T, count)\
    flecs_script_slots_reset(slots, ECS_SIZEOF(T), count)

void flecs_script_state_init(
    ecs_script_state_t *state);

void flecs_script_state_fini(
    ecs_script_state_t *state);

void flecs_script_state_clear_computed(
    ecs_script_state_t *state);

void flecs_script_state_resize(
    ecs_script_state_t *state,
    const ecs_script_slot_counts_t *counts);

ecs_entity_t flecs_script_state_component_src(
    const ecs_world_t *world,
    const ecs_script_state_t *state,
    const ecs_script_component_slot_t *slot);

int64_t flecs_script_state_next(
    ecs_script_state_t *state);

void flecs_script_state_mark(
    ecs_script_state_t *state,
    const ecs_script_region_t *region,
    int64_t visit);

void flecs_script_for_slot_remove(
    ecs_script_for_slot_t *slot,
    ecs_script_for_entry_t *entry);

void flecs_script_for_slot_purge(
    ecs_world_t *world,
    ecs_script_for_slot_t *slot,
    int64_t visit);

uint64_t flecs_script_for_key(
    uint64_t outer,
    uint64_t value);

uint64_t flecs_script_for_slot_key(
    const struct ecs_script_eval_visitor_t *v,
    const ecs_script_for_slot_t *row,
    const void *node);

ecs_script_for_entry_t* flecs_script_for_slot_find(
    const struct ecs_script_eval_visitor_t *v,
    uint64_t *key);

ecs_script_for_entry_t* flecs_script_for_slot_track(
    const struct ecs_script_eval_visitor_t *v,
    ecs_script_for_entry_t *entry,
    ecs_entity_t entity,
    uint64_t key);

void flecs_script_for_track_component(
    ecs_script_for_entry_t *entry,
    ecs_id_t component);

void flecs_script_query_slots_clear(
    ecs_vec_t *query_slots);

#endif
