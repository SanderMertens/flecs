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

static const EcsScript* flecs_command_get_script(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t e)
{
    if (!flecs_command_check_alive(ctx, e)) {
        return NULL;
    }

    const EcsScript *s = ecs_get(ctx->world, e, EcsScript);
    if (!s || s->template_) {
        flecs_command_err(ctx, "'%s' is not a script",
            flecs_errstr(ecs_get_path(ctx->world, e)));
        return NULL;
    }

    return s;
}

static const EcsScript* flecs_command_get_owner(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t e,
    ecs_entity_t *owner_out)
{
    if (!flecs_command_check_alive(ctx, e)) {
        return NULL;
    }

    ecs_entity_t owner = ecs_script_entity_owner(ctx->world, e);
    const EcsScript *s = owner ? ecs_get(ctx->world, owner, EcsScript) : NULL;
    if (!s) {
        flecs_command_err(ctx,
            "entity '%s' is not declared by a managed script",
            flecs_errstr(ecs_get_path(ctx->world, e)));
        return NULL;
    }

    if (!s->script) {
        flecs_command_err(ctx, "script '%s' has errors, fix them before "
            "editing entities", flecs_errstr(ecs_get_path(ctx->world, owner)));
        return NULL;
    }

    *owner_out = owner;
    return s;
}

/* Test if an entity is the singleton of a component: the component itself */
static bool flecs_command_is_singleton(
    const ecs_world_t *world,
    ecs_entity_t e,
    ecs_id_t id)
{
    ecs_entity_t c = ECS_IS_PAIR(id) ? ecs_pair_first(world, id) : id;
    return e && e == c;
}

/* The script that sets a singleton component in a singleton scope ($) */
static ecs_entity_t flecs_command_singleton_owner(
    ecs_world_t *world,
    ecs_id_t id)
{
    ecs_iter_t it = ecs_each(world, EcsScript);
    while (ecs_each_next(&it)) {
        EcsScript *s = ecs_field(&it, EcsScript, 0);
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (!s[i].template_ && s[i].script &&
                ecs_script_component_source(s[i].script, EcsVariable, id, NULL))
            {
                ecs_entity_t owner = it.entities[i];
                ecs_iter_fini(&it);
                return owner;
            }
        }
    }

    return 0;
}

/* The script that declares a component of an entity, and the entity of the
 * statement: EcsVariable for a singleton set in a singleton scope ($) */
static const EcsScript* flecs_command_get_component_owner(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t e,
    ecs_id_t id,
    ecs_entity_t *owner_out,
    ecs_entity_t *entity_out)
{
    *entity_out = e;
    if (flecs_command_check_alive(ctx, e) &&
        flecs_command_is_singleton(ctx->world, e, id))
    {
        ecs_entity_t owner = flecs_command_singleton_owner(ctx->world, id);
        if (!owner) {
            flecs_command_err(ctx,
                "singleton '%s' is not set by a managed script",
                flecs_errstr(ecs_get_path(ctx->world, e)));
            return NULL;
        }

        *owner_out = owner;
        *entity_out = EcsVariable;
        return ecs_get(ctx->world, owner, EcsScript);
    }

    return flecs_command_get_owner(ctx, e, owner_out);
}

static int32_t flecs_command_line_of(
    const char *code,
    int32_t offset)
{
    int32_t i, line = 1;
    for (i = 0; i < offset && code[i]; i ++) {
        if (code[i] == '\n') {
            line ++;
        }
    }

    return line;
}

static void flecs_command_line_append_unique(
    ecs_vec_t *lines,
    int32_t line)
{
    int32_t count = ecs_vec_count(lines);
    if (count && ecs_vec_get_t(lines, int32_t, count - 1)[0] >= line) {
        return;
    }

    ecs_vec_append_t(NULL, lines, int32_t)[0] = line;
}

static void flecs_command_lines_select(
    ecs_vec_t *out,
    const char *code,
    const ecs_vec_t *lines)
{
    const int32_t *l = ecs_vec_first(lines);
    int32_t i, count = ecs_vec_count(lines);
    for (i = 0; i < count; i ++) {
        flecs_command_lines_append(out, code, l[i], l[i]);
    }
}

