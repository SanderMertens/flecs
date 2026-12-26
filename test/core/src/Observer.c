#include <core.h>
#include "../../../src/private_api.h"

static ECS_COMPONENT_DECLARE(Position);
static ECS_COMPONENT_DECLARE(Velocity);
static ECS_COMPONENT_DECLARE(ReproMyComponent);
static ECS_COMPONENT_DECLARE(ReproMySingletonComponent);

typedef struct ReproMyComponent {
    int v;
} ReproMyComponent;

typedef struct ReproMySingletonComponent {
    int v;
} ReproMySingletonComponent;

static void Observer(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
}

static void Observer_w_not_term_check_pos(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    for (int i = 0; i < it->count; i ++) {
        test_int(p[i].x, (float)(uint32_t)it->entities[i]);
    }
}

static void Observer_is_deferred(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
    test_assert(ecs_is_stage(it->stage));
}

static void Observer_w_field(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    // data is uninitialized
}

static void Observer_w_value_1(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);

    Position *p = ecs_field(it, Position, 0);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

static void Observer_w_value_2(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    Velocity *v = ecs_field(it, Velocity, 1);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
}

static void Observer_w_1_value(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);

    Position *p = ecs_field(it, Position, 0);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

static void Observer_w_filter_term(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);
}

static void Observer_w_1_filter_term(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);

    Velocity *v = ecs_field(it, Velocity, 1);
    test_int(v->x, 1);
    test_int(v->y, 2);
}

static void Observer_w_2_filter_terms(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);
    test_assert(it->sizes != NULL);

    Mass *m = ecs_field(it, Mass, 2);
    test_int(m[0], 100);
}

static int is_size_observer_invoked = 0;
static size_t size_observer_field_1 = 0;
static size_t size_observer_field_2 = 0;

static void Observer_w_size(ecs_iter_t *it) {
    test_assert(it->field_count != 0);

    size_observer_field_1 = ecs_field_size(it, 0);
    if (it->field_count == 2) {
        size_observer_field_2 = ecs_field_size(it, 1);
    }

    is_size_observer_invoked ++;
}


static bool dummy_called = false;

static void Dummy(ecs_iter_t *it) {
    dummy_called = true;
}

typedef struct ObserverEventIdCtx {
    ecs_entity_t entry_event;
    ecs_id_t expected_id;
    ecs_id_t next_id;
    int32_t invoked;
} ObserverEventIdCtx;

static void ObserverOnEventId(ecs_iter_t *it) {
    ObserverEventIdCtx *ctx = it->ctx;
    test_int(it->count, 1);
    test_int(it->ids[0], ctx->expected_id);
    if (!ctx->invoked ++) {
        ecs_add_id(it->stage, it->entities[0], ctx->next_id);
        ecs_enqueue(it->stage, &(ecs_event_desc_t){
            .event = ctx->entry_event,
            .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ ctx->next_id } },
            .entity = it->entities[0]
        });
    }
}

void Observer_on_add_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{TagA}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_add_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, TagA); // create edge from [] -> [TagA]

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{TagA}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_add_wildcard_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{EcsWildcard}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_add_wildcard_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, TagA); // create edge from [] -> [TagA]

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{EcsWildcard}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_add_R_wildcard_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, Rel, TgtA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, Rel, TgtB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtB));

    ecs_fini(world);
}

void Observer_on_add_R_wildcard_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, Rel, TgtA);
    ecs_add_pair(world, e1, Rel, TgtB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, Rel, TgtA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e2, Rel, TgtB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtB));

    ecs_fini(world);
}

void Observer_on_add_wildcard_T_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, Tgt) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_add_wildcard_T_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, RelA, Tgt);
    ecs_add_pair(world, e1, RelB, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, Tgt) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_add_wildcard_wildcard_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, EcsWildcard) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_add_wildcard_wildcard_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, RelA, Tgt);
    ecs_add_pair(world, e1, RelB, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, EcsWildcard) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_add_any_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_add_any_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, RelA, Tgt);
    ecs_add_pair(world, e1, RelB, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_remove_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{TagA}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_remove_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_remove_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, TagA);
    ecs_remove(world, e1, TagA); // create edge from [TagA] -> []

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{TagA}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, TagA);
    test_int(ctx.invoked, 0);

    ecs_remove(world, e2, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_remove_wildcard_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{EcsWildcard}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_remove_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_remove_wildcard_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, TagA);
    ecs_remove(world, e1, TagA); // create edge from [TagA] -> []

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{EcsWildcard}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add(world, e2, TagA);
    test_int(ctx.invoked, 0);

    ecs_remove(world, e2, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_remove_R_wildcard_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, Rel, TgtA);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, Rel, TgtA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, Rel, TgtB);
    test_int(ctx.invoked, 0);
    
    ecs_remove_pair(world, e, Rel, TgtB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtB));

    ecs_fini(world);
}

void Observer_on_remove_R_wildcard_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, Rel, TgtA);
    ecs_add_pair(world, e1, Rel, TgtB);
    ecs_remove_pair(world, e1, Rel, TgtA);
    ecs_remove_pair(world, e1, Rel, TgtB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, Rel, TgtA);
    ecs_add_pair(world, e2, Rel, TgtB);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e2, Rel, TgtA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));

    ecs_os_zeromem(&ctx);

    ecs_remove_pair(world, e2, Rel, TgtB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtB));

    ecs_fini(world);
}

void Observer_on_remove_wildcard_T_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, Tgt) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 0);
    
    ecs_remove_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_remove_wildcard_T_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, RelA, Tgt);
    ecs_add_pair(world, e1, RelB, Tgt);
    ecs_remove_pair(world, e1, RelA, Tgt);
    ecs_remove_pair(world, e1, RelB, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, Tgt) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelA, Tgt);
    ecs_add_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e2, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_remove_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_remove_wildcard_wildcard_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, EcsWildcard) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 0);
    
    ecs_remove_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_remove_wildcard_wildcard_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, RelA, Tgt);
    ecs_add_pair(world, e1, RelB, Tgt);
    ecs_remove_pair(world, e1, RelA, Tgt);
    ecs_remove_pair(world, e1, RelB, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsWildcard, EcsWildcard) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelA, Tgt);
    ecs_add_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e2, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_remove_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_remove_any_before_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 0);
    
    ecs_remove_pair(world, e, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_on_remove_any_after_edge(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, RelA, Tgt);
    ecs_add_pair(world, e1, RelB, Tgt);
    ecs_remove_pair(world, e1, RelA, Tgt);
    ecs_remove_pair(world, e1, RelB, Tgt);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelA, Tgt);
    ecs_add_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e2, RelA, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelA, Tgt));

    ecs_os_zeromem(&ctx);

    ecs_remove_pair(world, e2, RelB, Tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e2);
    test_int(ctx.c[0][0], ecs_pair(RelB, Tgt));

    ecs_fini(world);
}

void Observer_2_terms_w_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_terms_w_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_remove_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_terms_w_on_set_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_id(Position)}, {ecs_id(Velocity)}},
        .events = {EcsOnSet},
        .callback = Observer_w_value_2,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_2_terms_w_on_remove_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_id(Position)}, {ecs_id(Velocity)}},
        .events = {EcsOnRemove},
        .callback = Observer_w_value_2,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_2_terms_w_on_set_value_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            {ecs_id(Position), .src.id = EcsSelf|EcsUp}, 
            {ecs_id(Velocity), .src.id = EcsSelf|EcsUp}
        },
        .events = {EcsOnSet},
        .callback = Observer_w_value_2,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_2_terms_w_on_remove_value_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            {ecs_id(Position), .src.id = EcsSelf|EcsUp}, 
            {ecs_id(Velocity), .src.id = EcsSelf|EcsUp}
        },
        .events = {EcsOnRemove},
        .callback = Observer_w_value_2,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_2_terms_w_on_add_2nd(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_terms_w_on_remove_2nd(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_remove_id(world, e, TagB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_pair_terms_w_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    ecs_id_t pair_a = ecs_pair(RelA, ObjA);
    ecs_id_t pair_b = ecs_pair(RelB, ObjB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{pair_a}, {pair_b}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, ObjA);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], pair_a);
    test_int(ctx.c[0][1], pair_b);

    ecs_fini(world);
}

void Observer_2_pair_terms_w_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    ecs_id_t pair_a = ecs_pair(RelA, ObjA);
    ecs_id_t pair_b = ecs_pair(RelB, ObjB);    

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{pair_a}, {pair_b}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, ObjA);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], pair_a);
    test_int(ctx.c[0][1], pair_b);

    ecs_fini(world);
}

void Observer_2_wildcard_pair_terms_w_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_pair(RelA, ObjA)}, {ecs_pair(RelB, EcsWildcard)}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, ObjA);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjB));

    ecs_fini(world);
}

void Observer_2_wildcard_pair_terms_w_on_add_2_matching(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_pair(RelA, ObjA)}, {ecs_pair(RelB, EcsWildcard)}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, ObjA);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e, RelB, ObjA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjA));

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjB));

    ecs_fini(world);
}

void Observer_2_wildcard_pair_terms_w_on_add_3_matching(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);
    ECS_TAG(world, ObjC);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_pair(RelA, ObjA)}, {ecs_pair(RelB, EcsWildcard)}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, ObjA);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e, RelB, ObjA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjA));

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, RelB, ObjC);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjC));

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjB));

    ecs_fini(world);
}

void Observer_2_wildcard_pair_terms_w_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_pair(RelA, ObjA)}, {ecs_pair(RelB, EcsWildcard)}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_pair(world, e, RelA, ObjA);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, RelB, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ObjA));
    test_int(ctx.c[0][1], ecs_pair(RelB, ObjB));

    ecs_fini(world);
}

void Observer_on_set_n_entities(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Self);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_id(Self)}},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e_1 = ecs_new(world);
    test_int(ctx.invoked, 0);
    ecs_set(world, e_1, Self, {e_1});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e_1);
    test_int(ctx.c[0][0], ecs_id(Self));

    ecs_os_zeromem(&ctx);

    ecs_entity_t e_2 = ecs_new(world);
    test_int(ctx.invoked, 0);
    ecs_set(world, e_2, Self, {e_2});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e_2);
    test_int(ctx.c[0][0], ecs_id(Self));

    ecs_os_zeromem(&ctx);

    ecs_entity_t e_3 = ecs_new(world);
    test_int(ctx.invoked, 0);
    ecs_set(world, e_3, Self, {e_3});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e_3);
    test_int(ctx.c[0][0], ecs_id(Self));

    ecs_fini(world);
}

void Observer_on_set_n_entities_2_comp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Obj);
    ECS_COMPONENT(world, Self);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_id(Self)}, {ecs_pair(ecs_id(Self), EcsWildcard)}},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e_1 = ecs_new(world);
    ecs_set(world, e_1, Self, {e_1});
    test_int(ctx.invoked, 0);
    ecs_set_pair(world, e_1, Self, Obj, {e_1});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);
    test_int(ctx.e[0], e_1);
    test_int(ctx.c[0][0], ecs_id(Self));
    test_int(ctx.c[0][1], ecs_pair(ecs_id(Self), Obj));

    ecs_os_zeromem(&ctx);

    ecs_entity_t e_2 = ecs_new(world);
    ecs_set(world, e_2, Self, {e_2});
    test_int(ctx.invoked, 0);
    ecs_set_pair(world, e_2, Self, Obj, {e_2});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);
    test_int(ctx.e[0], e_2);
    test_int(ctx.c[0][0], ecs_id(Self));
    test_int(ctx.c[0][1], ecs_pair(ecs_id(Self), Obj));

    ecs_fini(world);
}

void Observer_wildcard_pair_w_pred_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);
    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_pair(ecs_id(Position), EcsWildcard)}},
        .events = {EcsOnSet},
        .callback = Observer_w_value_1,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set_pair(world, e, Position, ObjA, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(ecs_id(Position), ObjA));

    /* Change existing component without triggering OnSet as the callback
     * expects value {10, 20}, then add a new component with {10, 20} */
    Position *p = ecs_ensure_pair(world, e, Position, ObjA);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    p->x = 30;
    p->y = 40;

    ecs_os_zeromem(&ctx);

    ecs_set_pair(world, e, Position, ObjB, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(ecs_id(Position), ObjB));

    ecs_fini(world);
}

void Observer_wildcard_pair_w_obj_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, RelB);
    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(EcsWildcard, ecs_id(Position)) }},
        .events = {EcsOnSet},
        .callback = Observer_w_value_1,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set_pair_second(world, e, RelA, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelA, ecs_id(Position)));

    /* Change existing component without triggering OnSet as the callback
     * expects value {10, 20}, then add a new component with {10, 20} */
    Position *p = ecs_ensure_pair_second(world, e, RelA, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    p->x = 30;
    p->y = 40;

    ecs_os_zeromem(&ctx);

    ecs_set_pair_second(world, e, RelB, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_pair(RelB, ecs_id(Position)));

    ecs_fini(world);
}

void Observer_2_terms_1_not_w_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB, .oper = EcsNot}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_clear(world, e);
    test_int(ctx.invoked, 0);
    test_assert(!ecs_has(world, e, TagB));

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_terms_1_not_w_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB, .oper = EcsNot}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_remove_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_clear(world, e);
    test_assert(!ecs_has(world, e, TagB));

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0); 

    ecs_remove_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_terms_w_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_id(Position)}, {TagB}},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_2_terms_w_un_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ecs_id(Position)}, {TagB}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_3_terms_2_or_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            {TagA, .src.id = EcsSelf|EcsUp}, 
            {TagB, .oper = EcsOr, .src.id = EcsSelf|EcsUp}, 
            {TagC, .src.id = EcsSelf|EcsUp}
        },
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_os_zeromem(&ctx);

    ecs_add_id(world, e, TagC);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagC);

    ecs_fini(world);
}

void Observer_3_terms_2_or_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB, .oper = EcsOr}, {TagC }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagC);
    test_int(ctx.invoked, 0);

    ecs_remove_id(world, e, TagC);
    test_int(ctx.invoked, 1);

    ecs_remove_id(world, e, TagB);
    test_int(ctx.invoked, 2);

    ecs_remove_id(world, e, TagA);
    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_w_from_entity_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    
    ecs_entity_t x = ecs_new(world);
    
    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB, .src.id = x}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_clear(world, e);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, x, TagB);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_2_terms_on_remove_on_clear(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_clear(world, e);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_2_terms_on_remove_on_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{TagA}, {TagB}},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_delete(world, e);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_add_after_delete_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t observer = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{.id = ecs_id(Position) }},
        .events = {EcsOnAdd},
        .callback = Dummy
    });

    ecs_entity_t e1 = ecs_new_w(world, Position);
    test_assert(e1 != 0);
    test_assert(ecs_has(world, e1, Position));
    test_int(dummy_called, 1);

    dummy_called = 0;

    ecs_delete(world, observer);
    test_int(dummy_called, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    test_assert(e2 != 0);
    test_assert(ecs_has(world, e2, Position));
    test_int(dummy_called, 0);

    ecs_fini(world);
}

void Observer_remove_after_delete_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t observer = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{.id = ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Dummy
    });

    ecs_entity_t e1 = ecs_new_w(world, Position);
    test_assert(e1 != 0);
    test_assert(ecs_has(world, e1, Position));
    test_int(dummy_called, 0);

    ecs_remove(world, e1, Position);
    test_int(dummy_called, 1);

    dummy_called = 0;

    ecs_delete(world, observer);
    test_int(dummy_called, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    test_assert(e2 != 0);
    test_assert(ecs_has(world, e2, Position));
    test_int(dummy_called, 0);

    ecs_remove(world, e2, Position);
    test_int(dummy_called, 0);

    ecs_fini(world);
}

static int ctx_value;
static void ctx_free(void *ctx) {
    test_assert(&ctx_value == ctx);
    ctx_value ++;
}

static int binding_ctx_value;
static void binding_ctx_free(void *ctx) {
    test_assert(&binding_ctx_value == ctx);
    binding_ctx_value ++;
}

static int ctx_value_2;
static void ctx_free_2(void *ctx) {
    test_assert(&ctx_value_2 == ctx);
    ctx_value_2 ++;
}

static int binding_ctx_value_2;
static void binding_ctx_free_2(void *ctx) {
    test_assert(&binding_ctx_value_2 == ctx);
    binding_ctx_value_2 ++;
}

void Observer_delete_observer_w_ctx(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms =  {{ Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_value,
        .ctx_free = ctx_free,
        .callback_ctx = &binding_ctx_value,
        .callback_ctx_free = binding_ctx_free
    });
    test_assert(o != 0);

    test_assert(ecs_observer_get(world, o)->ctx == &ctx_value);
    test_assert(ecs_observer_get(world, o)->callback_ctx == &binding_ctx_value);

    ecs_delete(world, o);

    test_int(ctx_value, 1);
    test_int(binding_ctx_value, 1);

    ecs_fini(world);
}

void Observer_update_ctx(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t system = ecs_observer(world, {
        .query.terms = {{.id = Tag}},
        .callback = Dummy,
        .events = {EcsOnAdd},
        .ctx = &ctx_value,
        .ctx_free = ctx_free,
        .callback_ctx = &binding_ctx_value,
        .callback_ctx_free = binding_ctx_free
    });
    test_assert(system != 0);

    test_assert(ecs_observer_get(world, system)->ctx == &ctx_value);
    test_assert(ecs_observer_get(world, system)->callback_ctx 
        == &binding_ctx_value);

    ecs_observer_update(world, system, &(ecs_observer_desc_t){
        .ctx = &ctx_value,
        .ctx_free = ctx_free,
        .callback_ctx = &binding_ctx_value,
        .callback_ctx_free = binding_ctx_free
    });

    test_int(ctx_value, 0);
    test_int(binding_ctx_value, 0);
    test_int(ctx_value_2, 0);
    test_int(binding_ctx_value_2, 0);

    ecs_observer_update(world, system, &(ecs_observer_desc_t){
        .ctx = &ctx_value_2,
        .ctx_free = ctx_free_2,
        .callback_ctx = &binding_ctx_value_2,
        .callback_ctx_free = binding_ctx_free_2
    });

    test_int(ctx_value, 1);
    test_int(binding_ctx_value, 1);
    test_int(ctx_value_2, 0);
    test_int(binding_ctx_value_2, 0);

    ecs_delete(world, system);

    test_int(ctx_value, 1);
    test_int(binding_ctx_value, 1);
    test_int(ctx_value_2, 1);
    test_int(binding_ctx_value_2, 1);

    ecs_fini(world);
}

void Observer_init_failure_preserves_user_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    /* User-provided entity with valuable state. */
    ecs_entity_t e = ecs_entity(world, { .name = "MyEntity" });
    ecs_add_id(world, e, Tag);

    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "MyEntity");

    /* Suppress error log from the expected failure. */
    ecs_log_set_level(-4);

    /* Try to create an observer with an invalid query expression.
     * The init must fail, but the user's entity must be preserved
     * with its name and components. */
    ecs_entity_t r = ecs_observer_init(world, &(ecs_observer_desc_t){
        .entity = e,
        .events = {EcsOnAdd},
        .query.expr = "@@@invalid syntax@@@",
        .callback = Dummy
    });
    test_assert(r == 0);

    ecs_log_set_level(-1);

    /* Entity must still exist with its original state. */
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "MyEntity");
    test_assert(ecs_has_id(world, e, Tag));

    ecs_fini(world);
}

void Observer_partial_update_preserves_ctx(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ctx_value = 0;

    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd},
        .callback = Dummy,
        .ctx = &ctx_value,
        .ctx_free = ctx_free
    });
    test_assert(o != 0);
    test_int(ctx_value, 0);

    /* Update only the callback. ctx and ctx_free should be preserved
     * unchanged - desc.ctx == NULL means "don't touch", not "set to NULL". */
    ecs_observer_update(world, o, &(ecs_observer_desc_t){
        .callback = Observer
    });

    /* ctx_free must not have been called yet. */
    test_int(ctx_value, 0);
    test_assert(ecs_observer_get(world, o)->ctx == &ctx_value);

    /* ctx_free must run exactly once on observer destruction, not twice. */
    ecs_delete(world, o);
    test_int(ctx_value, 1);

    ecs_fini(world);
}

void Observer_filter_w_strings(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{.first.name = "TagA"}, {.first.name = "TagB"}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_add_id(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

static ecs_table_t *trigger_table;

void TypeObserver(ecs_iter_t *it) {
    trigger_table = it->table;
}

void Observer_iter_type_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd},
        .callback = TypeObserver,
        .ctx = &ctx
    });
    test_assert(t != 0);

    ecs_new_w(world, Tag);

    test_assert(trigger_table != NULL);
    test_assert(trigger_table != NULL);
    const ecs_type_t *type = ecs_table_get_type(trigger_table);
    test_int(type->count, 1);
    test_int(type->array[0], Tag);
    
    ecs_fini(world);
}

void ObserverReadonly(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
    test_bool(ecs_field_is_readonly(it, 0), true);
}

void Observer_readonly_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA, .inout = EcsIn }},
        .events = {EcsOnAdd},
        .callback = ObserverReadonly,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);
    ecs_add(world, e, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, TagA);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_trigger_on_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx_1 = {0};
    Probe ctx_2 = {0};

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_1
    });

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { EcsPrefab, .oper = EcsOptional}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_new_w(world, TagA);
    test_int(ctx_1.invoked, 1);
    test_int(ctx_2.invoked, 1);
    ecs_os_zeromem(&ctx_1);
    ecs_os_zeromem(&ctx_2);

    ecs_entity_t e = ecs_new_w_id(world, EcsPrefab);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);
    ecs_add(world, e, TagA);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 1);
    ecs_os_zeromem(&ctx_2);

    e = ecs_new_w_id(world, EcsDisabled);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);
    ecs_add(world, e, TagA);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_fini(world);
}

void Observer_trigger_on_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx_1 = {0};
    Probe ctx_2 = {0};

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_1
    });

    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { EcsDisabled, .oper = EcsOptional}},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_new_w(world, TagA);
    test_int(ctx_1.invoked, 1);
    test_int(ctx_2.invoked, 1);
    ecs_os_zeromem(&ctx_1);
    ecs_os_zeromem(&ctx_2);

    ecs_entity_t e = ecs_new_w_id(world, EcsPrefab);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);
    ecs_add(world, e, TagA);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);
    ecs_os_zeromem(&ctx_2);

    e = ecs_new_w_id(world, EcsDisabled);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);
    ecs_add(world, e, TagA);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 1);

    ecs_fini(world);
}

static void UnSet(ecs_iter_t *it) {
    probe_iter(it);
}

static void UnSetA(ecs_iter_t *it) { }

static void UnSetB(ecs_iter_t *it) {
}

void Observer_unset_1_of_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Velocity);
    test_int(ctx.invoked, 0);
    
    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);
}

void Observer_unset_1_of_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);
    
    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0);    

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Velocity);
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);

    test_int(ctx.invoked, 0);
}

void Observer_unset_1_of_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity, Mass);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Mass, {1});
    test_int(ctx.invoked, 0);    
    
    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 3);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0);  
    test_int(ctx.c[0][2], ecs_id(Mass));
    test_int(ctx.s[0][2], 0);        

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Mass);
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Velocity);
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);

    test_int(ctx.invoked, 0);
}

void Observer_unset_on_delete_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);    

    ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_delete(world, e);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0); 

    ecs_fini(world);
}

void Observer_unset_on_delete_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);    

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add(world, e1, Velocity);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);
    test_int(ctx.invoked, 0);

    ecs_entity_t e3 = ecs_new_w(world, Position);
    ecs_add(world, e3, Velocity);
    test_int(ctx.invoked, 0);

    ecs_delete(world, e3);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e3);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0); 
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0);  

    ecs_fini(world);   
}

void Observer_unset_on_delete_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity, Mass);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);    

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add(world, e1, Velocity);
    ecs_add(world, e1, Mass);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);
    ecs_add(world, e2, Mass);
    test_int(ctx.invoked, 0);

    ecs_entity_t e3 = ecs_new_w(world, Position);
    ecs_add(world, e3, Velocity);
    ecs_add(world, e3, Mass);
    test_int(ctx.invoked, 0);

    ecs_delete(world, e3);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 3);
    test_null(ctx.param);

    test_int(ctx.e[0], e3);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0); 
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0); 
    test_int(ctx.c[0][2], ecs_id(Mass));
    test_int(ctx.s[0][2], 0);  
    
    ecs_fini(world);
}

void Observer_unset_on_fini_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);    

    ecs_entity_t e1 = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_entity_t e3 = ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, Velocity);
    test_int(ctx.invoked, 0);

    ecs_fini(world);

    test_int(ctx.count, 3);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e3);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e1);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);      
}

void Observer_unset_on_fini_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);    

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add(world, e1, Velocity);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);
    test_int(ctx.invoked, 0);

    ecs_entity_t e3 = ecs_new_w(world, Position);
    ecs_add(world, e3, Velocity);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, Velocity);
    test_int(ctx.invoked, 0);    

    ecs_fini(world);

    test_int(ctx.count, 3);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e3);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e1);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0); 
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0);  
}

void Observer_unset_on_fini_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity, Mass);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);    

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add(world, e1, Velocity);
    ecs_add(world, e1, Mass);
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);
    ecs_add(world, e2, Mass);
    test_int(ctx.invoked, 0);

    ecs_entity_t e3 = ecs_new_w(world, Position);
    ecs_add(world, e3, Velocity);
    ecs_add(world, e3, Mass);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, Position);
    test_int(ctx.invoked, 0);

    ecs_new_w(world, Velocity);
    test_int(ctx.invoked, 0); 

    ecs_new_w(world, Mass);
    test_int(ctx.invoked, 0);        

    ecs_fini(world);

    test_int(ctx.count, 3);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 3);
    test_null(ctx.param);

    test_int(ctx.e[0], e3);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e1);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0); 
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0); 
    test_int(ctx.c[0][2], ecs_id(Mass));
    test_int(ctx.s[0][2], 0);         
}

void Observer_overlapping_unset_systems(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ECS_OBSERVER(world, UnSetA, EcsOnRemove, Position);
    ECS_OBSERVER(world, UnSetB, EcsOnRemove, Position, Velocity);
    ECS_OBSERVER(world, UnSet, EcsOnRemove, Position, Velocity);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);  

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Velocity);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0); 
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0);   

    ecs_fini(world);
}

