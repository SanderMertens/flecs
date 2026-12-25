/**
 * @file query/cache/order_by.c
 * @brief Query sorting (order_by) implementation.
 */

#include "../../private_api.h"

#ifdef FLECS_CACHED_QUERIES

ECS_SORT_TABLE_WITH_COMPARE(_, flecs_query_cache_sort_table_generic, order_by, static)

static void flecs_query_cache_sort_table(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t column_index,
    ecs_order_by_action_t compare,
    ecs_sort_table_action_t sort)
{
    int32_t count = ecs_table_count(table);
    if (count < 2) {
        return;
    }

    ecs_entity_t *entities = table->data.entities;
    void *ptr = NULL;
    int32_t size = 0;
    if (column_index != -1) {
        ecs_column_t *column = &table->data.columns[column_index];
        ecs_type_info_t *ti = column->ti;
        size = ti->size;
        ptr = column->data;
    }

    sort(world, table, entities, ptr, size, 0, count - 1, compare);
}

/* Helper struct for building sorted table ranges */
typedef struct sort_helper_t {
    ecs_query_cache_match_t *match;
    ecs_entity_t *entities;
    const void *ptr;
    int32_t row;
    int32_t elem_size;
    int32_t count;
    ecs_entity_t src;
} sort_helper_t;

