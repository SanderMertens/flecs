#include <addons.h>

static ECS_COMPONENT_DECLARE(Position);
static ECS_DECLARE(Tag);

void MultiThread_setup(void) {
    ecs_log_set_level(-3);
}

static void set_worker_kind(ecs_world_t *world, int32_t thread_count) {
    const char *worker_kind = test_param("worker_kind");
    if (!worker_kind || !strcmp(worker_kind, "thread")) {
        ecs_set_threads(world, thread_count);
    } else if (!strcmp(worker_kind, "task")) {
        ecs_set_task_threads(world, thread_count);
    }
}

void Progress(ecs_iter_t *it) {
    Position *pos = ecs_field(it, Position, 0);
    int row;
    for (row = 0; row < it->count; row ++) {
        Position *p = &pos[row];
        p->x ++;
    }
}

static ecs_world_t* init_world(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position);

    ECS_SYSTEM(world, Progress, EcsOnUpdate, Position);

    ecs_system_update(world, Progress, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    return world;
}

void MultiThread_2_thread_10_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_2_thread_1_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 1, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

void MultiThread_2_thread_2_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 2, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

void MultiThread_2_thread_5_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 5, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_3_thread_10_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 3;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_3_thread_1_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 1, THREADS = 3;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_3_thread_2_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 2, THREADS = 3;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_3_thread_5_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 5, THREADS = 3;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_4_thread_10_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 4;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_4_thread_1_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 1, THREADS = 4;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_4_thread_2_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 2, THREADS = 4;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_4_thread_5_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 5, THREADS = 4;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_5_thread_10_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 5;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_5_thread_1_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 1, THREADS = 5;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_5_thread_2_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 2, THREADS = 5;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_5_thread_5_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 5, THREADS = 5;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_6_thread_10_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 6;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_6_thread_1_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 1, THREADS = 6;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}


void MultiThread_6_thread_2_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 2, THREADS = 6;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

void MultiThread_6_thread_5_entity(void) {
    ecs_world_t *world = init_world();

    int i, ENTITIES = 5, THREADS = 6;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

void MultiThread_2_thread_1_entity_instanced(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position);

    ecs_entity_t s = ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .callback = Progress,
        .query = {
            .expr = "Position",
        },
        .multi_threaded = true
    });
    test_assert(s != 0);

    int i, ENTITIES = 1, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

void MultiThread_2_thread_5_entity_instanced(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position);

    ecs_entity_t s = ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .callback = Progress,
        .query = {
            .expr = "Position",
        },
        .multi_threaded = true
    });
    test_assert(s != 0);

    int i, ENTITIES = 5, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

void MultiThread_2_thread_10_entity_instanced(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position);

    ecs_entity_t s = ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .callback = Progress,
        .query = {
            .expr = "Position",
        },
        .multi_threaded = true
    });
    test_assert(s != 0);

    int i, ENTITIES = 10, THREADS = 2;
    ecs_entity_t *handles = ecs_os_alloca(sizeof(ecs_entity_t) * ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_new_w(world, Position);
        ecs_set(world, handles[i], Position, {0});
    }

    set_worker_kind(world, THREADS);
    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 1);
    }

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        test_int(ecs_get(world, handles[i], Position)->x, 2);
    }

    ecs_fini(world);
}

typedef struct Param {
    ecs_entity_t entity;
    int count;
} Param;

static ECS_QUERY_DECLARE(qTestSubset);

static void TestSubset(ecs_world_t *world, ecs_query_t *q, int32_t offset, int32_t count, Param *param) {
    ecs_iter_t it = ecs_query_iter(world, q);
    ecs_iter_t pit = ecs_page_iter(&it, offset, count);
    while (ecs_page_next(&pit)) {
        int i;
        for (i = 0; i < pit.count; i ++) {
            test_assert(param->entity != pit.entities[i]);
            param->count ++;
        }
    }
}

static void TestAll(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        Param param = {.entity = it->entities[i], 0};
        TestSubset(it->stage, qTestSubset, it->frame_offset + i + 1, 0, &param);
        p[i].x += param.count;
    }
}