static void UnSet_TestComp(ecs_iter_t *it) {
    if (!ecs_get_ctx(it->stage)) {
        return;
    }

    probe_iter(it);

    test_int(it->count, 1);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Observer_unset_move_to_nonempty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_OBSERVER(world, UnSet_TestComp, EcsOnRemove, Position);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);  

    ecs_entity_t DummyA = ecs_entity(world, { .name = "DummyA" });
    ecs_add(world, DummyA, Position);
    ecs_add(world, DummyA, Velocity);
    test_int(ctx.invoked, 0);

    ecs_entity_t DummyB = ecs_entity(world, { .name = "DummyB" });
    ecs_add(world, DummyB, Position);
    ecs_add(world, DummyB, Velocity);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);
    ecs_set(world, e, Position, {10, 20});
    ecs_set(world, e, Velocity, {20, 10});
    test_int(ctx.invoked, 0);

    ecs_entity_t e2 = ecs_new_w(world, Velocity);
    ecs_set(world, e2, Velocity, {30, 40});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet_TestComp);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);

    /* Prevent system from getting called by fini */
    ecs_set_ctx(world, NULL, NULL);

    ecs_fini(world);
}

static void UnSet_WriteComp(ecs_iter_t *it) {
    if (!ecs_get_ctx(it->stage)) {
        return;
    }

    probe_iter(it);

    test_int(it->count, 1);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);

    Velocity *v = ecs_field(it, Velocity, 1);

    test_int(p->x, 10);
    test_int(p->y, 20);

    test_int(v->x, 1);
    test_int(v->y, 2);

    v->x = 2;
    v->y = 3;
}

void Observer_write_in_unset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ECS_OBSERVER(world, UnSet_WriteComp, EcsOnRemove, Position, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, e, Velocity, {1, 2});

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_remove(world, e, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, UnSet_WriteComp);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);

    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);

    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], 0);    

    /* Prevent system from getting called by fini */
    ecs_set_ctx(world, NULL, NULL);    

    const Velocity *v = ecs_get(world, e, Velocity);
    test_int(v->x, 2);
    test_int(v->y, 3);

    ecs_fini(world);
}

void Observer_filter_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ .id = ecs_id(Position), .inout = EcsInOutNone }},
        .events = {EcsOnSet},
        .callback = Observer_w_filter_term,
        .ctx = &ctx
    });

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e1 != 0);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.event_id, ecs_id(Position));
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Observer_2_terms_1_filter(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Velocity) }
        },
        .events = {EcsOnSet},
        .callback = Observer_w_1_filter_term,
        .ctx = &ctx
    });

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_insert(world, ecs_value(Velocity, {1, 2}));
    test_assert(e1 != 0);
    test_int(ctx.invoked, 0);

    ecs_set(world, e1, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.event_id, ecs_id(Position));
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_3_terms_2_filter(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Velocity), .inout = EcsInOutNone },
            { .id = ecs_id(Mass) }
        },
        .events = {EcsOnSet},
        .callback = Observer_w_2_filter_terms,
        .ctx = &ctx
    });

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_insert(world, ecs_value(Velocity, {1, 2}));
    test_assert(e1 != 0);
    test_int(ctx.invoked, 0);

    ecs_set(world, e1, Mass, {100});
    ecs_set(world, e1, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.event_id, ecs_id(Position));
    test_int(ctx.term_count, 3);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.c[0][2], ecs_id(Mass));

    ecs_fini(world);
}

void Observer_and_from(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ecs_entity_t Type = ecs_entity(world, { .name = "Type" });
    ecs_add_id(world, Type, EcsPrefab);
    ecs_add_id(world, Type, TagA);
    ecs_add_id(world, Type, TagB);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Type, .oper = EcsAndFrom }
        },
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 1);

    ecs_remove(world, e, TagA);
    test_int(ctx.invoked, 1);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_or_from(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ecs_entity_t Type = ecs_entity(world, { .name = "Type" });
    ecs_add_id(world, Type, EcsPrefab);
    ecs_add_id(world, Type, TagA);
    ecs_add_id(world, Type, TagB);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Type, .oper = EcsOrFrom }
        },
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 1);

    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 2);

    ecs_remove(world, e, TagA);
    test_int(ctx.invoked, 2);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 3);

    ecs_fini(world);
}

void Observer_and_from_empty(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Type = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Type, .oper = EcsAndFrom }
        },
        .events = {EcsOnAdd, EcsOnRemove, EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);

    ecs_fini(world);

    test_int(ctx.invoked, 0);
}

void Observer_or_from_empty(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Type = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Type, .oper = EcsOrFrom }
        },
        .events = {EcsOnAdd, EcsOnRemove, EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);

    ecs_fini(world);

    test_int(ctx.invoked, 0);
}

void Observer_and_from_empty_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ecs_entity_t Type = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Type, .oper = EcsAndFrom },
            { TagA }
        },
        .events = {EcsOnAdd, EcsOnRemove, EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, TagA);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][1], TagA);

    ecs_fini(world);
}

void Observer_or_from_empty_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ecs_entity_t Type = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Type, .oper = EcsOrFrom },
            { TagA }
        },
        .events = {EcsOnAdd, EcsOnRemove, EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, TagA);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e);
    test_int(ctx.c[0][1], TagA);

    ecs_fini(world);
}

void Observer_or_from_child_init_error(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_entity_t Type = ecs_new_w(world, TagA);
    ecs_add_pair(world, Type, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_log_set_level(-4);
    ecs_entity_t o = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { TagB },
            { Type, .oper = EcsOrFrom, .src.id = EcsUp, .trav = EcsIsA }
        },
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o == 0);

    ecs_entity_t e = ecs_new_w(world, TagB);
    test_assert(ecs_has(world, e, TagB));
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

static int invoke_count = 0;
static ecs_entity_t base_ent = 0;
static ecs_entity_t inst_ent_a = 0;
static ecs_entity_t inst_ent_b = 0;

static void TriggerTwice(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_assert(base_ent != 0);
    test_assert(inst_ent_a != 0);
    test_assert(inst_ent_b != 0);
    test_int(it->count, 1);

    if (invoke_count == 0) {
        test_assert(it->entities[0] == base_ent);
        invoke_count ++;
    } else if (invoke_count == 1) {
        test_assert(it->entities[0] == inst_ent_b);
        invoke_count ++;
    } else {
        test_int(invoke_count, 2);
        test_assert(it->entities[0] == inst_ent_a);
        invoke_count ++;
    }
}

void Observer_notify_propagated_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .callback = TriggerTwice,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    base_ent = ecs_new(world);
    inst_ent_a = ecs_new_w_pair(world, EcsIsA, base_ent);
    ecs_add(world, inst_ent_a, TagB);
    inst_ent_b = ecs_new_w_pair(world, EcsIsA, base_ent);

    test_int(ctx.invoked, 0);

    ecs_add(world, base_ent, TagA);

    test_int(ctx.invoked, 3);
    test_int(invoke_count, 3);

    ecs_fini(world);
}

void Observer_on_add_yield_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    // Ensure normal triggering also still works
    ecs_os_zeromem(&ctx);
    ecs_new_w(world, Tag);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_2_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    ecs_add(world, e3, TagB);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, TagA);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], TagA);

    // Ensure normal triggering also still works
    ecs_os_zeromem(&ctx);
    ecs_new_w(world, TagA);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_entity_t e4 = ecs_new_w(world, TagA); /* no match */
    ecs_entity_t e5 = ecs_new_w(world, TagB); /* no match */

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(e4 != 0);
    test_assert(e5 != 0);

    ecs_add(world, e1, TagB);
    ecs_add(world, e2, TagB);
    ecs_add(world, e3, TagB);

    ecs_add(world, e3, TagC);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { TagB }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);
    test_int(ctx.c[1][0], TagA);
    test_int(ctx.c[1][1], TagB);

    // Ensure normal triggering also still works
    ecs_os_zeromem(&ctx);
    ecs_entity_t e6 = ecs_new_w(world, TagA);
    test_int(ctx.invoked, 0);
    ecs_add(world, e6, TagB);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(Rel, EcsWildcard ) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));

    ecs_fini(world);
}

void Observer_on_add_yield_existing_wildcard_multi(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);
    ecs_new_w_pair(world, Rel, TgtB);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(Rel, EcsWildcard ) }, { Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[0][1], Tag);
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));
    test_int(ctx.c[1][1], Tag);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_wildcard_multi_w_wildcard_pivot(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);
    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_new_w(world, Tag);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(Rel, EcsWildcard ) }, { Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[0][1], Tag);
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));
    test_int(ctx.c[1][1], Tag);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_2_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    ecs_add(world, e3, TagB);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, TagA);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_entity_t e4 = ecs_new_w(world, TagA); /* no match */
    ecs_entity_t e5 = ecs_new_w(world, TagB); /* no match */

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(e4 != 0);
    test_assert(e5 != 0);

    ecs_add(world, e1, TagB);
    ecs_add(world, e2, TagB);
    ecs_add(world, e3, TagB);

    ecs_add(world, e3, TagC);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { TagB }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);
    test_int(ctx.c[1][0], TagA);
    test_int(ctx.c[1][1], TagB);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(Rel, EcsWildcard ) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_wildcard_multi(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);
    ecs_new_w_pair(world, Rel, TgtB);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(Rel, EcsWildcard ) }, { Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[0][1], Tag);
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));
    test_int(ctx.c[1][1], Tag);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_wildcard_multi_w_wildcard_pivot(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, TgtB);
    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_new_w(world, Tag);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_pair(Rel, EcsWildcard ) }, { Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[0][1], Tag);
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));
    test_int(ctx.c[1][1], Tag);

    ecs_fini(world);
}

void Observer_on_add_remove_yield_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_os_zeromem(&ctx);

    ecs_delete(world, t);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_fini(world);
}

void Observer_on_add_remove_yield_existing_flags(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .flags_ = EcsObserverYieldOnCreate|EcsObserverYieldOnDelete
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_os_zeromem(&ctx);

    ecs_delete(world, t);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_fini(world);
}

void Observer_on_add_remove_no_on_add_yield_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .flags_ = EcsObserverYieldOnDelete
    });

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_fini(world);
}

void Observer_on_add_remove_no_on_remove_yield_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .flags_ = EcsObserverYieldOnCreate
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_os_zeromem(&ctx);

    ecs_delete(world, t);

    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_yield_existing_flags_w_multi_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add(world, e1, TagB);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add(world, e2, TagB);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_add(world, e3, TagB);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { TagB }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .flags_ = EcsObserverYieldOnCreate|EcsObserverYieldOnDelete
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_os_zeromem(&ctx);

    ecs_delete(world, t);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], TagB);

    ecs_fini(world);
}

void Observer_yield_on_create_without_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .flags_ = EcsObserverYieldOnCreate|EcsObserverYieldOnDelete
    });

    test_int(ctx.invoked, 0);

    ecs_delete(world, t);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_fini(world);
}

void Observer_yield_on_delete_without_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_entity_t e3 = ecs_new_w(world, Tag);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .flags_ = EcsObserverYieldOnCreate|EcsObserverYieldOnDelete
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 3);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, Tag);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.e[2], e3);
    test_int(ctx.c[0][0], Tag);

    ecs_os_zeromem(&ctx);

    ecs_delete(world, t);

    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_yield_existing_w_not_first_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    /* Create entities before trigger */
    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w(world, Foo);
    ecs_entity_t e3 = ecs_new_w(world, Foo);

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    ecs_add(world, e3, Bar);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Bar, .oper = EcsNot }, { Foo }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 2);
    test_null(ctx.param);

    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], Bar);
    test_int(ctx.c[0][1], Foo);

    ecs_fini(world);
}

void Observer_observer_superset_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_entity_t inst = ecs_new(world);
    ecs_add_pair(world, inst, EcsIsA, base);

    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ 
            .id = ecs_pair(Rel, EcsWildcard), 
            .src.id = EcsUp, 
            .trav = EcsIsA
        }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, base, Rel, ObjA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, ecs_pair(Rel, ObjA));
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], inst);
    test_int(ctx.s[0][0], base);

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, base, Rel, ObjB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, ecs_pair(Rel, ObjB));
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], inst);
    test_int(ctx.s[0][0], base);

    ecs_fini(world);
}

void Observer_observer_superset_wildcard_add_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_add_pair(world, base, Rel, ObjA);
    ecs_add_pair(world, base, Rel, ObjB);

    ecs_entity_t inst = ecs_new(world);
    
    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ 
            .id = ecs_pair(Rel, EcsWildcard), 
            .src.id = EcsUp,
            .trav = EcsIsA
        }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, inst, EcsIsA, base);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], inst);
    test_int(ctx.s[0][0], base);

    ecs_fini(world);
}

void Observer_observer_superset_wildcard_add_isa_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ECS_TAG(world, Rel);
    ECS_TAG(world, ObjA);
    ECS_TAG(world, ObjB);

    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Tag);
    ecs_add_pair(world, base, Rel, ObjA);
    ecs_add_pair(world, base, Rel, ObjB);

    ecs_entity_t inst = ecs_new(world);
    
    Probe ctx = {0};
    ecs_entity_t t = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ 
            .id = ecs_pair(Rel, EcsWildcard), 
            .src.id = EcsUp,
            .trav = EcsIsA 
        }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t != 0);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, inst, EcsIsA, base);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, t);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_null(ctx.param);
    test_int(ctx.e[0], inst);
    test_int(ctx.s[0][0], base);

    ecs_fini(world);
}

void Observer_on_set_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    ecs_entity_t e = ecs_new(world);
    test_assert(e != 0);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, TagA);

    ecs_fini(world);
}

void Observer_mixed_on_set_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    ecs_entity_t e1 = ecs_new(world);
    test_assert(e1 != 0);

    ecs_add(world, e1, TagA);
    test_int(ctx.invoked, 0);

    ecs_add(world, e1, Position);
    test_int(ctx.invoked, 0);

    ecs_set(world, e1, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.event_id, ecs_id(Position));

    ctx = (Probe){0};

    ecs_entity_t e2 = ecs_new(world);
    test_assert(e2 != 0);

    ecs_set(world, e2, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_add(world, e2, TagA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, TagA);

    ecs_fini(world);
}

void Observer_mixed_un_set_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add(world, e1, TagA);
    ecs_set(world, e1, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e1, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, TagA);

    ctx = (Probe){0};

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {10, 20});
    ecs_add(world, e2, TagA);
    test_int(ctx.invoked, 0);

    ecs_remove(world, e2, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, ecs_id(Position));

    ecs_fini(world);
}

void Observer_match_base_w_id_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    Probe ctx_1 = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx_1
    });
    test_assert(t1 != 0);

    Probe ctx_2 = {0};
    ecs_entity_t t2 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Velocity) }},
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx_2
    });
    test_assert(t2 != 0);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});
    ecs_set(world, base, Velocity, {1, 2});
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], inst);
    test_int(ctx_1.event, EcsOnSet);
    test_int(ctx_1.event_id, ecs_id(Position));

    test_int(ctx_2.invoked, 1);
    test_int(ctx_2.count, 1);
    test_int(ctx_2.e[0], inst);
    test_int(ctx_2.event, EcsOnSet);
    test_int(ctx_2.event_id, ecs_id(Velocity));

    ecs_fini(world);
}

static int run_invoked = 0;
static int run_invoked_matched = 0;

static void Run(ecs_iter_t *it) {
    run_invoked ++;
    
    test_assert(it != NULL);
    test_assert(it->next != NULL);
    test_assert(it->callback != NULL);

    while (ecs_iter_next(it)) {
        it->callback(it);
        run_invoked_matched ++;
    }
}

static void Run_w_1_field(ecs_iter_t *it) {
    run_invoked ++;
    
    test_assert(it != NULL);
    test_assert(it->next != NULL);

    while (ecs_iter_next(it)) {
        test_int(it->count, 1);
        Position *p = ecs_field(it, Position, 0);
        test_int(p->x, 10);
        test_int(p->y, 20);
        
        run_invoked_matched ++;
    }
}

static void Run_w_1_field_w_callback(ecs_iter_t *it) {
    run_invoked ++;
    
    test_assert(it != NULL);
    test_assert(it->next != NULL);

    while (ecs_iter_next(it)) {
        test_int(it->count, 1);
        Position *p = ecs_field(it, Position, 0);
        test_int(p->x, 10);
        test_int(p->y, 20);

        it->callback(it);
        
        run_invoked_matched ++;
    }
}

static void Run_w_2_fields(ecs_iter_t *it) {
    run_invoked ++;

    test_assert(it != NULL);
    test_assert(it->next != NULL);

    while (ecs_iter_next(it)) {
        test_int(it->count, 1);
        Position *p = ecs_field(it, Position, 0);
        test_int(p->x, 10);
        test_int(p->y, 20);

        Velocity *v = ecs_field(it, Velocity, 1);
        test_int(v->x, 1);
        test_int(v->y, 2);

        run_invoked_matched ++;
    }
}

static void Run_w_2_fields_w_callback(ecs_iter_t *it) {
    run_invoked ++;

    test_assert(it != NULL);
    test_assert(it->next != NULL);

    while (ecs_iter_next(it)) {
        test_int(it->count, 1);
        Position *p = ecs_field(it, Position, 0);
        test_int(p->x, 10);
        test_int(p->y, 20);

        Velocity *v = ecs_field(it, Velocity, 1);
        test_int(v->x, 1);
        test_int(v->y, 2);

        it->callback(it);

        run_invoked_matched ++;
    }
}

void Observer_custom_run_action(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .run = Run,
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);

    test_int(run_invoked, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnAdd);
    
    ecs_fini(world);
}

void Observer_custom_run_action_w_field(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnSet},
        .run = Run_w_1_field,
    });
    test_assert(t1 != 0);

    ecs_insert(world, ecs_value(Position, {10, 20}));

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    
    ecs_fini(world);
}

void Observer_custom_run_action_w_2_fields(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = {EcsOnSet},
        .run = Run_w_2_fields,
    });
    test_assert(t1 != 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(run_invoked, 0);

    ecs_set(world, e, Velocity, {1, 2});

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    
    ecs_fini(world);
}

void Observer_custom_run_w_yield_existing(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnSet},
        .run = Run,
        .callback = Observer,
        .yield_existing = true,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.event, EcsOnSet);

    run_invoked = 0;
    run_invoked_matched = 0;
    ecs_os_memset(&ctx, 0, sizeof(Probe));

    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.event, EcsOnSet);

    ecs_fini(world);
}

void Observer_custom_run_w_yield_existing_1_field(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnSet},
        .run = Run_w_1_field,
        .yield_existing = true
    });
    test_assert(t1 != 0);

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);

    run_invoked = 0;
    run_invoked_matched = 0;

    ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);

    ecs_fini(world);
}

void Observer_custom_run_w_yield_existing_1_field_w_callback(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(Position, {10, 20}));

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnSet},
        .run = Run_w_1_field_w_callback,
        .callback = Observer_w_value_1,
        .yield_existing = true,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.event, EcsOnSet);

    run_invoked = 0;
    run_invoked_matched = 0;
    ecs_os_memset(&ctx, 0, sizeof(Probe));

    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.event, EcsOnSet);

    ecs_fini(world);
}

void Observer_custom_run_w_yield_existing_2_fields(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_insert(world, 
        ecs_value(Position, {10, 20}),
        ecs_value(Velocity, {1, 2}));

    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = {EcsOnSet},
        .run = Run_w_2_fields,
        .callback = Observer,
        .yield_existing = true,
    });
    test_assert(t1 != 0);

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);

    run_invoked = 0;
    run_invoked_matched = 0;

    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(run_invoked, 0);

    ecs_set(world, e2, Velocity, {1, 2});

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);

    ecs_fini(world);
}

void Observer_custom_run_w_yield_existing_2_fields_w_callback(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e1 = ecs_insert(world, 
        ecs_value(Position, {10, 20}),
        ecs_value(Velocity, {1, 2}));

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = {EcsOnSet},
        .run = Run_w_2_fields_w_callback,
        .callback = Observer_w_value_2,
        .yield_existing = true,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.event, EcsOnSet);

    run_invoked = 0;
    run_invoked_matched = 0;
    ecs_os_memset(&ctx, 0, sizeof(Probe));

    ecs_entity_t e2 = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(run_invoked, 0);

    ecs_set(world, e2, Velocity, {1, 2});

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.event, EcsOnSet);

    ecs_fini(world);
}

void Observer_custom_run_action_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { TagB }},
        .events = {EcsOnAdd},
        .run = Run,
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);
    test_int(run_invoked, 0);

    ecs_add(world, e, TagB);

    test_int(run_invoked, 1);
    test_int(run_invoked_matched, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnAdd);
    
    ecs_fini(world);
}

void Observer_custom_run_action_w_iter_next_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }, { TagB }},
        .events = {EcsOnAdd},
        .run = Run,
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);
    test_int(run_invoked, 0);

    ecs_add(world, e, TagB);
    test_int(run_invoked, 1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnAdd);
    
    ecs_fini(world);
}

void Observer_custom_run_action_twice(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t t1 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .run = Run,
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t1 != 0);
    ecs_entity_t t2 = ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ TagA }},
        .events = {EcsOnAdd},
        .run = Run,
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(t2 != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);

    test_int(run_invoked, 2);
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_read_in_on_remove_after_add_other_w_not(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { .id = ecs_pair_t(Position, Tgt)},
            { .id = Tag, .oper = EcsNot }
        },
        .events = {EcsOnRemove},
        .callback = Observer_w_1_value,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_pair_value(Position, Tgt, { 10, 20 }));
    test_int(ctx.invoked, 0);

    ecs_add(world, e, Tag);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_observer_w_short_notation(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{
            .id = Foo
        }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_observer_w_filter_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ .id = TagA }, { .id = TagB, .inout = EcsInOutFilter }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 1);
    
    ecs_remove(world, e, TagB);
    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 1);

    ecs_clear(world, e);
    test_int(ctx.invoked, 1);

    ecs_add(world, e, TagA);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

static int free_ctx_invoked = 0;

static void free_ctx(void *ctx) {
    free_ctx_invoked ++;
    ecs_os_free(ctx);
}

static int observer_w_ctx_invoked = 0;

static void Observer_w_ctx(ecs_iter_t *it) {
    test_assert(it->ctx != NULL);
    test_int(*(int*)it->ctx, 10);
    observer_w_ctx_invoked ++;
}

void Observer_multi_observer_w_ctx_free(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    int *ctx = ecs_os_malloc_t(int);
    *ctx = 10;

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ .id = TagA }, { .id = TagB }},
        .events = { EcsOnAdd },
        .callback = Observer_w_ctx,
        .ctx = ctx,
        .ctx_free = free_ctx
    });

    test_int(observer_w_ctx_invoked, 0);
    test_int(free_ctx_invoked, 0);

    ecs_entity_t e = ecs_new_w(world, TagA);
    test_int(observer_w_ctx_invoked, 0);
    test_int(free_ctx_invoked, 0);
    ecs_add(world, e, TagB);
    test_int(observer_w_ctx_invoked, 1);
    test_int(free_ctx_invoked, 0);

    ecs_delete(world, o);

    test_int(free_ctx_invoked, 1);

    ecs_fini(world);

    test_int(free_ctx_invoked, 1);
}

void Observer_propagate_after_on_delete_clear_action(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t parent = ecs_new(world);
    ecs_add_pair(world, parent, Rel, tgt);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ 
            .id = ecs_pair(Rel, EcsWildcard), 
            .src.id = EcsUp, 
            .trav = EcsChildOf 
        }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_delete(world, tgt);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], parent);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_on_add_after_batch_w_exclusive_adds(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsExclusive);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ 
            ecs_pair(Rel, EcsWildcard), 
            .src.id = EcsSelf
        }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
     

    ecs_entity_t e = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add_pair(stage_1, e, Rel, TgtA);
    ecs_add_pair(stage_1, e, Rel, TgtB);
    ecs_merge(stage_1);

    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.e[1], e);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.s[1][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, TgtA));
    test_int(ctx.c[1][0], ecs_pair(Rel, TgtB));
    test_int(ctx.event, EcsOnAdd);
    
    ecs_fini(world);
}

void Observer_propagate_match_relationship_w_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagB, .src.id = EcsSelf|EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, TagA);
    ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_add(world, parent, TagB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], parent);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagB);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_propagate_match_relationship_w_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagB, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, TagA);
    ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_add(world, parent, TagB);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_propagate_isa_of_parent_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_add(world, base, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_propagate_isa_of_parent_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, TagA);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_remove(world, base, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_propagate_isa_of_parent_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnSet},
        .callback = Observer_w_1_value,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {0, 0}));
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_set(world, base, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.event, EcsOnSet);

    ecs_fini(world);
}

void Observer_propagate_add_childof_of_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t grandparent = ecs_new(world);
    ecs_add(world, grandparent, TagA);
    ecs_entity_t parent = ecs_new(world);
    ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, parent, EcsChildOf, grandparent);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.s[0][0], grandparent);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_propagate_add_childof_of_parent_w_siblings(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t grandparent = ecs_new(world);
    ecs_add(world, grandparent, TagA);

    {
        ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, grandparent);
        ecs_new_w_pair(world, EcsChildOf, parent);

        test_int(ctx.invoked, 2);
        test_int(ctx.count, 2);
        test_int(ctx.e[0], parent);
        test_int(ctx.s[0][0], grandparent);
        test_int(ctx.c[0][0], TagA);
        test_int(ctx.event, EcsOnAdd);
    }

    ecs_os_zeromem(&ctx);

    {
        ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, grandparent);
        ecs_new_w_pair(world, EcsChildOf, parent);

        test_int(ctx.invoked, 2);
        test_int(ctx.count, 2);
        test_int(ctx.e[0], parent);
        test_int(ctx.s[0][0], grandparent);
        test_int(ctx.c[0][0], TagA);
        test_int(ctx.event, EcsOnAdd);
    }

    ecs_os_zeromem(&ctx);

    {
        ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, grandparent);
        ecs_new_w_pair(world, EcsChildOf, parent);

        test_int(ctx.invoked, 2);
        test_int(ctx.count, 2);
        test_int(ctx.e[0], parent);
        test_int(ctx.s[0][0], grandparent);
        test_int(ctx.c[0][0], TagA);
        test_int(ctx.event, EcsOnAdd);
    }

    ecs_fini(world);
}

