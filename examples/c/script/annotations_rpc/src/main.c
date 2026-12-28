#include <annotations_rpc.h>
#include <stdio.h>

/* This example shows how to use custom annotations to select which functions
 * can be called over a network:
 * - @Command functions are called by a client, and run on the server
 * - @Rpc functions are called by the server, and run on all clients
 *
 * The server and the two clients each have their own world. For each annotated
 * function, the other side gets a function with the same name that sends the
 * call as a message. This lets scripts call remote functions like any other
 * function.
 *
 * The worlds are in the same process. An application would send the messages
 * over a network. */

#define CLIENT_COUNT (2)

// Script that is used by both the server and the clients
const char *shared_code =
    "struct Health(value: f32)\n"
    "\n"
    "player { Health: {100} }\n"
    ;

const char *server_code =
    "@Command\n"
    "fn attack(target: entity, damage: f32) {\n"
    "  target[Health].value -= damage\n"
    "  set_health(target, target[Health].value)\n" // Runs on all clients
    "}\n"
    "\n"
    "@Command\n"
    "fn say(msg: string) {\n"
    "  show_message(msg)\n"
    "}\n"
    "\n"
    // Not annotated, can't be called by clients
    "fn reset(target: entity) {\n"
    "  target[Health].value = 100\n"
    "}\n"
    ;

const char *client_code =
    "@Rpc\n"
    "fn set_health(target: entity, value: f32) {\n"
    "  target[Health].value = value\n"
    "  print(\"health is {value}\")\n"
    "}\n"
    "\n"
    "@Rpc\n"
    "fn show_message(msg: string) {\n"
    "  print(msg)\n"
    "}\n"
    ;

// Scripts with calls to the server, for example entered in a console
const char *client_calls[CLIENT_COUNT] = {
    "attack(player, 30)\n"
    "say(\"hello from client 1\")\n",

    "attack(player, 20)\n"
};

// The server or a client
typedef struct Peer {
    const char *name;
    ecs_world_t *world;
    ecs_entity_t annotation; // Functions that can be called by other peers
    struct Peer *peers;      // Peers that calls are sent to
    int peer_count;
    ecs_strbuf_t inbox;      // Received messages, one per line
} Peer;

// Implementation of functions that run on other peers. Sends a message with the
// function name, followed by the arguments as JSON:
//   attack "player" 30
void remote_call(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)result;
    Peer *self = ctx->ctx;

    // Entities are sent as path, since each world has different entity ids
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_append(&buf, "%s", ecs_get_name(ctx->world, ctx->function));
    for (int32_t i = 0; i < argc; i ++) {
        char *arg = ecs_ptr_to_json(ctx->world, argv[i].type, argv[i].ptr);
        ecs_strbuf_append(&buf, " %s", arg);
        ecs_os_free(arg);
    }

    char *msg = ecs_strbuf_get(&buf);
    printf("%s: send %s\n", self->name, msg);
    for (int p = 0; p < self->peer_count; p ++) {
        ecs_strbuf_append(&self->peers[p].inbox, "%s\n", msg);
    }
    ecs_os_free(msg);
}

// For each annotated function of a peer, create a function that calls it
void create_remote_functions(Peer *self, const Peer *peer) {
    ecs_iter_t it = ecs_each_id(peer->world, peer->annotation);
    while (ecs_each_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            const EcsScriptFunction *f = ecs_get(
                peer->world, it.entities[i], EcsScriptFunction);
            if (!f) {
                continue;
            }

            // Remote functions don't return a value, as this would require
            // waiting for a reply. See the async_await_c example for how to
            // create functions that wait.
            ecs_function_desc_t desc = {
                .name = ecs_get_name(peer->world, it.entities[i]),
                .callback = remote_call,
                .ctx = self,
                .is_mut = true // Function has side effects
            };

            const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
            for (int p = 0; p < ecs_vec_count(&f->params); p ++) {
                char *type = ecs_get_path(peer->world, params[p].type);
                desc.params[p].name = params[p].name;
                desc.params[p].type = ecs_lookup(self->world, type);
                ecs_os_free(type);
            }

            ecs_function_init(self->world, &desc);
        }
    }
}

