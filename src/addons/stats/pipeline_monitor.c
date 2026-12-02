/**
 * @file addons/stats/pipeline_monitor.c
 * @brief Stats addon pipeline monitor.
 */

#include "flecs.h"

#ifdef FLECS_STATS

#include "stats.h"
#include "../pipeline/pipeline.h"

ECS_COMPONENT_DECLARE(EcsPipelineStats);

static void flecs_pipeline_stats_fini(
    void *stats) 
{
    ecs_pipeline_stats_fini(stats);
}

static ECS_CTOR(EcsPipelineStats, ptr, {
    ecs_os_zeromem(ptr);
    ecs_map_init(&ptr->stats, NULL);
})

static ECS_COPY(EcsPipelineStats, dst, src, {
    (void)dst;
    (void)src;
    ecs_abort(ECS_INVALID_OPERATION, "cannot copy pipeline stats component");
})

static ECS_MOVE(EcsPipelineStats, dst, src, {
    flecs_stats_map_fini(&dst->stats, flecs_pipeline_stats_fini);
    ecs_os_memcpy_t(dst, src, EcsPipelineStats);
    ecs_os_zeromem(src);
})

static ECS_DTOR(EcsPipelineStats, ptr, {
    flecs_stats_map_fini(&ptr->stats, flecs_pipeline_stats_fini);
})

FLECS_STATS_API_FORWARD(pipeline)

static void flecs_pipeline_stats_get(
    ecs_world_t *world, 
    ecs_entity_t res, 
    void *stats) 
{
    ecs_pipeline_stats_get(world, res, stats);
}

void FlecsPipelineMonitorImport(
    ecs_world_t *world)
{
    ECS_COMPONENT_DEFINE(world, EcsPipelineStats);

    ecs_set_hooks(world, EcsPipelineStats, {
        .ctor = ecs_ctor(EcsPipelineStats),
        .copy = ecs_copy(EcsPipelineStats),
        .move = ecs_move(EcsPipelineStats),
        .dtor = ecs_dtor(EcsPipelineStats)
    });

    ecs_stats_api_t api = {
        .copy_last = flecs_pipeline_stats_copy_last,
        .get = flecs_pipeline_stats_get,
        .reduce = flecs_pipeline_stats_reduce,
        .reduce_last = flecs_pipeline_stats_reduce_last,
        .repeat_last = flecs_pipeline_stats_repeat_last,
        .fini = flecs_pipeline_stats_fini,
        .stats_size = ECS_SIZEOF(ecs_pipeline_stats_t),
        .t_offset = ECS_CAST(ecs_size_t, offsetof(ecs_pipeline_stats_t, t)),
        .monitor_component_id = ecs_id(EcsPipelineStats),
        .query_component_id = ecs_id(EcsPipeline)
    };

    flecs_stats_api_import(world, &api);
}

#endif
