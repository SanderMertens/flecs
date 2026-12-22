#include <addons.h>

void Json_entity_from_json_component_change_alignment_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_add(world, ecs_new(world), Position);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, ecs_id(Position),
        "{\"components\":{\"flecs.core.Component\":{\"alignment\":1}}}",
        NULL) == NULL);

    const EcsComponent *ptr = ecs_get(world, ecs_id(Position), EcsComponent);
    test_assert(ptr != NULL);
    test_int(ptr->size, ECS_SIZEOF(Position));
    test_int(ptr->alignment, ECS_ALIGNOF(Position));

    ecs_fini(world);
}

void Json_entity_from_json_pair_target_trav_flag(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"(F,self)\":null}}", NULL) == NULL);

    ecs_fini(world);
}

typedef struct {
    int32_t x;
} JsonNoReflection;

void Json_entity_from_json_member_wo_value(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, JsonNoReflection);

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"JsonNoReflection\":{\"x\":}}}", NULL) == NULL);

    ecs_fini(world);
}

typedef struct {
    int32_t x;
    int32_t y;
} JsonPartial;

void Json_entity_from_json_partially_parsed_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, JsonPartial);

    ecs_struct(world, {
        .entity = ecs_id(JsonPartial),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    ecs_from_json_desc_t desc = { .strict = true };
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"JsonPartial\":{\"x\":10, \"y\"}}}", &desc) == NULL);

    ecs_fini(world);
}

static int json_partial_on_set_invoked = 0;

static void json_partial_on_set(ecs_iter_t *it) {
    json_partial_on_set_invoked ++;
}

void Json_entity_from_json_partially_parsed_component_on_set(void) {
    test_quarantine("22 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, JsonPartial);

    ecs_struct(world, {
        .entity = ecs_id(JsonPartial),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_set_hooks(world, JsonPartial, { .on_set = json_partial_on_set });

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    ecs_entity_from_json(world, e,
        "{\"components\":{\"JsonPartial\":{\"x\":10, \"y\"}}}", NULL);

    test_int(json_partial_on_set_invoked, 0);

    ecs_fini(world);
}

void Json_entity_from_json_component_change_size_in_use_partially_parsed(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_add(world, ecs_new(world), Position);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, ecs_id(Position),
        "{\"components\":{\"flecs.core.Component\":{\"size\":16, \"alignment\"}}}",
        NULL) == NULL);

    const EcsComponent *ptr = ecs_get(world, ecs_id(Position), EcsComponent);
    test_assert(ptr != NULL);
    test_int(ptr->size, ECS_SIZEOF(Position));
    test_int(ptr->alignment, ECS_ALIGNOF(Position));

    ecs_fini(world);
}