void Observer_propagate_add_childof_w_parent_w_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new_w(world, TagA);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    
    test_int(ctx.invoked, 0);
    
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_propagate_remove_childof_w_parent_w_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new_w(world, TagA);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, child, EcsChildOf, parent);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_propagate_remove_childof_of_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t grandparent = ecs_new(world);
    ecs_add(world, grandparent, TagA);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, grandparent);
    ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, parent, EcsChildOf, grandparent);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.s[0][0], grandparent);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_propagate_add_isa_of_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, TagA);
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, parent, EcsIsA, base);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_propagate_remove_isa_of_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, TagA);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, parent, EcsIsA, base);    

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_propagate_add_childof_of_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, TagA);
    ecs_entity_t parent = ecs_new(world);
    ecs_new_w_pair(world, EcsIsA, parent);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, parent, EcsChildOf, base);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], parent);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_propagate_remove_childof_of_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, TagA);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_new_w_pair(world, EcsIsA, parent);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, parent, EcsChildOf, base);    

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], parent);
    test_int(ctx.s[0][0], base);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_emit_for_parent_w_prefab_child_and_instance(void) {
    ecs_world_t* world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnSet },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_add_pair(world, child_1, EcsIsA, p);

    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.event, EcsOnSet);

    ecs_fini(world);
}

void Observer_query_eval_w_component_that_triggered_observer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t entry_event = ecs_new(world);
    ecs_entity_t sequence_shared = ecs_entity(world, { .name = "SequenceShared" });
    ecs_add_id(world, sequence_shared, EcsTrait);
    ecs_entity_t sequence = ecs_new_w_id(world, sequence_shared);
    ecs_entity_t child = ecs_new(world);

    ObserverEventIdCtx ctx = {
        .entry_event = entry_event,
        .expected_id = sequence,
        .next_id = child
    };

    ecs_observer(world, {
        .query.expr = "$Sequence, SequenceShared($Sequence)",
        .events = { entry_event },
        .callback = ObserverOnEventId,
        .ctx = &ctx
    });

    ecs_enqueue(world, &(ecs_event_desc_t){
        .event = entry_event,
        .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ sequence } },
        .entity = ecs_new_w_id(world, sequence)
    });

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_query_eval_w_pair_first_var_that_triggered_observer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t entry_event = ecs_new(world);
    ecs_entity_t rel_tag = ecs_entity(world, { .name = "RelTag" });
    ecs_entity_t rel = ecs_entity(world, { .name = "MatchRel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "MatchTgt" });
    ecs_entity_t other_rel = ecs_entity(world, { .name = "OtherRel" });
    ecs_add_id(world, rel, rel_tag);

    ObserverEventIdCtx ctx = {
        .entry_event = entry_event,
        .expected_id = ecs_pair(rel, tgt),
        .next_id = ecs_pair(other_rel, tgt)
    };

    ecs_observer(world, {
        .query.expr = "($Rel, MatchTgt), RelTag($Rel)",
        .events = { entry_event },
        .callback = ObserverOnEventId,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, rel, tgt);
    ecs_enqueue(world, &(ecs_event_desc_t){
        .event = entry_event,
        .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ ctx.expected_id } },
        .entity = e
    });

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_query_eval_w_pair_second_var_that_triggered_observer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t entry_event = ecs_new(world);
    ecs_entity_t tgt_tag = ecs_entity(world, { .name = "TgtTag" });
    ecs_entity_t rel = ecs_entity(world, { .name = "MatchRel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "MatchTgt" });
    ecs_entity_t other_tgt = ecs_entity(world, { .name = "OtherTgt" });
    ecs_add_id(world, tgt, tgt_tag);

    ObserverEventIdCtx ctx = {
        .entry_event = entry_event,
        .expected_id = ecs_pair(rel, tgt),
        .next_id = ecs_pair(rel, other_tgt)
    };

    ecs_observer(world, {
        .query.expr = "(MatchRel, $Tgt), TgtTag($Tgt)",
        .events = { entry_event },
        .callback = ObserverOnEventId,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, rel, tgt);
    ecs_enqueue(world, &(ecs_event_desc_t){
        .event = entry_event,
        .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ ctx.expected_id } },
        .entity = e
    });

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_query_eval_w_pair_both_vars_that_triggered_observer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t entry_event = ecs_new(world);
    ecs_entity_t rel_tag = ecs_entity(world, { .name = "RelTag" });
    ecs_entity_t tgt_tag = ecs_entity(world, { .name = "TgtTag" });
    ecs_entity_t rel = ecs_entity(world, { .name = "MatchRel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "MatchTgt" });
    ecs_entity_t other_rel = ecs_entity(world, { .name = "OtherRel" });
    ecs_entity_t other_tgt = ecs_entity(world, { .name = "OtherTgt" });
    ecs_add_id(world, rel, rel_tag);
    ecs_add_id(world, tgt, tgt_tag);

    ObserverEventIdCtx ctx = {
        .entry_event = entry_event,
        .expected_id = ecs_pair(rel, tgt),
        .next_id = ecs_pair(other_rel, other_tgt)
    };

    ecs_observer(world, {
        .query.expr = "($Rel, $Tgt), RelTag($Rel), TgtTag($Tgt)",
        .events = { entry_event },
        .callback = ObserverOnEventId,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, rel, tgt);
    ecs_enqueue(world, &(ecs_event_desc_t){
        .event = entry_event,
        .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ ctx.expected_id } },
        .entity = e
    });

    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_observer_w_2_fixed_src(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t Foo  = ecs_new(world);
    ecs_entity_t Bar = ecs_new(world);

    ecs_entity_t e1  = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {
            { Foo, .src.id = e1 },
            { Bar, .src.id = e2 },
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_id(world, e1, Foo);
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e2, Bar);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_wildcard_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.expr = "*",
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new(stage_1);
    ecs_add_id(stage_1, e, TagA);
    ecs_add_id(stage_1, e, TagB);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_wildcard_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, Foo);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.expr = "*, Foo",
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);

    ctx.invoked = 0;

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_add_id(stage_1, e, TagA);
    ecs_add_id(stage_1, e, TagB);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_1_term_var_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.expr = "$Src",
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new(stage_1);
    ecs_add_id(stage_1, e, TagA);
    ecs_add_id(stage_1, e, TagB);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_var_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, Foo);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.expr = "$Src, Foo",
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);

    ctx.invoked = 0;

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_add_id(stage_1, e, TagA);
    ecs_add_id(stage_1, e, TagB);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_var_src_w_trait_batched(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Trait);
    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_add(world, TagA, Trait);
    ecs_add(world, TagB, Trait);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.expr = "$Src, Trait($Src)",
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new(stage_1);
    ecs_add_id(stage_1, e, TagA);
    ecs_add_id(stage_1, e, TagB);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_emit_for_recreated_id_after_remove_all(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove_all(world, ecs_pair(Rel, Tgt));
    test_assert(ecs_id_is_valid(world, ecs_pair(Rel, Tgt)));
    test_assert(ecs_is_alive(world, e1));

    test_int(0, ctx.invoked);

    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e2, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_emit_for_recreated_id_after_remove_all_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove_all(world, ecs_pair(Rel, EcsWildcard));
    test_assert(ecs_id_is_valid(world, ecs_pair(Rel, Tgt)));
    test_assert(ecs_is_alive(world, e1));

    test_int(0, ctx.invoked);

    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e2, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_emit_for_recreated_id_after_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_delete_with(world, ecs_pair(Rel, Tgt));
    test_assert(ecs_id_is_valid(world, ecs_pair(Rel, Tgt)));
    test_assert(!ecs_is_alive(world, e1));

    test_int(0, ctx.invoked);

    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e2, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_emit_for_recreated_id_after_delete_with_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_delete_with(world, ecs_pair(Rel, EcsWildcard));
    test_assert(ecs_id_is_valid(world, ecs_pair(Rel, Tgt)));
    test_assert(!ecs_is_alive(world, e1));

    test_int(0, ctx.invoked);

    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e2, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.c[0][1], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_delete_observed_id(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_expect_abort();
    ecs_delete(world, TagA);
}

void Observer_delete_observed_rel(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_expect_abort();
    ecs_delete(world, Rel);
}

void Observer_delete_observed_tgt(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e1, Rel, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { TagA },
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_expect_abort();
    ecs_delete(world, Tgt);
}

static int pair_x = 0;
static int32_t pair_column = 0;

static void OnTagPair(ecs_iter_t *it) {
    test_int(it->count, 1);
    pair_column = it->trs[0]->index;
    probe_iter(it);
}

static void OnPair(ecs_iter_t *it) {
    test_int(it->count, 1);
    Position *p = ecs_field(it, Position, 0);
    pair_x = p->x;
    pair_column = it->trs[0]->index;
    probe_iter(it);
}

void Observer_on_add_2_pairs_w_uni_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, Tag);
    ECS_OBSERVER(world, OnTagPair, EcsOnAdd, (Rel, *));

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    ecs_add_pair(world, e, Rel, TgtA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnTagPair);
    test_int(ctx.term_count, 1);
    test_int(ctx.event_id, ecs_pair(Rel, TgtA));
    test_int(pair_column, 1);

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, Rel, TgtB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnTagPair);
    test_int(ctx.term_count, 1);
    test_int(ctx.event_id, ecs_pair(Rel, TgtB));
    test_int(pair_column, 2);

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, Rel, TgtC);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnTagPair);
    test_int(ctx.term_count, 1);
    test_int(ctx.event_id, ecs_pair(Rel, TgtC));
    test_int(pair_column, 3);

    ecs_fini(world);
}

void Observer_on_add_2_pairs_w_multi_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, Tag);
    ECS_OBSERVER(world, OnTagPair, EcsOnAdd, (Rel, *), Tag);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    ecs_add_pair(world, e, Rel, TgtA);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnTagPair);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(Rel, TgtA));
    test_int(pair_column, 1);

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, Rel, TgtB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnTagPair);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(Rel, TgtB));
    test_int(pair_column, 2);

    ecs_os_zeromem(&ctx);
    ecs_add_pair(world, e, Rel, TgtC);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnTagPair);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(Rel, TgtC));
    test_int(pair_column, 3);

    ecs_fini(world);
}

void Observer_on_set_2_pairs_w_uni_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, Tag);
    ECS_OBSERVER(world, OnPair, EcsOnSet, (Position, *));

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    ecs_set_pair(world, e, Position, TgtA, {1});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnPair);
    test_int(ctx.term_count, 1);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), TgtA));
    test_int(pair_column, 1);
    test_int(pair_x, 1);

    ecs_os_zeromem(&ctx);
    ecs_set_pair(world, e, Position, TgtB, {2});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnPair);
    test_int(ctx.term_count, 1);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), TgtB));
    test_int(pair_column, 2);
    test_int(pair_x, 2);

    ecs_os_zeromem(&ctx);
    ecs_set_pair(world, e, Position, TgtC, {3});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnPair);
    test_int(ctx.term_count, 1);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), TgtC));
    test_int(pair_column, 3);
    test_int(pair_x, 3);

    ecs_fini(world);
}

void Observer_on_set_2_pairs_w_multi_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);
    ECS_TAG(world, TgtC);
    ECS_TAG(world, Tag);
    ECS_OBSERVER(world, OnPair, EcsOnSet, (Position, *), Tag);

    Probe ctx = { 0 };
    ecs_set_ctx(world, &ctx, NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Tag);
    ecs_set_pair(world, e, Position, TgtA, {1});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnPair);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), TgtA));
    test_int(pair_column, 1);
    test_int(pair_x, 1);

    ecs_os_zeromem(&ctx);
    ecs_set_pair(world, e, Position, TgtB, {2});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnPair);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), TgtB));
    test_int(pair_column, 2);
    test_int(pair_x, 2);

    ecs_os_zeromem(&ctx);
    ecs_set_pair(world, e, Position, TgtC, {3});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, OnPair);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), TgtC));
    test_int(pair_column, 3);
    test_int(pair_x, 3);

    ecs_fini(world);
}

void Observer_on_remove_target_from_base_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t R = ecs_new(world);
    ecs_entity_t T1 = ecs_new(world);
    ecs_entity_t T2 = ecs_new(world);
    ecs_entity_t C = ecs_new(world);

    ecs_add_pair(world, R, EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, C, EcsOnInstantiate, EcsInherit);

    Probe ctx = { 0 };
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_pair(R, EcsWildcard), .src.id = EcsUp, .trav = EcsIsA },
            { .id = C },
        },
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add_pair(world, base, R, T1);
    ecs_add_pair(world, base, R, T2);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    ecs_add_id(world, e, C);

    test_int(ctx.invoked, 0);
    ecs_delete(world, T2);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.term_count, 2);
    test_int(ctx.event_id, ecs_pair(R, T2));
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

static void Observer_base_component(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);
}

void Observer_on_remove_target_component_from_base_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t T1 = ecs_new(world);
    ecs_entity_t T2 = ecs_new(world);
    ecs_entity_t C = ecs_new(world);

    ecs_add_pair(world, C, EcsOnInstantiate, EcsInherit);

    Probe ctx = { 0 };
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_pair(ecs_id(Position), EcsWildcard), .src.id = EcsUp, .trav = EcsIsA },
            { .id = C },
        },
        .events = { EcsOnRemove },
        .callback = Observer_base_component,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new(world);
    ecs_set_pair(world, base, Position, T1, {10, 20});
    ecs_set_pair(world, base, Position, T2, {30, 40});

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, base);
    ecs_add_id(world, e, C);

    test_int(ctx.invoked, 0);
    ecs_delete(world, T2);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.term_count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.s[0][0], base);
    test_int(ctx.s[0][1], 0);
    test_int(ctx.event_id, ecs_pair(ecs_id(Position), T2));
    test_int(ctx.event, EcsOnRemove);

    ecs_delete(world, o);

    ecs_fini(world);
}

static void Observer_w_other_table(ecs_iter_t *it) {
    if (it->event == EcsOnAdd) {
        probe_system_w_ctx(it, it->ctx);
        test_assert(it->table != NULL);
        test_assert(it->other_table != NULL);
    }
}

static void Observer_dummy(ecs_iter_t *it) {}

void Observer_wildcard_propagate_w_other_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t tgt_1 = ecs_new(world);
    
    ecs_entity_t parent = ecs_new_w_id(world, tag);
    ecs_new_w_pair(world, EcsChildOf, parent);

    Probe ctx_parent = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(rel, EcsWildcard) }},
        .events = {EcsOnAdd},
        .callback = Observer_dummy
    });

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(rel, EcsWildcard) }},
        .events = {EcsWildcard},
        .callback = Observer_w_other_table,
        .ctx = &ctx_parent
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(rel, EcsWildcard), .src.id = EcsUp }},
        .events = {EcsWildcard},
        .callback = Observer_dummy
    });

    ecs_add_pair(world, parent, rel, tgt_1);

    test_int(ctx_parent.invoked, 1);

    ecs_delete(world, o);

    ecs_fini(world);
}

void Observer_prefab_observer_no_query(void) {
    ecs_world_t *world = ecs_mini();

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ EcsPrefab }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);
    test_assert(ecs_observer_get(world, o)->query == NULL);

    ecs_entity_t e = ecs_new_w_id(world, EcsPrefab);
    test_int(ctx.invoked, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], EcsPrefab);

    ecs_fini(world);
}

void Observer_disabled_observer_no_query(void) {
    ecs_world_t *world = ecs_mini();

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ EcsDisabled }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_assert(o != 0);
    test_assert(ecs_observer_get(world, o)->query == NULL);

    ecs_entity_t e = ecs_new_w_id(world, EcsDisabled);
    test_int(ctx.invoked, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], EcsDisabled);

    ecs_fini(world);
}

void Observer_disable_observer(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, false);

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, true);

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_observer_before_create(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    ecs_entity_t o = ecs_new_w_id(ecs, EcsDisabled);

    Probe ctx = {0};
    ecs_observer(ecs, {
        .entity = o,
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);

    ecs_enable(ecs, o, true);

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);

    ecs_fini(ecs);
}

void Observer_disable_multi_observer_before_create(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);
    ECS_COMPONENT(ecs, Velocity);

    ecs_entity_t o = ecs_new_w_id(ecs, EcsDisabled);

    Probe ctx = {0};
    ecs_observer(ecs, {
        .entity = o,
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(ecs, Position);
    ecs_add(ecs, e, Velocity);
    test_int(ctx.invoked, 0);

    ecs_enable(ecs, o, true);

    e = ecs_new_w(ecs, Position);
    ecs_add(ecs, e, Velocity);
    test_int(ctx.invoked, 1);

    ecs_fini(ecs);
}

void Observer_disable_observer_module(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module }),
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, false);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, true);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_observer_module_nested(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);
    ecs_entity_t module_child = ecs_new_w_id(ecs, EcsModule);
    ecs_add_pair(ecs, module_child, EcsChildOf, module);

    Probe ctx = {0};
    ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module_child }),
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, false);
    test_assert(!ecs_has_id(ecs, module_child, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module_child, false);
    test_assert(ecs_has_id(ecs, module_child, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, true);
    test_assert(ecs_has_id(ecs, module_child, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module_child, true);
    test_assert(!ecs_has_id(ecs, module_child, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_observer_and_module(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module }),
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, false);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, false);
    test_assert(ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, true);
    test_assert(ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, true);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_multi_observer(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);
    ECS_COMPONENT(ecs, Velocity);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) },
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, false);

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, true);

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_multi_observer_module(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);
    ECS_COMPONENT(ecs, Velocity);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module }),
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) },
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, false);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, true);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_multi_observer_module_nested(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);
    ECS_COMPONENT(ecs, Velocity);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);
    ecs_entity_t module_child = ecs_new_w_id(ecs, EcsModule);
    ecs_add_pair(ecs, module_child, EcsChildOf, module);

    Probe ctx = {0};
    ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module_child }),
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, false);
    test_assert(!ecs_has_id(ecs, module_child, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module_child, false);
    test_assert(ecs_has_id(ecs, module_child, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, true);
    test_assert(ecs_has_id(ecs, module_child, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module_child, true);
    test_assert(!ecs_has_id(ecs, module_child, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_multi_observer_and_module(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);
    ECS_COMPONENT(ecs, Velocity);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module }),
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, false);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, false);
    test_assert(ecs_has_id(ecs, o, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, module, true);
    test_assert(ecs_has_id(ecs, o, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(ecs, o, true);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    {
        ecs_entity_t e = ecs_new_w(ecs, Position);
        ecs_add(ecs, e, Velocity);
    }
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_observer_deferred(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);
    ECS_TAG(ecs, Foo);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_world_t *stage = ecs_get_stage(ecs, 0);

    ecs_enable(stage, o, false);
    ecs_add(stage, o, Foo);
    ecs_merge(stage);
    test_assert(ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(stage, o, true);
    ecs_remove(stage, o, Foo);
    ecs_merge(stage);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_disable_observer_module_deferred(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module }),
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_world_t *stage = ecs_get_stage(ecs, 0);

    ecs_enable(stage, module, false);
    ecs_merge(stage);
    test_assert(ecs_has_id(ecs, module, EcsDisabled));
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_enable(stage, module, true);
    ecs_merge(stage);

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_enable_observer_w_remove_all(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(ecs, {
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_enable(ecs, o, false);

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_remove_all(ecs, EcsDisabled);
    test_assert(!ecs_has_id(ecs, o, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_enable_observer_module_w_remove_all(void) {
    ecs_world_t *ecs = ecs_mini();

    ECS_COMPONENT(ecs, Position);

    ecs_entity_t module = ecs_new_w_id(ecs, EcsModule);

    Probe ctx = {0};
    ecs_observer(ecs, {
        .entity = ecs_entity(ecs, { .parent = module }),
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_enable(ecs, module, false);

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 0);
    ecs_os_zeromem(&ctx);

    ecs_remove_all(ecs, EcsDisabled);
    test_assert(!ecs_has_id(ecs, module, EcsDisabled));

    ecs_new_w(ecs, Position);
    test_int(ctx.invoked, 1);
    ecs_os_zeromem(&ctx);

    ecs_fini(ecs);
}

void Observer_tag_w_on_set_and_on_add(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ tag }},
        .events = {EcsOnAdd, EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_id(world, e1, tag);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], tag);
    test_int(ctx.event, EcsOnAdd);

    ecs_delete(world, o);
    ecs_os_zeromem(&ctx);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_id(world, e2, tag);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_tag_w_on_set_and_on_add_reverse(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ tag }},
        .events = {EcsOnSet, EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_id(world, e1, tag);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], tag);
    test_int(ctx.event, EcsOnAdd);

    ecs_delete(world, o);
    ecs_os_zeromem(&ctx);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_id(world, e2, tag);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_on_add_pair_w_rel_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsAny, Tgt) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);
    test_assert(ecs_observer_get(world, o)->query != NULL);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_on_remove_pair_w_rel_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsAny, Tgt) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_on_add_pair_w_tgt_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsAny) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);
    test_assert(ecs_observer_get(world, o)->query == NULL);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_on_remove_pair_w_tgt_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsAny) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_on_add_pair_w_any_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsAny, EcsAny) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_on_remove_pair_w_any_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsAny, EcsAny) }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e1, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_pair(Rel, Tgt));
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_on_add_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_add(world, e1, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_on_remove_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new_w(world, TagA);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ EcsAny }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_remove(world, e1, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_yield_existing_uni_no_this(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new_w(world, TagA);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { TagA, .src.id = e1 },
        },
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.e[0], 0);
    test_int(ctx.s[0][0], e1);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_yield_existing_multi_no_this(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add(world, e1, TagB);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { TagA, .src.id = e1 },
            { TagB, .src.id = e1 },
        },
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.e[0], 0);
    test_int(ctx.s[0][0], e1);
    test_int(ctx.c[0][0], TagA);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_observer_no_id_in_scope(void) {
    ecs_world_t* world = ecs_mini();
    
    ECS_TAG(world, TagA);

    ecs_entity_t parent = ecs_new(world);

    ecs_set_scope(world, parent);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = TagA },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
    });

    ecs_set_scope(world, 0);

    test_assert(ecs_has_pair(world, o, EcsChildOf, parent));

    ecs_fini(world);
}

static void ObserverRegisterComp(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    ecs_component(it->stage, {
        .entity = ecs_entity(it->stage, { .name = "Position", .symbol = "Position" }),
        .type.size = 8,
        .type.alignment = 4,
    });
}

void Observer_register_comp_in_emit_named_entity(void) {
    ecs_world_t* world = ecs_mini();
    
    ECS_TAG(world, TagA);
    ECS_TAG(world, Event);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = EcsAny },
        },
        .callback = ObserverRegisterComp,
        .events = { Event },
        .ctx = &ctx,
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e1" });

    ecs_emit(world, &(ecs_event_desc_t){
        .event = Event,
        .entity = e
    });

    test_int(ctx.invoked, 1);

    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const EcsComponent *ptr = ecs_get(world, pos, EcsComponent);
    test_assert(ptr != NULL);
    test_int(ptr->size, 8);
    test_int(ptr->alignment, 4);

    ecs_fini(world);
}

static void ObserverRegisterCompMacro(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    ECS_COMPONENT(it->stage, Position);
}

void Observer_register_comp_w_macro_in_emit_named_entity(void) {
    ecs_world_t* world = ecs_mini();
    
    ECS_TAG(world, TagA);
    ECS_TAG(world, Event);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = EcsAny },
        },
        .callback = ObserverRegisterCompMacro,
        .events = { Event },
        .ctx = &ctx,
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e1" });

    ecs_emit(world, &(ecs_event_desc_t){
        .event = Event,
        .entity = e
    });

    test_int(ctx.invoked, 1);

    ecs_entity_t pos = ecs_lookup(world, "Position");
    test_assert(pos != 0);
    const EcsComponent *ptr = ecs_get(world, pos, EcsComponent);
    test_assert(ptr != NULL);
    test_int(ptr->size, 8);
    test_int(ptr->alignment, 4);

    ecs_fini(world);
}

static ECS_TAG_DECLARE(Foo);

static void ObserverAddToSelf(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    ecs_add(it->stage, it->entities[0], Foo);
}

void Observer_add_to_self_in_emit_entity(void) {
    ecs_world_t* world = ecs_mini();

    ECS_TAG(world, Event);
    ECS_TAG_DEFINE(world, Foo);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = EcsAny },
        },
        .callback = ObserverAddToSelf,
        .events = { Event },
        .ctx = &ctx,
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e1" });

    ecs_emit(world, &(ecs_event_desc_t){
        .event = Event,
        .entity = e
    });

    test_int(ctx.invoked, 1);
    test_assert(ecs_has(world, e, Foo));

    ecs_fini(world);
}

void Observer_on_set_w_not_tag(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = Foo, .oper = EcsNot },
        },
        .callback = Observer_w_1_value,
        .events = { EcsOnSet },
        .ctx = &ctx,
    });

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);

    ecs_os_zeromem(&ctx);

    ecs_add(world, e, Foo);
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Foo);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_on_set_w_not_component(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity), .oper = EcsNot },
        },
        .callback = Observer_w_1_value,
        .events = { EcsOnSet },
        .ctx = &ctx,
    });

    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Velocity);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_wildcard_event(void) {
    ecs_world_t* world = ecs_init();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
        },
        .callback = Observer,
        .events = { EcsWildcard },
        .ctx = &ctx,
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_uint(ctx.event, EcsOnAdd);

    ecs_os_zeromem(&ctx);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_uint(ctx.event, EcsOnSet);

    ecs_os_zeromem(&ctx);
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_uint(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

static int callback_callback_invoked = 0;
static int callback_run_invoked = 0;

static void callback_callback(ecs_iter_t *it) {
    callback_callback_invoked ++;
}

static void callback_run(ecs_iter_t *it) {
    callback_run_invoked ++;
}

void Observer_register_callback_after_run(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = callback_callback
    });
    
    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Position, {10, 20});
    test_int(callback_callback_invoked, 1);
    test_int(callback_run_invoked, 0);

    ecs_observer_update(world, s, &(ecs_observer_desc_t){
        .run = callback_run
    });

    ecs_set(world, e, Position, {10, 20});
    test_int(callback_callback_invoked, 1);
    test_int(callback_run_invoked, 1);

    ecs_fini(world);
}

