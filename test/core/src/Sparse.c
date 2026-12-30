#include <core.h>

static bool fragment = true;

void Sparse_setup(void) {
    const char *fragment_param = test_param("fragment");
    if (fragment_param) {
        if (!strcmp(fragment_param, "yes")) {
            // already set to default
        } else if (!strcmp(fragment_param, "no")) {
            fragment = false;
        } else {
            printf("unexpected value for fragment '%s'\n", fragment_param);
        }
    }
}

static int position_ctor_invoked = 0;
static int position_dtor_invoked = 0;
static int position_on_add_invoked = 0;
static int position_on_remove_invoked = 0;
static int position_on_set_invoked = 0;
static Position position_on_set_value = {0, 0};
static int Position_x = 10;
static int Position_y = 20;

static ECS_CTOR(Position, ptr, {
    position_ctor_invoked ++;
    ptr->x = 10;
    ptr->y = 20;
})

static ECS_DTOR(Position, ptr, {
    test_int(ptr->x, Position_x);
    test_int(ptr->y, Position_y);
    position_dtor_invoked ++;
})

static void Position_on_add(ecs_iter_t *it) {
    test_int(1, position_ctor_invoked - position_on_add_invoked);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_uint(it->event, EcsOnAdd);
    test_assert(it->entities != NULL);
    test_assert(ecs_is_alive(it->stage, it->entities[0]));

    position_on_add_invoked ++;
}

static void Position_on_add_no_ctor(ecs_iter_t *it) {
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    test_uint(it->event, EcsOnAdd);

    position_on_add_invoked ++;
}

static void Position_on_remove(ecs_iter_t *it) {
    test_int(0, position_dtor_invoked);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    test_int(p->x, Position_x);
    test_int(p->y, Position_y);
    test_uint(it->event, EcsOnRemove);
    test_assert(it->entities != NULL);
    test_assert(ecs_is_alive(it->stage, it->entities[0]));

    position_on_remove_invoked ++;
}

static void Position_on_set(ecs_iter_t *it) {
    test_int(1, position_ctor_invoked);
    test_int(0, position_dtor_invoked);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    position_on_set_value = *p;
    test_uint(it->event, EcsOnSet);
    test_assert(it->entities != NULL);
    test_assert(ecs_is_alive(it->stage, it->entities[0]));

    position_on_set_invoked ++;
}

static void Position_on_set_bulk(ecs_iter_t *it) {
    test_assert(position_ctor_invoked != 0);
    test_int(0, position_dtor_invoked);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    position_on_set_value = *p;
    test_uint(it->event, EcsOnSet);
    test_assert(it->entities != NULL);
    test_assert(ecs_is_alive(it->stage, it->entities[0]));

    position_on_set_invoked ++;
}

void Sparse_has(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has(world, e, Position));

    ecs_add(world, e, Position);
    test_bool(true, ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_has_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_bool(false, ecs_has_pair(world, e, ecs_id(Position), TgtB));

    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    test_bool(true, ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_bool(false, ecs_has_pair(world, e, ecs_id(Position), TgtB));

    ecs_fini(world);
}

void Sparse_has_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has_pair(world, e, ecs_id(Position), EcsWildcard));
    test_bool(false, ecs_has_pair(world, e, EcsWildcard, TgtA));
    test_bool(false, ecs_has_pair(world, e, EcsWildcard, TgtB));

    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    test_bool(true, ecs_has_pair(world, e, ecs_id(Position), EcsWildcard));
    test_bool(true, ecs_has_pair(world, e, EcsWildcard, TgtA));
    test_bool(false, ecs_has_pair(world, e, EcsWildcard, TgtB));

    ecs_fini(world);
}

void Sparse_owns(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_owns(world, e, Position));

    ecs_add(world, e, Position);
    test_bool(true, ecs_owns(world, e, Position));

    ecs_fini(world);
}

void Sparse_owns_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_owns_pair(world, e, ecs_id(Position), TgtA));
    test_bool(false, ecs_owns_pair(world, e, ecs_id(Position), TgtB));

    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    test_bool(true, ecs_owns_pair(world, e, ecs_id(Position), TgtA));
    test_bool(false, ecs_owns_pair(world, e, ecs_id(Position), TgtB));

    ecs_fini(world);
}

void Sparse_owns_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_owns_pair(world, e, ecs_id(Position), EcsWildcard));
    test_bool(false, ecs_owns_pair(world, e, EcsWildcard, TgtA));
    test_bool(false, ecs_owns_pair(world, e, EcsWildcard, TgtB));

    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    test_bool(true, ecs_owns_pair(world, e, ecs_id(Position), EcsWildcard));
    test_bool(true, ecs_owns_pair(world, e, EcsWildcard, TgtA));
    test_bool(false, ecs_owns_pair(world, e, EcsWildcard, TgtB));

    ecs_fini(world);
}

void Sparse_add_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(NULL != ecs_get(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(NULL != ecs_get(world, e, Position));

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_add_remove_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Foo);
    test_assert(ecs_has(world, e, Foo));

    ecs_add(world, e, Foo);
    test_assert(ecs_has(world, e, Foo));

    ecs_remove(world, e, Foo);
    test_assert(!ecs_has(world, e, Foo));

    ecs_remove(world, e, Foo);
    test_assert(!ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_add_remove_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));

    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));

    ecs_remove_pair(world, e, ecs_id(Position), TgtA);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));

    ecs_remove_pair(world, e, ecs_id(Position), TgtA);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));

    ecs_fini(world);
}

void Sparse_add_remove_pair_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_id(world, Foo, EcsSparse);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Foo, TgtA);
    test_assert(ecs_has_pair(world, e, Foo, TgtA));

    ecs_add_pair(world, e, Foo, TgtA);
    test_assert(ecs_has_pair(world, e, Foo, TgtA));

    ecs_remove_pair(world, e, Foo, TgtA);
    test_assert(!ecs_has_pair(world, e, Foo, TgtA));

    ecs_remove_pair(world, e, Foo, TgtA);
    test_assert(!ecs_has_pair(world, e, Foo, TgtA));

    ecs_fini(world);
}

void Sparse_add_remove_twice_w_hooks(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = ecs_on_add(Position),
        .dtor = ecs_dtor(Position),
        .on_remove = ecs_on_remove(Position)
    });

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    test_int(position_ctor_invoked, 0);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 0);
    test_int(position_on_remove_invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 1);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 1);

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 1);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 1);

    ecs_fini(world);
}

void Sparse_add_remove_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Movement);
    ecs_add_id(world, Movement, EcsSparse);
    if (!fragment) ecs_add_id(world, Movement, EcsDontFragment);
    ECS_TAG(world, Walking);
    ECS_TAG(world, Running);

    ecs_entity_t e = ecs_new(world);
    test_assert(!ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_add_pair(world, e, Movement, Walking);
    test_assert(ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_remove_pair(world, e, Movement, EcsWildcard);
    test_assert(!ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_add_pair(world, e, Movement, Walking);
    test_assert(ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_fini(world);
}

void Sparse_add_remove_add_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Movement);
    ecs_add_id(world, Movement, EcsSparse);
    ecs_add_id(world, Movement, EcsExclusive);
    if (!fragment) ecs_add_id(world, Movement, EcsDontFragment);
    ECS_TAG(world, Walking);
    ECS_TAG(world, Running);

    ecs_entity_t e = ecs_new(world);
    test_assert(!ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_add_pair(world, e, Movement, Walking);
    test_assert(ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_remove_pair(world, e, Movement, EcsWildcard);
    test_assert(!ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_add_pair(world, e, Movement, Walking);
    test_assert(ecs_has_pair(world, e, Movement, Walking));
    test_assert(!ecs_has_pair(world, e, Movement, Running));

    ecs_fini(world);
}

void Sparse_remove_after_add_non_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_add(world, e, Velocity);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Sparse_remove_after_add_non_sparse_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, ecs_id(Position), Tgt);
    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_add(world, e, Velocity);
    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));
    test_assert(ecs_has(world, e, Velocity));

    ecs_remove_pair(world, e, ecs_id(Position), Tgt);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), Tgt));
    test_assert(ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Sparse_remove_pair_wildcard_rel(void) {
    if (!fragment) {
        test_quarantine("June 2 2025");
    }

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, RelC);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, RelA, EcsSparse);
    if (!fragment) ecs_add_id(world, RelA, EcsDontFragment);

    ecs_add_id(world, RelB, EcsSparse);
    if (!fragment) ecs_add_id(world, RelB, EcsDontFragment);

    ecs_add_id(world, RelC, EcsSparse);
    if (!fragment) ecs_add_id(world, RelC, EcsDontFragment);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_add_pair(world, e1, RelA, Tgt);
    test_assert(ecs_has_pair(world, e1, RelA, Tgt));
    test_assert(!ecs_has_pair(world, e1, RelB, Tgt));
    test_assert(!ecs_has_pair(world, e1, RelC, Tgt));

    ecs_add_pair(world, e1, RelB, Tgt);
    test_assert(ecs_has_pair(world, e1, RelA, Tgt));
    test_assert(ecs_has_pair(world, e1, RelB, Tgt));
    test_assert(!ecs_has_pair(world, e1, RelC, Tgt));

    ecs_add_pair(world, e2, RelA, Tgt);
    test_assert(ecs_has_pair(world, e2, RelA, Tgt));
    test_assert(!ecs_has_pair(world, e2, RelB, Tgt));
    test_assert(!ecs_has_pair(world, e2, RelC, Tgt));

    ecs_add_pair(world, e2, RelC, Tgt);
    test_assert(ecs_has_pair(world, e2, RelA, Tgt));
    test_assert(!ecs_has_pair(world, e2, RelB, Tgt));
    test_assert(ecs_has_pair(world, e2, RelC, Tgt));

    ecs_remove_pair(world, e1, EcsWildcard, Tgt);
    test_assert(!ecs_has_pair(world, e1, RelA, Tgt));
    test_assert(!ecs_has_pair(world, e1, RelB, Tgt));
    test_assert(!ecs_has_pair(world, e1, RelC, Tgt));

    test_assert(ecs_has_pair(world, e2, RelA, Tgt));
    test_assert(!ecs_has_pair(world, e2, RelB, Tgt));
    test_assert(ecs_has_pair(world, e2, RelC, Tgt));

    ecs_remove_pair(world, e2, EcsWildcard, Tgt);
    test_assert(!ecs_has_pair(world, e2, RelA, Tgt));
    test_assert(!ecs_has_pair(world, e2, RelB, Tgt));
    test_assert(!ecs_has_pair(world, e2, RelC, Tgt));

    ecs_fini(world);
}

void Sparse_remove_pair_wildcard_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_add_pair(world, e1, Rel, TgtA);
    test_assert(ecs_has_pair(world, e1, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtC));

    ecs_add_pair(world, e1, Rel, TgtB);
    test_assert(ecs_has_pair(world, e1, Rel, TgtA));
    test_assert(ecs_has_pair(world, e1, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtC));

    ecs_add_pair(world, e2, Rel, TgtA);
    test_assert(ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtC));

    ecs_add_pair(world, e2, Rel, TgtC);
    test_assert(ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(ecs_has_pair(world, e2, Rel, TgtC));

    ecs_remove_pair(world, e1, Rel, EcsWildcard);
    test_assert(!ecs_has_pair(world, e1, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtC));

    test_assert(ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(ecs_has_pair(world, e2, Rel, TgtC));

    ecs_remove_pair(world, e2, Rel, EcsWildcard);
    test_assert(!ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtC));

    ecs_fini(world);
}

void Sparse_remove_pair_wildcard_tgt_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_add_pair(world, e1, Rel, TgtA);
    test_assert(ecs_has_pair(world, e1, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtC));

    ecs_add_pair(world, e1, Rel, TgtB);
    test_assert(!ecs_has_pair(world, e1, Rel, TgtA));
    test_assert(ecs_has_pair(world, e1, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtC));

    ecs_add_pair(world, e2, Rel, TgtA);
    test_assert(ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtC));

    ecs_add_pair(world, e2, Rel, TgtC);
    test_assert(!ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(ecs_has_pair(world, e2, Rel, TgtC));

    ecs_remove_pair(world, e1, Rel, EcsWildcard);
    test_assert(!ecs_has_pair(world, e1, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtC));

    test_assert(!ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(ecs_has_pair(world, e2, Rel, TgtC));

    ecs_remove_pair(world, e2, Rel, EcsWildcard);
    test_assert(!ecs_has_pair(world, e2, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtC));

    ecs_fini(world);
}

static void OnPair(ecs_iter_t *it) {
    int *invoked = it->ctx;
    (*invoked) ++;
}

void Sparse_remove_pair_wildcard_tgt_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    int invoked_tgt_a = 0, invoked_tgt_b = 0, invoked_tgt_c = 0;

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, TgtA) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_a
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, TgtB) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_b
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, TgtC) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_c
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_add_pair(world, e1, Rel, TgtA);
    ecs_add_pair(world, e1, Rel, TgtB);

    ecs_add_pair(world, e2, Rel, TgtA);
    ecs_add_pair(world, e2, Rel, TgtC);

    test_int(invoked_tgt_a, 0);
    test_int(invoked_tgt_b, 0);
    test_int(invoked_tgt_c, 0);

    ecs_remove_pair(world, e1, Rel, EcsWildcard);
    test_int(invoked_tgt_a, 1);
    test_int(invoked_tgt_b, 1);
    test_int(invoked_tgt_c, 0);

    ecs_remove_pair(world, e2, Rel, EcsWildcard);
    test_int(invoked_tgt_a, 2);
    test_int(invoked_tgt_b, 1);
    test_int(invoked_tgt_c, 1);

    ecs_fini(world);
}

