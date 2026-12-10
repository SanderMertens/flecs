/**
 * @file addons/script/eval/visit_include.c
 * @brief Script include visitor.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"

/* Maximum number of includes that can be nested. Guards against scripts that
 * (indirectly) include themselves. */
#ifndef FLECS_SCRIPT_INCLUDE_DEPTH_MAX
#define FLECS_SCRIPT_INCLUDE_DEPTH_MAX (32)
#endif

static bool flecs_script_include_has_parent_dir(
    const char *path)
{
    const char *p = path;
    while (p[0]) {
        if (p[0] == '.' && p[1] == '.') {
            char before = (p == path) ? '/' : p[-1];
            char after = p[2];
            if ((before == '/' || before == '\\') &&
                (after == '/' || after == '\\' || after == '\0'))
            {
                return true;
            }
        }

        p ++;
    }
    return false;
}

static char* flecs_script_include_resolve(
    const char *script_name,
    const char *include_path)
{
    int32_t i, dir_len = 0;
    for (i = 0; script_name && script_name[i]; i ++) {
        if (script_name[i] == '/' || script_name[i] == '\\') {
            dir_len = i + 1;
        }
    }

    static const char ext[] = ".flecs";
    ecs_size_t len = ecs_os_strlen(include_path);
    ecs_size_t ext_len = ECS_SIZEOF(ext) - 1;
    bool has_ext = len >= ext_len &&
        !ecs_os_strcmp(include_path + len - ext_len, ext);
    return flecs_asprintf("%.*s%s%s", dir_len, script_name ? script_name : "",
        include_path, has_ext ? "" : ext);
}

static bool flecs_script_include_is_absolute(
    const char *path)
{
    if (path[0] == '/' || path[0] == '\\') {
        return true;
    }

    if (path[0] && path[1] == ':') {
        return true;
    }

    return false;
}

static void flecs_script_include_failed(
    ecs_script_impl_t *impl,
    ecs_entity_t include)
{
    ecs_entity_t *elems = ecs_vec_first(&impl->failed_includes);
    int32_t i, count = ecs_vec_count(&impl->failed_includes);
    for (i = 0; i < count; i ++) {
        if (elems[i] == include) {
            return;
        }
    }

    ecs_vec_append_t(NULL, &impl->failed_includes, ecs_entity_t)[0] = include;
}

/* Record that the script includes a managed script. The included script is
 * owned by its includes when an include loaded it, which unloads it once no
 * script includes it anymore. */
static void flecs_script_include_record(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t included,
    bool loaded)
{
    ecs_vec_append_t(NULL, &v->base.script->includes, ecs_entity_t)[0] =
        included;

    if (loaded || ecs_get_target(v->world, included, EcsScriptIncludedBy, 0)) {
        ecs_add_pair(v->world, included, EcsScriptIncludedBy, v->script_entity);
        ecs_vec_append_t(NULL, &v->base.script->owned_includes,
            ecs_entity_t)[0] = included;
    }
}

