/**
 * @file addons/script/reactivity/refs.h
 * @brief Script component reference tracking.
 */

#ifndef FLECS_SCRIPT_REFS_H
#define FLECS_SCRIPT_REFS_H

typedef struct ecs_script_ref_t {
    ecs_entity_t entity;
    const char *name;
    ecs_id_t component;
    ecs_entity_t observer;
    uint64_t input;
    bool is_has;
    bool is_resolve;
    bool is_shared;
    bool is_child;
    bool is_query;
} ecs_script_ref_t;

typedef struct ecs_script_ref_index_t {
    ecs_map_t has;
    ecs_map_t set;
    ecs_entity_t child_observer;
} ecs_script_ref_index_t;

typedef struct ecs_script_ref_ctx_t {
    ecs_entity_t script;
    ecs_entity_t instance;
    char *name;
    uint64_t input;
} ecs_script_ref_ctx_t;

typedef struct ecs_script_pending_t {
    ecs_entity_t script;
    ecs_entity_t instance;
    uint64_t input;
    uint64_t chain;
    int32_t depth;
    int32_t prev;
    bool instantiate;
    bool reactive;
} ecs_script_pending_t;

ecs_script_ref_t* flecs_script_ref_ensure(
    ecs_vec_t *refs,
    const ecs_script_ref_t *value);

const char* flecs_script_name_leaf(
    const char *name);

void flecs_script_observe_refs(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_vec_t *refs,
    ecs_vec_t *observers);

ecs_entity_t flecs_script_query_observer_init(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    const ecs_query_desc_t *query,
    ecs_entity_t event,
    uint64_t input);

void flecs_script_reads_init(
    ecs_script_reads_t *reads);

void flecs_script_reads_fini(
    ecs_script_reads_t *reads);

void flecs_script_reads_clear(
    ecs_script_reads_t *reads);

void flecs_script_record_dyn_ref(
    ecs_script_reads_t *run_refs,
    ecs_entity_t entity,
    ecs_id_t component,
    uint64_t input,
    bool is_has);

void flecs_script_record_dyn_child_ref(
    ecs_script_reads_t *run_refs,
    ecs_entity_t parent,
    const char *name,
    uint64_t input);

void flecs_script_record_dyn_query_ref(
    ecs_script_reads_t *run_refs,
    const char *expr,
    uint64_t input);

void flecs_script_update_dyn_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_script_reads_t *run_refs,
    ecs_vec_t *observers,
    uint64_t input);

void flecs_script_update_resolve_observers(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_script_impl_t *impl,
    ecs_vec_t *observers);

void flecs_script_ref_observers_fini(
    ecs_vec_t *observers);

void flecs_script_ref_observers_clear(
    ecs_world_t *world,
    ecs_vec_t *observers);

void flecs_script_dyn_observers_clear(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t instance,
    ecs_vec_t *observers);

void flecs_script_ref_index_free(
    ecs_script_ref_index_t *index);

void flecs_script_ref_enqueue(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script,
    ecs_entity_t instance,
    uint64_t input,
    bool instantiate);

void flecs_script_run_pending_resolves(
    ecs_world_t *world);

void flecs_script_missing_component_ref(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

int32_t flecs_script_missing_component_push(
    ecs_world_t *world);

void flecs_script_missing_component_pop(
    ecs_world_t *world,
    ecs_script_impl_t *impl,
    int32_t start,
    bool failed);

void flecs_script_pending_resolve_remove(
    ecs_world_t *world,
    ecs_entity_t script);

void flecs_script_dependency_add(
    ecs_script_impl_t *impl,
    ecs_entity_t entity);

void flecs_script_update_dependents(
    ecs_world_t *world,
    ecs_entity_t script);

void flecs_script_enqueue_dependents(
    ecs_world_t *world,
    ecs_world_t *stage,
    ecs_entity_t script);

void flecs_script_refs_import(
    ecs_world_t *world);

#endif