void Observer_register_run_after_callback(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .run = callback_run
    });
    
    ecs_entity_t e = ecs_new(world);

    ecs_set(world, e, Position, {10, 20});
    test_int(callback_run_invoked, 1);
    test_int(callback_callback_invoked, 0);

    ecs_observer_update(world, s, &(ecs_observer_desc_t){
        .callback = callback_callback
    });

    ecs_set(world, e, Position, {10, 20});
    test_int(callback_run_invoked, 1);
    test_int(callback_callback_invoked, 1);

    ecs_fini(world);
}

static void ctx_free_3(void *ptr) {
    int32_t *ctx = ptr;
    ctx[0]++;
}

void Observer_register_callback_after_run_ctx(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    int32_t callback_ctx = 0, run_ctx = 0;

    ecs_entity_t s = ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .callback = callback_callback,
        .callback_ctx = &callback_ctx,
        .callback_ctx_free = ctx_free_3
    });

    test_int(callback_ctx, 0);

    ecs_observer_update(world, s, &(ecs_observer_desc_t){
        .run = callback_run,
        .run_ctx = &run_ctx,
        .run_ctx_free = ctx_free_3
    });

    test_int(callback_ctx, 1);

    ecs_fini(world);

    test_int(callback_ctx, 1);
    test_int(run_ctx, 1);
}

void Observer_register_run_after_callback_ctx(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    int32_t callback_ctx = 0, run_ctx = 0;

    ecs_entity_t s = ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position) }},
        .events = {EcsOnSet},
        .run = callback_run,
        .run_ctx = &run_ctx,
        .run_ctx_free = ctx_free_3
    });

    test_int(run_ctx, 0);

    ecs_observer_update(world, s, &(ecs_observer_desc_t){
        .callback = callback_callback,
        .callback_ctx = &callback_ctx,
        .callback_ctx_free = ctx_free_3
    });

    test_int(run_ctx, 1);
    test_int(callback_ctx, 0);

    ecs_fini(world);

    test_int(callback_ctx, 1);
    test_int(run_ctx, 1);
}

void Observer_on_add_after_new_w_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_table_t *table = ecs_table_add_id(world, NULL, ecs_id(Position));
    table = ecs_table_add_id(world, table, Bar);

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w_table(world, table);
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Bar));
    test_assert(ecs_get(world, e, Position) != NULL);
    test_assert(table == ecs_get_table(world, e));

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_cache_test_1(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ tag, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });
    
    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    ecs_add_id(world, e1, tag);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.s[0][0], e1);
    test_int(ctx.c[0][0], tag);
    test_int(ctx.event, EcsOnAdd);
    ecs_os_zeromem(&ctx);

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e3);
    test_int(ctx.s[0][0], e1);
    test_int(ctx.c[0][0], tag);
    test_int(ctx.event, EcsOnAdd);
    ecs_os_zeromem(&ctx);

    ecs_delete(world, e3);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e3);
    test_int(ctx.s[0][0], e1);
    test_int(ctx.c[0][0], tag);
    test_int(ctx.event, EcsOnRemove);
    ecs_os_zeromem(&ctx);
    
    ecs_remove_id(world, e1, tag);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);
    test_int(ctx.s[0][0], e1);
    test_int(ctx.c[0][0], tag);
    test_int(ctx.event, EcsOnRemove);
    ecs_os_zeromem(&ctx);

    e3 = ecs_new(world);
    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));

    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_cache_test_2(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag_1 = ecs_new(world);
    ecs_entity_t tag_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    Probe ctx_1 = {0};
    Probe ctx_2 = {0};

    ecs_observer(world, {
        .query.terms = {{ tag_1, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_1
    });
    ecs_observer(world, {
        .query.terms = {{ tag_2, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_add_id(world, e1, tag_1);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e2, tag_2);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e3);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 1);
    test_int(ctx_2.count, 1);
    test_int(ctx_2.e[0], e3);
    test_int(ctx_2.s[0][0], e2);
    test_int(ctx_2.c[0][0], tag_2);
    test_int(ctx_2.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_2);

    ecs_fini(world);
}

void Observer_cache_test_3(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag_1 = ecs_new(world);
    ecs_entity_t tag_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    Probe ctx_1 = {0};
    Probe ctx_2 = {0};

    ecs_observer(world, {
        .query.terms = {{ tag_1, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_1
    });
    ecs_observer(world, {
        .query.terms = {{ tag_2, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_add_id(world, e1, tag_1);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e2, tag_1);
    ecs_add_id(world, e2, tag_2);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e3);
    test_int(ctx_1.s[0][0], e2);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 1);
    test_int(ctx_2.count, 1);
    test_int(ctx_2.e[0], e3);
    test_int(ctx_2.s[0][0], e2);
    test_int(ctx_2.c[0][0], tag_2);
    test_int(ctx_2.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_2);

    ecs_fini(world);
}

void Observer_cache_test_4(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag_0 = ecs_new(world);
    ecs_entity_t tag_1 = ecs_new(world);
    ecs_entity_t tag_2 = ecs_new(world);
    ecs_entity_t e0 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    Probe *ctx_0 = ecs_os_calloc_t(Probe);
    Probe *ctx_1 = ecs_os_calloc_t(Probe);
    Probe *ctx_2 = ecs_os_calloc_t(Probe);

    ecs_observer(world, {
        .query.terms = {{ tag_0, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = ctx_0
    });
    ecs_observer(world, {
        .query.terms = {{ tag_1, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = ctx_1
    });
    ecs_observer(world, {
        .query.terms = {{ tag_2, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = ctx_2
    });

    ecs_add_id(world, e0, tag_0);
    test_int(ctx_0->invoked, 0);
    test_int(ctx_1->invoked, 0);
    test_int(ctx_2->invoked, 0);

    ecs_add_id(world, e1, ecs_pair(EcsChildOf, e0));
    test_int(ctx_0->invoked, 1);
    test_int(ctx_0->count, 1);
    test_int(ctx_0->e[0], e1);
    test_int(ctx_0->s[0][0], e0);
    test_int(ctx_0->c[0][0], tag_0);
    test_int(ctx_0->event, EcsOnAdd);
    ecs_os_zeromem(ctx_0);
    test_int(ctx_1->invoked, 0);
    test_int(ctx_2->invoked, 0);

    ecs_add_id(world, e1, tag_1);
    test_int(ctx_0->invoked, 0);
    test_int(ctx_1->invoked, 0);
    test_int(ctx_2->invoked, 0);

    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    test_int(ctx_0->invoked, 1);
    test_int(ctx_0->count, 1);
    test_int(ctx_0->e[0], e2);
    test_int(ctx_0->s[0][0], e0);
    test_int(ctx_0->c[0][0], tag_0);
    test_int(ctx_0->event, EcsOnAdd);
    ecs_os_zeromem(ctx_0);
    test_int(ctx_1->invoked, 1);
    test_int(ctx_1->count, 1);
    test_int(ctx_1->e[0], e2);
    test_int(ctx_1->s[0][0], e1);
    test_int(ctx_1->c[0][0], tag_1);
    test_int(ctx_1->event, EcsOnAdd);
    ecs_os_zeromem(ctx_1);
    test_int(ctx_2->invoked, 0);

    ecs_add_id(world, e2, tag_1);
    ecs_add_id(world, e2, tag_2);
    test_int(ctx_0->invoked, 0);
    test_int(ctx_1->invoked, 0);
    test_int(ctx_2->invoked, 0);

    ecs_remove_id(world, e0, tag_0);
    test_int(ctx_0->invoked, 2);
    ecs_os_zeromem(ctx_0);
    test_int(ctx_1->invoked, 0);
    test_int(ctx_2->invoked, 0);

    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));
    test_int(ctx_0->invoked, 0);
    test_int(ctx_1->invoked, 1);
    test_int(ctx_1->count, 1);
    test_int(ctx_1->e[0], e3);
    test_int(ctx_1->s[0][0], e2);
    test_int(ctx_1->c[0][0], tag_1);
    test_int(ctx_1->event, EcsOnAdd);
    ecs_os_zeromem(ctx_1);
    test_int(ctx_2->invoked, 1);
    test_int(ctx_2->count, 1);
    test_int(ctx_2->e[0], e3);
    test_int(ctx_2->s[0][0], e2);
    test_int(ctx_2->c[0][0], tag_2);
    test_int(ctx_2->event, EcsOnAdd);
    ecs_os_zeromem(ctx_2);

    ecs_fini(world);

    ecs_os_free(ctx_0);
    ecs_os_free(ctx_1);
    ecs_os_free(ctx_2);
}

void Observer_cache_test_5(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag_0 = ecs_new(world);
    ecs_entity_t tag_1 = ecs_new(world);
    ecs_entity_t tag_2 = ecs_new(world);
    ecs_entity_t e0 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);
    ecs_entity_t e4 = ecs_new(world);

    Probe ctx_1 = {0};
    Probe ctx_2 = {0};

    ecs_observer(world, {
        .query.terms = {{ tag_1, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_1
    });
    ecs_observer(world, {
        .query.terms = {{ tag_2, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_add_id(world, e0, tag_0);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e1, ecs_pair(EcsChildOf, e0));
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e1, tag_1);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e2, tag_1);
    ecs_add_id(world, e2, tag_2);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_remove_id(world, e0, tag_0);
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e3);
    test_int(ctx_1.s[0][0], e2);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 1);
    test_int(ctx_2.count, 1);
    test_int(ctx_2.e[0], e3);
    test_int(ctx_2.s[0][0], e2);
    test_int(ctx_2.c[0][0], tag_2);
    test_int(ctx_2.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_2);

    ecs_add_id(world, e4, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e4);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);
    test_int(ctx_2.invoked, 0);

    ecs_fini(world);
}

void Observer_cache_test_6(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag_1 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    Probe ctx_1 = {0};
    ecs_observer(world, {
        .query.terms = {{ tag_1, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_1
    });

    ecs_add_id(world, e1, tag_1);
    test_int(ctx_1.invoked, 0);
    
    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);

    ecs_remove_id(world, e1, tag_1);
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnRemove);
    ecs_os_zeromem(&ctx_1);

    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 0);

    ecs_fini(world);
}

void Observer_cache_test_7(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t tag_1 = ecs_new(world);
    ecs_entity_t tag_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);

    Probe ctx_1 = {0};
    ecs_observer(world, {
        .query.terms = {{ tag_1, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx_1
    });

    ecs_add_id(world, e1, tag_1);
    ecs_add_id(world, e1, tag_2);
    test_int(ctx_1.invoked, 0);
    
    ecs_add_id(world, e2, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnAdd);
    ecs_os_zeromem(&ctx_1);

    ecs_remove_id(world, e1, tag_1);
    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_int(ctx_1.e[0], e2);
    test_int(ctx_1.s[0][0], e1);
    test_int(ctx_1.c[0][0], tag_1);
    test_int(ctx_1.event, EcsOnRemove);
    ecs_os_zeromem(&ctx_1);

    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e1));
    test_int(ctx_1.invoked, 0);

    ecs_fini(world);
}

void Observer_cache_test_8(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagB }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, TagA);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_new_w_pair(world, EcsChildOf, child);
    test_int(ctx.invoked, 0);

    ecs_add(world, parent, TagB);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], parent);
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][0], TagB);
    test_int(ctx.event, EcsOnAdd);

    ecs_fini(world);
}

void Observer_cache_test_9(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base_2, EcsIsA, base);
    ecs_set(world, base_2, Position, {20, 30});

    ecs_entity_t base_3 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base_3, EcsIsA, base);
    ecs_set(world, base_3, Position, {40, 50});

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base_2);
    ecs_add_pair(world, inst, EcsIsA, base_3);

    ecs_clear(world, base_2);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], inst);
    test_int(ctx.s[0][0], base_2);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.event, EcsOnRemove);

    ecs_os_zeromem(&ctx);

    ecs_clear(world, base_3);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], inst);
    test_int(ctx.s[0][0], base_3);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.event, EcsOnRemove);

    ecs_fini(world);
}

void Observer_cache_test_10(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t ns = ecs_new(world);
    ecs_add_id(world, ns, tag);

    ecs_entity_t foo_parent = ecs_new_w_pair(world, EcsChildOf, ns);
    ecs_entity_t foo = ecs_new_w_pair(world, EcsChildOf, foo_parent);
    ecs_entity_t bar = ecs_new(world);

    ecs_entity_t parent = ecs_new_w_id(world, foo);
    
    ecs_entity_t e1 = ecs_new(world);
    ecs_add_id(world, e1, foo);
    ecs_add_pair(world, e1, EcsChildOf, parent);
    ecs_add_id(world, e1, bar);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_id(world, e2, foo);
    ecs_add_pair(world, e2, EcsChildOf, parent);
    ecs_add_id(world, e2, bar);

    ecs_entity_t c1 = ecs_new(world);
    ecs_add_id(world, c1, foo);
    ecs_add_pair(world, c1, EcsChildOf, e1);

    ecs_entity_t c2 = ecs_new(world);
    ecs_add_id(world, c2, foo);
    ecs_add_pair(world, c2, EcsChildOf, e2);

    ecs_delete(world, ns);
    test_assert(!ecs_is_alive(world, ns));
    test_assert(!ecs_is_alive(world, foo));
    test_assert(!ecs_is_alive(world, foo_parent));
    test_assert(!ecs_has_id(world, parent, foo));
    test_assert(!ecs_has_id(world, e1, foo));
    test_assert(!ecs_has_id(world, e2, foo));
    test_assert(!ecs_has_id(world, c1, foo));
    test_assert(!ecs_has_id(world, c2, foo));

    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));
    test_assert(!ecs_is_alive(world, c1));
    test_assert(!ecs_is_alive(world, c2));

    ecs_fini(world);
}

void Observer_cache_test_11(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t ns = ecs_new(world);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, ns);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsDependsOn, e1);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, ns);
    ecs_add_id(world, e3, EcsModule);

    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, e3);
    ecs_add_pair(world, e4, EcsDependsOn, e2);

    ecs_add_id(world, e1, ecs_new(world));

    ecs_run_aperiodic(world, 0);

    test_assert(true); // ensure cache revalidation didn't assert

    ecs_fini(world);
}

void Observer_cache_test_12(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t t0 = ecs_new(world); 
    ecs_entity_t t1 = ecs_new(world); 
    ecs_entity_t t2 = ecs_new(world); 

    ecs_entity_t e0 = ecs_new(world); 
    ecs_add_id(world, e0, t0); 
    ecs_add_id(world, e0, t1); 
    ecs_add_id(world, e0, t2); 

    ecs_entity_t e1 = ecs_new(world); 
    ecs_add_id(world, e1, t0); 
    ecs_add_id(world, e1, t1); 
    ecs_add_id(world, e1, t2); 

    ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e0); 
    ecs_add_id(world, e3, t0); 

    ecs_entity_t e4 = ecs_new(world); 
    ecs_new_w_pair(world, EcsChildOf, e4); 
    ecs_remove_all(world, t1); 

    ecs_new_w_pair(world, EcsChildOf, e3); 

    ecs_run_aperiodic(world, 0);

    ecs_remove_all(world, t0); 

    test_assert(true); // ensure cache revalidation didn't assert

    ecs_fini(world);
}

void Observer_cache_test_13(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t t0 = ecs_new(world);
    ecs_entity_t e0 = ecs_new(world);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_id(world, e1, t0);
    ecs_add_id(world, e1, ecs_pair(EcsChildOf, e0));

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_id(world, e2, t0);

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_id(world, e3, ecs_pair(EcsChildOf, e2));

    ecs_delete_with(world, t0);
    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));
    test_assert(!ecs_is_alive(world, e3));

    ecs_entity_t e4 = ecs_new(world);
    test_expect_abort();
    ecs_add_id(world, e4, ecs_pair(EcsChildOf, e2));
}

void Observer_cache_test_14(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    {
        ecs_entity_t e0 = ecs_new(world);
        ecs_add(world, e0, Tag);

        ecs_entity_t e1 = ecs_new(world);
        ecs_add_pair(world, e1, EcsChildOf, e0);

        ecs_entity_t e2 = ecs_new(world);
        ecs_add_pair(world, e2, EcsChildOf, e1);

        ecs_delete_with(world, Tag);

        test_assert(!ecs_is_alive(world, e0));
        test_assert(!ecs_is_alive(world, e1));
        test_assert(!ecs_is_alive(world, e2));
    }

    {
        ecs_entity_t e0 = ecs_new(world);
        ecs_add(world, e0, Tag);

        ecs_entity_t e1 = ecs_new(world);
        ecs_add_pair(world, e1, EcsChildOf, e0);
        ecs_add(world, e1, Tag);

        ecs_entity_t e2 = ecs_new(world);
        ecs_add_pair(world, e2, EcsChildOf, e1);

        ecs_remove_all(world, Tag);

        test_assert(ecs_is_alive(world, e0));
        test_assert(ecs_is_alive(world, e1));
        test_assert(ecs_is_alive(world, e2));

        test_assert(!ecs_has(world, e0, Tag));
    }

    ecs_fini(world);
}

void Observer_cache_test_15(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_entity_t e0 = ecs_new(world);
    ecs_entity_t e1 = ecs_new(world);

    ecs_add_pair(world, e1, r, e0);
    ecs_add_pair(world, e0, EcsChildOf, e1);

    ecs_run_aperiodic(world, 0);

    ecs_delete(world, e1);

    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e0));
    test_assert(ecs_is_alive(world, r));

    ecs_fini(world);
}

static void Observer_w_run_aperiodic(ecs_iter_t *it) {
    test_int(it->count, 1);
    ecs_run_aperiodic(it->world, 0);
}

void Observer_cache_test_16(void) {
    ecs_world_t* world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ECS_OBSERVER(world, Observer_w_run_aperiodic, EcsOnAdd, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, p1);

    ecs_run_aperiodic(world, 0);
    
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, p1);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_add(world, e1, Foo);

    ecs_fini(world);
}

void Observer_cache_test_17(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t r = ecs_new(world);
    ecs_add_id(world, r, EcsTraversable);
    ecs_add_pair(world, r, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, {parent});

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, EcsOrderedChildren);
    ecs_add_pair(world, e, r, child);
    ecs_add_pair(world, e, EcsChildOf, parent);

    test_assert(true);

    ecs_fini(world);
}

static int Observer_a_invoked = 0;
static int Observer_b_invoked = 0;

static void Observer_a(ecs_iter_t *it) {
    Observer_a_invoked += it->count;
}

static void Observer_b(ecs_iter_t *it) {
    Observer_b_invoked += it->count;
}

void Observer_filter_observer_after_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = Tag }
        },
        .callback = Observer_a,
        .events = { EcsOnAdd }
    });

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = Tag, .inout = EcsInOutNone}
        },
        .callback = Observer_b,
        .events = { EcsOnAdd }
    });

    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_add(world, e, Position);

    test_int(Observer_a_invoked, 1);
    test_int(Observer_b_invoked, 1);

    ecs_fini(world);
}

void Observer_notify_after_defer_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t e1 = ecs_new(stage_1);
    ecs_set(stage_1, e1, Position, {10, 20});
    test_int(ctx.invoked, 0);
    ecs_set(stage_1, e1, Velocity, {1, 2});
    ecs_merge(stage_1);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);

    ecs_fini(world);
}

void Observer_notify_after_defer_batched_2_entities_in_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    test_int(ctx.invoked, 0);
    ecs_set(world, e1, Velocity, {1, 2});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);

    ecs_os_zeromem(&ctx);
    
    ecs_entity_t e2 = ecs_new(world);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e2, Position, {30, 40});
    ecs_set(stage_1, e2, Velocity, {3, 4});
    test_int(ctx.count, 0);
    ecs_merge(stage_1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);

    ecs_fini(world);
}

void Observer_notify_after_defer_batched_2_entities_in_table_w_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    test_int(ctx.invoked, 0);
    ecs_set(world, e1, Velocity, {1, 2});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e1);

    ecs_os_zeromem(&ctx);
    
    ecs_entity_t e2 = ecs_new(world);
    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsChildOf, e2);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, e2, Position, {30, 40});
    ecs_set(stage_1, e2, Velocity, {3, 4});
    test_int(ctx.count, 0);
    ecs_merge(stage_1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);

    ecs_fini(world);
}

static void AddVelocity(ecs_iter_t *it) {
    for (int i = 0; i < it->count; i ++) {
        ecs_add(it->stage, it->entities[i], Velocity);
        test_assert(!ecs_has(it->stage, it->entities[i], Velocity));
    }
}

void Observer_add_in_on_add_yield_existing(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
        },
        .callback = AddVelocity,
        .events = { EcsOnAdd },
        .yield_existing = true,
    });

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e1, Velocity));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Velocity));

    test_assert(ecs_has(world, e3, Position));
    test_assert(ecs_has(world, e3, Velocity));

    ecs_fini(world);
}

void Observer_add_in_on_add_yield_existing_multi(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_add(world, e1, Mass);
    ecs_add(world, e2, Mass);
    ecs_add(world, e3, Mass);

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Mass) },
        },
        .callback = AddVelocity,
        .events = { EcsOnAdd },
        .yield_existing = true,
    });

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e1, Mass));
    test_assert(ecs_has(world, e1, Velocity));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Mass));
    test_assert(ecs_has(world, e2, Velocity));

    test_assert(ecs_has(world, e3, Position));
    test_assert(ecs_has(world, e3, Mass));
    test_assert(ecs_has(world, e3, Velocity));

    ecs_fini(world);
}

void Observer_add_in_on_remove_yield_existing(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
        },
        .callback = AddVelocity,
        .events = { EcsOnRemove },
        .yield_existing = true,
    });

    test_assert(ecs_has(world, e1, Position));
    test_assert(!ecs_has(world, e1, Velocity));

    test_assert(ecs_has(world, e2, Position));
    test_assert(!ecs_has(world, e2, Velocity));

    test_assert(ecs_has(world, e3, Position));
    test_assert(!ecs_has(world, e3, Velocity));

    ecs_delete(world, o);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e1, Velocity));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Velocity));

    test_assert(ecs_has(world, e3, Position));
    test_assert(ecs_has(world, e3, Velocity));

    ecs_fini(world);
}

void Observer_add_in_on_remove_yield_existing_multi(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_add(world, e1, Mass);
    ecs_add(world, e2, Mass);
    ecs_add(world, e3, Mass);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Mass) },
        },
        .callback = AddVelocity,
        .events = { EcsOnRemove },
        .yield_existing = true,
    });

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e1, Mass));
    test_assert(!ecs_has(world, e1, Velocity));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Mass));
    test_assert(!ecs_has(world, e2, Velocity));

    test_assert(ecs_has(world, e3, Position));
    test_assert(ecs_has(world, e3, Mass));
    test_assert(!ecs_has(world, e3, Velocity));

    ecs_delete(world, o);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e1, Mass));
    test_assert(ecs_has(world, e1, Velocity));

    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e2, Mass));
    test_assert(ecs_has(world, e2, Velocity));

    test_assert(ecs_has(world, e3, Position));
    test_assert(ecs_has(world, e3, Mass));
    test_assert(ecs_has(world, e3, Velocity));

    ecs_fini(world);
}

void Observer_get_filter(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
    });

    const ecs_query_t *f = ecs_observer_get(world, o)->query;
    test_assert(f != NULL);
    test_int(f->term_count, 1);
    test_uint(ecs_id(Position), f->terms[0].id);
    
    ecs_fini(world);
}

void Observer_multi_observer_eval_count(void) {
    ecs_world_t* world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
    });

    const ecs_query_t *q = ecs_observer_get(world, o)->query;
    test_assert(q != NULL);
    test_int(q->eval_count, 0);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_int(q->eval_count, 0);

    ecs_add(world, e, Velocity);
    test_int(q->eval_count, 1);

    ecs_fini(world);
}

void Observer_ref_flag_term_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    
    ecs_entity_t s = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = s },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_set(world, s, Position, {10, 20});

    test_int(ctx.invoked, 1);
    // test_int(ctx.count, 0); // TODO
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], s);
    test_uint(ctx.ref_fields, (1llu << 0));
    test_uint(ctx.up_fields, 0);
    test_uint(ctx.row_fields, 0);

    ecs_fini(world);
}

void Observer_ref_flag_term_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};
    
    ecs_entity_t s = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = s },
            { .id = ecs_id(Velocity), .src.id = s }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_set(world, s, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, s, Velocity, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 0);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], s);
    test_uint(ctx.s[0][1], s);
    test_uint(ctx.ref_fields, (1llu << 0) | (1llu << 1));
    test_uint(ctx.up_fields, 0);
    test_uint(ctx.row_fields, 0);

    ecs_fini(world);
}

void Observer_forward_up_flag_term_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = EcsUp },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_set(world, s, Position, {10, 20});

    test_int(ctx.invoked, 0);

    ecs_new_w_pair(world, EcsChildOf, s);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], s);
    test_uint(ctx.ref_fields, 0);
    test_uint(ctx.up_fields, (1llu << 0));
    test_uint(ctx.row_fields, 0);

    ecs_fini(world);
}

void Observer_forward_up_flag_term_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = EcsUp },
            { .id = ecs_id(Velocity), .src.id = EcsUp },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_set(world, s, Position, {10, 20});
    ecs_set(world, s, Velocity, {1, 2});

    test_int(ctx.invoked, 0);

    ecs_new_w_pair(world, EcsChildOf, s);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], s);
    test_uint(ctx.ref_fields, 0);
    test_uint(ctx.up_fields, (1llu << 0) | (1llu << 1));
    test_uint(ctx.row_fields, 0);

    ecs_fini(world);
}

void Observer_propagate_up_flag_term_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = EcsUp },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_new_w_pair(world, EcsChildOf, s);
    test_int(ctx.invoked, 0);

    ecs_set(world, s, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], s);
    test_uint(ctx.ref_fields, 0);
    test_uint(ctx.up_fields, (1llu << 0));
    test_uint(ctx.row_fields, 0);

    ecs_fini(world);
}

