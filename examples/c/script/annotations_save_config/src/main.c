#include <annotations_save_config.h>
#include <stdio.h>

/* This example shows how to use custom annotations to select which members of a
 * component are written to a save game, and which to a config file.
 *
 * Flecs doesn't know what @Save and @Config mean. An annotation adds a tag to
 * the member entity, and the application decides what to do with it. */

const char *types =
    "struct Health(\n"
    "  @Save value: f32\n"
    "  @Save max: f32\n"
    "  regen: f32\n" // Not annotated, always comes from the level
    ")\n"
    "\n"
    "struct Graphics(\n"
    "  @Config fov: f32\n"
    "  @Config vsync: bool\n"
    "  frame: i32\n"
    ")\n"
    ;

const char *level =
    "player { Health: {value: 100, max: 100, regen: 5} }\n"
    "settings { Graphics: {fov: 60, vsync: true} }\n"
    ;

// Must match the members in the script
typedef struct {
    float value, max, regen;
} Health;

typedef struct {
    float fov;
    bool vsync;
    int32_t frame;
} Graphics;

// Write all members with the provided tag, one per line:
//   <entity> <component> <member> <value>
char* write_members(ecs_world_t *world, ecs_entity_t tag) {
    ecs_strbuf_t buf = ECS_STRBUF_INIT;

    // Find the members that have the tag
    ecs_iter_t mit = ecs_each_id(world, tag);
    while (ecs_each_next(&mit)) {
        for (int m = 0; m < mit.count; m ++) {
            ecs_entity_t component = ecs_get_parent(world, mit.entities[m]);
            const char *name = ecs_get_name(world, mit.entities[m]);
            const ecs_member_t *member = component && name
                ? ecs_struct_get_member(world, component, name)
                : NULL;
            if (!member) {
                continue; // Tag was added to something that's not a member
            }

            char *component_path = ecs_get_path(world, component);

            // Find the entities that have the component
            ecs_iter_t it = ecs_each_id(world, component);
            while (ecs_each_next(&it)) {
                for (int i = 0; i < it.count; i ++) {
                    const void *ptr = ecs_get_id(
                        world, it.entities[i], component);
                    char *path = ecs_get_path(world, it.entities[i]);
                    char *value = ecs_ptr_to_json(
                        world, member->type, ECS_OFFSET(ptr, member->offset));
                    ecs_strbuf_append(&buf, "%s %s %s %s\n",
                        path, component_path, member->name, value);
                    ecs_os_free(value);
                    ecs_os_free(path);
                }
            }

            ecs_os_free(component_path);
        }
    }

    return ecs_strbuf_get(&buf);
}

// Copy the next word to out, return the text after it
const char* next_word(const char *ptr, char *out, size_t size) {
    size_t len = strcspn(ptr, " ");
    snprintf(out, size, "%.*s", (int)len, ptr);
    ptr += len;
    return ptr + strspn(ptr, " ");
}

// Read a line that was written by write_members. This only changes a single
// member. Don't use ecs_world_from_json to load a partial save, as it removes
// components that aren't in the JSON.
bool read_member(ecs_world_t *world, ecs_entity_t tag, const char *line) {
    char entity_path[128], component_path[128], name[64];
    const char *value = next_word(line, entity_path, sizeof(entity_path));
    value = next_word(value, component_path, sizeof(component_path));
    value = next_word(value, name, sizeof(name));

    ecs_entity_t entity = ecs_lookup(world, entity_path);
    ecs_entity_t component = ecs_lookup(world, component_path);
    if (!entity || !component || !ecs_has_id(world, entity, component)) {
        return false;
    }

    // Only load members that (still) have the tag
    const ecs_member_t *member = ecs_struct_get_member(world, component, name);
    if (!member || !ecs_has_id(world, member->member, tag)) {
        return false;
    }

    void *ptr = ecs_get_mut_id(world, entity, component);
    if (!ecs_ptr_from_json(world, member->type,
        ECS_OFFSET(ptr, member->offset), value, NULL))
    {
        return false;
    }

    ecs_modified_id(world, entity, component);
    return true;
}

void read_members(ecs_world_t *world, ecs_entity_t tag, const char *text) {
    while (*text) {
        const char *end = strchr(text, '\n');
        int len = end ? (int)(end - text) : (int)strlen(text);
        char line[512];
        snprintf(line, sizeof(line), "%.*s", len, text);
        if (!read_member(world, tag, line)) {
            printf("skipped: %s\n", line);
        }
        text += len + (end != NULL);
    }
}

typedef struct {
    ecs_world_t *world;
    ecs_entity_t save, config, health, graphics;
} Game;

Game start_game(int argc, char *argv[]) {
    ecs_world_t *world = ecs_init_w_args(argc, argv);

    // Tags must exist before the script that uses them as annotation
    ECS_TAG(world, Save);
    ECS_TAG(world, Config);

    // The script adds the members to the components
    ECS_COMPONENT(world, Health);
    ECS_COMPONENT(world, Graphics);

    ecs_script_run(world, "types", types, NULL);
    ecs_script_run(world, "level", level, NULL);

    return (Game){ world, Save, Config, ecs_id(Health), ecs_id(Graphics) };
}

int main(int argc, char *argv[]) {
    Game game = start_game(argc, argv);

    // Change values while playing
    Health *h = ecs_get_mut_id(
        game.world, ecs_lookup(game.world, "player"), game.health);
    h->value = 30;
    h->regen = 50;

    Graphics *g = ecs_get_mut_id(
        game.world, ecs_lookup(game.world, "settings"), game.graphics);
    g->fov = 90;
    g->vsync = false;
    g->frame = 1000;

    // An application would write these to different files
    char *save = write_members(game.world, game.save);
    char *config = write_members(game.world, game.config);
    printf("save:\n%s\nconfig:\n%s\n", save, config);
    ecs_fini(game.world);

    // Start a new game, and load both on top of the level
    game = start_game(argc, argv);
    read_members(game.world, game.save, save);
    read_members(game.world, game.config, config);
    ecs_os_free(save);
    ecs_os_free(config);

    // A config can't change members that aren't marked with @Config
    read_members(game.world, game.config, "player Health value 9999\n");

    const Health *health = ecs_get_id(
        game.world, ecs_lookup(game.world, "player"), game.health);
    printf("Health: {value: %.0f, max: %.0f, regen: %.0f}\n",
        (double)health->value, (double)health->max, (double)health->regen);

    const Graphics *graphics = ecs_get_id(
        game.world, ecs_lookup(game.world, "settings"), game.graphics);
    printf("Graphics: {fov: %.0f, vsync: %s, frame: %d}\n",
        (double)graphics->fov, graphics->vsync ? "true" : "false",
        graphics->frame);

    return ecs_fini(game.world);

    // Output
    //  save:
    //  player Health value 30
    //  player Health max 100
    //
    //  config:
    //  settings Graphics fov 90
    //  settings Graphics vsync false
    //
    //  skipped: player Health value 9999
    //  Health: {value: 30, max: 100, regen: 5}
    //  Graphics: {fov: 90, vsync: false, frame: 0}
}
