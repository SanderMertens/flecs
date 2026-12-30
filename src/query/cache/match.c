/**
 * @file query/cache/match.c
 * @brief Match table one or more times with query.
 */

#include "../../private_api.h"

#ifdef FLECS_CACHED_QUERIES

const ecs_entity_t flecs_query_this_sources[FLECS_TERM_COUNT_MAX];

bool flecs_query_cache_borrows_columns(
    const ecs_query_cache_t *cache)
{
    const ecs_query_t *query = cache->query;
    return flecs_query_cache_is_trivial(cache) &&
        query->field_count == 1 && query->terms[0].oper == EcsAnd;
}

/* Free cache entry element. */
static void flecs_query_cache_match_elem_fini(
    ecs_query_cache_t *cache,
    ecs_query_cache_match_t *qm)
{
    if (qm->base.columns && !flecs_query_cache_borrows_columns(cache)) {
        flecs_bfree(&cache->columns, qm->base.columns);
    }

    if (!flecs_query_cache_is_trivial(cache)) {
        flecs_bfree(&cache->arrays, ECS_CONST_CAST(void*, qm->_trs));

        if (qm->_ids != cache->query->ids) {
            flecs_bfree(&cache->arrays, qm->_ids);
        }

        if (qm->_sources != flecs_query_this_sources) {
            flecs_bfree(&cache->arrays, qm->_sources);
        }

        flecs_bfree(&cache->arrays, qm->_monitor);
    }
}

/* Free cache entry element and optional wildcard matches. */
void flecs_query_cache_match_fini(
    ecs_query_cache_t *cache,
    ecs_query_cache_match_t *qm)
{
    flecs_query_cache_match_elem_fini(cache, qm);

    if (!flecs_query_cache_is_trivial(cache) && qm->wildcard_matches) {
        ecs_query_cache_match_t *elems = ecs_vec_first(qm->wildcard_matches);
        int32_t i, count = ecs_vec_count(qm->wildcard_matches);
        for (i = 0; i < count; i ++) {
            flecs_query_cache_match_elem_fini(cache, &elems[i]);
        }

        ecs_allocator_t *a = &cache->query->world->allocator;
        ecs_vec_fini_t(a, qm->wildcard_matches, ecs_query_cache_match_t);
        flecs_free_t(a, ecs_vec_t, qm->wildcard_matches);
    }
}

/* Store result-specific array, or shared array if it has the same values. */
static ecs_id_t* flecs_query_cache_match_set_ids(
    ecs_query_cache_t *cache,
    ecs_id_t *dst,
    ecs_id_t *shared,
    const ecs_id_t *src)
{
    ecs_size_t size = ECS_SIZEOF(ecs_id_t) * cache->query->field_count;
    if (!ecs_os_memcmp(src, shared, size)) {
        if (dst != shared) {
            flecs_bfree(&cache->arrays, dst);
        }

        return shared;
    }

    if (dst == shared || !dst) {
        dst = flecs_balloc(&cache->arrays);
    }

    ecs_os_memcpy(dst, src, size);
    return dst;
}

static void flecs_query_cache_match_reset_monitor(
    ecs_query_cache_t *cache,
    ecs_query_cache_match_t *qm,
    const ecs_iter_t *it)
{
    const ecs_query_t *q = cache->query;
    ecs_termset_t fields = it->set_fields & q->read_fields;
    int32_t i, field_count = q->field_count;
    for (i = 0; i < field_count; i ++) {
        ecs_termset_t field = (ecs_termset_t)(1llu << i);
        if (!(fields & field)) {
            continue;
        }

        if (!(qm->base.set_fields & field) ||
            (qm->_sources[i] != it->sources[i]) ||
            (qm->_ids[i] != it->ids[i]))
        {
            flecs_bfree(&cache->arrays, qm->_monitor);
            qm->_monitor = NULL;
            return;
        }
    }
}