void Observer_propagate_up_flag_term_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = EcsUp },
            { .id = ecs_id(Velocity), .src.id = EcsUp },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_new_w_pair(world, EcsChildOf, s);
    test_int(ctx.invoked, 0);

    ecs_set(world, s, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, s, Velocity, {1, 2});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], s);
    test_uint(ctx.ref_fields, 0);
    test_uint(ctx.up_fields, (1llu << 0) | (1llu << 1));
    test_uint(ctx.row_fields, 0);

    ecs_fini(world);
}

void Observer_row_flag_term_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_set(world, s, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.ref_fields, (1llu << 0));
    test_uint(ctx.up_fields, 0);
    test_uint(ctx.row_fields, (1llu << 0));

    ecs_fini(world);
}

void Observer_row_flag_term_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    
    ecs_add_id(world, ecs_id(Position), EcsSparse);
    ecs_add_id(world, ecs_id(Velocity), EcsSparse);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Velocity) },
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);

    ecs_set(world, s, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, s, Velocity, {1, 2});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.ref_fields, (1llu << 0) | (1llu << 1));
    test_uint(ctx.up_fields, 0);
    test_uint(ctx.row_fields, (1llu << 0) | (1llu << 1));

    ecs_fini(world);
}

void Observer_not_term_w_cached_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = Foo },
            { .id = Bar, .oper = EcsNot }
        },
        .query.cache_kind = EcsQueryCacheAuto,
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 1);

    ecs_add(world, e, Bar);
    test_int(ctx.invoked, 1);

    ecs_remove(world, e, Bar);
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[1], e);

    ecs_fini(world);
}

void Observer_ref_fields_after_observer_w_fixed_source(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);

    static Probe ctx_1 = {0}, ctx_fixed = {0}, ctx_2 = {0};

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx_1
    });

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = e }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx_fixed
    });

    ecs_observer(world, {
        .query.terms = {{ Bar }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add(stage, e, Foo);
    ecs_add(stage, e, Bar);
    ecs_merge(stage);

    test_int(ctx_1.invoked, 1);
    test_uint(ctx_1.ref_fields, 0);

    test_int(ctx_fixed.invoked, 1);
    test_uint(ctx_fixed.s[0][0], e);
    test_uint(ctx_fixed.ref_fields, 1);

    test_int(ctx_2.invoked, 1);
    test_uint(ctx_2.s[0][0], 0);
    test_uint(ctx_2.ref_fields, 0);

    ecs_fini(world);
}

void Observer_on_add_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_add(world, s, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_on_remove_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional }
        },
        .callback = Observer,
        .events = { EcsOnRemove },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    ecs_add(world, s, Position);
    test_int(ctx.invoked, 0);

    ecs_remove(world, s, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_on_add_multi_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional },
            { .id = ecs_id(Velocity) }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    
    ecs_add(world, s, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_add(world, s, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_on_remove_multi_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional },
            { .id = ecs_id(Velocity) }
        },
        .callback = Observer,
        .events = { EcsOnRemove },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    
    ecs_add(world, s, Velocity);
    ecs_add(world, s, Position);
    test_int(ctx.invoked, 0);

    ecs_remove(world, s, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, s, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_on_add_multi_only_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional },
            { .id = ecs_id(Velocity), .oper = EcsOptional }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);
    
    ecs_add(world, s, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_add(world, s, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

static void Observer_only_optional_position(ecs_iter_t *it) {
    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    (*(int32_t*)it->ctx) ++;
}

void Observer_on_add_only_optional_w_other_component(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    int32_t invoked = 0;

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional },
            { .id = ecs_id(Velocity), .oper = EcsOptional }
        },
        .events = { EcsOnAdd },
        .callback = Observer_only_optional_position,
        .ctx = &invoked
    });

    ecs_add(world, e, Velocity);
    test_int(invoked, 1);

    ecs_fini(world);
}

void Observer_on_add_only_optional_w_fixed_source_first(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t src = ecs_new_w(world, Position);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional, .src.id = src },
            { .id = ecs_id(Velocity), .oper = EcsOptional }
        },
        .callback = Observer,
        .events = { EcsOnAdd },
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_os_zeromem(&ctx);

    ecs_add(world, e, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], src);
    test_uint(ctx.s[0][1], 0);

    ecs_fini(world);
}

void Observer_on_remove_multi_only_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .oper = EcsOptional },
            { .id = ecs_id(Velocity), .oper = EcsOptional  }
        },
        .callback = Observer,
        .events = { EcsOnRemove },
        .ctx = &ctx
    });

    ecs_entity_t s = ecs_new(world);

    ecs_add(world, s, Velocity);
    ecs_add(world, s, Position);
    test_int(ctx.invoked, 0);

    ecs_remove(world, s, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, s, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_on_add_multi_observers_w_prefab_instance(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    Probe ctx = {0};

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_add(world, prefab, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Mass) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = Observer
    });


    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_isa(prefab) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, prefab);
    ecs_add(world, child, Velocity);
    ecs_add(world, child, Mass);
    ecs_set_name(world, child, "child");
    test_int(ctx.invoked, 0);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    test_assert(ecs_has(world, inst, Position));
    ecs_entity_t inst_child = ecs_lookup_from(world, inst, "child");
    test_assert(inst_child != 0);
    test_assert(ecs_has(world, inst_child, Velocity));
    test_assert(ecs_has(world, inst_child, Mass));

    ecs_fini(world);
}

void Observer_on_add_overlapping_multi_observers_w_prefab_instance(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t prefab = ecs_new_w_id(world, EcsPrefab);
    ecs_add(world, prefab, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = Observer
    });


    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_isa(prefab) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, prefab);
    ecs_add(world, child, Velocity);
    ecs_add(world, child, Position);
    ecs_set_name(world, child, "child");
    test_int(ctx.invoked, 0);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], 0);

    test_assert(ecs_has(world, inst, Position));
    ecs_entity_t inst_child = ecs_lookup_from(world, inst, "child");
    test_assert(inst_child != 0);
    test_assert(ecs_has(world, inst_child, Velocity));
    test_assert(ecs_has(world, inst_child, Position));

    ecs_fini(world);
}

void Observer_mask_propagated_component_after_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer_w_field,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new_w(world, Position);
    ecs_entity_t parent = ecs_new_w(world, Position);

    test_int(ctx.invoked, 0);

    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add(world, child, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], child);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], parent);
    test_uint(ctx.s[0][1], 0);

    ecs_os_zeromem(&ctx);

    ecs_add_pair(world, parent, EcsChildOf, root);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], parent);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.s[0][0], root);
    test_uint(ctx.s[0][1], 0);

    ecs_fini(world);
}

static ECS_DECLARE(Bar);

static void add_bar(ecs_iter_t *it) {
    test_int(it->count, 1);
    ecs_add(it->stage, it->entities[0], Bar);
}

void Observer_2_up_terms_w_batched_add(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_id(world, RelA, EcsTraversable);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_id(world, RelB, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG_DEFINE(world, Bar);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = add_bar
    });

    ecs_observer(world, {
        .query.terms = {
            { Bar, .src.id = EcsUp, .trav = RelA },
            { Bar, .src.id = EcsUp, .trav = RelB }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });
    
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e1 = ecs_new(stage_1);
    ecs_add(stage_1, e1, Foo);

    ecs_entity_t e2 = ecs_new(stage_1);
    ecs_add_pair(stage_1, e2, RelA, e1);
    ecs_add_pair(stage_1, e2, RelB, e1);

    test_int(ctx.invoked, 0);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.e[0], e2);

    test_int(ctx.s[0][0], e1);
    test_int(ctx.s[0][1], e1);


    ecs_fini(world);
}

void Observer_on_table_create(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnTableCreate },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w(world, Foo);

    test_int(ctx.invoked, 1);

    ecs_add(world, e, Bar);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_on_table_create_is_deferred(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnTableCreate },
        .callback = Observer_is_deferred,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w(world, Foo);

    test_int(ctx.invoked, 1);

    ecs_add(world, e, Bar);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_on_table_create_is_deferred_batched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnTableCreate },
        .callback = Observer_is_deferred,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);

    ecs_entity_t e = ecs_new_w(stage_1, Foo);

    test_int(ctx.invoked, 0);

    ecs_add(stage_1, e, Bar);

    test_int(ctx.invoked, 0);

    ecs_merge(stage_1);

    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_2_children_w_deferred_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = Observer_w_field,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], p);
    test_uint(ctx.s[0][0], 0);
    ecs_os_zeromem(&ctx);

    {
        ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_entity_t e = ecs_new(stage_1);
        ecs_add_pair(stage_1, e, EcsChildOf, p);
        ecs_set(stage_1, e, Position, {20, 30});
        test_int(ctx.invoked, 0);
        ecs_merge(stage_1);

        test_int(ctx.invoked, 1);
        test_int(ctx.count, 1);
        test_int(ctx.system, o);
        test_int(ctx.event, EcsOnAdd);
        test_uint(ctx.e[0], e);
        test_uint(ctx.s[0][0], 0);
        ecs_os_zeromem(&ctx);
    }

    {
        ecs_world_t *stage_2 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
        ecs_entity_t e = ecs_new(stage_2);
        ecs_add_pair(stage_2, e, EcsChildOf, p);
        ecs_set(stage_2, e, Position, {30, 40});
        test_int(ctx.invoked, 0);
        ecs_merge(stage_2);

        test_int(ctx.invoked, 1);
        test_int(ctx.count, 1);
        test_int(ctx.system, o);
        test_int(ctx.event, EcsOnAdd);
        test_uint(ctx.e[0], e);
        test_uint(ctx.s[0][0], 0);
        ecs_os_zeromem(&ctx);
    }

    ecs_fini(world);
}

void Observer_on_add_on_set_w_not_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .oper = EcsNot }},
        .events = { EcsOnAdd, EcsOnSet },
        .callback = Observer_w_value_1,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_on_add_on_set_w_not_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity), .oper = EcsNot }},
        .events = { EcsOnAdd, EcsOnSet },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Position);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_add(world, e, Velocity);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {20, 30});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_observer_w_vars(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Rel);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.expr = "Tag, Tag($o), (Rel, $o)",
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);

    ecs_add(world, a, Tag);
    ecs_add(world, b, Tag);
    test_int(ctx.invoked, 0);

    ecs_add_pair(world, a, Rel, b);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], a);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.s[0][1], b);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_observer_w_invalid_expr(void) {
    ecs_world_t *world = ecs_mini();

    ecs_log_set_level(-4);

    ecs_entity_t o = ecs_observer(world, {
        .query.expr = "Blah",
        .events = {EcsOnAdd},
        .callback = Observer
    });

    test_assert(o == 0);

    ecs_fini(world);
}

void Observer_create_observer_before_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_pair(Rel, EcsWildcard) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);

    ecs_delete(world, o);

    ecs_delete(world, Rel);

    test_assert(!ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Observer_create_observer_after_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_pair(Rel, EcsWildcard) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_delete(world, o);

    ecs_delete(world, Rel);

    test_assert(!ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Observer_create_trivial_component_observer_before_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);

    ecs_delete(world, o);

    ecs_delete(world, ecs_id(Position));

    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Observer_create_trivial_component_observer_after_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_delete(world, o);

    ecs_delete(world, ecs_id(Position));

    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

void Observer_create_trivial_pair_observer_before_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);

    ecs_delete(world, o);

    ecs_delete(world, Rel);

    test_assert(!ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Observer_create_trivial_pair_observer_after_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_pair(Rel, Tgt) }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_delete(world, o);

    ecs_delete(world, Rel);

    test_assert(!ecs_has_pair(world, e, Rel, Tgt));

    ecs_fini(world);
}

void Observer_create_multi_observer_before_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity) },
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);

    ecs_delete(world, o);

    ecs_delete(world, ecs_id(Position));
    ecs_delete(world, ecs_id(Velocity));

    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

void Observer_create_multi_observer_after_in_use_w_delete_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity) },
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    test_int(ctx.invoked, 0);

    ecs_delete(world, o);

    ecs_delete(world, ecs_id(Position));
    ecs_delete(world, ecs_id(Velocity));

    test_assert(!ecs_has(world, e, Position));
    test_assert(!ecs_has(world, e, Velocity));

    ecs_fini(world);
}

static int override_on_add = 0;
static int override_on_set = 0;

static void OverrideOnAdd(ecs_iter_t *it) {
    test_assert(override_on_set == 0);
    override_on_add ++;
}

static void OverrideOnSet(ecs_iter_t *it) {
    test_assert(override_on_add == 1);
    override_on_set ++;

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

static void OverrideOnSetTwo(ecs_iter_t *it) {
    test_assert(override_on_add == 2);
    override_on_set ++;

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    Velocity *v = ecs_field(it, Velocity, 1);
    test_assert(p != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Observer_on_set_override_after_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
        },
        .events = { EcsOnAdd },
        .callback = OverrideOnAdd
    });

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
        },
        .events = { EcsOnSet },
        .callback = OverrideOnSet
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(ecs_owns(world, i, Position));
    {
        const Position *p = ecs_get(world, i, Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_int(override_on_add, 1);
    test_int(override_on_set, 1);

    ecs_fini(world);
}

void Observer_on_set_two_overrides_after_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
        },
        .events = { EcsOnAdd },
        .callback = OverrideOnAdd
    });

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Velocity) },
        },
        .events = { EcsOnAdd },
        .callback = OverrideOnAdd
    });

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity) },
        },
        .events = { EcsOnSet },
        .callback = OverrideOnSetTwo
    });

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Position, {10, 20});
    ecs_set(world, p, Velocity, {1, 2});

    ecs_entity_t i = ecs_new_w_pair(world, EcsIsA, p);
    test_assert(ecs_owns(world, i, Position));
    {
        const Position *p = ecs_get(world, i, Position);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_assert(ecs_owns(world, i, Velocity));
    {
        const Velocity *v = ecs_get(world, i, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1); test_int(v->y, 2);
    }
    
    test_int(override_on_add, 2);
    test_int(override_on_set, 1);

    ecs_fini(world);
}

static int is_set_invoked = 0;

void IsSetObserver(ecs_iter_t *it) {
    test_assert(it->field_count > 0);
    for (int i = 0; i < it->field_count; i ++) {
        test_assert(ecs_field_is_set(it, i));
        is_set_invoked ++;
    }
}

void Observer_1_term_on_add_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver
    });

    ecs_new_w(world, Foo);

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_on_remove_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Foo);

    test_int(is_set_invoked, 0);

    ecs_remove(world, e, Foo);

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_on_set_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_set(world, e, Position, {10, 20});

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_on_add_is_set_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver
    });

    ecs_new_w(world, Position);

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_on_remove_is_set_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnRemove },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_remove(world, e, Position);

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_2_terms_on_add_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_observer(world, {
        .query.terms = {{ Foo }, { Bar }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Foo);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Bar);

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_on_remove_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_observer(world, {
        .query.terms = {{ Foo }, { Bar }},
        .events = { EcsOnRemove },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Foo);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Bar);

    test_int(is_set_invoked, 0);

    ecs_remove(world, e, Bar);

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_on_set_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Velocity);

    test_int(is_set_invoked, 0);

    ecs_set(world, e, Position, {10, 20});

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_on_add_is_set_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Velocity);

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_on_remove_is_set_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = IsSetObserver
    });

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Velocity);

    test_int(is_set_invoked, 0);

    ecs_remove(world, e, Velocity);

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_1_term_on_add_yield_existing_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_new_w(world, Foo);

    test_int(is_set_invoked, 0);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver,
        .yield_existing = true
    });

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_on_add_yield_existing_is_set_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver,
        .yield_existing = true
    });

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_1_term_on_set_yield_existing_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_new_w(world, Foo);

    test_int(is_set_invoked, 0);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnSet },
        .callback = IsSetObserver,
        .yield_existing = true
    });

    test_int(is_set_invoked, 1);

    ecs_fini(world);
}

void Observer_2_terms_on_add_yield_existing_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new_w(world, Foo);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Bar);

    test_int(is_set_invoked, 0);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Foo) }, { ecs_id(Bar) }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver,
        .yield_existing = true
    });

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_on_add_yield_existing_is_set_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Velocity);

    test_int(is_set_invoked, 0);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = IsSetObserver,
        .yield_existing = true
    });

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

void Observer_2_terms_on_set_yield_existing_is_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);

    test_int(is_set_invoked, 0);

    ecs_add(world, e, Velocity);

    test_int(is_set_invoked, 0);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = IsSetObserver,
        .yield_existing = true
    });

    test_int(is_set_invoked, 2);

    ecs_fini(world);
}

static int is_singleton_observer_invoked = 0;

static void SingletonObserver(ecs_iter_t *it) {
    test_uint(ecs_field_src(it, 0), ecs_id(Position));
    test_uint(ecs_field_src(it, 1), ecs_id(Velocity));
    test_int(it->count, 0);

    Position *p = ecs_field(it, Position, 0);
    Velocity *v = ecs_field(it, Velocity, 1);
    test_assert(p != NULL);
    test_assert(v != NULL);

    is_singleton_observer_invoked ++;
}

static void SingletonObserver_w_value(ecs_iter_t *it) {
    test_uint(ecs_field_src(it, 0), ecs_id(Position));
    test_uint(ecs_field_src(it, 1), ecs_id(Velocity));
    test_int(it->count, 0);

    Position *p = ecs_field(it, Position, 0);
    Velocity *v = ecs_field(it, Velocity, 1);
    test_assert(p != NULL);
    test_assert(v != NULL);

    test_int(p->x, 10);
    test_int(p->y, 20);
    test_int(v->x, 1);
    test_int(v->y, 2);
    is_singleton_observer_invoked ++;
}

static void SingletonSetComponentNamedEntityObserver(ecs_iter_t *it) {
    test_int(it->count, 0);

    ReproMySingletonComponent *c1 = ecs_field(it, ReproMySingletonComponent, 0);
    test_assert(c1 != NULL);

    ecs_entity_t a = ecs_entity(it->stage, { .name = "A" });
    ecs_set(it->stage, a, ReproMyComponent, { c1->v });
}

void Observer_2_singleton_terms_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSingleton);
    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = SingletonObserver
    });

    test_int(is_singleton_observer_invoked, 0);

    ecs_singleton_set(world, Position, {10, 20});

    test_int(is_singleton_observer_invoked, 0);

    ecs_singleton_set(world, Velocity, {1, 2});

    test_int(is_singleton_observer_invoked, 1);

    ecs_fini(world);
}

void Observer_2_singleton_terms_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSingleton);
    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_singleton_set(world, Position, {10, 20});
    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = SingletonObserver_w_value
    });

    ecs_singleton_remove(world, Position);

    test_int(is_singleton_observer_invoked, 1);

    ecs_singleton_remove(world, Velocity);

    test_int(is_singleton_observer_invoked, 1);

    ecs_fini(world);
}

void Observer_2_singleton_terms_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSingleton);
    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = SingletonObserver_w_value
    });

    test_int(is_singleton_observer_invoked, 0);

    ecs_singleton_set(world, Position, {10, 20});

    test_int(is_singleton_observer_invoked, 0);

    ecs_singleton_set(world, Velocity, {1, 2});

    test_int(is_singleton_observer_invoked, 1);

    ecs_fini(world);
}

void Observer_yield_existing_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_new_w(world, Tag);
    ecs_new_w(world, Tag);
    ecs_new_w(world, Tag);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    ecs_fini(world);

    test_assert(true);
}

void Observer_yield_existing_on_remove_singleton(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Singleton);

    ecs_add_id(world, Singleton, EcsSingleton);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Singleton }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    ecs_fini(world);

    test_assert(true);
}

void Observer_yield_existing_on_remove_static_source(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);

    Probe ctx = {0};
    ecs_observer_init(world, &(ecs_observer_desc_t){
        .query.terms = {{ Tag, .src.id = e }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    ecs_fini(world);

    test_assert(true);
}

void Observer_yield_existing_on_remove_deleted_static_source(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = e }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    ecs_delete(world, e);
    test_int(ctx.invoked, 1);

    ecs_delete(world, o);
    test_assert(!ecs_is_alive(world, o));
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_on_set_singleton_set_component_named_entity(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, ReproMyComponent);
    ECS_COMPONENT_DEFINE(world, ReproMySingletonComponent);

    ecs_add_id(world, ecs_id(ReproMySingletonComponent), EcsSingleton);

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(ReproMySingletonComponent) },
            { ecs_id(ReproMySingletonComponent), .src.id = EcsIsEntity, .inout = EcsOut }
        },
        .events = { EcsOnSet },
        .callback = SingletonSetComponentNamedEntityObserver
    });

    ecs_singleton_set(world, ReproMySingletonComponent, {1});

    ecs_entity_t a = ecs_lookup(world, "A");
    test_assert(a != 0);

    const ReproMyComponent *c = ecs_get(world, a, ReproMyComponent);
    test_assert(c != NULL);
    test_int(c->v, 1);

    ecs_fini(world);
}

void Observer_on_add_this_w_singleton_set_after_this(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_singleton_set(world, Velocity, {1, 2});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, ecs_id(Velocity));
    test_int(ctx.term_count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_on_add_this_w_singleton_set_before_this(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_singleton_set(world, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, ecs_id(Position));
    test_int(ctx.term_count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], ecs_id(Velocity));

    ecs_fini(world);
}

void Observer_on_add_this_w_fixed_src_set_after_this(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_entity_t src = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity), .src.id = src }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_set(world, src, Velocity, {1, 2});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.event_id, ecs_id(Velocity));
    test_int(ctx.term_count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], src);

    ecs_fini(world);
}

void Observer_on_add_this_w_fixed_src_batched(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new(world);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA }, { TagB, .src.id = e2 }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_readonly_begin(world, false);
    ecs_add(stage, e2, TagA);
    ecs_add(stage, e2, TagB);
    test_int(ctx.invoked, 0);
    ecs_readonly_end(world);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[0], e1);
    test_uint(ctx.e[1], e2);

    ecs_fini(world);
}

void Observer_on_set_this_w_singleton_set_after_2_entities(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);
    ECS_TAG(world, Tag);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});
    ecs_add(world, e2, Tag);
    test_int(ctx.invoked, 0);

    ecs_singleton_set(world, Velocity, {1, 2});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_int(ctx.event_id, ecs_id(Velocity));
    test_int(ctx.term_count, 2);
    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], ecs_id(Velocity));
    test_int(ctx.c[1][0], ecs_id(Position));
    test_int(ctx.s[1][0], 0);
    test_int(ctx.c[1][1], ecs_id(Velocity));
    test_int(ctx.s[1][1], ecs_id(Velocity));

    ecs_os_zeromem(&ctx);

    ecs_singleton_set(world, Velocity, {3, 4});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.e[0], e1);
    test_int(ctx.e[1], e2);

    ecs_fini(world);
}

void Observer_on_remove_this_w_singleton_remove_singleton(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_singleton_set(world, Velocity, {1, 2});
    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_singleton_remove(world, Velocity);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_int(ctx.event_id, ecs_id(Velocity));
    test_int(ctx.term_count, 2);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], ecs_id(Position));
    test_int(ctx.s[0][0], 0);
    test_int(ctx.c[0][1], ecs_id(Velocity));
    test_int(ctx.s[0][1], ecs_id(Velocity));

    ecs_os_zeromem(&ctx);
    ecs_remove(world, e, Position);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_1_term_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));

    ecs_fini(world);
}

void Observer_2_terms_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    
    test_int(is_size_observer_invoked, 0);

    ecs_set(world, e, Velocity, {10, 20});

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, sizeof(Velocity));

    ecs_fini(world);
}

void Observer_1_up_term_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    test_int(is_size_observer_invoked, 0);

    ecs_new_w_pair(world, EcsChildOf, p);
    test_int(is_size_observer_invoked, 0);

    ecs_set(world, p, Position, {10, 20});
    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));

    ecs_fini(world);
}

void Observer_2_up_terms_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }, { ecs_id(Velocity), .src.id = EcsUp }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_set(world, p, Velocity, {1, 2});
    test_int(is_size_observer_invoked, 0);

    ecs_new_w_pair(world, EcsChildOf, p);
    test_int(is_size_observer_invoked, 0);

    ecs_set(world, p, Position, {10, 20});
    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, sizeof(Velocity));

    ecs_fini(world);
}

void Observer_1_fixed_src_term_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    ecs_singleton_set(world, Position, {10, 20});

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));

    ecs_fini(world);
}

void Observer_2_fixed_src_terms_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = ecs_id(Position) }, { ecs_id(Velocity), .src.id = ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_singleton_set(world, Position, {10, 20});
    
    test_int(is_size_observer_invoked, 0);

    ecs_singleton_set(world, Velocity, {10, 20});

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, sizeof(Velocity));

    ecs_fini(world);
}

void Observer_1_singleton_term_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSingleton);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    ecs_singleton_set(world, Position, {10, 20});

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));

    ecs_fini(world);
}

void Observer_2_singleton_terms_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);
    
    ecs_add_id(world, ecs_id(Position), EcsSingleton);
    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_singleton_set(world, Position, {10, 20});
    
    test_int(is_size_observer_invoked, 0);

    ecs_singleton_set(world, Velocity, {10, 20});

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_1, sizeof(Velocity));

    ecs_fini(world);
}

int is_on_set_position_invoked = 0;
int is_on_set_mass_invoked = 0;
int is_on_set_position_mass_invoked = 0;

static void on_set_position(ecs_iter_t *it) {
    test_int(sizeof(Position), ecs_field_size(it, 0));
    is_on_set_position_invoked ++;
}

static void on_set_mass(ecs_iter_t *it) {
    test_int(sizeof(Mass), ecs_field_size(it, 0));
    is_on_set_mass_invoked ++;
}

void Observer_1_on_set_overridden_term_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_set(world, p, Mass, {1});

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = on_set_position
    });

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Mass) }},
        .events = { EcsOnSet },
        .callback = on_set_mass
    });

    ecs_new_w_pair(world, EcsIsA, p);
    test_int(is_on_set_position_invoked, 1);
    test_int(is_on_set_mass_invoked, 1);

    ecs_fini(world);
}

static void on_set_position_mass(ecs_iter_t *it) {
    test_int(sizeof(Position), ecs_field_size(it, 0));
    test_int(sizeof(Mass), ecs_field_size(it, 1));
    is_on_set_position_mass_invoked ++;
}

