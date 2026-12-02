#include <json_term_count_64.h>
#include <stdio.h>

#if FLECS_TERM_COUNT_MAX != 64
#error "FLECS_TERM_COUNT_MAX should be 64"
#endif

typedef struct Position {
    int32_t x;
} Position;

#define TAG_COUNT (33)

int main(int argc, char *argv[]) {
    ecs_world_t *world = ecs_init_w_args(argc, argv);

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{ .name = "x", .type = ecs_id(ecs_i32_t) }}
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_query_desc_t desc = {0};
    int32_t i;
    for (i = 0; i < TAG_COUNT; i ++) {
        ecs_entity_t tag = ecs_new(world);
        ecs_add_id(world, e, tag);
        desc.terms[i].id = tag;
    }
    desc.terms[TAG_COUNT].id = ecs_id(Position);

    ecs_set(world, e, Position, {10});

    ecs_query_t *q = ecs_query_init(world, &desc);
    if (!q || q->field_count != TAG_COUNT + 1) {
        return -1;
    }

    ecs_iter_t it = ecs_query_iter(world, q);
    char *json = ecs_iter_to_json(&it, NULL);
    if (!json) {
        return -1;
    }

    const char *expect = "{\"results\":[{\"name\":\"e\", \"fields\":{"
        "\"values\":[0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, "
        "0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, {\"x\":10}]}}]}";

    int result = 0;
    if (strcmp(json, expect)) {
        printf("expected: %s\n", expect);
        printf("got:      %s\n", json);
        result = -1;
    }

    ecs_os_free(json);
    ecs_query_fini(q);

    if (result) {
        return result;
    }

    return ecs_fini(world);
}