/* Initialize cache entry element. */
static void flecs_query_cache_match_set(
    ecs_query_cache_t *cache,
    ecs_query_cache_match_t *qm,
    ecs_iter_t *it)
{
    ecs_query_t *query = cache->query;
    int8_t i, field_count = query->field_count;
    ecs_assert(field_count > 0, ECS_INTERNAL_ERROR, NULL);

    if (!flecs_query_cache_is_trivial(cache) && qm->_monitor) {
        flecs_query_cache_match_reset_monitor(cache, qm, it);
    }

    qm->base.table = it->table;
    qm->base.set_fields = it->set_fields;

    if (flecs_query_cache_borrows_columns(cache)) {
        ecs_assert(it->trs[0] != NULL, ECS_INTERNAL_ERROR, NULL);
        ecs_assert(it->trs[0]->column == it->columns[0],
            ECS_INTERNAL_ERROR, NULL);
        qm->base.columns = ECS_CONST_CAST(int16_t*, &it->trs[0]->column);
        return;
    }

    if (!qm->base.columns) {
        qm->base.columns = flecs_balloc(&cache->columns);
    }

    ecs_os_memcpy_n(qm->base.columns, it->columns, int16_t, field_count);

    if (flecs_query_cache_is_trivial(cache)) {
        return;
    }

    qm->_ids = flecs_query_cache_match_set_ids(
        cache, qm->_ids, query->ids, it->ids);
    qm->_sources = flecs_query_cache_match_set_ids(
        cache, qm->_sources, ECS_CONST_CAST(
            ecs_entity_t*, flecs_query_this_sources), it->sources);
    qm->_up_fields = it->up_fields;

    if (!qm->_trs) {
        qm->_trs = flecs_balloc(&cache->arrays);
    }

    for (i = 0; i < field_count; i ++) {
        bool owned = !it->sources[i] && !(it->up_fields & (1llu << i));
        qm->_trs[i] = owned ? it->trs[i] : NULL;
    }
}

FLECS_NOINLINE bool flecs_query_cache_match_trivial(
    ecs_query_cache_t *cache,
    ecs_table_t *table)
{
    const ecs_query_t *q = cache->query;
    const ecs_table_record_t *tr = NULL;
    ecs_termset_t set_fields = q->set_fields;
    int16_t columns[FLECS_TERM_COUNT_MAX];
    int32_t i, count = q->term_count;

#ifdef FLECS_QUERY_PLANS
    flecs_query_validate_final_fields(q);
#endif

    for (i = 0; i < count; i ++) {
        const ecs_term_t *term = &q->terms[i];
        ecs_component_record_t *cr = flecs_components_get(q->world, term->id);
        tr = cr ? flecs_component_get_table(cr, table) : NULL;
        if (!tr || !(term->flags_ & EcsTermIsTrivial)) {
            bool no_source = ecs_term_match_0(term);
            if (!no_source && term->oper == (tr ? EcsNot : EcsAnd)) {
                return false;
            }

            if (!tr || no_source) {
                ECS_TERMSET_CLEAR(set_fields, 1llu << i);
                columns[i] = -1;
                continue;
            }
        }

        columns[i] = tr->column;
    }

    ecs_assert(flecs_table_bloom_filter_test(table, q->bloom_filter),
        ECS_INTERNAL_ERROR, NULL);
    ecs_query_cache_match_t *qm = flecs_query_cache_add_table(cache, table);
    qm->base.set_fields = set_fields;
    if (flecs_query_cache_borrows_columns(cache)) {
        qm->base.columns = ECS_CONST_CAST(int16_t*, &tr->column);
    } else {
        qm->base.columns = flecs_balloc(&cache->columns);
        ecs_os_memcpy_n(qm->base.columns, columns, int16_t, count);
    }

    if (!flecs_query_cache_is_trivial(cache)) {
        qm->_trs = flecs_balloc(&cache->arrays);
        for (i = 0; i < count; i ++) {
            ecs_component_record_t *cr = flecs_components_get(
                q->world, q->terms[i].id);
            qm->_trs[i] = (set_fields & (1llu << i))
                ? flecs_component_get_table(cr, table) : NULL;
        }

        qm->_ids = q->ids;
        qm->_sources = ECS_CONST_CAST(
            ecs_entity_t*, flecs_query_this_sources);
    }

    return true;
}

/* Iterate the next match for table. This function accepts an iterator for the 
 * cache query and will keep on iterating until a result for a different table
 * is returned. Typically each table only returns one result, but wildcard 
 * queries can return multiple results for the same table. 
 * 
 * For each iterated result the function will initialize the cache entry for the
 * matched table. When rematching, existing cache entries are overwritten with
 * new match data. */