void Sparse_remove_pair_wildcard_tgt_exclusive_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    int invoked_tgt_a = 0, invoked_tgt_b = 0, invoked_tgt_c = 0;

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, TgtA) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_a
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, TgtB) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_b
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, TgtC) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_c
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_add_pair(world, e1, Rel, TgtA);
    test_int(invoked_tgt_a, 0);
    ecs_add_pair(world, e1, Rel, TgtB);
    test_int(invoked_tgt_a, 1);

    ecs_add_pair(world, e2, Rel, TgtA);
    ecs_add_pair(world, e2, Rel, TgtC);
    test_int(invoked_tgt_a, 2);

    test_int(invoked_tgt_a, 2);
    test_int(invoked_tgt_b, 0);
    test_int(invoked_tgt_c, 0);

    ecs_remove_pair(world, e1, Rel, EcsWildcard);
    test_int(invoked_tgt_a, 2);
    test_int(invoked_tgt_b, 1);
    test_int(invoked_tgt_c, 0);

    ecs_remove_pair(world, e2, Rel, EcsWildcard);
    test_int(invoked_tgt_a, 2);
    test_int(invoked_tgt_b, 1);
    test_int(invoked_tgt_c, 1);

    ecs_fini(world);
}

void Sparse_get(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_get_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_set_pair(world, e, Position, Tgt, {10, 20});
    const Position *p = ecs_get_pair(world, e, Position, EcsWildcard);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_get_mut(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get_mut(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get_mut(world, e, Position));

    ecs_fini(world);
}

void Sparse_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    Position *p = ecs_ensure(world, e, Position);
    test_assert(NULL != p);

    ecs_add(world, e, Position);
    test_assert(p == ecs_get_mut(world, e, Position));

    ecs_fini(world);
}

void Sparse_ensure_twice_w_hooks(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = ecs_on_add(Position),
        .dtor = ecs_dtor(Position),
        .on_remove = ecs_on_remove(Position)
    });

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    test_int(position_ctor_invoked, 0);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 0);
    test_int(position_on_remove_invoked, 0);

    ecs_entity_t e = ecs_new(world);
    void *p = ecs_ensure(world, e, Position);
    test_assert(p != NULL);
    test_assert(ecs_has(world, e, Position));
    test_assert(p == ecs_get(world, e, Position));
    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    test_assert(p == ecs_ensure(world, e, Position));
    test_assert(ecs_has(world, e, Position));
    test_assert(p == ecs_get(world, e, Position));
    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    ecs_fini(world);
}

void Sparse_emplace(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    bool is_new;
    ecs_entity_t e = ecs_new(world);
    Position *p = ecs_emplace(world, e, Position, &is_new);
    test_assert(NULL != p);
    test_bool(true, is_new);

    test_assert(p == ecs_emplace(world, e, Position, &is_new));
    test_bool(false, is_new);

    ecs_add(world, e, Foo);

    test_assert(p == ecs_emplace(world, e, Position, &is_new));
    test_bool(false, is_new);

    ecs_fini(world);
}

void Sparse_emplace_twice_w_hooks(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = Position_on_add_no_ctor,
        .dtor = ecs_dtor(Position),
        .on_remove = ecs_on_remove(Position)
    });

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    test_int(position_ctor_invoked, 0);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 0);
    test_int(position_on_remove_invoked, 0);

    bool is_new = false;

    ecs_entity_t e = ecs_new(world);
    Position *p = ecs_emplace(world, e, Position, &is_new);
    test_assert(p != NULL);
    test_assert(ecs_has(world, e, Position));
    test_assert(p == ecs_get(world, e, Position));
    test_bool(true, is_new);
    test_int(position_ctor_invoked, 0);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    test_assert(p == ecs_emplace(world, e, Position, &is_new));
    test_assert(ecs_has(world, e, Position));
    test_assert(p == ecs_get(world, e, Position));
    test_bool(false, is_new);
    test_int(position_ctor_invoked, 0);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    p->x = 10;
    p->y = 20;
    position_ctor_invoked = 1;

    ecs_fini(world);

    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 1);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 1);
}

void Sparse_emplace_no_is_new(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    Position *p = ecs_emplace(world, e, Position, NULL);
    test_assert(NULL != p);

    test_assert(p == ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has(world, e, Position));
    
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_clone(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has(world, e, Position));

    ecs_entity_t c = ecs_clone(world, 0, e, false);
    test_assert(c != 0);
    test_assert(ecs_has(world, c, Position));

    ecs_fini(world);
}

void Sparse_clone_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has(world, e, Position));

    ecs_entity_t c = ecs_clone(world, 0, e, true);
    test_assert(c != 0);
    test_assert(ecs_has(world, c, Position));

    const Position *p = ecs_get(world, c, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_clone_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, Tgt, {10, 20});
    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));

    ecs_entity_t c = ecs_clone(world, 0, e, false);
    test_assert(c != 0);
    test_assert(ecs_has_pair(world, c, ecs_id(Position), Tgt));

    ecs_fini(world);
}

void Sparse_clone_pair_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, Tgt, {10, 20});
    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));

    ecs_entity_t c = ecs_clone(world, 0, e, true);
    test_assert(c != 0);

    test_assert(ecs_has_pair(world, c, ecs_id(Position), Tgt));
    const Position *p = ecs_get_pair(world, c, Position, Tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_clone_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_add_id(world, Tag, EcsSparse);
    if (!fragment) ecs_add_id(world, Tag, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    test_assert(ecs_has(world, e, Tag));

    ecs_entity_t c = ecs_clone(world, 0, e, false);
    test_assert(c != 0);
    test_assert(ecs_has(world, c, Tag));

    ecs_fini(world);
}

void Sparse_clone_tag_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_add_id(world, Tag, EcsSparse);
    if (!fragment) ecs_add_id(world, Tag, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    test_assert(ecs_has(world, e, Tag));

    ecs_entity_t c = ecs_clone(world, 0, e, true);
    test_assert(c != 0);
    test_assert(ecs_has(world, c, Tag));

    ecs_fini(world);
}

void Sparse_clone_tag_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, Tgt);
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_entity_t c = ecs_clone(world, 0, e, false);
    test_assert(c != 0);
    test_assert(ecs_has_pair(world, c, Rel, Tgt));

    ecs_fini(world);
}

void Sparse_clone_tag_pair_w_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, Tgt);
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_entity_t c = ecs_clone(world, 0, e, true);
    test_assert(c != 0);
    test_assert(ecs_has_pair(world, c, Rel, Tgt));

    ecs_fini(world);
}

void Sparse_modified_no_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    Position *p = ecs_ensure(world, e, Position);
    test_assert(NULL != p);

    ecs_modified(world, e, Position);

    test_assert(true); // no crash

    ecs_fini(world);
}

void Sparse_insert_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(ecs_has(world, e, Position));
    
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_insert_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_insert(world, 
        ecs_value(Position, {10, 20}),
        ecs_value(Velocity, {1, 2}));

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

    ecs_fini(world);
}

void Sparse_get_ref(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    {
        const Position *p = ecs_ref_get(world, &ref, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_add(world, e, Foo);

    {
        const Position *p = ecs_ref_get(world, &ref, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Sparse_update_ref(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    {
        const Position *p = ecs_ref_get(world, &ref, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_add(world, e, Foo);
    ecs_ref_update(world, &ref, ecs_id(Position));

    {
        const Position *p = ecs_ref_get(world, &ref, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Sparse_get_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e0 = ecs_new_w(world, Position);
    ecs_delete(world, e0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != e0);
    test_assert(e0 == (uint32_t)e);

    test_assert(NULL == ecs_get(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_get_mut_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e0 = ecs_new_w(world, Position);
    ecs_delete(world, e0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != e0);
    test_assert(e0 == (uint32_t)e);

    test_assert(NULL == ecs_get_mut(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get_mut(world, e, Position));

    ecs_fini(world);
}

void Sparse_ensure_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e0 = ecs_new_w(world, Position);
    ecs_delete(world, e0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != e0);
    test_assert(e0 == (uint32_t)e);

    Position *p = ecs_ensure(world, e, Position);
    test_assert(NULL != p);

    ecs_add(world, e, Position);
    test_assert(p == ecs_get_mut(world, e, Position));

    ecs_fini(world);
}

void Sparse_emplace_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e0 = ecs_new_w(world, Position);
    ecs_delete(world, e0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != e0);
    test_assert(e0 == (uint32_t)e);

    bool is_new;
    Position *p = ecs_emplace(world, e, Position, &is_new);
    test_assert(NULL != p);
    test_bool(true, is_new);

    test_assert(p == ecs_emplace(world, e, Position, &is_new));
    test_bool(false, is_new);

    ecs_add(world, e, Foo);

    test_assert(p == ecs_emplace(world, e, Position, &is_new));
    test_bool(false, is_new);

    ecs_fini(world);
}

void Sparse_set_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e0 = ecs_new_w(world, Position);
    ecs_delete(world, e0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != e0);
    test_assert(e0 == (uint32_t)e);

    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has(world, e, Position));
    
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_get_ref_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e0 = ecs_new_w(world, Position);
    ecs_delete(world, e0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != e0);
    test_assert(e0 == (uint32_t)e);

    ecs_set(world, e, Position, {10, 20});
    
    ecs_ref_t ref = ecs_ref_init(world, e, Position);

    {
        const Position *p = ecs_ref_get(world, &ref, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_add(world, e, Foo);

    {
        const Position *p = ecs_ref_get(world, &ref, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Sparse_test_stable_ptr(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_add(world, e, Position);
    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    const Velocity *v = ecs_ensure(world, e, Velocity);
    test_assert(v != NULL);
    test_assert(p == ecs_get(world, e, Position));

    ecs_add(world, e, Foo);
    test_assert(p == ecs_get(world, e, Position));
    test_assert(v != ecs_get(world, e, Velocity));

    ecs_fini(world);
}

void Sparse_has_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has(world, e, Position));

    ecs_add(world, e, Position);
    test_bool(true, ecs_has(world, e, Position));

    ecs_remove(world, e, Position);
    test_bool(false, ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_has_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has(world, e, Position));

    ecs_add(world, e, Position);
    test_bool(true, ecs_has(world, e, Position));

    ecs_clear(world, e);
    test_bool(false, ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_get_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get(world, e, Position));

    ecs_remove(world, e, Position);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_get_mut_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get_mut(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get_mut(world, e, Position));

    ecs_remove(world, e, Position);
    test_assert(NULL == ecs_get_mut(world, e, Position));

    ecs_fini(world);
}

void Sparse_has_tag_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has(world, e, Foo));

    ecs_add(world, e, Foo);
    test_bool(true, ecs_has(world, e, Foo));

    ecs_remove(world, e, Foo);
    test_bool(false, ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_has_tag_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has(world, e, Foo));

    ecs_add(world, e, Foo);
    test_bool(true, ecs_has(world, e, Foo));

    ecs_clear(world, e);
    test_bool(false, ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_has_tag_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_bool(false, ecs_has(world, e, Foo));

    ecs_add(world, e, Foo);
    test_bool(true, ecs_has(world, e, Foo));

    ecs_delete(world, e);
    ecs_make_alive(world, e);
    test_bool(false, ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_sparse_w_hole(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, Velocity);
    ecs_add(world, e1, Position);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, Velocity);
    ecs_add(world, e2, Position);

    ecs_delete(world, e1);
    ecs_delete(world, e2);

    e1 = ecs_new(world); // create hole in sparse set

    e2 = ecs_new(world);
    ecs_add(world, e2, Velocity);

    test_assert(!ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));

    ecs_fini(world);
}

void Sparse_record_get(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);

    {
        const ecs_record_t *r = flecs_entities_get(world, e);
        test_assert(r != NULL);
        test_assert(NULL == flecs_entity_get(world, r, ecs_id(Position)));
    }

    ecs_add(world, e, Position);

    {
        const ecs_record_t *r = flecs_entities_get(world, e);
        test_assert(r != NULL);
        const Position *p = flecs_entity_get(world, r, ecs_id(Position));
        test_assert(p != NULL);
    }

    ecs_fini(world);
}

void Sparse_has_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_bool(false, ecs_has(world, e, Position));

    ecs_set(world, b, Position, {10, 20});
    test_bool(true, ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_owns_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_bool(false, ecs_has(world, e, Position));
    test_bool(false, ecs_owns(world, e, Position));

    ecs_set(world, b, Position, {10, 20});
    test_bool(true, ecs_has(world, e, Position));
    test_bool(false, ecs_owns(world, e, Position));

    ecs_fini(world);
}

void Sparse_get_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_set(world, b, Position, {10, 20});

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(p == ecs_get(world, b, Position));

    ecs_fini(world);
}

void Sparse_get_mut_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_assert(NULL == ecs_get_mut(world, e, Position));

    ecs_set(world, b, Position, {10, 20});
    test_assert(NULL == ecs_get_mut(world, e, Position));

    ecs_fini(world);
}

void Sparse_ensure_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_set(world, b, Position, {10, 20});

    Position *p = ecs_ensure(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(p != ecs_get(world, b, Position));

    ecs_fini(world);
}

void Sparse_emplace_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_set(world, b, Position, {10, 20});

    bool is_new;
    Position *p = ecs_emplace(world, e, Position, &is_new);
    test_bool(is_new, true);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, b, Position));

    ecs_fini(world);
}

void Sparse_override_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, e, Position);
    test_assert(!ecs_owns(world, e, Position));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_override_component_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_base = ecs_new_w_pair(world, EcsIsA, base);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, EcsIsA, base_base);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));
    test_assert(p != ecs_get(world, base_base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_override_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_owns(world, e, Foo));

    ecs_remove(world, e, Foo);
    test_assert(!ecs_owns(world, e, Foo));
    test_assert(!ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_override_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_add_pair(world, base, Rel, TgtA);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_owns_pair(world, e, Rel, TgtA));

    ecs_remove_pair(world, e, Rel, TgtA);
    test_assert(!ecs_owns_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));

    ecs_fini(world);
}

