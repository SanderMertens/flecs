#include <annotations_rpc.h>
#include <stdio.h>

/* This example shows how to use custom annotations to select which functions of
 * a server can be called by the scripts of a client:
 * - @Rpc functions can be called by all clients
 * - @Command functions can only be called from the console of an admin
 *
 * The server and the two clients each have their own world. For each annotated
 * function on the server, the clients get an async function with the same name
 * that sends the call to the server, and waits for the result.
 *
 * The worlds are in the same process. An application would send the messages
 * over a network. */

const char *server_code =
    "struct Health(value: f32)\n"
    "\n"
    "player { Health: {50} }\n"
    "\n"
    "@Rpc\n"
    "fn damage(base: f32, armor: f32) -> f32 { base * (1 - armor) }\n"
    "\n"
    "@Rpc\n"
    "fn get_health(target: entity) -> f32 { target[Health].value }\n"
    "\n"
    "@Command\n"
    "fn heal(target: entity, amount: f32) {\n"
    "  target[Health].value += amount\n"
    "}\n"
    "\n"
    // Not annotated, doesn't exist for clients
    "fn secret() -> i32 { 42 }\n"
    ;

// Script that is entered in the console of an admin
const char *console_code =
    "player {}\n"
    "\n"
    "async {\n"
    "  const d = await damage(50, 0.5)\n"
    "  print(\"damage: {d}\")\n"
    "\n"
    "  await heal(player, 25)\n"
    "  const h = await get_health(player)\n"
    "  print(\"health: {h}\")\n"
    "}\n"
    ;

// Script of a regular client
const char *client_code =
    "player {}\n"
    "\n"
    "async {\n"
    "  const d = await damage(80, 0.25)\n"
    "  print(\"damage: {d}\")\n"
    "\n"
    "  try {\n"
    "    await heal(player, 1000)\n"
    "  } catch {\n"
    "    print(\"can't heal\")\n"
    "  }\n"
    "}\n"
    ;

typedef struct {
    ecs_world_t *world;
    ecs_entity_t rpc, command; // Annotations
} Server;

typedef struct {
    const char *name;
    ecs_world_t *world;
    Server *server;
    bool is_admin;
} Client;

// Copy the next word to out, return the text after it
const char* next_word(const char *ptr, char *out, size_t size) {
    size_t len = strcspn(ptr, " ");
    snprintf(out, size, "%.*s", (int)len, ptr);
    ptr += len;
    return ptr + strspn(ptr, " ");
}