void Observer_2_on_set_overridden_terms_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_set(world, p, Mass, {1});

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }, { ecs_id(Mass) }},
        .events = { EcsOnSet },
        .callback = on_set_position_mass
    });

    ecs_new_w_pair(world, EcsIsA, p);
    test_int(is_on_set_position_mass_invoked, 1);

    ecs_fini(world);
}

void Observer_1_on_set_after_remove_overridden_term_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_set_override(world, p, Position, {10, 20});
    ecs_set_override(world, p, Mass, {1});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, p);

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = on_set_position
    });

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Mass) }},
        .events = { EcsOnSet },
        .callback = on_set_mass
    });

    ecs_remove(world, e, Position);
    test_int(is_on_set_position_invoked, 1);

    ecs_remove(world, e, Mass);
    test_int(is_on_set_mass_invoked, 1);

    ecs_fini(world);
}

void Observer_2_on_set_after_remove_overridden_terms_field_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_set_override(world, p, Position, {10, 20});
    ecs_set_override(world, p, Mass, {1});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, p);

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }, { ecs_id(Mass) }},
        .events = { EcsOnSet },
        .callback = on_set_position_mass
    });

    ecs_remove(world, e, Position);
    test_int(is_on_set_position_mass_invoked, 1);

    ecs_remove(world, e, Mass);
    test_int(is_on_set_position_mass_invoked, 2);

    ecs_fini(world);
}

void Observer_1_on_set_after_remove_overridden_term_field_size_defer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_set_override(world, p, Position, {10, 20});
    ecs_set_override(world, p, Mass, {1});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, p);

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = on_set_position
    });

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Mass) }},
        .events = { EcsOnSet },
        .callback = on_set_mass
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    ecs_remove(stage_1, e, Mass);

    test_int(is_on_set_position_invoked, 0);
    test_int(is_on_set_mass_invoked, 0);
    ecs_merge(stage_1);

    test_int(is_on_set_position_invoked, 1);
    test_int(is_on_set_mass_invoked, 1);

    ecs_fini(world);
}

void Observer_2_on_set_after_remove_overridden_terms_field_size_defer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_set_override(world, p, Position, {10, 20});
    ecs_set_override(world, p, Mass, {1});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, p);

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }, { ecs_id(Mass) }},
        .events = { EcsOnSet },
        .callback = on_set_position_mass
    });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, e, Position);
    ecs_remove(stage_1, e, Mass);

    test_int(is_on_set_position_mass_invoked, 0);
    ecs_merge(stage_1);

    test_assert(is_on_set_position_mass_invoked >= 1);

    ecs_fini(world);
}

int is_on_add_position_invoked = 0;
int is_on_add_foo_invoked = 0;
int is_on_add_position_foo_invoked = 0;

static void on_add_position(ecs_iter_t *it) {
    test_int(sizeof(Position), ecs_field_size(it, 0));
    is_on_add_position_invoked ++;
}

static void on_add_foo(ecs_iter_t *it) {
    test_int(0, ecs_field_size(it, 0));
    is_on_add_foo_invoked ++;
}

void Observer_1_term_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Foo);

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, 0);

    ecs_fini(world);
}

void Observer_2_terms_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Foo }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    
    test_int(is_size_observer_invoked, 0);

    ecs_add(world, e, Foo);

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, 0);

    ecs_fini(world);
}

void Observer_1_up_term_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t p = ecs_new(world);
    test_int(is_size_observer_invoked, 0);

    ecs_new_w_pair(world, EcsChildOf, p);
    test_int(is_size_observer_invoked, 0);

    ecs_add(world, p, Foo);
    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, 0);

    ecs_fini(world);
}

void Observer_2_up_terms_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo, .src.id = EcsUp }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_add(world, p, Foo);
    test_int(is_size_observer_invoked, 0);

    ecs_new_w_pair(world, EcsChildOf, p);
    test_int(is_size_observer_invoked, 1); // invoked because Foo term reacts to OnAdd
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, 0);

    ecs_fini(world);
}

void Observer_1_fixed_src_term_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = Foo }},
        .events = { EcsOnAdd },
        .callback = Observer_w_size
    });

    ecs_singleton_add(world, Foo);

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, 0);

    ecs_fini(world);
}

void Observer_2_fixed_src_terms_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = ecs_id(Position) }, { Foo, .src.id = Foo }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_singleton_set(world, Position, {10, 20});
    
    test_int(is_size_observer_invoked, 0);

    ecs_singleton_add(world, Foo);

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, 0);

    ecs_fini(world);
}

void Observer_1_singleton_term_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSingleton);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = Observer_w_size
    });

    ecs_singleton_add(world, Foo);

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, 0);

    ecs_fini(world);
}

void Observer_2_singleton_terms_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Foo);
    
    ecs_add_id(world, ecs_id(Position), EcsSingleton);
    ecs_add_id(world, Foo, EcsSingleton);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Foo }},
        .events = { EcsOnSet },
        .callback = Observer_w_size
    });

    test_int(is_size_observer_invoked, 0);

    ecs_singleton_set(world, Position, {10, 20});
    
    test_int(is_size_observer_invoked, 0);

    ecs_singleton_add(world, Foo);

    test_int(is_size_observer_invoked, 1);
    test_int(size_observer_field_1, sizeof(Position));
    test_int(size_observer_field_2, 0);

    ecs_fini(world);
}

void Observer_1_on_set_overridden_term_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_add(world, p, Foo);

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = on_add_position
    });

    ecs_observer(world, {
        .query.terms =  {{ Foo }},
        .events = { EcsOnAdd },
        .callback = on_add_foo
    });

    ecs_new_w_pair(world, EcsIsA, p);
    test_int(is_on_add_position_invoked, 1);
    test_int(is_on_add_foo_invoked, 1);

    ecs_fini(world);
}

static void on_add_position_foo(ecs_iter_t *it) {
    test_int(sizeof(Position), ecs_field_size(it, 0));
    test_int(0, ecs_field_size(it, 1));
    is_on_add_position_foo_invoked ++;
}

void Observer_2_on_set_overridden_terms_field_size_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_add(world, p, Foo);

    ecs_observer(world, {
        .query.terms =  {{ ecs_id(Position) }, { Foo }},
        .events = { EcsOnAdd },
        .callback = on_add_position_foo
    });

    ecs_new_w_pair(world, EcsIsA, p);
    test_int(is_on_add_position_foo_invoked, 1);

    ecs_fini(world);
}

static void register_observer(ecs_iter_t *it) {
    for (int i = 0; i < 10; i ++) {
        ecs_observer(it->stage, {
            .query.terms = {{ ecs_id(Position) }},
            .events = { EcsOnAdd },
            .callback = Dummy
        });
    }
}

void Observer_create_observer_in_observer(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    for (int i = 0; i < 10; i ++) {
        ecs_observer(world, {
            .query.terms = {{ ecs_id(Position) }},
            .events = { EcsOnAdd },
            .callback = register_observer
        });
    }

    test_expect_abort();
    ecs_new_w(world, Position);

    ecs_fini(world);
}

void Observer_on_add_childof_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent_a) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_on_add_childof_w_parent_component_observer_after_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_insert(world, ecs_value(EcsParent, {parent_a}));

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent_a) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_on_add_childof_wildcard_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsWildcard) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_b));

    ecs_fini(world);
}

void Observer_on_add_childof_any_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsAny) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    // test_uint(ctx.c[0][0], ecs_childof(EcsWildcard)); TODO

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    // test_uint(ctx.c[0][0], ecs_childof(EcsWildcard)); TODO

    ecs_fini(world);
}

void Observer_on_remove_childof_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent_a) }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, EcsParent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));

    ecs_fini(world);
}

void Observer_on_add_childof_w_parent_component_multi_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent_a) }, { Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);
}

void Observer_on_add_childof_wildcard_w_parent_component_multi_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_b));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);
}

void Observer_on_add_childof_wildcard_w_parent_component_multi_term_after_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ecs_shrink(world);

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_b));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);
}

void Observer_on_add_childof_wildcard_w_parent_component_multi_term_delete_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_delete(world, o);

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);
}

void Observer_on_add_childof_any_w_parent_component_multi_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    // test_uint(ctx.c[0][0], ecs_childof(EcsWildcard));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    // test_uint(ctx.c[0][0], ecs_childof(EcsWildcard));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_fini(world);
}

void Observer_on_remove_childof_w_parent_component_multi_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    Probe ctx = {0};

    ecs_entity_t parent_a = ecs_new(world);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent_a) }, { Foo }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, Foo);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, EcsParent, {parent_a});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e, EcsParent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnRemove);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.c[0][0], ecs_childof(parent_a));
    test_uint(ctx.c[0][1], Foo);

    ecs_os_zeromem(&ctx);

    ecs_remove(world, e, Foo);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_up_forward_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent);

    ecs_fini(world);
}

void Observer_up_propagate_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, parent, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent);

    ecs_fini(world);
}

void Observer_up_forward_w_parent_component_2_levels(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], root);

    ecs_fini(world);
}

void Observer_up_forward_w_parent_component_2_levels_reverse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, parent, EcsParent, {root});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[1][0], root);

    ecs_fini(world);
}

void Observer_up_propagate_w_parent_component_2_levels(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, root, Position, {10, 20});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[0][0], root);
    test_uint(ctx.s[1][0], root);

    ecs_fini(world);
}

void Observer_up_forward_w_parent_component_2_levels_mixed_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], root);

    ecs_fini(world);
}

void Observer_up_forward_w_parent_component_2_levels_mixed_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], root);

    ecs_fini(world);
}

void Observer_up_propagate_w_parent_component_2_levels_mixed_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_set(world, root, Position, {10, 20});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[0][0], root);
    test_uint(ctx.s[1][0], root);

    ecs_fini(world);
}

void Observer_up_propagate_w_parent_component_2_levels_mixed_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, root, Position, {10, 20});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[0][0], root);
    test_uint(ctx.s[1][0], root);

    ecs_fini(world);
}

void Observer_self_up_forward_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent);

    ecs_fini(world);
}

void Observer_self_up_propagate_w_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_set(world, parent, Position, {10, 20});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[1][0], parent);

    ecs_fini(world);
}

void Observer_self_up_forward_w_parent_component_2_levels(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], root);

    ecs_fini(world);
}

void Observer_self_up_forward_w_parent_component_2_levels_reverse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t parent = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, parent, EcsParent, {root});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[1][0], root);

    ecs_fini(world);
}

void Observer_self_up_propagate_w_parent_component_2_levels(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, root, Position, {10, 20});
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.e[1], parent);
    test_uint(ctx.e[2], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.s[1][0], root);
    test_uint(ctx.s[2][0], root);

    ecs_fini(world);
}

void Observer_self_up_forward_w_parent_component_2_levels_mixed_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], root);

    ecs_fini(world);
}

void Observer_self_up_forward_w_parent_component_2_levels_mixed_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], root);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], root);

    ecs_fini(world);
}

void Observer_self_up_propagate_w_parent_component_2_levels_mixed_1(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_set(world, root, Position, {10, 20});
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.e[1], parent);
    test_uint(ctx.e[2], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.s[1][0], root);
    test_uint(ctx.s[2][0], root);

    ecs_fini(world);
}

void Observer_self_up_propagate_w_parent_component_2_levels_mixed_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t root = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, root, Position, {10, 20});
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], root);
    test_uint(ctx.e[1], parent);
    test_uint(ctx.e[2], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.s[1][0], root);
    test_uint(ctx.s[2][0], root);

    ecs_fini(world);
}

void Observer_up_forward_w_parent_component_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_entity_t parent_b = ecs_insert(world, ecs_value(Position, {20, 30}));
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent_a);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent_b);

    ecs_fini(world);
}

void Observer_self_up_forward_w_parent_component_reparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t parent_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent_a);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t parent_b = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], parent_b);
    test_uint(ctx.s[0][0], 0);

    ecs_os_zeromem(&ctx);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent_a);

    ecs_os_zeromem(&ctx);

    ecs_set(world, e, EcsParent, {parent_b});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent_b);

    ecs_fini(world);
}

void Observer_up_propagate_w_parent_component_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnSet },
        .callback = Observer_w_value_1,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_set(world, parent, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], parent);

    ecs_fini(world);
}

void Observer_self_up_propagate_w_parent_component_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .events = { EcsOnSet },
        .callback = Observer_w_value_1,
        .ctx = &ctx
    });

    ecs_entity_t parent = ecs_new(world);
    test_int(ctx.invoked, 0);

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {parent}));
    test_int(ctx.invoked, 0);

    ecs_os_zeromem(&ctx);

    ecs_set(world, parent, Position, {10, 20});
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnSet);
    test_uint(ctx.e[0], parent);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.e[1], e);
    test_uint(ctx.s[1][0], parent);

    ecs_fini(world);
}

void Observer_up_forward_w_recycled_tag_generation_collision(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    dummy_called = false;
    ecs_observer(world, {
        .query.terms = {{ Foo, .src.id = EcsUp, .trav = EcsChildOf }},
        .events = { EcsOnAdd },
        .callback = Dummy
    });

    ecs_entity_t tag = ecs_new(world);
    while (ecs_get_version(tag) != EcsChildOf) {
        ecs_delete(world, tag);
        tag = ecs_new(world);
    }

    ecs_entity_t parent = ecs_new(world);
    ecs_add_id(world, parent, tag);

    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, EcsChildOf, parent);

    test_assert(!dummy_called);

    ecs_fini(world);
}

static void Observer_recycled_component_generation_collision(ecs_iter_t *it) {
    int32_t *invoked = it->ctx;
    (*invoked) ++;

    test_int(it->count, 1);
    test_assert(it->entities != NULL);
    test_assert(it->entities[0] != 0);

    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
}

void Observer_on_add_w_recycled_component_generation_collision(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t comp = ecs_new(world);
    while (ecs_get_version(comp) != EcsChildOf) {
        ecs_delete(world, comp);
        comp = ecs_new(world);
    }

    comp = ecs_component_init(world, &(ecs_component_desc_t){
        .entity = comp,
        .type.size = sizeof(Position),
        .type.alignment = ECS_ALIGNOF(Position)
    });

    int32_t invoked = 0;
    ecs_observer(world, {
        .query.terms = {{ comp }},
        .events = { EcsOnAdd },
        .callback = Observer_recycled_component_generation_collision,
        .ctx = &invoked
    });

    ecs_entity_t e = ecs_new(world);
    Position p = {10, 20};
    ecs_set_id(world, e, comp, sizeof(Position), &p);

    test_int(invoked, 1);

    ecs_fini(world);
}

static void Observer_no_read(ecs_iter_t *it) {
    (void)it;
}

void Observer_forward_up_propagate_w_field(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsTraversable);

    Probe ctx = {0};

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = Rel }},
        .events = { EcsOnAdd },
        .callback = Observer_w_value_1,
        .ctx = &ctx
    });

    ecs_observer(world, {
        .query.terms = {{ Bar, .src.id = EcsUp, .trav = Rel }},
        .events = { EcsOnAdd },
        .callback = Observer_no_read
    });

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_add(world, parent, Bar);

    ecs_entity_t mid = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, Rel, mid);

    test_int(ctx.invoked, 0);

    ecs_add_pair(world, mid, Rel, parent);

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_uint(ctx.e[0], mid);
    test_uint(ctx.s[0][0], parent);
    test_uint(ctx.e[1], child);
    test_uint(ctx.s[1][0], parent);

    ecs_fini(world);
}

static void Observer_parent_fixed(ecs_iter_t *it) {
    probe_iter(it);

    Position *dir = ecs_field(it, Position, 0);
    Velocity *fixed = ecs_field(it, Velocity, 1);

    if (it->event == EcsOnSet) {
        if (ecs_field_is_set(it, 0)) {
            test_assert(dir != NULL);
            test_assert(dir[0].x >= 0);
        }

        test_assert(fixed != NULL);
        test_assert(fixed[0].x >= 0);
    }
}

static void Observer_parent_fill(ecs_iter_t *it) {
    probe_iter(it);

    Position *dir = ecs_field(it, Position, 0);
    Mass *fill = ecs_field(it, Mass, 1);

    if (it->event == EcsOnSet) {
        if (ecs_field_is_set(it, 0)) {
            test_assert(dir != NULL);
            test_assert(dir[0].x >= 0);
        }

        test_assert(fill != NULL);
        test_assert(fill[0] >= 0);
    }
}

void Observer_parent_on_set_w_exclusive_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);
    ECS_TAG(world, Sizing);

    ecs_add_id(world, Sizing, EcsExclusive);

    Probe ctx_1 = {0};
    Probe ctx_2 = {0};

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position), .src.id = EcsUp, .oper = EcsOptional },
            { ecs_pair(Sizing, ecs_id(Velocity)) }
        },
        .events = { EcsOnSet, EcsOnAdd },
        .callback = Observer_parent_fixed,
        .ctx = &ctx_1
    });

    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position), .src.id = EcsUp, .oper = EcsOptional },
            { ecs_pair(Sizing, ecs_id(Mass)) }
        },
        .events = { EcsOnSet, EcsOnAdd },
        .callback = Observer_parent_fill,
        .ctx = &ctx_2
    });

    ecs_entity_t root = ecs_entity(world, { .name = "Root" });
    ecs_set(world, root, Position, {1});
    test_int(ctx_1.invoked, 0);
    test_int(ctx_2.invoked, 0);

    ecs_set_pair_second(world, root, Sizing, Velocity, {100});
    test_int(ctx_1.invoked, 2);
    test_int(ctx_2.invoked, 0);

    ecs_entity_t child = ecs_entity(world, { .name = "Child" });
    ecs_add(world, child, Position);
    ecs_set_pair_second(world, child, Sizing, Velocity, {50});

    test_int(ctx_1.invoked, 4);
    test_int(ctx_2.invoked, 0);

    ecs_add_pair(world, child, EcsChildOf, root);

    test_int(ctx_1.invoked, 5);
    test_int(ctx_2.invoked, 0);

    ecs_entity_t grandchild = ecs_entity(world, { .name = "Grandchild" });
    ecs_add(world, grandchild, Position);
    ecs_set_pair_second(world, grandchild, Sizing, Mass, {0});

    test_int(ctx_1.invoked, 5);
    test_int(ctx_2.invoked, 2);

    ecs_add_pair(world, grandchild, EcsChildOf, child);

    test_int(ctx_1.invoked, 5);
    test_int(ctx_2.invoked, 3);

    ecs_set(world, root, Position, {2});

    test_int(ctx_1.invoked, 6);
    test_int(ctx_2.invoked, 3);

    ecs_fini(world);
}

void Observer_multi_term_on_set_w_base_and_3_instances_in_different_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, TagA);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity) }
        },
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t prefab = ecs_new(world);
    ecs_add_id(world, prefab, EcsPrefab);
    ecs_set(world, prefab, Position, {10, 20});

    test_int(ctx.invoked, 0);

    /* Entity1: (IsA, prefab), Velocity - table 1 */
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_set(world, e1, Velocity, {1, 2});

    /* Entity2: (IsA, prefab), (ChildOf, e1), Velocity - table 2 */
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Velocity, {3, 4});

    /* Entity3: (IsA, prefab), TagA, Velocity - table 3 */
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_add(world, e3, TagA);
    ecs_set(world, e3, Velocity, {5, 6});

    /* Reset probe after setup */
    ecs_os_zeromem(&ctx);

    /* Modifying position on prefab should notify all 3 instances */
    ecs_set(world, prefab, Position, {30, 40});

    test_int(ctx.count, 3);

    ecs_fini(world);
}

void Observer_propagate_isa_two_bases_dirty_reachable_cache(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base1 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base1, Position, {1, 2});

    ecs_entity_t base2 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base2, Velocity, {3, 4});

    ecs_entity_t mid = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, mid, EcsIsA, base1);
    ecs_add_pair(world, mid, EcsIsA, base2);

    ecs_set(world, base1, Mass, {10});

    Probe ctx_pos = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_pos
    });

    Probe ctx_vel = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity), .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx_vel
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsIsA, mid);

    test_int(ctx_pos.invoked, 1);
    test_int(ctx_pos.count, 1);
    test_int(ctx_pos.e[0], e);
    test_int(ctx_pos.s[0][0], base1);
    test_int(ctx_pos.c[0][0], ecs_id(Position));

    test_int(ctx_vel.invoked, 1);
    test_int(ctx_vel.count, 1);
    test_int(ctx_vel.e[0], e);
    test_int(ctx_vel.s[0][0], base2);
    test_int(ctx_vel.c[0][0], ecs_id(Velocity));

    ecs_fini(world);
}

static Position propagate_on_set_values[2];
static int propagate_on_set_count;

static void Observer_propagate_on_set(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    Position *p = ecs_field(it, Position, 0);
    test_assert(p != NULL);
    test_assert(propagate_on_set_count < 2);
    propagate_on_set_values[propagate_on_set_count ++] = p[0];
}

void Observer_propagate_on_set_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t middle = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_add_pair(world, middle, EcsChildOf, root);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, middle);

    Probe ctx = {0};
    propagate_on_set_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .events = {EcsOnSet},
        .callback = Observer_propagate_on_set,
        .ctx = &ctx
    });

    ecs_set(world, root, Position, {30, 40});

    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], middle);
    test_uint(ctx.s[0][0], root);

    test_int(propagate_on_set_count, 1);
    test_int(propagate_on_set_values[0].x, 30);
    test_int(propagate_on_set_values[0].y, 40);

    ecs_fini(world);
}

void Observer_propagate_on_set_2_lvls_2_terms(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t middle = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_add_pair(world, middle, EcsChildOf, root);
    ecs_add(world, middle, Foo);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, middle);
    ecs_add(world, child, Foo);

    Probe ctx = {0};
    propagate_on_set_count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .events = {EcsOnSet},
        .callback = Observer_propagate_on_set,
        .ctx = &ctx
    });

    ecs_set(world, root, Position, {30, 40});

    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], middle);
    test_uint(ctx.s[0][0], root);

    test_int(propagate_on_set_count, 1);
    test_int(propagate_on_set_values[0].x, 30);
    test_int(propagate_on_set_values[0].y, 40);

    ecs_fini(world);
}

typedef struct observer_event_log_t {
    int32_t count;
    ecs_entity_t events[16];
    ecs_id_t event_ids[16];
    ecs_entity_t sources[16];
    ecs_entity_t entities[16];
} observer_event_log_t;

static void ObserverLogEvents(ecs_iter_t *it) {
    observer_event_log_t *log = it->ctx;
    int32_t i;
    for (i = 0; i < it->count; i ++) {
        test_assert(log->count < 16);
        log->events[log->count] = it->event;
        log->event_ids[log->count] = it->event_id;
        log->sources[log->count] = ecs_field_src(it, 0);
        log->entities[log->count] = it->entities[i];
        log->count ++;
    }
}

void Observer_propagate_masked_add_to_grandparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_id(world, c, ecs_new(world));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, gp, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], p);
    test_uint(ctx.s[0][0], gp);

    ecs_fini(world);
}

void Observer_propagate_masked_remove_from_grandparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_add(world, gp, Tag);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_id(world, c, ecs_new(world));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove(world, gp, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], p);
    test_uint(ctx.s[0][0], gp);

    ecs_fini(world);
}

void Observer_propagate_add_to_grandparent_invoked_for_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, gp, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], p);
    test_uint(ctx.s[0][0], gp);
    test_uint(ctx.event, EcsOnAdd);
    test_uint(ctx.event_id, Tag);
    (void)c;

    ecs_fini(world);
}

void Observer_propagate_up_add_to_parent_w_child_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, p, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], c);
    test_uint(ctx.s[0][0], p);

    ecs_fini(world);
}

void Observer_propagate_self_up_add_to_parent_w_child_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsSelf|EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, p, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], p);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_propagate_up_remove_from_parent_w_child_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove(world, p, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], c);
    test_uint(ctx.s[0][0], p);

    ecs_fini(world);
}

void Observer_propagate_self_up_remove_from_parent_w_child_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsSelf|EcsUp }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove(world, p, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], p);
    test_uint(ctx.s[0][0], 0);

    ecs_fini(world);
}

void Observer_propagate_remove_from_parent_w_grandparent_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_add(world, gp, Tag);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_remove(world, p, Tag);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p);

    ecs_fini(world);
}

void Observer_propagate_add_to_parent_w_grandparent_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_add(world, gp, Tag);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add(world, p, Tag);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnAdd);
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p);

    ecs_fini(world);
}

void Observer_propagate_add_to_grandparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, gp, Tag);
    test_int(ctx.invoked, 2);
    test_uint(ctx.e[0], p);
    test_uint(ctx.e[1], c);
    test_uint(ctx.s[0][0], gp);
    test_uint(ctx.s[1][0], gp);

    ecs_fini(world);
}

void Observer_propagate_remove_from_grandparent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t gp = ecs_new(world);
    ecs_add(world, gp, Tag);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove(world, gp, Tag);
    test_int(ctx.invoked, 2);
    test_uint(ctx.e[0], p);
    test_uint(ctx.e[1], c);
    test_uint(ctx.s[0][0], gp);
    test_uint(ctx.s[1][0], gp);

    ecs_fini(world);
}

void Observer_propagate_add_to_parent_w_subtree(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, c1);
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, c2);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, p, Tag);
    test_int(ctx.invoked, 3);
    test_uint(ctx.e[0], c1);
    test_uint(ctx.e[1], c2);
    test_uint(ctx.e[2], c3);
    test_uint(ctx.s[0][0], p);
    test_uint(ctx.s[1][0], p);
    test_uint(ctx.s[2][0], p);

    ecs_fini(world);
}

void Observer_propagate_add_stops_at_owned_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c1, Tag);
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, c1);
    ecs_add_id(world, c2, ecs_new(world));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, p, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], c1);
    test_uint(ctx.s[0][0], p);

    ecs_fini(world);
}

void Observer_propagate_reparent_w_both_parents_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new(world);
    ecs_add(world, p1, Tag);
    ecs_entity_t p2 = ecs_new(world);
    ecs_add(world, p2, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p1);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add_pair(world, c, EcsChildOf, p2);
    test_int(log.count, 2);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p1);
    test_uint(log.events[1], EcsOnAdd);
    test_uint(log.entities[1], c);
    test_uint(log.sources[1], p2);

    ecs_fini(world);
}

