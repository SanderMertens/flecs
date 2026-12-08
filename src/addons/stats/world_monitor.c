/**
 * @file addons/stats/world_monitor.c
 * @brief Stats addon world monitor.
 */

#include "flecs.h"

#ifdef FLECS_STATS

#include "stats.h"

ECS_COMPONENT_DECLARE(EcsWorldStats);

static ECS_CTOR(EcsWorldStats, ptr, {
    ecs_os_zeromem(ptr);
    ptr->stats = ecs_os_calloc_t(ecs_world_stats_t);
})

static ECS_COPY(EcsWorldStats, dst, src, {
    ecs_os_free(dst->stats);
    ecs_os_memcpy_t(dst, src, EcsWorldStats);
    dst->stats = ecs_os_calloc_t(ecs_world_stats_t);
    ecs_os_memcpy_t(dst->stats, src->stats, ecs_world_stats_t);
})

static ECS_MOVE(EcsWorldStats, dst, src, {
    ecs_os_free(dst->stats);
    ecs_os_memcpy_t(dst, src, EcsWorldStats);
    src->stats = NULL;
})

static ECS_DTOR(EcsWorldStats, ptr, {
    ecs_os_free(ptr->stats);
    ptr->stats = NULL;
})

FLECS_STATS_API_FORWARD(world)

static void flecs_world_stats_get(
    ecs_world_t *world, 
    ecs_entity_t res, 
    void *stats)
{
    (void)res;
    ecs_world_stats_get(world, stats);
}

void FlecsWorldMonitorImport(
    ecs_world_t *world) 
{
    ECS_COMPONENT_DEFINE(world, EcsWorldStats);

    ecs_set_hooks(world, EcsWorldStats, {
        .ctor = ecs_ctor(EcsWorldStats),
        .copy = ecs_copy(EcsWorldStats),
        .move = ecs_move(EcsWorldStats),
        .dtor = ecs_dtor(EcsWorldStats)
    });

    ecs_stats_api_t api = {
        .copy_last = flecs_world_stats_copy_last,
        .get = flecs_world_stats_get,
        .reduce = flecs_world_stats_reduce,
        .reduce_last = flecs_world_stats_reduce_last,
        .repeat_last = flecs_world_stats_repeat_last,
        .stats_size = ECS_SIZEOF(ecs_world_stats_t),
        .monitor_component_id = ecs_id(EcsWorldStats),
        .is_pointer = true
    };

    flecs_stats_api_import(world, &api);
}

#endif