// Server: call a function and return the result as JSON, or NULL if failed. The
// message is the name of the function, followed by the arguments as JSON:
//   damage 50 0.5
// Arguments are only parsed as values and never as script, so that a client
// can't run other functions.
char* server_receive(Server *server, bool is_admin, const char *msg) {
    ecs_world_t *world = server->world;
    char name[128];
    const char *ptr = next_word(msg, name, sizeof(name));

    // Always check the annotations on the server, as clients can't be trusted
    ecs_entity_t function = ecs_lookup(world, name);
    const EcsScriptFunction *f = function
        ? ecs_get(world, function, EcsScriptFunction)
        : NULL;
    if (!f || !(ecs_has_id(world, function, server->rpc) ||
        (is_admin && ecs_has_id(world, function, server->command))))
    {
        return NULL;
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

    char *reply = NULL;
    ecs_value_t result = {0};
    if (ptr && !*ptr && argc == param_count &&
        !ecs_function_call(world, function, argc, argv, &result))
    {
        if (result.ptr) {
            reply = ecs_ptr_to_json(world, result.type, result.ptr);
            ecs_value_fini(world, &result);
        } else {
            reply = ecs_os_strdup("true"); // Function doesn't return a value
        }
    }

    for (int32_t i = 0; i < argc; i ++) {
        ecs_value_fini(world, &argv[i]);
    }

    return reply;
}

// Client: implementation of all functions that are called on the server
void remote_call(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    Client *client = ctx->ctx;

    // Entities are sent as path, since clients and server have different ids
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_append(&buf, "%s", ecs_get_name(ctx->world, ctx->function));
    for (int32_t i = 0; i < argc; i ++) {
        char *arg = ecs_ptr_to_json(ctx->world, argv[i].type, argv[i].ptr);
        ecs_strbuf_append(&buf, " %s", arg);
        ecs_os_free(arg);
    }

    char *msg = ecs_strbuf_get(&buf);
    char *reply = server_receive(client->server, client->is_admin, msg);
    printf("%s -> server: %s (%s)\n",
        client->name, msg, reply ? reply : "rejected");

    // An application would store the future, and complete it when it receives
    // the reply. The script is paused until then.
    if (reply) {
        ecs_entity_t type = ecs_get(
            ctx->world, ctx->function, EcsScriptFunction)->return_type;
        ecs_value_t value = ecs_value_new(ctx->world, type);
        ecs_ptr_from_json(ctx->world, type, value.ptr, reply, NULL);
        ecs_script_future_resolve(future, &value);
        ecs_value_fini(ctx->world, &value);
    } else {
        ecs_script_future_reject(future, "call rejected by server");
    }

    ecs_script_future_release(future);
    ecs_os_free(reply);
    ecs_os_free(msg);
}

// Find type of the server in the world of a client
ecs_entity_t client_type(Client *client, ecs_entity_t server_type) {
    char *path = ecs_get_path(client->server->world, server_type);
    ecs_entity_t result = ecs_lookup(client->world, path);
    ecs_os_free(path);
    return result;
}

// Create a function in the client for each server function with the annotation
void create_remote_functions(Client *client, ecs_entity_t annotation) {
    ecs_world_t *server = client->server->world;

    ecs_iter_t it = ecs_each_id(server, annotation);
    while (ecs_each_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            const EcsScriptFunction *f = ecs_get(
                server, it.entities[i], EcsScriptFunction);
            const char *name = ecs_get_name(server, it.entities[i]);
            if (!f || ecs_lookup(client->world, name)) {
                continue; // Not a function, or already created
            }

            ecs_async_function_desc_t desc = {
                .name = name,
                // Async functions must return a value
                .return_type = f->return_type
                    ? client_type(client, f->return_type)
                    : ecs_id(ecs_bool_t),
                .callback = remote_call,
                .ctx = client
            };

            const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
            for (int p = 0; p < ecs_vec_count(&f->params); p ++) {
                desc.params[p].name = params[p].name;
                desc.params[p].type = client_type(client, params[p].type);
            }

            ecs_async_function_init(client->world, &desc);
        }
    }
}

void print(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)result;
    Client *client = ctx->ctx;
    printf("%s: %s\n", client->name, *(char**)argv[0].ptr);
}

void client_init(Client *client, const char *code) {
    client->world = ecs_init();

    ecs_function(client->world, {
        .name = "print",
        .params = {{ .name = "msg", .type = ecs_id(ecs_string_t) }},
        .callback = print,
        .ctx = client,
        .is_mut = true // Function has side effects
    });

    create_remote_functions(client, client->server->rpc);
    create_remote_functions(client, client->server->command);

    ecs_script(client->world, { .code = code });
}

int main(int argc, char *argv[]) {
    ecs_world_t *world = ecs_init_w_args(argc, argv);

    // Tags must exist before the script that uses them as annotation
    ECS_TAG(world, Rpc);
    ECS_TAG(world, Command);
    ecs_script(world, { .code = server_code });

    Server server = { .world = world, .rpc = Rpc, .command = Command };
    Client client_1 = {
        .name = "client 1", .server = &server, .is_admin = true };
    Client client_2 = {
        .name = "client 2", .server = &server };

    client_init(&client_1, console_code);
    client_init(&client_2, client_code);

    // Run the async blocks of the client scripts
    for (int i = 0; i < 3; i ++) {
        ecs_progress(client_1.world, 0);
        ecs_progress(client_2.world, 0);
    }

    ecs_fini(client_1.world);
    ecs_fini(client_2.world);
    return ecs_fini(world);

    // Output
    //  client 1 -> server: damage 50 0.5 (25)
    //  client 1: damage: 25
    //  client 1 -> server: heal "player" 25 (true)
    //  client 1 -> server: get_health "player" (75)
    //  client 1: health: 75
    //  client 2 -> server: damage 80 0.25 (60)
    //  client 2: damage: 60
    //  client 2 -> server: heal "player" 1000 (rejected)
    //  client 2: can't heal
}