static void test_combs_100_entity(int THREADS) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);

    ECS_QUERY_DEFINE(world, qTestSubset, Position);
    ECS_SYSTEM(world, TestAll, EcsOnUpdate, Position);

    ecs_system_update(world, TestAll, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    int i, ENTITIES = 100;

    const ecs_entity_t *ids = ecs_bulk_new(world, Position, ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        ecs_set(world, ids[i], Position, {1, 2});
    }

    set_worker_kind(world, THREADS);

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES; i ++) {
        const Position *p = ecs_get(world, ids[i], Position);
        test_int(p->x, ENTITIES - i);
    }

    ecs_fini(world);    
}

void MultiThread_2_thread_test_combs_100_entity_w_next_worker(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);

    ECS_QUERY_DEFINE(world, qTestSubset, Position);

    ecs_query_t *q = ecs_query(world, { .expr = "Position" });

    int i, ENTITIES = 100;

    const ecs_entity_t *ids = ecs_bulk_new(world, Position, ENTITIES);

    for (i = 0; i < ENTITIES; i ++) {
        ecs_set(world, ids[i], Position, {1, 2});
    }

    ecs_iter_t it = ecs_query_iter(world, q);
    ecs_iter_t wit = ecs_worker_iter(&it, 0, 2);
    while (ecs_worker_next(&wit)) {
        TestAll(&wit);
    }

    it = ecs_query_iter(world, q);
    wit = ecs_worker_iter(&it, 1, 2);
    while (ecs_worker_next(&wit)) {
        TestAll(&wit);
    }

    for (i = 0; i < ENTITIES; i ++) {
        const Position *p = ecs_get(world, ids[i], Position);
        test_int(p->x, ENTITIES - i);
    }

    ecs_query_fini(q);

    ecs_fini(world); 
}

void MultiThread_2_thread_test_combs_100_entity(void) {
    test_combs_100_entity(2);
}

void MultiThread_3_thread_test_combs_100_entity(void) {
    test_combs_100_entity(3);
}

void MultiThread_4_thread_test_combs_100_entity(void) {
    test_combs_100_entity(4);
}

void MultiThread_5_thread_test_combs_100_entity(void) {
    test_combs_100_entity(5);
}

void MultiThread_6_thread_test_combs_100_entity(void) {
    test_combs_100_entity(6);
}

static void test_combs_100_entity_2_types(int THREADS) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_entity_t Type = ecs_entity(world, { .name = "Type" });
    ecs_add_id(world, Type, EcsPrefab);
    ecs_add(world, Type, Position);
    ecs_add(world, Type, Velocity);

    ECS_QUERY_DEFINE(world, qTestSubset, Position);
    ECS_SYSTEM(world, TestAll, EcsOnUpdate, Position);

    ecs_system_update(world, TestAll, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    int i, ENTITIES = 100;

    const ecs_entity_t *temp_ids_1 = ecs_bulk_new(world, Position, ENTITIES / 2);
    ecs_entity_t ids_1[50];
    memcpy(ids_1, temp_ids_1, sizeof(ecs_entity_t) * ENTITIES / 2);
    const ecs_entity_t *ids_2 = bulk_new_w_type(world, Type, ENTITIES / 2);

    for (i = 0; i < ENTITIES / 2; i ++) {
        ecs_set(world, ids_1[i], Position, {1, 2});
        ecs_set(world, ids_2[i], Position, {1, 2});
    }

    set_worker_kind(world, THREADS);

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES / 2; i ++) {
        const Position *p = ecs_get(world, ids_1[i], Position);
        test_int(p->x, ENTITIES - i);

        p = ecs_get(world, ids_2[i], Position);
        test_int(p->x, ENTITIES - (i + ENTITIES / 2));
    }

    ecs_fini(world);
}

void MultiThread_2_thread_test_combs_100_entity_2_types(void) {
    test_combs_100_entity_2_types(2);
}

void MultiThread_3_thread_test_combs_100_entity_2_types(void) {
    test_combs_100_entity_2_types(3);
}

void MultiThread_4_thread_test_combs_100_entity_2_types(void) {
    test_combs_100_entity_2_types(4);
}