static int32_t flecs_command_first_diff_line(
    const char *a,
    const char *b)
{
    int32_t line = 1;
    while (a[0] && a[0] == b[0]) {
        if (a[0] == '\n') {
            line ++;
        }
        a ++;
        b ++;
    }

    if (!a[0] && !b[0]) {
        return 0;
    }

    return line;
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

    ecs_function_read(ctx, 0, ecs_id(EcsScript));

    ecs_vec_t scripts;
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
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (s) {
        ecs_function_read(ctx, script, ecs_id(EcsScript));
        flecs_command_lines_append(result->ptr, s->code, 1, -1);
    }
}

static void flecs_command_script_text(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (s) {
        ecs_function_read(ctx, script, ecs_id(EcsScript));
        *(char**)result->ptr = ecs_os_strdup(s->code ? s->code : "");
    }
}

static void flecs_command_script_grep_one(
    ecs_entity_t script,
    const EcsScript *s,
    const char *text,
    ecs_vec_t *out)
{
    ecs_vec_t lines;
    ecs_vec_init_t(NULL, &lines, ecs_shell_script_line_t, 0);
    flecs_command_lines_append(&lines, s->code, 1, -1);

    ecs_shell_script_line_t *l = ecs_vec_first(&lines);
    int32_t i, count = ecs_vec_count(&lines);
    for (i = 0; i < count; i ++) {
        if (strstr(l[i].text, text)) {
            ecs_shell_script_match_t *m = ecs_vec_append_t(
                NULL, out, ecs_shell_script_match_t);
            m->script = script;
            m->line = l[i].line;
            m->text = l[i].text;
        } else {
            ecs_os_free(l[i].text);
        }
    }

    ecs_vec_fini_t(NULL, &lines, ecs_shell_script_line_t);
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

static void flecs_command_script_where(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = flecs_command_arg(argv, 0, ecs_entity_t);
    ecs_entity_t owner = 0;
    const EcsScript *s = flecs_command_get_owner(ctx, e, &owner);
    if (!s) {
        return;
    }

    ecs_script_source_t src;
    if (!ecs_script_entity_source(s->script, e, &src)) {
        flecs_command_err(ctx, "statement for entity '%s' not found",
            flecs_errstr(ecs_get_path(ctx->world, e)));
        return;
    }

    const char *code = s->script->code;
    const char *start = &code[src.offset];
    const char *end = start;
    while (end[0] && end[0] != '\n' && end < (start + src.length)) {
        end ++;
    }

    ecs_shell_script_location_t *loc = result->ptr;
    loc->script = owner;
    loc->line = src.line;
    loc->column = src.column;
    loc->template_ = src.template_;
    loc->statement = flecs_asprintf("%.*s",
        flecs_ito(int32_t, end - start), start);
}

static void flecs_command_script_get(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_world_t *world = ctx->world;
    ecs_entity_t e = flecs_command_arg(argv, 0, ecs_entity_t);
    ecs_id_t id = flecs_command_arg(argv, 1, ecs_id_t);
    ecs_shell_script_value_t *value = result->ptr;
    if (!flecs_command_check_alive(ctx, e)) {
        return;
    }

    ecs_entity_t owner = 0;
    if (flecs_command_is_singleton(world, e, id)) {
        owner = flecs_command_singleton_owner(world, id);
        e = EcsVariable;
    } else {
        owner = ecs_script_entity_owner(world, e);
    }

    if (owner) {
        ecs_function_read(ctx, owner, ecs_id(EcsScript));
    }

    const EcsScript *s = owner ? ecs_get(world, owner, EcsScript) : NULL;
    if (!s || !s->script) {
        return;
    }

    value->script = owner;

    const char *member = argc > 2 ? flecs_command_arg(argv, 2, char*) : NULL;
    ecs_script_component_source_t src;
    bool found = member && member[0] ?
        ecs_script_member_source(s->script, e, id, member, &src) :
        ecs_script_component_source(s->script, e, id, &src);
    if (!found) {
        ecs_script_source_t entity_src;
        if (ecs_script_entity_source(s->script, e, &entity_src)) {
            value->template_ = entity_src.template_;
        }
        return;
    }

    value->declared = true;
    value->constant = src.constant;
    value->line = src.line;
    value->template_ = src.template_;
    const char *text = &s->script->code[src.offset];
    int32_t len = src.length;
    while (len && isspace((unsigned char)text[0])) {
        text ++;
        len --;
    }

    value->value = flecs_asprintf("%.*s", len, text);
}

static void flecs_command_script_source(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = flecs_command_arg(argv, 0, ecs_entity_t);
    ecs_entity_t owner = 0;
    const EcsScript *s = flecs_command_get_owner(ctx, e, &owner);
    if (!s) {
        return;
    }

    ecs_script_source_t src;
    if (!ecs_script_entity_source(s->script, e, &src)) {
        flecs_command_err(ctx, "statement for entity '%s' not found",
            flecs_errstr(ecs_get_path(ctx->world, e)));
        return;
    }

    /* Remove the indentation of the statement from its lines, so that the
     * text can be inserted at another depth. */
    const char *code = s->script->code;
    const char *start = &code[src.offset], *end = start + src.length;
    const char *line = start;
    while (line > code && line[-1] != '\n') {
        line --;
    }

    int32_t indent = flecs_ito(int32_t, start - line);
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    const char *pos = start;
    while (pos < end) {
        const char *eol = pos;
        while (eol < end && eol[0] != '\n') {
            eol ++;
        }

        ecs_strbuf_appendstrn(&buf, pos, flecs_ito(int32_t, eol - pos));
        pos = eol;
        if (pos < end) {
            ecs_strbuf_appendch(&buf, '\n');
            pos ++;
            int32_t i;
            for (i = 0; i < indent && pos < end &&
                (pos[0] == ' ' || pos[0] == '\t'); i ++)
            {
                pos ++;
            }
        }
    }

    *(char**)result->ptr = ecs_strbuf_get(&buf);
}

static void flecs_command_insert_lines(
    ecs_strbuf_t *buf,
    const char *text,
    const char *indent,
    int32_t indent_len)
{
    const char *pos = text;
    while (pos[0]) {
        const char *eol = pos;
        while (eol[0] && eol[0] != '\n') {
            eol ++;
        }

        if (eol != pos) {
            ecs_strbuf_appendstrn(buf, indent, indent_len);
            ecs_strbuf_appendstrn(buf, pos, flecs_ito(int32_t, eol - pos));
        }

        ecs_strbuf_appendch(buf, '\n');
        pos = eol[0] ? eol + 1 : eol;
    }
}

static void flecs_command_script_insert(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_world_t *world = ctx->world;
    ecs_entity_t parent = flecs_command_arg(argv, 0, ecs_entity_t);
    const char *text = flecs_command_arg(argv, 1, char*);
    if (!text || !flecs_command_check_alive(ctx, parent)) {
        return;
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_entity_t owner = parent;
    const EcsScript *s = ecs_get(world, parent, EcsScript);
    if (s) {
        /* Parent is a script: append to the end of its code */
        const char *code = s->code ? s->code : "";
        int32_t len = ecs_os_strlen(code);
        ecs_strbuf_appendstr(&buf, code);
        if (len && code[len - 1] != '\n') {
            ecs_strbuf_appendch(&buf, '\n');
        }

        if (len) {
            ecs_strbuf_appendch(&buf, '\n');
        }

        flecs_command_insert_lines(&buf, text, "", 0);
    } else {
        s = flecs_command_get_owner(ctx, parent, &owner);
        if (!s) {
            return;
        }

        ecs_script_source_t src;
        if (!ecs_script_entity_source(s->script, parent, &src)) {
            flecs_command_err(ctx, "statement for entity '%s' not found",
                flecs_errstr(ecs_get_path(world, parent)));
            return;
        }

        const char *code = s->script->code;
        const char *start = &code[src.offset], *end = start + src.length;
        const char *line = start;
        while (line > code && line[-1] != '\n') {
            line --;
        }

        const char *indent_end = line;
        while (indent_end[0] == ' ' || indent_end[0] == '\t') {
            indent_end ++;
        }

        int32_t indent_len = flecs_ito(int32_t, indent_end - line);
        char *child = flecs_asprintf("%.*s  ", indent_len, line);

        if (src.has_scope && end > start && end[-1] == '}') {
            const char *close = end - 1, *last = close;
            while (last > start && (last[-1] == ' ' || last[-1] == '\t')) {
                last --;
            }

            ecs_strbuf_appendstrn(&buf, code, flecs_ito(int32_t, last - code));
            if (last > start && last[-1] != '\n') {
                ecs_strbuf_appendch(&buf, '\n');
            }

            flecs_command_insert_lines(&buf, text, child, indent_len + 2);
            ecs_strbuf_appendstrn(&buf, line, indent_len);
            ecs_strbuf_appendstr(&buf, close);
        } else {
            ecs_strbuf_appendstrn(&buf, code, flecs_ito(int32_t, end - code));
            ecs_strbuf_appendstr(&buf, " {\n");
            flecs_command_insert_lines(&buf, text, child, indent_len + 2);
            ecs_strbuf_appendstrn(&buf, line, indent_len);
            ecs_strbuf_appendstr(&buf, "}");
            ecs_strbuf_appendstr(&buf, end);
        }

        ecs_os_free(child);
    }

    char *new_code = ecs_strbuf_get(&buf);
    int32_t first = flecs_command_first_diff_line(
        s->code ? s->code : "", new_code);
    char *old_code = ecs_os_strdup(s->code ? s->code : "");
    int r = ecs_script_update(world, owner, 0, new_code);
    ecs_os_free(new_code);
    *(int32_t*)result->ptr = first;
    if (r) {
        /* Don't leave the script without its entities */
        ecs_script_update(world, owner, 0, old_code);
        flecs_command_err(ctx, "inserted code has errors");
    }

    ecs_os_free(old_code);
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
    ecs_function_read(ctx, 0, ecs_id(EcsScript));

    ecs_vec_t scripts;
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

static void flecs_command_script_replace(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    bool all = ctx->ctx != NULL;
    ecs_world_t *world = ctx->world;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const char *old = flecs_command_arg(argv, 1, char*);
    const char *with = flecs_command_arg(argv, 2, char*);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (!s) {
        return;
    }

    if (!old || !old[0]) {
        flecs_command_err(ctx, "text to replace cannot be empty");
        return;
    }

    if (!with) {
        with = "";
    }

    ecs_size_t old_len = ecs_os_strlen(old), with_len = ecs_os_strlen(with);
    ecs_vec_t lines;
    ecs_vec_init_t(NULL, &lines, int32_t, 0);
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    int32_t occurrences = 0, line = 1;
    const char *ptr = s->code ? s->code : "", *match;
    while ((match = strstr(ptr, old))) {
        int32_t l, prefix_len = flecs_ito(int32_t, match - ptr);
        ecs_strbuf_appendstrn(&buf, ptr, prefix_len);
        ecs_strbuf_appendstrn(&buf, with, with_len);
        line += flecs_command_line_of(ptr, prefix_len) - 1;
        int32_t last = line + flecs_command_line_of(with, with_len - 1) - 1;
        for (l = line; l <= last; l ++) {
            flecs_command_line_append_unique(&lines, l);
        }

        line += flecs_command_line_of(with, with_len) - 1;
        ptr = match + old_len;
        occurrences ++;
    }

    ecs_strbuf_appendstr(&buf, ptr);
    char *new_code = ecs_strbuf_get(&buf);

    if (!occurrences) {
        flecs_command_err(ctx, "text '%s' not found in script", old);
    } else if (!all && occurrences > 1) {
        flecs_command_err(ctx, "text '%s' occurs %d times in script, it must "
            "occur exactly once (use script_replace_all to replace all "
            "occurrences)", old, occurrences);
    } else {
        ecs_script_update(world, script, 0, new_code ? new_code : "");
        flecs_command_lines_select(result->ptr, new_code, &lines);
    }

    ecs_vec_fini_t(NULL, &lines, int32_t);
    ecs_os_free(new_code);
}

static void flecs_command_script_write(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_world_t *world = ctx->world;
    const char *name = flecs_command_arg(argv, 0, char*);
    const char *code = flecs_command_arg(argv, 1, char*);
    if (!name || !name[0]) {
        flecs_command_err(ctx, "invalid script name");
        return;
    }

    ecs_entity_t script = flecs_command_lookup(world, name);
    if (!script) {
        script = ecs_entity(world, {
            .name = name, .parent = flecs_command_scope(world) });
        if (!script) {
            flecs_command_fail(ctx);
            return;
        }
    } else {
        const EcsScript *s = ecs_get(world, script, EcsScript);
        if (s && s->template_) {
            flecs_command_err(ctx, "'%s' is a template, not a script", name);
            return;
        }
    }

    ecs_script(world, { .entity = script, .code = code ? code : "" });
    *(ecs_entity_t*)result->ptr = script;
}

static void flecs_command_script_patch(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const char *patch = flecs_command_arg(argv, 1, char*);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (!s) {
        return;
    }

    ecs_vec_t lines;
    ecs_vec_init_t(NULL, &lines, int32_t, 0);
    char *new_code = flecs_command_patch(
        s->code ? s->code : "", patch ? patch : "", &lines);
    if (!new_code) {
        ecs_vec_fini_t(NULL, &lines, int32_t);
        flecs_command_fail(ctx);
        return;
    }

    ecs_script_update(ctx->world, script, 0, new_code);
    flecs_command_lines_select(result->ptr, new_code, &lines);
    ecs_vec_fini_t(NULL, &lines, int32_t);
    ecs_os_free(new_code);
}

/* An edit set that writes values on lines as wide as the shell sets */
static ecs_script_edits_t* flecs_command_edits_new(
    const ecs_world_t *world,
    ecs_script_t *script)
{
    ecs_script_edits_t *edits = ecs_script_edits_new(script);
    const EcsScriptShell *shell = ecs_singleton_get(world, EcsScriptShell);
    if (edits && shell) {
        ecs_script_edits_set_width(edits, shell->edit_width);
    }
    return edits;
}

static char* flecs_command_edits_apply(
    const ecs_function_ctx_t *ctx,
    ecs_script_edits_t *edits,
    int edit_result)
{
    char *code = NULL;
    if (!edit_result) {
        code = ecs_script_edits_apply(edits);
    }

    ecs_script_edits_free(edits);

    if (!code) {
        flecs_command_err(ctx, "failed to edit script");
    }

    return code;
}

static void flecs_command_script_set(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_world_t *world = ctx->world;
    ecs_entity_t e = flecs_command_arg(argv, 0, ecs_entity_t);
    ecs_id_t id = flecs_command_arg(argv, 1, ecs_id_t);
    const char *expr = flecs_command_arg(argv, 2, char*);
    ecs_entity_t owner = 0, stmt = 0;
    const EcsScript *s = flecs_command_get_component_owner(
        ctx, e, id, &owner, &stmt);
    if (!s) {
        return;
    }

    ecs_value_t value;
    if (flecs_command_parse_component(ctx, e, id, expr, &value)) {
        return;
    }

    ecs_script_source_t src = {0};
    ecs_script_entity_source(s->script, stmt, &src);

    ecs_script_edits_t *edits = flecs_command_edits_new(ctx->world, s->script);
    int r = ecs_script_edits_set(edits, stmt, id, value.ptr);
    ecs_value_fini(world, &value);
    char *new_code = flecs_command_edits_apply(ctx, edits, r);
    if (!new_code) {
        return;
    }

    int32_t line = flecs_command_first_diff_line(
        s->code ? s->code : "", new_code);
    if (!line) {
        line = src.line;
    }

    ecs_script_update(world, owner, 0, new_code);

    ecs_vec_t lines;
    ecs_vec_init_t(NULL, &lines, ecs_shell_script_line_t, 0);
    flecs_command_lines_append(&lines, new_code, line, line);
    if (ecs_vec_count(&lines)) {
        *(ecs_shell_script_line_t*)result->ptr =
            ecs_vec_first_t(&lines, ecs_shell_script_line_t)[0];
    }

    ecs_vec_fini_t(NULL, &lines, ecs_shell_script_line_t);
    ecs_os_free(new_code);
}

static void flecs_command_script_set_member(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_world_t *world = ctx->world;
    ecs_entity_t e = flecs_command_arg(argv, 0, ecs_entity_t);
    ecs_id_t id = flecs_command_arg(argv, 1, ecs_id_t);
    const char *member = flecs_command_arg(argv, 2, char*);
    const char *expr = flecs_command_arg(argv, 3, char*);
    ecs_entity_t owner = 0, stmt = 0;
    const EcsScript *s = flecs_command_get_component_owner(
        ctx, e, id, &owner, &stmt);
    if (!s) {
        return;
    }

    ecs_script_source_t src = {0};
    ecs_script_entity_source(s->script, stmt, &src);

    ecs_script_edits_t *edits = flecs_command_edits_new(ctx->world, s->script);
    int r = ecs_script_edits_set_member(
        edits, stmt, id, member ? member : "", expr ? expr : "");
    char *new_code = flecs_command_edits_apply(ctx, edits, r);
    if (!new_code) {
        return;
    }

    char *old_code = ecs_os_strdup(s->code ? s->code : "");
    int32_t line = flecs_command_first_diff_line(old_code, new_code);
    if (!line) {
        line = src.line;
    }

    /* A value that does not evaluate leaves the script as it was */
    if (ecs_script_update(world, owner, 0, new_code)) {
        ecs_script_update(world, owner, 0, old_code);
        flecs_command_err(ctx, "cannot set member '%s' to '%s'",
            member ? member : "", expr ? expr : "");
    } else {
        ecs_vec_t lines;
        ecs_vec_init_t(NULL, &lines, ecs_shell_script_line_t, 0);
        flecs_command_lines_append(&lines, new_code, line, line);
        if (ecs_vec_count(&lines)) {
            *(ecs_shell_script_line_t*)result->ptr =
                ecs_vec_first_t(&lines, ecs_shell_script_line_t)[0];
        }

        ecs_vec_fini_t(NULL, &lines, ecs_shell_script_line_t);
    }

    ecs_os_free(old_code);
    ecs_os_free(new_code);
}

static void flecs_command_script_rename(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_world_t *world = ctx->world;
    ecs_entity_t owner = 0, e = flecs_command_arg(argv, 0, ecs_entity_t);
    const EcsScript *s = flecs_command_get_owner(ctx, e, &owner);
    if (!s) {
        return;
    }

    ecs_script_edits_t *edits = flecs_command_edits_new(world, s->script);
    char *new_code = flecs_command_edits_apply(ctx, edits,
        ecs_script_edits_rename(edits, e, flecs_command_arg(argv, 1, char*)));
    if (!new_code) {
        return;
    }

    char *old_code = ecs_os_strdup(s->code ? s->code : "");
    *(int32_t*)result->ptr = flecs_command_first_diff_line(old_code, new_code);
    if (ecs_script_update(world, owner, 0, new_code)) {
        /* Don't leave the script without its entities */
        ecs_script_update(world, owner, 0, old_code);
        flecs_command_err(ctx, "renamed code has errors");
    }

    ecs_os_free(old_code);
    ecs_os_free(new_code);
}

static void flecs_command_script_reindent(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    const char *code = flecs_command_arg(argv, 0, char*);
    *(char**)result->ptr = flecs_script_reindent(code ? code : "");
}

static void flecs_command_script_remove(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)result;
    ecs_entity_t e = flecs_command_arg(argv, 0, ecs_entity_t);
    ecs_id_t id = ctx->ctx ? 0 : flecs_command_arg(argv, 1, ecs_id_t);
    ecs_entity_t owner = 0, stmt = e;
    const EcsScript *s = ctx->ctx ? flecs_command_get_owner(ctx, e, &owner) :
        flecs_command_get_component_owner(ctx, e, id, &owner, &stmt);
    if (!s) {
        return;
    }

    ecs_script_edits_t *edits = flecs_command_edits_new(ctx->world, s->script);
    int r = ctx->ctx ? ecs_script_edits_delete(edits, e) :
        ecs_script_edits_remove(edits, stmt, id);
    char *new_code = flecs_command_edits_apply(ctx, edits, r);
    if (new_code) {
        ecs_script_update(ctx->world, owner, 0, new_code);
        ecs_os_free(new_code);
    }
}

static void flecs_command_script_sync(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    if (!flecs_command_get_script(ctx, script)) {
        return;
    }

    int r = ecs_script_from_scene(ctx->world, script);
    if (r < 0) {
        flecs_command_fail(ctx);
        return;
    }

    *(bool*)result->ptr = r == 1;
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
    char *disk = flecs_load_from_file(s->filename);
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
    if (s) {
        *(bool*)result->ptr = flecs_command_disk_changed(s);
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

static void flecs_command_script_reset(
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
        r = ecs_script_reset(ctx->world, script, NULL);
    } else {
        char *code = ecs_os_strdup(s->code ? s->code : "");
        r = ecs_script_reset(ctx->world, script, code);
        ecs_os_free(code);
    }

    if (r) {
        flecs_command_fail(ctx);
    }
}

static void flecs_command_script_check(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t script = flecs_command_arg(argv, 0, ecs_entity_t);
    const char *code = flecs_command_arg(argv, 1, char*);
    const EcsScript *s = flecs_command_get_script(ctx, script);
    if (!s) {
        return;
    }

    ecs_script_eval_desc_t desc = {
        .skip_unknown = s->skip_unknown,
        .ir = s->ir
    };
    ecs_script_eval_result_t parse_result = {0};
    ecs_script_t *parsed = ecs_script_parse(ctx->world,
        ecs_get_name(ctx->world, script), code ? code : "", &desc,
        &parse_result);
    if (parsed) {
        ecs_script_free(parsed);
        ecs_os_free(parse_result.error);
        *(char**)result->ptr = ecs_os_strdup("");
    } else {
        *(char**)result->ptr = parse_result.error ?
            parse_result.error : ecs_os_strdup("failed to parse script");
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

    ecs_script_clear(ctx->world, script, 0);
}

static void flecs_command_script_undo(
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

    if (ecs_script_undo(ctx->world, script)) {
        flecs_command_fail(ctx);
    }
}

void flecs_command_script_import(
    ecs_world_t *world,
    ecs_entity_t scope)
{
    ecs_entity_t string_t = ecs_id(ecs_string_t);
    ecs_entity_t entity_t = ecs_id(ecs_entity_t);
    ecs_entity_t id_t = ecs_id(ecs_id_t);
    ecs_entity_t line_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_line_t));
    ecs_entity_t script_info_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_info_t));
    ecs_entity_t script_match_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_match_t));
    ecs_entity_t script_error_vec = flecs_script_vector_type(
        world, ecs_id(ecs_shell_script_error_t));

    flecs_command_desc_t commands[] = {
        { "scripts", flecs_command_scripts, script_info_vec,
            "Scripts in descendants", {
            { "scope", entity_t, true,
                "Scope to search (default: session scope)" }}, .reactive = true },
        { "script_read", flecs_command_script_read, line_vec,
            "Read the code of a script", {
            { "script", entity_t, false, "Script" }}, .reactive = true },
        { "script_text", flecs_command_script_text, string_t,
            "Code of a script as it is, with its final newline", {
            { "script", entity_t, false, "Script" }}, .reactive = true },
        { "script_grep", flecs_command_script_grep, script_match_vec,
            "Find lines in script code", {
            { "text", string_t, false, "Text to find" },
            { "script", entity_t, true,
                "Script (default: scripts in session scope)" }}},
        { "script_where", flecs_command_script_where,
            ecs_id(ecs_shell_script_location_t),
            "Script statement that declares an entity", {
            { "entity", entity_t, false, "Entity" }}},
        { "script_errors", flecs_command_script_errors, script_error_vec,
            "Scripts with errors", .reactive = true },
        { "script_replace", flecs_command_script_replace, line_vec,
            "Replace text in script, returns the changed lines", {
            { "script", entity_t, false, "Script" },
            { "old", string_t, false,
                "Text to replace, must occur exactly once" },
            { "new", string_t, false, "Replacement text" }}},
        { "script_replace_all", flecs_command_script_replace, line_vec,
            "Replace all occurrences of text in script, returns the changed "
            "lines", {
            { "script", entity_t, false, "Script" },
            { "old", string_t, false, "Text to replace" },
            { "new", string_t, false, "Replacement text" }}, (void*)1 },
        { "script_write", flecs_command_script_write, entity_t,
            "Replace the code of a script, creates the script if it doesn't "
            "exist", {
            { "script", string_t, false, "Script name" },
            { "code", string_t, false, "Script code" }}},
        { "script_patch", flecs_command_script_patch, line_vec,
            "Apply patch to script, returns the lines of the patched hunks", {
            { "script", entity_t, false, "Script" },
            { "patch", string_t, false,
                "Unified diff, '@@ <anchor>' lines may be used instead of line "
                "numbers" }}},
        { "script_set", flecs_command_script_set,
            ecs_id(ecs_shell_script_line_t),
            "Set component value in the script that declares the entity", {
            { "entity", entity_t, false, "Entity, $ for singleton" },
            { "component", id_t, false, "Component" },
            { "value", string_t, false, "Value" }}},
        { "script_get", flecs_command_script_get,
            ecs_id(ecs_shell_script_value_t),
            "Value a component has in the script that declares the entity, "
            "and whether it is written with literals only", {
            { "entity", entity_t, false, "Entity" },
            { "component", id_t, false, "Component" },
            { "member", string_t, true,
                "Member path, for the text of one member" }}, .reactive = true },
        { "script_set_member", flecs_command_script_set_member,
            ecs_id(ecs_shell_script_line_t),
            "Set a member of a component in the script that declares the "
            "entity, leaving its other members as they are written", {
            { "entity", entity_t, false, "Entity, $ for singleton" },
            { "component", id_t, false, "Component" },
            { "member", string_t, false, "Member path, such as color.r" },
            { "value", string_t, false, "Value" }}},
        { "script_source", flecs_command_script_source, string_t,
            "Code of the statement that declares an entity, without its "
            "indentation", {
            { "entity", entity_t, false, "Entity" }}},
        { "script_insert", flecs_command_script_insert, ecs_id(ecs_i32_t),
            "Insert statements at the end of the scope of the statement that "
            "declares an entity, or at the end of a script. Returns the first "
            "changed line", {
            { "parent", entity_t, false, "Entity or script" },
            { "code", string_t, false, "Statements" }}},
        { "script_rename", flecs_command_script_rename, ecs_id(ecs_i32_t),
            "Rename an entity in the statement that declares it. Returns the "
            "first changed line", {
            { "entity", entity_t, false, "Entity" },
            { "name", string_t, false, "New name" }}},
        { "script_reindent", flecs_command_script_reindent, string_t,
            "Code with the indentation of its lines set to the depth of their "
            "scope", {
            { "code", string_t, false, "Code" }}},
        { "script_remove", flecs_command_script_remove, 0,
            "Remove component from the script that declares the entity", {
            { "entity", entity_t, false, "Entity, $ for singleton" },
            { "component", id_t, false, "Component" }}},
        { "script_delete", flecs_command_script_remove, 0,
            "Delete entity from the script that declares it", {
            { "entity", entity_t, false, "Entity" }}, (void*)1 },
        { "script_sync", flecs_command_script_sync, ecs_id(ecs_bool_t),
            "Update script code with the current component values", {
            { "script", entity_t, false, "Script" }}},
        { "script_diff", flecs_command_script_diff, string_t,
            "Changes since the script was loaded or saved", {
            { "script", entity_t, false, "Script" }}},
        { "script_disk_changed", flecs_command_script_disk_changed,
            ecs_id(ecs_bool_t), "Whether the file of a script changed on disk "
            "since the script was loaded or saved", {
            { "script", entity_t, false, "Script" }}},
        { "script_save", flecs_command_script_save, 0, "Save script to file", {
            { "script", entity_t, false, "Script" },
            { "filename", string_t, true,
                "File to save to (default: script file)" }}},
        { "script_reload", flecs_command_script_reload, 0,
            "Reload script from file", {
            { "script", entity_t, false, "Script" }}},
        { "script_reset", flecs_command_script_reset, 0,
            "Reload script from file and reset its entities to the code", {
            { "script", entity_t, false, "Script" }}},
        { "script_check", flecs_command_script_check, string_t,
            "Parse code for a script, returns the first error or \"\"", {
            { "script", entity_t, false, "Script" },
            { "code", string_t, false, "Code" }}},
        { "script_clear", flecs_command_script_clear, 0,
            "Delete the entities created by a script", {
            { "script", entity_t, false, "Script" }}},
        { "script_undo", flecs_command_script_undo, 0,
            "Undo the last change to the script code", {
            { "script", entity_t, false, "Script" }}},
    };

    flecs_command_register(world, scope, commands,
        ECS_SIZEOF(commands) / ECS_SIZEOF(flecs_command_desc_t));
}

#endif
