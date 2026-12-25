#include <core.h>

void Commands_is_deferred(void) {
    ecs_world_t *world = ecs_mini();

    test_bool(false, ecs_is_stage(world));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    test_bool(true, ecs_is_stage(stage_1));


    test_bool(false, ecs_is_stage(world));


    test_bool(true, ecs_is_stage(stage_1));

    ecs_merge(stage_1);

    test_bool(false, ecs_is_stage(world));

    ecs_fini(world);
}

void Commands_stage_always_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    test_assert(ecs_is_stage(stage));
    test_assert(!ecs_is_stage(world));

    ecs_entity_t e = ecs_new(world);
    ecs_add(stage, e, Tag);
    test_assert(!ecs_has(world, e, Tag));

    ecs_merge(stage);
    test_assert(ecs_has(world, e, Tag));

    test_assert(ecs_is_stage(stage));

    ecs_add(stage, e, Tag);
    ecs_remove(stage, e, Tag);
    test_assert(ecs_has(world, e, Tag));

    ecs_merge(stage);
    test_assert(!ecs_has(world, e, Tag));

    ecs_fini(world);
}

void Commands_defer_new(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_entity_t e = ecs_new_w(stage_1, Position);
    test_assert(e != 0);

    test_assert(!ecs_has(stage_1, e, Position));


    test_assert(!ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));

    ecs_frame_end(world);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_bulk_new(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    const ecs_entity_t *temp_ids = ecs_bulk_new(stage_1, Position, 3);
    ecs_entity_t ids[3];
    memcpy(ids, temp_ids, sizeof(ecs_entity_t) * 3);

    test_assert(!ecs_has(stage_1, ids[0], Position));
    test_assert(!ecs_has(stage_1, ids[1], Position));
    test_assert(!ecs_has(stage_1, ids[2], Position));


    test_assert(!ecs_has(stage_1, ids[0], Position));
    test_assert(!ecs_has(stage_1, ids[1], Position));
    test_assert(!ecs_has(stage_1, ids[2], Position));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, ids[0], Position));
    test_assert(ecs_has(world, ids[1], Position));
    test_assert(ecs_has(world, ids[2], Position));  

    ecs_frame_end(world);

    test_assert(ecs_has(world, ids[0], Position));
    test_assert(ecs_has(world, ids[1], Position));
    test_assert(ecs_has(world, ids[2], Position));

    ecs_fini(world);
}

void Commands_defer_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_add(stage_1, e, Position);

    test_assert(!ecs_has(stage_1, e, Position));


    test_assert(!ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));

    ecs_frame_end(world);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_add_two(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_add(stage_1, e, Position);
    ecs_add(stage_1, e, Velocity);

    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));


    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_frame_end(world);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_defer_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_remove(stage_1, e, Position);

    test_assert(ecs_has(stage_1, e, Position));


    test_assert(ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));

    ecs_frame_end(world);

    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_remove_two(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_remove(stage_1, e, Position);
    ecs_remove(stage_1, e, Velocity);

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(ecs_has(stage_1, e, Velocity));


    test_assert(ecs_has(stage_1, e, Position));
    test_assert(ecs_has(stage_1, e, Velocity));

    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_frame_end(world);

    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_defer_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_set(world, e, Position, {1, 2});

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {3, 4});

    test_assert(ecs_has(stage_1, e, Position));
    p = ecs_get(stage_1, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);


    test_assert(ecs_has(stage_1, e, Position));
    p = ecs_get(stage_1, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);  

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_frame_end(world);

    test_assert(ecs_has(world, e, Position));
    p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

static void dummy_xtor(void *ptr, ecs_size_t count, const ecs_type_info_t *ti) { }

static void dummy_move(void *ptr, void *src, ecs_size_t count, const ecs_type_info_t *ti) {
    ecs_os_memcpy(ptr, src, count * ti->size);
}

typedef struct Large {
    int32_t largeArray[2048];
} Large;

void Commands_defer_set_large(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Large);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    Large *l = ecs_ensure(stage_1, e, Large);
    test_assert(l != NULL);
    for (int i = 0; i < 2048; i ++) {
        l->largeArray[i] = i;
    }
    ecs_modified(stage_1, e, Large);

    test_assert(!ecs_has(stage_1, e, Large));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Large));

    {
        const Large *l = ecs_get(world, e, Large);
        test_assert(l != NULL);
        for (int i = 0; i < 2048; i ++) {
            test_int(l->largeArray[i], i);
        }
    }

    ecs_fini(world);
}

void Commands_defer_set_large_non_trivial(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Large);

    ecs_set_hooks(world, Large, {
        .ctor = dummy_xtor,
        .dtor = dummy_xtor,
        .move = dummy_move
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    Large *l = ecs_ensure(stage_1, e, Large);
    test_assert(l != NULL);
    for (int i = 0; i < 2048; i ++) {
        l->largeArray[i] = i;
    }
    ecs_modified(stage_1, e, Large);

    test_assert(!ecs_has(stage_1, e, Large));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Large));

    {
        const Large *l = ecs_get(world, e, Large);
        test_assert(l != NULL);
        for (int i = 0; i < 2048; i ++) {
            test_int(l->largeArray[i], i);
        }
    }

    ecs_fini(world);
}

void Commands_defer_set_non_trivial(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Velocity, {
        .ctor = dummy_xtor,
        .dtor = dummy_xtor,
        .move = dummy_move
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Velocity, {1, 2});

    test_assert(!ecs_has(stage_1, e, Velocity));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Velocity));

    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Commands_defer_batched_set_large(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Large);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});
    Large *l = ecs_ensure(stage_1, e, Large);
    test_assert(l != NULL);
    for (int i = 0; i < 2048; i ++) {
        l->largeArray[i] = i;
    }
    ecs_modified(stage_1, e, Large);

    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Large));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Large));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);

        const Large *l = ecs_get(world, e, Large);
        test_assert(l != NULL);
        for (int i = 0; i < 2048; i ++) {
            test_int(l->largeArray[i], i);
        }
    }

    ecs_fini(world);
}

void Commands_defer_batched_set_large_non_trivial(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Large);

    ecs_set_hooks(world, Large, {
        .ctor = dummy_xtor,
        .dtor = dummy_xtor,
        .move = dummy_move
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});
    Large *l = ecs_ensure(stage_1, e, Large);
    test_assert(l != NULL);
    for (int i = 0; i < 2048; i ++) {
        l->largeArray[i] = i;
    }
    ecs_modified(stage_1, e, Large);

    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Large));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Large));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);

        const Large *l = ecs_get(world, e, Large);
        test_assert(l != NULL);
        for (int i = 0; i < 2048; i ++) {
            test_int(l->largeArray[i], i);
        }
    }

    ecs_fini(world);
}

void Commands_defer_batched_set_non_trivial(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Velocity, {
        .ctor = dummy_xtor,
        .dtor = dummy_xtor,
        .move = dummy_move
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Velocity, {1, 2});

    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);

        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Commands_defer_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_delete(stage_1, e);

    test_assert(ecs_is_alive(stage_1, e));


    test_assert(ecs_is_alive(stage_1, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_defer_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Velocity, {1, 2});

    test_assert(!ecs_has(stage_1, e, Velocity));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Velocity));

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Commands_defer_twice_in_progress(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 0);
    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(stage) ? stage : ecs_get_stage(stage, 0);

    ecs_set(stage_1, e, Velocity, {1, 2});

    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(!ecs_has(stage, e, Velocity));

    ecs_readonly_end(world);
    test_assert(ecs_has(world, e, Velocity));
    ecs_frame_end(world);
    test_assert(ecs_has(world, e, Velocity));

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

static void AddVelocity(ecs_iter_t *it) {
    ecs_id_t ecs_id(Velocity) = ecs_field_id(it, 1);

    ecs_world_t *stage_1 = ecs_is_stage(it->stage) ? it->stage : ecs_get_stage(it->stage, 0);

    int i;
    for (i = 0; i < it->count; i ++) {
        ecs_add(stage_1, it->entities[i], Velocity);
    }

}

void Commands_run_w_defer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_SYSTEM(world, AddVelocity, 0, Position, [in] Velocity());

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_run(world, AddVelocity, 0, NULL);

    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_system_in_progress_w_defer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_SYSTEM(world, AddVelocity, EcsOnUpdate, Position, [in] Velocity());

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_progress(world, 0);

    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_defer_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    ecs_merge(stage_1);

    {
        Position *p = ecs_get_mut(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Commands_defer_ensure_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p1 = ecs_ensure(stage_1, e, Position);
        test_assert(p1 != NULL);
        p1->x = 10;
        p1->y = 20;

        Position *p2 = ecs_ensure(stage_1, e, Position);
        test_assert(p2 == p1);
        test_int(p2->x, 10);
        test_int(p2->y, 20);
        p2->x = 30;
    }
    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Commands_defer_ensure_twice_w_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p1 = ecs_ensure(stage_1, e, Position);
        test_assert(p1 != NULL);
        p1->x = 10;
        p1->y = 20;

        ecs_remove(stage_1, e, Position);

        Position *p2 = ecs_ensure(stage_1, e, Position);
        test_assert(p2 != NULL);
        test_assert(p2 != p1);
        p2->x = 30;
        p2->y = 40;
    }
    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void Commands_defer_ensure_after_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        ecs_set(stage_1, e, Position, {10, 20});

        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        p->x = 30;
    }
    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

typedef struct VectorComponent {
    ecs_vec_t values;
} VectorComponent;

static
ECS_CTOR(VectorComponent, ptr, {
    ecs_vec_init_t(NULL, &ptr->values, int32_t, 0);
})

static
ECS_DTOR(VectorComponent, ptr, {
    ecs_vec_fini_t(NULL, &ptr->values, int32_t);
})

static
ECS_MOVE(VectorComponent, dst, src, {
    ecs_vec_fini_t(NULL, &dst->values, int32_t);
    dst->values = src->values;
    ecs_vec_init_t(NULL, &src->values, int32_t, 0);
})

static
ECS_COPY(VectorComponent, dst, src, {
    int32_t i, count = ecs_vec_count(&src->values);
    ecs_vec_set_count_t(NULL, &dst->values, int32_t, count);
    for (i = 0; i < count; i ++) {
        *ecs_vec_get_t(&dst->values, int32_t, i) =
            *ecs_vec_get_t(&src->values, int32_t, i);
    }
})

void Commands_defer_ensure_3x_vector_append(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, VectorComponent);

    ecs_set_hooks(world, VectorComponent, {
        .ctor = ecs_ctor(VectorComponent),
        .dtor = ecs_dtor(VectorComponent),
        .move = ecs_move(VectorComponent),
        .copy = ecs_copy(VectorComponent)
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        VectorComponent *v = ecs_ensure(stage_1, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 0);
        *ecs_vec_append_t(NULL, &v->values, int32_t) = 10;

        v = ecs_ensure(stage_1, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 1);
        *ecs_vec_append_t(NULL, &v->values, int32_t) = 20;

        v = ecs_ensure(stage_1, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 2);
        *ecs_vec_append_t(NULL, &v->values, int32_t) = 30;
    }
    test_assert(!ecs_has(stage_1, e, VectorComponent));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, VectorComponent));
    {
        const VectorComponent *v = ecs_get(world, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 3);
        test_int(*ecs_vec_get_t(&v->values, int32_t, 0), 10);
        test_int(*ecs_vec_get_t(&v->values, int32_t, 1), 20);
        test_int(*ecs_vec_get_t(&v->values, int32_t, 2), 30);
    }

    ecs_fini(world);
}

void Commands_defer_ensure_3x_vector_append_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, VectorComponent);

    ecs_set_hooks(world, VectorComponent, {
        .ctor = ecs_ctor(VectorComponent),
        .dtor = ecs_dtor(VectorComponent),
        .move = ecs_move(VectorComponent),
        .copy = ecs_copy(VectorComponent)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, VectorComponent);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        VectorComponent *v = ecs_ensure(stage_1, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 0);
        *ecs_vec_append_t(NULL, &v->values, int32_t) = 10;

        v = ecs_ensure(stage_1, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 1);
        *ecs_vec_append_t(NULL, &v->values, int32_t) = 20;

        v = ecs_ensure(stage_1, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 2);
        *ecs_vec_append_t(NULL, &v->values, int32_t) = 30;
    }
    ecs_merge(stage_1);

    {
        const VectorComponent *v = ecs_get(world, e, VectorComponent);
        test_assert(v != NULL);
        test_int(ecs_vec_count(&v->values), 3);
        test_int(*ecs_vec_get_t(&v->values, int32_t, 0), 10);
        test_int(*ecs_vec_get_t(&v->values, int32_t, 1), 20);
        test_int(*ecs_vec_get_t(&v->values, int32_t, 2), 30);
    }

    ecs_fini(world);
}