void MultiThread_5_thread_test_combs_100_entity_2_types(void) {
    test_combs_100_entity_2_types(5);
}

void MultiThread_6_thread_test_combs_100_entity_2_types(void) {
    test_combs_100_entity_2_types(6);
}

void MultiThread_change_thread_count(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_entity_t Type = ecs_entity(world, { .name = "Type" });
    ecs_add_id(world, Type, EcsPrefab);
    ecs_add(world, Type, Position);
    ecs_add(world, Type, Velocity);

    ECS_QUERY_DEFINE(world, qTestSubset, Position);
    ECS_SYSTEM(world, TestAll, EcsOnUpdate, Position);

    ecs_system_update(world, TestAll, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    int i, ENTITIES = 100;

    const ecs_entity_t *temp_ids_1 = ecs_bulk_new(world, Position, ENTITIES / 2);
    ecs_entity_t ids_1[50];
    memcpy(ids_1, temp_ids_1, sizeof(ecs_entity_t) * ENTITIES / 2);
    const ecs_entity_t *ids_2 = bulk_new_w_type(world, Type, ENTITIES / 2);

    for (i = 0; i < ENTITIES / 2; i ++) {
        ecs_set(world, ids_1[i], Position, {1, 2});
        ecs_set(world, ids_2[i], Position, {1, 2});
    }

    set_worker_kind(world, 2);

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES / 2; i ++) {
        Position *p = ecs_ensure(world, ids_1[i], Position);
        test_int(p->x, ENTITIES - i);
        p->x = 1;

        p = ecs_ensure(world, ids_2[i], Position);
        test_int(p->x, ENTITIES - (i + ENTITIES / 2));
        p->x = 1;
    }

    set_worker_kind(world, 3);

    ecs_progress(world, 0);

    for (i = 0; i < ENTITIES / 2; i ++) {
        const Position *p = ecs_get(world, ids_1[i], Position);
        test_int(p->x, ENTITIES - i);

        p = ecs_get(world, ids_2[i], Position);
        test_int(p->x, ENTITIES - (i + ENTITIES / 2));
    }    

    ecs_fini(world);
}

static void QuitSystem(ecs_iter_t *it) {
    ecs_quit(it->stage);
}

void MultiThread_multithread_quit(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);

    ECS_SYSTEM(world, QuitSystem, EcsOnUpdate, Position);

    ecs_system_update(world, QuitSystem, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    ecs_bulk_new(world, Position, 100);

    set_worker_kind(world, 2);

    test_assert( ecs_progress(world, 0) == 0);

    ecs_fini(world);
}

static bool has_ran = false;

static void MtTask(ecs_iter_t *it) {
    has_ran = true;
}

void MultiThread_schedule_w_tasks(void) {
    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, MtTask, EcsOnUpdate, 0);

    ecs_system_update(world, MtTask, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    set_worker_kind(world, 2);

    test_assert( ecs_progress(world, 0) != 0);

    test_assert( has_ran == true);

    ecs_fini(world);
}

static void ReactiveDummySystem(ecs_iter_t * it) {
    has_ran = true;
}

static void PeriodicDummySystem(ecs_iter_t * it) {
    ecs_id_t ecs_id(Position) = ecs_field_id(it, 0);
    
    int i;
    for (i = 0; i < it->count; i++ ) {
        ecs_set(it->stage, it->entities[i], Position, {0});
    }
}

void MultiThread_reactive_system(void) {    
    ecs_world_t * world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);        
    ECS_SYSTEM(world, PeriodicDummySystem, EcsOnUpdate, Position);
    ECS_OBSERVER(world, ReactiveDummySystem, EcsOnSet, Position);

    ecs_system_update(world, PeriodicDummySystem, &(ecs_system_desc_t){
        .multi_threaded = true
    });

    ecs_bulk_new(world, Position, 2);
    set_worker_kind(world, 2);

    test_assert(has_ran == false);

    ecs_progress(world, 0);

    test_assert(has_ran == true);

    ecs_fini(world);
}