void Sparse_has_override_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_owns(world, e, Foo));

    ecs_delete(world, e);
    ecs_make_alive(world, e);

    test_assert(!ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_has_override_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_owns(world, e, Foo));

    ecs_clear(world, e);

    test_assert(!ecs_owns(world, e, Foo));
    test_assert(!ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Sparse_dont_override_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p == ecs_get(world, base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_delete_w_override_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_delete(world, e);

    ecs_fini(world);
}

static int on_remove_isa_invoked = 0;

static void on_remove_isa(ecs_iter_t *it) {
    on_remove_isa_invoked ++;
}

void Sparse_delete_w_override_on_remove_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsIsA, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = on_remove_isa
    });

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_int(0, on_remove_isa_invoked);

    ecs_delete(world, e);

    test_int(1, on_remove_isa_invoked);

    ecs_fini(world);
}

void Sparse_manual_override_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_owns(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_assert(p == ecs_get(world, base, Position));
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_assert(p != ecs_get(world, base, Position));
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_remove(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_owns(world, e, Position));

    ecs_fini(world);
}

void Sparse_auto_override_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});
    ecs_add_id(world, base, ECS_AUTO_OVERRIDE | ecs_id(Position));

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);

    if (!fragment) {
        test_int(ecs_get_type(world, e)->count, 1);
    } else {
        test_int(ecs_get_type(world, e)->count, 2);
    }
    
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, e, Position);
    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_owns(world, e, Position));

    ecs_fini(world);
}

void Sparse_auto_override_component_no_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t base = ecs_new(world);
    ecs_add_id(world, base, ECS_AUTO_OVERRIDE | ecs_id(Position));

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);

    if (!fragment) {
        test_int(ecs_get_type(world, e)->count, 1);
    } else {
        test_int(ecs_get_type(world, e)->count, 2);
    }
    
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));

    ecs_remove(world, e, Position);
    test_assert(!ecs_owns(world, e, Position));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_bulk_init(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Position p[] = {
        {10, 20},
        {30, 40},
        {50, 60}
    };

    void *data[] = {p};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position)},
        .data = data
    });

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    {
        const Position *p = ecs_get(world, entities[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    } {
        const Position *p = ecs_get(world, entities[1], Position);
        test_assert(p != NULL);
        test_int(p->x, 30); test_int(p->y, 40);
    } {
        const Position *p = ecs_get(world, entities[2], Position);
        test_assert(p != NULL);
        test_int(p->x, 50); test_int(p->y, 60);
    }

    ecs_fini(world);
}

void Sparse_bulk_init_w_non_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Position p[] = {
        {10, 20},
        {30, 40},
        {50, 60}
    };

    Velocity v[] = {
        {1, 2},
        {3, 4},
        {5, 6}
    };

    void *data[] = {p, v};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position), ecs_id(Velocity)},
        .data = data
    });

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    test_assert(ecs_has(world, entities[0], Velocity));
    test_assert(ecs_has(world, entities[1], Velocity));
    test_assert(ecs_has(world, entities[2], Velocity));

    {
        const Position *p = ecs_get(world, entities[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    } {
        const Position *p = ecs_get(world, entities[1], Position);
        test_assert(p != NULL);
        test_int(p->x, 30); test_int(p->y, 40);
    } {
        const Position *p = ecs_get(world, entities[2], Position);
        test_assert(p != NULL);
        test_int(p->x, 50); test_int(p->y, 60);
    }

    {
        const Velocity *p = ecs_get(world, entities[0], Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1); test_int(p->y, 2);
    } {
        const Velocity *p = ecs_get(world, entities[1], Velocity);
        test_assert(p != NULL);
        test_int(p->x, 3); test_int(p->y, 4);
    } {
        const Velocity *p = ecs_get(world, entities[2], Velocity);
        test_assert(p != NULL);
        test_int(p->x, 5); test_int(p->y, 6);
    }

    ecs_fini(world);
}

void Sparse_ctor_after_emplace(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
    });

    ecs_entity_t e = ecs_new(world);

    bool is_new;
    ecs_emplace(world, e, Position, &is_new);
    test_bool(true, is_new);

    test_int(0, position_ctor_invoked);
    test_int(0, position_dtor_invoked);

    ecs_fini(world);
}

void Sparse_ctor_dtor_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(0, position_dtor_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_remove(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_dtor_invoked);

    ecs_fini(world);
}

void Sparse_ctor_dtor_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(0, position_dtor_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_clear(world, e);

    test_int(1, position_ctor_invoked);
    test_int(1, position_dtor_invoked);

    ecs_fini(world);
}

void Sparse_ctor_dtor_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(0, position_dtor_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_delete(world, e);

    test_int(1, position_ctor_invoked);
    test_int(1, position_dtor_invoked);

    ecs_fini(world);
}

void Sparse_ctor_dtor_after_fini(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(0, position_dtor_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);

    test_int(1, position_ctor_invoked);
    test_int(1, position_dtor_invoked);
}

void Sparse_on_add_remove_after_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position),
        .on_add = Position_on_add,
        .on_remove = Position_on_remove,
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(0, position_dtor_invoked);
    test_int(0, position_on_remove_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_remove(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_dtor_invoked);
    test_int(1, position_on_remove_invoked);

    ecs_fini(world);
}

void Sparse_on_add_remove_after_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position),
        .on_add = Position_on_add,
        .on_remove = Position_on_remove,
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(0, position_dtor_invoked);
    test_int(0, position_on_remove_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_clear(world, e);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_dtor_invoked);
    test_int(1, position_on_remove_invoked);

    ecs_fini(world);
}

void Sparse_on_add_remove_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position),
        .on_add = Position_on_add,
        .on_remove = Position_on_remove,
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(0, position_dtor_invoked);
    test_int(0, position_on_remove_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_delete(world, e);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_dtor_invoked);
    test_int(1, position_on_remove_invoked);

    ecs_fini(world);
}

void Sparse_on_add_remove_after_fini(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position),
        .on_add = Position_on_add,
        .on_remove = Position_on_remove,
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(0, position_dtor_invoked);
    test_int(0, position_on_remove_invoked);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }

    ecs_fini(world);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_dtor_invoked);
    test_int(1, position_on_remove_invoked);
}

void Sparse_on_set_after_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = Position_on_add,
        .on_set = Position_on_set
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {30, 40});

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_on_set_invoked);
    test_int(30, position_on_set_value.x);
    test_int(40, position_on_set_value.y);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 30);
        test_int(ptr->y, 40);
    }

    ecs_fini(world);
}

void Sparse_on_set_after_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = Position_on_add,
        .on_set = Position_on_set
    });

    ecs_entity_t e = ecs_new(world);

    Position *p = ecs_ensure(world, e, Position);
    test_assert(p != NULL);
    p->x = 30;
    p->y = 40;
    ecs_modified(world, e, Position);

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_on_set_invoked);
    test_int(30, position_on_set_value.x);
    test_int(40, position_on_set_value.y);

    {
        const Position *ptr = ecs_get(world, e, Position);
        test_int(ptr->x, 30);
        test_int(ptr->y, 40);
    }

    ecs_fini(world);
}

void Sparse_on_set_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = Position_on_add,
        .on_set = Position_on_set
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_on_set_invoked);
    test_int(10, position_on_set_value.x);
    test_int(20, position_on_set_value.y);
    
    position_ctor_invoked  = 0;
    position_on_add_invoked = 0;
    position_on_set_invoked = 0;

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_on_set_invoked);
    test_int(30, position_on_set_value.x);
    test_int(40, position_on_set_value.y);

    ecs_fini(world);
}

void Sparse_on_set_after_clone(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = Position_on_add,
        .on_set = Position_on_set
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_assert(ecs_has(world, e, Position));

    position_ctor_invoked = 0;
    position_on_add_invoked = 0;
    position_on_set_invoked = 0;

    ecs_entity_t c = ecs_clone(world, 0, e, true);
    test_assert(c != 0);
    test_assert(ecs_has(world, c, Position));

    test_int(1, position_ctor_invoked);
    test_int(1, position_on_add_invoked);
    test_int(1, position_on_set_invoked);

    const Position *p = ecs_get(world, c, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_on_set_after_bulk_init(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = Position_on_add,
        .on_set = Position_on_set_bulk
    });

    Position p[] = {
        {10, 20},
        {30, 40},
        {50, 60}
    };

    void *data[] = {p};

    const ecs_entity_t *entities = ecs_bulk_init(world, &(ecs_bulk_desc_t){
        .count = 3,
        .ids = {ecs_id(Position)},
        .data = data
    });

    test_assert(ecs_has(world, entities[0], Position));
    test_assert(ecs_has(world, entities[1], Position));
    test_assert(ecs_has(world, entities[2], Position));

    {
        const Position *p = ecs_get(world, entities[0], Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    } {
        const Position *p = ecs_get(world, entities[1], Position);
        test_assert(p != NULL);
        test_int(p->x, 30); test_int(p->y, 40);
    } {
        const Position *p = ecs_get(world, entities[2], Position);
        test_assert(p != NULL);
        test_int(p->x, 50); test_int(p->y, 60);
    }

    test_int(3, position_ctor_invoked);
    test_int(3, position_on_add_invoked);
    test_int(3, position_on_set_invoked);

    ecs_fini(world);
}

static void Position_add_observer(ecs_iter_t *it) {
    probe_iter(it);
    test_int(it->count, 1);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
}

static void Foo_observer(ecs_iter_t *it) {
    probe_iter(it);
    test_int(it->count, 1);
}

static void Position_set_observer(ecs_iter_t *it) {
    probe_iter(it);
    test_int(it->count, 1);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Sparse_on_add_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnAdd},
        .callback = Position_add_observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);
    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_add_observer_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = Foo }},
        .events = {EcsOnAdd},
        .callback = Foo_observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);
    ecs_entity_t e = ecs_new_w(world, Foo);
    test_assert(e != 0);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], Foo);

    ecs_fini(world);
}

void Sparse_on_set_observer_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);

    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_set_observer_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);

    Position *p = ecs_ensure(world, e, Position);
    test_assert(p != NULL);
    p->x = 10;
    p->y = 20;

    test_int(ctx.invoked, 0);

    ecs_modified(world, e, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_set_observer_insert(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = Position_set_observer,
        .ctx = &ctx
    });
    
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_remove_observer_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_remove_observer_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    test_int(ctx.invoked, 0);

    ecs_clear(world, e);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_remove_observer_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, e);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Sparse_on_remove_observer_fini(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    test_int(ctx.invoked, 0);

    ecs_fini(world);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));
}

void Sparse_on_remove_observer_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);

    Probe ctx = {0};
    
    ecs_observer(world, {
        .query.terms = {{ .id = Foo }},
        .events = {EcsOnRemove},
        .callback = Foo_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_assert(e != 0);

    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Foo);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], Foo);

    ecs_fini(world);
}

void Sparse_on_set_after_remove_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});
    ecs_auto_override(world, base, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_owns(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_assert(p != ecs_get(world, base, Position));
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_set(world, e, Position, {30, 40});

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_remove(world, e, Position);

    test_assert(ecs_has(world, e, Position));
    test_assert(!ecs_owns(world, e, Position));

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

static void Position_Velocity_add_observer(ecs_iter_t *it) {
    probe_iter(it);
    test_int(it->count, 1);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    Velocity *v = ecs_field_at(it, Velocity, 1, 0);
    test_assert(v != NULL);
}

static void Position_Velocity_set_observer(ecs_iter_t *it) {
    probe_iter(it);
    test_int(it->count, 1);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    Velocity *v = ecs_field_at(it, Velocity, 1, 0);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Sparse_on_add_observer_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }, { .id = ecs_id(Velocity) }},
        .events = {EcsOnAdd},
        .callback = Position_Velocity_add_observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);
    ecs_entity_t e = ecs_insert(world, 
        ecs_value(Position, {10, 20}),
        ecs_value(Velocity, {1, 2}));
    test_assert(e != 0);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));
    test_uint(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Sparse_on_set_observer_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }, { .id = ecs_id(Velocity) }},
        .events = {EcsOnSet},
        .callback = Position_Velocity_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_set(world, e, Velocity, {1, 2});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));
    test_uint(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Sparse_on_set_observer_w_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = Position_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    const Position *ptr = ecs_get(world, i, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void dummy_obs(ecs_iter_t *it) {
    probe_iter(it);
}

void Sparse_on_set_observer_w_child_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = probe_iter,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t pc = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set(world, pc, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);

    const Position *ptr = ecs_get(world, it.entities[0], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    test_bool(false, ecs_children_next(&it));

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Sparse_on_set_observer_w_n_children_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = probe_iter,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t pc1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set(world, pc1, Position, {10, 20});
    ecs_entity_t pc2 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set(world, pc2, Position, {30, 40});

    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(2, it.count);

    {
        const Position *ptr = ecs_get(world, it.entities[0], Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Position *ptr = ecs_get(world, it.entities[1], Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 30);
        test_int(ptr->y, 40);
    }

    test_bool(false, ecs_children_next(&it));

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Sparse_on_set_observer_w_child_override_parent_hierarchy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = probe_iter,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t pc = ecs_new_w_parent(world, p, NULL);
    ecs_set(world, pc, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);

    const Position *ptr = ecs_get(world, it.entities[0], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    test_bool(false, ecs_children_next(&it));

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Sparse_on_set_observer_w_n_children_override_parent_hierarchy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = probe_iter,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t pc1 = ecs_new_w_parent(world, p, NULL);
    ecs_set(world, pc1, Position, {10, 20});
    ecs_entity_t pc2 = ecs_new_w_parent(world, p, NULL);
    ecs_set(world, pc2, Position, {30, 40});

    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(2, it.count);

    {
        const Position *ptr = ecs_get(world, it.entities[0], Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 10);
        test_int(ptr->y, 20);
    }
    {
        const Position *ptr = ecs_get(world, it.entities[1], Position);
        test_assert(ptr != NULL);
        test_int(ptr->x, 30);
        test_int(ptr->y, 40);
    }

    test_bool(false, ecs_children_next(&it));

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Sparse_on_set_observer_w_child_override_and_on_add_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    Probe ctx = {0};
    Probe ctx_on_add = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = probe_iter,
        .ctx = &ctx
    });

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_pair(EcsIsA, EcsWildcard) }},
        .events = {EcsOnAdd},
        .callback = probe_iter,
        .ctx = &ctx_on_add
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t pc = ecs_new_w_parent(world, p, NULL);
    ecs_set(world, pc, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);

    const Position *ptr = ecs_get(world, it.entities[0], Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    test_bool(false, ecs_children_next(&it));

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Sparse_on_remove_observer_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }, { .id = ecs_id(Velocity) }},
        .events = {EcsOnRemove},
        .callback = Position_Velocity_set_observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_set(world, e, Velocity, {1, 2});

    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.c[0][0], ecs_id(Position));
    test_uint(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);

    test_int(ctx.invoked, 1);
}