static bool on_set_invoked = 0;

static void OnSetTestInvoked(ecs_iter_t *it) {
    on_set_invoked = 1;
}

void Commands_defer_ensure_no_modify(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    Velocity *v = ecs_ensure(stage_1, e, Velocity);
    v->x = 1;
    v->y = 2;

    test_assert(!on_set_invoked);

    ecs_merge(stage_1);

    test_assert(!on_set_invoked);

    test_assert(ecs_has(world, e, Velocity));
    const Velocity *vptr = ecs_get(world, e, Velocity);
    test_int(vptr->x, 1);
    test_int(vptr->y, 2);

    ecs_fini(world);
}

void Commands_defer_ensure_w_modify(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    Velocity *v = ecs_ensure(stage_1, e, Velocity);
    v->x = 1;
    v->y = 2;
    test_assert(!on_set_invoked);

    ecs_modified(stage_1, e, Velocity);

    test_assert(!on_set_invoked);

    ecs_merge(stage_1);

    test_assert(on_set_invoked);

    test_assert(ecs_has(world, e, Velocity));
    const Velocity *vptr = ecs_get(world, e, Velocity);
    test_int(vptr->x, 1);
    test_int(vptr->y, 2);

    ecs_fini(world);
}

void Commands_defer_modify(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);

    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Velocity);

    ecs_entity_t e = ecs_new_w(world, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_modified(stage_1, e, Velocity);

    test_assert(!on_set_invoked);

    ecs_merge(stage_1);

    test_assert(on_set_invoked);

    ecs_fini(world);
}

void Commands_defer_set_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set_pair(stage_1, e, Velocity, ecs_id(Position), {1, 2});

    ecs_merge(stage_1);

    test_assert(ecs_has_pair(world, e, ecs_id(Velocity), ecs_id(Position)));

    ecs_fini(world);    
}

void Commands_defer_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_clear(stage_1, e);

    test_assert(ecs_has(stage_1, e, Position));


    test_assert(ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));

    ecs_frame_end(world);

    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);    
}

void Commands_defer_add_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, e);
    ecs_add(stage_1, e, Velocity);

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_is_alive(stage_1, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    test_int(ecs_count(world, Position), 0);
    test_int(ecs_count(world, Velocity), 0);

    ecs_fini(world);  
}

void Commands_defer_set_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, e);
    ecs_set(stage_1, e, Velocity, {1, 2});

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_is_alive(stage_1, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    test_int(ecs_count(world, Position), 0);
    test_int(ecs_count(world, Velocity), 0);

    ecs_fini(world);  
}

void Commands_defer_ensure_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, e);
    Velocity *v = ecs_ensure(stage_1, e, Velocity);
    v->x = 1;
    v->y = 2;

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_is_alive(stage_1, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    test_int(ecs_count(world, Position), 0);
    test_int(ecs_count(world, Velocity), 0);

    ecs_fini(world);  
}

void Commands_defer_ensure_after_delete_2nd_to_last(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    /* Create 2nd position. This will cause deletion of the entity in the sparse
     * set to take a different path since it's not the last. */
    ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, e);
    Velocity *v = ecs_ensure(stage_1, e, Velocity);
    v->x = 1;
    v->y = 2;

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_is_alive(stage_1, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    test_int(ecs_count(world, Position), 1);
    test_int(ecs_count(world, Velocity), 0);

    ecs_fini(world);  
}

void Commands_defer_add_child_to_deleted_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_pair(stage_1, EcsChildOf, parent);
    ecs_add(stage_1, child, Velocity);
    ecs_delete(stage_1, parent);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);    
}

void Commands_recreate_deleted_entity_while_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e_old = ecs_new(world);
    test_assert(e_old != 0);

    ecs_delete(world, e_old);
    test_assert(!ecs_is_alive(world, e_old));

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_entity_t e = ecs_new_w(stage_1, Position);
    test_assert(e != 0);
    test_assert(e != e_old);
    test_assert((e & ECS_ENTITY_MASK) == (e_old & ECS_ENTITY_MASK));

    test_assert(!ecs_has(stage_1, e, Position));


    test_assert(!ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));

    ecs_frame_end(world);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_add_to_recycled_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t id = ecs_new(world);
    test_assert(id != 0);

    ecs_delete(world, id);

    ecs_entity_t id_2 = ecs_new(world);
    test_assert(id != id_2);
    test_assert((int32_t)id == (int32_t)id_2);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_id(stage_1, id_2);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, id));
    test_assert(ecs_is_alive(world, id_2));
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_id(world, child, id_2));

    ecs_fini(world); 
}

void Commands_defer_add_to_recycled_id_w_role(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t id = ecs_new(world);
    test_assert(id != 0);

    ecs_delete(world, id);

    ecs_entity_t id_2 = ecs_new(world);
    test_assert(id != id_2);
    test_assert((int32_t)id == (int32_t)id_2);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_id(stage_1, ECS_TOGGLE | id_2);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, id));
    test_assert(ecs_is_alive(world, id_2));
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_id(world, child, ECS_TOGGLE | id_2));

    ecs_fini(world); 
}

void Commands_defer_add_to_recycled_relation(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t target = ecs_new(world);
    test_assert(target != 0);

    ecs_entity_t rel = ecs_new(world);
    test_assert(rel != 0);

    ecs_delete(world, rel);

    ecs_entity_t rel_2 = ecs_new(world);
    test_assert(rel != rel_2);
    test_assert((int32_t)rel == (int32_t)rel_2);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_pair(stage_1, rel_2, target);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(ecs_is_alive(world, target));
    test_assert(!ecs_is_alive(world, rel));
    test_assert(ecs_is_alive(world, rel_2));
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_pair(world, child, rel_2, target));

    ecs_fini(world); 
}

void Commands_defer_add_to_recycled_object(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Rel);

    ecs_entity_t target = ecs_new(world);
    test_assert(target != 0);

    ecs_delete(world, target);

    ecs_entity_t object_2 = ecs_new(world);
    test_assert(target != object_2);
    test_assert((int32_t)target == (int32_t)object_2);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_pair(stage_1, Rel, object_2);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, target));
    test_assert(ecs_is_alive(world, object_2));
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_pair(world, child, Rel, object_2));

    ecs_fini(world); 
}

void Commands_defer_add_to_recycled_object_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);
    test_assert(parent != 0);

    ecs_delete(world, parent);

    ecs_entity_t parent_2 = ecs_new(world);
    test_assert(parent != parent_2);
    test_assert((int32_t)parent == (int32_t)parent_2);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_pair(stage_1, EcsChildOf, parent_2);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, parent_2));
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent_2));

    ecs_fini(world); 
}

void Commands_defer_add_to_deleted_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t id = ecs_new(world);
    test_assert(id != 0);
    
    ecs_frame_begin(world, 1);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, id);
    ecs_entity_t child = ecs_new_w_id(stage_1, id);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);
    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, id));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_id(world, child, id));

    ecs_fini(world); 
}

void Commands_defer_add_to_deleted_id_w_role(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t id = ecs_new(world);
    test_assert(id != 0);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, id);
    ecs_entity_t child = ecs_new_w_id(stage_1, ECS_TOGGLE | id);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, id));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_id(world, child, ECS_TOGGLE | id));

    ecs_fini(world); 
}

void Commands_defer_add_to_deleted_relation(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t target = ecs_new(world);
    test_assert(target != 0);

    ecs_entity_t rel = ecs_new(world);
    test_assert(rel != 0);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, rel);
    ecs_entity_t child = ecs_new_w_pair(stage_1, rel, target);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(ecs_is_alive(world, target));
    test_assert(!ecs_is_alive(world, rel));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_pair(world, child, rel, target));

    ecs_fini(world); 
}

void Commands_defer_add_to_deleted_object(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_TAG(world, Rel);

    ecs_entity_t target = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, target);
    ecs_entity_t child = ecs_new_w_pair(stage_1, Rel, target);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, target));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_pair(world, child, Rel, target));

    ecs_fini(world); 
}

void Commands_defer_add_to_deleted_object_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, parent);
    ecs_entity_t child = ecs_new_w_pair(stage_1, EcsChildOf, parent);
    ecs_add(stage_1, child, Velocity);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world); 
}

void Commands_defer_delete_added_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t id = ecs_new(world);
    test_assert(id != 0);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_id(stage_1, id);
    ecs_add(stage_1, child, Velocity);
    ecs_delete(stage_1, id);

    ecs_merge(stage_1);

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, id));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_id(world, child, id));

    ecs_fini(world); 
}

void Commands_defer_delete_added_id_w_role(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t id = ecs_new(world);
    test_assert(id != 0);
    
    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_id(stage_1, ECS_TOGGLE | id);
    ecs_add(stage_1, child, Velocity);
    ecs_delete(stage_1, id);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, id));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_id(world, child, ECS_TOGGLE | id));

    ecs_fini(world);
}

void Commands_defer_delete_added_relation(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t target = ecs_new(world);
    test_assert(target != 0);

    ecs_entity_t rel = ecs_new(world);
    test_assert(rel != 0);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_pair(stage_1, rel, target);
    ecs_add(stage_1, child, Velocity);
    ecs_delete(stage_1, rel);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(ecs_is_alive(world, target));
    test_assert(!ecs_is_alive(world, rel));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_pair(world, child, rel, target));

    ecs_fini(world); 
}

void Commands_defer_delete_added_object(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_TAG(world, Rel);

    ecs_entity_t target = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t child = ecs_new_w_pair(stage_1, Rel, target);
    ecs_add(stage_1, child, Velocity);
    ecs_delete(stage_1, target);

    ecs_merge(stage_1);

    ecs_frame_end(world);    

    test_assert(!ecs_is_alive(world, target));
    test_assert(ecs_is_alive(world, child));
    test_assert(!ecs_has_pair(world, child, Rel, target));

    ecs_fini(world);
}

void Commands_discard_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);


    ecs_delete(stage_1, e);
    test_assert(ecs_is_alive(stage_1, e));
    
    ecs_add(stage_1, e, Position);

    test_assert(ecs_is_alive(stage_1, e));
    test_assert(!ecs_has(stage_1, e, Position));


    test_assert(ecs_is_alive(stage_1, e));
    test_assert(!ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_discard_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);


    ecs_delete(stage_1, e);
    test_assert(ecs_is_alive(stage_1, e));
    
    ecs_remove(stage_1, e, Position);

    test_assert(ecs_is_alive(stage_1, e));
    test_assert(ecs_has(stage_1, e, Position));


    test_assert(ecs_is_alive(stage_1, e));
    test_assert(ecs_has(stage_1, e, Position));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_discard_add_two(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);


    ecs_delete(stage_1, e);
    test_assert(ecs_is_alive(stage_1, e));
    
    ecs_add(stage_1, e, Position);
    ecs_add(stage_1, e, Velocity);

    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_is_alive(stage_1, e));


    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_is_alive(stage_1, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_discard_remove_two(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);


    ecs_delete(stage_1, e);
    test_assert(ecs_is_alive(stage_1, e));
    
    ecs_remove(stage_1, e, Position);
    ecs_remove(stage_1, e, Velocity);

    test_assert(ecs_is_alive(stage_1, e));
    test_assert(ecs_has(stage_1, e, Position));
    test_assert(ecs_has(stage_1, e, Velocity));


    test_assert(ecs_is_alive(stage_1, e));
    test_assert(ecs_has(stage_1, e, Position));
    test_assert(ecs_has(stage_1, e, Velocity));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_discard_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_entity_t e = ecs_new(stage_1);
    test_assert(e != 0);
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_delete(stage_1, e);
    test_assert(ecs_is_alive(stage_1, e));

    ecs_entity_t child = ecs_new_w_pair(stage_1, EcsChildOf, e);
    test_assert(child != 0);
    test_assert(!ecs_has_pair(stage_1, child, EcsChildOf, e));


    test_assert(ecs_is_alive(stage_1, e));
    test_assert(ecs_is_alive(stage_1, child));
    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has_pair(stage_1, child, EcsChildOf, e));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Commands_discard_child_w_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    
    ecs_entity_t e = ecs_new(stage_1);
    test_assert(e != 0);
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_delete(stage_1, e);
    test_assert(ecs_is_alive(stage_1, e));

    ecs_entity_t child = ecs_new(stage_1);
    test_assert(child != 0);

    ecs_add_pair(stage_1, child, EcsChildOf, e);
    test_assert(!ecs_has_pair(stage_1, child, EcsChildOf, e));


    test_assert(ecs_is_alive(stage_1, e));
    test_assert(ecs_is_alive(stage_1, child));

    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Commands_world_operations_with_pending_stage(void) {
    ecs_world_t *world = ecs_mini();
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ECS_TAG(world, Queued);
    ECS_TAG(world, Immediate);
    ecs_entity_t e = ecs_new(world);
    ecs_add(stage, e, Queued);
    ecs_add(world, e, Immediate);
    test_assert(!ecs_has(world, e, Queued));
    test_assert(ecs_has(world, e, Immediate));
    ecs_merge(stage);
    test_assert(ecs_has(world, e, Queued));
    test_assert(ecs_has(world, e, Immediate));
    ecs_fini(world);
}

