/**
 * @file query/cache/cache_iter.c
 * @brief Cache iterator functions.
 */

#include "../../private_api.h"

#ifdef FLECS_CACHED_QUERIES

/* Reset the cache iteration cursor to the start of the iteration. This is
 * called when the cache operation is entered fresh (redo == false), which
 * happens when a preceding operation in the plan yields a new result. */
static void flecs_query_cache_iter_restart(
    ecs_query_iter_t *qit,
    ecs_query_cache_t *cache)
{
    if (qit->iter_single_group) {
        qit->tables = qit->all_tables;
    } else if (cache->order_by_callback) {
        /* Iterate the array with ordered table slices. */
        qit->tables = qit->all_tables = &cache->table_slices;
        qit->group = NULL;
    } else {
        qit->group = cache->first_group
            ? cache->first_group : &cache->default_group;
        qit->tables = qit->all_tables = &qit->group->tables;
    }

    qit->cur = 0;
}

/* Initialize cached query iterator. */
void flecs_query_cache_iter_init(
    ecs_iter_t *it,
    ecs_query_iter_t *qit,
    ecs_query_impl_t *impl)
{
    ecs_query_cache_t *cache = impl->cache;
    if (!cache) {
        return;
    }

    if (cache->order_by_callback) {
        /* Check if query needs sorting. */
        flecs_query_cache_sort_tables(it->world, impl);
    }

    flecs_query_cache_iter_restart(qit, cache);

    /* Only change detection and sorting read prev_match_count. Don't write it
     * otherwise, so the query can be iterated from multiple threads. */
    if (cache->order_by_callback ||
        (impl->pub.flags & EcsQueryHasChangeDetection))
    {
        cache->prev_match_count = cache->match_count;
    }
}

/* Find next match in cache. This function is called for non-trivial caches and
 * handles features like wildcards, up traversal and grouping. */
static ecs_query_cache_match_t* flecs_query_cache_next(
    const ecs_query_run_ctx_t *ctx)
{
    ecs_iter_t *it = ctx->it;
    ecs_query_iter_t *qit = &it->priv_.iter.query;

    repeat: {
        if (qit->cur >= ecs_vec_count(qit->tables)) {
            /* We're iterating the table vector of the group */
            if (qit->tables == qit->all_tables) {   
                /* If a group is set, we might have to iterate multiple groups */
                ecs_query_cache_group_t *group = qit->group;
                if (!group || qit->iter_single_group) {
                    return NULL;
                }

                /* Check if this was the last group to iterate */
                qit->group = group->next;
                if (!qit->group) {
                    return NULL;
                }

                /* Prepare iterator for the next group */
                qit->all_tables = qit->tables = &qit->group->tables;
                qit->cur = 0;

            /* We're iterating a wildcard table vector */
            } else {
                qit->tables = qit->all_tables;
                qit->cur = qit->all_cur;
                goto repeat;
            }
        }

        /* Get currently iterated cache element */
        ecs_query_cache_match_t *qm = 
            ecs_vec_get_t(qit->tables, ecs_query_cache_match_t, qit->cur);

        /* Check if table is empty and whether we need to skip it */
        ecs_table_t *table = qm->base.table;
        if (!ecs_table_count(table)) {
            if (!(it->flags & EcsIterMatchEmptyTables)) {
                if ((ctx->query->pub.flags & EcsQueryHasChangeDetection) &&
                    !(it->flags & EcsIterSkipMonitors))
                {
                    ecs_query_impl_t *impl = flecs_query_impl(it->query);
                    flecs_query_sync_match_monitor(impl, qm);

                    if (qm->wildcard_matches) {
                        ecs_query_cache_match_t *wc_qms =
                            ecs_vec_first(qm->wildcard_matches);
                        int32_t j, wc_count =
                            ecs_vec_count(qm->wildcard_matches);
                        for (j = 0; j < wc_count; j ++) {
                            flecs_query_sync_match_monitor(impl, &wc_qms[j]);
                        }
                    }
                }

                qit->cur ++;
                goto repeat;
            }
        }

        qit->elem = qm;
    
        /* If there are multiple matches for table iterate those first. */
        if (qm->wildcard_matches) {
            qit->tables = qm->wildcard_matches;
            qit->all_cur = qit->cur + 1;
            qit->cur = 0;
        } else {
            qit->cur ++;
        }

#ifdef FLECS_QUERY_PLANS
        ctx->vars[0].range.table = table;
        ctx->vars[0].range.count = qm->_count;
        ctx->vars[0].range.offset = qm->_offset;
#else
        it->table = table;
#endif

        return qm;
    }
}

static ecs_query_cache_table_t* flecs_query_cache_get_this(
    const ecs_query_run_ctx_t *ctx)
{
#ifdef FLECS_QUERY_PLANS
    ecs_table_t *table = ctx->vars[0].range.table;
#else
    ecs_table_t *table = ctx->it->table;
#endif
    ecs_assert(table != NULL, ECS_INVALID_OPERATION,
        "the iterator constraint is missing a table");
    return flecs_query_cache_get_table(ctx->query->cache, table);
}

