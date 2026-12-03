#include <addons.h>

#define test_delta(prev, cur, field, value)\
    test_int(value, (cur)->field - (prev)->field);\
    (prev)->field = (cur)->field

void Stats_get_world_stats(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_stats_t stats = {0};
    ecs_world_stats_get(world, &stats);

    test_int(stats.t, 1);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_before_progress_mini_world(void) {
    ecs_world_t *world = ecs_mini();

    ECS_IMPORT(world, FlecsPipeline);

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), false);

    test_assert(ecs_vec_count(&stats.systems) == 0);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_before_progress(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    test_assert(ecs_vec_count(&stats.systems) == 0);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_after_progress_no_systems(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_progress(world, 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    test_int(ecs_vec_count(&stats.systems), 2);
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[0], ecs_lookup(world, "flecs.script.ProgressTasks"));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[1], 0); /* merge */

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

static void FooSys(ecs_iter_t *it) { }
static void BarSys(ecs_iter_t *it) { }

void Stats_get_pipeline_stats_after_progress_1_system(void) {
    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, FooSys, EcsOnUpdate, 0);

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_progress(world, 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    test_int(ecs_vec_count(&stats.systems), 4);
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[0], ecs_lookup(world, "flecs.script.ProgressTasks"));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[1], 0); /* merge */
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[2], ecs_id(FooSys));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[3], 0); /* merge */

    ecs_progress(world, 0);

    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_after_progress_1_inactive_system(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_SYSTEM(world, FooSys, EcsOnUpdate, Position); // no matching entities

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_progress(world, 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    test_int(ecs_vec_count(&stats.systems), 2);
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[0], ecs_lookup(world, "flecs.script.ProgressTasks"));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[1], 0); /* merge */

    ecs_progress(world, 0);

    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_after_progress_2_systems(void) {
    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, FooSys, EcsOnUpdate, 0);
    ECS_SYSTEM(world, BarSys, EcsOnUpdate, 0);

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_progress(world, 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    test_int(ecs_vec_count(&stats.systems), 5);
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[0], ecs_lookup(world, "flecs.script.ProgressTasks"));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[1], 0); /* merge */
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[2], ecs_id(FooSys));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[3], ecs_id(BarSys));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[4], 0); /* merge */

    ecs_progress(world, 0);

    ecs_run(world, ecs_id(BarSys), 0, 0);

    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_after_progress_2_systems_one_merge(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    
    ecs_new_w(world, Position); // Make sure systems are active

    ECS_SYSTEM(world, FooSys, EcsOnUpdate, [out] Position());
    ECS_SYSTEM(world, BarSys, EcsOnUpdate, Position);

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_progress(world, 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    test_int(ecs_vec_count(&stats.systems), 6);
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[0], ecs_lookup(world, "flecs.script.ProgressTasks"));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[1], 0); /* merge */
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[2], ecs_id(FooSys));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[3], 0); /* merge */
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[4], ecs_id(BarSys));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[5], 0); /* merge */

    ecs_progress(world, 0);

    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_w_task_system(void) {
    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, FooSys, EcsOnUpdate, 0);

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    test_assert(pipeline != 0);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);
    test_int(ecs_vec_count(&stats.systems), 0);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_entity_count(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_stats_t stats = {0};
    ecs_world_stats_get(world, &stats);

    float count;
    float prev = count = stats.entities.count.gauge.avg[stats.t];
    test_assert(count != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_world_stats_get(world, &stats);
    count = stats.entities.count.gauge.avg[stats.t];
    test_int(count - prev, 1);

    ecs_delete(world, e);

    prev = count;
    ecs_world_stats_get(world, &stats);
    count = stats.entities.count.gauge.avg[stats.t];
    test_int(count - prev, -1);

    ecs_fini(world);
}

void Stats_get_not_alive_entity_count(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_stats_t stats = {0};
    ecs_world_stats_get(world, &stats);

    float count;
    float prev = count = stats.entities.not_alive_count.gauge.avg[stats.t];
    test_int(count, 0);

    ecs_entity_t e = ecs_new(world);

    prev = count;
    ecs_world_stats_get(world, &stats);
    count = stats.entities.not_alive_count.gauge.avg[stats.t];
    test_int(count - prev, 0);

    ecs_delete(world, e);

    prev = count;
    ecs_world_stats_get(world, &stats);
    count = stats.entities.not_alive_count.gauge.avg[stats.t];
    test_int(count - prev, 1);

    ecs_fini(world);
}

void Stats_progress_stats_systems(void) {
    ecs_world_t *world = ecs_mini();

    ECS_IMPORT(world, FlecsStats);

    for (int i = 0; i < 60 * 60; i ++) {
        ecs_progress(world, 0.016);
    }

    test_assert(true); // used to catch memory leaks

    ecs_fini(world);
}

static void SleepSys(ecs_iter_t *it) {
    bool *do_sleep = it->ctx;
    if (do_sleep && !do_sleep[0]) {
        return;
    }

    ecs_time_t start = {0};
    ecs_time_measure(&start);
    double elapsed = 0;
    do {
        ecs_os_sleep(0, 1000 * 1000);
        ecs_time_t t = start;
        elapsed = ecs_time_measure(&t);
    } while (elapsed < 0.0101);
}

void Stats_system_time_spent_w_threads(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t sys = ecs_system(world, {
        .entity = ecs_entity(world, { .name = "SleepSys" }),
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position) }},
        .callback = SleepSys,
        .multi_threaded = true
    });

    for (int i = 0; i < 100; i ++) {
        ecs_insert(world, ecs_value(Position, {10, 20}));
    }

    ecs_set_threads(world, 4);
    ecs_measure_system_time(world, true);

    ecs_progress(world, 0);

    const ecs_system_t *sys_data = ecs_system_get(world, sys);
    test_assert(sys_data != NULL);
    test_int(ecs_vec_count(&sys_data->time_spent), 4);
    for (int i = 0; i < 4; i ++) {
        test_assert(ecs_vec_get_t(&sys_data->time_spent, ecs_ftime_t, i)[0] 
            >= 0.0099);
    }

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_assert(info->system_time_total >= 0.0099);

    ecs_system_stats_t stats = {0};
    test_bool(true, ecs_system_stats_get(world, sys, &stats));
    int32_t t = stats.query.t;
    test_assert(stats.time_spent.gauge.min[t] >= 0.0099);
    test_assert(stats.time_spent.gauge.avg[t] >= stats.time_spent.gauge.min[t]);
    test_assert(stats.time_spent.gauge.max[t] >= stats.time_spent.gauge.avg[t]);

    ecs_fini(world);
}