void Observer_propagate_reparent_from_owned_to_empty_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new(world);
    ecs_add(world, p1, Tag);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p1);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add_pair(world, c, EcsChildOf, p2);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p1);

    ecs_fini(world);
}

void Observer_propagate_reparent_from_empty_to_owned_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_add(world, p2, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p1);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add_pair(world, c, EcsChildOf, p2);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnAdd);
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p2);

    ecs_fini(world);
}

void Observer_propagate_reparent_parent_w_subtree(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t r1 = ecs_new(world);
    ecs_add(world, r1, Tag);
    ecs_entity_t r2 = ecs_new(world);
    ecs_add(world, r2, Tag);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, r1);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add_pair(world, p, EcsChildOf, r2);
    test_int(log.count, 4);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.entities[0], p);
    test_uint(log.sources[0], r1);
    test_uint(log.events[1], EcsOnRemove);
    test_uint(log.entities[1], c);
    test_uint(log.sources[1], r1);
    test_uint(log.events[2], EcsOnAdd);
    test_uint(log.entities[2], p);
    test_uint(log.sources[2], r2);
    test_uint(log.events[3], EcsOnAdd);
    test_uint(log.entities[3], c);
    test_uint(log.sources[3], r2);

    ecs_fini(world);
}

void Observer_propagate_unparent_w_parent_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Tag);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_remove_pair(world, c, EcsChildOf, p);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p);

    ecs_fini(world);
}

void Observer_propagate_remove_first_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, Rel, TgtA);
    ecs_add_pair(world, p, Rel, TgtB);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard), .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_remove_pair(world, p, Rel, TgtA);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.event_ids[0], ecs_pair(Rel, TgtA));
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p);

    ecs_fini(world);
}

void Observer_propagate_add_second_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, Rel, TgtA);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard), .src.id = EcsUp }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add_pair(world, p, Rel, TgtB);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnAdd);
    test_uint(log.event_ids[0], ecs_pair(Rel, TgtB));
    test_uint(log.entities[0], c);
    test_uint(log.sources[0], p);

    ecs_fini(world);
}

void Observer_propagate_isa_add_to_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, base, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], inst);
    test_uint(ctx.s[0][0], base);

    ecs_fini(world);
}

void Observer_propagate_isa_remove_from_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove(world, base, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], inst);
    test_uint(ctx.s[0][0], base);

    ecs_fini(world);
}

void Observer_propagate_isa_remove_from_base_w_second_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b1 = ecs_new(world);
    ecs_add(world, b1, Tag);
    ecs_entity_t b2 = ecs_new(world);
    ecs_add(world, b2, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, b1);
    ecs_add_pair(world, inst, EcsIsA, b2);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_remove(world, b1, Tag);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnRemove);
    test_uint(log.entities[0], inst);
    test_uint(log.sources[0], b1);

    ecs_fini(world);
}

void Observer_propagate_isa_add_to_second_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b1 = ecs_new(world);
    ecs_add(world, b1, Tag);
    ecs_entity_t b2 = ecs_new(world);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, b1);
    ecs_add_pair(world, inst, EcsIsA, b2);

    observer_event_log_t log = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd, EcsOnRemove},
        .callback = ObserverLogEvents,
        .ctx = &log
    });

    ecs_add(world, b2, Tag);
    test_int(log.count, 1);
    test_uint(log.events[0], EcsOnAdd);
    test_uint(log.entities[0], inst);
    test_uint(log.sources[0], b2);

    ecs_fini(world);
}

void Observer_propagate_isa_masked_add_to_base_of_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b2 = ecs_new(world);
    ecs_entity_t b1 = ecs_new_w_pair(world, EcsIsA, b2);
    ecs_add(world, b1, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, b1);
    ecs_add_id(world, inst, ecs_new(world));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, b2, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], b1);
    test_uint(ctx.s[0][0], b2);

    ecs_fini(world);
}

void Observer_propagate_isa_add_to_base_of_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b2 = ecs_new(world);
    ecs_entity_t b1 = ecs_new_w_pair(world, EcsIsA, b2);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, b1);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = EcsIsA }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, b2, Tag);
    test_int(ctx.invoked, 2);
    test_uint(ctx.e[0], b1);
    test_uint(ctx.e[1], inst);
    test_uint(ctx.s[0][0], b2);
    test_uint(ctx.s[1][0], b2);

    ecs_fini(world);
}

void Observer_propagate_custom_rel_add_to_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsTraversable);

    ecs_entity_t tgt = ecs_new(world);
    ecs_entity_t e = ecs_new_w_pair(world, R, tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = R }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, tgt, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], tgt);

    ecs_fini(world);
}

void Observer_propagate_custom_rel_remove_from_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsTraversable);

    ecs_entity_t tgt = ecs_new(world);
    ecs_add(world, tgt, Tag);
    ecs_entity_t e = ecs_new_w_pair(world, R, tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = R }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove(world, tgt, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], tgt);

    ecs_fini(world);
}

void Observer_propagate_custom_rel_masked_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_entity_t R = ecs_new(world);
    ecs_add_id(world, R, EcsTraversable);

    ecs_entity_t t2 = ecs_new(world);
    ecs_entity_t t1 = ecs_new_w_pair(world, R, t2);
    ecs_add(world, t1, Tag);
    ecs_entity_t e = ecs_new_w_pair(world, R, t1);
    ecs_add_id(world, e, ecs_new(world));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp, .trav = R }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, t2, Tag);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], t1);
    test_uint(ctx.s[0][0], t2);

    ecs_fini(world);
}

void Observer_propagate_add_to_grandparent_w_parent_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Tag);
    ecs_entity_t gp = ecs_new(world);
    ecs_entity_t p = ecs_new_w_pair(world, EcsChildOf, gp);
    ecs_add_pair(world, p, EcsIsA, base);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag, .src.id = EcsUp }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, gp, Tag);
    test_int(ctx.invoked, 2);
    test_uint(ctx.e[0], p);
    test_uint(ctx.e[1], c);
    test_uint(ctx.s[0][0], gp);
    test_uint(ctx.s[1][0], gp);

    ecs_fini(world);
}

void Observer_multi_term_inheritable_component_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity), .inout = EcsInOutNone }
        },
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Velocity, {1, 2});
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.s[0][1], 0);
    test_uint(ctx.c[0][0], ecs_id(Position));

    ecs_fini(world);
}

void Observer_multi_term_inheritable_component_from_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Velocity, {1, 2});

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity), .inout = EcsInOutNone }
        },
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    test_int(ctx.invoked, 0);

    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.s[0][0], 0);
    test_uint(ctx.s[0][1], base);

    ecs_fini(world);
}

void Observer_multi_term_inheritable_component_not_matched(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity), .inout = EcsInOutNone }
        },
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_multi_term_inheritable_component_w_not_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TagA);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position), .src.id = EcsSelf },
            { TagA, .oper = EcsNot }
        },
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e1);

    ctx = (Probe){0};

    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_set(world, e2, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_multi_term_inheritable_component_w_prefab_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position), .src.id = EcsSelf },
            { EcsPrefab, .src.id = EcsSelf }
        },
        .events = {EcsOnSet},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {1, 2});
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], base);

    ecs_fini(world);
}

typedef struct {
    ecs_entity_t e;
    ecs_entity_t rel;
    ecs_entity_t tgt;
    int32_t invoked;
} single_term_var_ctx_t;

static void SingleTermVarObserver(ecs_iter_t *it) {
    single_term_var_ctx_t *ctx = it->ctx;
    test_int(it->count, 1);
    test_assert(it->entities[0] == ctx->e);
    test_assert(it->query != NULL);

    test_int(ecs_query_find_var(it->query, "this"), 0);
    test_assert(ecs_iter_get_var(it, 0) == ctx->e);

    ecs_table_range_t this_range = ecs_iter_get_var_as_range(it, 0);
    test_assert(this_range.table == it->table);
    test_int(this_range.offset, it->offset);
    test_int(this_range.count, 1);

    int32_t rel_var = ecs_query_find_var(it->query, "rel");
    if (rel_var != -1) {
        test_assert(rel_var > 0);
        test_assert(ecs_iter_get_var(it, rel_var) == ctx->rel);
        ecs_table_range_t r = ecs_iter_get_var_as_range(it, rel_var);
        test_assert(r.table == ecs_get_table(it->world, ctx->rel));
        test_int(r.count, 1);
    }

    int32_t tgt_var = ecs_query_find_var(it->query, "tgt");
    if (tgt_var != -1) {
        test_assert(tgt_var > 0);
        test_assert(ecs_iter_get_var(it, tgt_var) == ctx->tgt);
        ecs_table_range_t r = ecs_iter_get_var_as_range(it, tgt_var);
        test_assert(r.table == ecs_get_table(it->world, ctx->tgt));
        test_int(r.count, 1);
        ecs_table_t *tgt_table = ecs_get_table(it->world, ctx->tgt);
        if (ecs_table_count(tgt_table) == 1) {
            test_assert(ecs_iter_get_var_as_table(it, tgt_var) == tgt_table);
        } else {
            test_assert(ecs_iter_get_var_as_table(it, tgt_var) == NULL);
        }
    }

    ctx->invoked ++;
}

void Observer_single_term_observer_w_var_get_var_pair_second_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtTag);

    ecs_entity_t tgt = ecs_new_w(world, TgtTag);
    single_term_var_ctx_t ctx = { .rel = Rel, .tgt = tgt };

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.name = "$tgt" }},
        .events = { EcsOnAdd },
        .callback = SingleTermVarObserver,
        .ctx = &ctx
    });

    const ecs_observer_t *op = ecs_observer_get(world, o);
    test_assert(op != NULL);
    test_assert(op->query != NULL);
    test_int(op->query->var_count, 2);
    test_int(ecs_query_find_var(op->query, "tgt"), 1);

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 1);

    ecs_entity_t other = ecs_new_w(world, TgtTag);
    ctx.tgt = other;
    ecs_add_pair(world, e, Rel, other);
    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_single_term_observer_w_var_get_var_pair_second_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtTag);

    ecs_entity_t tgt = ecs_new_w(world, TgtTag);
    single_term_var_ctx_t ctx = { .rel = Rel, .tgt = tgt };

    ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.name = "$tgt" }},
        .events = { EcsOnRemove },
        .callback = SingleTermVarObserver,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_single_term_observer_w_var_get_var_pair_first_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, RelTag);

    ecs_entity_t rel = ecs_new_w(world, RelTag);
    single_term_var_ctx_t ctx = { .rel = rel, .tgt = Tgt };

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ .first.name = "$rel", .second.id = Tgt }},
        .events = { EcsOnAdd },
        .callback = SingleTermVarObserver,
        .ctx = &ctx
    });

    const ecs_observer_t *op = ecs_observer_get(world, o);
    test_assert(op != NULL);
    test_assert(op->query != NULL);
    test_int(op->query->var_count, 2);
    test_int(ecs_query_find_var(op->query, "rel"), 1);

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, rel, Tgt);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_single_term_observer_w_var_get_var_pair_both_vars_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelTag);
    ECS_TAG(world, TgtTag);

    ecs_entity_t rel = ecs_new_w(world, RelTag);
    ecs_entity_t tgt = ecs_new_w(world, TgtTag);
    single_term_var_ctx_t ctx = { .rel = rel, .tgt = tgt };

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ .first.name = "$rel", .second.name = "$tgt" }},
        .events = { EcsOnAdd },
        .callback = SingleTermVarObserver,
        .ctx = &ctx
    });

    const ecs_observer_t *op = ecs_observer_get(world, o);
    test_assert(op != NULL);
    test_assert(op->query != NULL);
    test_int(op->query->var_count, 3);

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, rel, tgt);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_single_term_observer_w_var_get_var_pair_second_on_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TgtTag);

    ecs_entity_t tgt = ecs_new_w(world, TgtTag);
    single_term_var_ctx_t ctx = { .rel = ecs_id(Position), .tgt = tgt };

    ecs_observer(world, {
        .query.terms = {{ .first.id = ecs_id(Position), .second.name = "$tgt" }},
        .events = { EcsOnSet },
        .callback = SingleTermVarObserver,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_set_pair(world, e, Position, tgt, {10, 20});
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

void Observer_single_term_observer_w_var_get_var_pair_second_w_generation(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtTag);

    ecs_entity_t stale = ecs_new(world);
    ecs_delete(world, stale);
    ecs_entity_t tgt = ecs_new_w(world, TgtTag);
    test_assert(tgt != stale);
    test_assert((uint32_t)tgt == (uint32_t)stale);

    single_term_var_ctx_t ctx = { .rel = Rel, .tgt = tgt };

    ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.name = "$tgt" }},
        .events = { EcsOnAdd },
        .callback = SingleTermVarObserver,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 1);

    ecs_fini(world);
}

static void SingleTermVarNestedObserver(ecs_iter_t *it) {
    single_term_var_ctx_t *ctx = it->ctx;
    int32_t tgt_var = ecs_query_find_var(it->query, "tgt");
    test_assert(tgt_var > 0);
    ecs_entity_t tgt = ecs_iter_get_var(it, tgt_var);
    test_assert(tgt == ctx->tgt);
    if (!ctx->invoked ++) {
        ecs_entity_t outer_tgt = ctx->tgt;
        ecs_entity_t nested_tgt = ecs_new(it->world);
        ecs_entity_t nested_e = ecs_new(it->world);
        ctx->tgt = nested_tgt;
        ecs_add_pair(it->world, nested_e, ctx->rel, nested_tgt);
        test_int(ctx->invoked, 2);
        ctx->tgt = outer_tgt;
        test_assert(ecs_iter_get_var(it, tgt_var) == outer_tgt);

        ecs_query_t *q = ecs_query(it->world, {
            .terms = {{ .first.id = ctx->rel, .second.name = "$tgt" }}
        });
        int32_t q_tgt_var = ecs_query_find_var(q, "tgt");
        ecs_iter_t qit = ecs_query_iter(it->world, q);
        int32_t matched = 0;
        while (ecs_query_next(&qit)) {
            ecs_entity_t q_tgt = ecs_iter_get_var(&qit, q_tgt_var);
            test_assert(q_tgt == outer_tgt || q_tgt == nested_tgt);
            matched += qit.count;
        }
        test_int(matched, 2);
        ecs_query_fini(q);

        test_assert(ecs_iter_get_var(it, tgt_var) == outer_tgt);
        test_assert(ecs_iter_get_var(it, 0) == ctx->e);
    }
}

void Observer_single_term_observer_w_var_get_var_nested_invoke(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t tgt = ecs_new(world);
    single_term_var_ctx_t ctx = { .rel = Rel, .tgt = tgt };

    ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.name = "$tgt" }},
        .events = { EcsOnAdd },
        .callback = SingleTermVarNestedObserver,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 2);

    ecs_fini(world);
}

static void SingleTermVarDeleteTgtObserver(ecs_iter_t *it) {
    single_term_var_ctx_t *ctx = it->ctx;
    test_int(it->count, 1);
    test_assert(it->entities[0] == ctx->e);
    int32_t tgt_var = ecs_query_find_var(it->query, "tgt");
    test_assert(tgt_var > 0);
    test_assert(ecs_iter_get_var(it, tgt_var) == ctx->tgt);
    test_assert(ecs_iter_get_var(it, 0) == ctx->e);
    ctx->invoked ++;
}

void Observer_single_term_observer_w_var_get_var_pair_second_on_delete_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t tgt = ecs_new(world);
    single_term_var_ctx_t ctx = { .rel = Rel, .tgt = tgt };

    ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.name = "$tgt" }},
        .events = { EcsOnRemove },
        .callback = SingleTermVarDeleteTgtObserver,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    ecs_add_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 0);

    ecs_delete(world, tgt);
    test_int(ctx.invoked, 1);
    test_assert(!ecs_has_pair(world, e, Rel, tgt));

    ecs_fini(world);
}

static void SingleTermNoVarObserver(ecs_iter_t *it) {
    single_term_var_ctx_t *ctx = it->ctx;
    test_int(it->count, 1);
    test_assert(it->entities[0] == ctx->e);
    test_assert(it->event_id == ecs_pair(ctx->rel, ctx->tgt));
    test_assert(ecs_field_id(it, 0) == ecs_pair(ctx->rel, ctx->tgt));
    ctx->invoked ++;
}

void Observer_single_term_observer_wo_var_invoked_once_per_event(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtTag);

    ecs_entity_t tgt = ecs_new_w(world, TgtTag);
    single_term_var_ctx_t ctx = { .rel = Rel, .tgt = tgt };
    single_term_var_ctx_t wc_ctx = { .rel = Rel, .tgt = tgt };

    ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.id = tgt }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = SingleTermNoVarObserver,
        .ctx = &ctx
    });

    ecs_observer(world, {
        .query.terms = {{ .first.id = Rel, .second.id = EcsWildcard }},
        .events = { EcsOnAdd, EcsOnRemove },
        .callback = SingleTermNoVarObserver,
        .ctx = &wc_ctx
    });

    ecs_entity_t e = ecs_new(world);
    ctx.e = e;
    wc_ctx.e = e;
    ecs_add_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 1);
    test_int(wc_ctx.invoked, 1);

    ecs_add(world, e, TgtTag);
    test_int(ctx.invoked, 1);
    test_int(wc_ctx.invoked, 1);

    ecs_remove_pair(world, e, Rel, tgt);
    test_int(ctx.invoked, 2);
    test_int(wc_ctx.invoked, 2);

    ecs_fini(world);
}

void Observer_on_set_up_then_parent_move_add_grandchild(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Mark);
    ECS_TAG(world, Other);

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position), .src.id = EcsUp }},
        .events = { EcsOnSet },
        .callback = Observer_dummy
    });

    ecs_observer(world, {
        .query.terms = {{ .id = Mark, .src.id = EcsUp }},
        .events = { EcsOnAdd },
        .callback = Observer_dummy
    });

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {1, 2});
    ecs_add(world, p, Mark);

    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set(world, c, Position, {1, 2});
    ecs_new_w_pair(world, EcsChildOf, c);

    ecs_set(world, p, Position, {3, 4});
    ecs_add(world, p, Other);

    ecs_entity_t g = ecs_new_w_pair(world, EcsChildOf, c);
    test_assert(ecs_has_pair(world, g, EcsChildOf, c));

    ecs_fini(world);
}

void Observer_not_term_on_remove_add_negated_id_in_populated_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Tag, .oper = EcsNot }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {10, 20});
    ecs_entity_t e3 = ecs_new(world);
    ecs_set(world, e3, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_add(world, e1, Tag);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e1);

    ecs_add(world, e2, Tag);
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[1], e2);

    ecs_add(world, e3, Tag);
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_uint(ctx.e[2], e3);

    ecs_fini(world);
}

void Observer_not_term_on_add_remove_negated_id_in_populated_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Tag, .oper = EcsNot }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e1 = ecs_new_w_id(world, Tag);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new_w_id(world, Tag);
    ecs_set(world, e2, Position, {10, 20});
    ecs_entity_t e3 = ecs_new_w_id(world, Tag);
    ecs_set(world, e3, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_remove(world, e3, Tag);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e3);

    ecs_remove(world, e1, Tag);
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[1], e1);

    ecs_remove(world, e2, Tag);
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_uint(ctx.e[2], e2);

    ecs_fini(world);
}

void Observer_not_term_on_remove_add_negated_id_in_populated_table_w_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Tag, .oper = EcsNot }},
        .events = { EcsOnRemove },
        .callback = Observer_w_not_term_check_pos,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {(float)(uint32_t)e1, 0});
    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {(float)(uint32_t)e2, 0});
    ecs_entity_t e3 = ecs_new(world);
    ecs_set(world, e3, Position, {(float)(uint32_t)e3, 0});

    ecs_add(world, e2, Tag);
    ecs_add(world, e3, Tag);
    ecs_add(world, e1, Tag);
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_uint(ctx.e[0], e2);
    test_uint(ctx.e[1], e3);
    test_uint(ctx.e[2], e1);

    ecs_fini(world);
}

void Observer_not_term_on_add_remove_negated_id_in_populated_table_w_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { Tag, .oper = EcsNot }},
        .events = { EcsOnAdd },
        .callback = Observer_w_not_term_check_pos,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e1 = ecs_new_w_id(world, Tag);
    ecs_set(world, e1, Position, {(float)(uint32_t)e1, 0});
    ecs_entity_t e2 = ecs_new_w_id(world, Tag);
    ecs_set(world, e2, Position, {(float)(uint32_t)e2, 0});
    ecs_entity_t e3 = ecs_new_w_id(world, Tag);
    ecs_set(world, e3, Position, {(float)(uint32_t)e3, 0});

    ecs_remove(world, e2, Tag);
    ecs_remove(world, e3, Tag);
    ecs_remove(world, e1, Tag);
    test_int(ctx.invoked, 3);
    test_int(ctx.count, 3);
    test_uint(ctx.e[0], e2);
    test_uint(ctx.e[1], e3);
    test_uint(ctx.e[2], e1);

    ecs_fini(world);
}

static ecs_entity_t delete_other_victim;

static void DeleteOtherObserver(ecs_iter_t *it) {
    if (delete_other_victim) {
        ecs_entity_t victim = delete_other_victim;
        delete_other_victim = 0;
        ecs_delete(it->stage, victim);
    }
}

void Observer_on_remove_delete_other_in_same_table_on_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = DeleteOtherObserver
    });

    ecs_entity_t a = ecs_new_w(world, Foo);
    ecs_entity_t b = ecs_new_w(world, Foo);
    ecs_entity_t c = ecs_new_w(world, Foo);

    delete_other_victim = a;
    ecs_delete(world, c);

    test_assert(!ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(!ecs_is_alive(world, c));
    test_assert(ecs_has(world, b, Foo));
    test_int(ecs_count(world, Foo), 1);

    ecs_fini(world);
}

void Observer_on_remove_delete_other_in_same_table_on_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnRemove },
        .callback = DeleteOtherObserver
    });

    ecs_entity_t a = ecs_new_w(world, Foo);
    ecs_entity_t b = ecs_new_w(world, Foo);
    ecs_entity_t c = ecs_new_w(world, Foo);

    delete_other_victim = a;
    ecs_remove(world, c, Foo);

    test_assert(!ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, c));
    test_assert(ecs_has(world, b, Foo));
    test_assert(!ecs_has(world, c, Foo));
    test_int(ecs_count(world, Foo), 1);

    ecs_fini(world);
}

void Observer_no_terms_custom_event(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Evt = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .events = { Evt },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_emit(world, &(ecs_event_desc_t) {
        .event = Evt,
        .entity = e
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, Evt);
    test_int(ctx.term_count, 1);
    test_int(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_no_terms_custom_event_w_src(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    ecs_entity_t Evt = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .events = { Evt },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_emit(world, &(ecs_event_desc_t) {
        .event = Evt,
        .entity = e,
        .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ TagA } }
    });

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, Evt);
    test_int(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_no_terms_on_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_int(ctx.system, o);
    test_int(ctx.event, EcsOnAdd);
    test_int(ctx.term_count, 1);
    test_int(ctx.e[0], e);
    test_int(ctx.c[0][0], TagA);

    ecs_fini(world);
}

void Observer_not_term_on_remove_batched_w_remove(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { TagB, .oper = EcsNot }
        },
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_add(stage, e, TagB);
    ecs_remove(stage, e, Position);
    ecs_readonly_end(world);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.event_id, ecs_id(Position));
    test_int(ctx.term_index, 0);

    ecs_fini(world);
}

void Observer_not_term_on_add_batched_w_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { TagB, .oper = EcsNot }
        },
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, TagB);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_remove(stage, e, TagB);
    ecs_set(stage, e, Position, {10, 20});
    ecs_readonly_end(world);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event, EcsOnAdd);
    test_uint(ctx.event_id, ecs_id(Position));
    test_int(ctx.term_index, 0);

    ecs_fini(world);
}

void Observer_not_term_on_remove_other_entity_matches_up_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, TagB);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t parent_w_pos = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_entity_t e = ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t other = ecs_new_w_parent(world, parent_w_pos, NULL);
    test_assert(ecs_get_table(world, e) == ecs_get_table(world, other));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position), .src.id = EcsSelf|EcsUp, .trav = EcsChildOf },
            { TagB, .oper = EcsNot }
        },
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_not_term_on_remove_other_entity_matches_dont_fragment(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t other = ecs_new(world);
    ecs_set(world, other, Position, {10, 20});
    test_assert(ecs_get_table(world, e) == ecs_get_table(world, other));

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { ecs_id(Position) },
            { TagB, .oper = EcsNot }
        },
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

static ecs_entity_t on_set_lock_entity = 0;
static ecs_entity_t on_set_lock_other = 0;
static ecs_id_t on_set_lock_id = 0;
static int32_t on_set_lock_invoked = 0;
static int32_t on_set_lock_others = 0;

static void OnSetLockGrowTableStage(ecs_iter_t *it) {
    on_set_lock_invoked ++;
    if (on_set_lock_invoked == 1) {
        ecs_entity_t other = ecs_new(it->stage);
        ecs_set_id(it->stage, other, on_set_lock_id, sizeof(Position),
            &(Position){5, 6});
    }
}

void Observer_on_set_observer_grow_table_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    on_set_lock_id = ecs_id(Position);

    ecs_entity_t first = ecs_new(world);
    ecs_set(world, first, Position, {3, 4});
    ecs_entity_t e = ecs_new(world);

    for (int i = 0; i < 2; i ++) {
        ecs_observer(world, {
            .query.terms = {{ ecs_id(Position), .src.id = e }},
            .events = { EcsOnSet },
            .callback = OnSetLockGrowTableStage
        });
    }

    on_set_lock_invoked = 0;
    ecs_set(world, e, Position, {1, 2});
    test_int(on_set_lock_invoked, 2);
    test_int(ecs_count(world, Position), 3);

    ecs_fini(world);
}

static void OnSetLockDeleteOtherStage(ecs_iter_t *it) {
    if (it->entities[0] != on_set_lock_entity) {
        on_set_lock_others ++;
        return;
    }

    on_set_lock_invoked ++;
    if (on_set_lock_invoked == 1) {
        ecs_delete(it->stage, on_set_lock_other);
        ecs_entity_t n = ecs_new(it->stage);
        ecs_set_id(it->stage, n, on_set_lock_id, sizeof(Position),
            &(Position){9, 9});
    }
}

