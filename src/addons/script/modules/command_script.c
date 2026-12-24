/**
 * @file addons/script/modules/command_script.c
 * @brief Commands for reading and editing managed scripts.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT_SHELL
#include "command.h"

typedef struct {
    char *path;
    ecs_entity_t entity;
} flecs_command_script_elem_t;

static int flecs_command_script_compare(
    const void *a,
    const void *b)
{
    return ecs_os_strcmp(((const flecs_command_script_elem_t*)a)->path,
        ((const flecs_command_script_elem_t*)b)->path);
}

static bool flecs_command_in_scope(
    const ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t scope)
{
    ecs_entity_t cur;
    for (cur = ecs_get_parent(world, e); cur; cur = ecs_get_parent(world, cur)) {
        if (cur == scope) {
            return true;
        }

        if (!scope && cur == EcsFlecs) {
            return false;
        }
    }

    return !scope;
}

static void flecs_command_collect_scripts(
    ecs_world_t *world,
    ecs_entity_t scope,
    bool all,
    ecs_vec_t *out)
{
    ecs_vec_t elems;
    ecs_vec_init_t(NULL, &elems, flecs_command_script_elem_t, 0);

    ecs_iter_t it = ecs_each(world, EcsScript);
    while (ecs_each_next(&it)) {
        EcsScript *s = ecs_field(&it, EcsScript, 0);
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            if (!all && (s[i].template_ || !flecs_command_in_scope(
                world, e, scope)))
            {
                continue;
            }

            flecs_command_script_elem_t *elem = ecs_vec_append_t(
                NULL, &elems, flecs_command_script_elem_t);
            elem->path = ecs_get_path(world, e);
            elem->entity = e;
        }
    }

    flecs_command_script_elem_t *array = ecs_vec_first(&elems);
    int32_t i, count = ecs_vec_count(&elems);
    if (count) {
        qsort(array, (size_t)count, sizeof(flecs_command_script_elem_t),
            flecs_command_script_compare);
    }

    for (i = 0; i < count; i ++) {
        ecs_vec_append_t(NULL, out, ecs_entity_t)[0] = array[i].entity;
        ecs_os_free(array[i].path);
    }

    ecs_vec_fini_t(NULL, &elems, flecs_command_script_elem_t);
}

const EcsScript* flecs_command_get_script(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t e)
{
    if (!flecs_command_check_alive(ctx, e)) {
        return NULL;
    }

    ecs_function_read(ctx, e, ecs_id(EcsScript));
    const EcsScript *s = ecs_get(ctx->world, e, EcsScript);
    if (!s || s->template_) {
        flecs_command_err(ctx, "'%s' is not a script",
            flecs_errstr(ecs_get_path(ctx->world, e)));
        return NULL;
    }

    return s;
}

static void flecs_command_scripts(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_world_t *world = ctx->world;
    ecs_entity_t scope = argc ? flecs_command_arg(argv, 0, ecs_entity_t) :
        flecs_command_scope(world);
    if (argc && scope && !flecs_command_check_alive(ctx, scope)) {
        return;
    }

    ecs_vec_t scripts;
    ecs_function_read(ctx, 0, ecs_id(EcsScript));
    ecs_vec_init_t(NULL, &scripts, ecs_entity_t, 0);
    flecs_command_collect_scripts(world, scope, false, &scripts);

    const ecs_entity_t *entities = ecs_vec_first(&scripts);
    int32_t i, count = ecs_vec_count(&scripts);
    for (i = 0; i < count; i ++) {
        const EcsScript *s = ecs_get(world, entities[i], EcsScript);
        ecs_shell_script_info_t *info = ecs_vec_append_t(
            NULL, result->ptr, ecs_shell_script_info_t);
        info->script = entities[i];
        info->filename = ecs_os_strdup(s->filename);
        info->lines = flecs_command_line_count(s->code);
        info->unsaved = ecs_os_strcmp(s->code ? s->code : "",
            s->saved_code ? s->saved_code : "") != 0;
        info->error = ecs_os_strdup(s->error);
    }

    ecs_vec_fini_t(NULL, &scripts, ecs_entity_t);
}

static void flecs_command_script_read(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    const EcsScript *s = flecs_command_get_script(
        ctx, flecs_command_arg(argv, 0, ecs_entity_t));
    if (s) {
        flecs_command_lines_append(result->ptr, s->code, NULL, -1);
    }
}

static void flecs_command_script_grep_one(
    ecs_entity_t script,
    const EcsScript *s,
    const char *text,
    ecs_vec_t *out)
{
    ecs_size_t len = ecs_os_strlen(text);
    const char *line = s->code ? s->code : "";
    const char *match = strstr(line, text);
    for (int32_t i = 1; match && line[0]; i ++) {
        const char *end = strchr(line, '\n');
        end = end ? end : line + ecs_os_strlen(line);
        if (match + len <= end) {
            char *str = flecs_asprintf("%.*s", (int32_t)(end - line), line);
            ecs_vec_append_t(NULL, out, ecs_shell_script_match_t)[0] =
                (ecs_shell_script_match_t){ script, i, str };
        }

        line = end[0] ? end + 1 : end;
        if (match < line) {
            match = strstr(line, text);
        }
    }
}

static void flecs_command_script_grep(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_world_t *world = ctx->world;
    const char *text = flecs_command_arg(argv, 0, char*);
    if (!text) {
        text = "";
    }

    if (argc > 1) {
        ecs_entity_t script = flecs_command_arg(argv, 1, ecs_entity_t);
        const EcsScript *s = flecs_command_get_script(ctx, script);
        if (s) {
            flecs_command_script_grep_one(script, s, text, result->ptr);
        }
        return;
    }

    ecs_vec_t scripts;
    ecs_function_read(ctx, 0, ecs_id(EcsScript));
    ecs_vec_init_t(NULL, &scripts, ecs_entity_t, 0);
    flecs_command_collect_scripts(
        world, flecs_command_scope(world), false, &scripts);

    const ecs_entity_t *entities = ecs_vec_first(&scripts);
    int32_t i, count = ecs_vec_count(&scripts);
    for (i = 0; i < count; i ++) {
        flecs_command_script_grep_one(entities[i],
            ecs_get(world, entities[i], EcsScript), text, result->ptr);
    }

    ecs_vec_fini_t(NULL, &scripts, ecs_entity_t);
}

static void flecs_command_script_errors(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)argv;
    ecs_world_t *world = ctx->world;
    ecs_vec_t scripts;
    ecs_function_read(ctx, 0, ecs_id(EcsScript));
    ecs_vec_init_t(NULL, &scripts, ecs_entity_t, 0);
    flecs_command_collect_scripts(world, 0, true, &scripts);

    const ecs_entity_t *entities = ecs_vec_first(&scripts);
    int32_t i, count = ecs_vec_count(&scripts);
    for (i = 0; i < count; i ++) {
        const EcsScript *s = ecs_get(world, entities[i], EcsScript);
        if (!s->error) {
            continue;
        }

        ecs_shell_script_error_t *err = ecs_vec_append_t(
            NULL, result->ptr, ecs_shell_script_error_t);
        err->script = entities[i];
        err->error = ecs_os_strdup(s->error);
    }

    ecs_vec_fini_t(NULL, &scripts, ecs_entity_t);
}

static void flecs_command_script_diff(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    const EcsScript *s = flecs_command_get_script(
        ctx, flecs_command_arg(argv, 0, ecs_entity_t));
    if (s) {
        *(char**)result->ptr = flecs_command_diff(
            s->saved_code ? s->saved_code : "", s->code ? s->code : "");
    }
}

static bool flecs_command_disk_changed(
    const EcsScript *s)
{
    if (!s->filename) {
        return false;
    }
    FILE *f = ecs_os_fopen(s->filename, "r");
    if (!f) {
        return false;
    }
    ecs_os_fclose(f);
    char *disk = flecs_load_from_file(s->filename, NULL);
    bool changed = disk && ecs_os_strcmp(disk,
        s->saved_code ? s->saved_code : "");
    ecs_os_free(disk);
    return changed;
}

static void flecs_command_script_disk_changed(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    const EcsScript *s = flecs_command_get_script(
        ctx, flecs_command_arg(argv, 0, ecs_entity_t));
    *(bool*)result->ptr = s && flecs_command_disk_changed(s);
}

static void flecs_command_script_check(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (s) {
        ecs_script_eval_result_t check = {0};
        ecs_script_t *parsed = ecs_script_parse(ctx->world, s->filename,
            flecs_command_arg(argv, 1, char*), NULL, &check);
        if (parsed) {
            ecs_script_free(parsed);
        }
        *(char**)result->ptr = check.error ? check.error : ecs_os_strdup("");
    }
}

static void flecs_command_script_clear(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)result;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    if (!flecs_command_get_script(ctx, script)) {
        return;
    }
    if (!ctx->ctx) {
        ecs_script_clear(ctx->world, script, 0);
    } else if (ecs_script_reset(ctx->world, script, NULL)) {
        flecs_command_fail(ctx);
    }
}

static void flecs_command_script_save(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)result;
    ecs_world_t *world = ctx->world;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (!s) {
        return;
    }

    const char *filename = argc > 1 ?
        flecs_command_arg(argv, 1, char*) : s->filename;
    if (!filename || !filename[0]) {
        flecs_command_err(ctx, "script '%s' has no filename",
            flecs_errstr(ecs_get_path(world, script)));
        return;
    }

    if (s->filename && !ecs_os_strcmp(filename, s->filename)) {
        if (flecs_command_disk_changed(s)) {
            flecs_command_err(ctx, "file '%s' changed on disk since it "
                "was loaded or saved, reload the script before saving",
                filename);
            return;
        }
    } else {
        EcsScript *ms = ecs_get_mut(world, script, EcsScript);
        ecs_os_strset(&ms->filename, filename);
    }

    if (ecs_script_save(world, script)) {
        flecs_command_fail(ctx);
    }
}

static void flecs_command_script_reload(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)result;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (!s) {
        return;
    }

    int r;
    if (s->filename) {
        r = ecs_script_reload(ctx->world, script, NULL);
    } else {
        char *code = ecs_os_strdup(s->code ? s->code : "");
        r = ecs_script_reload(ctx->world, script, code);
        ecs_os_free(code);
    }

    if (r) {
        flecs_command_fail(ctx);
    }
}

void flecs_command_script_import(
    ecs_world_t *world,
    ecs_entity_t scope)
{
    ecs_entity_t string_t = ecs_id(ecs_string_t);
    ecs_entity_t entity_t = ecs_id(ecs_entity_t);
    ecs_entity_t line_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_line_t));
    ecs_entity_t script_info_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_info_t));
    ecs_entity_t script_match_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_match_t));
    ecs_entity_t script_error_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_error_t));

    flecs_command_desc_t commands[] = {
        { "list", flecs_command_scripts, script_info_vec,
            "Scripts in descendants", {
            { "scope", entity_t, true,
                "Scope to search (default: session scope)" }}, .reactive = true },
        { "read", flecs_command_script_read, line_vec,
            "Read the code of a script", {
            { "script", entity_t, false, "Script" }}, .reactive = true },
        { "grep", flecs_command_script_grep, script_match_vec,
            "Find lines in script code", {
            { "text", string_t, false, "Text to find" },
            { "script", entity_t, true,
                "Script (default: scripts in session scope)" }}, .reactive = true },
        { "errors", flecs_command_script_errors, script_error_vec,
            "Scripts with errors", .reactive = true },
        { "check", flecs_command_script_check, string_t,
            "Check script syntax", {
            { "script", entity_t, false, "Script" },
            { "code", string_t, false, "Code" }}},
        { "clear", flecs_command_script_clear, 0,
            "Clear entities created by a script", {
            { "script", entity_t, false, "Script" }}},
        { "reset", flecs_command_script_clear, 0,
            "Recreate entities from the current script code", {
            { "script", entity_t, false, "Script" }}, (void*)1 },
        { "disk_changed", flecs_command_script_disk_changed,
            ecs_id(ecs_bool_t), "Check for external changes to a file", {
            { "script", entity_t, false, "Script" }}},
        { "diff", flecs_command_script_diff, string_t,
            "Changes since the script was loaded or saved", {
            { "script", entity_t, false, "Script" }}, .reactive = true },
        { "save", flecs_command_script_save, 0, "Save script to file", {
            { "script", entity_t, false, "Script" },
            { "filename", string_t, true,
                "File to save to (default: script file)" }}},
        { "reload", flecs_command_script_reload, 0,
            "Reload script from file", {
            { "script", entity_t, false, "Script" }}},
    };

    flecs_command_register(world, scope, commands,
        ECS_SIZEOF(commands) / ECS_SIZEOF(flecs_command_desc_t));
}

#endif