void Commands_defer_ensure_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Pair);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    Position *p = ecs_ensure_pair(stage_1, e, Position, Pair);
    test_assert(p != NULL);
    p->x = 10;
    p->y = 20;

    ecs_merge(stage_1);

    const Position *pc = ecs_get_pair(world, e, Position, Pair);
    test_assert(pc != NULL);
    test_int(pc->x, 10);
    test_int(pc->y, 20);

    ecs_fini(world);
}

void Commands_async_stage_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_add(async, e, Position);
    test_assert(!ecs_has(world, e, Position));
    ecs_merge(async);
    test_assert(ecs_has(world, e, Position));

    ecs_stage_free(async);

    ecs_fini(world);
}

void Commands_async_stage_add_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_add(async, e, Position);
    test_assert(!ecs_has(world, e, Position));
    ecs_merge(async);
    test_assert(ecs_has(world, e, Position));

    ecs_add(async, e, Velocity);
    test_assert(!ecs_has(world, e, Velocity));
    ecs_merge(async);
    test_assert(ecs_has(world, e, Velocity));

    ecs_stage_free(async);

    ecs_fini(world);
}


void Commands_async_stage_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_remove(async, e, Position);
    test_assert(ecs_has(world, e, Position));
    ecs_merge(async);
    test_assert(!ecs_has(world, e, Position));

    ecs_stage_free(async);

    ecs_fini(world);
}

void Commands_async_stage_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_clear(async, e);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    ecs_merge(async);
    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_stage_free(async);

    ecs_fini(world);
}

void Commands_async_stage_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_delete(async, e);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    test_assert(ecs_is_alive(world, e));
    ecs_merge(async);
    test_assert(!ecs_is_alive(world, e));

    ecs_stage_free(async);

    ecs_fini(world);
}

void Commands_async_stage_new(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_entity_t e = ecs_new(async);
    ecs_add(async, e, Position);
    ecs_add(async, e, Velocity);
    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));
    ecs_merge(async);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity)); 
    test_assert(ecs_is_alive(world, e));

    ecs_stage_free(async);

    ecs_fini(world);
}

void Commands_async_stage_readonly(void) {
    ecs_world_t *world = ecs_mini();

    ecs_world_t *async = ecs_stage_new(world);
    test_assert(!ecs_stage_is_readonly(async));

    ecs_stage_free(async);
    ecs_fini(world);
}

static void RegisterComponent(ecs_iter_t *it) {
    ecs_entity_t ecs_id(Position) = ecs_component_init(it->stage,
        &(ecs_component_desc_t){
            .entity = ecs_entity(it->stage, {.name = "Position"}),
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });    

    test_assert(ecs_id(Position) != 0);
}

void Commands_register_component_while_in_progress(void) {
    ecs_world_t *world = ecs_init();

    ECS_SYSTEM(world, RegisterComponent, EcsOnUpdate, 0);

    ecs_progress(world, 0);

    ecs_entity_t ecs_id(Position) = ecs_lookup(world, "Position");
    test_assert(ecs_id(Position) != 0);
    test_assert(ecs_has(world, ecs_id(Position), EcsComponent));

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has_id(world, e, ecs_id(Position)));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Commands_register_component_while_staged(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t canary = ecs_new(world);

    ecs_readonly_begin(world, false);

    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add_id(stage, canary, Tag);

    ecs_entity_t ecs_id(Position) = ecs_component_init(stage, 
        &(ecs_component_desc_t){
            .entity = ecs_entity(stage, {.name = "Position"}),
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });

    test_assert(ecs_id(Position) != 0);

    ecs_set(stage, e, Position, {10, 20});
    test_assert(!ecs_has_id(world, e, ecs_id(Position)));
    test_assert(!ecs_has_id(world, canary, Tag));

    ecs_readonly_end(world);

    test_assert(ecs_has_id(world, e, ecs_id(Position)));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Commands_register_component_while_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t canary = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_add_id(stage_1, canary, Tag);

    ecs_entity_t ecs_id(Position) = ecs_component_init(stage_1,
        &(ecs_component_desc_t){
            .entity = ecs_entity(stage_1, {.name = "Position"}),
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });

    test_assert(ecs_id(Position) != 0);

    ecs_set(stage_1, e, Position, {10, 20});
    test_assert(!ecs_has_id(stage_1, e, ecs_id(Position)));
    test_assert(!ecs_has_id(stage_1, canary, Tag));

    ecs_merge(stage_1);

    ecs_fini(world);
}

void Commands_defer_enable(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_enable(stage_1, e, false);
    test_assert(!ecs_has_id(stage_1, e, EcsDisabled));
    ecs_merge(stage_1);

    test_assert(ecs_has_id(world, e, EcsDisabled));

    ecs_fini(world);
}

void Commands_defer_disable(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new_w_id(world, EcsDisabled);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_enable(stage_1, e, true);
    test_assert(ecs_has_id(stage_1, e, EcsDisabled));
    ecs_merge(stage_1);

    test_assert(!ecs_has_id(world, e, EcsDisabled));

    ecs_fini(world);
}

void Commands_defer_enable_from_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_enable(stage, e, false);
    test_assert(!ecs_has_id(stage_1, e, EcsDisabled));
    ecs_merge(stage_1);

    test_assert(ecs_has_id(world, e, EcsDisabled));

    ecs_fini(world);
}

void Commands_defer_toggle(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_add_id(world, Foo, EcsCanToggle);

    ecs_entity_t e = ecs_new_w(world, Foo);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_enable_id(stage_1, e, Foo, false);
    test_assert(ecs_is_enabled_id(stage_1, e, Foo));
    ecs_merge(stage_1);

    test_assert(!ecs_is_enabled_id(world, e, Foo));

    ecs_fini(world);
}

void Commands_defer_toggle_from_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_add_id(world, Foo, EcsCanToggle);

    ecs_entity_t e = ecs_new_w(world, Foo);

    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_enable_id(stage, e, Foo, false);
    test_assert(ecs_is_enabled_id(stage, e, Foo));
    ecs_merge(stage_1);

    test_assert(!ecs_is_enabled_id(world, e, Foo));

    ecs_fini(world);
}

void Commands_defer_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e_1 = ecs_new_w(world, TagA);
    ecs_entity_t e_2 = ecs_new_w(world, TagA);
    ecs_entity_t e_3 = ecs_new_w(world, TagA);
    ecs_add(world, e_1, TagB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete_with(stage_1, TagA);
    test_assert(ecs_is_alive(stage_1, e_1));
    test_assert(ecs_is_alive(stage_1, e_2));
    test_assert(ecs_is_alive(stage_1, e_3));
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e_1));
    test_assert(!ecs_is_alive(world, e_2));
    test_assert(!ecs_is_alive(world, e_3));

    ecs_fini(world);
}

void Commands_defer_remove_all(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e_1 = ecs_new_w(world, TagA);
    ecs_entity_t e_2 = ecs_new_w(world, TagA);
    ecs_entity_t e_3 = ecs_new_w(world, TagA);
    ecs_add(world, e_1, TagB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_all(stage_1, TagA);
    test_assert(ecs_is_alive(stage_1, e_1));
    test_assert(ecs_is_alive(stage_1, e_2));
    test_assert(ecs_is_alive(stage_1, e_3));
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, e_1));
    test_assert(ecs_is_alive(world, e_2));
    test_assert(ecs_is_alive(world, e_3));

    test_assert(!ecs_has_id(world, e_1, TagA));
    test_assert(!ecs_has_id(world, e_2, TagA));
    test_assert(!ecs_has_id(world, e_3, TagA));
    test_assert(ecs_has_id(world, e_1, TagB));

    ecs_fini(world);
}

void Commands_deferred_modified_after_remove(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0].id = ecs_id(Position),
        .events = { EcsOnSet },
        .callback = OnSetTestInvoked
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_modified(world, e, Position);

    test_int(on_set_invoked, 1);
    on_set_invoked = 0;

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_remove(stage_1, e, Position);
    test_assert(ecs_has(stage_1, e, Position));

    ecs_modified(stage_1, e, Position);
    ecs_merge(stage_1);

    test_int(on_set_invoked, 0);

    ecs_fini(world);
}

typedef struct {
    int value;
} Counter;

ECS_COMPONENT_DECLARE(Counter);

static int update_counter_invoked = 0;
static int remove_counter_invoked = 0;

static void update_counter(ecs_iter_t *it) {
    ecs_world_t *world = it->stage;

    for (int i = 0; i < it->count; i ++) {
        ecs_entity_t e = it->entities[i];
        ecs_entity_t parent = ecs_get_target(world, e, EcsChildOf, 0);
        test_assert(parent != 0);

        Counter *ptr = ecs_ensure(world, parent, Counter);
        test_assert(ptr != NULL);

        if (it->event == EcsOnAdd) {
            ptr->value ++;
        } else if (it->event == EcsOnRemove) {
            ptr->value --;
        }

        update_counter_invoked ++;
    }
}

static void remove_counter(ecs_iter_t *it) {
    Counter *ptr = ecs_field(it, Counter, 0);

    for (int i = 0; i < it->count; i ++) {
        test_int(ptr[i].value, 0);
        remove_counter_invoked ++;
    }
}

void Commands_merge_cleanup_ops_before_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Counter);
    ECS_TAG(world, Tag);

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0].id = Tag,
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = update_counter
    });

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0] = {
            .id = ecs_id(Counter),
            .src.id = EcsSelf
        },
        .events = {EcsOnRemove},
        .callback = remove_counter
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Counter, {0});

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add(world, child, Tag);

    test_int(update_counter_invoked, 1);

    const Counter *ptr = ecs_get(world, parent, Counter);
    test_assert(ptr != NULL);
    test_assert(ptr->value == 1);

    ecs_delete(world, parent);

    test_int(update_counter_invoked, 2);
    test_int(remove_counter_invoked, 1);

    ecs_fini(world);
}

void Commands_merge_nested_cleanup_ops_before_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Counter);
    ECS_TAG(world, Tag);

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0] = {
            .id = Tag,
            .src.id = EcsSelf
        },
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = update_counter
    });

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0] = {
            .id = ecs_id(Counter),
            .src.id = EcsSelf
        },
        .events = {EcsOnRemove},
        .callback = remove_counter
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Counter, {0});

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add(world, child, Tag);
    test_int(update_counter_invoked, 1);
    ecs_set(world, child, Counter, {0});

    ecs_entity_t grand_child = ecs_new_w_pair(world, EcsChildOf, child);
    ecs_add(world, grand_child, Tag);
    test_int(update_counter_invoked, 2);

    const Counter *ptr = ecs_get(world, parent, Counter);
    test_assert(ptr != NULL);
    test_assert(ptr->value == 1);

    ptr = ecs_get(world, child, Counter);
    test_assert(ptr != NULL);
    test_assert(ptr->value == 1);

    ecs_delete(world, parent);

    test_int(update_counter_invoked, 4);
    test_int(remove_counter_invoked, 2);

    ecs_fini(world);
}

void Commands_defer_suspend_resume(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new(world);
    
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, TagA);
    test_assert(!ecs_has(stage_1, e, TagA));

    ecs_add(world, e, TagB);
    test_assert(!ecs_has(world, e, TagA));
    test_assert(ecs_has(world, e, TagB));

    test_assert(!ecs_has(stage_1, e, TagA));
    test_assert(ecs_has(stage_1, e, TagB));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, TagA));
    test_assert(ecs_has(world, e, TagB));

    ecs_fini(world);
}

static void System(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
}

static int system_2_invoked = 0;

static void System2(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
    system_2_invoked ++;
}

void Commands_create_observer_while_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    Probe ctx = {0};
    ecs_entity_t observer = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ .id = TagA }},
        .events = {EcsOnAdd},
        .callback = System,
        .ctx = &ctx
    });
    ecs_merge(stage_1);
    test_assert(observer != 0);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, TagA);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Commands_create_query_while_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_query_t *query = ecs_query(stage_1, {
        .terms = {{ .id = TagA }}
    });
    ecs_merge(stage_1);
    test_assert(query != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(query);

    ecs_fini(world);
}

