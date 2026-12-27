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

static inline int32_t flecs_query_record_entities(
    const ecs_component_record_t *cr,
    const ecs_entity_t **entities)
{
    if (cr->flags & EcsIdOrderedChildren) {
        *entities = cr->pair->ordered_children.array;
        return ecs_vec_count(&cr->pair->ordered_children);
    } else if (cr->flags & EcsIdDontFragment) {
        *entities = flecs_sparse_ids(cr->sparse);
        return flecs_sparse_count(cr->sparse);
    }

    *entities = NULL;
    return flecs_table_cache_count(&cr->cache);
}

static inline FLECS_ALWAYS_INLINE int32_t flecs_query_find_rare_table(
    const ecs_query_run_ctx_t *ctx,
    const ecs_table_cache_t *cache,
    int32_t rarest,
    int32_t cur,
    int32_t end)
{
    const ecs_component_record_t *cr =
        ctx->qit->cr_cache[ctx->query->pub.terms[rarest].field_index];
    const ecs_table_cache_elem_t *elems = cr->cache.records.array;
    const ecs_entity_t *entities;
    int32_t i, count = flecs_query_record_entities(cr, &entities);
    for (i = 0; i < count; i ++) {
        ecs_table_t *table = entities
            ? flecs_entities_get(ctx->world, entities[i])->table
            : elems[i].table;
        int32_t index = -1;
        if (cache) {
            const ecs_table_record_t *tr = ecs_table_cache_get(cache, table);
            if (!tr) {
                continue;
            }

            index = flecs_table_cache_index(cache, tr);
#ifdef FLECS_CACHED_QUERIES
        } else {
            const ecs_query_cache_table_t *qt = flecs_query_cache_get_table(
                ctx->query->cache, table);
            index = qt ? qt->index : -1;
#endif
        }

        if (index >= cur && index < end) {
            end = index;
        }
    }

    return end;
}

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
