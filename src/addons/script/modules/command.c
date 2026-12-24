/**
 * @file addons/script/modules/command.c
 * @brief Command sessions, parsing and running commands.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT_SHELL
#include "command.h"

ECS_COMPONENT_DECLARE(EcsScriptShell);
ECS_COMPONENT_DECLARE(EcsCommandSession);
ECS_COMPONENT_DECLARE(ecs_shell_resource_t);
ECS_COMPONENT_DECLARE(ecs_shell_param_info_t);
ECS_COMPONENT_DECLARE(ecs_shell_info_t);
ECS_COMPONENT_DECLARE(ecs_shell_tree_node_t);
ECS_COMPONENT_DECLARE(ecs_shell_component_value_t);
ECS_COMPONENT_DECLARE(ecs_shell_entity_info_t);
ECS_COMPONENT_DECLARE(ecs_shell_doc_info_t);
ECS_COMPONENT_DECLARE(ecs_shell_query_row_t);
ECS_COMPONENT_DECLARE(ecs_shell_grep_match_t);
ECS_COMPONENT_DECLARE(ecs_shell_script_info_t);
ECS_COMPONENT_DECLARE(ecs_shell_script_line_t);
ECS_COMPONENT_DECLARE(ecs_shell_script_match_t);
#ifdef FLECS_SCRIPT_EDIT
ECS_COMPONENT_DECLARE(ecs_shell_script_location_t);
ECS_COMPONENT_DECLARE(ecs_shell_script_value_t);
#endif
ECS_COMPONENT_DECLARE(ecs_shell_script_error_t);
#ifdef FLECS_SCRIPT_INPUT
ECS_COMPONENT_DECLARE(ecs_shell_pointer_state_t);
ECS_COMPONENT_DECLARE(ecs_script_event_result_t);
#endif

typedef struct EcsCommandState {
    ecs_entity_t session;
} EcsCommandState;

static ECS_COMPONENT_DECLARE(EcsCommandState);

#define FLECS_COMMAND_RESOURCE_ROOT ".flecs"
#define FLECS_COMMAND_RESOURCE_DIR ".flecs/shell"

static void flecs_command_strings_fini(
    ecs_vec_t *strings)
{
    char **array = ecs_vec_first(strings);
    int32_t i, count = ecs_vec_count(strings);
    for (i = 0; i < count; i ++) {
        ecs_os_free(array[i]);
    }

    ecs_vec_fini_t(NULL, strings, char*);
}

static void flecs_command_resources_fini(
    EcsCommandSession *s)
{
    ecs_shell_resource_t *array = ecs_vec_first(&s->resources);
    int32_t i, count = ecs_vec_count(&s->resources);
    for (i = 0; i < count; i ++) {
        char *file = flecs_asprintf("%s/%s", s->resource_path, array[i].name);
        ecs_os_remove(file);
        ecs_os_free(file);
        ecs_os_free(array[i].name);
        ecs_os_free(array[i].content_type);
    }

    ecs_vec_fini_t(NULL, &s->resources, ecs_shell_resource_t);

    if (s->resource_path) {
        ecs_os_rmdir(s->resource_path);
        ecs_os_free(s->resource_path);
        s->resource_path = NULL;
    }
}

void flecs_command_history_clear(
    EcsCommandSession *s)
{
    flecs_command_strings_fini(&s->history);
    flecs_command_strings_fini(&s->results);
}

static ECS_CTOR(EcsScriptShell, ptr, {
    ptr->edit_width = 0;
    ecs_vec_init_t(NULL, &ptr->command_paths, ecs_entity_t, 0);
})

static ECS_COPY(EcsScriptShell, dst, src, {
    ecs_vec_fini_t(NULL, &dst->command_paths, ecs_entity_t);
    dst->edit_width = src->edit_width;
    dst->command_paths = ecs_vec_copy_t(
        NULL, &src->command_paths, ecs_entity_t);
})

static ECS_MOVE(EcsScriptShell, dst, src, {
    ecs_vec_fini_t(NULL, &dst->command_paths, ecs_entity_t);
    *dst = *src;
    ecs_os_zeromem(src);
})

static ECS_DTOR(EcsScriptShell, ptr, {
    ecs_vec_fini_t(NULL, &ptr->command_paths, ecs_entity_t);
})

static ECS_MOVE(EcsCommandSession, dst, src, {
    flecs_command_history_clear(dst);
    flecs_command_resources_fini(dst);
    *dst = *src;
    ecs_os_zeromem(src);
})

static ECS_DTOR(EcsCommandSession, ptr, {
    flecs_command_history_clear(ptr);
    flecs_command_resources_fini(ptr);
})

ecs_entity_t ecs_shell_get_session(
    const ecs_world_t *world)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ecs_get_world(world);
    if (!ecs_id(EcsCommandState)) {
        return 0;
    }

    const EcsCommandState *state = ecs_singleton_get(world, EcsCommandState);
    if (!state) {
        return 0;
    }

    return state->session;
error:
    return 0;
}

EcsCommandSession* flecs_command_session(
    const ecs_function_ctx_t *ctx)
{
    ecs_entity_t session = ecs_shell_get_session(ctx->world);
    if (!session) {
        flecs_command_err(ctx, "command can only run in a shell session");
        return NULL;
    }

    return ecs_get_mut(ctx->world, session, EcsCommandSession);
}

ecs_entity_t flecs_command_scope(
    const ecs_world_t *world)
{
    ecs_entity_t session = ecs_shell_get_session(world);
    if (!session) {
        return 0;
    }

    const EcsCommandSession *s = ecs_get(world, session, EcsCommandSession);
    if (!s || !s->scope || !ecs_is_alive(world, s->scope)) {
        return 0;
    }

    return s->scope;
}

ecs_entity_t flecs_command_resolve(
    const ecs_world_t *world,
    const char *name)
{
    const EcsScriptShell *shell = ecs_singleton_get(world, EcsScriptShell);
    if (!shell) {
        return 0;
    }

    const ecs_entity_t *paths = ecs_vec_first(&shell->command_paths);
    int32_t i, count = ecs_vec_count(&shell->command_paths);
    for (i = 0; i < count; i ++) {
        if (!paths[i] || !ecs_is_alive(world, paths[i])) {
            continue;
        }

        ecs_entity_t function = ecs_lookup_path_w_sep(
            world, paths[i], name, ".", NULL, false);
        if (function && ecs_has(world, function, EcsScriptFunction)) {
            return function;
        }
    }

    return 0;
}

ecs_entity_t flecs_command_lookup(
    const ecs_world_t *world,
    const char *name)
{
    ecs_entity_t scope = flecs_command_scope(world);
    ecs_entity_t result = 0;
    if (scope) {
        result = ecs_lookup_path_w_sep(world, scope, name, ".", NULL, true);
    }

    if (!result) {
        result = ecs_lookup(world, name);
    }

    return result;
}

static ecs_entity_t flecs_command_lookup_action(
    const ecs_world_t *world,
    const char *name,
    void *ctx)
{
    (void)ctx;
    return flecs_command_lookup(world, name);
}

int flecs_command_parse_value(
    ecs_world_t *world,
    const char *expr,
    ecs_value_t *value,
    bool partial)
{
    ecs_expr_eval_desc_t desc = {
        .name = "command",
        .type = value->type,
        .lookup_action = flecs_command_lookup_action,
        .partial = partial
    };

    const char *ptr = ecs_expr_run(world, expr, value, &desc);
    if (!ptr) {
        return -1;
    }

    while (isspace(ptr[0])) {
        ptr ++;
    }

    if (ptr[0]) {
        ecs_err("unexpected '%s' after value '%s'", ptr, expr);
        return -1;
    }

    return 0;
}

void flecs_command_fail(
    const ecs_function_ctx_t *ctx)
{
    flecs_script_runtime_get(ctx->world)->error = true;
}

bool flecs_command_valid(
    const ecs_function_ctx_t *ctx,
    char *err)
{
    if (!err) {
        return true;
    }

    flecs_command_err(ctx, "%s", err);
    ecs_os_free(err);
    return false;
}

bool flecs_command_check_alive(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t entity)
{
    return flecs_command_valid(ctx, flecs_validate_entity(ctx->world, entity));
}

bool flecs_command_check_id(
    const ecs_function_ctx_t *ctx,
    ecs_id_t id)
{
    return flecs_command_valid(ctx, flecs_validate_id(ctx->world, id));
}

ecs_entity_t flecs_command_value_type(
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_entity_t type = ecs_get_typeid(world, id);
    return type && ecs_has(world, type, EcsTypeSerializer) &&
        !flecs_hooks_illegal(ecs_get_type_info(world, type),
            ECS_TYPE_HOOK_CTOR_ILLEGAL|ECS_TYPE_HOOK_COPY_ILLEGAL) ? type : 0;
}

int flecs_command_parse_component(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t e,
    ecs_id_t id,
    const char *expr,
    ecs_value_t *value)
{
    ecs_world_t *world = ctx->world;
    ecs_entity_t type = flecs_command_value_type(world, id);
    if (!type) {
        flecs_command_err(ctx, "cannot assign a value to '%s'",
            flecs_errstr(ecs_id_str(world, id)));
        return -1;
    }

    *value = ecs_value_new(world, type);
    const void *cur = ecs_get_id(world, e, id);
    if (cur) {
        ecs_ptr_copy(world, type, value->ptr, cur);
    }

    if (flecs_command_parse_value(world, expr ? expr : "", value, true)) {
        ecs_value_fini(world, value);
        flecs_command_fail(ctx);
        return -1;
    }

    if (cur && (id == ecs_id(EcsScriptMutVar) ||
        id == ecs_id(EcsScriptConstVar)))
    {
        ecs_value_t *next = value->ptr;
        const ecs_value_t *prev = ecs_get_id(world, e, id);
        if (prev && prev->type && prev->type != next->type) {
            ecs_value_t converted = ecs_value_new(world, prev->type);
            ecs_meta_cursor_t cursor = ecs_meta_cursor(
                world, converted.type, converted.ptr);
            if (!next->ptr || ecs_meta_set_value(&cursor, next)) {
                ecs_value_fini(world, &converted);
                ecs_value_fini(world, value);
                flecs_command_fail(ctx);
                return -1;
            }
            ecs_value_fini(world, next);
            *next = converted;
        }
    }

    return 0;
}

void flecs_command_children(
    ecs_world_t *world,
    ecs_entity_t parent,
    ecs_vec_t *children)
{
    ecs_iter_t it = ecs_children(world, parent);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            if (!parent && ecs_get_parent(world, e)) {
                continue;
            }

            ecs_vec_append_t(NULL, children, ecs_entity_t)[0] = e;
        }
    }
}

void flecs_command_descendants(
    ecs_world_t *world,
    ecs_entity_t scope,
    int32_t depth,
    flecs_command_visit_t visit,
    void *ctx)
{
    ecs_vec_t children;
    ecs_vec_init_t(NULL, &children, ecs_entity_t, 0);
    flecs_command_children(world, scope, &children);

    ecs_entity_t *entities = ecs_vec_first(&children);
    int32_t i, count = ecs_vec_count(&children);
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = entities[i];
        if (!ecs_is_alive(world, e)) {
            continue;
        }

        visit(world, e, depth, ctx);

        if (!scope && e == EcsFlecs) {
            continue;
        }

        flecs_command_descendants(world, e, depth + 1, visit, ctx);
    }

    ecs_vec_fini_t(NULL, &children, ecs_entity_t);
}

int32_t flecs_command_line_count(
    const char *code)
{
    if (!code || !code[0]) {
        return 0;
    }

    int32_t count = 1;
    const char *ptr;
    for (ptr = code; ptr[0]; ptr ++) {
        if (ptr[0] == '\n' && ptr[1]) {
            count ++;
        }
    }

    return count;
}

void flecs_command_lines_append(
    ecs_vec_t *lines,
    const char *code,
    int32_t first,
    int32_t last)
{
    if (!code) {
        return;
    }

    const char *ptr = code;
    int32_t line = 1;
    while (ptr[0] && (last < 0 || line <= last)) {
        const char *end = strchr(ptr, '\n');
        if (!end) {
            end = ptr + ecs_os_strlen(ptr);
        }

        if (line >= first) {
            ecs_shell_script_line_t *l = ecs_vec_append_t(
                NULL, lines, ecs_shell_script_line_t);
            l->line = line;
            l->text = flecs_asprintf("%.*s",
                flecs_ito(int32_t, end - ptr), ptr);
        }

        if (!end[0]) {
            break;
        }

        ptr = end + 1;
        line ++;
    }
}

static const char* flecs_command_skip_string(
    const char *ptr)
{
    ecs_assert(ptr[0] == '"', ECS_INTERNAL_ERROR, NULL);
    ptr ++;
    while (ptr[0] && ptr[0] != '"') {
        if (ptr[0] == '\\' && ptr[1]) {
            ptr ++;
        }
        ptr ++;
    }

    return ptr[0] ? ptr + 1 : NULL;
}

static char* flecs_command_unescape(
    const char *start,
    const char *end)
{
    char *result = ecs_os_malloc(flecs_ito(int32_t, end - start) + 1);
    char *out = result;
    const char *ptr = start;
    while (ptr < end) {
        if (ptr[0] == '\\') {
            int32_t len;
            const char *next = flecs_chrparse(ptr, out, &len);
            if (!next) {
                ecs_err("invalid escape sequence '\\%c'", ptr[1]);
                ecs_os_free(result);
                return NULL;
            }

            ptr = next;
            out += len;
        } else {
            out[0] = ptr[0];
            ptr ++;
            out ++;
        }
    }

    out[0] = '\0';
    return result;
}

static const char* flecs_command_parse_group(
    const char *ptr)
{
    char closers[64];
    int32_t depth = 0;
    while (ptr[0]) {
        char ch = ptr[0];
        if (!depth && (isspace(ch) || ch == ';')) {
            break;
        }

        if (ch == '"') {
            const char *end = flecs_command_skip_string(ptr);
            if (!end) {
                ecs_err("missing '\"' in argument");
                return NULL;
            }

            ptr = end;
            continue;
        }

        if (ch == '(' || ch == '{' || ch == '[') {
            if (depth == 64) {
                ecs_err("argument is nested too deeply");
                return NULL;
            }

            closers[depth ++] = ch == '(' ? ')' : ch == '{' ? '}' : ']';
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (!depth || closers[depth - 1] != ch) {
                ecs_err("unexpected '%c' in argument", ch);
                return NULL;
            }

            depth --;
        }

        ptr ++;
    }

    if (depth) {
        ecs_err("missing '%c' in argument", closers[depth - 1]);
        return NULL;
    }

    return ptr;
}

static const char* flecs_command_skip_separators(
    const char *ptr)
{
    while (isspace(ptr[0]) || ptr[0] == ';') {
        ptr ++;
    }

    return ptr;
}

static int flecs_command_tokenize(
    const char *cmd,
    ecs_vec_t *tokens,
    const char **cmd_end)
{
    const char *ptr = cmd;
    while (true) {
        while (isspace(ptr[0])) {
            ptr ++;
        }

        if (!ptr[0] || ptr[0] == ';') {
            break;
        }

        char *text = NULL;
        if (!ecs_os_strncmp(ptr, "```", 3)) {
            const char *start = ptr + 3;
            const char *end = strstr(start, "```");
            if (!end) {
                ecs_err("missing closing ``` in command");
                return -1;
            }

            text = flecs_asprintf("%.*s",
                flecs_ito(int32_t, end - start), start);
            ptr = end + 3;
        } else if (ptr[0] == '"') {
            const char *end = flecs_command_skip_string(ptr);
            if (!end) {
                ecs_err("missing closing '\"' in command");
                return -1;
            }

            text = flecs_command_unescape(ptr + 1, end - 1);
            if (!text) {
                return -1;
            }

            ptr = end;
        } else {
            const char *end = flecs_command_parse_group(ptr);
            if (!end) {
                return -1;
            }

            text = flecs_asprintf("%.*s", flecs_ito(int32_t, end - ptr), ptr);
            ptr = end;
        }

        ecs_vec_append_t(NULL, tokens, char*)[0] = text;
    }

    *cmd_end = ptr;
    return 0;
}

static int flecs_command_parse_pair(
    ecs_world_t *world,
    const char *text,
    ecs_id_t *out)
{
    ecs_size_t len = ecs_os_strlen(text);
    const char *comma = NULL, *ptr;
    int32_t depth = 0;
    for (ptr = text + 1; ptr < (text + len - 1); ptr ++) {
        if (ptr[0] == '(' || ptr[0] == '{' || ptr[0] == '[') {
            depth ++;
        } else if (ptr[0] == ')' || ptr[0] == '}' || ptr[0] == ']') {
            depth --;
        } else if (ptr[0] == ',' && !depth) {
            comma = ptr;
            break;
        }
    }

    if (!comma) {
        return 1;
    }

    char *elems[2] = {
        flecs_asprintf("%.*s", flecs_ito(int32_t, comma - text - 1), text + 1),
        flecs_asprintf("%.*s", len - flecs_ito(int32_t, comma - text) - 2,
            comma + 1)
    };

    ecs_entity_t ids[2] = {0};
    int32_t i, result = 0;
    for (i = 0; i < 2; i ++) {
        ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &ids[i] };
        if (flecs_command_parse_value(world, elems[i], &v, false)) {
            result = -1;
        }
        ecs_os_free(elems[i]);
    }

    if (!result) {
        *out = ecs_pair(ids[0], ids[1]);
    }

    return result;
}

static bool flecs_command_is_relative(
    const char *text)
{
    if (text[0] != '.') {
        return false;
    }

    if (!text[1] || text[1] == '/') {
        return true;
    }

    return text[1] == '.' && (!text[2] || text[2] == '/');
}

static int flecs_command_parse_relative(
    ecs_world_t *world,
    const char *text,
    ecs_entity_t *out)
{
    ecs_entity_t e = flecs_command_scope(world);
    const char *ptr = text;
    while (ptr[0]) {
        const char *end = strchr(ptr, '/');
        int32_t len = end ? flecs_ito(int32_t, end - ptr) :
            ecs_os_strlen(ptr);

        if (len == 2 && !ecs_os_strncmp(ptr, "..", 2)) {
            if (e) {
                e = ecs_get_parent(world, e);
            }
        } else if (len && (len != 1 || ptr[0] != '.')) {
            char *name = flecs_asprintf("%.*s", len, ptr);
            e = ecs_lookup_child(world, e, name);
            ecs_os_free(name);
            if (!e) {
                return -1;
            }
        }

        ptr += len;
        if (ptr[0] == '/') {
            ptr ++;
        }
    }

    *out = e;
    return 0;
}

static bool flecs_command_param_repeats(
    const ecs_script_parameter_t *params,
    int32_t i)
{
    return i > 0 && params[i].optional && params[i - 1].optional &&
        !ecs_os_strcmp(params[i].name, params[i - 1].name);
}

static char* flecs_command_usage(
    const char *name,
    const EcsScriptFunction *f)
{
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&buf, name);
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    int32_t i, count = ecs_vec_count(&f->params);
    for (i = 0; i < count; i ++) {
        if (flecs_command_param_repeats(params, i)) {
            continue;
        }

        bool more = i + 1 < count && flecs_command_param_repeats(params, i + 1);
        ecs_strbuf_append(&buf, params[i].optional ? " [%s%s]" : " <%s%s>",
            params[i].name, more ? "..." : "");
    }

    return ecs_strbuf_get(&buf);
}

static int flecs_command_parse_args(
    ecs_world_t *world,
    const char *name,
    const EcsScriptFunction *f,
    char **tokens,
    int32_t argc,
    ecs_value_t *argv)
{
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    int32_t i, component = -1;
    for (i = 0; i < argc; i ++) {
        if (params[i].type == ecs_id(ecs_id_t)) {
            component = i;
            break;
        }
    }

    for (i = 0; i < argc; i ++) {
        ecs_entity_t type = params[i].type;
        const char *text = tokens[i];
        argv[i] = ecs_value_new(world, type);
        if (!argv[i].ptr) {
            ecs_err("invalid type for parameter '%s' of command '%s'",
                params[i].name, name);
            return -1;
        }

        if (type == ecs_id(ecs_string_t)) {
            *(char**)argv[i].ptr = ecs_os_strdup(text);
            continue;
        }

        if (type == ecs_id(ecs_entity_t) && !ecs_os_strcmp(text, "$")) {
            continue;
        }

        if (type == ecs_id(ecs_entity_t) && flecs_command_is_relative(text)) {
            if (flecs_command_parse_relative(world, text, argv[i].ptr)) {
                ecs_err("invalid argument '%s' for parameter '%s' of "
                    "command '%s'", text, params[i].name, name);
                return -1;
            }
            continue;
        }

        if (type == ecs_id(ecs_id_t) && text[0] == '(' &&
            text[ecs_os_strlen(text) - 1] == ')')
        {
            int r = flecs_command_parse_pair(world, text, argv[i].ptr);
            if (r == 0) {
                continue;
            }

            if (r == -1) {
                ecs_err("invalid argument '%s' for parameter '%s' of "
                    "command '%s'", text, params[i].name, name);
                return -1;
            }
        }

        if (type == ecs_id(ecs_entity_t)) {
            ecs_entity_t e = flecs_command_lookup(world, text);
            if (e) {
                *(ecs_entity_t*)argv[i].ptr = e;
                continue;
            }
        }

        if (flecs_command_parse_value(world, text, &argv[i], false)) {
            ecs_err("invalid argument '%s' for parameter '%s' of command '%s'",
                text, params[i].name, name);
            return -1;
        }
    }

    for (i = 0; i < argc; i ++) {
        if (params[i].type != ecs_id(ecs_entity_t) ||
            ecs_os_strcmp(tokens[i], "$"))
        {
            continue;
        }

        if (component == -1) {
            ecs_err("'$' requires a component argument for command '%s'",
                name);
            return -1;
        }

        ecs_id_t id = *(ecs_id_t*)argv[component].ptr;
        if (ECS_IS_PAIR(id)) {
            id = ecs_pair_first(world, id);
        }

        *(ecs_entity_t*)argv[i].ptr = id;
    }

    return 0;
}

static uint64_t flecs_command_history_push(
    EcsCommandSession *s,
    const char *cmd)
{
    int32_t size = s->history_size;
    if (size <= 0) {
        return 0;
    }

    ecs_vec_init_if_t(&s->history, char*);
    ecs_vec_init_if_t(&s->results, char*);

    while (ecs_vec_count(&s->history) >= size) {
        ecs_os_free(ecs_vec_first_t(&s->history, char*)[0]);
        ecs_vec_remove_ordered_t(&s->history, char*, 0);
        ecs_os_free(ecs_vec_first_t(&s->results, char*)[0]);
        ecs_vec_remove_ordered_t(&s->results, char*, 0);
    }

    char *result = ecs_os_strdup(cmd);
    ecs_vec_append_t(NULL, &s->history, char*)[0] = result;
    ecs_vec_append_t(NULL, &s->results, char*)[0] = NULL;
    return ++ s->history_seq;
}

static void flecs_command_history_set_result(
    ecs_world_t *world,
    ecs_entity_t session,
    uint64_t entry,
    const char *scope,
    const ecs_value_t *value,
    const ecs_vec_t *errors,
    int32_t first_error)
{
    EcsCommandSession *s = ecs_get_mut(world, session, EcsCommandSession);
    if (!s) {
        return;
    }

    int32_t count = ecs_vec_count(&s->history);
    uint64_t age = s->history_seq - entry;
    if (age >= (uint64_t)count) {
        return;
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendlit(&buf, "{\"scope\":");
    ecs_strbuf_appendstr(&buf, scope);

    if (value->type) {
        ecs_strbuf_appendlit(&buf, ", \"type\":");
        char *type = ecs_get_path(world, value->type);
        ecs_ptr_to_json_buf(world, ecs_id(ecs_string_t), &type, &buf);
        ecs_os_free(type);
        ecs_strbuf_appendlit(&buf, ", \"result\":");
        char *json = ecs_ptr_to_json(world, value->type, value->ptr);
        if (json) {
            ecs_strbuf_appendstr(&buf, json);
            ecs_os_free(json);
        } else {
            ecs_strbuf_appendlit(&buf, "null");
        }
    }

    ecs_strbuf_appendlit(&buf, ", \"errors\":[");
    char **error_array = ecs_vec_first(errors);
    int32_t i, error_count = ecs_vec_count(errors);
    for (i = first_error; i < error_count; i ++) {
        if (i != first_error) {
            ecs_strbuf_appendlit(&buf, ", ");
        }
        ecs_ptr_to_json_buf(
            world, ecs_id(ecs_string_t), &error_array[i], &buf);
    }
    ecs_strbuf_appendlit(&buf, "]}");

    char **ptr = ecs_vec_get_t(&s->results, char*, count - 1 - (int32_t)age);
    ecs_os_free(ptr[0]);
    ptr[0] = ecs_strbuf_get(&buf);
}

struct ecs_shell_task_t {
    ecs_world_t *world;
    ecs_entity_t session;
    const char *cursor;
    ecs_shell_result_t result;
    uint64_t entry;
    char *scope;
#ifdef FLECS_SCRIPT_ASYNC
    char *cmd;
    ecs_script_future_t *future;
    ecs_script_task_status_t status;
#endif
};

static int flecs_command_invoke(
    struct ecs_shell_task_t *task,
    const ecs_vec_t *tokens,
    ecs_value_t *result)
{
    ecs_world_t *world = task->world;
    int r = -1;
    ecs_value_t argv[FLECS_SCRIPT_FUNCTION_ARGS_MAX] = {{0}};
    int32_t i, argc = 0;

    if (!ecs_vec_count(tokens)) {
        ecs_err("empty command");
        goto done;
    }

    char **t = ecs_vec_first(tokens);
    const char *name = t[0];
    ecs_entity_t function = flecs_command_resolve(world, name);
    const EcsScriptFunction *f = function ?
        ecs_get(world, function, EcsScriptFunction) : NULL;
    bool async = false;
#ifdef FLECS_SCRIPT_ASYNC
    async = f && f->async_callback;
#endif
    if (!f || (!f->callback && !async)) {
        ecs_err("unknown command '%s'", name);
        goto done;
    }

    argc = ecs_vec_count(tokens) - 1;
    int32_t required = flecs_script_function_required_params(f);
    if (argc < required || argc > ecs_vec_count(&f->params)) {
        char *usage = flecs_command_usage(name, f);
        if (argc < required) {
            ecs_err("missing argument '%s' for command '%s' (usage: %s)",
                ecs_vec_get_t(&f->params, ecs_script_parameter_t, argc)->name,
                name, usage);
        } else {
            ecs_err("too many arguments for command '%s' (usage: %s)",
                name, usage);
        }
        ecs_os_free(usage);
        argc = 0;
        goto done;
    }

    if (flecs_command_parse_args(world, name, f, &t[1], argc, argv)) {
        goto done;
    }

#ifdef FLECS_SCRIPT_ASYNC
    if (async) {
        task->future = ecs_async_function_call(world, function, argc, argv);
        r = task->future ? 0 : -1;
        goto done;
    }
#endif
    if (ecs_function_call(world, function, argc, argv, result)) {
        goto done;
    }

    r = 0;
done:
    for (i = 0; i < argc; i ++) {
        ecs_value_fini(world, &argv[i]);
    }

    return r;
}

static void flecs_command_complete(
    struct ecs_shell_task_t *task,
    ecs_value_t value,
    int32_t first_error)
{
    ecs_shell_result_t *result = &task->result;
    ecs_vec_append_t(NULL, &result->results, ecs_value_t)[0] = value;
    if (task->scope && ecs_is_alive(task->world, task->session)) {
        flecs_command_history_set_result(task->world, task->session,
            task->entry, task->scope, &value, &result->errors, first_error);
    }
    ecs_os_free(task->scope);
    task->scope = NULL;
}

static int flecs_command_run_next(
    struct ecs_shell_task_t *task)
{
    ecs_world_t *world = task->world;
    ecs_entity_t session = task->session;
    ecs_shell_result_t *result = &task->result;
    int r = -1;
    int32_t first_error = ecs_vec_count(&result->errors);
    ecs_vec_t tokens;
    ecs_vec_init_t(NULL, &tokens, char*, 0);

    ecs_log_start_collect_errors(&result->errors);

    const char *start = task->cursor, *end = NULL;
    bool parsed = !flecs_command_tokenize(start, &tokens, &end);
    if (!parsed) {
        end = start + ecs_os_strlen(start);
    }

    EcsCommandSession *s = NULL;
    if (session && ecs_is_alive(world, session)) {
        s = ecs_get_mut(world, session, EcsCommandSession);
    }

    if (!s) {
        ecs_err("entity #%u is not a command session", (uint32_t)session);
        ecs_log_stop_collect_errors();
        flecs_command_strings_fini(&tokens);
        return -1;
    }

    task->cursor = flecs_command_skip_separators(end);
    while ((end > start) && isspace(end[-1])) {
        end --;
    }

    char *text = flecs_asprintf("%.*s", flecs_ito(int32_t, end - start), start);
    task->entry = flecs_command_history_push(s, text);
    ecs_os_free(text);

    ecs_entity_t cur_scope = s->scope;
    if (cur_scope && !ecs_is_alive(world, cur_scope)) {
        cur_scope = 0;
    }

    task->scope = task->entry ? ecs_ptr_to_json(
        world, ecs_id(ecs_entity_t), &cur_scope) : NULL;

    EcsCommandState *state = ecs_singleton_ensure(world, EcsCommandState);
    ecs_entity_t prev_session = state->session;
    state->session = session;

    ecs_value_t value = {0};
    if (parsed) {
        r = flecs_command_invoke(task, &tokens, &value);
        if (r && ecs_vec_count(&result->errors) == first_error) {
            ecs_err("command failed");
        }
    }

    ecs_singleton_ensure(world, EcsCommandState)->session = prev_session;
    ecs_log_stop_collect_errors();

    flecs_command_strings_fini(&tokens);
#ifdef FLECS_SCRIPT_ASYNC
    if (task->future) {
        return 0;
    }
#endif
    flecs_command_complete(task, value, first_error);
    return r;
}

static void flecs_command_task_init(
    struct ecs_shell_task_t *task,
    ecs_world_t *world,
    ecs_entity_t session,
    const char *cmd)
{
    task->world = world;
    task->session = session;
    task->cursor = flecs_command_skip_separators(cmd);
    ecs_vec_init_t(NULL, &task->result.results, ecs_value_t, 0);
    ecs_vec_init_t(NULL, &task->result.errors, char*, 0);
}

#ifdef FLECS_SCRIPT_ASYNC
ecs_shell_task_t* ecs_shell_task_new(
    ecs_world_t *world,
    ecs_entity_t session,
    const char *cmd)
{
    ecs_check(world && cmd, ECS_INVALID_PARAMETER, NULL);
    ecs_shell_task_t *task = ecs_os_calloc_t(ecs_shell_task_t);
    task->cmd = ecs_os_strdup(cmd);
    flecs_command_task_init(task, world, session, task->cmd);
    return task;
error:
    return NULL;
}

const ecs_shell_result_t* ecs_shell_task_result(
    const ecs_shell_task_t *task)
{
    return &task->result;
}

static void flecs_command_finish_future(
    ecs_shell_task_t *task,
    const char *error)
{
    ecs_value_t value = {0};
    ecs_vec_t *errors = &task->result.errors;
    int32_t first = ecs_vec_count(errors);
    if (error) {
        ecs_vec_append_t(NULL, errors, char*)[0] = ecs_os_strdup(error);
    } else {
        ecs_value_copy(task->world, &value,
            ecs_script_future_get_value(task->future));
    }
    ecs_script_future_release(task->future);
    task->future = NULL;
    flecs_command_complete(task, value, first);
}

ecs_script_task_status_t ecs_shell_task_resume(
    ecs_shell_task_t *task)
{
    while (task->status == EcsScriptTaskPending) {
        if (!task->future && flecs_command_run_next(task)) {
            task->status = EcsScriptTaskError;
            break;
        }
        if (task->future) {
            ecs_script_future_status_t status =
                ecs_script_future_status(task->future);
            if (status == EcsScriptFuturePending) {
                break;
            }
            if (status != EcsScriptFutureResolved) {
                const char *error = ecs_script_future_get_error(task->future);
                task->status = status == EcsScriptFutureCancelled
                    ? EcsScriptTaskCancelled : EcsScriptTaskError;
                flecs_command_finish_future(task,
                    error ? error : "command cancelled");
                break;
            }
            flecs_command_finish_future(task, NULL);
        }
        if (!task->cursor[0]) {
            task->status = EcsScriptTaskDone;
        }
    }
    return task->status;
}

void ecs_shell_task_cancel(
    ecs_shell_task_t *task,
    const char *reason)
{
    if (task->status == EcsScriptTaskPending) {
        task->status = EcsScriptTaskCancelled;
        if (task->future) {
            ecs_script_future_cancel(task->future);
            flecs_command_finish_future(task, reason ? reason : "command cancelled");
        }
    }
}

void ecs_shell_task_free(
    ecs_shell_task_t *task)
{
    if (task) {
        ecs_shell_task_cancel(task, NULL);
        ecs_shell_result_fini(task->world, &task->result);
        ecs_os_free(task->cmd);
        ecs_os_free(task);
    }
}
#endif

ecs_shell_result_t ecs_shell_run(
    ecs_world_t *world,
    ecs_entity_t session,
    const char *cmd)
{
    struct ecs_shell_task_t task = {0};
    ecs_check(world && cmd, ECS_INVALID_PARAMETER, NULL);
    ecs_check(ecs_id(EcsCommandState) != 0, ECS_INVALID_OPERATION,
        "script command module is not imported");
    flecs_command_task_init(&task, world, session, cmd);
#ifdef FLECS_SCRIPT_ASYNC
    if (ecs_shell_task_resume(&task) == EcsScriptTaskPending) {
        ecs_shell_task_cancel(&task, "synchronous shell cannot wait for a command");
    }
#else
    do {
        if (flecs_command_run_next(&task)) {
            break;
        }
    } while (task.cursor[0]);
#endif
error:
    return task.result;
}

void ecs_shell_result_fini(
    ecs_world_t *world,
    ecs_shell_result_t *result)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(result != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_value_t *values = ecs_vec_first(&result->results);
    int32_t i, count = ecs_vec_count(&result->results);
    for (i = 0; i < count; i ++) {
        ecs_value_fini(world, &values[i]);
    }

    ecs_vec_fini_t(NULL, &result->results, ecs_value_t);
    flecs_command_strings_fini(&result->errors);
error:
    return;
}

ecs_entity_t ecs_shell_session_init(
    ecs_world_t *world,
    const ecs_shell_session_desc_t *desc)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(ecs_id(EcsCommandSession) != 0, ECS_INVALID_OPERATION,
        "script command module is not imported");

    ecs_shell_session_desc_t empty = {0};
    if (!desc) {
        desc = &empty;
    }

    ecs_entity_t session = desc->entity;
    if (!session) {
        session = ecs_new_w_pair(world, EcsChildOf,
            ecs_new_from_path(world, 0, "script.shell.sessions"));
    }

    EcsCommandSession *s = ecs_ensure(world, session, EcsCommandSession);
    s->scope = desc->scope;
    s->history_size = desc->history_size ?
        desc->history_size : FLECS_SCRIPT_SHELL_HISTORY_SIZE;
    ecs_modified(world, session, EcsCommandSession);
    return session;
error:
    return 0;
}

int ecs_shell_resource_create(
    ecs_world_t *world,
    ecs_entity_t session,
    const char *content_type,
    const void *data,
    ecs_size_t size,
    ecs_shell_resource_t *resource)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(size >= 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(data != NULL || !size, ECS_INVALID_PARAMETER, NULL);
    ecs_check(ecs_id(EcsCommandSession) != 0, ECS_INVALID_OPERATION,
        "script command module is not imported");

    EcsCommandSession *s = NULL;
    if (session && ecs_is_alive(world, session)) {
        s = ecs_get_mut(world, session, EcsCommandSession);
    }

    if (!s) {
        ecs_err("entity #%u is not a command session", (uint32_t)session);
        return -1;
    }

    if (!ecs_os_has_dirs()) {
        ecs_err("cannot create resource: OS API has no directory support");
        return -1;
    }

    if (!s->resource_path) {
        char *path = flecs_asprintf("%s/%llu", FLECS_COMMAND_RESOURCE_DIR,
            (unsigned long long)session);
        if (ecs_os_mkdir(FLECS_COMMAND_RESOURCE_ROOT) ||
            ecs_os_mkdir(FLECS_COMMAND_RESOURCE_DIR) ||
            ecs_os_mkdir(path))
        {
            ecs_err("failed to create resource directory '%s'", path);
            ecs_os_free(path);
            return -1;
        }

        s->resource_path = path;
    }

    char *name = flecs_asprintf("%d", ecs_vec_count(&s->resources) + 1);
    char *file = flecs_asprintf("%s/%s", s->resource_path, name);
    if (flecs_save_to_file(file, data, size)) {
        ecs_os_remove(file);
        ecs_os_free(file);
        ecs_os_free(name);
        return -1;
    }

    ecs_os_free(file);

    ecs_vec_init_if_t(&s->resources, ecs_shell_resource_t);
    ecs_shell_resource_t *r = ecs_vec_append_t(
        NULL, &s->resources, ecs_shell_resource_t);
    r->name = name;
    r->content_type = ecs_os_strdup(
        content_type ? content_type : "application/octet-stream");

    if (resource) {
        resource->name = ecs_os_strdup(r->name);
        resource->content_type = ecs_os_strdup(r->content_type);
    }

    return 0;
error:
    return -1;
}

void* ecs_shell_resource_read(
    const ecs_world_t *world,
    ecs_entity_t session,
    const char *name,
    ecs_size_t *size,
    const char **content_type)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(name != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(size != NULL, ECS_INVALID_PARAMETER, NULL);

    *size = 0;
    world = ecs_get_world(world);
    if (!ecs_id(EcsCommandSession) || !session ||
        !ecs_is_alive(world, session))
    {
        return NULL;
    }

    const EcsCommandSession *s = ecs_get(world, session, EcsCommandSession);
    if (!s) {
        return NULL;
    }

    const ecs_shell_resource_t *array = ecs_vec_first(&s->resources);
    int32_t i, count = ecs_vec_count(&s->resources);
    for (i = 0; i < count; i ++) {
        if (!ecs_os_strcmp(array[i].name, name)) {
            break;
        }
    }

    if (i == count) {
        return NULL;
    }

    char *file = flecs_asprintf("%s/%s", s->resource_path, array[i].name);
    char *result = flecs_load_from_file(file, size);
    ecs_os_free(file);
    if (result && content_type) {
        *content_type = array[i].content_type;
    }

    return result;
error:
    return NULL;
}

void flecs_command_register(
    ecs_world_t *world,
    ecs_entity_t scope,
    const flecs_command_desc_t *commands,
    int32_t count)
{
    int32_t i;
    for (i = 0; i < count; i ++) {
        const flecs_command_desc_t *cmd = &commands[i];
        ecs_function_desc_t desc = {
            .name = cmd->name,
            .parent = scope,
            .return_type = cmd->return_type,
            .callback = cmd->callback,
            .reactive = cmd->reactive,
            .ctx = cmd->ctx
        };

        ecs_os_memcpy_n(desc.params, cmd->params, ecs_script_parameter_t, 4);
        ecs_doc_set_brief(world, ecs_function_init(world, &desc), cmd->brief);
    }
}

#define flecs_command_struct(world, T, type_name, ...)\
    ecs_id(T) = ecs_struct(world, {\
        .entity = ecs_entity(world, { .name = type_name }),\
        .members = __VA_ARGS__\
    });\
    ecs_assert(ecs_get_type_info(world, ecs_id(T))->size == ECS_SIZEOF(T),\
        ECS_INTERNAL_ERROR, NULL);\
    ecs_assert(ecs_get_type_info(world, ecs_id(T))->alignment ==\
        ECS_ALIGNOF(T), ECS_INTERNAL_ERROR, NULL)

static void flecs_command_register_types(
    ecs_world_t *world)
{
    ecs_entity_t string_t = ecs_id(ecs_string_t);
    ecs_entity_t entity_t = ecs_id(ecs_entity_t);
    ecs_entity_t id_t = ecs_id(ecs_id_t);
    ecs_entity_t i32_t = ecs_id(ecs_i32_t);
    ecs_entity_t bool_t = ecs_id(ecs_bool_t);

    flecs_command_struct(world, ecs_shell_resource_t, "resource", {
        { .name = "name", .type = string_t },
        { .name = "content_type", .type = string_t }
    });

    flecs_command_struct(world, ecs_shell_param_info_t, "ParamInfo", {
        { .name = "name", .type = string_t },
        { .name = "type", .type = entity_t },
        { .name = "optional", .type = bool_t },
        { .name = "brief", .type = string_t }
    });

    flecs_command_struct(world, ecs_shell_info_t, "CommandInfo", {
        { .name = "name", .type = string_t },
        { .name = "brief", .type = string_t },
        { .name = "params", .type = flecs_script_vector_type(
            world, ecs_id(ecs_shell_param_info_t)) },
        { .name = "return_type", .type = entity_t }
    });

    flecs_command_struct(world, ecs_shell_tree_node_t, "TreeNode", {
        { .name = "entity", .type = entity_t },
        { .name = "depth", .type = i32_t }
    });

    flecs_command_struct(world, ecs_shell_component_value_t,
        "ComponentValue", {
        { .name = "id", .type = id_t },
        { .name = "value", .type = ecs_id(ecs_value_t) }
    });

    flecs_command_struct(world, ecs_shell_entity_info_t, "EntityInfo", {
        { .name = "entity", .type = entity_t },
        { .name = "id", .type = ecs_id(ecs_u64_t) },
        { .name = "components", .type = flecs_script_vector_type(
            world, ecs_id(ecs_shell_component_value_t)) },
        { .name = "ids", .type = flecs_script_vector_type(world, id_t) }
    });

    flecs_command_struct(world, ecs_shell_doc_info_t, "DocInfo", {
        { .name = "entity", .type = entity_t },
        { .name = "name", .type = string_t },
        { .name = "brief", .type = string_t },
        { .name = "detail", .type = string_t },
        { .name = "link", .type = string_t },
        { .name = "color", .type = string_t }
    });

    flecs_command_struct(world, ecs_shell_query_row_t, "QueryRow", {
        { .name = "entity", .type = entity_t },
        { .name = "fields", .type = flecs_script_vector_type(
            world, ecs_id(ecs_shell_component_value_t)) }
    });

    flecs_command_struct(world, ecs_shell_grep_match_t, "GrepMatch", {
        { .name = "entity", .type = entity_t },
        { .name = "id", .type = id_t },
        { .name = "text", .type = string_t }
    });

    flecs_command_struct(world, ecs_shell_script_info_t, "ScriptInfo", {
        { .name = "script", .type = entity_t },
        { .name = "filename", .type = string_t },
        { .name = "lines", .type = i32_t },
        { .name = "unsaved", .type = bool_t },
        { .name = "error", .type = string_t }
    });

    flecs_command_struct(world, ecs_shell_script_line_t, "ScriptLine", {
        { .name = "line", .type = i32_t },
        { .name = "text", .type = string_t }
    });

    flecs_command_struct(world, ecs_shell_script_match_t, "ScriptMatch", {
        { .name = "script", .type = entity_t },
        { .name = "line", .type = i32_t },
        { .name = "text", .type = string_t }
    });

#ifdef FLECS_SCRIPT_EDIT
    flecs_command_struct(world, ecs_shell_script_value_t, "ScriptValue", {
        { .name = "script", .type = entity_t },
        { .name = "template", .type = entity_t },
        { .name = "value", .type = string_t },
        { .name = "line", .type = i32_t },
        { .name = "declared", .type = bool_t },
        { .name = "constant", .type = bool_t }
    });

    flecs_command_struct(world, ecs_shell_script_location_t,
        "ScriptLocation", {
        { .name = "script", .type = entity_t },
        { .name = "line", .type = i32_t },
        { .name = "column", .type = i32_t },
        { .name = "template", .type = entity_t },
        { .name = "statement", .type = string_t }
    });
#endif

    flecs_command_struct(world, ecs_shell_script_error_t, "ScriptError", {
        { .name = "script", .type = entity_t },
        { .name = "error", .type = string_t }
    });

#ifdef FLECS_SCRIPT_INPUT
    flecs_command_struct(world, ecs_shell_pointer_state_t, "PointerState", {
        { .name = "event", .type = ecs_id(EcsScriptMouseEvent) },
        { .name = "pressed", .type = entity_t }
    });

    flecs_command_struct(world, ecs_script_event_result_t, "EventResult", {
        { .name = "resolved", .type = i32_t },
        { .name = "stopped", .type = bool_t }
    });
#endif
}

static ecs_entity_t flecs_command_path_init(
    ecs_world_t *world,
    const char *name)
{
    ecs_entity_t path = ecs_entity(world, { .name = name });
    EcsScriptShell *shell = ecs_singleton_ensure(world, EcsScriptShell);
    ecs_vec_append_t(NULL, &shell->command_paths, ecs_entity_t)[0] = path;
    ecs_singleton_modified(world, EcsScriptShell);
    return path;
}

void FlecsScriptShellImport(
    ecs_world_t *world)
{
    ECS_MODULE(world, FlecsScriptShell);
    ECS_IMPORT(world, FlecsScript);
    ECS_IMPORT(world, FlecsDoc);
#ifdef FLECS_SCRIPT_INPUT
    ECS_IMPORT(world, FlecsScriptInput);
#endif

    ecs_set_name_prefix(world, "Ecs");
    ECS_COMPONENT_DEFINE(world, EcsCommandSession);
    ECS_COMPONENT_DEFINE(world, EcsCommandState);

    ecs_set_name_prefix(world, "EcsScript");
    ECS_COMPONENT_DEFINE(world, EcsScriptShell);

    ecs_set_hooks(world, EcsScriptShell, {
        .ctor = ecs_ctor(EcsScriptShell),
        .copy = ecs_copy(EcsScriptShell),
        .move = ecs_move(EcsScriptShell),
        .dtor = ecs_dtor(EcsScriptShell)
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptShell),
        .members = {
            { .name = "command_paths", .type = flecs_script_vector_type(
                world, ecs_id(ecs_entity_t)) },
            { .name = "edit_width", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_set_hooks(world, EcsCommandState, {
        .ctor = flecs_default_ctor
    });

    ecs_set_hooks(world, EcsCommandSession, {
        .ctor = flecs_default_ctor,
        .move = ecs_move(EcsCommandSession),
        .dtor = ecs_dtor(EcsCommandSession),
        .flags = ECS_TYPE_HOOK_COPY_ILLEGAL
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsCommandSession),
        .members = {
            { .name = "scope", .type = ecs_id(ecs_entity_t) },
            { .name = "history", .type = flecs_script_vector_type(
                world, ecs_id(ecs_string_t)) },
            { .name = "history_size", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_add_pair(world, ecs_id(EcsCommandSession), EcsOnInstantiate,
        EcsDontInherit);

    flecs_command_register_types(world);
    flecs_command_core_import(world,
        flecs_command_path_init(world, "commands.core"));
    ecs_entity_t commands = flecs_command_path_init(world, "commands");
#ifdef FLECS_SCRIPT_INPUT
    ecs_entity_t input = ecs_entity(world, {
        .parent = commands, .name = "input"
    });
    ecs_add_id(world, input, EcsModule);
    flecs_command_input_import(world, input);
#endif
    ecs_entity_t script = ecs_entity(world, {
        .parent = commands, .name = "script"
    });
    ecs_add_id(world, script, EcsModule);
    flecs_command_script_import(world, script);
#ifdef FLECS_SCRIPT_EDIT
    flecs_command_edit_import(world, script);
#endif

    ecs_singleton_add(world, EcsCommandState);
}

#endif