void Commands_update_observer_while_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    Probe ctx = {0};
    ecs_entity_t observer = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ .id = TagA }},
        .events = {EcsOnAdd},
        .callback = System,
        .ctx = &ctx
    });
    ecs_merge(stage_1);
    test_assert(observer != 0);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, TagA);
    test_int(ctx.invoked, 1);

    test_int(system_2_invoked, 0);

    ecs_world_t *stage_2 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_observer_update(world, observer, &(ecs_observer_desc_t){
        .callback = System2
    });
    ecs_merge(stage_2);

    ecs_new_w(world, TagA);
    test_int(ctx.invoked, 2);
    test_int(system_2_invoked, 1);

    ecs_fini(world);
}

typedef struct {
    int16_t arr[8096];
} LargeComponent;

void Commands_defer_set_large_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, LargeComponent);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    LargeComponent *ptr = ecs_ensure(stage_1, e, LargeComponent);
    test_assert(ptr != NULL);
    for (int i = 0; i < 8096; i ++) {
        ptr->arr[i] = i;
    }
    test_assert(!ecs_has(stage_1, e, LargeComponent));
    ecs_merge(stage_1);

    ptr = ecs_ensure(world, e, LargeComponent);
    test_assert(ptr != NULL);
    for (int i = 0; i < 8096; i ++) {
        test_int(ptr->arr[i], i);
    }

    ecs_fini(world);
}

static ECS_COMPONENT_DECLARE(Position);

static void CreatePosition(ecs_iter_t *it) {
    ecs_entity_t e = ecs_new(it->stage);
    ecs_set(it->stage, e, Position, {999, 1000});
}

void Commands_defer_while_suspend_readonly(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    /* Create observer on EcsComponent which will defer a command while readonly
     * mode is suspended */
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0].id = ecs_id(EcsComponent),
        .events = { EcsOnAdd },
        .callback = CreatePosition
    });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_readonly_begin(world, false);

    /* Component creation suspends readonly mode so that they can be used right
     * after they have been registered */
    ECS_COMPONENT(s, Velocity);

    ecs_entity_t e = ecs_insert(s,
        ecs_value(Position, {10, 20}),
        ecs_value(Velocity, {1, 2}));
    test_assert(!ecs_has(s, e, Position));
    test_assert(!ecs_has(s, e, Velocity));

    ecs_readonly_end(world);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    test_int(2, ecs_count(world, Position));

    ecs_fini(world);
}

void Commands_defer_while_suspend_readonly_w_existing_commands(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    /* Create observer on EcsComponent which will defer a command while readonly
     * mode is suspended */
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms[0].id = ecs_id(EcsComponent),
        .events = { EcsOnAdd },
        .callback = CreatePosition
    });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_readonly_begin(world, false);

    ecs_entity_t e1 = ecs_insert(s, ecs_value(Position, {10, 20}));
    test_assert(!ecs_has(s, e1, Position));

    /* Component creation suspends readonly mode so that they can be used right
     * after they have been registered */
    ECS_COMPONENT(s, Velocity);

    ecs_entity_t e2 = ecs_insert(s,
        ecs_value(Position, {20, 30}),
        ecs_value(Velocity, {1, 2}));
    test_assert(!ecs_has(s, e2, Position));
    test_assert(!ecs_has(s, e2, Velocity));

    ecs_readonly_end(world);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Velocity));

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 30);

    const Velocity *v = ecs_get(world, e2, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    test_int(3, ecs_count(world, Position));

    ecs_fini(world);
}

void Commands_defer_remove_after_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_remove(stage_1, e, Position);
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

static int position_observer_invoked = 0;

static void PositionObserver(ecs_iter_t *it) {
    position_observer_invoked ++;
}

void Commands_defer_remove_after_set_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_OBSERVER(world, PositionObserver, EcsOnSet, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_remove(stage_1, e, Position);
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);

    test_int(position_observer_invoked, 1);
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove_3_ops(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove_63_commands(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t components[63];
    for (int i = 0; i < 63; i ++) {
        components[i] = ecs_component_init(world, &(ecs_component_desc_t){
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
    }

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    for (int i = 0; i < 63; i ++) {
        ecs_add_id(stage_1, inst, components[i]);
    }
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove_64_commands(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t components[64];
    for (int i = 0; i < 64; i ++) {
        components[i] = ecs_component_init(world, &(ecs_component_desc_t){
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
    }

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    for (int i = 0; i < 64; i ++) {
        ecs_add_id(stage_1, inst, components[i]);
    }
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove_65_commands(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t components[65];
    for (int i = 0; i < 65; i ++) {
        components[i] = ecs_component_init(world, &(ecs_component_desc_t){
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
    }

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    for (int i = 0; i < 65; i ++) {
        ecs_add_id(stage_1, inst, components[i]);
    }
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove_96_commands(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t components[96];
    for (int i = 0; i < 96; i ++) {
        components[i] = ecs_component_init(world, &(ecs_component_desc_t){
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
    }

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    for (int i = 0; i < 96; i ++) {
        ecs_add_id(stage_1, inst, components[i]);
    }
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_defer_override_after_remove_255_commands(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t components[255];
    for (int i = 0; i < 255; i ++) {
        components[i] = ecs_component_init(world, &(ecs_component_desc_t){
            .type.size = ECS_SIZEOF(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
    }

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, inst, Position, {20, 30});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, inst, Position);
    for (int i = 0; i < 255; i ++) {
        ecs_add_id(stage_1, inst, components[i]);
    }
    ecs_add(stage_1, inst, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(p != ecs_get(world, base, Position));

    ecs_fini(world);
}

void Commands_flush_stage_to_deferred_world(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *async = ecs_stage_new(world);
    ecs_add(async, e, Tag);
    test_assert(!ecs_has(world, e, Tag));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_merge(async);
    test_assert(ecs_has(stage_1, e, Tag));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Tag));

    ecs_stage_free(async);

    ecs_fini(world);
}

static void AddPosition(ecs_iter_t *it) {
    test_int(it->count, 1);
    ecs_set(it->stage, it->entities[0], Position, {10, 20});
}

void Commands_add_in_observer_during_merge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, TagA);

    ECS_OBSERVER(world, AddPosition, EcsOnAdd, TagA);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, TagA);
    test_assert(!ecs_has(stage_1, e, TagA));
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, TagA));
    test_assert(ecs_has(world, e, Position));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Commands_add_in_observer_during_merge_2_commands(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ECS_OBSERVER(world, AddPosition, EcsOnAdd, TagB);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, TagA);
    ecs_add(stage_1, e, TagB);
    test_assert(!ecs_has(stage_1, e, TagA));
    test_assert(!ecs_has(stage_1, e, TagB));
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, TagA));
    test_assert(ecs_has(world, e, TagB));
    test_assert(ecs_has(world, e, Position));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

static ECS_DECLARE(TagB);
static ECS_DECLARE(TagC);

static void AddTwoTags(ecs_iter_t *it) {
    test_int(it->count, 1);
    ecs_add(it->stage, it->entities[0], TagB);
    ecs_add(it->stage, it->entities[0], TagC);
}

void Commands_add_2_in_observer_while_on_remove_for_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG_DEFINE(world, TagB);
    ECS_TAG_DEFINE(world, TagC);

    ECS_OBSERVER(world, AddTwoTags, EcsOnRemove, TagA);

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_delete(world, e);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_2_in_observer_while_on_remove_for_delete_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG_DEFINE(world, TagB);
    ECS_TAG_DEFINE(world, TagC);

    ECS_OBSERVER(world, AddTwoTags, EcsOnRemove, TagA);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_add_pair(world, e, EcsChildOf, parent);
    ecs_delete(world, e);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_2_in_observer_while_on_remove_for_delete_recycled_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG_DEFINE(world, TagB);
    ECS_TAG_DEFINE(world, TagC);

    ECS_OBSERVER(world, AddTwoTags, EcsOnRemove, TagA);

    ecs_delete(world, ecs_new(world));

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_delete(world, e);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_2_in_observer_while_on_remove_for_deferred_delete_recycled_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG_DEFINE(world, TagB);
    ECS_TAG_DEFINE(world, TagC);

    ECS_OBSERVER(world, AddTwoTags, EcsOnRemove, TagA);

    ecs_delete(world, ecs_new(world));

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, e);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_defer_add_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_clear(stage_1, e);
    ecs_add(stage_1, e, Position);
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_cmd_after_modified(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e1, Position, {10, 20});
    ecs_modified(stage_1, e2, Position);
    ecs_set(stage_1, e2, Position, {20, 30});

    test_assert(!ecs_has(stage_1, e1, Position));
    test_assert(!ecs_has(stage_1, e2, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Commands_defer_remove_after_emplace_different_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    Position *p = ecs_emplace(stage_1, e, Position, NULL);
    p->x = 10;
    p->y = 20;
    ecs_remove(stage_1, e, Tag);
    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(ecs_has(stage_1, e, Tag));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Tag));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Commands_defer_remove_after_set_and_emplace_different_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    Position *p = ecs_emplace(stage_1, e, Position, NULL);
    p->x = 10;
    p->y = 20;
    ecs_set(stage_1, e, Velocity, {1, 2});
    ecs_remove(stage_1, e, Tag);
    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    test_assert(ecs_has(stage_1, e, Tag));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));
    test_assert(!ecs_has(world, e, Tag));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Commands_clear_after_add_to_nonempty(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, TagB);
    ecs_clear(stage_1, e);

    test_assert(ecs_has(stage_1, e, TagA));
    test_assert(!ecs_has(stage_1, e, TagB));
    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, TagA));
    test_assert(!ecs_has(world, e, TagB));

    ecs_fini(world);
}

void Commands_remove_after_add_to_nonempty(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, TagB);
    ecs_remove(stage_1, e, TagA);
    ecs_remove(stage_1, e, TagB);

    test_assert(ecs_has(stage_1, e, TagA));
    test_assert(!ecs_has(stage_1, e, TagB));
    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, TagA));
    test_assert(!ecs_has(world, e, TagB));

    ecs_fini(world);
}

void Commands_register_while_deferred_with_n_stages(void) {
    ecs_world_t *world = ecs_mini();

    ecs_set_stage_count(world, 2);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ECS_COMPONENT(stage_1, Position);
    ecs_merge(stage_1);

    test_assert(ecs_id(Position));

    ecs_fini(world);
}

static int position_velocity_observer_invoked = 0;

static void PositionVelocityObserver(ecs_iter_t *it) {
    position_velocity_observer_invoked ++;
    test_int(it->count, 1);
    
    Position *p = ecs_field(it, Position, 0);
    Velocity *v = ecs_field(it, Velocity, 1);

    test_assert(p != NULL);
    test_assert(v != NULL);

    test_int(p->x, 10);
    test_int(p->y, 20);

    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Commands_defer_2_sets_w_multi_observer(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .callback = PositionVelocityObserver,
        .events = { EcsOnSet }
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Velocity, {1, 2});
    ecs_merge(stage_1);

    test_int(position_velocity_observer_invoked, 2);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 10);
    test_int(p->y, 20);
    const Velocity *v = ecs_get(world, e, Velocity);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Commands_defer_2_ensures_w_multi_observer(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .callback = PositionVelocityObserver,
        .events = { EcsOnSet }
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        p->x = 10;
        p->y = 20;
        ecs_modified(stage_1, e, Position);
        Velocity *v = ecs_ensure(stage_1, e, Velocity);
        v->x = 1;
        v->y = 2;
        ecs_modified(stage_1, e, Velocity);
    }
    ecs_merge(stage_1);

    test_int(position_velocity_observer_invoked, 2);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 10);
    test_int(p->y, 20);
    const Velocity *v = ecs_get(world, e, Velocity);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Commands_defer_2_ensures_no_modified_w_multi_observer(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .callback = PositionVelocityObserver,
        .events = { EcsOnSet }
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        p->x = 10;
        p->y = 20;
        Velocity *v = ecs_ensure(stage_1, e, Velocity);
        v->x = 1;
        v->y = 2;
    }
    ecs_merge(stage_1);

    test_int(position_velocity_observer_invoked, 0);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 10);
    test_int(p->y, 20);
    const Velocity *v = ecs_get(world, e, Velocity);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

void Commands_exists_remove_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    ecs_set(stage_1, e, Position, {5, 6});
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_absent_remove_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    ecs_set(stage_1, e, Position, {5, 6});
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_exists_set_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {5, 6});
    ecs_remove(stage_1, e, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p == NULL);

    ecs_fini(world);
}

void Commands_absent_set_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {5, 6});
    ecs_remove(stage_1, e, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p == NULL);

    ecs_fini(world);
}

