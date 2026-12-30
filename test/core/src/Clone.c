#include <core.h>

void Clone_empty(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_get_type(world, e1) != NULL);
    test_int(ecs_get_type(world, e1)->count, 0);

    test_assert(ecs_get_type(world, e2) != NULL);
    test_int(ecs_get_type(world, e2)->count, 0);

    ecs_fini(world);
}

void Clone_empty_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_get_type(world, e1) != NULL);
    test_int(ecs_get_type(world, e1)->count, 0);

    test_assert(ecs_get_type(world, e2) != NULL);
    test_int(ecs_get_type(world, e2)->count, 0);

    ecs_fini(world);
}

void Clone_null(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    test_expect_abort();
    ecs_clone(world, 0, 0, false);
}

void Clone_null_w_value(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    test_expect_abort();
    ecs_clone(world, 0, 0, true);
}

void Clone_1_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new_w(world, Position);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_get(world, e1, Position) !=  
                ecs_get(world, e2, Position));

    ecs_fini(world);
}

void Clone_2_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Position);
    ecs_add(world, e1, Velocity);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_get(world, e1, Position) !=  
                ecs_get(world, e2, Position));

    test_assert(ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));
    test_assert(ecs_get(world, e1, Velocity) !=  
                ecs_get(world, e2, Velocity));

    ecs_fini(world);
}

void Clone_3_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Position);
    ecs_add(world, e1, Velocity);
    ecs_add(world, e1, Mass);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_get(world, e1, Position) !=  
                ecs_get(world, e2, Position));

    test_assert(ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));
    test_assert(ecs_get(world, e1, Velocity) !=  
                ecs_get(world, e2, Velocity));

    test_assert(ecs_has(world, e1, Mass));
    test_assert(ecs_has(world, e2, Mass));
    test_assert(ecs_get(world, e1, Mass) !=  
                ecs_get(world, e2, Mass));

    ecs_fini(world);
}

void Clone_1_component_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    const Position *p_1 = ecs_get(world, e1, Position);
    test_assert(p_1 != NULL);
    test_int(p_1->x, 10);
    test_int(p_1->y, 20);

    const Position *p_2 = ecs_get(world, e2, Position);
    test_assert(p_2 != NULL);
    test_assert(p_1 != p_2);
    test_int(p_2->x, 10);
    test_int(p_2->y, 20);

    ecs_fini(world);
}

void Clone_2_component_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {30, 40});

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));

    const Position *p_1 = ecs_get(world, e1, Position);
    test_assert(p_1 != NULL);
    test_int(p_1->x, 10);
    test_int(p_1->y, 20);

    const Position *p_2 = ecs_get(world, e2, Position);
    test_assert(p_2 != NULL);
    test_assert(p_1 != p_2);
    test_int(p_2->x, 10);
    test_int(p_2->y, 20);

    const Velocity *v_1 = ecs_get(world, e1, Velocity);
    test_assert(v_1 != NULL);
    test_int(v_1->x, 30);
    test_int(v_1->y, 40);

    const Velocity *v_2 = ecs_get(world, e2, Velocity);
    test_assert(v_2 != NULL);
    test_assert(v_1 != v_2);
    test_int(v_2->x, 30);
    test_int(v_2->y, 40);

    ecs_fini(world);
}