void Observer_on_set_observer_delete_other_create_new_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    on_set_lock_id = ecs_id(Position);

    on_set_lock_other = ecs_new(world);
    ecs_set(world, on_set_lock_other, Position, {3, 4});
    on_set_lock_entity = ecs_new(world);
    ecs_add(world, on_set_lock_entity, Position);

    for (int i = 0; i < 2; i ++) {
        ecs_observer(world, {
            .query.terms = {{ ecs_id(Position) }},
            .events = { EcsOnSet },
            .callback = OnSetLockDeleteOtherStage
        });
    }

    on_set_lock_invoked = 0;
    on_set_lock_others = 0;
    ecs_set(world, on_set_lock_entity, Position, {1, 2});
    test_int(on_set_lock_invoked, 2);
    test_int(on_set_lock_others, 2);
    test_assert(!ecs_is_alive(world, on_set_lock_other));

    ecs_fini(world);
}

static void OnSetLockAddStage(ecs_iter_t *it) {
    test_uint(it->entities[0], on_set_lock_entity);
    on_set_lock_invoked ++;
    ecs_add_id(it->stage, it->entities[0], on_set_lock_id);
    test_assert(!ecs_has_id(it->world, it->entities[0], on_set_lock_id));
}

void Observer_on_set_observer_add_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);
    on_set_lock_id = Tag;
    on_set_lock_entity = ecs_new(world);

    for (int i = 0; i < 2; i ++) {
        ecs_observer(world, {
            .query.terms = {{ ecs_id(Position) }},
            .events = { EcsOnSet },
            .callback = OnSetLockAddStage
        });
    }

    on_set_lock_invoked = 0;
    ecs_set(world, on_set_lock_entity, Position, {1, 2});
    test_int(on_set_lock_invoked, 2);
    test_assert(ecs_has(world, on_set_lock_entity, Tag));

    ecs_fini(world);
}

static void OnSetLockRemoveStage(ecs_iter_t *it) {
    on_set_lock_invoked ++;
    ecs_remove_id(it->stage, it->entities[0], on_set_lock_id);
}

void Observer_on_set_observer_remove_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    on_set_lock_id = ecs_id(Position);
    ecs_entity_t e = ecs_new(world);

    for (int i = 0; i < 2; i ++) {
        ecs_observer(world, {
            .query.terms = {{ ecs_id(Position) }},
            .events = { EcsOnSet },
            .callback = OnSetLockRemoveStage
        });
    }

    on_set_lock_invoked = 0;
    ecs_set(world, e, Position, {1, 2});
    test_int(on_set_lock_invoked, 2);
    test_assert(!ecs_has(world, e, Position));

    ecs_fini(world);
}

static void OnSetLockDeleteStage(ecs_iter_t *it) {
    on_set_lock_invoked ++;
    ecs_delete(it->stage, it->entities[0]);
}

void Observer_on_set_observer_delete_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_entity_t e = ecs_new(world);

    for (int i = 0; i < 2; i ++) {
        ecs_observer(world, {
            .query.terms = {{ ecs_id(Position) }},
            .events = { EcsOnSet },
            .callback = OnSetLockDeleteStage
        });
    }

    on_set_lock_invoked = 0;
    ecs_set(world, e, Position, {1, 2});
    test_int(on_set_lock_invoked, 2);
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Observer_on_set_multi_observer_add_w_stage(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);
    on_set_lock_id = Tag;
    on_set_lock_entity = ecs_new(world);
    ecs_set(world, on_set_lock_entity, Velocity, {1, 2});

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = OnSetLockAddStage
    });

    on_set_lock_invoked = 0;
    ecs_set(world, on_set_lock_entity, Position, {1, 2});
    test_int(on_set_lock_invoked, 1);
    test_assert(ecs_has(world, on_set_lock_entity, Tag));

    ecs_fini(world);
}

static void OnSetLockSetExistingWorld(ecs_iter_t *it) {
    on_set_lock_invoked ++;
    ecs_set_id(it->world, it->entities[0], on_set_lock_id, sizeof(Position),
        &(Position){7, 8});
}

void Observer_on_set_observer_set_existing_w_world(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    on_set_lock_id = ecs_id(Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Velocity, {1, 2});

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnSetLockSetExistingWorld
    });

    on_set_lock_invoked = 0;
    ecs_set(world, e, Position, {1, 2});
    test_int(on_set_lock_invoked, 1);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 7);
    test_int(v->y, 8);

    ecs_fini(world);
}

void Observer_on_set_observer_set_existing_w_world_change_detection(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    on_set_lock_id = ecs_id(Velocity);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {0, 0});
    ecs_set(world, e, Velocity, {1, 2});

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Velocity), .inout = EcsIn }},
        .cache_kind = EcsQueryCacheAuto,
        .flags = EcsQueryDetectChanges
    });
    test_bool(ecs_query_changed(q), true);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) { }
    test_bool(ecs_query_changed(q), false);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnSetLockSetExistingWorld
    });

    on_set_lock_invoked = 0;
    ecs_set(world, e, Position, {1, 2});
    test_int(on_set_lock_invoked, 1);
    test_bool(ecs_query_changed(q), true);

    const Velocity *v = ecs_get(world, e, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 7);

    ecs_query_fini(q);
    ecs_fini(world);
}

static void OnSetLockAddWorld(ecs_iter_t *it) {
    ecs_add_id(it->world, it->entities[0], on_set_lock_id);
}

void Observer_on_set_observer_add_w_world(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);
    on_set_lock_id = Tag;
    ecs_entity_t e = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnSetLockAddWorld
    });

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs_set(world, e, Position, {1, 2});
}

static void OnSetLockRemoveWorld(ecs_iter_t *it) {
    ecs_remove_id(it->world, it->entities[0], on_set_lock_id);
}

void Observer_on_set_observer_remove_w_world(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    on_set_lock_id = ecs_id(Position);
    ecs_entity_t e = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnSetLockRemoveWorld
    });

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs_set(world, e, Position, {1, 2});
}

static void OnSetLockDeleteOtherWorld(ecs_iter_t *it) {
    ecs_delete(it->world, on_set_lock_other);
}

void Observer_on_set_observer_delete_w_world(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    on_set_lock_other = ecs_new(world);
    ecs_set(world, on_set_lock_other, Position, {3, 4});
    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnSetLockDeleteOtherWorld
    });

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs_set(world, e, Position, {1, 2});
}

static void OnSetLockNewWorld(ecs_iter_t *it) {
    ecs_entity_t other = ecs_new(it->world);
    ecs_set_id(it->world, other, on_set_lock_id, sizeof(Position),
        &(Position){5, 6});
}

void Observer_on_set_observer_new_in_table_w_world(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    on_set_lock_id = ecs_id(Position);
    ecs_entity_t e = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = OnSetLockNewWorld
    });

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs_set(world, e, Position, {1, 2});
}

void Observer_on_set_multi_observer_add_w_world(void) {
    install_test_abort();

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);
    on_set_lock_id = Tag;
    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Velocity, {1, 2});

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = OnSetLockAddWorld
    });

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs_set(world, e, Position, {1, 2});
}

static void Observer_dont_fragment_rel_w_var_target(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);

    test_int(it->count, 1);
    Position *p = ecs_field_at(it, Position, 0, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Observer_on_add_dont_fragment_rel_w_var_target(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_id(world, ecs_id(Position), EcsDontFragment);
    ecs_add_id(world, ecs_id(Position), EcsRelationship);

    ecs_entity_t trait = ecs_new_w_id(world, EcsTrait);
    ecs_entity_t tgt = ecs_new_w_id(world, trait);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { .first.id = ecs_id(Position), .second.name = "$TraitSrc" },
            { .first.name = "$TraitSrc" },
            { .first.id = trait, .src.name = "$TraitSrc" }
        },
        .events = { EcsOnAdd },
        .callback = Observer_dont_fragment_rel_w_var_target,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set_pair(world, e, Position, tgt, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_add_id(world, e, tgt);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event, EcsOnAdd);

    const Position *p = ecs_get_pair(world, e, Position, tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

static int up_other_rel_invoked = 0;

static void up_other_rel_observer(ecs_iter_t *it) {
    up_other_rel_invoked += it->count;
}

void Observer_up_observer_propagated_other_rel_restores_state(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);

    ecs_entity_t R1 = ecs_new_w_id(world, EcsTraversable);
    ecs_entity_t R2 = ecs_new_w_id(world, EcsTraversable);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Position), .src.id = EcsUp, .trav = R1 }},
        .events = { EcsOnSet },
        .callback = up_other_rel_observer
    });
    test_assert(o != 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, R2, parent);

    test_assert(world->stages[0]->system == 0);

    ecs_set(world, parent, Position, {10, 20});

    test_int(up_other_rel_invoked, 0);
    test_assert(world->stages[0]->system == 0);

    ecs_fini(world);
}

void Observer_emit_parent_component_whole_table(void) {
    ecs_world_t *world = ecs_mini();

    Probe ctx = {0};

    ecs_entity_t parent = ecs_new(world);

    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_table_t *table = ecs_get_table(world, e1);
    test_assert(table == ecs_get_table(world, e2));
    test_int(ecs_table_count(table), 2);

    ecs_observer(world, {
        .query.terms = {{ ecs_childof(parent) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_emit(world, &(ecs_event_desc_t){
        .event = EcsOnAdd,
        .ids = &(ecs_type_t){ .count = 1, .array = (ecs_id_t[]){ ecs_id(EcsParent) } },
        .table = table
    });

    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[0], e1);
    test_uint(ctx.e[1], e2);
    test_uint(ctx.c[0][0], ecs_childof(parent));

    ecs_fini(world);
}

static void Observer_run_w_iter_next(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    while (ecs_iter_next(it)) {
        (*count) += it->count;
    }
}

void Observer_global_observer_run_w_iter_next(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .run = Observer_run_w_iter_next,
        .ctx = &count,
        .global_observer = true
    });

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    test_int(count, 1);

    ecs_fini(world);
}

static void Observer_add_tag_to_base(ecs_iter_t *it) {
    ecs_entity_t *ents = it->ctx;
    ecs_add_id(it->world, ents[0], ents[1]);
}

void Observer_on_add_up_isa_adds_to_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t ents[2] = { ecs_new(world), Tag };
    ecs_set(world, ents[0], Position, {1, 2});
    ecs_set(world, ents[0], Velocity, {3, 4});
    ecs_entity_t inst = ecs_new(world);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer_add_tag_to_base,
        .ctx = ents
    });

    ecs_add_pair(world, inst, EcsIsA, ents[0]);
    test_assert(ecs_has(world, ents[0], Tag));
    test_assert(ecs_get(world, inst, Position) != NULL);
    test_assert(ecs_get(world, inst, Velocity) != NULL);

    ecs_fini(world);
}

static void Observer_remove_from_base(ecs_iter_t *it) {
    ecs_entity_t *ents = it->ctx;
    if (ents[2] && it->entities[0] != ents[2]) {
        return;
    }
    ecs_remove_id(it->world, ents[0], ents[1]);
}

static void Observer_add_to_base(ecs_iter_t *it) {
    ecs_entity_t *ents = it->ctx;
    if (ents[2] && it->entities[0] != ents[2]) {
        return;
    }
    ecs_add_id(it->world, ents[0], ents[1]);
}

void Observer_on_add_up_isa_removes_from_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t ents[3] = { ecs_new(world), ecs_id(Velocity), 0 };
    ecs_set(world, ents[0], Position, {1, 2});
    ecs_set(world, ents[0], Velocity, {3, 4});
    ecs_entity_t inst = ecs_new(world);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer_remove_from_base,
        .ctx = ents
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_pair(world, inst, EcsIsA, ents[0]);
    test_assert(!ecs_has(world, ents[0], Velocity));
    test_int(ctx.invoked, 0);

    const Position *p = ecs_get(world, inst, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);
    test_assert(ecs_get(world, inst, Velocity) == NULL);

    ecs_fini(world);
}

void Observer_on_add_up_isa_removes_from_base_propagate(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t inst = ecs_new(world);
    ecs_entity_t inst_2 = ecs_new_w_pair(world, EcsIsA, inst);
    ecs_entity_t ents[3] = { ecs_new(world), ecs_id(Velocity), inst_2 };
    ecs_set(world, ents[0], Position, {1, 2});
    ecs_set(world, ents[0], Velocity, {3, 4});

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer_remove_from_base,
        .ctx = ents
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_pair(world, inst, EcsIsA, ents[0]);
    test_assert(!ecs_has(world, ents[0], Velocity));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], inst);
    test_uint(ctx.s[0][0], ents[0]);

    const Position *p = ecs_get(world, inst_2, Position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);
    test_assert(ecs_get(world, inst, Velocity) == NULL);
    test_assert(ecs_get(world, inst_2, Velocity) == NULL);

    ecs_fini(world);
}

void Observer_on_add_up_isa_adds_to_base_propagate(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Tag);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t inst = ecs_new(world);
    ecs_entity_t inst_2 = ecs_new_w_pair(world, EcsIsA, inst);
    ecs_entity_t ents[3] = { ecs_new(world), Tag, inst_2 };
    ecs_set(world, ents[0], Position, {1, 2});
    ecs_set(world, ents[0], Velocity, {3, 4});

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer_add_to_base,
        .ctx = ents
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Velocity), .src.id = EcsUp, .trav = EcsIsA }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_pair(world, inst, EcsIsA, ents[0]);
    test_assert(ecs_has(world, ents[0], Tag));
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[0], inst);
    test_uint(ctx.e[1], inst_2);
    test_uint(ctx.s[0][0], ents[0]);

    const Velocity *v = ecs_get(world, inst_2, Velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);

    ecs_fini(world);
}

static void Observer_delete_other_observer(ecs_iter_t *it) {
    ecs_entity_t *other = it->ctx;
    if (*other) {
        ecs_delete(it->world, *other);
        *other = 0;
    }
}

void Observer_yield_existing_deletes_other_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Evt);

    ecs_entity_t other = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { Evt },
        .callback = Observer_dummy
    });

    ecs_insert(world, ecs_value(Position, {1, 2}));

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = Observer_delete_other_observer,
        .ctx = &other,
        .yield_existing = true
    });

    test_uint(other, 0);
    test_assert(ecs_observer_get(world, o) != NULL);

    ecs_fini(world);
}

void Observer_on_remove_up_delete_grandparent_nonfragmenting(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsChildOf },
            { .id = Tag }
        },
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t grandparent = ecs_new(world);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, grandparent);
    ecs_set(world, parent, Position, {10, 20});

    ecs_entity_t e = ecs_new_w_parent(world, parent, NULL);
    ecs_add(world, e, Tag);
    test_int(ctx.invoked, 0);

    ecs_delete(world, grandparent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_skip_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_entity_t p = ecs_new_w(world, Tag);
    ecs_add_id(world, p, EcsPrefab);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(o != 0);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_skip_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_entity_t d = ecs_new_w(world, Tag);
    ecs_enable(world, d, false);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Tag }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(o != 0);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_skip_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_entity_t p = ecs_new_w(world, Tag);
    ecs_add_id(world, p, EcsPrefab);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(o != 0);
    test_int(ctx.invoked, 0);

    ecs_delete(world, o);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_remove_yield_existing_skip_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_entity_t d = ecs_new_w(world, Tag);
    ecs_enable(world, d, false);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Tag }},
        .events = {EcsOnRemove},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(o != 0);
    test_int(ctx.invoked, 0);

    ecs_delete(world, o);

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_add_yield_existing_match_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);

    ecs_entity_t p = ecs_new_w(world, Tag);
    ecs_add_id(world, p, EcsPrefab);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Tag }},
        .query.flags = EcsQueryMatchPrefab,
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx,
        .yield_existing = true
    });

    test_assert(o != 0);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], p);

    ecs_fini(world);
}

void Observer_multi_observer_event_id_past_int32_max(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Tag }, { ecs_id(Position) }},
        .events = {EcsOnAdd},
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    world->event_id = INT32_MAX;

    ecs_add(world, e, Tag);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

static void Observer_w_null_other_table(ecs_iter_t *it) {
    probe_system_w_ctx(it, it->ctx);
    test_assert(it->other_table == NULL);
}

void Observer_on_remove_other_table_on_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Observer_w_null_other_table,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(ctx.invoked, 0);

    ecs_delete(world, e);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_remove_other_table_on_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Observer_w_null_other_table,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_add(world, e, Tag);
    test_int(ctx.invoked, 0);

    ecs_delete_with(world, Tag);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_on_remove_other_table_on_delete_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = {EcsOnRemove},
        .callback = Observer_w_null_other_table,
        .ctx = &ctx
    });

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_set_name(world, e, "child");
    ecs_set(world, e, Position, {10, 20});
    test_int(ctx.invoked, 0);

    ecs_delete(world, e);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);

    test_assert(ecs_lookup_child(world, p, "child") == 0);

    ecs_fini(world);
}

static void Observer_dont_keep_alive(ecs_iter_t *it) {
    (void)it;
}

void Observer_wildcard_observer_w_dont_keep_alive_delete_relationship(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .query.flags = EcsQueryDontKeepAlive,
        .events = { EcsOnAdd },
        .callback = Observer_dont_keep_alive
    });
    test_assert(o != 0);

    ecs_delete(world, Rel);
    test_assert(!ecs_is_alive(world, Rel));

    ecs_delete(world, o);
    test_assert(!ecs_is_alive(world, o));

    ecs_fini(world);
}

void Observer_on_add_new_table_after_delete_wildcard_event_observer(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsWildcard },
        .callback = Observer
    });

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    test_assert(e1 != 0);
    test_int(ctx.invoked, 1);

    ecs_delete(world, o);

    ecs_entity_t e2 = ecs_new_w(world, Bar);
    ecs_add(world, e2, Foo);
    test_int(ctx.invoked, 2);
    test_int(ctx.count, 2);
    test_uint(ctx.e[0], e1);
    test_uint(ctx.e[1], e2);

    ecs_fini(world);
}

void Observer_on_remove_2_terms_up_delete_parent_by_dont_fragment_target(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Rel);

    ecs_add_id(world, Rel, EcsDontFragment);
    ecs_add_pair(world, Rel, EcsOnDeleteTarget, EcsDelete);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {
            { .id = Foo, .src.id = EcsUp },
            { .id = Bar, .src.id = EcsUp }
        },
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t other = ecs_new_w(world, Foo);
    ecs_entity_t target = ecs_new(world);
    ecs_entity_t parent = ecs_new_w(world, Bar);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add_pair(world, parent, Rel, target);

    ecs_delete(world, target);
    test_assert(!ecs_is_alive(world, target));
    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, other));
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

void Observer_on_add_observer_delete_entity_during_set(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnAdd },
        .callback = OnSetLockDeleteStage
    });

    on_set_lock_invoked = 0;
    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});
    test_int(on_set_lock_invoked, 1);
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

static int32_t field_is_writeonly_invoked = 0;

static void FieldIsWriteonly(ecs_iter_t *it) {
    test_bool(ecs_field_is_readonly(it, 0), false);
    test_bool(ecs_field_is_writeonly(it, 0), false);
    field_is_writeonly_invoked ++;
}

void Observer_field_is_writeonly_1_component(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = FieldIsWriteonly
    });

    field_is_writeonly_invoked = 0;
    ecs_insert(world, ecs_value(Position, {10, 20}));
    test_int(field_is_writeonly_invoked, 1);

    ecs_fini(world);
}

void Observer_or_w_childof_0_as_last_term(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ Foo, .oper = EcsOr }, { ecs_childof(0) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, child, EcsChildOf, parent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], child);

    ecs_fini(world);
}

void Observer_or_w_childof_0_as_first_term(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_childof(0), .oper = EcsOr }, { Foo }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ctx.invoked, 0);

    ecs_remove_pair(world, child, EcsChildOf, parent);
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], child);

    ecs_fini(world);
}

static void Observer_run_next_fini(ecs_iter_t *it) {
    test_bool(ecs_iter_next(it), true);
    ecs_iter_fini(it);
}

void Observer_run_iter_fini_w_other_observers(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    Probe ctx_1 = {0}, ctx_2 = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Observer,
        .ctx = &ctx_1
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .run = Observer_run_next_fini
    });

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }},
        .events = { EcsOnSet },
        .callback = Observer,
        .ctx = &ctx_2
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    test_int(ctx_1.invoked, 1);
    test_int(ctx_1.count, 1);
    test_uint(ctx_1.e[0], e);

    test_int(ctx_2.invoked, 1);
    test_int(ctx_2.count, 1);
    test_uint(ctx_2.e[0], e);

    ecs_fini(world);
}

void Observer_on_remove_dont_fragment_pair_after_delete_target(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsDontFragment);
    ECS_TAG(world, Tgt);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w_pair(world, Rel, Tgt);
    test_int(ctx.invoked, 0);

    ecs_delete(world, Tgt);
    test_assert(!ecs_has_pair(world, e, Rel, EcsWildcard));

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.event_id, ecs_pair(Rel, Tgt));

    ecs_fini(world);
}

static void Observer_get_this_var(ecs_iter_t *it) {
    probe_iter(it);

    test_int(it->count, 1);
    test_int(ecs_iter_get_var_count(it), 1);
    test_uint(ecs_iter_get_var(it, 0), it->entities[0]);
}

void Observer_get_this_var_1_term(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA }},
        .events = { EcsOnAdd },
        .callback = Observer_get_this_var,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, TagA);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_get_this_var_2_terms(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ TagA }, { TagB }},
        .events = { EcsOnAdd },
        .callback = Observer_get_this_var,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_new_w(world, TagA);
    test_int(ctx.invoked, 0);

    ecs_add(world, e, TagB);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], e);

    ecs_fini(world);
}

void Observer_childof_0_src_table_only(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);

    Probe ctx = {0};
    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ .id = ecs_childof(parent), .src.id = EcsIsEntity }},
        .query.flags = EcsQueryTableOnly,
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });
    test_assert(o != 0);

    ecs_entity_t child = ecs_new_w_parent(world, parent, NULL);
    test_assert(child != 0);
    test_int(ctx.invoked, 0);

    ecs_fini(world);
}

static void AddTagOnTableCreate(ecs_iter_t *it) {
    ecs_entity_t *ids = it->ctx;
    ecs_add_id(it->stage, ids[0], ids[1]);
}

void Observer_on_table_create_add_to_entity_that_creates_table(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t e = ecs_new(world);
    ecs_entity_t ids[] = { e, Bar };

    ecs_observer(world, {
        .query.terms = {{ Foo }},
        .events = { EcsOnTableCreate },
        .callback = AddTagOnTableCreate,
        .ctx = ids
    });

    ecs_add(world, e, Foo);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));

    ecs_fini(world);
}

void Observer_on_remove_2_terms_childof_remove_all_from_multiple_children(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p1, NULL);
    ecs_set(world, c1, Position, {10, 20});
    ecs_set(world, c2, Position, {20, 30});
    ecs_set(world, c3, Position, {30, 40});

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_childof(p1) }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_remove_all(world, ecs_id(Position));

    test_int(2, ctx.count);
    test_uint(c1, ctx.e[0]);
    test_uint(c3, ctx.e[1]);

    ecs_fini(world);
}

void Observer_on_remove_replaced_exclusive_pair_after_replacing(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsExclusive);

    ecs_entity_t tgt_1 = ecs_new(world);
    ecs_entity_t tgt_2 = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, tgt_1);
    ecs_add_pair(world, e, Rel, tgt_2);
    ecs_add_pair(world, e, Rel, tgt_1);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_pair(Rel, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_pair(world, e, Rel, tgt_2);
    test_assert(ecs_has_pair(world, e, Rel, tgt_2));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.event_id, ecs_pair(Rel, tgt_1));

    ecs_fini(world);
}

void Observer_on_remove_replaced_childof_after_replacing(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_entity_t tgt_1 = ecs_new(world);
    ecs_entity_t tgt_2 = ecs_new(world);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, EcsChildOf, tgt_1);
    ecs_add_pair(world, e, EcsChildOf, tgt_2);
    ecs_add_pair(world, e, EcsChildOf, tgt_1);

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsChildOf, EcsWildcard) }},
        .events = { EcsOnRemove },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_pair(world, e, EcsChildOf, tgt_2);
    test_assert(ecs_has_pair(world, e, EcsChildOf, tgt_2));
    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event, EcsOnRemove);
    test_uint(ctx.event_id, ecs_pair(EcsChildOf, tgt_1));

    ecs_fini(world);
}

static void Observer_run_next_callback_fini(ecs_iter_t *it) {
    test_bool(ecs_iter_next(it), true);
    it->callback(it);
    ecs_iter_fini(it);
}

void Observer_run_iter_fini_2_terms(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    Probe ctx = {0};

    ecs_observer(world, {
        .query.terms = {{ ecs_id(Position) }, { ecs_id(Velocity) }},
        .events = { EcsOnSet },
        .callback = Observer,
        .run = Observer_run_next_callback_fini,
        .ctx = &ctx
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Velocity, {1, 2}));
    ecs_set(world, e, Position, {10, 20});

    test_int(ctx.invoked, 1);
    test_int(ctx.count, 1);
    test_uint(ctx.e[0], e);
    test_uint(ctx.event_id, ecs_id(Position));

    ecs_fini(world);
}

void Observer_on_add_up_childof_after_add_other_traversable_pair_to_parent(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_entity_t Rel = ecs_new_w_id(world, EcsTraversable);

    ecs_entity_t tgt = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    Probe rel_ctx = {0};
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_pair(Rel, EcsWildcard) }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &rel_ctx
    });

    Probe ctx = {0};
    ecs_observer(world, {
        .query.terms = {{
            .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsChildOf
        }},
        .events = { EcsOnAdd },
        .callback = Observer,
        .ctx = &ctx
    });

    ecs_add_pair(world, parent, Rel, tgt);
    test_int(rel_ctx.invoked, 1);
    test_int(ctx.invoked, 0);

    ecs_add(world, parent, Position);
    test_int(ctx.invoked, 1);
    test_uint(ctx.e[0], child);
    test_uint(ctx.s[0][0], parent);

    ecs_fini(world);
}
