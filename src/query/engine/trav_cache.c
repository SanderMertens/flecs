/**
 * @file query/engine/trav_cache.c
 * @brief Cache that stores the result of graph traversal.
 */

#include "../../private_api.h"

#ifdef FLECS_QUERY_PLANS

static void flecs_query_build_down_cache(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_cache_t *cache,
    ecs_entity_t trav,
    ecs_entity_t entity)
{
    ecs_map_t visited;
    ecs_vec_t stack;
    ecs_map_init(&visited, a);
    ecs_vec_init_t(a, &stack, ecs_entity_t, 0);
    ecs_vec_append_t(a, &stack, ecs_entity_t)[0] = entity;

    while (ecs_vec_count(&stack)) {
        entity = ecs_vec_last_t(&stack, ecs_entity_t)[0];
        ecs_vec_remove_last(&stack);
        ecs_map_val_t *v = ecs_map_ensure(&visited, entity);
        ecs_component_record_t *cr = flecs_components_get(
            world, ecs_pair(trav, entity));
        if (v[0] || !cr) {
            continue;
        }

        v[0] = 1;
        ecs_vec_append_t(a, &cache->entities, ecs_trav_elem_t)[0] =
            (ecs_trav_elem_t){ .entity = entity, .cr = cr };

        int32_t first = ecs_vec_count(&stack);
        const ecs_table_cache_elem_t *celem;
        ecs_table_cache_iter_t it;
        flecs_table_cache_iter(&cr->cache, &it, EcsTableNotEmpty);
        while ((celem = flecs_table_cache_next(&it))) {
            ecs_table_t *table = celem->table;
            int32_t i, count = table->_->traversable_count ?
                ecs_table_count(table) : 0;
            const ecs_entity_t *entities = ecs_table_entities(table);
            for (i = 0; i < count; i ++) {
                ecs_record_t *r = flecs_entities_get(world, entities[i]);
                if (r->row & EcsEntityIsTraversable) {
                    ecs_vec_append_t(a, &stack, ecs_entity_t)[0] = entities[i];
                }
            }
        }

        ecs_entity_t *s = ecs_vec_first(&stack);
        int32_t last = ecs_vec_count(&stack) - 1;
        for (; first < last; first ++, last --) {
            entity = s[first];
            s[first] = s[last];
            s[last] = entity;
        }
    }

    ecs_vec_fini_t(a, &stack, ecs_entity_t);
    ecs_map_fini(&visited);
}

static void flecs_query_build_up_cache(
    ecs_world_t *world,
    ecs_allocator_t *a,
    ecs_trav_cache_t *cache,
    ecs_table_t *table,
    const ecs_table_record_t *tr)
{
    ecs_map_t on_path;
    ecs_vec_t stack;
    ecs_map_init(&on_path, a);
    ecs_vec_init_t(a, &stack, ecs_trav_elem_t, 0);

    do {
        int32_t i = tr ? tr->index + tr->count - 1 : -1;
        for (; tr && i >= tr->index; i --) {
            ecs_trav_elem_t *el = ecs_vec_append_t(a, &stack, ecs_trav_elem_t);
            el->entity = ecs_pair_second(world, table->type.array[i]);
            el->tr = &table->_->records[i];
            el->cr = NULL;
        }

        if (!ecs_vec_count(&stack)) {
            break;
        }

        ecs_trav_elem_t el = ecs_vec_last_t(&stack, ecs_trav_elem_t)[0];
        ecs_vec_remove_last(&stack);
        ecs_map_val_t *v = ecs_map_ensure(&on_path, el.entity);
        tr = NULL;
        if (!el.tr) {
            ecs_map_remove(&on_path, el.entity);
        } else if (!v[0]) {
            v[0] = 1;
            ecs_vec_append_t(a, &cache->entities, ecs_trav_elem_t)[0] = el;
            ecs_vec_append_t(a, &stack, ecs_trav_elem_t)[0] =
                (ecs_trav_elem_t){ .entity = el.entity };
            table = flecs_entities_get_any(world, el.entity)->table;
            tr = table ? flecs_component_get_table(cache->cr, table) : NULL;
        }
    } while (true);

    ecs_vec_fini_t(a, &stack, ecs_trav_elem_t);
    ecs_map_fini(&on_path);
}

void flecs_query_trav_cache_fini(
    ecs_allocator_t *a,
    ecs_trav_cache_t *cache)
{
    ecs_vec_fini_t(a, &cache->entities, ecs_trav_elem_t);
}

void flecs_query_get_trav_down_cache(
    const ecs_query_run_ctx_t *ctx,
    ecs_trav_cache_t *cache,
    ecs_entity_t trav,
    ecs_entity_t entity)
{
    if (cache->id != ecs_pair(trav, entity) || cache->up) {
        ecs_world_t *world = ctx->it->world;
        ecs_allocator_t *a = flecs_query_get_allocator(ctx->it);
        ecs_vec_reset_t(a, &cache->entities, ecs_trav_elem_t);
        flecs_query_build_down_cache(world, a, cache, trav, entity);
        cache->id = ecs_pair(trav, entity);
        cache->up = false;
    }
}

void flecs_query_get_trav_up_cache(
    const ecs_query_run_ctx_t *ctx,
    ecs_trav_cache_t *cache,
    ecs_entity_t trav,
    ecs_table_t *table)
{
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_world_t *world = ctx->it->world;
    ecs_allocator_t *a = flecs_query_get_allocator(ctx->it);

    ecs_component_record_t *cr = cache->cr;
    if (!cr || cr->id != ecs_pair(trav, EcsWildcard)) {
        cr = cache->cr = flecs_components_get(world, 
            ecs_pair(trav, EcsWildcard));
        if (!cr) {
            ecs_vec_reset_t(a, &cache->entities, ecs_trav_elem_t);
            return;
        }
    }

    const ecs_table_record_t *tr = flecs_component_get_table(cr, table);
    if (!tr) {
        ecs_vec_reset_t(a, &cache->entities, ecs_trav_elem_t);
        return;
    }

    ecs_id_t id = table->type.array[tr->index];

    if (cache->id != id || !cache->up) {
        ecs_vec_reset_t(a, &cache->entities, ecs_trav_elem_t);
        flecs_query_build_up_cache(world, a, cache, table, tr);
        cache->id = id;
        cache->up = true;
    }
}

#endif // FLECS_QUERY_PLANS