void Clone_3_component_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {30, 40});
    ecs_set(world, e1, Mass, {50});

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));
    test_assert(ecs_has(world, e1, Mass));
    test_assert(ecs_has(world, e2, Mass));

    const Position *p_1 = ecs_get(world, e1, Position);
    test_assert(p_1 != NULL);
    test_int(p_1->x, 10);
    test_int(p_1->y, 20);

    const Position *p_2 = ecs_get(world, e2, Position);
    test_assert(p_2 != NULL);
    test_assert(p_1 != p_2);
    test_int(p_2->x, 10);
    test_int(p_2->y, 20);

    const Velocity *v_1 = ecs_get(world, e1, Velocity);
    test_assert(v_1 != NULL);
    test_int(v_1->x, 30);
    test_int(v_1->y, 40);

    const Velocity *v_2 = ecs_get(world, e2, Velocity);
    test_assert(v_2 != NULL);
    test_assert(v_1 != v_2);
    test_int(v_2->x, 30);
    test_int(v_2->y, 40);

    const Mass *m_1 = ecs_get(world, e1, Mass);
    test_assert(m_1 != NULL);
    test_int(*m_1, 50);

    const Mass *m_2 = ecs_get(world, e2, Mass);
    test_assert(m_2 != NULL);
    test_assert(m_1 != m_2);
    test_int(*m_2, 50);

    ecs_fini(world);
}

static int ctor_position = 0;
static ECS_CTOR(Position, ptr, {
    ptr->x = 7;
    ptr->y = 9;
    ctor_position ++;
})

static int dtor_position = 0;
static ECS_DTOR(Position, ptr, {
    dtor_position ++;
})

static int copy_position = 0;
static ECS_COPY(Position, dst, src, {
    copy_position ++;
    *dst = *src;
})

static int move_position = 0;
static ECS_MOVE(Position, dst, src, {
    move_position ++;
    *dst = *src;
})

void Clone_1_component_w_lifecycle(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
        ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position),
        .copy = ecs_copy(Position),
        .move = ecs_move(Position)
    });

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    Position * p = ecs_ensure(world, e1, Position);
    test_int(1, ctor_position);
    /* Check we get the special default values as per the ctor above */
    test_int(7, p->x);
    test_int(9, p->y);

    /* Change the values to something different than default */
    p->x = 1;
    p->y = 2;

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);

    /* Test for leaks. Only 2 position objects should be alive */
    test_int(2, ctor_position - dtor_position);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    const Position *p_1 = ecs_get(world, e1, Position);
    test_assert(p_1 != NULL);
    test_int(1, p_1->x);
    test_int(2, p_1->y);

    const Position *p_2 = ecs_get(world, e2, Position);
    test_assert(p_2 != NULL);
    test_assert(p_1 != p_2);
    test_int(1, p_2->x);
    test_int(2, p_2->y);

    ecs_fini(world);
    test_int(0, ctor_position - dtor_position); /* test for leaks */
}

void Clone_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t e1 = ecs_new_w_id(world, Tag);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has_id(world, e1, Tag));
    test_assert(ecs_has_id(world, e2, Tag));

    ecs_fini(world);
}

void Clone_tag_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t e1 = ecs_new_w_id(world, Tag);
    test_assert(e1 != 0);

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has_id(world, e1, Tag));
    test_assert(ecs_has_id(world, e2, Tag));

    ecs_fini(world);
}

void Clone_1_tag_1_component(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ECS_COMPONENT(world, Position);
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Position);
    ecs_add_id(world, e1, Tag);

    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has_id(world, e1, Tag));
    test_assert(ecs_has_id(world, e2, Tag));

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    ecs_fini(world);
}

void Clone_1_tag_1_component_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ECS_COMPONENT(world, Position);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Tag);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has_id(world, e1, Tag));
    test_assert(ecs_has_id(world, e2, Tag));

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    const Position *p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Clone_clone_w_name(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t t = ecs_entity(world, { .name = "template" });
    ecs_set(world, t, Position, {10, 20});
    ecs_set(world, t, Velocity, {1, 2});

    ecs_entity_t i = ecs_clone(world, 0, t, true);
    test_assert(ecs_has(world, i, Position));
    test_assert(ecs_has(world, i, Velocity));
    test_assert(!ecs_has_pair(world, i, ecs_id(EcsIdentifier), EcsName));
    test_assert(ecs_lookup(world, "template") == t);

    const Position *p = ecs_get(world, i, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, i, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2); 

    ecs_fini(world);
}