void MultiThread_fini_after_set_threads(void) {
    ecs_world_t * world = ecs_init();

    set_worker_kind(world, 2);

    ecs_fini(world);

    // Make sure code doesn't crash
    test_assert(true);
}

static void SingleThreadedSystem(ecs_iter_t * it) {
    Position *p = ecs_field(it, Position, 0);
    
    int i;
    for (i = 0; i < it->count; i++ ) {
        p[i].x ++;
        p[i].y ++;
    }
}

void MultiThread_2_threads_single_threaded_system(void) {
    ecs_world_t * world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);        
    ECS_SYSTEM(world, SingleThreadedSystem, EcsOnUpdate, Position);

    ecs_system_update(world, SingleThreadedSystem, &(ecs_system_desc_t){
        .multi_threaded = false
    });

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {20, 30}));

    set_worker_kind(world, 2);

    ecs_progress(world, 0);

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 21);

    p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 21);
    test_int(p->y, 31);

    ecs_fini(world);
}

static int create_query_invoked = 0;

static void CreateQuery(ecs_iter_t *it) {
    ecs_query_t *q = ecs_query(it->stage, { .expr = "0" });
    ecs_query_fini(q);
    create_query_invoked ++;
}

void MultiThread_no_staging_w_multithread(void) {
    for (int i = 0; i < 10; i ++) {
        ecs_world_t *world = ecs_init();

        set_worker_kind(world, 32);

        ecs_system_init(world, &(ecs_system_desc_t){
            .callback = CreateQuery,
            .immediate = true,
            .phase = EcsOnUpdate
        });

        create_query_invoked = 0;
        ecs_progress(world, 0);
        test_int(create_query_invoked, 1);

        ecs_fini(world);
    }

    test_assert(true);
}

void MultiThread_multithread_w_monitor_addon(void) {
    ecs_world_t *world = ecs_init();
    ECS_IMPORT(world, FlecsStats);
    set_worker_kind(world, 4);
    ecs_progress(world, 0);
    ecs_fini(world);

    /* Make sure monitor could be run in multithreaded mode */
    test_assert(true);
}

static int system_ctx = 0;

static void System_w_ctx(ecs_iter_t *it) {
    test_assert(it->ctx == &system_ctx);
    test_assert(it->system != 0);
    test_assert(it->delta_time != 0);
    system_ctx ++;
}

static void System_w_binding_ctx(ecs_iter_t *it) {
    test_assert(it->callback_ctx == &system_ctx);
    test_assert(it->system != 0);
    test_assert(it->delta_time != 0);
    system_ctx ++;
}

static void System_run_w_ctx(ecs_iter_t *it) {
    System_w_ctx(it);
}

static void System_run_w_binding_ctx(ecs_iter_t *it) {
    System_w_binding_ctx(it);
}

void MultiThread_get_ctx(void) {
    ecs_world_t *world = ecs_init();

    set_worker_kind(world, 2);

    ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .callback = System_w_ctx,
        .multi_threaded = true,
        .ctx = &system_ctx
    });

    ecs_progress(world, 0);

    test_assert(system_ctx != 0);

    ecs_fini(world);
}

void MultiThread_get_binding_ctx(void) {
    ecs_world_t *world = ecs_init();

    set_worker_kind(world, 2);

    ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .callback = System_w_binding_ctx,
        .multi_threaded = true,
        .callback_ctx = &system_ctx
    });

    ecs_progress(world, 0);

    test_assert(system_ctx != 0);

    ecs_fini(world);
}

void MultiThread_get_ctx_w_run(void) {
    ecs_world_t *world = ecs_init();

    set_worker_kind(world, 2);

    ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .run = System_run_w_ctx,
        .multi_threaded = true,
        .ctx = &system_ctx
    });

    ecs_progress(world, 0);

    test_assert(system_ctx != 0);

    ecs_fini(world);
}

void MultiThread_get_binding_ctx_w_run(void) {
    ecs_world_t *world = ecs_init();

    set_worker_kind(world, 2);

    ecs_system_init(world, &(ecs_system_desc_t){
        .phase = EcsOnUpdate,
        .run = System_run_w_binding_ctx,
        .multi_threaded = true,
        .callback_ctx = &system_ctx
    });

    ecs_progress(world, 0);

    test_assert(system_ctx != 0);

    ecs_fini(world);
}