static ecs_query_cache_match_t* flecs_query_test(
    const ecs_query_run_ctx_t *ctx,
    bool redo)
{
    ecs_query_iter_t *qit = ctx->qit;
    if (redo) {
        if (qit->tables == qit->all_tables ||
            qit->cur >= ecs_vec_count(qit->tables))
        {
            return NULL;
        }

        return qit->elem = ecs_vec_get_t(
            qit->tables, ecs_query_cache_match_t, qit->cur ++);
    }

    ecs_query_cache_table_t *qt = flecs_query_cache_get_this(ctx);
    if (!qt) {
        return NULL;
    }

    ecs_assert(qt->group != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_query_cache_match_t *qm = ecs_vec_get_t(
        &qt->group->tables, ecs_query_cache_match_t, qt->index);
    qit->group = qt->group;
    qit->all_tables = &qt->group->tables;
    qit->tables = qm->wildcard_matches
        ? qm->wildcard_matches : qit->all_tables;
    qit->cur = 0;
    qit->all_cur = qt->index + 1;
    return qit->elem = qm;
}

static void flecs_query_cache_iter_set_node(
    ecs_iter_t *it,
    ecs_query_cache_match_t *node)
{
    it->trs = node->_trs;
    it->columns = node->base.columns;
    it->ids = node->_ids;
    it->sources = node->_sources;
    it->set_fields = node->base.set_fields;
    it->up_fields = node->_up_fields;

#ifdef FLECS_DEBUG
    it->flags |= EcsIterImmutableCacheData;
#endif
}

/* Iterate cache for query that's entirely cached */
bool flecs_query_is_cache_search(
    const ecs_query_run_ctx_t *ctx,
    bool redo)
{
    ecs_assert(!flecs_query_cache_is_trivial(ctx->query->cache),
        ECS_INTERNAL_ERROR, NULL);

    if (!redo) {
        flecs_query_cache_iter_restart(ctx->qit, ctx->query->cache);
    }

    ecs_query_cache_match_t *node = flecs_query_cache_next(ctx);
    if (!node) {
        return false;
    }

    flecs_query_cache_iter_set_node(ctx->it, node);

    return true;
}

/* Iterate trivial cache for query that's entirely cached */
bool flecs_query_is_trivial_cache_search(
    const ecs_query_run_ctx_t *ctx)
{
    ecs_iter_t *it = ctx->it;
    ecs_query_iter_t *qit = &it->priv_.iter.query;
    ecs_vec_t *tables = qit->tables;
    ecs_query_triv_cache_match_t *matches = tables->array;
    int32_t cur = qit->cur;
    int32_t table_count = tables->count;
    bool match_empty = (it->flags & EcsIterMatchEmptyTables) != 0;

    while (cur < table_count) {
        ecs_query_triv_cache_match_t *qm = &matches[cur ++];
        ecs_table_t *table = qm->table;
        int32_t count = table->data.count;
        if (!count && !match_empty) {
            continue;
        }

        qit->cur = cur;
        qit->elem = (ecs_query_cache_match_t*)qm;
        it->table = table;
        it->count = count;
        it->entities = table->data.entities;
        it->columns = qm->columns;
        it->set_fields = qm->set_fields;
        return true;
    }

    qit->cur = cur;
    return false;
}

/* Test if query that is entirely cached matches constrained $this */
bool flecs_query_is_cache_test(
    const ecs_query_run_ctx_t *ctx,
    bool redo)
{
    ecs_assert(!flecs_query_cache_is_trivial(ctx->query->cache), 
        ECS_INTERNAL_ERROR, NULL);

    ecs_query_cache_match_t *node = flecs_query_test(ctx, redo);
    if (!node) {
        return false;
    }

    flecs_query_cache_iter_set_node(ctx->it, node);

    return true;
}

bool flecs_query_is_trivial_cache_test(
    const ecs_query_run_ctx_t *ctx,
    bool redo)
{
    ecs_assert(flecs_query_cache_is_trivial(ctx->query->cache), 
        ECS_INTERNAL_ERROR, NULL);

    ecs_query_cache_table_t *qt = redo ? NULL : flecs_query_cache_get_this(ctx);
    if (!qt) {
        return false;
    }

    ecs_query_cache_match_t *qm = flecs_query_cache_match_from_table(
        ctx->query->cache, qt);
    ctx->it->columns = qm->base.columns;
    ctx->it->set_fields = qm->base.set_fields;
    return true;
}

#ifdef FLECS_QUERY_PLANS

static void flecs_query_cache_init_mapped_fields(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_cache_match_t *node)
{
    ecs_iter_t *it = ctx->it;
    const ecs_query_cache_t *cache = ctx->query->cache;
    ecs_assert(!flecs_query_cache_is_trivial(cache), ECS_INTERNAL_ERROR, NULL);
    ecs_assert(node->_trs != NULL, ECS_INTERNAL_ERROR, NULL);

    int32_t i, field_count = cache->query->field_count;
    const int8_t *field_map = cache->field_map;
    int16_t *columns = ECS_CONST_CAST(int16_t*, it->columns);

    if (!field_map) {
        it->set_fields = node->base.set_fields;
        it->up_fields = node->_up_fields;
    }

    for (i = 0; i < field_count; i ++) {
        int8_t field_index = field_map ? field_map[i] : flecs_ito(int8_t, i);
        it->trs[field_index] = node->_trs[i];
        columns[field_index] = node->base.columns[i];
        it->ids[field_index] = node->_ids[i];
        it->sources[field_index] = node->_sources[i];

        if (field_map) {
            ecs_termset_t bit = (ecs_termset_t)(1llu << i);
            ecs_termset_t field_bit = (ecs_termset_t)(1llu << field_index);
            ECS_TERMSET_COND(it->set_fields, field_bit,
                node->base.set_fields & bit);
            ECS_TERMSET_COND(it->up_fields, field_bit, node->_up_fields & bit);
        }
    }
}

static int8_t flecs_query_cache_find_rarest(
    const ecs_query_run_ctx_t *ctx)
{
    const ecs_query_cache_t *cache = ctx->query->cache;
    int32_t count = ecs_vec_count(&cache->default_group.tables);
    bool can_skip = count >= FLECS_QUERY_RARE_TERM_MIN_TABLES &&
        !cache->group_by_callback && !cache->order_by_callback &&
        !(ctx->query->pub.flags & EcsQueryHasChangeDetection);
    return can_skip ? flecs_query_find_rarest(ctx, count) : -1;
}

/* Iterate or test cache for query that's partially cached */
bool flecs_query_cache_search(
    const ecs_query_run_ctx_t *ctx,
    bool test,
    bool redo)
{
    ecs_assert(!flecs_query_cache_is_trivial(ctx->query->cache),
        ECS_INTERNAL_ERROR, NULL);

    ecs_query_iter_t *qit = ctx->qit;
    if (!test && !redo) {
        flecs_query_cache_iter_restart(qit, ctx->query->cache);
        qit->trivial.rarest =
            !(ctx->query->pub.flags & EcsQueryIsCacheable) &&
            qit->ops[ctx->op_index].kind == EcsQueryCache
                ? flecs_query_cache_find_rarest(ctx) : -1;
    }

    if (!test && qit->trivial.rarest != -1 && qit->tables == qit->all_tables) {
        qit->cur = flecs_query_find_rare_table(ctx, NULL,
            qit->trivial.rarest, qit->cur, ecs_vec_count(qit->tables));
    }

    ecs_query_cache_match_t *node = test
        ? flecs_query_test(ctx, redo) : flecs_query_cache_next(ctx);
    if (!node) {
        return false;
    }

    flecs_query_cache_init_mapped_fields(ctx, node);

    return true;
}

bool flecs_query_tree_cache_search(
    ecs_query_run_ctx_t *ctx,
    bool redo)
{
    ecs_iter_t *it = ctx->it;
    ecs_query_iter_t *qit = ctx->qit;
    const ecs_query_impl_t *impl = ctx->query;
    const ecs_query_op_t *ops = qit->ops;
    ecs_query_lbl_t cache_op = impl->tree_cache_op;
    int32_t last_op = impl->op_count - 1;
    bool test = (it->constrained_vars & 1) != 0;
    ecs_assert(cache_op >= 0, ECS_INTERNAL_ERROR, NULL);

    if (!redo) {
        if (!test) {
            if (flecs_query_cache_find_rarest(ctx) != -1) {
                it->flags &= ~(EcsIterTreeCached|EcsIterIsValid);
                return false;
            }

            flecs_query_cache_iter_restart(qit, impl->cache);
        }

        qit->op = -1;
    } else if (qit->op != -1) {
        if (flecs_query_run_until(true, ctx, ops, cache_op, qit->op, last_op)) {
            qit->op = flecs_itolbl(ctx->op_index - 1);
            flecs_query_set_iter_this(it, ctx);
            return true;
        }

        qit->op = -1;
    }

    ecs_query_cache_match_t *node = test
        ? flecs_query_test(ctx, redo) : flecs_query_cache_next(ctx);
    if (test && !redo && node && !node->wildcard_matches &&
        !(node->base.table->flags & EcsTableHasParent))
    {
        flecs_query_cache_iter_set_node(it, node);
        flecs_query_set_iter_this(it, ctx);
        return true;
    }

    while (node) {
        flecs_query_cache_init_mapped_fields(ctx, node);

        if (!(node->base.table->flags & EcsTableHasParent)) {
            flecs_query_set_iter_this(it, ctx);
            return true;
        }

        if (flecs_query_run_until(false, ctx, ops, cache_op,
            flecs_itolbl(cache_op + 1), last_op))
        {
            qit->op = flecs_itolbl(ctx->op_index - 1);
            flecs_query_set_iter_this(it, ctx);
            return true;
        }

        node = test
            ? flecs_query_test(ctx, true) : flecs_query_cache_next(ctx);
    }

    return false;
}

#endif // FLECS_QUERY_PLANS

#endif
