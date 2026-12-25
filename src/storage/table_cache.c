/**
 * @file storage/table_cache.c
 * @brief Data structure for fast table iteration/lookups.
 *
 * A table cache is a data structure that provides constant time operations for
 * insertion and removal of tables, and for testing whether a table is registered
 * with the cache. A table cache also provides functions to iterate the tables
 * in a cache.
 *
 * The world stores a table cache per (component) id inside the component record
 * administration. Cached queries store a table cache with matched tables.
 *
 * Records are stored in a dense array of pointers for fast, cache-friendly
 * iteration. A map tracks the record of each table, and each record stores the
 * lower 16 bits of its index in the array so that insertion and removal remain
 * O(1) amortized.
 */

#include "../private_api.h"

#define FLECS_TABLE_CACHE_INDEX_THRESHOLD (4)

static void flecs_table_cache_set(
    ecs_table_cache_elem_t *records,
    int32_t index,
    ecs_table_cache_elem_t elem)
{
    records[index] = elem;
    elem.tr->cache_index = (uint16_t)index;
}

static void flecs_table_cache_move(
    ecs_table_cache_elem_t *records,
    int32_t dst,
    int32_t src)
{
    if (dst != src) {
        flecs_table_cache_set(records, dst, records[src]);
    }
}

void ecs_table_cache_init(
    ecs_world_t *world,
    ecs_table_cache_t *cache)
{
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_os_zeromem(&cache->index);
    cache->index.allocator = &world->allocator;
    ecs_vec_init_t(&world->allocator, &cache->records, ecs_table_cache_elem_t, 0);
    cache->queryable_count = 0;
}

void ecs_table_cache_fini(
    ecs_table_cache_t *cache)
{
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_vec_fini_t(cache->index.allocator, &cache->records, ecs_table_cache_elem_t);
    ecs_map_fini(&cache->index);
}