static int flecs_script_include_node(
    ecs_script_eval_visitor_t *v,
    ecs_script_include_t *node)
{
    if (flecs_script_include_is_absolute(node->filename)) {
        flecs_script_eval_error(v, node,
            "include path '%s' must be relative", node->filename);
        return -1;
    }

    if (flecs_script_include_has_parent_dir(node->filename)) {
        flecs_script_eval_error(v, node,
            "include path '%s' must not contain '..'", node->filename);
        return -1;
    }

    ecs_script_runtime_t *rt = flecs_script_runtime_get(v->world);
    if (rt->include_nesting >= FLECS_SCRIPT_INCLUDE_DEPTH_MAX) {
        flecs_script_eval_error(v, node,
            "too many nested includes for '%s', is there an include cycle?",
                node->filename);
        return -1;
    }

    const char *script_name = NULL;
    if (v->script_entity) {
        const EcsScript *sc = ecs_get(v->world, v->script_entity, EcsScript);
        if (sc && sc->filename) {
            script_name = sc->filename;
        }
    }

    if (!script_name) {
        script_name = v->base.script->pub.name;
    }

    char *resolved = flecs_script_include_resolve(
        script_name, node->filename);

    int result = 0;
    rt->include_nesting ++;

    if (v->script_entity) {
        char *script_path = ecs_get_path_w_sep(
            v->world, 0, v->script_entity, "/", NULL);
        char *entity_path = flecs_script_include_resolve(
            script_path, node->filename);
        ecs_os_free(script_path);
        ecs_entity_t existing = ecs_lookup_path_w_sep(
            v->world, 0, entity_path, "/", "/", false);
        const EcsScript *existing_script = existing ?
            ecs_get(v->world, existing, EcsScript) : NULL;

        if (existing_script && existing_script->filename &&
            ecs_os_strcmp(existing_script->filename, resolved))
        {
            ecs_os_free(entity_path);
            entity_path = ecs_os_strdup(resolved);
            existing = ecs_lookup_path_w_sep(
                v->world, 0, entity_path, "/", "/", false);
            existing_script = existing ?
                ecs_get(v->world, existing, EcsScript) : NULL;
        }

        if (existing_script && !existing_script->error) {
            ecs_os_free(entity_path);
            flecs_script_include_record(v, existing, false);
            goto done;
        }

        ecs_entity_t prev_scope = ecs_set_scope(v->world, 0);
        ecs_entity_t include_entity = ecs_new_from_path_w_sep(
            v->world, 0, entity_path, "/", "/");
        ecs_os_free(entity_path);
        rt->include_depth ++;
        ecs_entity_t e = ecs_script_init(v->world, &(ecs_script_desc_t){
            .entity = include_entity,
            .filename = resolved,
            .ir = v->base.script->ir_enabled
        });
        rt->include_depth --;
        ecs_set_scope(v->world, prev_scope);

        if (!rt->include_depth) {
            flecs_script_run_pending_resolves(v->world);
        }

        if (!e) {
            if (!existing) {
                ecs_delete(v->world, include_entity);
            }

            flecs_script_eval_error(v, node,
                "failed to include managed script '%s'", resolved);
            result = -1;
            goto done;
        }

        flecs_script_include_record(v, e, !existing);

        const EcsScript *sc = ecs_get(v->world, e, EcsScript);
        if (sc && sc->error) {
            flecs_script_include_failed(v->base.script, e);
            result = -1;
        }
    } else {
        char *code = flecs_load_from_file(resolved);
        if (!code) {
            flecs_script_eval_error(v, node,
                "failed to load include '%s'", resolved);
            result = -1;
            goto done;
        }

        ecs_script_eval_desc_t parse_desc = {
            .ir = v->base.script->ir_enabled
        };
        ecs_script_t *included = ecs_script_parse(
            v->world, resolved, code, &parse_desc, NULL);
        ecs_os_free(code);
        if (!included) {
            result = -1;
            goto done;
        }

        ecs_script_eval_desc_t desc = {
            .runtime = ecs_script_runtime_new(),
            .ir = v->base.script->ir_enabled
        };

        if (ecs_script_eval(included, &desc, NULL)) {
            result = -1;
        }

        ecs_script_runtime_free(desc.runtime);
        ecs_script_free(included);
    }

done:
    rt->include_nesting --;
    ecs_os_free(resolved);
    return result;
}

int flecs_script_eval_include(
    ecs_script_eval_visitor_t *v,
    ecs_script_include_t *node)
{
    int32_t i = v->base.depth - 1;
    for (; i >= 0; i --) {
        if (v->base.nodes[i]->kind == EcsAstScope) {
            break;
        }
    }

    if (i < 0 || (ecs_script_scope_t*)v->base.nodes[i] !=
        v->base.script->root)
    {
        flecs_script_eval_error(v, node,
            "include is only allowed at the root scope");
        return -1;
    }

    return 0;
}

int flecs_script_visit_include(
    ecs_script_eval_visitor_t *v,
    ecs_script_scope_t *scope)
{
    ecs_script_node_t **nodes = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);

    ecs_vec_clear(&v->base.script->failed_includes);
    ecs_vec_clear(&v->base.script->includes);
    ecs_vec_clear(&v->base.script->owned_includes);

    ecs_vec_t pending;
    ecs_vec_init_t(NULL, &pending, ecs_script_include_t*, 0);

    for (i = 0; i < count; i ++) {
        if (nodes[i]->kind != EcsAstInclude) {
            continue;
        }

        ecs_vec_append_t(NULL, &pending, ecs_script_include_t*)[0] =
            (ecs_script_include_t*)nodes[i];
    }

    count = ecs_vec_count(&pending);
    if (!count) {
        ecs_vec_fini_t(NULL, &pending, ecs_script_include_t*);
        return 0;
    }

    if (count == 1) {
        int result = flecs_script_include_node(
            v, ecs_vec_first_t(&pending, ecs_script_include_t*)[0]);
        ecs_vec_fini_t(NULL, &pending, ecs_script_include_t*);
        return result;
    }

    char *error = NULL;
    bool progress = true;

    while (progress && ecs_vec_count(&pending)) {
        ecs_os_free(error);
        error = NULL;
        progress = false;

        flecs_log_capture_push(true);
        bool prev_append = flecs_log_capture_set_append(true);

        ecs_script_include_t **elems = ecs_vec_first(&pending);
        int32_t remaining = 0;
        count = ecs_vec_count(&pending);
        for (i = 0; i < count; i ++) {
            if (flecs_script_include_node(v, elems[i])) {
                elems[remaining ++] = elems[i];
            } else {
                progress = true;
            }
        }

        ecs_vec_set_count_t(NULL, &pending, ecs_script_include_t*, remaining);

        flecs_log_capture_set_append(prev_append);
        error = flecs_log_capture_pop();
    }

    int result = 0;
    if (ecs_vec_count(&pending)) {
        if (error) {
            ecs_err("%s", error);
        }

        result = -1;
    }

    ecs_os_free(error);
    ecs_vec_fini_t(NULL, &pending, ecs_script_include_t*);

    return result;
}

#endif
