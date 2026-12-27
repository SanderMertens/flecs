/**
 * @file query/engine/trav_down_cache.c
 * @brief Down traversal cache.
 */

#include "../../private_api.h"

#ifdef FLECS_QUERY_PLANS

static void flecs_trav_entity_down_isa(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    ecs_entity_t entity,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty);

static void flecs_trav_entity_down(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    ecs_component_record_t *cr_trav,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty);

static ecs_trav_down_t* flecs_trav_table_down(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    const ecs_table_range_t *range,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty)
{
    ecs_table_t *table = range->table;
    ecs_assert(table->id != 0, ECS_INTERNAL_ERROR, NULL);

    if (!table->_->traversable_count) {
        return dst;
    }

    ecs_assert(cr_with != NULL, ECS_INTERNAL_ERROR, NULL);

    const ecs_entity_t *entities = ecs_table_entities(table);
    int32_t i = range->offset, end = i + range->count;
    int32_t traversable = table->_->traversable_count;
    for (; i < end; i ++) {
        ecs_entity_t entity = entities[i];
        ecs_record_t *record = flecs_entities_get(world, entity);
        uint32_t flags = ECS_RECORD_TO_ROW_FLAGS(record->row);
        if (flags & EcsEntityIsTraversable) {
            end = -- traversable ? end : i;
            ecs_component_record_t *cr_trav = flecs_components_get(world, 
                ecs_pair(trav, entity));
            if (!cr_trav || ((cr_with->flags & EcsIdDontFragment) &&
                flecs_sparse_has(cr_with->sparse, entity)))
            {
                continue;
            }

            flecs_trav_entity_down(world, a, cache, dst, 
                trav, cr_trav, cr_with, self, empty);
        }
    }

    return dst;
}

static void flecs_trav_entity_down_isa(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    ecs_entity_t entity,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty)
{
    if (trav == EcsIsA || !world->cr_isa_wildcard) {
        return;
    }

    ecs_component_record_t *cr_isa = flecs_components_get(
        world, ecs_pair(EcsIsA, entity));
    if (!cr_isa) {
        return;
    }

    ecs_component_record_t *cr_trav_wc = flecs_components_get(
        world, ecs_pair(trav, EcsWildcard));

    ecs_table_cache_iter_t it;
    if (flecs_table_cache_iter(&cr_isa->cache, &it, EcsTableNotEmpty)) {
        const ecs_table_cache_elem_t *elem;
        while ((elem = flecs_table_cache_next(&it))) {
            ecs_table_t *table = elem->table;
            if (!table->_->traversable_count) {
                continue;
            }

            if (ecs_table_has_id(world, table, cr_with->id)) {
                /* Table owns component */
                continue;
            }

            const ecs_table_record_t *tr = flecs_component_get_table(
                cr_trav_wc, table);
            bool trav_reachable = tr && ecs_search_relation(world, table, 
                tr->index, cr_with->id, trav, EcsUp, NULL, NULL, NULL) != -1;

            const ecs_entity_t *entities = ecs_table_entities(table);
            int32_t i, count = ecs_table_count(table);
            int32_t traversable = table->_->traversable_count;
            for (i = 0; i < count; i ++) {
                ecs_entity_t e = entities[i];
                ecs_record_t *record = flecs_entities_get(world, e);
                uint32_t flags = ECS_RECORD_TO_ROW_FLAGS(record->row);
                if (flags & EcsEntityIsTraversable) {
                    count = -- traversable ? count : i;
                    ecs_component_record_t *cr_trav = flecs_components_get(world, 
                        ecs_pair(trav, e));
                    if (cr_trav && !trav_reachable) {
                        flecs_trav_entity_down(world, a, cache, dst, trav,
                            cr_trav, cr_with, self, empty);
                    }

                    flecs_trav_entity_down_isa(world, a, cache, dst, trav, e, 
                        cr_with, self, empty);
                }
            }
        }
    }
}

static void flecs_trav_entity_down_iter_children(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    ecs_component_record_t *cr_trav,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty)
{
    (void)cache;
    (void)trav;

    ecs_vec_t *children = &cr_trav->pair->ordered_children;
    int32_t i, count = ecs_vec_count(children);
    ecs_entity_t *elems = ecs_vec_first(children);
    ecs_trav_down_elem_t *prev = NULL;
    ecs_table_range_t range = {0};
    bool leaf = false, skip = false;

    for (i = 0; i < count; i += range.count) {
        ecs_table_t *table = range.table;
        range = flecs_range_from_entities(world, &elems[i], count - i);

        /* Check if table has the component */
        if (range.table != table) {
            leaf = (self || range.table->_->traversable_count) &&
                (flecs_component_get_table(cr_with, range.table) != NULL ||
                    (cr_with->id == ecs_childof(EcsWildcard) &&
                        (range.table->flags & EcsTableHasParent)));
            skip = (self && leaf) ||
                (empty && !(range.table->flags & EcsTableHasParent));
        }

        if (skip) {
            continue;
        }

        if (prev && prev->range.table == range.table &&
            (prev->range.offset + prev->range.count) == range.offset)
        {
            prev->range.count += range.count;
        } else {
            prev = ecs_vec_append_t(a, &dst->elems, ecs_trav_down_elem_t);
            prev->range = range;
            prev->leaf = leaf;
        }
    }
}