void Commands_exists_set_w_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        ecs_set(stage_1, e, Position, {5, 6});
        Position *p = ecs_ensure(stage_1, e, Position);
        p->x = 11;
    }
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 11);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_exists_remove_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 5;
        p->y = 6;
    }
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_absent_remove_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 5;
        p->y = 6;
    }
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_exists_ensure_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 5;
        p->y = 6;
    }
    ecs_remove(stage_1, e, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p == NULL);

    ecs_fini(world);
}

void Commands_absent_ensure_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 5;
        p->y = 6;
    }
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_remove(stage_1, e, Position);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p == NULL);

    ecs_fini(world);
}

void Commands_absent_set_invoke_on_set(void) {
    ecs_world_t *world = ecs_mini();
    on_set_invoked = 0;

    ECS_COMPONENT(world, Position);
    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Position);

    ecs_entity_t e = ecs_new(world);

    /* create the component */
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {1, 2});

    /* OnSet should not be run until defer has completed */
    test_int(on_set_invoked, 0);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_int(on_set_invoked, 1);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Commands_exists_set_invoke_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    on_set_invoked = 0;

    /* create the component */
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {5, 6});

    /* OnSet should not be run until defer has completed */
    test_int(on_set_invoked, 0);
    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_int(on_set_invoked, 1);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_defer_ensure_no_on_set(void) {
    ecs_world_t *world = ecs_mini();
    on_set_invoked = 0;

    ECS_COMPONENT(world, Position);
    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Position);

    ecs_entity_t e = ecs_new(world);

    /* create the component */
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        p->x = 1;
        p->y = 2;
    }
    test_assert(!ecs_has(stage_1, e, Position));
    test_int(on_set_invoked, 0);
    ecs_merge(stage_1);
    test_int(on_set_invoked, 0);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Commands_defer_existing_ensure_no_on_set(void) {
    ecs_world_t *world = ecs_mini();
    on_set_invoked = 0;

    ECS_COMPONENT(world, Position);
    ECS_OBSERVER(world, OnSetTestInvoked, EcsOnSet, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    /* create the component */
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        p->x = 1;
        p->y = 2;
    }
    test_assert(ecs_has(stage_1, e, Position));
    test_int(on_set_invoked, 0);
    ecs_merge(stage_1);
    test_int(on_set_invoked, 0);

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Commands_ensure_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {1, 2}));
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
        p->x = 5;
        p->y = 6;
    }

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(!ecs_owns(stage_1, e, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 5);
    test_int(p->y, 6);

    const Position *bp = ecs_get(world, base, Position);
    test_assert(p != bp);
    test_int(bp->x, 1);
    test_int(bp->y, 2);

    ecs_fini(world);
}

void Commands_set_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {1, 2}));
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        ecs_set(stage_1, e, Position, {5, 6});
    }

    test_assert(ecs_has(stage_1, e, Position));
    test_assert(!ecs_owns(stage_1, e, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 5);
    test_int(p->y, 6);

    const Position *bp = ecs_get(world, base, Position);
    test_assert(p != bp);
    test_int(bp->x, 1);
    test_int(bp->y, 2);

    ecs_fini(world);
}

void Commands_absent_ensure_for_entity_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Tag);
    test_assert(e != 0);
    
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

static int set_position_invoked = 0;
static int set_velocity_invoked = 0;

static void set_position_hook(ecs_iter_t *it) {
    set_position_invoked ++;
}

static void set_velocity_hook(ecs_iter_t *it) {
    set_velocity_invoked ++;
}

void Commands_defer_2_sets_w_observer_same_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms[0].id = ecs_id(Position),
        .events = { EcsOnSet },
        .callback = set_position_hook
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Position, {20, 30});
    ecs_merge(stage_1);

    test_assert(set_position_invoked != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 30);

    ecs_fini(world);
}

void Commands_defer_2_sets_w_observer_other_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms[0].id = ecs_id(Position),
        .events = { EcsOnSet },
        .callback = set_position_hook
    });

    ecs_observer(world, {
        .query.terms[0].id = ecs_id(Velocity),
        .events = { EcsOnSet },
        .callback = set_velocity_hook
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Velocity, {1, 2});
    ecs_merge(stage_1);

    test_assert(set_position_invoked != 0);
    test_assert(set_velocity_invoked != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

static int remove_tag_invoked = 0;
static void remove_tag(ecs_iter_t *it) {
    remove_tag_invoked ++;
}

void Commands_on_remove_after_deferred_clear_and_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    ecs_observer(world, {
        .query.terms[0].id = TagA,
        .events = { EcsOnRemove },
        .callback = remove_tag
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);
    ecs_add(world, e, TagB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_clear(stage_1, e);
    ecs_add(stage_1, e, TagC);
    test_int(remove_tag_invoked, 0);
    ecs_merge(stage_1);
    test_int(remove_tag_invoked, 1);

    test_assert(!ecs_has(world, e, TagA));
    test_assert(!ecs_has(world, e, TagB));
    test_assert(ecs_has(world, e, TagC));

    ecs_fini(world);
}

static void Recycle(ecs_iter_t *it) {
    ecs_new(it->stage);
    *(ecs_entity_t*)it->ctx = ecs_new(it->stage);
}

void Commands_defer_delete_recycle_same_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t e2 = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Foo) }
        },
        .events = { EcsOnAdd },
        .callback = Recycle,
        .ctx = &e1
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, parent);
    ecs_add(stage_1, e2, Foo);
    ecs_add(stage_1, e1, Bar);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e1));
    test_assert((uint32_t)e1 != e1);
    test_assert(ecs_has(world, e2, Foo));

    ecs_fini(world);
}

static ECS_COMPONENT_DECLARE(Velocity);

static void AddWhileSuspended(ecs_iter_t *it) {
    for (int i = 0; i < it->count; i ++) {
        ecs_add(it->stage, it->entities[i], Velocity);
    }
}

void Commands_observer_while_defer_suspended(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = AddWhileSuspended,
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_on_add_hook_while_defer_suspended(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_set_hooks(world, Position, {
        .on_add = AddWhileSuspended
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_on_set_hook_while_defer_suspended(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_set_hooks(world, Position, {
        .on_set = AddWhileSuspended
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_on_remove_hook_while_defer_suspended(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_set_hooks(world, Position, {
        .on_remove = AddWhileSuspended
    });

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    test_assert(ecs_has(world, e, Position));
    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

static int on_set_is_deferred_invoked = 0;
static int dummy_observer_invoked = 0;
static ECS_TAG_DECLARE(Foo);
static ECS_TAG_DECLARE(Bar);

static void OnSetIsDeferred(ecs_iter_t *it) {
    on_set_is_deferred_invoked ++;
    test_int(it->count, 1);
    ecs_table_t *t = ecs_get_table(it->stage, it->entities[0]);
    ecs_add(it->stage, it->entities[0], Bar);
    ecs_remove(it->stage, it->entities[0], Foo);
    test_assert(t == ecs_get_table(it->stage, it->entities[0]));
}

static void DummyObserver(ecs_iter_t *it) {
    dummy_observer_invoked ++;
}

void Commands_on_set_hook_batched_is_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG_DEFINE(world, Foo);
    ECS_TAG_DEFINE(world, Bar);
    ECS_TAG(world, Tag);

    ecs_set_hooks(world, Position, {
        .on_set = OnSetIsDeferred
    });

    ECS_OBSERVER(world, DummyObserver, EcsOnSet, Position);

    ecs_entity_t e = ecs_new_w(world, Bar);
    ecs_add(world, e, Position);

    test_int(on_set_is_deferred_invoked, 0);
    test_int(dummy_observer_invoked, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Tag);
    ecs_modified(stage_1, e, Position);
    test_int(on_set_is_deferred_invoked, 0);
    test_int(dummy_observer_invoked, 0);
    ecs_merge(stage_1);

    test_int(on_set_is_deferred_invoked, 1);
    test_int(dummy_observer_invoked, 1);

    test_assert(ecs_has(world, e, Tag));
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Commands_add_path(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_path(stage_1, e, p, "foo");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo == e);

    char *path = ecs_get_path(world, e);
    test_assert(path != NULL);
    test_str(path, "p.foo");
    ecs_os_free(path);

    ecs_fini(world);
}

void Commands_add_path_to_deleted_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p);
    ecs_add_path(stage_1, e, p, "foo");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo == 0);

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_path_nested(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_path(stage_1, e, p, "foo.bar");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo != 0);

    char *path = ecs_get_path(world, e);
    test_assert(path != NULL);
    test_str(path, "p.foo.bar");
    ecs_os_free(path);

    ecs_fini(world);
}

void Commands_add_path_nested_to_deleted_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p);
    ecs_add_path(stage_1, e, p, "foo.bar");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo == 0);

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_path_nested_to_created_deleted_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t foo = ecs_entity(stage_1, { .name = "p.foo" });
    ecs_delete(stage_1, foo);
    ecs_add_path(stage_1, e, p, "foo.bar");
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, foo));

    ecs_fini(world);
}

void Commands_add_path_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_path(s, e, p, "foo");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo == e);

    char *path = ecs_get_path(world, e);
    test_assert(path != NULL);
    test_str(path, "p.foo");
    ecs_os_free(path);

    ecs_fini(world);
}

void Commands_add_path_to_deleted_parent_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p);
    ecs_add_path(s, e, p, "foo");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo == 0);

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_path_nested_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_path(s, e, p, "foo.bar");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo != 0);

    char *path = ecs_get_path(world, e);
    test_assert(path != NULL);
    test_str(path, "p.foo.bar");
    ecs_os_free(path);

    ecs_fini(world);
}

void Commands_add_path_nested_to_deleted_parent_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p);
    ecs_add_path(s, e, p, "foo.bar");
    ecs_merge(stage_1);

    ecs_entity_t foo = ecs_lookup(world, "p.foo");
    test_assert(foo == 0);

    test_assert(!ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_add_path_nested_to_created_deleted_parent_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *s = ecs_get_stage(world, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t foo = ecs_entity(s, { .name = "p.foo" });
    ecs_delete(s, foo);
    ecs_add_path(s, e, p, "foo.bar");
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, p));
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, foo));

    ecs_fini(world);
}

void Commands_defer_emplace_w_arg(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        p->x = 1; p->y = 2;
        test_bool(is_new, true);
    }
    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        p->x = 10; p->y = 20;
        test_bool(is_new, true); /* Might change after cmd queue temp storage refactor */
    }
    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Commands_defer_emplace_existing_w_arg(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        p->x = 1; p->y = 2;
        test_bool(is_new, false);
    }
    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        p->x = 10; p->y = 20;
        test_bool(is_new, false); /* Might change after cmd queue temp storage refactor */
    }
    test_assert(ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

static int mixed_observer_invoked = 0;
static int mixed_observer_on_add_invoked = 0;
static int mixed_observer_on_set_invoked = 0;

static void MixedObserver(ecs_iter_t *it) {
    test_int(it->count, 1);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    mixed_observer_invoked ++;

    if (it->event == EcsOnAdd) {
        mixed_observer_on_add_invoked ++;
    } else if (it->event == EcsOnSet) {
        mixed_observer_on_set_invoked ++;
    }
}

void Commands_mixed_on_add_on_set_w_set_w_batching(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Foo }},
        .callback = MixedObserver,
        .events = { EcsOnSet }
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Foo);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_merge(stage_1);

    test_int(mixed_observer_invoked, 2);
    test_int(mixed_observer_on_add_invoked, 1);
    test_int(mixed_observer_on_set_invoked, 1);

    ecs_fini(world);
}

void Commands_mixed_on_add_on_set_w_emplace(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Foo }},
        .callback = MixedObserver,
        .events = { EcsOnSet }
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Foo);
    Position *p = ecs_emplace(stage_1, e, Position, NULL);
    p->x = 10;
    p->y = 20;
    ecs_modified(stage_1, e, Position);
    ecs_merge(stage_1);

    test_int(mixed_observer_invoked, 1);
    test_int(mixed_observer_on_add_invoked, 0); /* Entity didn't have component yet */
    test_int(mixed_observer_on_set_invoked, 1);

    ecs_fini(world);
}

void Commands_add_isa_set_w_override_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t i = ecs_new(stage_1);
    ecs_add_pair(stage_1, i, EcsIsA, p);
    ecs_set(stage_1, i, Position, {20, 30});
    test_assert(!ecs_has_pair(stage_1, i, EcsIsA, p));
    test_assert(!ecs_has(stage_1, i, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has_pair(world, i, EcsIsA, p));
    test_assert(ecs_has(world, i, Position));
    
    const Position *ptr = ecs_get(world, i, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 30);

    ecs_fini(world);
}

