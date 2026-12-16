#include <script_edit.h>
#include <assert.h>
#include <string.h>

int main(void) {
    ecs_world_t *world = ecs_mini();
    ECS_IMPORT(world, FlecsScript);
    ecs_script_t *script = ecs_script_parse(world, "test", "foo {}", NULL, NULL);
    assert(script != NULL);
    if (ecs_script_eval(script, NULL, NULL)) {
        return 1;
    }
    ecs_entity_t foo = ecs_lookup(world, "foo");
    assert(foo != 0);

    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    assert(edits != NULL);
    if (ecs_script_edits_rename(edits, foo, "bar")) {
        return 1;
    }
    char *result = ecs_script_edits_apply(edits);
    assert(result && strcmp(result, "bar {}") == 0);
    ecs_os_free(result);
    ecs_script_edits_free(edits);

    ecs_script_free(script);
    return ecs_fini(world);
}
