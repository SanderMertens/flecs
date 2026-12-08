/**
 * @file addons/stats/stats.h
 * @brief Internal functions/types for stats addon.
 */

#ifndef FLECS_STATS_PRIVATE_H
#define FLECS_STATS_PRIVATE_H

#include "../../private_api.h"

typedef struct {
    /* Statistics API interface */
    void (*copy_last)(void *stats, void *src);
    void (*get)(ecs_world_t *world, ecs_entity_t res, void *stats);
    void (*reduce)(void *stats, void *src);
    void (*reduce_last)(void *stats, void *last, int32_t reduce_count);
    void (*repeat_last)(void* stats);
    void (*fini)(void *stats);

    /* Size of statistics type */
    ecs_size_t stats_size;

    /* Offset of ring buffer position in statistics type */
    ecs_size_t t_offset;

    /* Id of component that contains the statistics */
    ecs_entity_t monitor_component_id;

    /* Id of component used to query for monitored resources (optional) */
    ecs_id_t query_component_id;

    /* Is the stats object inlined or a pointer */
    bool is_pointer;
} ecs_stats_api_t;

#define FLECS_STATS_API_FORWARD(name)\
    static void flecs_##name##_stats_copy_last(void *stats, void *src) {\
        ecs_##name##_stats_copy_last(stats, src);\
    }\
    static void flecs_##name##_stats_reduce(void *stats, void *src) {\
        ecs_##name##_stats_reduce(stats, src);\
    }\
    static void flecs_##name##_stats_reduce_last(\
        void *stats, void *last, int32_t reduce_count)\
    {\
        ecs_##name##_stats_reduce_last(stats, last, reduce_count);\
    }\
    static void flecs_##name##_stats_repeat_last(void *stats) {\
        ecs_##name##_stats_repeat_last(stats);\
    }

void flecs_stats_map_fini(
    ecs_map_t *stats,
    void (*fini)(void *stats));

void flecs_stats_api_import(
    ecs_world_t *world,
    ecs_stats_api_t *api);

void FlecsWorldSummaryImport(
    ecs_world_t *world);

void FlecsWorldMonitorImport(
    ecs_world_t *world);

void FlecsSystemMonitorImport(
    ecs_world_t *world);

void FlecsPipelineMonitorImport(
    ecs_world_t *world);

void flecs_stats_memory_register_reflection(
    ecs_world_t *world);

#endif
