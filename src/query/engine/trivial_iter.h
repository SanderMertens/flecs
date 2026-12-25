/**
 * @file query/engine/trivial_iter.h
 * @brief Trivial iterator functions.
 */

#ifndef FLECS_QUERY_TRIVIAL_ITER_H
#define FLECS_QUERY_TRIVIAL_ITER_H

#include "../types.h"

void flecs_query_trivial_set_ids(
    ecs_query_run_ctx_t *ctx);

#define FLECS_QUERY_RARE_TERM_MIN_TABLES (32)

int8_t flecs_query_find_rarest(
    const ecs_query_run_ctx_t *ctx,
    int32_t table_count);

const ecs_table_cache_elem_t* flecs_query_skip_tables(
    const ecs_query_run_ctx_t *ctx,
    const ecs_table_cache_t *cache,
    int32_t rarest,
    const ecs_table_cache_elem_t *cur,
    const ecs_table_cache_elem_t *end);

/* Iterator for queries with only trivial terms. */
bool flecs_query_is_trivial_search(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    bool redo);

bool flecs_query_trivial_next_generic(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    ecs_flags64_t term_set);

/* Trivial test for constrained $this. */
bool flecs_query_trivial_test(
    const ecs_query_run_ctx_t *ctx,
    bool first,
    ecs_flags64_t field_set);

#ifdef FLECS_QUERY_PLANS

/* Iterator for query plan operations with trivial terms. */
bool flecs_query_trivial_search(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    bool redo,
    ecs_flags64_t field_set);

#endif // FLECS_QUERY_PLANS

#endif
