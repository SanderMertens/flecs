#include <annotations_rpc.h>
#include <stdio.h>

/* This example shows how to use custom annotations to select which functions can
 * be called from a console (@Command) and by a remote client (@Rpc).
 *
 * Calls are strings with a function name followed by JSON arguments:
 *   damage 50 0.2
 */

const char *code =
    // Functions can have multiple annotations
    "@Command @Rpc\n"
    "fn damage(base: f32, armor: f32) -> f32 { base * (1 - armor) }\n"
    "\n"
    // Not annotated, can only be called from scripts
    "fn secret() -> i32 { 42 }\n"
    "\n"
    // Annotate a function that is defined in C
    "@Command\n"
    "heal {}\n"
    "\n"
    "player { Health: {50} }\n"
    ;

typedef struct {
    float value;
} Health;

ECS_COMPONENT_DECLARE(Health);

// Function implemented in C: heal(target: entity, amount: f32)
void heal(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)result;

    ecs_entity_t target = *(ecs_entity_t*)argv[0].ptr;
    float amount = *(float*)argv[1].ptr;
    if (!target || !ecs_has(ctx->world, target, Health)) {
        return;
    }

    Health *h = ecs_get_mut(ctx->world, target, Health);
    h->value += amount;
    ecs_modified(ctx->world, target, Health);
}

// Copy the next word to out, return the text after it
const char* next_word(const char *ptr, char *out, size_t size) {
    size_t len = strcspn(ptr, " ");
    snprintf(out, size, "%.*s", (int)len, ptr);
    ptr += len;
    return ptr + strspn(ptr, " ");
}

// Call a function if it has the provided tag. Arguments are only parsed as
// values and never as script, so that a caller can't run other functions.
void call(ecs_world_t *world, ecs_entity_t tag, const char *msg) {
    printf("%s> %s\n", ecs_get_name(world, tag), msg);

    char name[128];
    const char *ptr = next_word(msg, name, sizeof(name));

    ecs_entity_t function = ecs_lookup(world, name);
    const EcsScriptFunction *f = function
        ? ecs_get(world, function, EcsScriptFunction)
        : NULL;
    if (!f || !ecs_has_id(world, function, tag)) {
        printf("  not allowed\n");
        return;
    }

    // Parse arguments with the types of the function parameters
    int32_t argc = 0, param_count = ecs_vec_count(&f->params);
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    ecs_value_t argv[FLECS_SCRIPT_FUNCTION_ARGS_MAX];
    while (ptr && *ptr && argc < param_count) {
        argv[argc] = ecs_value_new(world, params[argc].type);
        ptr = ecs_ptr_from_json(
            world, params[argc].type, argv[argc].ptr, ptr, NULL);
        ptr = ptr ? ptr + strspn(ptr, " ") : NULL;
        argc ++;
    }

    if (!ptr || argc != param_count || *ptr) {
        printf("  invalid arguments, expected %d\n", param_count);
    } else {
        ecs_value_t result = {0};
        if (!ecs_function_call(world, function, argc, argv, &result) &&
            result.ptr)
        {
            char *str = ecs_ptr_to_json(world, result.type, result.ptr);
            printf("  %s\n", str);
            ecs_os_free(str);
            ecs_value_fini(world, &result);
        }
    }

    for (int32_t i = 0; i < argc; i ++) {
        ecs_value_fini(world, &argv[i]);
    }
}

int main(int argc, char *argv[]) {
    ecs_world_t *world = ecs_init_w_args(argc, argv);

    // Tags must exist before the script that uses them as annotation
    ECS_TAG(world, Command);
    ECS_TAG(world, Rpc);

    ECS_COMPONENT_DEFINE(world, Health);
    ecs_struct(world, {
        .entity = ecs_id(Health),
        .members = {{ .name = "value", .type = ecs_id(ecs_f32_t) }}
    });

    ecs_function(world, {
        .name = "heal",
        .params = {
            { .name = "target", .type = ecs_id(ecs_entity_t) },
            { .name = "amount", .type = ecs_id(ecs_f32_t) }
        },
        .callback = heal
    });

    ecs_script_run(world, "functions", code, NULL);

    // Calls from the console
    call(world, Command, "damage 50 0.5");
    call(world, Command, "heal \"player\" 25");
    call(world, Command, "secret");

    // Calls from a client
    call(world, Rpc, "damage 50 0.5");
    call(world, Rpc, "heal \"player\" 1000");
    call(world, Rpc, "damage 50");

    const Health *h = ecs_get(world, ecs_lookup(world, "player"), Health);
    printf("Health: %.0f\n", (double)h->value);

    return ecs_fini(world);

    // Output
    //  Command> damage 50 0.5
    //    25
    //  Command> heal "player" 25
    //  Command> secret
    //    not allowed
    //  Rpc> damage 50 0.5
    //    25
    //  Rpc> heal "player" 1000
    //    not allowed
    //  Rpc> damage 50
    //    invalid arguments, expected 2
    //  Health: 75
}
