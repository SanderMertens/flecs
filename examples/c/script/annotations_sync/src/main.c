#include <annotations_sync.h>
#include <stdio.h>

/* This example shows how to use a custom annotation with a value to select which
 * members are sent from a server to a client, and how often.
 *
 * The server and client are two worlds in the same process. An application would
 * send the messages over a network. */

const char *code =
    "struct Player(\n"
    "  @Sync(rate: 4) x: f32\n"  // Send at most 4 times per second
    "  @Sync(rate: 1) health: f32\n"
    "  cooldown: f32\n"          // Not annotated, only exists on the server
    ")\n"
    "\n"
    "player { Player: {x: 0, health: 100, cooldown: 3} }\n"
    ;

// Annotation value
typedef struct {
    float rate;
} Sync;

// Must match the members in the script
typedef struct {
    float x, health, cooldown;
} Player;

ECS_COMPONENT_DECLARE(Sync);
ECS_COMPONENT_DECLARE(Player);

// Context for a system that sends a single member
typedef struct {
    ecs_world_t *client;
    ecs_entity_t component;
    ecs_entity_t member;
} SyncCtx;

// Copy the next word to out, return the text after it
const char* next_word(const char *ptr, char *out, size_t size) {
    size_t len = strcspn(ptr, " ");
    snprintf(out, size, "%.*s", (int)len, ptr);
    ptr += len;
    return ptr + strspn(ptr, " ");
}

// Client: apply <entity> <component> <member> <value>
void receive(ecs_world_t *client, const char *msg) {
    char entity_path[128], component_path[128], name[64];
    const char *value = next_word(msg, entity_path, sizeof(entity_path));
    value = next_word(value, component_path, sizeof(component_path));
    value = next_word(value, name, sizeof(name));

    ecs_entity_t entity = ecs_lookup(client, entity_path);
    ecs_entity_t component = ecs_lookup(client, component_path);
    if (!entity || !component || !ecs_has_id(client, entity, component)) {
        return;
    }

    // Don't let messages change members that aren't synced
    const ecs_member_t *member = ecs_struct_get_member(client, component, name);
    if (!member || !ecs_has(client, member->member, Sync)) {
        printf("client: rejected '%s'\n", msg);
        return;
    }

    void *ptr = ecs_get_mut_id(client, entity, component);
    if (ecs_ptr_from_json(client, member->type,
        ECS_OFFSET(ptr, member->offset), value, NULL))
    {
        ecs_modified_id(client, entity, component);
    }
}

// Server: send a member of all entities with the component
void SendMember(ecs_iter_t *it) {
    // Skip if the component didn't change since the last time the system ran.
    // Changes are detected per component, not per member.
    if (!ecs_iter_changed(it)) {
        return;
    }

    SyncCtx *ctx = it->ctx;
    const ecs_member_t *member = ecs_struct_get_member(
        it->world, ctx->component, ecs_get_name(it->world, ctx->member));

    for (int i = 0; i < it->count; i ++) {
        const void *ptr = ecs_get_id(
            it->world, it->entities[i], ctx->component);
        char *entity_path = ecs_get_path(it->world, it->entities[i]);
        char *component_path = ecs_get_path(it->world, ctx->component);
        char *value = ecs_ptr_to_json(
            it->world, member->type, ECS_OFFSET(ptr, member->offset));

        char msg[512];
        snprintf(msg, sizeof(msg), "%s %s %s %s",
            entity_path, component_path, member->name, value);
        printf("server: %s\n", msg);
        receive(ctx->client, msg);

        ecs_os_free(value);
        ecs_os_free(component_path);
        ecs_os_free(entity_path);
    }
}

// Create a system for each member with @Sync
void create_sync_systems(ecs_world_t *server, ecs_world_t *client) {
    ecs_query_t *q = ecs_query(server, {
        .terms = {{ ecs_id(Sync) }, { ecs_id(EcsMember), .inout = EcsInOutNone }}
    });

    ecs_iter_t it = ecs_query_iter(server, q);
    while (ecs_query_next(&it)) {
        const Sync *sync = ecs_field(&it, Sync, 0);
        for (int i = 0; i < it.count; i ++) {
            SyncCtx *ctx = ecs_os_malloc_t(SyncCtx);
            ctx->client = client;
            ctx->member = it.entities[i];
            ctx->component = ecs_get_parent(server, it.entities[i]);

            ecs_system(server, {
                .phase = EcsOnStore,
                .query.terms = {{ ctx->component, .inout = EcsIn }},
                .query.flags = EcsQueryDetectChanges,
                .callback = SendMember,
                .interval = 1.0f / sync[i].rate,
                .ctx = ctx,
                .ctx_free = ecs_os_api.free_
            });
        }
    }

    ecs_query_fini(q);
}

ecs_world_t* create_world(int argc, char *argv[]) {
    ecs_world_t *world = ecs_init_w_args(argc, argv);

    ECS_COMPONENT_DEFINE(world, Sync);
    ecs_struct(world, {
        .entity = ecs_id(Sync),
        .members = {{ .name = "rate", .type = ecs_id(ecs_f32_t) }}
    });

    // The script adds the members to the component
    ECS_COMPONENT_DEFINE(world, Player);

    ecs_script_run(world, "player", code, NULL);
    return world;
}

int main(int argc, char *argv[]) {
    ecs_world_t *server = create_world(argc, argv);
    ecs_world_t *client = create_world(argc, argv);
    create_sync_systems(server, client);

    // Run the server for one second. The position changes every frame.
    ecs_entity_t e = ecs_lookup(server, "player");
    for (int frame = 0; frame < 8; frame ++) {
        Player *p = ecs_get_mut(server, e, Player);
        p->x += 1;
        p->health -= 5;
        p->cooldown -= 0.125f;
        ecs_modified(server, e, Player);
        ecs_progress(server, 0.125f);
    }

    // Nothing is sent while nothing changes
    for (int frame = 0; frame < 8; frame ++) {
        ecs_progress(server, 0.125f);
    }

    receive(client, "player Player cooldown 0");

    const Player *p = ecs_get(client, ecs_lookup(client, "player"), Player);
    printf("client: Player: {x: %.0f, health: %.0f, cooldown: %.0f}\n",
        (double)p->x, (double)p->health, (double)p->cooldown);

    ecs_fini(client);
    return ecs_fini(server);

    // Output
    //  server: player Player x 2
    //  server: player Player x 4
    //  server: player Player x 6
    //  server: player Player x 8
    //  server: player Player health 60
    //  client: rejected 'player Player cooldown 0'
    //  client: Player: {x: 8, health: 60, cooldown: 3}
}