static void flecs_query_cache_sort_helper_set_row(
    const ecs_query_cache_t *cache,
    sort_helper_t *helper,
    int32_t row)
{
    ecs_assert(row >= 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(row < helper->count, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(helper->elem_size >= 0, ECS_INTERNAL_ERROR, NULL);
    helper->ptr = ECS_ELEM(helper->ptr, helper->elem_size, row - helper->row);
    helper->row = row;
    if (helper->src == EcsWildcard) {
        /* Source is a non-fragmenting parent, which differs per entity */
        const ecs_world_t *world = cache->query->stage;
        ecs_entity_t src = 0;
        ecs_search_relation_for_entity(world, helper->entities[row],
            cache->order_by, ecs_childof(EcsWildcard), false, NULL, &src,
            NULL, NULL);
        helper->ptr = ecs_get_id(world, src, cache->order_by);
    }
}

static bool flecs_query_cache_sort_helper_less(
    const ecs_query_cache_t *cache,
    sort_helper_t *a,
    sort_helper_t *b)
{
    int result = cache->order_by_callback(
        a->entities[a->row], a->ptr, b->entities[b->row], b->ptr);
    return result < 0 || (!result && a->match < b->match);
}

static void flecs_query_cache_sort_helper_sift(
    const ecs_query_cache_t *cache,
    sort_helper_t *heap,
    int32_t count,
    int32_t i)
{
    int32_t j;
    while ((j = 2 * i + 1) < count) {
        if (j + 1 < count && flecs_query_cache_sort_helper_less(
            cache, &heap[j + 1], &heap[j]))
        {
            j ++;
        }

        if (!flecs_query_cache_sort_helper_less(cache, &heap[j], &heap[i])) {
            return;
        }

        sort_helper_t tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
        i = j;
    }
}

static int32_t flecs_query_cache_sort_helper_find_end(
    const ecs_query_cache_t *cache,
    sort_helper_t *heap,
    int32_t count)
{
    int32_t j = 1 + (count > 2 &&
        flecs_query_cache_sort_helper_less(cache, &heap[2], &heap[1]));
    int32_t lo = heap->row, hi = heap->count, step = 1;
    while (lo + 1 < hi) {
        int32_t row = lo + step < hi ? lo + step : (lo + hi) / 2;
        flecs_query_cache_sort_helper_set_row(cache, heap, row);
        if (flecs_query_cache_sort_helper_less(cache, heap, &heap[j])) {
            lo = row;
            step *= 2;
        } else {
            hi = row;
        }
    }

    return hi;
}

static void flecs_query_cache_build_sorted_table_range(
    ecs_query_cache_t *cache,
    ecs_query_cache_group_t *group)
{
    ecs_world_t *world = cache->query->stage;
    flecs_poly_assert(world, ecs_world_t);
    ecs_assert(!(world->flags & EcsWorldMultiThreaded), ECS_UNSUPPORTED,
        "cannot sort query in multithreaded mode");

    ecs_entity_t id = cache->order_by;
    int32_t i, table_count = ecs_vec_count(&group->tables);
    if (!table_count) {
        return;
    }

    ecs_vec_init_if_t(&cache->table_slices, ecs_query_cache_match_t);
    int32_t to_sort = 0;
    int32_t order_by_term = cache->order_by_term;

    sort_helper_t *helper = flecs_alloc_n(
        &world->allocator, sort_helper_t, table_count);
    for (i = 0; i < table_count; i ++) {
        ecs_query_cache_match_t *qm = 
            ecs_vec_get_t(&group->tables, ecs_query_cache_match_t, i);
        ecs_table_t *table = qm->base.table;

        if (ecs_table_count(table) == 0) {
            continue;
        }

        helper[to_sort] = (sort_helper_t){
            .match = qm,
            .entities = table->data.entities,
            .count = ecs_table_count(table)
        };

        if (id) {
            int32_t field = cache->query->terms[order_by_term].field_index;
            ecs_entity_t src = helper[to_sort].src = qm->_sources[field];
            if (src == 0) {
                int32_t column_index = qm->base.columns[field];
                ecs_assert(column_index >= 0, ECS_INTERNAL_ERROR, NULL);
                ecs_column_t *column = &table->data.columns[column_index];
                helper[to_sort].ptr = column->data;
                helper[to_sort].elem_size = cache->query->sizes[field];
            } else if (src != EcsWildcard) {
                helper[to_sort].ptr = ecs_get_id(world, src, id);
            }

            ecs_assert(helper[to_sort].ptr != NULL || src == EcsWildcard, 
                ECS_INTERNAL_ERROR, NULL);
        }

        flecs_query_cache_sort_helper_set_row(cache, &helper[to_sort ++], 0);
    }

    for (i = to_sort / 2 - 1; i >= 0; i --) {
        flecs_query_cache_sort_helper_sift(cache, helper, to_sort, i);
    }

    ecs_query_cache_match_t *cur = NULL;
    while (to_sort) {
        int32_t row = to_sort == 1 ? helper->count : helper->row + 1;
        if (!cur || cur->base.columns != helper->match->base.columns) {
            cur = ecs_vec_append_t(NULL, &cache->table_slices, 
                ecs_query_cache_match_t);
            *cur = *(helper->match);
            cur->_offset = helper->row;
        } else if (cur->_count >= 8 && to_sort > 1 && !helper->src) {
            row = flecs_query_cache_sort_helper_find_end(
                cache, helper, to_sort);
        }

        cur->_count = row - cur->_offset;
        if (row == helper->count) {
            *helper = helper[-- to_sort];
        } else {
            flecs_query_cache_sort_helper_set_row(cache, helper, row);
        }

        flecs_query_cache_sort_helper_sift(cache, helper, to_sort, 0);
    }

    flecs_free_n(&world->allocator, sort_helper_t, table_count, helper);
}

static void flecs_query_cache_build_sorted_tables(
    ecs_query_cache_t *cache)
{
    ecs_vec_clear(&cache->table_slices);

    /* Sort tables in group order */
    ecs_query_cache_group_t *cur = cache->first_group;
    for (; cur; cur = cur->next) {
        flecs_query_cache_build_sorted_table_range(cache, cur);
    }
}

void flecs_query_cache_sort_tables(
    ecs_world_t *world,
    ecs_query_impl_t *impl)
{
    ecs_query_cache_t *cache = impl->cache;
    ecs_order_by_action_t compare = cache->order_by_callback;
    ecs_entity_t order_by = cache->order_by;
    if (!compare || (!order_by && cache->sorted_version ==
        world->dirty_count + flecs_ito(uint64_t, cache->match_count)))
    {
        return;
    }

    ecs_sort_table_action_t sort = cache->order_by_table_callback
        ? cache->order_by_table_callback : flecs_query_cache_sort_table_generic;
    int32_t field = order_by
        ? cache->query->terms[cache->order_by_term].field_index : -1;
    ecs_component_record_t *cr = flecs_components_get(world, order_by);

    /* Iterate over non-empty tables. Don't bother with empty tables as they
     * have nothing to sort */

    bool tables_sorted = false;

    ecs_query_cache_group_t *cur = cache->first_group;
    for (; cur; cur = cur->next) {
        int32_t i, count = ecs_vec_count(&cur->tables);
        for (i = 0; i < count; i ++) {
            ecs_query_cache_match_t *qm = 
                ecs_vec_get_t(&cur->tables, ecs_query_cache_match_t, i);
            ecs_table_t *table = qm->base.table;
            const int32_t *monitor = qm->_monitor;
            const int32_t *state = table->dirty_state;
            int32_t column = order_by ? qm->base.columns[field] : -1;
            bool dirty = false;

            if (monitor && state && !qm->wildcard_matches &&
                (monitor[0] == state[0]) && (!order_by || (column != -1 &&
                    (monitor[field + 1] == state[column + 1]))))
            {
                continue;
            }

            if (flecs_query_check_table_monitor(impl, qm, 0)) {
                dirty = true;

                if (!ecs_table_count(table)) {
                    /* If table is empty, there's a chance the query won't 
                     * iterate it so update the match monitor here. */
                    flecs_query_sync_match_monitor(impl, qm);

                    ecs_vec_t *matches = qm->wildcard_matches;
                    if (matches) {
                        int32_t j, qms_count = ecs_vec_count(matches);
                        ecs_query_cache_match_t *qms = ecs_vec_first(matches);
                        for (j = 0; j < qms_count; j ++) {
                            flecs_query_sync_match_monitor(impl, &qms[j]);
                        }
                    }
                }
            }

            if (order_by && flecs_query_check_table_monitor(
                impl, qm, field + 1))
            {
                dirty = true;
            }

            if (!dirty) {
                continue;
            }

            tables_sorted = true;

            if (order_by) {
                const ecs_table_record_t *tr = flecs_component_get_table(
                    cr, table);
                if (!tr || tr->column == -1) {
                    /* Component is shared, no sorting is needed */
                    continue;
                }

                column = tr->column;
            }

            /* Something has changed, sort the table. Prefers using 
            * flecs_query_cache_sort_table when available */
            flecs_query_cache_sort_table(world, table, column, compare, sort);
        }
    }

    if (tables_sorted || cache->match_count != cache->prev_match_count) {
        flecs_query_cache_build_sorted_tables(cache);
        cache->match_count ++; /* Increase version if tables changed */
    }

    cache->sorted_version =
        world->dirty_count + flecs_ito(uint64_t, cache->match_count);
}

#endif
