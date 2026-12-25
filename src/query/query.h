/**
 * @file query/query.h
 * @brief Query implementation.
 */

#ifndef FLECS_QUERY_H
#define FLECS_QUERY_H

#include "compiler/compiler.h"
#include "cache/cache.h"
#include "engine/engine.h"
#include "util.h"

#ifdef FLECS_DEBUG
#define flecs_set_var_label(var, lbl) (var)->label = lbl
#else
#define flecs_set_var_label(var, lbl)
#endif

/* Fast function for finalizing simple queries */
bool flecs_query_finalize_simple(
    ecs_world_t *world,
    ecs_query_t *q,
    const ecs_query_desc_t *desc);

/* Finalize query data & validate */
int flecs_query_finalize_query(
    ecs_world_t *world,
    ecs_query_t *q,
    const ecs_query_desc_t *desc);

bool flecs_term_is_simple_sparse(
    const ecs_term_t *term,
    ecs_flags16_t flags);

/* Copy terms, sizes and ids arrays from stack to heap */
void flecs_query_copy_arrays(
    ecs_query_t *q);

/* Internal function for creating an iterator, doesn't run aperiodic tasks */
ecs_iter_t flecs_query_iter(
    const ecs_world_t *world,
    const ecs_query_t *q);

int flecs_query_trivial_has_range(
    const ecs_query_t *q,
    ecs_iter_t *it,
    const ecs_world_t *world,
    ecs_table_t *table,
    int32_t offset,
    int32_t count);

void flecs_query_validate_final_fields(
    const ecs_query_t *q);

/* Internal function for initializing an iterator after vars are constrained */
void flecs_query_iter_constrain(
    ecs_iter_t *it);

#ifdef FLECS_CACHED_QUERIES
/* Reclaim memory from queries */
void flecs_query_reclaim(
    ecs_query_t *query);
#endif

#endif
