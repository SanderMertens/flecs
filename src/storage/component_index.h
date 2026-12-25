/**
 * @file storage/component_index.h
 * @brief Index for (amongst others) looking up tables by component id.
 */

#ifndef FLECS_COMPONENT_INDEX_H
#define FLECS_COMPONENT_INDEX_H

/* Linked list of id records */
typedef struct ecs_id_record_elem_t {
    struct ecs_component_record_t *prev, *next;
} ecs_id_record_elem_t;

typedef struct ecs_reachable_elem_t {
    const ecs_table_record_t *tr;
    ecs_record_t *record;
    ecs_entity_t src;
    ecs_id_t id;
} ecs_reachable_elem_t;

typedef struct ecs_reachable_cache_t {
    int32_t generation;
    int32_t current;
    ecs_vec_t ids; /* vec<reachable_elem_t> */
} ecs_reachable_cache_t;

/* Component index data that just applies to pairs */
typedef struct ecs_pair_record_t {
    /* Name lookup index (currently only used for ChildOf pairs) */
    ecs_hashmap_t *name_index;

    /* Vector with ordered children */
    ecs_vec_t ordered_children;

    int32_t non_fragmenting_child_count;
    int32_t disabled_children;
    int32_t prefab_children;

    /* Hierarchy depth (set for ChildOf pair) */
    int32_t depth;

    /* Lists for all id records that match a pair wildcard. The wildcard id
     * record is at the head of the list. */
    ecs_id_record_elem_t first;   /* (R, *) */
    ecs_id_record_elem_t second;  /* (*, T) */
    ecs_id_record_elem_t trav;    /* (*, T) with only traversable relationships */

    /* Parent component record. For pair records the parent is the (R, *) record. */
    ecs_component_record_t *parent;

    /* Cache for finding components that are reachable through a relationship */
    ecs_reachable_cache_t reachable;
} ecs_pair_record_t;

/* Payload for id index which contains all data structures for an id. */
struct ecs_component_record_t {
    /* Cache with all tables that contain the id. Must be first member. */
    ecs_table_cache_t cache; /* table_cache<ecs_table_record_t> */

    /* Component id of record */
    ecs_id_t id;

    /* Flags for id */
    ecs_flags32_t flags;

#ifdef FLECS_DEBUG_INFO
    /* String representation of id (used for debug visualization) */
    char *str;
#endif

    /* Cached pointer to type info for id, if id contains data. */
    const ecs_type_info_t *type_info;

    /* Storage for sparse components */
    void *sparse;

    ecs_type_t dont_fragment_with;

    /* Pair data */
    ecs_pair_record_t *pair;

    /* All non-fragmenting ids */
    ecs_id_record_elem_t non_fragmenting;

    /* Refcount */
    int32_t refcount;
};

/* Iterator over all component records in the world */
typedef struct ecs_components_iter_t {
    int32_t lo;
    bool hi;
    ecs_map_iter_t map_it;
} ecs_components_iter_t;

/* Iterator over all non-fragmenting component records of an entity */
typedef struct ecs_dont_fragment_iter_t {
    ecs_component_record_t *cr;
    int32_t remaining;
} ecs_dont_fragment_iter_t;

#define ECS_DONT_FRAGMENT_ITER(world)\
    { (world)->cr_non_fragmenting_head, INT32_MAX }

/* Bootstrap cached id records */
void flecs_components_init(
    ecs_world_t *world);

/* Cleanup all id records in world */
void flecs_components_fini(
    ecs_world_t *world);

/* Increase refcount of component record */
void flecs_component_claim(
    ecs_world_t *world,
    ecs_component_record_t *cr);

/* Decrease refcount of component record, delete if 0 */
int32_t flecs_component_release(
    ecs_world_t *world,
    ecs_component_record_t *cr);

/* Release all empty tables in component record */
bool flecs_component_release_tables(
    ecs_world_t *world,
    ecs_component_record_t *cr);

/* Set (component) type info for component record */
bool flecs_component_set_type_info(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    const ecs_type_info_t *ti);

/* Update the EcsIdHasBases flag for entities that got an IsA pair added or
 * removed. Used to track which components have base components, so that tables
 * can register records for the base ids of the components they store. */
void flecs_components_on_isa_change(
    ecs_world_t *world,
    const ecs_table_t *table,
    const ecs_entity_t *entities,
    int32_t count,
    bool has_bases);

/* Return next (R, *) record */
ecs_component_record_t* flecs_component_first_next(
    ecs_component_record_t *cr);

/* Return next (*, T) record */
ecs_component_record_t* flecs_component_second_next(
    ecs_component_record_t *cr);

/* Return next traversable (*, T) record */
ecs_component_record_t* flecs_component_trav_next(
    ecs_component_record_t *cr);

/* Return next component record, or NULL when iteration is done. */
ecs_component_record_t* flecs_components_next(
    const ecs_world_t *world,
    ecs_components_iter_t *it);

/* Ensure name index for component record */
ecs_hashmap_t* flecs_component_name_index_ensure(
    ecs_world_t *world,
    ecs_component_record_t *cr);

/* Get name index for component record */
ecs_hashmap_t* flecs_component_name_index_get(
    const ecs_world_t *world,
    ecs_component_record_t *cr);

/* Init sparse storage */
void flecs_component_init_sparse(
    ecs_world_t *world,
    ecs_component_record_t *cr);

ecs_flags32_t flecs_component_event_flags(
    const ecs_world_t *world,
    ecs_id_t id);

/* Return flags for matching component records */
ecs_flags32_t flecs_id_flags_get(
    ecs_world_t *world,
    ecs_id_t id);

/* Delete entities in sparse storage, or remove the id from them */
void flecs_component_delete_sparse(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_entity_t action);

void flecs_component_record_init_dont_fragment(
    ecs_world_t *world,
    ecs_component_record_t *cr);

void flecs_component_dont_fragment_with_invalidate(
    ecs_world_t *world);

ecs_component_record_t* flecs_dont_fragment_match_next(
    ecs_component_record_t *cr,
    ecs_id_t id);

ecs_component_record_t* flecs_dont_fragment_match_first(
    const ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_id_t id);

ecs_component_record_t* flecs_dont_fragment_next(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_dont_fragment_iter_t *it);

void flecs_component_record_init_exclusive(
    ecs_world_t *world,
    ecs_component_record_t *cr);

void flecs_component_shrink(
    ecs_component_record_t *cr);

void flecs_component_update_childof_depth(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_entity_t tgt,
    const ecs_record_t *tgt_record);

/* Update cached depth for the children of entities at the provided depth. */
void flecs_entities_update_childof_depth(
    ecs_world_t *world,
    const ecs_entity_t *entities,
    int32_t count,
    int32_t depth);

void flecs_component_update_childof_w_depth(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    int32_t depth);

#endif