void Commands_add_set_isa_w_override_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t i = ecs_new(stage_1);
    ecs_set(stage_1, i, Position, {20, 30});
    ecs_add_pair(stage_1, i, EcsIsA, p);
    test_assert(!ecs_has_pair(stage_1, i, EcsIsA, p));
    test_assert(!ecs_has(stage_1, i, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has_pair(world, i, EcsIsA, p));
    test_assert(ecs_has(world, i, Position));
    
    const Position *ptr = ecs_get(world, i, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 20);
    test_int(ptr->y, 30);

    ecs_fini(world);
}

void Commands_add_batched_set_with(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsWith, ecs_id(Velocity));

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Foo);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Commands_defer_emplace_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {0, 0}));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    {
        Position *p = ecs_emplace(stage_1, e, Position, NULL);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    ecs_merge(stage_1);
    
    test_assert(ecs_has(world, e, Position));
    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Commands_defer_emplace_2nd(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {30, 40}));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e1, Position, &is_new);
        test_bool(is_new, false);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e2, Position, &is_new);
        test_bool(is_new, false);
        test_int(p->x, 30); test_int(p->y, 40);
    }

    ecs_merge(stage_1);

    ecs_fini(world);
}

static void RemoveVelocity(ecs_iter_t *it) {
    test_int(it->count, 1);
    ecs_remove(it->stage, it->entities[0], Velocity);
}

void Commands_batched_w_table_change_in_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = RemoveVelocity
    });

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = DummyObserver
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Position);
    ecs_add(world, e1, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e1, Position);
    ecs_add(stage_1, e1, Foo);
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e1, Foo));
    test_assert(!ecs_has(world, e1, Position));
    test_assert(!ecs_has(world, e1, Velocity));

    ecs_fini(world);
}

void Commands_redefine_named_in_threaded_app(void) {
    ecs_world_t *world = ecs_init();

    ecs_set_threads(world, 2);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t c1 = ecs_entity(stage_1, { .name = "parent.child_1" });
    ecs_entity_t c2 = ecs_entity(stage_1, { .name = "parent.child_2" });
    ecs_merge(stage_1);

    ecs_entity_t p1 = ecs_get_target(world, c1, EcsChildOf, 0);
    test_assert(p1 != 0);
    ecs_entity_t p2 = ecs_get_target(world, c2, EcsChildOf, 0);
    test_assert(p2 != 0);
    test_assert(p1 == p2);

    ecs_fini(world);
}

void Commands_batched_cmd_w_component_init(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_add(stage_1, parent, Foo);

    ecs_entity_t comp = ecs_component(stage_1, {
        .entity = ecs_entity(stage_1, {
            .parent = parent,
            .name = "Bar"
        }),
        .type.size = 4,
        .type.alignment = 4
    });

    test_assert(comp != 0);
    test_str(ecs_get_name(stage_1, comp), "Bar");
    {
        const EcsComponent *ptr = ecs_get(stage_1, comp, EcsComponent);
        test_assert(ptr != NULL);
        test_int(ptr->size, 4);
        test_int(ptr->alignment, 4);
    }

    ecs_merge(stage_1);

    ecs_fini(world);
}

typedef struct TestNestEvent {
    int32_t depth;
} TestNestEvent;

static ECS_COMPONENT_DECLARE(TestNestEvent);

static int test_nest_invoked = 0;

static void test_nest_observer(ecs_iter_t *it) {
    TestNestEvent *param = it->param;

    TestNestEvent evt = { .depth = param->depth - 1 };

    test_nest_invoked ++;

    if (param->depth) {
        ecs_enqueue(it->stage, &(ecs_event_desc_t) {
            .event = ecs_id(TestNestEvent),
            .param = &evt,
            .entity = EcsAny
        });
    }
}

void Commands_deep_command_nesting(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, TestNestEvent);

    ecs_observer(world, {
        .events = { ecs_id(TestNestEvent) },
        .query = { .terms = {{ .id = EcsAny }}},
        .callback = test_nest_observer
    });

    ecs_log_set_level(0);
    ecs_emit(world, &(ecs_event_desc_t) {
        .event = ecs_id(TestNestEvent),
        .param = &(TestNestEvent){ .depth = 32 },
        .entity = EcsAny
    });

    test_int(test_nest_invoked, 33);

    ecs_log_set_level(-1);

    ecs_fini(world);
}

void Commands_ensure_from_2_stages(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);

    ecs_set_stage_count(world, 2);
    ecs_world_t *s1 = ecs_get_stage(world, 0);
    ecs_world_t *s2 = ecs_get_stage(world, 1);

    ecs_readonly_begin(world, false);

    ecs_ensure(s1, e, Position);
    ecs_ensure(s2, e, Position);
    ecs_add(s2, e, Foo);

    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Foo));

    ecs_readonly_end(world);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Foo));

    ecs_fini(world);
}

static ECS_COMPONENT_DECLARE(Velocity);

static void remove_velocity(ecs_iter_t *it) {
    ecs_remove(it->stage, it->entities[0], Velocity);
}

void Commands_batch_w_old_and_recycled_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = remove_velocity
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_entity_t grandchild = ecs_new(world);
    ecs_add_pair(world, grandchild, EcsChildOf, child);
    ecs_add(world, grandchild, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(world, child);
    ecs_entity_t child_2 = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t e = ecs_new(stage_1);
    ecs_add(stage_1, e, Position);

    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);

    test_assert(ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, child_2));
    test_assert(!ecs_is_alive(world, grandchild));
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_has_pair(world, child_2, EcsChildOf, parent));
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_batch_w_two_named_entities_one_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e1 = ecs_entity(world, { .name = "a" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "b" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_add_pair(stage_1, e1, EcsChildOf, parent); // to trigger reparenting
    ecs_add(stage_1, e1, Position); // to create batch

    ecs_add(stage_1, e2, Position);
    ecs_add(stage_1, e2, Velocity); // to create batch

    ecs_merge(stage_1);

    test_assert(ecs_has_pair(world, e1, EcsChildOf, parent));
    test_assert(ecs_has(world, e1, Position));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Velocity));

    ecs_fini(world);
}

void Commands_batch_w_two_named_entities_one_reparent_w_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e1 = ecs_entity(world, { .name = "a" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "b" });

    ecs_add_pair(world, e1, EcsChildOf, parent);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_remove_pair(stage_1, e1, EcsChildOf, parent); // to trigger reparenting
    ecs_add(stage_1, e1, Position); // to create batch

    ecs_add(stage_1, e2, Position);
    ecs_add(stage_1, e2, Velocity); // to create batch

    ecs_merge(stage_1);

    test_assert(!ecs_has_pair(world, e1, EcsChildOf, parent));
    test_assert(ecs_has(world, e1, Position));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Velocity));

    ecs_fini(world);
}

void Commands_batch_new_w_parent_w_name(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new_w_pair(stage_1, EcsChildOf, parent);
    ecs_set_name(stage_1, e, "Foo");

    test_assert(!ecs_has_pair(stage_1, e, EcsChildOf, parent));
    test_assert(ecs_get_name(stage_1, e) == NULL);

    ecs_merge(stage_1);

    test_assert(ecs_has_pair(world, e, EcsChildOf, parent));
    test_str(ecs_get_name(world, e), "Foo");

    ecs_fini(world);
}

void Commands_enable_component_from_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsCanToggle);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_set_stage_count(world, 2);
    ecs_world_t *s = ecs_get_stage(world, 1);

    test_bool(true, ecs_is_enabled(world, e, Position));

    ecs_world_t *stage_1 = ecs_is_stage(s) ? s : ecs_get_stage(s, 0);

    ecs_enable_component(stage_1, e, Position, false);

    test_bool(true, ecs_is_enabled(world, e, Position));

    ecs_merge(stage_1);

    test_bool(false, ecs_is_enabled(world, e, Position));

    ecs_fini(world);
}

static int replace_Position_invoked = 0;

static void replace_Position(ecs_iter_t *it) {
    Position *old = ecs_field(it, Position, 0);
    Position *new = ecs_field(it, Position, 1);

    test_int(it->count, 1);

    switch(replace_Position_invoked) {
    case 0:
        test_int(old->x, 0); test_int(old->y, 0);
        test_int(new->x, 10); test_int(new->y, 20);
        break;
    case 1:
        test_int(old->x, 10); test_int(old->y, 20);
        test_int(new->x, 11); test_int(new->y, 21);
        break;
    case 2:
        test_int(old->x, 11); test_int(old->y, 21);
        test_int(new->x, 12); test_int(new->y, 22);
        break;
    default:
        test_assert(false);
        break;
    }

    replace_Position_invoked ++;
}

void Commands_on_replace_w_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    test_int(replace_Position_invoked, 0);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Position, {11, 21});
    test_int(replace_Position_invoked, 0);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 2);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 11); test_int(p->y, 21);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(replace_Position_invoked, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {11, 21});
    test_int(replace_Position_invoked, 1);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 2);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 11); test_int(p->y, 21);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_existing_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(replace_Position_invoked, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {11, 21});
    ecs_set(stage_1, e, Position, {12, 22});
    test_int(replace_Position_invoked, 1);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 3);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 12); test_int(p->y, 22);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Velocity, {1, 2});
    test_int(replace_Position_invoked, 0);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }
    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_batched_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Position, {11, 21});
    ecs_set(stage_1, e, Velocity, {1, 2});
    test_int(replace_Position_invoked, 0);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 2);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 11); test_int(p->y, 21);
    }
    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_batched_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(replace_Position_invoked, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {11, 21});
    ecs_set(stage_1, e, Velocity, {1, 2});
    test_int(replace_Position_invoked, 1);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 2);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 11); test_int(p->y, 21);
    }
    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Commands_on_replace_w_set_batched_existing_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = replace_Position,
    });

    ecs_entity_t e = ecs_new(world);
    test_int(replace_Position_invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(replace_Position_invoked, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {11, 21});
    ecs_set(stage_1, e, Position, {12, 22});
    ecs_set(stage_1, e, Velocity, {1, 2});
    test_int(replace_Position_invoked, 1);
    ecs_merge(stage_1);
    test_int(replace_Position_invoked, 3);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 12); test_int(p->y, 22);
    }
    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Commands_set_existing_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_remove(stage_1, e, EcsParent);
        ecs_set(stage_1, e, Position, {30, 40});
    ecs_merge(stage_1);

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_fini(world);
}

void Commands_set_existing_after_remove_move_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_add(stage_1, e, Foo);
        ecs_remove(stage_1, e, Position);
        ecs_set(stage_1, e, Position, {30, 40});
    ecs_merge(stage_1);

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_fini(world);
}

void Commands_set_existing_after_remove_w_is_a(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, EcsIsA, p);
    ecs_set(world, e, Position, {10, 20});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_remove(stage_1, e, EcsParent);
        ecs_set(stage_1, e, Position, {30, 40});
    ecs_merge(stage_1);

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_fini(world);
}

void Commands_set_existing_after_remove_w_is_a_move_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, EcsIsA, p);
    ecs_set(world, e, Position, {10, 20});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_add(stage_1, e, Foo);
        ecs_remove(stage_1, e, Position);
        ecs_set(stage_1, e, Position, {30, 40});
    ecs_merge(stage_1);

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_fini(world);
}

void Commands_set_existing_after_remove_2_stages(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);

    ecs_world_t *stage_a = ecs_get_stage(world, 0);
    ecs_world_t *stage_b = ecs_get_stage(world, 1);

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_readonly_begin(world, false);
        ecs_add(stage_a, e, Foo);
        ecs_remove(stage_a, e, Position);
        ecs_set(stage_b, e, Position, {30, 40});
    ecs_readonly_end(world);

    test_assert(ecs_has(world, e, Foo));

    const Position *ptr = ecs_get(world, e, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 30);
    test_int(ptr->y, 40);

    ecs_fini(world);
}


static int on_replace_grow_table_invoked = 0;
static ecs_entity_t on_replace_grow_table_tag = 0;
static ecs_id_t on_replace_grow_table_pos = 0;

static void OnReplaceGrowTable(ecs_iter_t *it) {
    if (on_replace_grow_table_invoked++) {
        return;
    }
    int i;
    for (i = 0; i < 100; i++) {
        ecs_entity_t x = ecs_new(it->stage);
        ecs_add_id(it->stage, x, on_replace_grow_table_tag);
        ecs_add_id(it->stage, x, on_replace_grow_table_pos);
    }
}

