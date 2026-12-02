#include <term_count_64.h>

#if FLECS_TERM_COUNT_MAX != 64
#error "FLECS_TERM_COUNT_MAX should be 64"
#endif

typedef struct Position {
    int x;
} Position;

typedef struct Velocity {
    int x;
} Velocity;

typedef struct Mass {
    int value;
} Mass;

static ECS_COMPONENT_DECLARE(Position);
static ECS_COMPONENT_DECLARE(Velocity);
static ECS_COMPONENT_DECLARE(Mass);

/* Query: Position, T0 .. T31, Velocity(self|up ChildOf), ?Mass, T32. This puts
 * the up and optional fields at indices >= 32. */
#define TAG_COUNT (33)
#define UP_FIELD (TAG_COUNT)
#define OPT_FIELD (TAG_COUNT + 1)
#define FIELD_COUNT (TAG_COUNT + 3)

static bool test_query(
    ecs_world_t *world,
    ecs_query_cache_kind_t cache_kind,
    const ecs_entity_t *tags,
    ecs_entity_t parent,
    ecs_entity_t child)
{
    ecs_query_desc_t desc = { .cache_kind = cache_kind };
    int32_t t = 0, i;

    desc.terms[t ++].id = ecs_id(Position);
    for (i = 0; i < TAG_COUNT - 1; i ++) {
        desc.terms[t ++].id = tags[i];
    }
    desc.terms[t].id = ecs_id(Velocity);
    desc.terms[t ++].src.id = EcsSelf | EcsUp;
    desc.terms[t].id = ecs_id(Mass);
    desc.terms[t ++].oper = EcsOptional;
    desc.terms[t ++].id = tags[TAG_COUNT - 1];

    ecs_query_t *q = ecs_query_init(world, &desc);
    if (!q || q->field_count != FIELD_COUNT) {
        return false;
    }

    bool result = true;
    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 0);
        Velocity *v = ecs_field(&it, Velocity, UP_FIELD);
        Mass *m = ecs_field(&it, Mass, OPT_FIELD);
        if (!p || !v || !ecs_field_is_set(&it, UP_FIELD)) {
            result = false;
            continue;
        }

        /* Field 1 is a tag that is never matched through up */
        if (it.up_fields & (1llu << 1)) {
            result = false;
        }

        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            count ++;

            if (e == parent) {
                /* Matches Velocity on self, has Mass */
                if (ecs_field_src(&it, UP_FIELD) != 0 ||
                    (it.up_fields & (1llu << UP_FIELD)) ||
                    !ecs_field_is_self(&it, UP_FIELD) ||
                    v[i].x != 10 ||
                    !m || !ecs_field_is_set(&it, OPT_FIELD) ||
                    m[i].value != 30)
                {
                    result = false;
                }
            } else if (e == child) {
                /* Matches Velocity through up, has no Mass */
                if (ecs_field_src(&it, UP_FIELD) != parent ||
                    !(it.up_fields & (1llu << UP_FIELD)) ||
                    ecs_field_is_self(&it, UP_FIELD) ||
                    v[0].x != 10 ||
                    m || ecs_field_is_set(&it, OPT_FIELD))
                {
                    result = false;
                }
            } else {
                result = false;
            }
        }
    }

    if (count != 2) {
        result = false;
    }

    ecs_query_fini(q);

    return result;
}

int main(int argc, char *argv[]) {
    ecs_world_t *world = ecs_init_w_args(argc, argv);

    ECS_COMPONENT_DEFINE(world, Position);
    ECS_COMPONENT_DEFINE(world, Velocity);
    ECS_COMPONENT_DEFINE(world, Mass);

    ecs_entity_t tags[TAG_COUNT];
    int32_t i;
    for (i = 0; i < TAG_COUNT; i ++) {
        tags[i] = ecs_new(world);
    }

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    for (i = 0; i < TAG_COUNT; i ++) {
        ecs_add_id(world, parent, tags[i]);
        ecs_add_id(world, child, tags[i]);
    }

    ecs_set(world, parent, Position, {1});
    ecs_set(world, parent, Velocity, {10});
    ecs_set(world, parent, Mass, {30});
    ecs_set(world, child, Position, {2});

    if (!test_query(world, EcsQueryCacheNone, tags, parent, child)) {
        return -1;
    }

    if (!test_query(world, EcsQueryCacheAuto, tags, parent, child)) {
        return -1;
    }

    return ecs_fini(world);
}