void Sparse_sparse_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get_pair(world, e, Position, Tgt));

    ecs_set_pair(world, e, Position, Tgt, {10, 20});
    const Position *ptr = ecs_get_pair(world, e, Position, Tgt);
    test_assert(ptr != NULL);

    ecs_add(world, e, Foo);
    test_assert(ptr == ecs_get_pair(world, e, Position, Tgt));

    ecs_fini(world);
}

void Sparse_sparse_relationship_second(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get_pair_second(world, e, Rel, Position));

    ecs_set_pair_second(world, e, Rel, Position, {10, 20});
    const Position *ptr = ecs_get_pair_second(world, e, Rel, Position);
    test_assert(ptr != NULL);

    ecs_add(world, e, Foo);
    test_assert(ptr == ecs_get_pair_second(world, e, Rel, Position));

    ecs_fini(world);
}

void Sparse_exclusive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, TgtA);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_add_pair(world, e, Rel, TgtB);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_remove_pair(world, e, Rel, TgtB);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_exclusive_pair_w_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_id(world, ecs_id(Position), EcsExclusive);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, TgtA, {10, 20});
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    ecs_set_pair(world, e, Position, TgtB, {30, 40});
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_remove_pair(world, e, ecs_id(Position), TgtB);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    ecs_fini(world);
}

void Sparse_exclusive_pair_w_hooks(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_id(world, ecs_id(Position), EcsExclusive);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .on_add = ecs_on_add(Position),
        .dtor = ecs_dtor(Position),
        .on_remove = ecs_on_remove(Position)
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, TgtA, {10, 20});
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 0);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 0);

    position_ctor_invoked = 0;
    position_dtor_invoked = 0;
    position_on_add_invoked = 0;
    position_on_remove_invoked = 0;

    ecs_set_pair(world, e, Position, TgtB, {30, 40});
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_int(position_ctor_invoked, 1);
    test_int(position_dtor_invoked, 1);
    test_int(position_on_add_invoked, 1);
    test_int(position_on_remove_invoked, 1);

    position_ctor_invoked = 0;
    position_dtor_invoked = 0;
    position_on_add_invoked = 0;
    position_on_remove_invoked = 0;

    Position_x = 30;
    Position_y = 40;

    ecs_remove_pair(world, e, ecs_id(Position), TgtB);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    test_int(position_ctor_invoked, 0);
    test_int(position_dtor_invoked, 1);
    test_int(position_on_add_invoked, 0);
    test_int(position_on_remove_invoked, 1);

    ecs_fini(world);
}

void Sparse_exclusive_pair_w_observers(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_id(world, ecs_id(Position), EcsExclusive);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    int invoked_tgt_a = 0, invoked_tgt_b = 0;

    ecs_observer(world, {
        .query.terms = {{ ecs_pair_t(Position, TgtA) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_a
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair_t(Position, TgtB) }},
        .events = { EcsOnRemove },
        .callback = OnPair,
        .ctx = &invoked_tgt_b
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, TgtA, {10, 20});
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    test_int(invoked_tgt_a, 0);
    test_int(invoked_tgt_b, 0);

    ecs_set_pair(world, e, Position, TgtB, {30, 40});
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_int(invoked_tgt_a, 1);
    test_int(invoked_tgt_b, 0);

    ecs_remove_pair(world, e, ecs_id(Position), TgtB);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    test_int(invoked_tgt_a, 1);
    test_int(invoked_tgt_b, 1);

    ecs_fini(world);
}

void Sparse_target_1_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);

    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));

    ecs_remove_pair(world, e1, Rel, TgtB);
    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));
    test_assert(ecs_has_pair(world, e1, Rel, TgtA));

    ecs_remove_pair(world, e1, Rel, TgtA);
    test_uint(0, ecs_get_target(world, e1, Rel, 0));
    test_assert(!ecs_has_pair(world, e1, Rel, TgtA));

    ecs_remove_pair(world, e2, Rel, TgtA);
    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));
    test_assert(ecs_has_pair(world, e2, Rel, TgtB));

    ecs_remove_pair(world, e2, Rel, TgtB);
    test_uint(0, ecs_get_target(world, e2, Rel, 0));
    test_assert(!ecs_has_pair(world, e2, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_target_2_pairs(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, TgtD);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_add_pair(world, e1, Rel, TgtC);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);
    ecs_add_pair(world, e2, Rel, TgtD);

    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(TgtC, ecs_get_target(world, e1, Rel, 1));
    test_uint(0, ecs_get_target(world, e1, Rel, 2));

    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(TgtD, ecs_get_target(world, e2, Rel, 1));
    test_uint(0, ecs_get_target(world, e2, Rel, 2));

    ecs_fini(world);
}

void Sparse_target_exclusive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);

    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));

    ecs_fini(world);
}

void Sparse_target_exclusive_pair_after_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);

    test_assert(ecs_has_pair(world, e1, Rel, TgtA));
    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    test_assert(ecs_has_pair(world, e2, Rel, TgtB));
    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));

    ecs_add_pair(world, e1, Rel, TgtB);
    ecs_add_pair(world, e2, Rel, TgtA);

    test_assert(ecs_has_pair(world, e1, Rel, TgtB));
    test_uint(TgtB, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    test_assert(ecs_has_pair(world, e2, Rel, TgtA));
    test_uint(TgtA, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));

    ecs_fini(world);
}

void Sparse_target_exclusive_pair_after_add_same(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);

    test_assert(ecs_has_pair(world, e1, Rel, TgtA));
    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    test_assert(ecs_has_pair(world, e2, Rel, TgtB));
    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));

    ecs_add_pair(world, e1, Rel, TgtA);
    ecs_add_pair(world, e2, Rel, TgtB);

    test_assert(ecs_has_pair(world, e1, Rel, TgtA));
    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    test_assert(ecs_has_pair(world, e2, Rel, TgtB));
    test_uint(TgtB, ecs_get_target(world, e2, Rel, 0));
    test_uint(0, ecs_get_target(world, e2, Rel, 1));

    ecs_fini(world);
}

void Sparse_target_from_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, TgtD);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_pair(world, Rel, TgtA);
    ecs_add_pair(world, base, Rel, TgtC);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);

    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(TgtC, ecs_get_target(world, e1, Rel, 1));
    test_uint(0, ecs_get_target(world, e1, Rel, 2));

    ecs_fini(world);
}

void Sparse_exclusive_target_from_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, TgtD);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_entity_t base = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);

    test_uint(TgtA, ecs_get_target(world, e1, Rel, 0));
    test_uint(0, ecs_get_target(world, e1, Rel, 1));

    ecs_fini(world);
}

void Sparse_target_for_base(void) {
    if (!fragment) test_quarantine("April 7 2025");
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t base_1 = ecs_new_w(world, Foo);
    ecs_entity_t base_2 = ecs_new_w(world, Bar);
    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, base_1);
    ecs_add_pair(world, e1, Rel, base_2);

    test_uint(base_1, ecs_get_target_for(world, e1, Rel, Foo));
    test_uint(base_2, ecs_get_target_for(world, e1, Rel, Bar));
    test_uint(0, ecs_get_target_for(world, e1, Rel, Hello));

    ecs_fini(world);
}

void Sparse_target_for_self_sparse_component(void) {
    if (!fragment) test_quarantine("April 7 2025");
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);
    ecs_add_id(world, Bar, EcsSparse);
    if (!fragment) ecs_add_id(world, Bar, EcsDontFragment);
    ecs_add_id(world, Hello, EcsSparse);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_add(world, e1, Bar);

    test_uint(e1, ecs_get_target_for(world, e1, Rel, Foo));
    test_uint(e1, ecs_get_target_for(world, e1, Rel, Bar));
    test_uint(0, ecs_get_target_for(world, e1, Rel, Hello));

    ecs_fini(world);
}

void Sparse_target_for_base_sparse_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);
    ecs_add_id(world, Bar, EcsSparse);
    if (!fragment) ecs_add_id(world, Bar, EcsDontFragment);
    ecs_add_id(world, Hello, EcsSparse);

    ecs_entity_t base_1 = ecs_new_w(world, Foo);
    ecs_entity_t base_2 = ecs_new_w(world, Bar);
    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, base_1);
    ecs_add_pair(world, e1, Rel, base_2);

    test_uint(base_1, ecs_get_target_for(world, e1, Rel, Foo));
    test_uint(base_2, ecs_get_target_for(world, e1, Rel, Bar));
    test_uint(0, ecs_get_target_for(world, e1, Rel, Hello));

    ecs_fini(world);
}

void Sparse_defer_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }

    test_assert(!ecs_has(stage_1, e, Position));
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

void Sparse_defer_ensure_w_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }

    ecs_modified(stage_1, e, Position);

    test_assert(!ecs_has(stage_1, e, Position));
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

void Sparse_defer_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});

    test_assert(!ecs_has(stage_1, e, Position));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    ecs_fini(world);
}

void Sparse_defer_emplace(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, true);
        p->x = 10;
        p->y = 20;
    }

    test_assert(!ecs_has(stage_1, e, Position));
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

void Sparse_defer_emplace_w_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, true);
        p->x = 10;
        p->y = 20;
    }

    ecs_modified(stage_1, e, Position);

    test_assert(!ecs_has(stage_1, e, Position));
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

void Sparse_defer_ensure_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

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

void Sparse_defer_ensure_existing_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        p->x = 30;
        p->y = 40;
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

void Sparse_defer_ensure_w_modified_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }

    ecs_modified(stage_1, e, Position);

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Sparse_defer_set_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});

    ecs_merge(stage_1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    ecs_fini(world);
}

void Sparse_defer_emplace_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, false);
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

void Sparse_defer_emplace_w_modified_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, false);
        p->x = 10;
        p->y = 20;
    }

    ecs_modified(stage_1, e, Position);

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_ensure(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    {
        Velocity *p = ecs_ensure(stage_1, e, Velocity);
        test_assert(p != NULL);
        p->x = 1;
        p->y = 2;
    }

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
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_ensure_w_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    ecs_modified(stage_1, e, Position);

    {
        Velocity *p = ecs_ensure(stage_1, e, Velocity);
        test_assert(p != NULL);
        p->x = 1;
        p->y = 2;
    }
    ecs_modified(stage_1, e, Velocity);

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
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_emplace(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, true);
        p->x = 10;
        p->y = 20;
    }

    {
        bool is_new = false;
        Velocity *p = ecs_emplace(stage_1, e, Velocity, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, true);
        p->x = 1;
        p->y = 2;
    }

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
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_emplace_w_modified(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, true);
        p->x = 10;
        p->y = 20;
    }
    ecs_modified(stage_1, e, Position);

    {
        bool is_new = false;
        Velocity *p = ecs_emplace(stage_1, e, Velocity, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, true);
        p->x = 1;
        p->y = 2;
    }
    ecs_modified(stage_1, e, Velocity);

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
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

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
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_set_w_fragmenting(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Velocity, {1, 2});
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Velocity));
    test_assert(ecs_has(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_ensure_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    {
        Velocity *p = ecs_ensure(stage_1, e, Velocity);
        test_assert(p != NULL);
        p->x = 1;
        p->y = 2;
    }

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_ensure_existing_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    {
        Velocity *p = ecs_ensure(stage_1, e, Velocity);
        test_assert(p != NULL);
        p->x = 1;
        p->y = 2;
    }
    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        p->x = 30;
        p->y = 40;
    }
    {
        Velocity *p = ecs_ensure(stage_1, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
        p->x = 3;
        p->y = 4;
    }

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 3);
        test_int(p->y, 4);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_ensure_w_modified_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        Position *p = ecs_ensure(stage_1, e, Position);
        test_assert(p != NULL);
        p->x = 10;
        p->y = 20;
    }
    ecs_modified(stage_1, e, Position);

    {
        Velocity *p = ecs_ensure(stage_1, e, Velocity);
        test_assert(p != NULL);
        p->x = 1;
        p->y = 2;
    }
    ecs_modified(stage_1, e, Velocity);

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_emplace_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, false);
        p->x = 10;
        p->y = 20;
    }

    {
        bool is_new = false;
        Velocity *p = ecs_emplace(stage_1, e, Velocity, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, false);
        p->x = 1;
        p->y = 2;
    }

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_emplace_w_modified_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    {
        bool is_new = false;
        Position *p = ecs_emplace(stage_1, e, Position, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, false);
        p->x = 10;
        p->y = 20;
    }
    ecs_modified(stage_1, e, Position);

    {
        bool is_new = false;
        Velocity *p = ecs_emplace(stage_1, e, Velocity, &is_new);
        test_assert(p != NULL);
        test_bool(is_new, false);
        p->x = 1;
        p->y = 2;
    }
    ecs_modified(stage_1, e, Velocity);

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_set_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});
    ecs_set(stage_1, e, Velocity, {1, 2});

    ecs_merge(stage_1);

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
        test_int(p->x, 1);
        test_int(p->y, 2);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_set_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});
    ecs_remove(stage_1, e, Position);

    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p == NULL);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_set_remove_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_set(stage_1, e, Position, {10, 20});
    ecs_remove(stage_1, e, Position);

    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p == NULL);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Position);
    ecs_add(stage_1, e, Velocity);
    test_assert(!ecs_has(stage_1, e, Position));
    test_assert(!ecs_has(stage_1, e, Velocity));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p != NULL);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_add_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, ecs_id(Position), TgtA);
    ecs_add_pair(stage_1, e, ecs_id(Position), TgtB);
    test_assert(!ecs_has_pair(stage_1, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(stage_1, e, ecs_id(Position), TgtB));
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 0) == 0);
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 1) == 0);
    ecs_merge(stage_1);
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtB));

    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p != NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p != NULL);
    }

    test_assert(ecs_get_target(world, e, ecs_id(Position), 0) == TgtA);
    test_assert(ecs_get_target(world, e, ecs_id(Position), 1) == TgtB);

    ecs_fini(world);
}