static void flecs_trav_entity_down_iter_tables(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    ecs_component_record_t *cr_trav,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty)
{
    (void)cache;

    ecs_table_cache_iter_t it;
    bool result;
    if (empty) {
        result = flecs_table_cache_iter(&cr_trav->cache, &it, EcsTableEmpty|EcsTableNotEmpty);
    } else {
        result = flecs_table_cache_iter(&cr_trav->cache, &it, EcsTableNotEmpty);
    }

    if (result) {
        const ecs_table_cache_elem_t *celem;
        while ((celem = flecs_table_cache_next(&it))) {
            ecs_table_record_t *tr = celem->tr;
            ecs_assert(tr->count == 1, ECS_INTERNAL_ERROR, NULL);
            ecs_table_t *table = celem->table;
            bool leaf = (self || table->_->traversable_count) &&
                flecs_component_get_table(cr_with, table) != NULL;
            if (self && leaf) {
                continue;
            }

            /* If record is not the first instance of (trav, *), don't add it
             * to the cache. */
            int32_t index = celem->index;
            if (index) {
                ecs_id_t id = table->type.array[index - 1];
                if (ECS_IS_PAIR(id) && ECS_PAIR_FIRST(id) == trav) {
                    int32_t col = ecs_search_relation(world, table, 0, 
                        cr_with->id, trav, EcsUp, NULL, NULL, &tr);
                    ecs_assert(col >= 0, ECS_INTERNAL_ERROR, NULL);

                    if (col != index) {
                        /* First relationship through which the id is 
                         * reachable is not the current one, so skip. */
                        continue;
                    }
                }
            }

            ecs_trav_down_elem_t *elem = ecs_vec_append_t(
                a, &dst->elems, ecs_trav_down_elem_t);
            elem->range.table = table;
            elem->range.offset = 0;
            elem->range.count = ecs_table_count(table);
            elem->leaf = leaf;
        }
    }
}

static void flecs_trav_entity_down(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache,
    ecs_trav_down_t *dst,
    ecs_entity_t trav,
    ecs_component_record_t *cr_trav,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty)
{
    ecs_assert(dst != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr_with != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr_trav != NULL, ECS_INTERNAL_ERROR, NULL);

    int32_t first = ecs_vec_count(&dst->elems);

    if (cr_trav->flags & EcsIdOrderedChildren) {
        flecs_trav_entity_down_iter_children(
            world, a, cache, dst, trav, cr_trav, cr_with, self, empty);
    }

    if (empty || !(cr_trav->flags & EcsIdOrderedChildren)) {
        flecs_trav_entity_down_iter_tables(
            world, a, cache, dst, trav, cr_trav, cr_with, self, empty);
    }

    /* Breadth first walk */
    int32_t t, last = ecs_vec_count(&dst->elems);
    for (t = first; t < last; t ++) {
        ecs_trav_down_elem_t *elem = ecs_vec_get_t(
            &dst->elems, ecs_trav_down_elem_t, t);
        if (!elem->leaf) {
            flecs_trav_table_down(world, a, cache, dst, trav,
                &elem->range, cr_with, self, empty);
        }
    }
}

ecs_trav_down_t* flecs_query_get_down_cache(
    const ecs_query_run_ctx_t *ctx,
    ecs_trav_up_cache_t *cache,
    ecs_entity_t trav,
    ecs_entity_t e,
    ecs_component_record_t *cr_with,
    bool self,
    bool empty)
{
    ecs_world_t *world = ctx->it->world;
    ecs_assert(cache->dir != EcsTravUp, ECS_INTERNAL_ERROR, NULL);
    cache->dir = EcsTravDown;

    ecs_allocator_t *a = flecs_query_get_allocator(ctx->it);

    ecs_trav_down_t *result = &cache->down;
    ecs_vec_init_if_t(&result->elems, ecs_trav_down_elem_t);
    ecs_vec_clear(&result->elems);

    ecs_component_record_t *cr_trav = flecs_components_get(world, ecs_pair(trav, e));
    if (!cr_trav) {
        if (trav != EcsIsA) {
            if (cr_with->flags & EcsIdOnInstantiateInherit) {
                flecs_trav_entity_down_isa(
                    world, a, cache, result, trav, e, cr_with, self, empty);
            }

        }

        return result;
    }

    /* Cover IsA -> trav paths. If a parent inherits a component, then children
     * of that parent should find the component through up traversal. */
    if (cr_with->flags & EcsIdOnInstantiateInherit) {
        flecs_trav_entity_down_isa(
            world, a, cache, result, trav, e, cr_with, self, empty);
    }

    flecs_trav_entity_down(
        world, a, cache, result, trav, cr_trav, cr_with, self, empty);

    return result;
}

void flecs_query_down_cache_fini(
    ecs_allocator_t *a,
    ecs_trav_up_cache_t *cache)
{
    ecs_vec_fini_t(a, &cache->down.elems, ecs_trav_down_elem_t);
}

#endif // FLECS_QUERY_PLANS