void sys(ecs_iter_t *it) { }

void sys_bulk_init(ecs_iter_t *it) {
    ecs_bulk_init(it->world, &(ecs_bulk_desc_t){
        .count = 10,
        .ids = {Tag}
    });
}

void MultiThread_bulk_new_in_no_readonly_w_multithread(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG_DEFINE(world, Tag);

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .immediate = true,
        .callback = sys_bulk_init
    });

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .multi_threaded = true,
        .callback = sys
    });

    set_worker_kind(world, 80);

    for (int i = 0; i < 100; i ++) {
        ecs_progress(world, 0);
    }

    test_int(ecs_count(world, Tag), 100 * 10);

    ecs_fini(world);
}

void sys_bulk_init_2(ecs_iter_t *it) {
    ecs_bulk_init(it->world, &(ecs_bulk_desc_t){
        .count = 1,
        .ids = {ecs_id(Position)}
    });

    ecs_iter_t qit = ecs_query_iter(it->stage, it->ctx);
    ecs_iter_fini(&qit);
}

void MultiThread_bulk_new_in_no_readonly_w_multithread_2(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position);

    set_worker_kind(world, 64);

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position) }},
        .callback = sys
    });

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }}
    });

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .callback = sys_bulk_init_2,
        .immediate = true,
        .ctx = q
    });

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .callback = sys
    });

    ecs_progress(world, 0);

    test_int(ecs_count(world, Position), 1);

    ecs_query_fini(q);

    ecs_fini(world);
}

static ecs_os_thread_id_t main_thread;
static int invoked_count = 0;
static int invoked_main_count = 0;

static void dummy(ecs_iter_t *it) {
    int stage_id = ecs_stage_get_id(it->stage);

    if (stage_id == 0) {
        test_assert(main_thread == ecs_os_thread_self());
        ecs_os_ainc(&invoked_main_count);
    } else {
        test_assert(main_thread != ecs_os_thread_self());
    }

    ecs_os_ainc(&invoked_count);
}

void MultiThread_run_first_worker_on_main(void) {
    ecs_world_t *world = ecs_init();

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .multi_threaded = true,
        .callback = dummy
    });

    set_worker_kind(world, 3);

    main_thread = ecs_os_thread_self();

    ecs_progress(world, 0);

    test_int(invoked_count, 3);
    test_int(invoked_main_count, 1);

    ecs_fini(world);
}

void MultiThread_run_single_thread_on_main(void) {
    ecs_world_t *world = ecs_init();

    ecs_system(world, {
        .phase = EcsOnUpdate,
        .multi_threaded = false,
        .callback = dummy
    });

    set_worker_kind(world, 3);

    main_thread = ecs_os_thread_self();

    ecs_progress(world, 0);

    test_int(invoked_count, 1);
    test_int(invoked_main_count, 1);

    ecs_fini(world);
}

static void CreateStageQuery(ecs_iter_t *it) {
    for (int32_t i = 0; i < 32; i ++) {
        ecs_query_t *q = ecs_query(it->stage, {
            .terms = {{ ecs_id(Position), .inout = EcsIn }},
            .cache_kind = EcsQueryCacheNone
        });
        test_assert(q != NULL);
        ecs_iter_t qit = ecs_query_iter(it->stage, q);
        int32_t count = 0;
        while (ecs_query_next(&qit)) {
            count += qit.count;
        }
        test_int(count, 32);
        ecs_query_fini(q);
    }
}

void MultiThread_create_query_from_stage(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position);
    ecs_system(world, {
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position), .inout = EcsIn }},
        .multi_threaded = true,
        .callback = CreateStageQuery
    });
    ecs_bulk_new(world, Position, 32);
    set_worker_kind(world, 4);
    for (int32_t i = 0; i < 16; i ++) {
        ecs_progress(world, 0);
    }
    ecs_fini(world);
}