void Sparse_defer_batched_add_exclusive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsExclusive);
    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, ecs_id(Position), TgtA);
    ecs_add_pair(stage_1, e, ecs_id(Position), TgtB);
    test_assert(!ecs_has_pair(stage_1, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(stage_1, e, ecs_id(Position), TgtB));
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 0) == 0);
    ecs_merge(stage_1);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtB));

    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p != NULL);
    }

    // printf("%s\n", ecs_get_path(world, ecs_get_target(world, e, ecs_id(Position), 0)));

    test_assert(ecs_get_target(world, e, ecs_id(Position), 0) == TgtB);
    test_assert(ecs_get_target(world, e, ecs_id(Position), 1) == 0);

    ecs_fini(world);
}

void Sparse_defer_batched_add_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);
    ecs_add_id(world, Bar, EcsSparse);
    if (!fragment) ecs_add_id(world, Bar, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e, Foo);
    ecs_add(stage_1, e, Bar);
    test_assert(!ecs_has(stage_1, e, Foo));
    test_assert(!ecs_has(stage_1, e, Bar));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Sparse_defer_batched_add_pair_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, Rel, TgtA);
    ecs_add_pair(stage_1, e, Rel, TgtB);
    test_assert(!ecs_has_pair(stage_1, e, Rel, TgtA));
    test_assert(!ecs_has_pair(stage_1, e, Rel, TgtB));
    ecs_merge(stage_1);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_defer_batched_add_exclusive_pair_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, Rel, TgtA);
    ecs_add_pair(stage_1, e, Rel, TgtB);
    test_assert(!ecs_has_pair(stage_1, e, Rel, TgtA));
    test_assert(!ecs_has_pair(stage_1, e, Rel, TgtB));
    ecs_merge(stage_1);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_defer_batched_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    ecs_remove(stage_1, e, Velocity);
    test_assert(ecs_has(stage_1, e, Position));
    test_assert(ecs_has(stage_1, e, Velocity));
    ecs_merge(stage_1);
    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p == NULL);
    }
    {
        const Velocity *p = ecs_get(world, e, Velocity);
        test_assert(p == NULL);
    }

    ecs_fini(world);
}

void Sparse_defer_batched_remove_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    ecs_add_pair(world, e, ecs_id(Position), TgtB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_pair(stage_1, e, ecs_id(Position), TgtA);
    ecs_remove_pair(stage_1, e, ecs_id(Position), TgtB);
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 0) == TgtA);
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 1) == TgtB);
    test_assert(ecs_has_pair(stage_1, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(stage_1, e, ecs_id(Position), TgtB));
    ecs_merge(stage_1);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));

    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    test_assert(ecs_get_target(world, e, ecs_id(Position), 0) == 0);
    test_assert(ecs_get_target(world, e, ecs_id(Position), 1) == 0);

    ecs_fini(world);
}

void Sparse_defer_batched_remove_exclusive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsExclusive);
    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, ecs_id(Position), TgtA);
    ecs_add_pair(world, e, ecs_id(Position), TgtB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_pair(stage_1, e, ecs_id(Position), TgtB);
    test_assert(!ecs_has_pair(stage_1, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(stage_1, e, ecs_id(Position), TgtB));
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 0) == TgtB);
    test_assert(ecs_get_target(stage_1, e, ecs_id(Position), 1) == 0);
    ecs_merge(stage_1);
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtB));

    {
        const Position *p = ecs_get_pair(world, e, Position, TgtA);
        test_assert(p == NULL);
    }
    {
        const Position *p = ecs_get_pair(world, e, Position, TgtB);
        test_assert(p == NULL);
    }

    test_assert(ecs_get_target(world, e, ecs_id(Position), 0) == 0);
    test_assert(ecs_get_target(world, e, ecs_id(Position), 1) == 0);

    ecs_fini(world);
}

void Sparse_defer_batched_remove_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);
    ecs_add_id(world, Bar, EcsSparse);
    if (!fragment) ecs_add_id(world, Bar, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Foo);
    ecs_add(world, e, Bar);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Foo);
    ecs_remove(stage_1, e, Bar);
    test_assert(ecs_has(stage_1, e, Foo));
    test_assert(ecs_has(stage_1, e, Bar));
    ecs_merge(stage_1);
    test_assert(!ecs_has(world, e, Foo));
    test_assert(!ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Sparse_defer_batched_remove_pair_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, TgtA);
    ecs_add_pair(world, e, Rel, TgtB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_pair(stage_1, e, Rel, TgtA);
    ecs_remove_pair(stage_1, e, Rel, TgtB);
    test_assert(ecs_has_pair(stage_1, e, Rel, TgtA));
    test_assert(ecs_has_pair(stage_1, e, Rel, TgtB));
    ecs_merge(stage_1);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_defer_batched_remove_exclusive_pair_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, TgtA);
    ecs_add_pair(world, e, Rel, TgtB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_pair(stage_1, e, Rel, TgtB);
    test_assert(!ecs_has_pair(stage_1, e, Rel, TgtA));
    test_assert(ecs_has_pair(stage_1, e, Rel, TgtB));
    ecs_merge(stage_1);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_defer_change_exclusive(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ECS_TAG(world, Movement);
    ecs_add_id(world, Movement, EcsSparse);
    ecs_add_id(world, Movement, EcsExclusive);
    if (!fragment) ecs_add_id(world, Movement, EcsDontFragment);

    ECS_TAG(world, Walking);
    ECS_TAG(world, Running);
    ECS_TAG(world, Jumping);

    ecs_entity_t e0 = ecs_entity(world, { .name = "e0" });
    ecs_add(world, e0, Position);
    ecs_add_pair(world, e0, Movement, Jumping);
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add(world, e1, Position);
    ecs_add_pair(world, e1, Movement, Walking);
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add(world, e2, Position);
    ecs_add_pair(world, e2, Movement, Running);
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_add(world, e3, Position);
    ecs_add_pair(world, e3, Movement, Walking);
    ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
    ecs_add(world, e4, Position);
    ecs_add_pair(world, e4, Movement, Running);
    ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
    ecs_add(world, e5, Position);
    ecs_add_pair(world, e5, Movement, Jumping);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e1, Movement, Jumping);
    ecs_add_pair(stage_1, e3, Movement, Jumping);
    ecs_merge(stage_1);

    test_assert(ecs_has_pair(world, e0, Movement, Jumping));
    test_assert(ecs_has_pair(world, e1, Movement, Jumping));
    test_assert(ecs_has_pair(world, e2, Movement, Running));
    test_assert(ecs_has_pair(world, e3, Movement, Jumping));
    test_assert(ecs_has_pair(world, e4, Movement, Running));
    test_assert(ecs_has_pair(world, e5, Movement, Jumping));

    ecs_fini(world);
}

void Sparse_defer_add_pair_2_commands(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, Rel, Tgt);
    ecs_add(stage_1, e, Tag);
    test_assert(!ecs_has_pair(stage_1, e, Rel, Tgt));
    test_assert(!ecs_has(stage_1, e, Tag));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Tag));
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Sparse_defer_add_pair_exclusive_2_commands(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world);
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, Rel, Tgt);
    ecs_add(stage_1, e, Tag);
    test_assert(!ecs_has_pair(stage_1, e, Rel, Tgt));
    test_assert(!ecs_has(stage_1, e, Tag));
    ecs_merge(stage_1);
    test_assert(ecs_has(world, e, Tag));
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Sparse_dont_fragment_trait_without_sparse_trait(void) {
    if (fragment) {
        test_assert(true);
        return;
    }

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_add(world, e, Position);
    test_assert(NULL != ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_on_delete_sparse_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnDelete, EcsRemove);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(ecs_has(world, e, Position));

    ecs_delete(world, ecs_id(Position));

    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Sparse_on_delete_sparse_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnDelete, EcsDelete);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(ecs_has(world, e, Position));

    ecs_delete(world, ecs_id(Position));

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Sparse_component_delete_sparse_multiple_entities(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnDelete, EcsDelete);

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_entity_t e2 = ecs_new_w(world, Position);
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete_with(world, ecs_id(Position));
    ecs_merge(stage_1);

    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));

    ecs_fini(world);
}

void Sparse_on_delete_sparse_panic(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnDelete, EcsPanic);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(ecs_has(world, e, Position));

    test_expect_abort();
    ecs_delete(world, ecs_id(Position));
}

void Sparse_on_delete_target_sparse_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsRemove);

    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, tgt);
    test_assert(ecs_has_pair(world, e, Rel, tgt));

    ecs_delete(world, tgt);

    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_has_pair(world, e, Rel, tgt));

    ecs_fini(world);
}

void Sparse_on_delete_target_sparse_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsDelete);

    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, tgt);
    test_assert(ecs_has_pair(world, e, Rel, tgt));

    ecs_delete(world, tgt);

    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Sparse_on_delete_target_sparse_panic(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsPanic);

    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, tgt);
    test_assert(ecs_has_pair(world, e, Rel, tgt));

    test_expect_abort();
    ecs_delete(world, tgt);
}

void Sparse_delete_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    
    ecs_add_pair(world, e, Rel, TgtA);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_add_pair(world, e, Rel, TgtB);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_delete(world, Rel);

    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_delete_parent_of_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t parent = ecs_new(world);
    ecs_add_pair(world, Rel, EcsChildOf, parent);

    ecs_entity_t e = ecs_new(world);
    
    ecs_add_pair(world, e, Rel, TgtA);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_add_pair(world, e, Rel, TgtB);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_delete(world, parent);

    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_delete_exclusive_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    
    ecs_add_pair(world, e, Rel, TgtA);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_add_pair(world, e, Rel, TgtB);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_delete(world, Rel);

    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_delete_parent_of_exclusive_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t parent = ecs_new(world);
    ecs_add_pair(world, Rel, EcsChildOf, parent);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, Rel, TgtA);
    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_add_pair(world, e, Rel, TgtB);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_delete(world, parent);

    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_add_before_recycle_non_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t T = ecs_new(world);
    ecs_add_id(world, T, EcsSparse);
    if (!fragment) ecs_add_id(world, T, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, T);
    test_assert(ecs_has_id(world, e, T));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_delete(world, T);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != T);
    test_assert((uint32_t)recycled == T);

    ecs_add_id(world, e, recycled);
    test_assert(ecs_has_id(world, e, recycled));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 1);

    ecs_fini(world);
}

void Sparse_add_before_recycle_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);

    ecs_entity_t T = ecs_new(world);
    ecs_add_id(world, T, EcsSparse);
    if (!fragment) ecs_add_id(world, T, EcsDontFragment);

    ecs_add_id(world, e, T);
    test_assert(ecs_has_id(world, e, T));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_delete(world, T);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != T);
    test_assert((uint32_t)recycled == T);
    
    ecs_add_id(world, recycled, EcsSparse);
    if (!fragment) ecs_add_id(world, recycled, EcsDontFragment);

    ecs_add_id(world, e, recycled);
    test_assert(ecs_has_id(world, e, recycled));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_fini(world);
}

void Sparse_add_pair_before_recycle_non_sparse_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));

    ecs_delete(world, R);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != R);
    test_assert((uint32_t)recycled == R);

    ecs_add_pair(world, e, recycled, tgt);
    test_assert(ecs_has_pair(world, e, recycled, tgt));
    test_int(ecs_get_type(world, e)->count, 1);

    ecs_fini(world);
}

void Sparse_add_pair_before_recycle_sparse_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_delete(world, R);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != R);
    test_assert((uint32_t)recycled == R);
    if (!fragment) ecs_add_id(world, recycled, EcsDontFragment);

    ecs_add_pair(world, e, recycled, tgt);
    test_assert(ecs_has_pair(world, e, recycled, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_fini(world);
}

void Sparse_add_pair_before_recycle_sparse_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_entity_t tgt = ecs_new(world);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_delete(world, tgt);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != tgt);
    test_assert((uint32_t)recycled == tgt);

    ecs_add_pair(world, e, R, recycled);
    test_assert(ecs_has_pair(world, e, R, recycled));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_fini(world);
}

void Sparse_remove_before_recycle_non_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t T = ecs_new(world);
    ecs_add_id(world, T, EcsSparse);
    if (!fragment) ecs_add_id(world, T, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, T);
    test_assert(ecs_has_id(world, e, T));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_id(world, e, T);
    test_assert(!ecs_has_id(world, e, T));

    ecs_delete(world, T);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != T);
    test_assert((uint32_t)recycled == T);

    ecs_add_id(world, e, recycled);
    test_assert(ecs_has_id(world, e, recycled));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 1);
    ecs_remove_id(world, e, recycled);
    test_assert(!ecs_has_id(world, e, recycled));

    ecs_fini(world);
}

void Sparse_remove_before_recycle_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t T = ecs_new(world);
    ecs_add_id(world, T, EcsSparse);
    if (!fragment) ecs_add_id(world, T, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, T);
    test_assert(ecs_has_id(world, e, T));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_id(world, e, T);
    test_assert(!ecs_has_id(world, e, T));

    ecs_delete(world, T);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != T);
    test_assert((uint32_t)recycled == T);
    if (!fragment) ecs_add_id(world, recycled, EcsDontFragment);

    ecs_add_id(world, e, recycled);
    test_assert(ecs_has_id(world, e, recycled));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_id(world, e, recycled);
    test_assert(!ecs_has_id(world, e, recycled));

    ecs_fini(world);
}

void Sparse_remove_pair_before_recycle_non_sparse_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_pair(world, e, R, tgt);
    test_assert(!ecs_has_pair(world, e, R, tgt));

    ecs_delete(world, R);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != R);
    test_assert((uint32_t)recycled == R);

    ecs_add_pair(world, e, recycled, tgt);
    test_assert(ecs_has_pair(world, e, recycled, tgt));
    test_int(ecs_get_type(world, e)->count, 1);
    ecs_remove_pair(world, e, recycled, tgt);
    test_assert(!ecs_has_pair(world, e, recycled, tgt));

    ecs_fini(world);
}