void Commands_on_replace_w_set_batched_grow_table_in_hook(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor,
        .on_replace = OnReplaceGrowTable,
    });

    on_replace_grow_table_invoked = 0;
    on_replace_grow_table_tag = Tag;
    on_replace_grow_table_pos = ecs_id(Position);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Tag);
    ecs_set(stage_1, e, Position, {10, 20});
    test_int(on_replace_grow_table_invoked, 0);
    ecs_merge(stage_1);
    test_int(on_replace_grow_table_invoked, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

static int defer_batched_add_after_delete_invoked = 0;

static void DeferBatchedAddAfterDeleteObserver(ecs_iter_t *it) {
    defer_batched_add_after_delete_invoked ++;
}

void Commands_defer_batched_add_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_observer(world, {
        .query.terms = {{ TagB }},
        .events = { EcsOnAdd },
        .callback = DeferBatchedAddAfterDeleteObserver
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, TagA);
    ecs_delete(stage_1, e);
    ecs_add(stage_1, e, TagB);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e));
    test_int(defer_batched_add_after_delete_invoked, 0);

    ecs_fini(world);
}

void Commands_defer_ensure_dont_fragment_w_set(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {1, 2});
    Velocity *v = ecs_ensure_id(stage_1, e, ecs_id(Velocity), sizeof(Velocity));
    v->x = 10;
    v->y = 20;
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has_id(world, e, ecs_id(Velocity)));

    const Velocity *vp = ecs_get_id(world, e, ecs_id(Velocity));
    test_assert(vp != NULL);
    test_int(vp->x, 10);
    test_int(vp->y, 20);

    ecs_fini(world);
}

void Commands_defer_add_remove_childof_w_dont_fragment(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Velocity);
    ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new(world);
    ecs_add_id(world, c, ecs_id(Velocity));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, c, EcsChildOf, p);
    ecs_remove_pair(stage_1, c, EcsChildOf, EcsWildcard);
    ecs_merge(stage_1);

    test_assert(!ecs_has_pair(world, c, EcsChildOf, EcsWildcard));

    ecs_fini(world);
}

void Commands_defer_remove_dont_fragment_on_cascade_deleted_child(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Velocity);
    ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t del = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_entity_t other = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, del);
    ecs_add_id(stage_1, other, ecs_id(Velocity));
    ecs_remove_id(stage_1, child, ecs_id(Velocity));
    ecs_add_pair(stage_1, child, EcsChildOf, del);
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

typedef struct CommandOrder {
    ecs_entity_t tags[3];
    ecs_entity_t entities[2];
    int32_t values[6];
    int32_t count;
} CommandOrder;

static void RecordCommandOrder(ecs_iter_t *it) {
    CommandOrder *ctx = it->ctx;
    test_assert(it->stage != it->world);
    test_assert(ecs_get_world(it->stage) == it->world);
    test_assert(ecs_is_stage(it->stage));
    test_assert(!ecs_is_stage(it->world));
    int32_t tag = 0;
    while (ctx->tags[tag] != it->event_id) {
        tag ++;
        test_assert(tag < 3);
    }
    for (int32_t i = 0; i < it->count; i ++) {
        test_assert(ctx->count < 6);
        ctx->values[ctx->count ++] =
            (it->entities[i] == ctx->entities[1] ? 3 : 0) + tag;
        if (tag < 2) {
            ecs_add_id(it->stage, it->entities[i], ctx->tags[tag + 1]);
        }
    }
}

void Commands_observer_commands_before_next_command(void) {
    ecs_world_t *world = ecs_mini();
    ecs_set_stage_count(world, 2);
    ecs_world_t *stages[] = {
        ecs_get_stage(world, 0), ecs_get_stage(world, 1), ecs_stage_new(world)
    };
    CommandOrder ctx = {0};
    for (int32_t i = 0; i < 3; i ++) {
        ctx.tags[i] = ecs_new(world);
        ecs_observer(world, {
            .query.terms = {{ .id = ctx.tags[i] }},
            .events = { EcsOnAdd },
            .callback = RecordCommandOrder,
            .ctx = &ctx
        });
    }
    for (int32_t s = 0; s < 3; s ++) {
        ecs_world_t *stage = stages[s];
        ctx.count = 0;
        for (int32_t i = 0; i < 2; i ++) {
            ctx.entities[i] = ecs_new(world);
            ecs_add_id(stage, ctx.entities[i], ctx.tags[0]);
        }
        test_int(ctx.count, 0);
        ecs_merge(stage);
        test_int(ctx.count, 6);
        for (int32_t i = 0; i < 6; i ++) {
            test_int(ctx.values[i], i);
        }
    }
    ecs_stage_free(stages[2]);
    ecs_fini(world);
}

static void NestedCommandQueue(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    int32_t *count = it->ctx;
    for (int32_t i = 0; i < it->count; i ++) {
        test_int(p[i].x, *count);
        (*count) ++;
        if (p[i].x < 31) {
            ecs_set_id(it->stage, it->entities[i], it->event_id,
                sizeof(Position), &(Position){p[i].x + 1, 0});
        }
    }
}

void Commands_nested_observer_command_queues(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = NestedCommandQueue,
        .ctx = &count
    });
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_entity_t e = ecs_new(world);
    ecs_set(stage, e, Position, {0, 0});
    test_int(count, 0);
    ecs_merge(stage);
    test_int(count, 32);
    test_int(ecs_get(world, e, Position)->x, 31);
    count = 0;
    ecs_set(stage, e, Position, {0, 0});
    ecs_merge(stage);
    test_int(count, 32);
    ecs_fini(world);
}

static void OnRemoveStorePosition(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    Position *result = it->ctx;
    test_int(it->count, 1);
    *result = p[0];
}

void Commands_defer_remove_override_on_remove_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Position removed = {0, 0};
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = OnRemoveStorePosition,
        .ctx = &removed
    });

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab, Position, {20, 0});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_set(world, e, Position, {40, 0});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Position);
    test_int(removed.x, 0);
    ecs_merge(stage);

    test_int(removed.x, 40);

    ecs_fini(world);
}

static void CountEvent(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    (*count) += it->count;
}

void Commands_defer_remove_add_on_remove_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    int32_t on_add = 0, on_remove = 0;
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = CountEvent,
        .ctx = &on_add
    });
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = CountEvent,
        .ctx = &on_remove
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(on_add, 1);
    test_int(on_remove, 0);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Position);
    ecs_add(stage, e, Position);
    ecs_merge(stage);

    test_int(on_add, 2);
    test_int(on_remove, 1);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_remove_add_remove_on_remove_count(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    int32_t on_remove = 0;
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = CountEvent,
        .ctx = &on_remove
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Position);
    ecs_add(stage, e, Position);
    ecs_remove(stage, e, Position);
    ecs_merge(stage);

    test_int(on_remove, 2);
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_remove_set_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    ecs_set(stage, e, Position, {5, 6});
    ecs_merge(stage);

    test_assert(!ecs_has(world, e, Velocity));
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_defer_remove_two_set_removed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Position);
    ecs_remove(stage, e, Velocity);
    ecs_set(stage, e, Position, {5, 6});
    ecs_merge(stage);

    test_assert(!ecs_has(world, e, Velocity));
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_defer_remove_two_set_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});
    ecs_set(world, e, Mass, {5});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    ecs_remove(stage, e, Mass);
    ecs_set(stage, e, Position, {5, 6});
    ecs_merge(stage);

    test_assert(!ecs_has(world, e, Velocity));
    test_assert(!ecs_has(world, e, Mass));
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_defer_remove_ensure_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    Position *p = ecs_ensure(stage, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);
    p->x ++;
    ecs_merge(stage);

    test_assert(!ecs_has(world, e, Velocity));
    const Position *pp = ecs_get(world, e, Position);
    test_assert(pp != NULL);
    test_int(pp->x, 2);
    test_int(pp->y, 2);

    ecs_fini(world);
}

void Commands_defer_remove_two_ensure_other(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});
    ecs_set(world, e, Mass, {5});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    ecs_remove(stage, e, Mass);
    Position *p = ecs_ensure(stage, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);
    p->x ++;
    ecs_merge(stage);

    test_assert(!ecs_has(world, e, Velocity));
    test_assert(!ecs_has(world, e, Mass));
    const Position *pp = ecs_get(world, e, Position);
    test_assert(pp != NULL);
    test_int(pp->x, 2);
    test_int(pp->y, 2);

    ecs_fini(world);
}

void Commands_defer_remove_two_ensure_removed_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    ecs_remove(stage, e, Position);
    Position *p = ecs_ensure(stage, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    ecs_merge(stage);

    test_assert(!ecs_has(world, e, Velocity));
    test_assert(ecs_owns(world, e, Position));
    const Position *pp = ecs_get(world, e, Position);
    test_assert(pp != NULL);
    test_int(pp->x, 10);
    test_int(pp->y, 20);

    ecs_fini(world);
}

void Commands_defer_remove_wildcard_set_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, TgtA, {1, 2});
    ecs_set_pair(world, e, Position, TgtB, {3, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove_pair(stage, e, ecs_id(Position), EcsWildcard);
    ecs_set_pair(stage, e, Position, TgtA, {5, 6});
    ecs_merge(stage);

    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    const Position *p = ecs_get_pair(world, e, Position, TgtA);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_defer_set_interleaved_entities(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_set(stage, e1, Position, {1, 2});
    ecs_set(stage, e2, Position, {3, 4});
    ecs_set(stage, e3, Position, {5, 6});
    ecs_set(stage, e3, Velocity, {7, 8});
    ecs_set(stage, e1, Velocity, {9, 10});
    ecs_remove(stage, e2, Position);
    ecs_set(stage, e2, Velocity, {11, 12});
    ecs_merge(stage);

    test_assert(ecs_has(world, e1, Position));
    test_assert(!ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    const Position *p = ecs_get(world, e1, Position);
    test_int(p->x, 1); test_int(p->y, 2);
    p = ecs_get(world, e3, Position);
    test_int(p->x, 5); test_int(p->y, 6);

    const Velocity *v = ecs_get(world, e1, Velocity);
    test_int(v->x, 9); test_int(v->y, 10);
    v = ecs_get(world, e2, Velocity);
    test_int(v->x, 11); test_int(v->y, 12);
    v = ecs_get(world, e3, Velocity);
    test_int(v->x, 7); test_int(v->y, 8);

    ecs_fini(world);
}

void Commands_defer_remove_ensure_removed_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, e, Position, {1, 2});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Position);
    Position *p = ecs_ensure(stage, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    ecs_merge(stage);

    test_assert(ecs_owns(world, e, Position));
    const Position *pp = ecs_get(world, e, Position);
    test_assert(pp != NULL);
    test_int(pp->x, 10);
    test_int(pp->y, 20);

    ecs_fini(world);
}

void Commands_defer_ensure_remove_wildcard_ensure_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    Position *p = ecs_ensure_pair(stage, e, Position, Tgt);
    p->x = 10;
    p->y = 20;
    ecs_remove_pair(stage, e, ecs_id(Position), EcsWildcard);
    p = ecs_ensure_pair(stage, e, Position, Tgt);
    p->x = 30;
    p->y = 40;
    ecs_merge(stage);

    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));
    const Position *pp = ecs_get_pair(world, e, Position, Tgt);
    test_assert(pp != NULL);
    test_int(pp->x, 30);
    test_int(pp->y, 40);

    ecs_fini(world);
}

void Commands_defer_remove_two_set_other_get_before_merge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});
    ecs_set(world, e, Mass, {5});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    ecs_remove(stage, e, Mass);
    ecs_set(stage, e, Position, {5, 6});

    const Position *p = ecs_get(stage, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_merge(stage);

    p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_fini(world);
}

void Commands_stage_free_w_pending_commands(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage = ecs_stage_new(world);
    ecs_add(stage, e, Tag);
    ecs_set(stage, e, Position, {10, 20});
    ecs_stage_free(stage);

    test_assert(!ecs_has(world, e, Tag));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

static void Commands_set_name_on_stage(ecs_iter_t *it) {
    ecs_world_t *stage = ecs_get_stage(it->world, 0);
    for (int i = 0; i < it->count; i ++) {
        ecs_set_name(stage, it->entities[i], "foo");
    }
}

void Commands_discard_set_name_cmd_during_fini(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_set_hooks(world, Position, { .on_remove = Commands_set_name_on_stage });
    ecs_set(world, ecs_id(Position), Position, {1, 2});

    ecs_fini(world);
    test_assert(true);
}

void Commands_merge_cmds_for_deleted_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add_id(stage, e, EcsPrefab);
    ecs_set(stage, e, Position, {1, 2});
    Velocity ev = {3, 4};
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = ecs_id(Velocity), .entity = e, .param = &ev });
    ecs_delete(world, ecs_id(Position));
    ecs_delete(world, ecs_id(Velocity));
    ecs_merge(stage);

    test_assert(ecs_has_id(world, e, EcsPrefab));

    ecs_fini(world);
}