void ecs_table_cache_insert(
    ecs_table_cache_t *cache,
    const ecs_table_t *table,
    ecs_table_cache_hdr_t *result)
{
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(ecs_table_cache_get(cache, table) == NULL,
        ECS_INTERNAL_ERROR, NULL);
    ecs_assert(result != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(!ecs_map_is_init(&cache->index) ||
        ecs_map_count(&cache->index) == ecs_vec_count(&cache->records),
        ECS_INTERNAL_ERROR, NULL);

    result->cr = (ecs_component_record_t*)cache;
    result->table = ECS_CONST_CAST(ecs_table_t*, table);

    int32_t index = ecs_vec_count(&cache->records), count = index + 1;
    ecs_vec_append_t(
        cache->index.allocator, &cache->records, ecs_table_cache_elem_t);
    ecs_table_cache_elem_t *records = ecs_vec_first_t(
        &cache->records, ecs_table_cache_elem_t);

    if (!(table->flags & (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled))) {
        flecs_table_cache_move(records, index, cache->queryable_count);
        index = cache->queryable_count ++;
    }

    ecs_table_record_t *tr = (ecs_table_record_t*)result;
    flecs_table_cache_set(records, index, (ecs_table_cache_elem_t){
        .table = ECS_CONST_CAST(ecs_table_t*, table),
        .tr = tr,
        .column = tr->column,
        .index = tr->index,
        .count = tr->count
    });

    if (ecs_map_is_init(&cache->index)) {
        ecs_map_insert_ptr(&cache->index, table->id, tr);
    } else if (count > FLECS_TABLE_CACHE_INDEX_THRESHOLD) {
        ecs_map_init(&cache->index, cache->index.allocator);
        int32_t i;
        for (i = 0; i < count; i ++) {
            ecs_map_insert_ptr(
                &cache->index, records[i].table->id, records[i].tr);
        }
    }
}

void* ecs_table_cache_get(
    const ecs_table_cache_t *cache,
    const ecs_table_t *table)
{
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    if (ecs_map_is_init(&cache->index)) {
        return ecs_map_get_ptr(&cache->index, table->id);
    }

    int32_t i, count = ecs_vec_count(&cache->records);
    const ecs_table_cache_elem_t *records = ecs_vec_first_t(
        ECS_CONST_CAST(ecs_vec_t*, &cache->records), ecs_table_cache_elem_t);
    for (i = 0; i < count; i ++) {
        if (records[i].table == table) {
            return records[i].tr;
        }
    }

    return NULL;
}

int32_t flecs_table_cache_index(
    const ecs_table_cache_t *cache,
    const ecs_table_record_t *tr)
{
    const ecs_table_cache_elem_t *records = cache->records.array;
    int32_t index = tr->cache_index, count = ecs_vec_count(&cache->records);
    while (count > UINT16_MAX + 1 && records[index].tr != tr) {
        index += UINT16_MAX + 1;
        ecs_assert(index < count, ECS_INTERNAL_ERROR, NULL);
    }

    ecs_assert(records[index].tr == tr, ECS_INTERNAL_ERROR, NULL);

    return index;
}

void* ecs_table_cache_remove(
    ecs_table_cache_t *cache,
    uint64_t table_id,
    ecs_table_cache_hdr_t *elem)
{
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(elem != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(elem->cr == (ecs_component_record_t*)cache,
        ECS_INTERNAL_ERROR, NULL);
    ecs_assert(!ecs_map_is_init(&cache->index) ||
        ecs_map_count(&cache->index) == ecs_vec_count(&cache->records),
        ECS_INTERNAL_ERROR, NULL);

    int32_t last = ecs_vec_count(&cache->records) - 1;
    ecs_table_cache_elem_t *records = ecs_vec_first_t(
        &cache->records, ecs_table_cache_elem_t);

    int32_t index = flecs_table_cache_index(cache, (ecs_table_record_t*)elem);

    if (ecs_map_is_init(&cache->index)) {
        ecs_map_remove(&cache->index, table_id);
    }

    if (index < cache->queryable_count) {
        cache->queryable_count --;
        flecs_table_cache_move(records, index, cache->queryable_count);
        index = cache->queryable_count;
    }

    flecs_table_cache_move(records, index, last);
    ecs_vec_remove_last(&cache->records);

    return elem;
}

static bool flecs_table_cache_iter_init(
    const ecs_table_cache_t *cache,
    ecs_table_cache_iter_t *out,
    ecs_flags32_t empty_flags,
    int32_t count)
{
    ecs_assert(cache != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(out != NULL, ECS_INTERNAL_ERROR, NULL);
    out->elems = ecs_vec_first_t(
        ECS_CONST_CAST(ecs_vec_t*, &cache->records),
        ecs_table_cache_elem_t);
    out->remaining = count;
    out->cur = NULL;
    out->flags = empty_flags;
    return count != 0;
}

bool flecs_table_cache_iter(
    const ecs_table_cache_t *cache,
    ecs_table_cache_iter_t *out,
    ecs_flags32_t empty_flags)
{
    return flecs_table_cache_iter_init(cache, out, empty_flags,
        ecs_vec_count(&cache->records));
}

bool flecs_table_cache_queryable_iter(
    const ecs_table_cache_t *cache,
    ecs_table_cache_iter_t *out,
    ecs_flags32_t empty_flags)
{
    return flecs_table_cache_iter_init(cache, out, empty_flags,
        cache->queryable_count);
}

const ecs_table_cache_elem_t* flecs_table_cache_next(
    ecs_table_cache_iter_t *it)
{
    ecs_flags32_t flags = it->flags;

    while (it->remaining > 0) {
        const ecs_table_cache_elem_t *next = it->elems;
        it->elems ++;
        it->remaining --;

        if (next->table->flags & flags) {
            it->cur = next;
            return next;
        }
    }

    it->cur = NULL;
    return NULL;
}