static void CheckDelta(ecs_iter_t *it) {
    ecs_ftime_t *expect = it->ctx;
    test_assert(it->delta_time == *expect);
}

void MultiThread_run_pipeline_worker_delta_time(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position);

    ecs_ftime_t expect = 0.5;
    ecs_system(world, {
        .phase = EcsOnUpdate,
        .query.terms = {{ ecs_id(Position) }},
        .multi_threaded = true,
        .callback = CheckDelta,
        .ctx = &expect
    });
    ecs_bulk_new(world, Position, 64);
    set_worker_kind(world, 4);

    /* world->info.delta_time is 1.0 from frame_begin, but the pipeline is run
     * with 0.5. Workers must use the delta_time passed to run_pipeline. */
    ecs_frame_begin(world, 1.0);
    ecs_run_pipeline(world, 0, 0.5);
    ecs_frame_end(world);

    ecs_fini(world);
}

static void spurious_cond_wait(ecs_os_cond_t cond, ecs_os_mutex_t mutex) {
    (void)cond;
    ecs_os_mutex_unlock(mutex);
    ecs_os_mutex_lock(mutex);
}

void MultiThread_spurious_cond_wakeup(void) {
    test_quarantine("8 Dec 2026");

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_get_api();
    os_api.cond_wait_ = spurious_cond_wait;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 4;
    ecs_entity_t handles[10];

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_insert(world, ecs_value(Position, {0}));
    }

    set_worker_kind(world, THREADS);

    int f;
    for (f = 1; f <= 10; f ++) {
        ecs_progress(world, 0);
        for (i = 0; i < ENTITIES; i ++) {
            test_int(ecs_get(world, handles[i], Position)->x, f);
        }
    }

    ecs_fini(world);
}

static ecs_os_api_cond_wait_t real_cond_wait;

static void spurious_worker_cond_wait(ecs_os_cond_t cond, ecs_os_mutex_t mutex) {
    if (ecs_os_thread_self() == main_thread) {
        real_cond_wait(cond, mutex);
    } else {
        ecs_os_mutex_unlock(mutex);
        ecs_os_mutex_lock(mutex);
    }
}

static void spurious_main_cond_wait(ecs_os_cond_t cond, ecs_os_mutex_t mutex) {
    if (ecs_os_thread_self() == main_thread) {
        ecs_os_mutex_unlock(mutex);
        ecs_os_mutex_lock(mutex);
    } else {
        real_cond_wait(cond, mutex);
    }
}

void MultiThread_spurious_worker_cond_wakeup(void) {
    test_quarantine("8 Dec 2026");

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_get_api();
    real_cond_wait = os_api.cond_wait_;
    os_api.cond_wait_ = spurious_worker_cond_wait;
    ecs_os_set_api(&os_api);

    main_thread = ecs_os_thread_self();

    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 4;
    ecs_entity_t handles[10];

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_insert(world, ecs_value(Position, {0}));
    }

    set_worker_kind(world, THREADS);

    int f;
    for (f = 1; f <= 10; f ++) {
        ecs_progress(world, 0);
        for (i = 0; i < ENTITIES; i ++) {
            test_int(ecs_get(world, handles[i], Position)->x, f);
        }
    }

    ecs_fini(world);
}

void MultiThread_spurious_main_cond_wakeup(void) {
    test_quarantine("8 Dec 2026");

    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_get_api();
    real_cond_wait = os_api.cond_wait_;
    os_api.cond_wait_ = spurious_main_cond_wait;
    ecs_os_set_api(&os_api);

    main_thread = ecs_os_thread_self();

    ecs_world_t *world = init_world();

    int i, ENTITIES = 10, THREADS = 4;
    ecs_entity_t handles[10];

    for (i = 0; i < ENTITIES; i ++) {
        handles[i] = ecs_insert(world, ecs_value(Position, {0}));
    }

    set_worker_kind(world, THREADS);

    int f;
    for (f = 1; f <= 10; f ++) {
        ecs_progress(world, 0);
        for (i = 0; i < ENTITIES; i ++) {
            test_int(ecs_get(world, handles[i], Position)->x, f);
        }
    }

    ecs_fini(world);
}