void Clone_clone_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t clone = ecs_clone(world, 0, ecs_id(Position), false);

    test_assert(ecs_has(world, clone, EcsComponent));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsName)));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsSymbol)));

    ecs_fini(world);
}


void Clone_clone_component_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t clone = ecs_clone(world, 0, ecs_id(Position), true);

    test_assert(ecs_has(world, clone, EcsComponent));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsName)));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsSymbol)));

    {
        const EcsComponent *ptr = ecs_get(world, clone, EcsComponent);
        test_assert(ptr != NULL);
        test_int(ptr->size, sizeof(Position));
        test_int(ptr->alignment, ECS_ALIGNOF(Position));
    }

    ecs_fini(world);
}


void Clone_clone_component_w_entity(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t new = ecs_new(world);
    ecs_entity_t clone = ecs_clone(world, new, ecs_id(Position), false);

    test_assert(ecs_has(world, clone, EcsComponent));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsName)));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsSymbol)));

    ecs_fini(world);
}

void Clone_clone_component_w_entity_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t new = ecs_new(world);
    ecs_entity_t clone = ecs_clone(world, new, ecs_id(Position), true);

    test_assert(ecs_has(world, clone, EcsComponent));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsName)));
    test_assert(!ecs_has_id(world, clone, ecs_pair_t(EcsIdentifier, EcsSymbol)));

    {
        const EcsComponent *ptr = ecs_get(world, clone, EcsComponent);
        test_assert(ptr != NULL);
        test_int(ptr->size, sizeof(Position));
        test_int(ptr->alignment, ECS_ALIGNOF(Position));
    }

    ecs_fini(world);
}

void Clone_clone_after_delete_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set(world, src, Position, {10, 20});
    ecs_set(world, src, Velocity, {10, 20});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, src);
    ecs_entity_t dst = ecs_clone(stage_1, 0, src, true);
    ecs_merge(stage_1);

    test_assert(dst != 0);
    test_assert(ecs_is_alive(world, dst));

    ecs_fini(world);
}


void Clone_clone_pair_component_w_value_w_name(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t e1 = ecs_entity(world, { .name = "Foo" });
    test_assert(e1 != 0);

    ecs_set_pair(world, e1, Position, tgt, {10, 20});

    ecs_entity_t e2 = ecs_clone(world, 0, e1, true);
    test_assert(e2 != 0);
    test_assert(e1 != e2);

    test_assert(ecs_has_pair(world, e2, ecs_id(Position), tgt));

    const Position *p = ecs_get_pair(world, e2, Position, tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Position *p1 = ecs_get_pair(world, e1, Position, tgt);
    test_assert(p1 != NULL);
    test_assert(p != p1);
    test_int(p1->x, 10);
    test_int(p1->y, 20);

    ecs_fini(world);
}

typedef struct {
    char *buf;
} OwnedBuf;

static ECS_DTOR(OwnedBuf, ptr, {
    ecs_os_free(ptr->buf);
})

void Clone_clone_w_value_dtor_no_copy(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, OwnedBuf);

    ecs_set_hooks(world, OwnedBuf, {
        .dtor = ecs_dtor(OwnedBuf)
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(OwnedBuf, {
        ecs_os_strdup("foo") }));

    test_expect_abort();
    ecs_clone(world, 0, e, true);
}

void Clone_clone_w_value_sparse_dtor_no_copy(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, OwnedBuf);
    ecs_add_id(world, ecs_id(OwnedBuf), EcsSparse);

    ecs_set_hooks(world, OwnedBuf, {
        .dtor = ecs_dtor(OwnedBuf)
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(OwnedBuf, {
        ecs_os_strdup("foo") }));

    test_expect_abort();
    ecs_clone(world, 0, e, true);
}

void Clone_clone_w_value_dont_fragment_dtor_no_copy(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, OwnedBuf);
    ecs_add_id(world, ecs_id(OwnedBuf), EcsDontFragment);

    ecs_set_hooks(world, OwnedBuf, {
        .dtor = ecs_dtor(OwnedBuf)
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(OwnedBuf, {
        ecs_os_strdup("foo") }));

    test_expect_abort();
    ecs_clone(world, 0, e, true);
}

void Clone_clone_dont_fragment_dtor_no_copy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, OwnedBuf);
    ecs_add_id(world, ecs_id(OwnedBuf), EcsDontFragment);

    ecs_set_hooks(world, OwnedBuf, {
        .dtor = ecs_dtor(OwnedBuf)
    });

    ecs_entity_t e1 = ecs_insert(world, ecs_value(OwnedBuf, {
        ecs_os_strdup("foo") }));

    ecs_entity_t e2 = ecs_clone(world, 0, e1, false);
    test_assert(e2 != 0);
    test_assert(ecs_has(world, e2, OwnedBuf));

    const OwnedBuf *b = ecs_get(world, e2, OwnedBuf);
    test_assert(b != NULL);
    test_assert(b->buf == NULL);

    const OwnedBuf *b1 = ecs_get(world, e1, OwnedBuf);
    test_assert(b1 != NULL);
    test_str(b1->buf, "foo");

    ecs_fini(world);
}