void Sparse_remove_pair_before_recycle_sparse_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_pair(world, e, R, tgt);
    test_assert(!ecs_has_pair(world, e, R, tgt));

    ecs_delete(world, R);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != R);
    test_assert((uint32_t)recycled == R);
    if (!fragment) ecs_add_id(world, recycled, EcsDontFragment);

    ecs_add_pair(world, e, recycled, tgt);
    test_assert(ecs_has_pair(world, e, recycled, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_pair(world, e, recycled, tgt);
    test_assert(!ecs_has_pair(world, e, recycled, tgt));

    ecs_fini(world);
}

void Sparse_remove_pair_before_recycle_sparse_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_entity_t tgt = ecs_new(world);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_pair(world, e, R, tgt);
    test_assert(!ecs_has_pair(world, e, R, tgt));

    ecs_delete(world, tgt);

    ecs_entity_t recycled = ecs_new(world);
    test_assert(recycled != tgt);
    test_assert((uint32_t)recycled == tgt);

    ecs_add_pair(world, e, R, recycled);
    test_assert(ecs_has_pair(world, e, R, recycled));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);
    ecs_remove_pair(world, e, R, recycled);
    test_assert(!ecs_has_pair(world, e, R, recycled));

    ecs_fini(world);
}

void Sparse_recycle_after_delete_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t X = ecs_new(world);
    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, X);

    ecs_entity_t T = ecs_new(world);
    ecs_add_id(world, T, EcsSparse);
    if (!fragment) ecs_add_id(world, T, EcsDontFragment);

    ecs_add_id(world, e, T);
    test_assert(ecs_has_id(world, e, T));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 1);

    ecs_delete(world, X);

    test_assert(ecs_has_id(world, e, T));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_delete(world, T);

    test_assert(!ecs_has_id(world, e, T));

    ecs_fini(world);
}

void Sparse_recycle_pair_after_delete_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t X = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, X);

    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsSparse);
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_add_pair(world, e, R, tgt);
    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 1);

    ecs_delete(world, X);

    test_assert(ecs_has_pair(world, e, R, tgt));
    if (!fragment) test_int(ecs_get_type(world, e)->count, 0);

    ecs_delete(world, R);

    test_assert(!ecs_has_pair(world, e, R, tgt));

    ecs_fini(world);
}

void Sparse_add_sparse_pair_to_recycled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, e);
    test_assert(ecs_has_pair(world, e, Rel, e));
    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));

    e = ecs_new(world);
    test_assert(!ecs_has_pair(world, e, Rel, e));
    ecs_add_pair(world, e, Rel, e);
    test_assert(ecs_has_pair(world, e, Rel, e));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_child_delete_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));

    ecs_delete(world, child);
    test_assert(!ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_child_delete_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));

    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_recycled_child_delete_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child_old = ecs_new(world);
    ecs_delete(world, child_old);

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    test_assert(child != child_old);
    test_assert((uint32_t)child == child_old);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_get_target(world, e, Rel, 0) == child);

    ecs_delete(world, child);
    
    test_assert(!ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_recycled_child_delete_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child_old = ecs_new(world);
    ecs_delete(world, child_old);

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    test_assert(child != child_old);
    test_assert((uint32_t)child == child_old);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_get_target(world, e, Rel, 0) == child);

    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_child_delete_child_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));

    ecs_delete(world, child);
    test_assert(!ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_child_delete_parent_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));

    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_recycled_child_delete_child_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child_old = ecs_new(world);
    ecs_delete(world, child_old);

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    test_assert(child != child_old);
    test_assert((uint32_t)child == child_old);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_get_target(world, e, Rel, 0) == child);

    ecs_delete(world, child);
    
    test_assert(!ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_entity_w_sparse_pair_to_recycled_child_delete_parent_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t child_old = ecs_new(world);
    ecs_delete(world, child_old);

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);
    test_assert(child != child_old);
    test_assert((uint32_t)child == child_old);
    ecs_add_pair(world, e, Rel, child);
    test_assert(ecs_has_pair(world, e, Rel, child));
    test_assert(ecs_get_target(world, e, Rel, 0) == child);

    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));
    test_assert(!ecs_is_alive(world, child));

    ecs_fini(world);
}

void Sparse_fini_w_sparse_tgt_in_module(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t module = ecs_new_w_id(world, EcsModule);
    ecs_entity_t tag = ecs_new_w_pair(world, EcsChildOf, module);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, Rel, tag);
    ecs_add_pair(world, child, EcsChildOf, parent);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, tag) }}
        });

        test_assert(q != NULL);
        ecs_iter_t it = ecs_query_iter(world, q);
        test_int(1, ecs_iter_count(&it));
        ecs_query_fini(q);
    }

    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, tag) }}
        });

        test_assert(q != NULL);
        ecs_iter_t it = ecs_query_iter(world, q);
        test_int(0, ecs_iter_count(&it));
        ecs_query_fini(q);
    }

    ecs_fini(world);

    test_assert(true); // no crash
}

void Sparse_add_not_alive_target(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);
    ecs_delete(world, tgt);

    test_expect_abort();
    ecs_add_pair(world, e, Rel, tgt);
}

void Sparse_deferred_delete_w_symmetric(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsSymmetric);

    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {}));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {}));
    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, p1, Rel, e);
    ecs_add_pair(world, p2, Rel, e);
    
    test_assert(ecs_has_pair(world, e, Rel, p1));
    test_assert(ecs_has_pair(world, e, Rel, p2));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_delete(stage_1, p1);
    ecs_delete(stage_1, p2);
    ecs_merge(stage_1);

    ecs_fini(world);
}

void Sparse_query_after_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world); 

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, EcsWildcard) }}
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    ecs_add_pair(world, p1, Rel, e);
    ecs_add_pair(world, p2, Rel, e);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, EcsWildcard) }}
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(p1, it.entities[0]);
        test_uint(p2, it.entities[1]);
        test_uint(ecs_pair(Rel, e), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_delete(world, p1);
    ecs_delete(world, p2);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, EcsWildcard) }}
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Sparse_query_after_delete_symmetric(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsSymmetric);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world); 

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, EcsWildcard) }}
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_add_pair(world, p1, Rel, e);
    ecs_add_pair(world, p2, Rel, e);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, EcsWildcard) }}
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        if (!fragment) {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e, it.entities[0]);
            test_uint(ecs_pair(Rel, p2), ecs_field_id(&it, 0));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e, it.entities[0]);
            test_uint(ecs_pair(Rel, p1), ecs_field_id(&it, 0));

            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(p1, it.entities[0]);
            test_uint(p2, it.entities[1]);
            test_uint(ecs_pair(Rel, e), ecs_field_id(&it, 0));
        } else {
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(p1, it.entities[0]);
            test_uint(p2, it.entities[1]);
            test_uint(ecs_pair(Rel, e), ecs_field_id(&it, 0));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e, it.entities[0]);
            test_uint(ecs_pair(Rel, p1), ecs_field_id(&it, 0));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e, it.entities[0]);
            test_uint(ecs_pair(Rel, p2), ecs_field_id(&it, 0));
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_delete(world, p1);
    ecs_delete(world, p2);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_pair(Rel, EcsWildcard) }}
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Sparse_instantiate_prefab_w_component_w_with_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Position), EcsWith, ecs_id(Velocity));

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});
    ecs_set(world, base, Velocity, {1, 2});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, base);

    {
        const Position *p = ecs_get(world, i, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Velocity *v = ecs_get(world, i, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Sparse_children_for_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, Rel, parent_a);
    ecs_entity_t child_2 = ecs_new_w_pair(world, Rel, parent_a);
    ecs_entity_t child_3 = ecs_new_w_pair(world, Rel, parent_a);

    ecs_entity_t parent_b = ecs_new(world);
    /* ecs_entity_t child_4 = */ ecs_new_w_pair(world, Rel, parent_b);

    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Bar);

    ecs_iter_t it = ecs_children_w_rel(world, Rel, parent_a);
    test_bool(true, ecs_children_next(&it));
    test_int(3, it.count);
    test_uint(child_1, it.entities[0]);
    test_uint(child_2, it.entities[1]);
    test_uint(child_3, it.entities[2]);

    test_bool(false, ecs_children_next(&it));

    ecs_fini(world);
}

void Sparse_children_for_sparse_no_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    /* ecs_entity_t child_4 = */ ecs_new_w_pair(world, Rel, parent_b);

    ecs_iter_t it = ecs_children_w_rel(world, Rel, parent_a);
    test_bool(false, ecs_children_next(&it));

    ecs_fini(world);
}

void Sparse_children_for_sparse_after_delete_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, Rel, parent_a);
    ecs_entity_t child_2 = ecs_new_w_pair(world, Rel, parent_a);
    ecs_entity_t child_3 = ecs_new_w_pair(world, Rel, parent_a);

    ecs_entity_t parent_b = ecs_new(world);
    /* ecs_entity_t child_4 = */ ecs_new_w_pair(world, Rel, parent_b);

    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Bar);

    ecs_delete(world, child_1);
    ecs_delete(world, child_2);
    ecs_delete(world, child_3);

    ecs_iter_t it = ecs_children_w_rel(world, Rel, parent_a);
    test_bool(false, ecs_children_next(&it));

    ecs_fini(world);
}

static ecs_id_t dummy_component_id = 0;
static int dummy_dtor_invoked = 0;
static int dummy_hook_invoked = 0;
static int dummy_observer_invoked = 0;
static int check_observer_invoked = 0;

static void DummyDtor(void *ptr, ecs_size_t count, const ecs_type_info_t *ti) {
    test_assert(!dummy_dtor_invoked);
    dummy_dtor_invoked ++;
    test_assert(dummy_observer_invoked);
    test_assert(dummy_hook_invoked);
}

static void DummyHook(ecs_iter_t *it) {
    test_assert(!dummy_hook_invoked);
    dummy_hook_invoked ++;
    test_assert(dummy_observer_invoked);
    test_assert(!dummy_dtor_invoked);

    test_int(it->count, 1);

    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);

    test_assert(ecs_has_id(it->stage, it->entities[0], dummy_component_id));
}

static void DummyObserver(ecs_iter_t *it) {
    test_assert(!dummy_observer_invoked);
    dummy_observer_invoked ++;
    test_assert(!dummy_hook_invoked);
    test_assert(!dummy_dtor_invoked);

    test_int(it->count, 1);

    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);

    ecs_world_t *world = it->stage;
    ecs_entity_t e = it->entities[0];

    test_assert(ecs_has_id(world, e, dummy_component_id));

    if (ecs_id_is_pair(dummy_component_id)) {
        ecs_entity_t rel = ecs_pair_first(world, dummy_component_id);
        ecs_entity_t tgt = ecs_pair_second(world, dummy_component_id);
        test_assert(ecs_get_target(world, e, rel, 0) == tgt);
    }
}

static void CheckObserver(ecs_iter_t *it) {
    check_observer_invoked ++;
    test_assert(ecs_has_id(it->stage, it->entities[0], dummy_component_id));
}

static void CheckTargetObserver(ecs_iter_t *it) {
    check_observer_invoked ++;
    test_assert(ecs_has_id(it->stage, it->entities[0], dummy_component_id));

    ecs_entity_t rel = ecs_pair_first(it->stage, dummy_component_id);
    ecs_entity_t tgt = ecs_pair_second(it->stage, dummy_component_id);
    test_assert(tgt != 0);

    test_assert(ecs_get_target(it->stage, it->entities[0], rel, 0) == tgt);
}

void Sparse_on_remove_before_hook_before_dtor(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .dtor = DummyDtor,
        .on_remove = DummyHook
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    dummy_component_id = ecs_id(Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(dummy_observer_invoked, 0);
    test_int(dummy_hook_invoked, 0);
    test_int(dummy_dtor_invoked, 0);

    ecs_delete(world, e);
    test_int(dummy_observer_invoked, 1);
    test_int(dummy_hook_invoked, 1);
    test_int(dummy_dtor_invoked, 1);

    ecs_fini(world);
}

void Sparse_on_remove_before_hook_before_dtor_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_set_hooks(world, Position, {
        .dtor = DummyDtor,
        .on_remove = DummyHook
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair_t(Position, Tgt) }},
        .events = { EcsOnRemove },
        .callback = DummyObserver
    });

    dummy_component_id = ecs_pair_t(Position, Tgt);

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, Tgt, {10, 20});
    test_int(dummy_observer_invoked, 0);
    test_int(dummy_hook_invoked, 0);
    test_int(dummy_dtor_invoked, 0);

    ecs_delete(world, e);
    test_int(dummy_observer_invoked, 1);
    test_int(dummy_hook_invoked, 1);
    test_int(dummy_dtor_invoked, 1);

    ecs_fini(world);
}

void Sparse_check_sparse_in_regular_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = CheckObserver
    });

    dummy_component_id = ecs_id(Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, e, Velocity, {10, 20});
    test_int(check_observer_invoked, 0);

    ecs_delete(world, e);
    test_int(check_observer_invoked, 1);

    ecs_fini(world);
}

void Sparse_check_sparse_target_in_regular_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = CheckTargetObserver
    });

    dummy_component_id = ecs_pair(Rel, Tgt);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);
    ecs_set(world, e, Velocity, {10, 20});
    test_int(check_observer_invoked, 0);

    ecs_delete(world, e);
    test_int(check_observer_invoked, 1);

    ecs_fini(world);
}

void Sparse_check_sparse_exclusive_target_in_regular_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = CheckTargetObserver
    });

    dummy_component_id = ecs_pair(Rel, Tgt);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);
    ecs_set(world, e, Velocity, {10, 20});
    test_int(check_observer_invoked, 0);

    ecs_delete(world, e);
    test_int(check_observer_invoked, 1);

    ecs_fini(world);
}