void Commands_merge_event_cmd_for_deleted_event_type(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);
    ecs_add_pair(world, ecs_id(Velocity), EcsChildOf, parent);

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    Velocity ev = {3, 4};
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = ecs_id(Velocity), .entity = e, .param = &ev });
    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, ecs_id(Velocity)));
    ecs_merge(stage);

    test_assert(ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_discard_event_cmd_for_deleted_event_type(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);

    ecs_entity_t parent = ecs_new(world);
    ecs_add_pair(world, ecs_id(Velocity), EcsChildOf, parent);

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    Velocity ev = {3, 4};
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = ecs_id(Velocity), .entity = e, .param = &ev });
    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, ecs_id(Velocity)));
    ecs_delete(world, e);
    ecs_merge(stage);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

static int deleted_component_dtor_invoked = 0;

static void deleted_component_dtor(void *ptr, int32_t count, const ecs_type_info_t *ti) {
    deleted_component_dtor_invoked += count;
}

void Commands_merge_cmds_for_deleted_component_w_dtor(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);

    ecs_set_hooks(world, Position, { .dtor = deleted_component_dtor });
    ecs_set_hooks(world, Velocity, { .dtor = deleted_component_dtor });

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add(stage, e, Tag);
    ecs_set(stage, e, Position, {1, 2});
    Velocity ev = {3, 4};
    ecs_enqueue(stage, &(ecs_event_desc_t){
        .event = ecs_id(Velocity), .entity = e, .param = &ev });
    ecs_delete(world, ecs_id(Position));
    ecs_delete(world, ecs_id(Velocity));
    test_int(deleted_component_dtor_invoked, 0);
    ecs_merge(stage);

    test_int(deleted_component_dtor_invoked, 2);
    test_assert(ecs_has(world, e, Tag));
    test_int(ecs_get_type(world, e)->count, 1);

    ecs_fini(world);
}

static void Commands_set_position_on_remove(ecs_iter_t *it) {
    ecs_id_t ecs_id(Position) = *(ecs_id_t*)it->ctx;
    for (int i = 0; i < it->count; i ++) {
        ecs_set(it->stage, it->entities[i], Position, {10, 20});
    }
}

static void Commands_ensure_position_on_remove(ecs_iter_t *it) {
    ecs_id_t ecs_id(Position) = *(ecs_id_t*)it->ctx;
    for (int i = 0; i < it->count; i ++) {
        Position *p = ecs_ensure(it->stage, it->entities[i], Position);
        p->x = 10;
        p->y = 20;
        ecs_modified(it->stage, it->entities[i], Position);
    }
}

void Commands_set_in_on_remove_during_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Commands_set_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_clear(world, e);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_set_in_on_remove_during_deferred_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Commands_set_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_clear(stage, e);
    ecs_merge(stage);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_set_in_on_remove_during_clear_w_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Commands_set_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {1, 2});
    ecs_set(world, base, Velocity, {3, 4});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    test_assert(ecs_owns(world, e, Position));

    ecs_clear(world, e);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_set_sparse_in_on_remove_during_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Commands_set_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_clear(world, e);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_set_dont_fragment_in_on_remove_during_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = Commands_set_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});

    ecs_remove(world, e, Position);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Commands_ensure_in_on_remove_during_clear(void) {
    test_quarantine("19 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Commands_ensure_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_clear(world, e);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Commands_set_dont_fragment_in_on_remove_during_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Commands_set_position_on_remove,
        .ctx = &ecs_id(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {1, 2});
    ecs_set(world, e, Velocity, {3, 4});

    ecs_clear(world, e);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

#define SET_STAGE_COUNT (4)
#define SET_ENTITY_COUNT (1000)

static ecs_world_t *set_stages_world;
static ecs_entity_t set_stages_entities[SET_STAGE_COUNT][SET_ENTITY_COUNT];
static ecs_entity_t set_stages_position;

static void* set_from_stage_thread(void *arg) {
    int32_t s = (int32_t)(intptr_t)arg, i;
    ecs_world_t *stage = ecs_get_stage(set_stages_world, s);
    for (i = 0; i < SET_ENTITY_COUNT; i ++) {
        ecs_set_id(stage, set_stages_entities[s][i], set_stages_position,
            sizeof(Position), &(Position){ s, i });
    }
    return NULL;
}

void Commands_set_from_multiple_stages_in_threads(void) {
    ecs_world_t *world = set_stages_world = ecs_mini();

    ECS_COMPONENT(world, Position);
    set_stages_position = ecs_id(Position);

    int32_t s, i;
    for (s = 0; s < SET_STAGE_COUNT; s ++) {
        for (i = 0; i < SET_ENTITY_COUNT; i ++) {
            set_stages_entities[s][i] = ecs_new(world);
        }
    }

    ecs_set_stage_count(world, SET_STAGE_COUNT);

    ecs_readonly_begin(world, true);
    ecs_os_thread_t threads[SET_STAGE_COUNT];
    for (s = 0; s < SET_STAGE_COUNT; s ++) {
        threads[s] = ecs_os_thread_new(set_from_stage_thread, (void*)(intptr_t)s);
    }
    for (s = 0; s < SET_STAGE_COUNT; s ++) {
        ecs_os_thread_join(threads[s]);
    }
    ecs_readonly_end(world);

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(Position));
    test_assert(ti != NULL);
    test_int(ti->size, ECS_SIZEOF(Position));

    for (s = 0; s < SET_STAGE_COUNT; s ++) {
        for (i = 0; i < SET_ENTITY_COUNT; i ++) {
            const Position *p = ecs_get(world, set_stages_entities[s][i], Position);
            test_assert(p != NULL);
            test_int(p->x, s);
            test_int(p->y, i);
        }
    }

    ecs_fini(world);
}

void Commands_defer_set_pair_w_deleted_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, tgt);
    ecs_set_pair(stage_1, e, Position, tgt, {10, 20});

    ecs_merge(stage_1);

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, tgt));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), tgt));

    ecs_fini(world);
}

void Commands_defer_ensure_pair_w_deleted_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, tgt);
    Position *p = ecs_ensure_pair(stage_1, e, Position, tgt);
    test_assert(p != NULL);
    p->x = 10;
    p->y = 20;

    ecs_merge(stage_1);

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, tgt));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), tgt));

    ecs_fini(world);
}

void Commands_defer_set_pair_w_deleted_target_delete_policy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_frame_begin(world, 1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_delete(stage_1, tgt);
    ecs_set_pair(stage_1, e, Position, tgt, {10, 20});

    ecs_merge(stage_1);

    ecs_frame_end(world);

    test_assert(!ecs_is_alive(world, tgt));
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Commands_defer_set_dont_fragment_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Foo);
    ecs_set(stage, e, Position, {10, 20});
    ecs_clear(stage, e);

    ecs_readonly_end(world);

    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_ensure_dont_fragment_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Foo);
    Position *p = ecs_ensure(stage, e, Position);
    test_assert(p != NULL);
    p->x = 10;
    p->y = 20;
    ecs_modified(stage, e, Position);
    ecs_clear(stage, e);

    ecs_readonly_end(world);

    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_add_dont_fragment_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Foo);
    ecs_add(stage, e, Position);
    ecs_clear(stage, e);

    ecs_readonly_end(world);

    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_add_new_dont_fragment_tag_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ecs_add_id(world, Bar, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Foo);
    ecs_add(stage, e, Bar);
    ecs_clear(stage, e);

    ecs_readonly_end(world);

    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Commands_defer_clear_existing_dont_fragment(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has(world, e, Position));

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Foo);
    ecs_clear(stage, e);

    ecs_readonly_end(world);

    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_emplace_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Foo);
    Position *p = ecs_emplace(stage, e, Position, NULL);
    test_assert(p != NULL);
    p->x = 10;
    p->y = 20;
    ecs_clear(stage, e);

    ecs_readonly_end(world);

    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Commands_defer_add_after_remove_all(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Bar);
    ecs_remove_all(stage, Foo);
    ecs_add(stage, e, Foo);

    ecs_readonly_end(world);

    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Commands_defer_add_after_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, e, Bar);
    ecs_delete_with(stage, Foo);
    ecs_add(stage, e, Foo);

    ecs_readonly_end(world);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Commands_defer_reparent_after_delete_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t old_parent = ecs_new(world);
    ecs_entity_t new_parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, old_parent);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_add(stage, child, Foo);
    ecs_delete(stage, old_parent);
    ecs_add_pair(stage, child, EcsChildOf, new_parent);

    ecs_readonly_end(world);

    test_assert(!ecs_is_alive(world, old_parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, new_parent));

    ecs_fini(world);
}

void Commands_defer_add_after_remove_all_private_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage = ecs_stage_new(world);

    ecs_add(stage, e, Bar);
    ecs_remove_all(stage, Foo);
    ecs_add(stage, e, Foo);

    ecs_merge(stage);
    ecs_stage_free(stage);

    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Commands_defer_set_after_remove_all(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);

    ecs_set(stage, e, Position, {10, 20});
    ecs_remove_all(stage, ecs_id(Velocity));
    ecs_set(stage, e, Velocity, {1, 2});

    ecs_readonly_end(world);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    ecs_fini(world);
}

typedef struct {
    char value[256];
} Medium;

void Commands_shrink_releases_command_stack(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Medium);

    ecs_entity_t entities[100];
    for (int i = 0; i < 100; i ++) {
        entities[i] = ecs_new(world);
    }

    ecs_readonly_begin(world, false);
    ecs_set(ecs_get_stage(world, 0), entities[0], Medium, {{0}});
    ecs_readonly_end(world);
    ecs_shrink(world);

    ecs_size_t expect = ecs_misc_memory_get(world).bytes_commands;

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    for (int i = 0; i < 100; i ++) {
        ecs_set(stage, entities[i], Medium, {{(char)i}});
    }
    ecs_readonly_end(world);
    ecs_shrink(world);

    test_int(ecs_misc_memory_get(world).bytes_commands, expect);
    test_int(ecs_get(world, entities[99], Medium)->value[0], 99);

    ecs_fini(world);
}

void Commands_shrink_releases_command_entries(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t entities[1000];
    for (int i = 0; i < 1000; i ++) {
        entities[i] = ecs_new(world);
    }

    ecs_shrink(world);

    ecs_size_t expect = ecs_misc_memory_get(world).bytes_commands;

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    for (int i = 0; i < 1000; i ++) {
        ecs_add(stage, entities[i], Tag);
    }
    ecs_readonly_end(world);
    ecs_shrink(world);

    test_int(ecs_misc_memory_get(world).bytes_commands, expect);
    test_assert(ecs_has(world, entities[999], Tag));

    ecs_fini(world);
}

void Commands_bulk_new_on_stage_delete_entity_before_merge(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_world_t *stage = ecs_stage_new(world);

    const ecs_entity_t *ids = ecs_bulk_new(stage, Foo, 3);
    test_assert(ids != NULL);

    ecs_entity_t e1 = ids[0], e2 = ids[1], e3 = ids[2];
    ecs_delete(world, e2);
    test_assert(!ecs_is_alive(world, e2));

    ecs_merge(stage);

    test_assert(ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_has(world, e1, Foo));
    test_assert(ecs_has(world, e3, Foo));
    test_int(ecs_count(world, Foo), 2);

    ecs_stage_free(stage);

    ecs_fini(world);
}

static void RecycleDeletedParent(ecs_iter_t *it) {
    *(ecs_entity_t*)it->ctx = ecs_new(it->stage);
}

void Commands_add_child_to_deleted_parent_w_id_recycled_during_merge(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t recycled = 0;
    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = RecycleDeletedParent,
        .ctx = &recycled
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_delete(stage, parent);
    ecs_add(stage, e, Foo);
    ecs_add_pair(stage, child, EcsChildOf, parent);
    ecs_merge(stage);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, recycled));
    test_uint((uint32_t)recycled, (uint32_t)parent);
    test_int(ecs_count_id(world, ecs_pair(EcsChildOf, recycled)), 0);
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

static void DeleteChildOnAdd(ecs_iter_t *it) {
    ecs_delete(it->stage, it->entities[0]);
}

void Commands_new_w_parent_named_w_on_add_observer_that_deletes_child(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsChildOf, EcsWildcard) }},
        .events = { EcsOnAdd },
        .callback = DeleteChildOnAdd
    });

    ecs_entity_t parent = ecs_new(world);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_entity_t child = ecs_new_w_parent(stage, parent, "child");
    ecs_merge(stage);
    test_assert(ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_lookup_child(world, parent, "child") == 0);

    ecs_fini(world);
}

void Commands_defer_bulk_new_count_0(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_bulk_new(stage, Foo, 0);
    ecs_merge(stage);
    test_int(ecs_count(world, Foo), 0);

    ecs_bulk_new(stage, Foo, 2);
    ecs_merge(stage);
    test_int(ecs_count(world, Foo), 2);

    ecs_fini(world);
}