void Stats_system_time_spent_single_threaded_w_threads(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t sys = ecs_system(world, {
        .entity = ecs_entity(world, { .name = "SleepSys" }),
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position) }},
        .callback = SleepSys
    });

    ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_set_threads(world, 4);
    ecs_measure_system_time(world, true);

    ecs_progress(world, 0);

    const ecs_system_t *sys_data = ecs_system_get(world, sys);
    test_assert(sys_data != NULL);
    test_int(ecs_vec_count(&sys_data->time_spent), 4);
    test_assert(ecs_vec_get_t(&sys_data->time_spent, ecs_ftime_t, 0)[0] 
        >= 0.0099);
    for (int i = 1; i < 4; i ++) {
        test_assert(ecs_vec_get_t(&sys_data->time_spent, ecs_ftime_t, i)[0] 
            == 0);
    }

    ecs_system_stats_t stats = {0};
    test_bool(true, ecs_system_stats_get(world, sys, &stats));
    int32_t t = stats.query.t;
    test_assert(stats.time_spent.gauge.min[t] >= 0.0099);
    test_assert(stats.time_spent.gauge.avg[t] == stats.time_spent.gauge.min[t]);
    test_assert(stats.time_spent.gauge.max[t] == stats.time_spent.gauge.min[t]);

    ecs_fini(world);
}

void Stats_system_time_spent_reset_each_frame(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    bool do_sleep = true;

    ecs_entity_t sys = ecs_system(world, {
        .entity = ecs_entity(world, { .name = "SleepSys" }),
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position) }},
        .callback = SleepSys,
        .ctx = &do_sleep
    });

    ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_measure_system_time(world, true);

    ecs_progress(world, 0);

    const ecs_system_t *sys_data = ecs_system_get(world, sys);
    test_assert(sys_data != NULL);
    test_int(ecs_vec_count(&sys_data->time_spent), 1);
    test_assert(ecs_vec_get_t(&sys_data->time_spent, ecs_ftime_t, 0)[0] 
        >= 0.0099);

    do_sleep = false;
    ecs_progress(world, 0);

    test_int(ecs_vec_count(&sys_data->time_spent), 1);
    test_assert(ecs_vec_get_t(&sys_data->time_spent, ecs_ftime_t, 0)[0] 
        < 0.0099);

    ecs_fini(world);
}