void Sparse_check_regular_in_sparse_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = CheckObserver
    });

    dummy_component_id = ecs_id(Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, e, Velocity, {10, 20});
    test_int(check_observer_invoked, 0);

    ecs_delete(world, e);
    test_int(check_observer_invoked, 1);

    ecs_fini(world);
}

void Sparse_check_regular_target_in_sparse_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = CheckTargetObserver
    });

    dummy_component_id = ecs_pair(Rel, Tgt);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);
    ecs_set(world, e, Velocity, {10, 20});
    test_int(check_observer_invoked, 0);

    ecs_delete(world, e);
    test_int(check_observer_invoked, 1);

    ecs_fini(world);
}

void Sparse_check_regular_exclusive_target_in_sparse_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);
    ecs_add_id(world, ecs_id(Velocity), EcsExclusive);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = CheckTargetObserver
    });

    dummy_component_id = ecs_pair(Rel, Tgt);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);
    ecs_set(world, e, Velocity, {10, 20});
    test_int(check_observer_invoked, 0);

    ecs_delete(world, e);
    test_int(check_observer_invoked, 1);

    ecs_fini(world);
}

void Sparse_child_of_component_w_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add(world, Rel, EcsComponent);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add(world, Tgt, EcsComponent);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, Tgt);

    ecs_add_pair(world, e, EcsChildOf, ecs_id(Position));
    
    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Sparse_child_of_component_w_sparse_exclusive(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add(world, Rel, EcsComponent);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add(world, Tgt, EcsComponent);

    ecs_add_id(world, Rel, EcsSparse);
    ecs_add_id(world, Rel, EcsExclusive);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, Tgt);

    ecs_add_pair(world, e, EcsChildOf, ecs_id(Position));

    test_assert(ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

static void OnRemoveCreateEntity(ecs_iter_t *it)
{
    ecs_entity_t recycled = ecs_new(it->stage);
    (void)recycled;
}

void Sparse_create_entity_in_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t R = ecs_entity(world, { .name = "R" });
    if (!fragment) ecs_add_id(world, R, EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_pair(R, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = OnRemoveCreateEntity
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t target = ecs_new(world);
    ecs_add_pair(world, target, EcsChildOf, parent);

    ecs_entity_t subject = ecs_new(world);
    ecs_add_pair(world, subject, EcsChildOf, parent);
    ecs_add_pair(world, subject, R, target);

    ecs_delete(world, parent);

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, subject));
    test_assert(!ecs_is_alive(world, target));

    ecs_fini(world);
}

static int OnAddTagA_invoked = 0;
static int OnAddTagB_invoked = 0;
static int OnRemoveTagA_invoked = 0;
static int OnRemoveTagB_invoked = 0;
static int DataOnSet_invoked = 0;
static int DataOnAdd_invoked = 0;
static int RegularOnAdd_invoked = 0;
static int DataOnSet_value = -1;

static void OnAddTagA(ecs_iter_t *it) {
    OnAddTagA_invoked += it->count;
}

static void OnAddTagB(ecs_iter_t *it) {
    OnAddTagB_invoked += it->count;
}

static void OnRemoveTagA(ecs_iter_t *it) {
    OnRemoveTagA_invoked += it->count;
}

static void OnRemoveTagB(ecs_iter_t *it) {
    OnRemoveTagB_invoked += it->count;
}

static void DataOnAdd(ecs_iter_t* it)
{
    DataOnAdd_invoked++;
}

static void DataOnSet(ecs_iter_t* it)
{
    DataOnSet_invoked++;
    Velocity* d = ecs_field_at(it, Velocity, 0, 0);
    if (d) {
        DataOnSet_value = d->x;
    }
}

static void RegularOnAdd(ecs_iter_t* it)
{
    RegularOnAdd_invoked++;
}

void Sparse_defer_add_two_sparse_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t DontFragA = ecs_entity(world, { .name = "DontFragA" });
    if (!fragment) ecs_add_id(world, DontFragA, EcsDontFragment);

    ecs_entity_t DontFragB = ecs_entity(world, { .name = "DontFragB" });
    if (!fragment) ecs_add_id(world, DontFragB, EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ .id = DontFragA }},
        .events = { EcsOnAdd },
        .callback = OnAddTagA
    });

    ecs_observer(world, {
        .query.terms = {{ .id = DontFragB }},
        .events = { EcsOnAdd },
        .callback = OnAddTagB
    });

    OnAddTagA_invoked = 0;
    OnAddTagB_invoked = 0;

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_id(stage_1, e, DontFragA);
    ecs_add_id(stage_1, e, DontFragB);
    ecs_merge(stage_1);

    test_int(OnAddTagA_invoked, 1);
    test_int(OnAddTagB_invoked, 1);

    ecs_fini(world);
}

void Sparse_defer_remove_two_sparse_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t DontFragA = ecs_entity(world, { .name = "DontFragA" });
    if (!fragment) ecs_add_id(world, DontFragA, EcsDontFragment);

    ecs_entity_t DontFragB = ecs_entity(world, { .name = "DontFragB" });
    if (!fragment) ecs_add_id(world, DontFragB, EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ .id = DontFragA }},
        .events = { EcsOnRemove },
        .callback = OnRemoveTagA
    });

    ecs_observer(world, {
        .query.terms = {{ .id = DontFragB }},
        .events = { EcsOnRemove },
        .callback = OnRemoveTagB
    });

    OnRemoveTagA_invoked = 0;
    OnRemoveTagB_invoked = 0;

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, DontFragA);
    ecs_add_id(world, e, DontFragB);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove_id(stage_1, e, DontFragA);
    ecs_remove_id(stage_1, e, DontFragB);
    ecs_merge(stage_1);

    test_int(OnRemoveTagA_invoked, 1);
    test_int(OnRemoveTagB_invoked, 1);

    ecs_fini(world);
}

void Sparse_defer_set_batch_two_sparse_w_observer(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{.id = ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = RegularOnAdd
    });

    ecs_observer(world, {
        .query.terms = {{.id = ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = DataOnAdd
    });

    ecs_observer(world, {
        .query.terms = {{.id = ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = DataOnSet
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_set(stage_1, e, Position, {42});
        ecs_set(stage_1, e, Velocity, {99});
    ecs_merge(stage_1);

    test_int(RegularOnAdd_invoked, 1);
    test_int(DataOnAdd_invoked, 1);
    test_int(DataOnSet_invoked, 1);
    test_int(DataOnSet_value, 99);
    test_assert(ecs_has(world, e, Velocity));
    test_assert(ecs_get(world, e, Velocity)->x == 99);

    ecs_fini(world);
}

void Sparse_defer_set_w_sparse_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = DataOnAdd
    });

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = DataOnSet
    });

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_set(stage_1, e, Velocity, {77});
    ecs_merge(stage_1);

    test_int(DataOnAdd_invoked, 1);
    test_int(DataOnSet_invoked, 1);
    test_int(DataOnSet_value, 77);
    test_assert(ecs_has(world, e, Velocity));
    test_assert(ecs_get(world, e, Velocity)->x == 77);

    ecs_fini(world);
}

void Sparse_defer_ensure_modified_w_sparse_w_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = DataOnSet
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, { 42 });

    test_int(DataOnSet_invoked, 1);

    DataOnSet_invoked = 0;

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    Position *ptr = ecs_ensure(stage_1, e, Position);
    ptr->x = 77;
    ecs_modified(stage_1, e, Position);
    ecs_merge(stage_1);

    test_int(DataOnSet_invoked, 1);
    test_int(DataOnSet_value, 77);

    ecs_fini(world);
}

void Sparse_defer_remove_override(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab, Velocity, {1, 2});
    ecs_emplace(world, prefab, Position, NULL);

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(ecs_has(world, e, Velocity));
    ecs_set(world, e, Velocity, {2, 4});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        const Velocity *v = ecs_get(stage_1, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2); test_int(v->y, 4);
    }
    ecs_remove(stage_1, e, Velocity);
    {
        const Velocity *v = ecs_get(stage_1, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2); test_int(v->y, 4);
    }
    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

static void OnRemoveStoreVelocity(ecs_iter_t *it) {
    Velocity *result = it->ctx;
    test_int(it->count, 1);
    *result = *ecs_field_at(it, Velocity, 0, 0);
}

void Sparse_defer_remove_override_on_remove_value(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    Velocity removed = {0, 0};
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = OnRemoveStoreVelocity,
        .ctx = &removed
    });

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab, Velocity, {1, 2});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_set(world, e, Velocity, {2, 4});

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    test_int(removed.x, 0);
    ecs_merge(stage);

    test_int(removed.x, 2);
    test_int(removed.y, 4);

    ecs_fini(world);
}

void Sparse_defer_remove_set(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t e = ecs_insert(world, ecs_value(Velocity, {1, 2}));

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, Velocity);
    ecs_set(stage, e, Velocity, {3, 4});
    ecs_merge(stage);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);

    ecs_fini(world);
}

void Sparse_defer_remove_add_override(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Velocity), EcsDontFragment);

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, prefab, Velocity, {1, 2});
    ecs_emplace(world, prefab, Position, NULL);

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(ecs_has(world, e, Velocity));
    ecs_set(world, e, Velocity, {2, 4});

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    {
        const Velocity *v = ecs_get(stage_1, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2); test_int(v->y, 4);
    }
    ecs_remove(stage_1, e, Velocity);
    ecs_add(stage_1, e, Velocity);
    {
        const Velocity *v = ecs_get(stage_1, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 2); test_int(v->y, 4);
    }
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, Velocity));

    {
        const Velocity *v = ecs_get(world, e, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    ecs_fini(world);
}

void Sparse_fini_w_dont_fragment_pair_prefab_exclusive_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_add_id(world, rel, EcsExclusive);

    ecs_entity_t df = ecs_new(world);
    ecs_add_id(world, df, EcsDontFragment);

    ecs_entity_t tag = ecs_new(world);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t pair_tgt = ecs_new(world);
    ecs_entity_t base = ecs_new(world);
    ecs_entity_t prefab = ecs_new(world);

    ecs_add_pair(world, prefab, rel, tgt);
    ecs_add_pair(world, pair_tgt, df, tgt);
    ecs_add_id(world, prefab, EcsPrefab);
    ecs_add_id(world, tgt, tag);
    ecs_delete_with(world, tag);
    ecs_add_pair(world, base, EcsIsA, pair_tgt);

    test_assert(true);

    ecs_fini(world);
}

void Sparse_remove_childof_pair_w_dont_fragment_component(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t df = ecs_new(world);
    ecs_add_id(world, df, EcsDontFragment);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_entity_t c = ecs_new(world);

    ecs_add_pair(world, a, df, b);
    ecs_remove_pair(world, c, EcsChildOf, b);

    test_assert(true);

    ecs_fini(world);
}


void Sparse_remove_zeroes_storage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));

    ecs_add(world, e, Position);
    p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 0);

    ecs_fini(world);
}

static void TagOnAdd(ecs_iter_t *it) {
    probe_iter(it);
}

void Sparse_instantiate_prefab_w_tag_on_add_observer(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    if (!fragment) ecs_add_id(world, tag, EcsDontFragment);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms[0].id = tag,
        .events = { EcsOnAdd },
        .callback = TagOnAdd,
        .ctx = &ctx
    });

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_add_id(world, prefab, tag);

    test_int(ctx.invoked, 0);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(ecs_has_id(world, inst, tag));

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], inst);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.event_id, tag);

    ecs_fini(world);
}

void Sparse_fini_w_dont_fragment_component_on_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t prefab = ecs_entity(world, { .name = "prefab" });
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t child = ecs_entity(world, {
        .name = "child",
        .parent = prefab
    });

    ecs_set(world, child, Position, {10, 20});

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(inst != 0);

    ecs_entity_t inst_child = ecs_lookup_child(world, inst, "child");
    test_assert(inst_child != 0);
    test_assert(ecs_has(world, inst_child, Position));

    ecs_fini(world);

    test_assert(true);
}

void Sparse_fini_w_dont_fragment_inherit_component_on_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t prefab = ecs_entity(world, { .name = "prefab" });
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t child = ecs_entity(world, {
        .name = "child",
        .parent = prefab
    });

    ecs_set(world, child, Position, {10, 20});

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(inst != 0);

    ecs_entity_t inst_child = ecs_lookup_child(world, inst, "child");
    test_assert(inst_child != 0);
    test_assert(ecs_has(world, inst_child, Position));

    ecs_fini(world);

    test_assert(true);
}

void Sparse_delete_instance_w_dont_fragment_component_on_prefab_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t prefab = ecs_entity(world, { .name = "prefab" });
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t child = ecs_entity(world, {
        .name = "child",
        .parent = prefab
    });

    ecs_set(world, child, Position, {10, 20});

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(inst != 0);

    ecs_delete(world, inst);

    ecs_fini(world);

    test_assert(true);
}

void Sparse_fini_w_dont_fragment_component_on_prefab_child_w_up_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t prefab = ecs_entity(world, { .name = "prefab" });
    ecs_add_id(world, prefab, EcsPrefab);

    ecs_entity_t child = ecs_entity(world, {
        .name = "child",
        .parent = prefab
    });

    ecs_set(world, child, Position, {10, 20});

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(inst != 0);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }}
    });

    test_assert(q != NULL);

    ecs_entity_t inst_child = ecs_lookup_child(world, inst, "child");
    test_assert(inst_child != 0);
    test_assert(ecs_owns(world, inst_child, Position));
    test_assert(!ecs_has_pair(world, inst_child, EcsIsA, EcsWildcard));

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        count += it.count;
    }

    test_int(count, 0);

    ecs_query_fini(q);

    ecs_fini(world);

    test_assert(true);
}

void Sparse_fini_w_dont_fragment_component_w_isa_in_module(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t m = ecs_new_w_id(world, EcsModule);

    ecs_entity_t base = ecs_new_w_pair(world, EcsChildOf, m);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, m);
    ecs_add_pair(world, e, EcsIsA, base);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);

    test_assert(true);
}