static float clone_velocity_x = 0;

static void CloneAddTag(ecs_iter_t *it) {
    ecs_add_id(it->stage, it->entities[0], ecs_lookup(it->world, "Tag"));
}

static void CloneRemoveVelocity(ecs_iter_t *it) {
    ecs_remove_id(
        it->stage, it->entities[0], ecs_lookup(it->world, "Velocity"));
}

static void CloneDelete(ecs_iter_t *it) {
    ecs_delete(it->stage, it->entities[0]);
}

static void CloneGetVelocity(ecs_iter_t *it) {
    ecs_id_t ecs_id(Velocity) = ecs_lookup(it->world, "Velocity");
    const Velocity *v = ecs_get(it->world, it->entities[0], Velocity);
    test_assert(v != NULL);
    clone_velocity_x = v->x;
}

void Clone_clone_w_value_w_add_in_on_set_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_insert(world,
        ecs_value(Position, {10, 20}), ecs_value(Velocity, {1, 2}));

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = CloneAddTag
    });

    ecs_entity_t clone = ecs_clone(world, 0, e, true);
    test_assert(clone != 0);
    test_assert(clone != e);

    const Position *p = ecs_get(world, clone, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = ecs_get(world, clone, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
    test_assert(ecs_has(world, clone, Tag));

    ecs_fini(world);
}

void Clone_clone_w_value_w_remove_in_on_set_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t e = ecs_insert(world,
        ecs_value(Position, {10, 20}), ecs_value(Velocity, {1, 2}));
    ecs_set(world, e, Mass, {5});

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = CloneRemoveVelocity
    });

    ecs_entity_t clone = ecs_clone(world, 0, e, true);
    test_assert(clone != 0);
    test_assert(clone != e);

    const Position *p = ecs_get(world, clone, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has(world, clone, Velocity));

    const Mass *m = ecs_get(world, clone, Mass);
    test_assert(m != NULL);
    test_int(*m, 5);

    ecs_fini(world);
}

void Clone_clone_w_value_w_delete_in_on_set_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world,
        ecs_value(Position, {10, 20}), ecs_value(Velocity, {1, 2}));

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = CloneDelete
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = CloneGetVelocity
    });

    ecs_entity_t clone = ecs_clone(world, 0, e, true);
    test_int(clone_velocity_x, 1);
    test_assert(!ecs_is_alive(world, clone));
    test_assert(ecs_is_alive(world, e));

    ecs_fini(world);
}

void Clone_clone_w_value_w_get_other_in_on_set_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world,
        ecs_value(Position, {10, 20}), ecs_value(Velocity, {1, 2}));

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = CloneGetVelocity
    });

    ecs_entity_t clone = ecs_clone(world, 0, e, true);
    test_assert(clone != 0);
    test_int(clone_velocity_x, 1);

    ecs_fini(world);
}