// Call the function in a message. Returns false if the message isn't valid.
bool receive(const Peer *self, const char *msg) {
    ecs_world_t *world = self->world;

    char name[128];
    size_t len = strcspn(msg, " ");
    snprintf(name, sizeof(name), "%.*s", (int)len, msg);

    // Always check the annotation, as the sender can't be trusted
    ecs_entity_t function = ecs_lookup(world, name);
    const EcsScriptFunction *f = function
        ? ecs_get(world, function, EcsScriptFunction)
        : NULL;
    if (!f || !ecs_has_id(world, function, self->annotation)) {
        return false;
    }

    // Parse arguments with the types of the function parameters. Arguments are
    // only parsed as values and never as script, so that the sender can't run
    // other functions.
    int32_t argc = 0, param_count = ecs_vec_count(&f->params);
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    ecs_value_t argv[FLECS_SCRIPT_FUNCTION_ARGS_MAX];
    const char *ptr = &msg[len];
    ptr += strspn(ptr, " ");
    while (ptr && *ptr && argc < param_count) {
        argv[argc] = ecs_value_new(world, params[argc].type);
        ptr = ecs_ptr_from_json(
            world, params[argc].type, argv[argc].ptr, ptr, NULL);
        ptr = ptr ? ptr + strspn(ptr, " ") : NULL;
        argc ++;
    }

    ecs_value_t result = {0};
    bool ok = ptr && !*ptr && argc == param_count &&
        !ecs_function_call(world, function, argc, argv, &result);
    if (result.ptr) {
        ecs_value_fini(world, &result);
    }

    for (int32_t i = 0; i < argc; i ++) {
        ecs_value_fini(world, &argv[i]);
    }

    return ok;
}

void process_messages(Peer *self) {
    char *messages = ecs_strbuf_get(&self->inbox);
    char *msg = messages;
    while (msg && *msg) {
        char *end = strchr(msg, '\n');
        *end = '\0';
        if (!receive(self, msg)) {
            printf("%s: rejected %s\n", self->name, msg);
        }
        msg = end + 1;
    }
    ecs_os_free(messages);
}

void print(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)result;
    Peer *self = ctx->ctx;
    printf("%s: %s\n", self->name, *(char**)argv[0].ptr);
}

void peer_init(Peer *self, const char *annotation) {
    self->world = ecs_init();

    // Tag must exist before the script that uses it as annotation
    self->annotation = ecs_entity(self->world, { .name = annotation });

    ecs_function(self->world, {
        .name = "print",
        .params = {{ .name = "msg", .type = ecs_id(ecs_string_t) }},
        .callback = print,
        .ctx = self,
        .is_mut = true
    });

    ecs_script(self->world, { .code = shared_code });
}

int main(void) {
    Peer server = { .name = "server" };
    Peer clients[CLIENT_COUNT] = {
        { .name = "client 1", .peers = &server, .peer_count = 1 },
        { .name = "client 2", .peers = &server, .peer_count = 1 }
    };
    server.peers = clients;
    server.peer_count = CLIENT_COUNT;

    peer_init(&server, "Command");
    for (int c = 0; c < CLIENT_COUNT; c ++) {
        peer_init(&clients[c], "Rpc");
        ecs_script(clients[c].world, { .code = client_code });
    }

    // Functions must exist before the script that calls them
    create_remote_functions(&server, &clients[0]);
    ecs_script(server.world, { .code = server_code });
    for (int c = 0; c < CLIENT_COUNT; c ++) {
        create_remote_functions(&clients[c], &server);
    }

    // Clients call functions on the server
    for (int c = 0; c < CLIENT_COUNT; c ++) {
        ecs_script_run(clients[c].world, "calls", client_calls[c], NULL);
    }

    // Message from a modified client, calls a function without @Command
    ecs_strbuf_append(&server.inbox, "reset \"player\"\n");

    // The server runs the calls, and calls functions on the clients
    process_messages(&server);
    for (int c = 0; c < CLIENT_COUNT; c ++) {
        process_messages(&clients[c]);
    }

    for (int c = 0; c < CLIENT_COUNT; c ++) {
        ecs_fini(clients[c].world);
    }
    return ecs_fini(server.world);

    // Output
    //  client 1: send attack "player" 30
    //  client 1: send say "hello from client 1"
    //  client 2: send attack "player" 20
    //  server: send set_health "player" 70
    //  server: send show_message "hello from client 1"
    //  server: send set_health "player" 50
    //  server: rejected reset "player"
    //  client 1: health is 70
    //  client 1: hello from client 1
    //  client 1: health is 50
    //  client 2: health is 70
    //  client 2: hello from client 1
    //  client 2: health is 50
}