void Sparse_fini_w_dont_fragment_inherit_component_w_isa_in_module(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t m = ecs_new_w_id(world, EcsModule);

    ecs_entity_t base = ecs_new_w_pair(world, EcsChildOf, m);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, m);
    ecs_add_pair(world, e, EcsIsA, base);

    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);

    test_assert(true);
}

void Sparse_fini_w_dont_fragment_component_w_isa_prefab_in_module(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t m = ecs_new_w_id(world, EcsModule);

    ecs_entity_t prefab = ecs_new_w_pair(world, EcsChildOf, m);
    ecs_add_id(world, prefab, EcsPrefab);
    ecs_set(world, prefab, Position, {10, 20});

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_add_pair(world, inst, EcsChildOf, m);

    test_assert(ecs_has(world, inst, Position));

    ecs_fini(world);

    test_assert(true);
}

void Sparse_add_dont_fragment_tag_w_with_deferred(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add_pair(stage, tag_b, EcsWith, tag_a);

    test_expect_abort();
    ecs_merge(stage);
}

void Sparse_add_dont_fragment_tag_w_with_dont_fragment(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_add_id(world, tag_a, EcsDontFragment);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_pair(world, tag_b, EcsWith, tag_a);

    ecs_entity_t e = ecs_new_w_id(world, tag_b);
    test_assert(ecs_has_id(world, e, tag_b));
    test_assert(ecs_has_id(world, e, tag_a));

    ecs_fini(world);
}

void Sparse_remove_before_add_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);
    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));

    ecs_set(world, e, Position, {1, 2});
    test_assert(ecs_has(world, e, Position));

    ecs_remove(world, e, Position);
    test_assert(!ecs_has(world, e, Position));
    test_assert(NULL == ecs_get(world, e, Position));

    ecs_fini(world);
}

void Sparse_remove_before_add_remove_other_entity(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e1 = ecs_new(world);
    ecs_remove(world, e1, Position);
    test_assert(!ecs_has(world, e1, Position));

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {3, 4});
    test_assert(ecs_has(world, e2, Position));

    ecs_remove(world, e2, Position);
    test_assert(!ecs_has(world, e2, Position));
    test_assert(NULL == ecs_get(world, e2, Position));

    ecs_fini(world);
}

void Sparse_dont_fragment_tag_w_with_dont_fragment_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_add_id(world, tag_a, EcsDontFragment);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);
    ecs_add_pair(world, tag_b, EcsWith, tag_a);

    ecs_entity_t e = ecs_new(world);
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_add_id(world, e, tag_b);
    test_assert(ecs_has_id(world, e, tag_b));
    test_assert(ecs_has_id(world, e, tag_a));
    test_assert(ecs_get_table(world, e) == table);

    ecs_remove_id(world, e, tag_b);
    test_assert(!ecs_has_id(world, e, tag_b));
    test_assert(ecs_has_id(world, e, tag_a));

    ecs_remove_id(world, e, tag_a);
    test_assert(!ecs_has_id(world, e, tag_b));
    test_assert(!ecs_has_id(world, e, tag_a));

    ecs_add_id(world, e, tag_b);
    test_assert(ecs_has_id(world, e, tag_b));
    test_assert(ecs_has_id(world, e, tag_a));

    ecs_fini(world);
}

void Sparse_dont_fragment_tag_w_with_dont_fragment_tag_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_add_id(world, tag_a, EcsDontFragment);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);
    ecs_add_pair(world, tag_b, EcsWith, tag_a);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add_id(stage, e, tag_b);
    ecs_merge(stage);

    test_assert(ecs_has_id(world, e, tag_b));
    test_assert(ecs_has_id(world, e, tag_a));

    ecs_fini(world);
}

void Sparse_dont_fragment_tag_w_with_dont_fragment_tag_chain(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_add_id(world, tag_a, EcsDontFragment);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);
    ecs_add_pair(world, tag_b, EcsWith, tag_a);
    ecs_entity_t tag_c = ecs_new(world);
    ecs_add_id(world, tag_c, EcsDontFragment);
    ecs_add_pair(world, tag_c, EcsWith, tag_b);

    ecs_entity_t e = ecs_new_w_id(world, tag_c);
    test_assert(ecs_has_id(world, e, tag_c));
    test_assert(ecs_has_id(world, e, tag_b));
    test_assert(ecs_has_id(world, e, tag_a));

    ecs_fini(world);
}

void Sparse_dont_fragment_tag_w_with_added_after_use(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_add_id(world, tag_a, EcsDontFragment);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);
    ecs_entity_t tag_c = ecs_new(world);
    ecs_add_id(world, tag_c, EcsDontFragment);
    ecs_add_pair(world, tag_c, EcsWith, tag_a);

    ecs_entity_t e1 = ecs_new_w_id(world, tag_c);
    test_assert(ecs_has_id(world, e1, tag_c));
    test_assert(ecs_has_id(world, e1, tag_a));
    test_assert(!ecs_has_id(world, e1, tag_b));

    ecs_add_pair(world, tag_c, EcsWith, tag_b);

    ecs_entity_t e2 = ecs_new_w_id(world, tag_c);
    test_assert(ecs_has_id(world, e2, tag_c));
    test_assert(ecs_has_id(world, e2, tag_a));
    test_assert(ecs_has_id(world, e2, tag_b));

    ecs_fini(world);
}

void Sparse_dont_fragment_pair_w_with_dont_fragment_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel_a = ecs_new(world);
    ecs_add_id(world, rel_a, EcsDontFragment);
    ecs_entity_t rel_b = ecs_new(world);
    ecs_add_id(world, rel_b, EcsDontFragment);
    ecs_add_pair(world, rel_b, EcsWith, rel_a);

    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_add_pair(world, e, rel_b, tgt);
    test_assert(ecs_has_pair(world, e, rel_b, tgt));
    test_assert(ecs_has_pair(world, e, rel_a, tgt));
    test_assert(ecs_get_table(world, e) == table);

    ecs_fini(world);
}

void Sparse_dont_fragment_tag_w_with_fragmenting_tag(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);

    test_expect_abort();
    ecs_add_pair(world, tag_b, EcsWith, tag_a);
}

void Sparse_dont_fragment_added_to_tag_w_with_fragmenting_tag(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_pair(world, tag_b, EcsWith, tag_a);

    test_expect_abort();
    ecs_add_id(world, tag_b, EcsDontFragment);
}

void Sparse_dont_fragment_tag_w_cyclic_with(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag_a = ecs_new(world);
    ecs_add_id(world, tag_a, EcsDontFragment);
    ecs_entity_t tag_b = ecs_new(world);
    ecs_add_id(world, tag_b, EcsDontFragment);
    ecs_add_pair(world, tag_a, EcsWith, tag_b);
    ecs_add_pair(world, tag_b, EcsWith, tag_a);

    ecs_entity_t e1 = ecs_new_w_id(world, tag_a);
    test_assert(ecs_has_id(world, e1, tag_a));
    test_assert(ecs_has_id(world, e1, tag_b));

    ecs_entity_t e2 = ecs_new_w_id(world, tag_b);
    test_assert(ecs_has_id(world, e2, tag_a));
    test_assert(ecs_has_id(world, e2, tag_b));

    ecs_fini(world);
}

void Sparse_dont_fragment_pair_w_cyclic_with(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel_a = ecs_new(world);
    ecs_add_id(world, rel_a, EcsDontFragment);
    ecs_entity_t rel_b = ecs_new(world);
    ecs_add_id(world, rel_b, EcsDontFragment);
    ecs_add_pair(world, rel_a, EcsWith, rel_b);
    ecs_add_pair(world, rel_b, EcsWith, rel_a);

    ecs_entity_t tgt = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_add_pair(world, e, rel_a, tgt);
    test_assert(ecs_has_pair(world, e, rel_a, tgt));
    test_assert(ecs_has_pair(world, e, rel_b, tgt));
    test_assert(ecs_get_table(world, e) == table);

    ecs_fini(world);
}

void Sparse_dont_fragment_emplace_pair_get_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tgt);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    bool is_new = false;
    Position *p = ecs_emplace_pair(world, e, Position, Tgt, &is_new);
    test_assert(p != NULL);
    test_bool(is_new, true);
    p->x = 10;
    p->y = 20;

    test_assert(ecs_has_pair(world, e, ecs_id(Position), Tgt));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), EcsWildcard));
    test_uint(Tgt, ecs_get_target(world, e, ecs_id(Position), 0));

    ecs_fini(world);
}

void Sparse_dont_fragment_emplace_exclusive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Position), EcsExclusive);

    ecs_entity_t e = ecs_new(world);

    ecs_set_pair(world, e, Position, TgtA, {10, 20});
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_uint(TgtA, ecs_get_target(world, e, ecs_id(Position), 0));

    bool is_new = false;
    Position *p = ecs_emplace_pair(world, e, Position, TgtB, &is_new);
    test_assert(p != NULL);
    test_bool(is_new, true);
    p->x = 30;
    p->y = 40;

    test_assert(!ecs_has_pair(world, e, ecs_id(Position), TgtA));
    test_assert(ecs_has_pair(world, e, ecs_id(Position), TgtB));
    test_uint(TgtB, ecs_get_target(world, e, ecs_id(Position), 0));
    test_uint(0, ecs_get_target(world, e, ecs_id(Position), 1));

    ecs_fini(world);
}

void Sparse_dont_fragment_exclusive_remove_stale_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_new(world);
    ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);
    ecs_entity_t t1 = ecs_new(world), t2 = ecs_new(world);
    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, Rel, t1);
    ecs_add_pair(world, e, Rel, t2);
    ecs_remove_pair(world, e, Rel, t1);

    test_assert(ecs_has_pair(world, e, Rel, t2));
    test_uint(t2, ecs_get_target(world, e, Rel, 0));

    ecs_fini(world);
}

void Sparse_field_at_no_data_field(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .inout = EcsInOutNone }}
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));

    test_expect_abort_code(ECS_INVALID_PARAMETER);
    ecs_field_at(&it, Position, 0, 0);
}

void Sparse_instantiate_parent_child_w_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t c = ecs_new(world);
    ecs_set(world, c, EcsParent, {p});
    ecs_set(world, c, Position, {10, 20});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    ecs_iter_t it = ecs_children(world, i);
    test_bool(true, ecs_children_next(&it));
    test_int(1, it.count);
    ecs_entity_t ic = it.entities[0];
    test_bool(false, ecs_children_next(&it));

    test_bool(false, ecs_owns(world, ic, Position));
    const Position *ptr = ecs_get(world, ic, Position);
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_fini(world);
}

void Sparse_add_remove_in_stage_w_hooks(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = ecs_ctor(Position),
        .dtor = ecs_dtor(Position)
    });

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage = ecs_stage_new(world);
    ecs_add(stage, e, Position);
    ecs_remove(stage, e, Position);
    ecs_merge(stage);
    ecs_stage_free(stage);

    test_assert(!ecs_has(world, e, Position));
    test_int(position_ctor_invoked, position_dtor_invoked);

    ecs_fini(world);

    test_int(position_ctor_invoked, position_dtor_invoked);
}

void Sparse_shrink_after_delete_high_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e2 = 100000;
    ecs_make_alive(world, e2);
    ecs_set(world, e2, Position, {30, 40});
    ecs_delete(world, e2);

    ecs_shrink(world);

    ecs_sparse_t *sparse = flecs_component_get_sparse(
        flecs_components_get(world, ecs_id(Position)));
    test_assert(sparse != NULL);
    test_assert(ecs_vec_count(&sparse->pages) <= FLECS_SPARSE_PAGE(e1) + 1);

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Sparse_set_after_shrink_w_removed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);
    if (!fragment) ecs_add_id(world, ecs_id(Position), EcsDontFragment);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(Position, {50, 60}));
    ecs_remove(world, e2, Position);

    ecs_shrink(world);

    ecs_set(world, e2, Position, {70, 80});
    ecs_entity_t e4 = ecs_insert(world, ecs_value(Position, {90, 100}));

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 70);
    test_int(p->y, 80);

    p = ecs_get(world, e3, Position);
    test_assert(p != NULL);
    test_int(p->x, 50);
    test_int(p->y, 60);

    p = ecs_get(world, e4, Position);
    test_assert(p != NULL);
    test_int(p->x, 90);
    test_int(p->y, 100);

    test_int(ecs_count(world, Position), 4);

    ecs_fini(world);
}

void Sparse_has_inherited_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);
    if (!fragment) ecs_add_id(world, Foo, EcsDontFragment);
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new_w_pair(world, EcsIsA, a);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, b);
    test_bool(false, ecs_has_id(world, b, Foo));
    test_bool(false, ecs_has_id(world, e, Foo));

    ecs_add_id(world, a, Foo);
    test_bool(true, ecs_has_id(world, b, Foo));
    test_bool(true, ecs_has_id(world, e, Foo));
    test_bool(false, ecs_owns_id(world, e, Foo));

    ecs_remove_id(world, a, Foo);
    test_bool(false, ecs_has_id(world, b, Foo));
    test_bool(false, ecs_has_id(world, e, Foo));

    ecs_fini(world);
}

void Sparse_has_inherited_tag_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, a);
    test_bool(false, ecs_has_pair(world, e, Rel, TgtA));

    ecs_add_pair(world, e, EcsIsA, b);
    test_bool(true, ecs_has_pair(world, e, Rel, TgtA));
    test_bool(true, ecs_has_pair(world, e, Rel, EcsWildcard));
    test_bool(false, ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void Sparse_has_inherited_exclusive_tag_pair_w_other_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_id(world, Rel, EcsSparse);
    if (!fragment) ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_id(world, Rel, EcsExclusive);
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    test_bool(true, ecs_has_pair(world, e, Rel, TgtA));

    ecs_add_pair(world, e, Rel, TgtB);
    test_bool(false, ecs_has_pair(world, e, Rel, TgtA));
    test_bool(true, ecs_has_pair(world, e, Rel, TgtB));
    test_bool(true, ecs_has_pair(world, e, Rel, EcsWildcard));

    ecs_fini(world);
}