bool flecs_query_cache_match_next(
    ecs_query_cache_t *cache,
    ecs_iter_t *it,
    bool rematch)
{
    ecs_table_t *table = it->table;
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_query_cache_table_t *qt = flecs_query_cache_get_table(cache, table);
    bool append = qt && !rematch;
    ecs_query_cache_match_t *first = append
        ? flecs_query_cache_match_from_table(cache, qt)
        : flecs_query_cache_ensure_table(cache, qt, table);
    ecs_assert(first != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_query_cache_match_t *qm = append ? NULL : first;

    ecs_size_t elem_size = flecs_query_cache_elem_size(cache);
    ecs_allocator_t *a = &cache->query->world->allocator;
    ecs_vec_t *wildcard_matches = flecs_query_cache_is_trivial(cache)
        ? NULL : first->wildcard_matches;
    int32_t i, count = wildcard_matches ? ecs_vec_count(wildcard_matches) : 0;
    int32_t wildcard_elem = append ? count : 0;

    do {
        if (qm) {
            flecs_query_cache_match_set(cache, qm, it);

            bool result = ecs_query_next(it);
            if (!result || it->table != table) {
                /* If existing match had more wildcard matches than new match
                 * free the superfluous ones. */
                for (i = wildcard_elem; i < count; i ++) {
                    flecs_query_cache_match_fini(cache, 
                        ecs_vec_get(wildcard_matches, elem_size, i));
                }

                if (wildcard_matches && !wildcard_elem) {
                    ecs_vec_fini(a, wildcard_matches, elem_size);
                    flecs_free_t(a, ecs_vec_t, wildcard_matches);
                    first->wildcard_matches = NULL;
                } else if (wildcard_elem < count) {
                    ecs_vec_set_count(a, wildcard_matches, elem_size,
                        wildcard_elem);
                }

                return result;
            }
        }

        /* Another match for the same table (for wildcard queries). Queries that
         * traverse can return results for other tables in between. */
        if (!wildcard_matches) {
            first->wildcard_matches = wildcard_matches = 
                flecs_alloc_t(a, ecs_vec_t);
            ecs_vec_init(a, wildcard_matches, elem_size, 1);
        }

        if (wildcard_elem < count) {
            qm = ecs_vec_get(wildcard_matches, elem_size, wildcard_elem);
        } else {
            qm = ecs_vec_append(a, wildcard_matches, elem_size);
            ecs_os_zeromem(qm);
        }

        wildcard_elem ++;
    } while (true);
}

static void flecs_query_rematch_table(
    ecs_world_t *world,
    ecs_query_impl_t *impl,
    ecs_table_t *table)
{
    ecs_query_cache_t *cache = impl->cache;
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);

    /* Queries with trivial caches can't trigger rematching */
    ecs_assert(!flecs_query_cache_is_trivial(cache), ECS_INTERNAL_ERROR, NULL);

    ecs_iter_t it = flecs_query_iter(world, cache->query);
    ECS_BIT_SET(it.flags, EcsIterNoData);

    ecs_table_range_t range = { .table = table };
    ecs_iter_set_var_as_range(&it, 0, &range);

    if (!ecs_query_next(&it)) {
        flecs_query_cache_remove_table(cache, table);
        return;
    }

    if (flecs_query_cache_match_next(cache, &it, true)) {
        ecs_abort(ECS_INTERNAL_ERROR, NULL);
    }
}

void flecs_query_revalidate_table(
    ecs_world_t *world,
    ecs_query_impl_t *impl,
    uint64_t table_id)
{
    flecs_poly_assert(world, ecs_world_t);

    ecs_query_cache_t *cache = impl->cache;
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_table_t *table = flecs_sparse_get_t(
        &world->store.tables, ecs_table_t, table_id);
    if (!table || (table->flags & EcsTableMarkedForDelete)) {
        return;
    }

    ecs_os_perf_trace_push("flecs.query.revalidate_table");

    ecs_time_t t = {0};
    if (world->flags & EcsWorldMeasureFrameTime) {
        ecs_time_measure(&t);
    }

    world->info.eval_comp_monitors_total ++;
    cache->match_count ++;

    flecs_query_rematch_table(world, impl, table);

    if (world->flags & EcsWorldMeasureFrameTime) {
        world->info.rematch_time_total += (ecs_ftime_t)ecs_time_measure(&t);
    }

    ecs_os_perf_trace_pop("flecs.query.revalidate_table");
}

#endif
