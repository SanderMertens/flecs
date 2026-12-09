/**
 * @file addons/script/decls.c
 * @brief Templates and prefabs a parsed script declares, found without evaluating it.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT

#include "script.h"

typedef struct flecs_script_decls_walk_t {
    ecs_script_impl_t *impl;
    ecs_script_decls_t *out;
    char *path;
    const char *line_pos;
    int32_t line;
} flecs_script_decls_walk_t;

static void flecs_script_decls_scope(
    flecs_script_decls_walk_t *w,
    ecs_script_scope_t *scope,
    bool top);

static void flecs_script_decls_line(
    flecs_script_decls_walk_t *w,
    const char *pos,
    int32_t *line,
    int32_t *column)
{
    const char *code = w->impl->pub.code;
    if (!pos || pos < code) {
        *line = 0;
        *column = 0;
        return;
    }

    if (pos < w->line_pos) {
        w->line_pos = code;
        w->line = 1;
    }

    const char *p;
    for (p = w->line_pos; p < pos; p ++) {
        if (*p == '\n') {
            w->line ++;
        }
    }

    w->line_pos = pos;
    *line = w->line;

    const char *start = pos;
    while (start > code && start[-1] != '\n') {
        start --;
    }

    *column = flecs_ito(int32_t, pos - start) + 1;
}

static char* flecs_script_decls_text(
    const char *pos,
    const char *end)
{
    if (!pos || !end || end <= pos) {
        return NULL;
    }

    while (pos < end && isspace((unsigned char)pos[0])) {
        pos ++;
    }

    while (end > pos && isspace((unsigned char)end[-1])) {
        end --;
    }

    if (end <= pos) {
        return NULL;
    }

    return flecs_asprintf("%.*s", flecs_ito(int, end - pos), pos);
}

static const char* flecs_script_decls_assign(
    const char *pos,
    const char *end)
{
    int32_t depth = 0;
    while (pos && pos < end) {
        char ch = pos[0];
        if (ch == '(' || ch == '[' || ch == '{') {
            depth ++;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            depth --;
        } else if (ch == '=' && !depth) {
            return pos + 1;
        }

        pos ++;
    }

    return NULL;
}

static char* flecs_script_decls_path(
    flecs_script_decls_walk_t *w,
    const char *name)
{
    if (w->path) {
        return flecs_asprintf("%s.%s", w->path, name);
    }

    return ecs_os_strdup(name);
}

static ecs_script_decl_t* flecs_script_decls_add(
    flecs_script_decls_walk_t *w,
    ecs_script_decl_kind_t kind,
    const char *name,
    const char *pos)
{
    ecs_script_decl_t *decl = ecs_vec_append_t(
        NULL, &w->out->decls, ecs_script_decl_t);
    ecs_os_zeromem(decl);
    decl->kind = kind;
    decl->path = flecs_script_decls_path(w, name);
    ecs_vec_init_t(NULL, &decl->props, ecs_script_decl_prop_t, 0);
    flecs_script_decls_line(w, pos, &decl->line, &decl->column);
    return decl;
}

static void flecs_script_decls_template(
    flecs_script_decls_walk_t *w,
    ecs_script_template_node_t *node)
{
    if (!node->name) {
        return;
    }

    ecs_script_decl_t *decl = flecs_script_decls_add(
        w, EcsScriptDeclTemplate, node->name, node->node.pos);
    if (node->base) {
        decl->base = ecs_os_strdup(node->base);
    }

    if (!node->scope) {
        return;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&node->scope->stmts);
    int32_t i, count = ecs_vec_count(&node->scope->stmts);
    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind != EcsAstProp) {
            continue;
        }

        ecs_script_var_node_t *var = (ecs_script_var_node_t*)stmts[i];
        ecs_script_decl_prop_t *prop = ecs_vec_append_t(
            NULL, &decl->props, ecs_script_decl_prop_t);
        prop->name = ecs_os_strdup(var->name);
        prop->type = var->type ? ecs_os_strdup(var->type) : NULL;
        prop->value = var->expr
            ? flecs_script_decls_text(
                flecs_script_decls_assign(var->node.pos, var->expr->end),
                var->expr->end)
            : NULL;
    }
}

static bool flecs_script_decls_is_prefab_tag(
    const ecs_script_node_t *node)
{
    if (node->kind != EcsAstTag) {
        return false;
    }

    const ecs_script_tag_t *tag = (const ecs_script_tag_t*)node;
    const char *first = tag->id.first;
    if (!first || tag->id.second) {
        return false;
    }

    return !ecs_os_strcmp(first, "Prefab") ||
        !ecs_os_strcmp(first, "flecs.core.Prefab");
}

static bool flecs_script_decls_has_prefab_tag(
    const ecs_script_scope_t *scope)
{
    if (!scope) {
        return false;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (flecs_script_decls_is_prefab_tag(stmts[i])) {
            return true;
        }
    }

    return false;
}

static void flecs_script_decls_entity(
    flecs_script_decls_walk_t *w,
    ecs_script_entity_t *node)
{
    if (!node->name || node->name_expr || node->name[0] == '$' ||
        node->kind_w_expr)
    {
        return;
    }

    bool prefab = (node->kind && !ecs_os_strcmp(node->kind, "prefab")) ||
        flecs_script_decls_has_prefab_tag(node->scope);
    if (prefab) {
        ecs_script_decl_t *decl = flecs_script_decls_add(
            w, EcsScriptDeclPrefab, node->name, node->node.pos);
        if (node->kind && ecs_os_strcmp(node->kind, "prefab")) {
            decl->base = ecs_os_strdup(node->kind);
        }

        return;
    }

    if (!node->scope) {
        return;
    }

    char *path = flecs_script_decls_path(w, node->name);
    ecs_os_free(w->path);
    w->path = path;
    flecs_script_decls_scope(w, node->scope, false);
}

static void flecs_script_decls_set_path(
    flecs_script_decls_walk_t *w,
    const char *path)
{
    ecs_os_free(w->path);
    w->path = path && path[0] ? ecs_os_strdup(path) : NULL;
}

static void flecs_script_decls_scope(
    flecs_script_decls_walk_t *w,
    ecs_script_scope_t *scope,
    bool top)
{
    char *saved = w->path ? ecs_os_strdup(w->path) : NULL;

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        ecs_script_node_t *node = stmts[i];
        switch(node->kind) {
        case EcsAstScope:
            flecs_script_decls_scope(w, (ecs_script_scope_t*)node, false);
            break;
        case EcsAstModule:
            if (top) {
                ecs_script_module_t *module = (ecs_script_module_t*)node;
                ecs_os_free(saved);
                saved = module->name ? ecs_os_strdup(module->name) : NULL;
            }
            break;
        case EcsAstTemplate:
            flecs_script_decls_template(w, (ecs_script_template_node_t*)node);
            break;
        case EcsAstEntity:
            flecs_script_decls_entity(w, (ecs_script_entity_t*)node);
            break;
        case EcsAstWith: {
            ecs_script_with_t *with = (ecs_script_with_t*)node;
            if (with->scope) {
                flecs_script_decls_scope(w, with->scope, false);
            }
            break;
        }
        case EcsAstInclude: {
            ecs_script_include_t *include = (ecs_script_include_t*)node;
            if (include->filename) {
                ecs_vec_append_t(NULL, &w->out->includes, char*)[0] =
                    ecs_os_strdup(include->filename);
            }
            break;
        }
        case EcsAstTag:
        case EcsAstComponent:
        case EcsAstWithTag:
        case EcsAstWithComponent:
        case EcsAstUsing:
        case EcsAstAnnotation:
        case EcsAstProp:
        case EcsAstMut:
        case EcsAstConst:
        case EcsAstExportConst:
        case EcsAstExportMut:
        case EcsAstPairScope:
        case EcsAstIf:
        case EcsAstFor:
        case EcsAstFunction:
        case EcsAstAwait:
        case EcsAstTry:
        case EcsAstContinue:
        case EcsAstBreak:
        case EcsAstEmit:
        case EcsAstCall:
        case EcsAstReturn:
        case EcsAstAsync:
        case EcsAstWhile:
        case EcsAstAssign:
        case EcsAstQuery:
        default:
            break;
        }

        flecs_script_decls_set_path(w, saved);
    }

    ecs_os_free(saved);
}

int ecs_script_decls_init(
    const ecs_script_t *script,
    ecs_script_decls_t *decls)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(decls != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_vec_init_t(NULL, &decls->decls, ecs_script_decl_t, 0);
    ecs_vec_init_t(NULL, &decls->includes, char*, 0);

    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));
    if (!impl->root) {
        return -1;
    }

    flecs_script_decls_walk_t w = {
        .impl = impl,
        .out = decls,
        .path = NULL,
        .line_pos = script->code,
        .line = 1
    };

    flecs_script_decls_scope(&w, impl->root, true);
    ecs_os_free(w.path);
    return 0;
error:
    return -1;
}

void ecs_script_decls_fini(
    ecs_script_decls_t *decls)
{
    int32_t i, count = ecs_vec_count(&decls->decls);
    ecs_script_decl_t *elems = ecs_vec_first(&decls->decls);
    for (i = 0; i < count; i ++) {
        ecs_script_decl_t *decl = &elems[i];
        int32_t p, prop_count = ecs_vec_count(&decl->props);
        ecs_script_decl_prop_t *props = ecs_vec_first(&decl->props);
        for (p = 0; p < prop_count; p ++) {
            ecs_os_free(props[p].name);
            ecs_os_free(props[p].type);
            ecs_os_free(props[p].value);
        }

        ecs_vec_fini_t(NULL, &decl->props, ecs_script_decl_prop_t);
        ecs_os_free(decl->path);
        ecs_os_free(decl->base);
    }

    count = ecs_vec_count(&decls->includes);
    char **includes = ecs_vec_first(&decls->includes);
    for (i = 0; i < count; i ++) {
        ecs_os_free(includes[i]);
    }

    ecs_vec_fini_t(NULL, &decls->decls, ecs_script_decl_t);
    ecs_vec_fini_t(NULL, &decls->includes, char*);
}

#endif