void Stats_system_time_spent_change_threads(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t sys = ecs_system(world, {
        .entity = ecs_entity(world, { .name = "SleepSys" }),
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position) }},
        .callback = SleepSys,
        .multi_threaded = true
    });

    for (int i = 0; i < 100; i ++) {
        ecs_insert(world, ecs_value(Position, {10, 20}));
    }

    ecs_measure_system_time(world, true);

    const ecs_system_t *sys_data = ecs_system_get(world, sys);
    test_assert(sys_data != NULL);
    test_int(ecs_vec_count(&sys_data->time_spent), 1);

    ecs_set_threads(world, 4);
    ecs_progress(world, 0);
    test_int(ecs_vec_count(&sys_data->time_spent), 4);

    ecs_set_threads(world, 2);
    ecs_progress(world, 0);
    test_int(ecs_vec_count(&sys_data->time_spent), 2);
    for (int i = 0; i < 2; i ++) {
        test_assert(ecs_vec_get_t(&sys_data->time_spent, ecs_ftime_t, i)[0] 
            >= 0.0099);
    }

    ecs_fini(world);
}

void Stats_progress_stats_w_threads(void) {
    ecs_world_t *world = ecs_mini();

    ECS_IMPORT(world, FlecsStats);

    ecs_set_threads(world, 2);

    for (int i = 0; i < 60 * 2; i ++) {
        ecs_progress(world, 0.016);
    }

    test_assert(true); // used to catch memory leaks

    ecs_fini(world);
}

void Stats_get_pipeline_stats_after_disable_systems(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_new_w_pair(world, EcsDependsOn, EcsOnUpdate);
    ecs_system(world, { .entity = a, .callback = FooSys, .immediate = true });
    ecs_entity_t b = ecs_new_w_pair(world, EcsDependsOn, EcsOnUpdate);
    ecs_system(world, { .entity = b, .callback = BarSys });

    ecs_entity_t pipeline = ecs_get_pipeline(world);
    ecs_progress(world, 0);

    ecs_enable(world, a, false);
    ecs_enable(world, b, false);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);

    ecs_progress(world, 0);

    test_bool(ecs_pipeline_stats_get(world, pipeline, &stats), true);
    test_int(ecs_vec_count(&stats.systems), 2);
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[0], ecs_lookup(world, "flecs.script.ProgressTasks"));
    test_int(ecs_vec_get_t(&stats.systems, ecs_entity_t, 0)[1], 0);

    ecs_pipeline_stats_fini(&stats);

    ecs_fini(world);
}

void Stats_get_pipeline_stats_wo_state(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ecs_entity_t e = ecs_new_w(world, EcsPipeline);

    ecs_pipeline_stats_t stats = {0};
    test_bool(ecs_pipeline_stats_get(world, e, &stats), false);

    ecs_progress(world, 1);
    ecs_progress(world, 1);

    ecs_fini(world);
}

void Stats_monitor_w_huge_time_scale(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ecs_set_time_scale(world, 1e30);
    ecs_progress(world, 1);
    ecs_progress(world, 1);

    test_assert(ecs_get_world_info(world)->frame_count_total == 2);

    ecs_fini(world);
}

void Stats_set_invalid_frame_settings(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_set_target_fps(world, -1);
    ecs_set_time_scale(world, -1);

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_flt(info->target_fps, 0);
    test_flt(info->time_scale, 1);

    ecs_fini(world);
}

void Stats_instantiate_prefab_w_stats_components(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ecs_entity_t system_stats = ecs_lookup(world, "flecs.stats.SystemStats");
    ecs_entity_t pipeline_stats = ecs_lookup(world, "flecs.stats.PipelineStats");
    test_assert(system_stats != 0);
    test_assert(pipeline_stats != 0);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, p, system_stats);
    ecs_add_id(world, p, pipeline_stats);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_bool(false, ecs_has_id(world, i, system_stats));
    test_bool(false, ecs_has_id(world, i, pipeline_stats));

    ecs_fini(world);
}

void Stats_prune_stats_of_deleted_system(void) {
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsStats);

    ECS_SYSTEM(world, FooSys, EcsOnUpdate, 0);
    ecs_entity_t s = ecs_id(FooSys);

    for (int i = 0; i < 70; i ++) {
        ecs_progress(world, 1);
    }

    const EcsSystemStats *s1 = ecs_get_pair(
        world, EcsWorld, EcsSystemStats, EcsPeriod1s);
    const EcsSystemStats *s2 = ecs_get_pair(
        world, EcsWorld, EcsSystemStats, EcsPeriod1m);
    test_assert(s1 != NULL);
    test_assert(s2 != NULL);
    test_assert(ecs_map_get(&s1->stats, s) != NULL);
    test_assert(ecs_map_get(&s2->stats, s) != NULL);

    ecs_delete(world, s);

    for (int i = 0; i < 70; i ++) {
        ecs_progress(world, 1);
    }

    s1 = ecs_get_pair(world, EcsWorld, EcsSystemStats, EcsPeriod1s);
    s2 = ecs_get_pair(world, EcsWorld, EcsSystemStats, EcsPeriod1m);
    test_assert(ecs_map_get(&s1->stats, s) == NULL);
    test_assert(ecs_map_get(&s2->stats, s) == NULL);

    ecs_fini(world);
}
