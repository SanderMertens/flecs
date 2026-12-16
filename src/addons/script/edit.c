/**
 * @file addons/script/edit.c
 * @brief Source preserving script edits.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT

#include "script.h"
#include "modules/command.h"

typedef enum flecs_script_edit_kind_t {
    FlecsScriptEditValue,
    FlecsScriptEditRemove,
    FlecsScriptEditDelete
} flecs_script_edit_kind_t;

typedef struct flecs_script_edit_t {
    ecs_entity_t entity;
    ecs_id_t component;
    flecs_script_edit_kind_t kind;
    int32_t offset;
    int32_t length;
    int32_t seq;
    int32_t open_len;  /* Length of scope open text that inserts can share */
    int32_t close_len; /* Length of scope close text that inserts can share */
    char *text;
} flecs_script_edit_t;

/* Key that identifies the single edit recorded for a component of an entity. */
typedef struct flecs_script_edit_key_t {
    ecs_entity_t entity;
    ecs_id_t component;
} flecs_script_edit_key_t;

struct ecs_script_edits_t {
    ecs_script_t *script;
    ecs_vec_t edits;
    ecs_hashmap_t index; /* hashmap<flecs_script_edit_key_t, int32_t> with the
                          * index of the edit for a key, incremented by one */
    char *step;
    int32_t width;
    int32_t seq;
};

static uint64_t flecs_script_edit_key_hash(
    const void *ptr)
{
    return flecs_hash(ptr, ECS_SIZEOF(flecs_script_edit_key_t));
}

static int flecs_script_edit_key_compare(
    const void *first,
    const void *second)
{
    return ecs_os_memcmp(first, second, ECS_SIZEOF(flecs_script_edit_key_t));
}

typedef enum flecs_script_value_style_t {
    FlecsScriptValueOther,
    FlecsScriptValueNamed,
    FlecsScriptValuePositional,
    FlecsScriptValueEmpty
} flecs_script_value_style_t;

static bool flecs_script_edit_is_ident(
    char c)
{
    return isalpha((unsigned char)c) || isdigit((unsigned char)c) ||
        c == '_' || c == '.';
}

static const char* flecs_script_edit_skip_ws(
    const char *pos,
    const char *end)
{
    while (pos < end) {
        if (isspace((unsigned char)pos[0])) {
            pos ++;
        } else if (pos[0] == '/' && (pos + 1) < end && pos[1] == '/') {
            while (pos < end && pos[0] != '\n') {
                pos ++;
            }
        } else if (pos[0] == '/' && (pos + 1) < end && pos[1] == '*') {
            pos += 2;
            while (pos < end && !(pos[0] == '*' && (pos + 1) < end &&
                pos[1] == '/'))
            {
                pos ++;
            }
            if (pos < end) {
                pos += 2;
            }
        } else {
            break;
        }
    }

    return pos;
}

typedef struct flecs_script_edit_walk_t {
    int (*action)(ecs_script_entity_t *node, void *ctx);
    void *ctx;
} flecs_script_edit_walk_t;

static int flecs_script_edit_walk(
    ecs_script_scope_t *scope,
    void *ctx)
{
    flecs_script_edit_walk_t *walk = ctx;
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    for (int32_t i = 0; i < ecs_vec_count(&scope->stmts); i ++) {
        ecs_script_node_t *node = stmts[i];
        if (node->kind == EcsAstTemplate || node->kind == EcsAstFor ||
            node->kind == EcsAstFunction || node->kind == EcsAstAsync)
        {
            continue;
        }

        if (node->kind == EcsAstEntity) {
            int result = walk->action((ecs_script_entity_t*)node, walk->ctx);
            if (result) {
                return result;
            }
        }

        int result = flecs_script_visit_scopes(node, flecs_script_edit_walk, ctx);
        if (result) {
            return result;
        }
    }

    return 0;
}

static int flecs_script_edit_index_entity(
    ecs_script_entity_t *entity,
    void *ctx)
{
    ecs_script_impl_t *impl = ctx;
    if (entity->symbol >= 0 &&
        entity->symbol < ecs_vec_count(&impl->state.symbol_slots))
    {
        ecs_script_symbol_slot_t *slot = ecs_vec_get_t(
            &impl->state.symbol_slots, ecs_script_symbol_slot_t, entity->symbol);
        if (slot->entity && !ecs_map_get(&impl->entity_index, slot->entity)) {
            ecs_map_insert_ptr(&impl->entity_index, slot->entity, entity);
        }
    }

    return 0;
}

static bool flecs_script_edit_is_template_entity(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    if (!world || !ecs_is_alive(world, entity)) {
        return false;
    }

    return ecs_get_target(world, entity, EcsScriptTemplate, 0) != 0;
}

static ecs_script_entity_t* flecs_script_edit_find(
    ecs_script_impl_t *impl,
    ecs_entity_t entity)
{
    if (!entity) {
        return NULL;
    }

    if (flecs_script_edit_is_template_entity(impl->pub.world, entity)) {
        return NULL;
    }

    if (!impl->entity_index_valid || impl->entity_index_visit != impl->state.visit) {
        ecs_map_fini(&impl->entity_index);
        ecs_map_init(&impl->entity_index, NULL);
        flecs_script_edit_walk_t walk = {flecs_script_edit_index_entity, impl};
        flecs_script_edit_walk(impl->root, &walk);
        impl->entity_index_valid = true;
        impl->entity_index_visit = impl->state.visit;
    }

    return ecs_map_get_ptr(&impl->entity_index, entity);
}

void flecs_script_edit_cache_fini(
    ecs_script_impl_t *impl)
{
    if (impl->entity_index_valid) {
        ecs_map_fini(&impl->entity_index);
        impl->entity_index_valid = false;
    }
}

typedef struct flecs_script_edit_symbol_t {
    int32_t symbol;
    ecs_script_entity_t *node;
} flecs_script_edit_symbol_t;

static int flecs_script_edit_find_symbol(
    ecs_script_entity_t *node,
    void *ctx)
{
    flecs_script_edit_symbol_t *symbol = ctx;
    if (node->symbol != symbol->symbol) {
        return 0;
    }

    symbol->node = node;
    return 1;
}

static ecs_script_entity_t* flecs_script_edit_find_in_instance(
    ecs_script_impl_t *impl,
    ecs_entity_t entity,
    ecs_entity_t instance,
    ecs_entity_t template_entity)
{
    ecs_world_t *world = impl->pub.world;

    const EcsScript *sc = ecs_get(world, template_entity, EcsScript);
    if (!sc || !sc->script || !sc->template_) {
        return NULL;
    }

    if (sc->script != &impl->pub) {
        return NULL;
    }

    const EcsScriptTemplateRoot *root = ecs_get_pair(
        world, instance, EcsScriptTemplateRoot, template_entity);
    if (!root) {
        return NULL;
    }

    ecs_script_template_t *template = sc->template_;
    const ecs_script_symbol_slot_t *slots = ecs_vec_first(&root->state.symbol_slots);
    int32_t i, count = ecs_vec_count(&root->state.symbol_slots);
    int32_t slot = -1;

    for (i = 0; i < count; i ++) {
        if (slots[i].entity == entity) {
            slot = i;
            break;
        }
    }

    if (slot == -1) {
        return NULL;
    }

    int32_t symbol = template->symbol_offset + slot;
    if (symbol == template->root_symbol) {
        return NULL;
    }

    if (!template->node || !template->node->scope) {
        return NULL;
    }

    flecs_script_edit_symbol_t find = {symbol, NULL};
    flecs_script_edit_walk_t walk = {flecs_script_edit_find_symbol, &find};
    flecs_script_edit_walk(template->node->scope, &walk);
    ecs_script_entity_t *node = find.node;
    if (!node || node->name_expr || !node->node.pos || !node->node.end) {
        return NULL;
    }

    return node;
}

static ecs_script_entity_t* flecs_script_edit_find_in_template(
    ecs_script_impl_t *impl,
    ecs_entity_t entity,
    ecs_entity_t *template_out)
{
    ecs_world_t *world = impl->pub.world;
    if (!world || !entity || !ecs_is_alive(world, entity)) {
        return NULL;
    }

    ecs_entity_t instance = ecs_get_target(world, entity, EcsChildOf, 0);

    while (instance) {
        int32_t i = 0;
        ecs_entity_t template_entity;

        while ((template_entity = ecs_get_target(
            world, instance, ecs_id(EcsScriptTemplateRoot), i ++)))
        {
            ecs_script_entity_t *node = flecs_script_edit_find_in_instance(
                impl, entity, instance, template_entity);
            if (node) {
                if (template_out) {
                    template_out[0] = template_entity;
                }

                return node;
            }
        }

        instance = ecs_get_target(world, instance, EcsChildOf, 0);
    }

    return NULL;
}

static ecs_script_entity_t* flecs_script_edit_find_w_template(
    ecs_script_impl_t *impl,
    ecs_entity_t entity,
    ecs_entity_t *template_out)
{
    if (template_out) {
        template_out[0] = 0;
    }

    ecs_script_entity_t *node = flecs_script_edit_find(impl, entity);
    if (!node) {
        node = flecs_script_edit_find_in_template(impl, entity, template_out);
    }

    if (!node || !node->node.pos || !node->node.end) {
        return NULL;
    }

    return node;
}

bool ecs_script_entity_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_script_source_t *source)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));

    ecs_entity_t template_entity = 0;
    ecs_script_entity_t *node = flecs_script_edit_find_w_template(
        impl, entity, &template_entity);
    if (!node) {
        if (!entity || !ecs_is_alive(script->world, entity)) {
            return false;
        }
        const EcsScript *sc = ecs_get(script->world, entity, EcsScript);
        if (!sc || sc->script != script || !sc->template_) {
            return false;
        }

        if (source) {
            const ecs_script_node_t *decl = &sc->template_->node->node;
            source->offset = flecs_ito(int32_t, decl->pos - script->code);
            source->length = flecs_ito(int32_t, decl->end - decl->pos);
            source->has_scope = true;
            source->template_ = 0;
            flecs_script_pos_to_line_col(impl, decl->pos,
                &source->line, &source->column);
        }
        return true;
    }

    if (source) {
        source->offset = flecs_ito(int32_t, node->node.pos - script->code);
        source->length = flecs_ito(int32_t, node->node.end - node->node.pos);
        source->has_scope = node->scope != NULL && node->scope->open != NULL;
        source->template_ = template_entity;
        flecs_script_pos_to_line_col(impl, node->node.pos,
            &source->line, &source->column);
    }

    return true;
error:
    return false;
}

static ecs_entity_t flecs_script_edit_template_owner(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t src,
    ecs_entity_t rel,
    bool *has_template)
{
    ecs_entity_t template_entity;
    int32_t i = 0;
    while ((template_entity = ecs_get_target(world, src, rel, i ++))) {
        *has_template = true;
        const EcsScript *sc = ecs_get(world, template_entity, EcsScript);
        if (!sc || !sc->script) {
            continue;
        }

        ecs_entity_t owner = flecs_script_impl(sc->script)->entity;
        if (owner && ecs_script_entity_source(sc->script, entity, NULL)) {
            return owner;
        }
    }

    return 0;
}

ecs_entity_t ecs_script_entity_owner(
    const ecs_world_t *stage,
    ecs_entity_t entity)
{
    ecs_check(stage != NULL, ECS_INVALID_PARAMETER, NULL);

    const ecs_world_t *world = ecs_get_world(stage);
    if (!entity || !ecs_is_alive(world, entity)) {
        return 0;
    }

    const EcsScript *decl = ecs_get(world, entity, EcsScript);
    if (decl && decl->template_ && decl->script) {
        return flecs_script_impl(decl->script)->entity;
    }

    bool in_template_body = false;
    ecs_entity_t owner = flecs_script_edit_template_owner(
        world, entity, entity, EcsScriptTemplate, &in_template_body);
    if (owner || in_template_body) {
        return owner;
    }

    ecs_entity_t script_entity = ecs_get_target(
        world, entity, ecs_id(EcsScript), 0);
    if (script_entity) {
        const EcsScript *sc = ecs_get(world, script_entity, EcsScript);
        if (sc && sc->script && !sc->template_ &&
            ecs_script_entity_source(sc->script, entity, NULL))
        {
            return script_entity;
        }
    }

    ecs_entity_t instance = entity;
    while ((instance = ecs_get_target(world, instance, EcsChildOf, 0))) {
        owner = flecs_script_edit_template_owner(world, entity, instance,
            ecs_id(EcsScriptTemplateRoot), &in_template_body);
        if (owner) {
            return owner;
        }
    }

    return 0;
error:
    return 0;
}

static void flecs_script_edit_using_scopes(
    ecs_script_impl_t *impl,
    ecs_vec_t *scopes)
{
    ecs_world_t *world = impl->pub.world;
    ecs_script_node_t **stmts = ecs_vec_first(&impl->root->stmts);
    int32_t i, count = ecs_vec_count(&impl->root->stmts);

    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind == EcsAstModule) {
            ecs_script_module_t *m = (ecs_script_module_t*)stmts[i];
            if (m->eval) {
                ecs_vec_append_t(NULL, scopes, ecs_entity_t)[0] = m->eval;
            }
        } else if (stmts[i]->kind == EcsAstUsing) {
            ecs_script_using_t *u = (ecs_script_using_t*)stmts[i];
            if (!u->eval) {
                continue;
            }

            int32_t len = ecs_os_strlen(u->name);
            bool wildcard = len > 2 && !ecs_os_strcmp(&u->name[len - 2], ".*");

            ecs_vec_append_t(NULL, scopes, ecs_entity_t)[0] = u->eval;

            if (wildcard) {
                ecs_iter_t it = ecs_children(world, u->eval);
                while (ecs_children_next(&it)) {
                    int32_t e;
                    for (e = 0; e < it.count; e ++) {
                        ecs_vec_append_t(NULL, scopes, ecs_entity_t)[0] =
                            it.entities[e];
                    }
                }
            }
        }
    }
}

ecs_entity_t ecs_script_lookup(
    const ecs_script_t *script,
    ecs_entity_t scope,
    const char *name)
{
    ecs_vec_t scopes;
    ecs_vec_init_t(NULL, &scopes, ecs_entity_t, 0);
    flecs_script_edit_using_scopes(flecs_script_impl(ECS_CONST_CAST(ecs_script_t*, script)), &scopes);
    ecs_entity_t result = flecs_script_lookup_path(
        script->world, scope, &scopes, name);
    ecs_vec_fini_t(NULL, &scopes, ecs_entity_t);
    return result;
}

char* ecs_script_id_str(
    const ecs_script_t *script,
    ecs_entity_t scope,
    ecs_id_t id)
{
    ecs_world_t *world = script->world;
    if (ECS_IS_PAIR(id)) {
        char *a = ecs_script_id_str(script, scope, ecs_pair_first(world, id));
        char *b = ecs_script_id_str(script, scope, ecs_pair_second(world, id));
        char *result = a && b ? flecs_asprintf("(%s, %s)", a, b) : NULL;
        ecs_os_free(a);
        ecs_os_free(b);
        return result;
    }

    if (id & ECS_ID_FLAGS_MASK) {
        return NULL;
    }

    char *path = ecs_get_path(world, id);
    if (!path) {
        return NULL;
    }

    const char *best = path;
    for (const char *ptr = path; *ptr; ptr ++) {
        if (*ptr == '.' && ecs_script_lookup(script, scope, ptr + 1) == id) {
            best = ptr + 1;
        }
    }
    if (best != path) {
        char *result = ecs_os_strdup(best);
        ecs_os_free(path);
        return result;
    }
    return path;
}

static flecs_script_value_style_t flecs_script_edit_value_style(
    const char *pos,
    const char *end)
{
    if (pos >= end) {
        return FlecsScriptValueOther;
    }

    char open = pos[0];
    if (open != '{' && open != '(') {
        return FlecsScriptValueOther;
    }

    char close = (open == '{') ? '}' : ')';

    const char *cur = flecs_script_edit_skip_ws(pos + 1, end);
    if (cur >= end || cur[0] == close) {
        return FlecsScriptValueEmpty;
    }

    if (!isalpha((unsigned char)cur[0]) && cur[0] != '_') {
        return FlecsScriptValuePositional;
    }

    while (cur < end && flecs_script_edit_is_ident(cur[0])) {
        cur ++;
    }

    cur = flecs_script_edit_skip_ws(cur, end);

    if (cur < end && cur[0] == ':' && ((cur + 1) >= end || cur[1] != ':')) {
        return FlecsScriptValueNamed;
    }

    return FlecsScriptValuePositional;
}

static char* flecs_script_edit_value_str(
    ecs_world_t *world,
    ecs_id_t component,
    const void *value,
    const char *str,
    flecs_script_value_style_t style,
    bool parens)
{
    if (str) {
        return ecs_os_strdup(str);
    }

    ecs_entity_t type = ecs_get_typeid(world, component);
    if (!type) {
        char *idstr = ecs_id_str(world, component);
        ecs_err("cannot serialize value for '%s': not a component", idstr);
        ecs_os_free(idstr);
        return NULL;
    }

    bool positional = style == FlecsScriptValuePositional ||
        style == FlecsScriptValueEmpty;
    char *expr = flecs_script_ptr_to_expr_precise(world, type, value, positional);
    if (!expr) {
        return NULL;
    }

    if (parens) {
        ecs_size_t len = ecs_os_strlen(expr);
        if (len >= 2 && expr[0] == '{' && expr[len - 1] == '}') {
            expr[0] = '(';
            expr[len - 1] = ')';
        }
    }

    return expr;
}

static ecs_script_node_t* flecs_script_edit_find_stmt(
    ecs_script_entity_t *entity,
    ecs_id_t component)
{
    ecs_script_scope_t *scope = entity->scope;
    if (!scope) {
        return NULL;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    ecs_script_node_t *result = NULL;

    for (i = 0; i < count; i ++) {
        ecs_script_node_t *node = stmts[i];
        if (node->kind == EcsAstComponent) {
            if (((ecs_script_component_t*)node)->id.eval == component) {
                result = node;
            }
        } else if (node->kind == EcsAstTag) {
            if (((ecs_script_tag_t*)node)->id.eval == component) {
                result = node;
            }
        }
    }

    return result;
}

typedef struct flecs_script_edit_block_t {
    ecs_script_impl_t *script;
    ecs_entity_t entity;
    ecs_id_t component;
    ecs_script_entity_t *block;
} flecs_script_edit_block_t;

static int flecs_script_edit_match_block(
    ecs_script_entity_t *node,
    void *ctx)
{
    flecs_script_edit_block_t *find = ctx;
    const ecs_vec_t *slots = &find->script->state.symbol_slots;
    ecs_entity_t e = node->eval;
    if (node->symbol >= 0 && node->symbol < ecs_vec_count(slots)) {
        e = ecs_vec_get_t(slots, ecs_script_symbol_slot_t, node->symbol)->entity;
    }
    if ((e == find->entity || (e == EcsVariable &&
        flecs_script_get_src(find->script->pub.world, e, find->component)
            == find->entity)) &&
        flecs_script_edit_find_stmt(node, find->component))
    {
        find->block = node;
    }
    return 0;
}

static ecs_script_entity_t* flecs_script_edit_block(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    ecs_entity_t *template_out)
{
    ecs_script_impl_t *impl = flecs_script_impl(ECS_CONST_CAST(ecs_script_t*, script));
    ecs_script_entity_t *node = flecs_script_edit_find_w_template(
        impl, entity, template_out);
    if (node && flecs_script_edit_find_stmt(node, component)) {
        return node;
    }

    flecs_script_edit_block_t find = {impl, entity, component, node};
    flecs_script_edit_walk_t walk = {flecs_script_edit_match_block, &find};
    flecs_script_edit_walk(impl->root, &walk);
    return find.block;
}

static const char* flecs_script_edit_line_start(
    const char *code,
    const char *pos)
{
    while (pos > code && pos[-1] != '\n') {
        pos --;
    }
    return pos;
}

static char* flecs_script_edit_indent_str(
    const char *code,
    const char *pos)
{
    const char *start = flecs_script_edit_line_start(code, pos);
    const char *cur = start;
    while (cur < pos && (cur[0] == ' ' || cur[0] == '\t')) {
        cur ++;
    }

    int32_t len = flecs_ito(int32_t, cur - start);
    char *result = ecs_os_malloc_n(char, len + 1);
    ecs_os_memcpy(result, start, len);
    result[len] = '\0';
    return result;
}

static char* flecs_script_edit_step(
    const char *code)
{
    while ((code = strchr(code, '\n'))) {
        const char *line = ++ code;
        while (*code == ' ' || *code == '\t') {
            code ++;
        }
        if (code != line && *code && *code != '\n') {
            return flecs_asprintf("%.*s", flecs_ito(int, code - line), line);
        }
    }
    return ecs_os_strdup("  ");
}

void ecs_script_edits_set_width(
    ecs_script_edits_t *edits,
    int32_t width)
{
    edits->width = width;
}

static void flecs_script_edit_line_span(
    const char *code,
    const char *start,
    const char *end,
    int32_t *offset_out,
    int32_t *length_out)
{
    const char *begin = flecs_script_edit_line_start(code, start);
    const char *cur = begin;
    while (cur < start && (cur[0] == ' ' || cur[0] == '\t')) {
        cur ++;
    }

    if (cur != start) {
        begin = start;
    }

    const char *finish = end;
    while (finish[0] == ' ' || finish[0] == '\t' || finish[0] == '\r') {
        finish ++;
    }

    if (finish[0] == ';') {
        finish ++;
        while (finish[0] == ' ' || finish[0] == '\t' || finish[0] == '\r') {
            finish ++;
        }
    }

    if (finish[0] == '/' && finish[1] == '/') {
        while (finish[0] && finish[0] != '\n') {
            finish ++;
        }
    }

    if (finish[0] == '\n') {
        finish ++;
    } else if (finish[0]) {
        finish = end;
    }

    *offset_out = flecs_ito(int32_t, begin - code);
    *length_out = flecs_ito(int32_t, finish - begin);
}

static void flecs_script_edit_collapse_blank(
    const char *code,
    int32_t *offset_out,
    int32_t *length_out)
{
    const char *begin = &code[*offset_out];
    const char *finish = begin + *length_out;

    bool blank_before = false;
    {
        const char *cur = begin;
        int32_t newlines = 0;

        while (cur > code) {
            char c = cur[-1];
            if (c == '\n') {
                newlines ++;
                if (newlines >= 2) {
                    break;
                }
            } else if (c != ' ' && c != '\t' && c != '\r') {
                break;
            }

            cur --;
        }

        if (cur == code || newlines >= 2 || cur[-1] == '{') {
            blank_before = true;
        }
    }

    if (!blank_before) {
        return;
    }

    bool blank_after = false;
    int32_t newlines_after = 0;
    {
        const char *cur = finish;

        while (cur[0]) {
            char c = cur[0];
            if (c == '\n') {
                newlines_after ++;
            } else if (c != ' ' && c != '\t' && c != '\r') {
                break;
            }

            cur ++;
        }

        if (!cur[0] || newlines_after >= 1 || cur[0] == '}') {
            blank_after = true;
        }
    }

    if (!blank_after) {
        return;
    }

    if (newlines_after >= 1) {
        const char *cur = finish;
        while (cur[0] == ' ' || cur[0] == '\t' || cur[0] == '\r') {
            cur ++;
        }
        if (cur[0] == '\n') {
            *length_out += flecs_ito(int32_t, (cur + 1) - finish);
        }

        return;
    }

    if (begin > code && begin[-1] == '\n') {
        const char *cur = begin - 1;
        while (cur > code &&
            (cur[-1] == ' ' || cur[-1] == '\t' || cur[-1] == '\r'))
        {
            cur --;
        }

        if (cur == code || cur[-1] == '\n') {
            int32_t delta = flecs_ito(int32_t, begin - cur);
            *offset_out -= delta;
            *length_out += delta;
        }
    }
}

ecs_script_edits_t* ecs_script_edits_new(
    ecs_script_t *script)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_edits_t *result = ecs_os_calloc_t(ecs_script_edits_t);
    result->script = script;
    ecs_vec_init_t(NULL, &result->edits, flecs_script_edit_t, 0);
    result->step = flecs_script_edit_step(script->code);
    flecs_hashmap_init(&result->index, flecs_script_edit_key_t, int32_t,
        flecs_script_edit_key_hash, flecs_script_edit_key_compare, NULL);
    return result;
error:
    return NULL;
}

void ecs_script_edits_free(
    ecs_script_edits_t *edits)
{
    if (!edits) {
        return;
    }

    flecs_script_edit_t *elems = ecs_vec_first(&edits->edits);
    int32_t i, count = ecs_vec_count(&edits->edits);
    for (i = 0; i < count; i ++) {
        ecs_os_free(elems[i].text);
    }

    ecs_os_free(edits->step);
    flecs_hashmap_fini(&edits->index);
    ecs_vec_fini_t(NULL, &edits->edits, flecs_script_edit_t);
    ecs_os_free(edits);
}

static flecs_script_edit_t* flecs_script_edit_add(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    flecs_script_edit_kind_t kind,
    int32_t offset,
    int32_t length,
    char *text)
{
    flecs_script_edit_key_t key = { entity, component };
    flecs_hashmap_result_t slot = flecs_hashmap_ensure(
        &edits->index, &key, int32_t);
    int32_t *index = slot.value;

    if (index[0]) {
        flecs_script_edit_t *elem = ecs_vec_get_t(
            &edits->edits, flecs_script_edit_t, index[0] - 1);
        ecs_os_free(elem->text);
        elem->kind = kind;
        elem->offset = offset;
        elem->length = length;
        elem->open_len = 0;
        elem->close_len = 0;
        elem->text = text;
        return elem;
    }

    flecs_script_edit_t *elem = ecs_vec_append_t(
        NULL, &edits->edits, flecs_script_edit_t);
    elem->entity = entity;
    elem->component = component;
    elem->kind = kind;
    elem->offset = offset;
    elem->length = length;
    elem->seq = edits->seq ++;
    elem->open_len = 0;
    elem->close_len = 0;
    elem->text = text;
    index[0] = ecs_vec_count(&edits->edits);
    return elem;
}

static ecs_script_entity_t* flecs_script_edit_entity(
    ecs_script_edits_t *edits,
    ecs_entity_t entity)
{
    ecs_script_impl_t *impl = flecs_script_impl(edits->script);
    ecs_script_entity_t *node = flecs_script_edit_find_w_template(
        impl, entity, NULL);
    if (!node) {
        char *path = ecs_get_path(edits->script->world, entity);
        ecs_err("entity '%s' is not declared by an editable statement in "
            "script '%s'", path ? path : "?", edits->script->name);
        ecs_os_free(path);
        return NULL;
    }

    return node;
}

static void flecs_edit_locate(
    ecs_expr_node_t *node)
{
    if (node->kind != EcsExprInitializer) {
        return;
    }
    ecs_expr_initializer_t *init = (ecs_expr_initializer_t*)node;
    ecs_expr_initializer_element_t *elems = ecs_vec_first(&init->elements);
    const char *ptr = node->pos + 1;
    for (int32_t i = 0; i < ecs_vec_count(&init->elements); i ++) {
        ecs_expr_node_t *value = elems[i].value;
        ptr = flecs_script_edit_skip_ws(ptr, node->end);
        if (*ptr == ',') {
            ptr = flecs_script_edit_skip_ws(ptr + 1, node->end);
        }
        if (elems[i].member) {
            ptr = flecs_script_edit_skip_ws(ptr + ecs_os_strlen(elems[i].member),
                node->end);
            if (*ptr == ':') {
                ptr = flecs_script_edit_skip_ws(ptr + 1, node->end);
            }
        }
        if (!elems[i].key && ptr < value->end) {
            value->pos = ptr;
        }
        flecs_edit_locate(value);
        ptr = value->end;
    }
}

static ecs_script_t* flecs_edit_parse(
    ecs_world_t *world,
    const char *text)
{
    ecs_parser_t parser;
    ecs_script_t *script = flecs_script_parse_init(world, NULL, text, &parser);
    parser.significant_newline = false;
    ecs_expr_node_t **out = &parser.script->expr;
    const char *end;
    if (*text == '(') {
        end = flecs_script_parse_initializer(&parser, script->code + 1, ')', out);
    } else {
        end = flecs_script_parse_expr(&parser, script->code, 0, out);
    }
    if (!end || !*out || *end) {
        ecs_script_free(script);
        return NULL;
    }
    (*out)->pos = script->code;
    (*out)->end = end;
    flecs_edit_locate(*out);
    return script;
}

static ecs_expr_initializer_t* flecs_edit_initializer(
    ecs_expr_node_t *node)
{
    if (node && (node->kind == EcsExprInitializer ||
        node->kind == EcsExprEmptyInitializer))
    {
        return (ecs_expr_initializer_t*)node;
    }
    return NULL;
}

static ecs_entity_t flecs_edit_type(
    const ecs_script_t *script,
    ecs_entity_t type,
    const char *name,
    int32_t *index)
{
    ecs_world_t *world = script->world;
    if (!type) {
        return 0;
    }
    if (type == ecs_id(ecs_value_t) || ecs_has(world, type, EcsValue)) {
        return name ? ecs_script_lookup(script, 0, name) : 0;
    }

    const EcsStruct *st = ecs_get(world, type, EcsStruct);
    if (st) {
        ecs_member_t *members = ecs_vec_first(&st->members);
        for (int32_t i = 0; i < ecs_vec_count(&st->members); i ++) {
            if (name ? !ecs_os_strcmp(members[i].name, name) : i == *index) {
                *index = i;
                return members[i].type;
            }
        }
    } else if (!name) {
        const EcsArray *a = ecs_get(world, type, EcsArray);
        const EcsVector *v = ecs_get(world, type, EcsVector);
        return a && *index < a->count ? a->type : v ? v->type : 0;
    }
    return 0;
}

static bool flecs_edit_literal(
    const ecs_script_t *script,
    ecs_entity_t type,
    ecs_expr_node_t *node)
{
    if (node->kind == EcsExprValue) {
        return true;
    }
    if (node->kind == EcsExprIdentifier && type) {
        return type == ecs_id(ecs_entity_t) || type == ecs_id(ecs_id_t) ||
            ecs_has(script->world, type, EcsEnum) ||
            ecs_has(script->world, type, EcsBitmask);
    }
    ecs_expr_initializer_t *init = flecs_edit_initializer(node);
    if (!init) {
        return false;
    }
    ecs_expr_initializer_element_t *elems = ecs_vec_first(&init->elements);
    for (int32_t i = 0; i < ecs_vec_count(&init->elements); i ++) {
        int32_t index = i;
        ecs_entity_t child = flecs_edit_type(script, type, elems[i].member,
            &index);
        if (!flecs_edit_literal(script, child, elems[i].value)) {
            return false;
        }
    }
    return true;
}

static char* flecs_edit_append_member(
    ecs_expr_initializer_t *init,
    const char *name,
    const char *value)
{
    if (!init) {
        return flecs_asprintf("{%s: %s}", name, value);
    }
    if (!ecs_vec_count(&init->elements)) {
        return flecs_asprintf("%c%s: %s%c", init->node.pos[0],
            name, value, init->node.end[-1]);
    }

    const char *pos = init->node.pos, *close = init->node.end - 1;
    ecs_expr_initializer_element_t *elems = ecs_vec_first(&init->elements);
    int32_t count = ecs_vec_count(&init->elements);
    const char *end = elems[count - 1].value->end;
    const char *tail = flecs_script_edit_skip_ws(end, close);
    bool comma = tail != close && *tail == ',';
    const char *line = flecs_script_edit_line_start(pos, close);
    if (line <= end) {
        return flecs_asprintf("%.*s, %s: %s%c",
            flecs_ito(int, end - pos), pos, name, value, *close);
    }

    bool separated = count == 1 ||
        *flecs_script_edit_skip_ws(elems[0].value->end, close) == ',';
    char *indent = flecs_script_edit_indent_str(pos, elems[count - 1].value->pos);
    char *out = flecs_asprintf("%.*s%s%.*s%s%s: %s%s\n%.*s",
        flecs_ito(int, end - pos), pos, separated && !comma ? "," : "",
        flecs_ito(int, line - end), end, indent, name, value, comma ? "," : "",
        flecs_ito(int, close - line + 1), line);
    ecs_os_free(indent);
    return out;
}

static char* flecs_edit_replace(
    ecs_expr_node_t *node,
    ecs_expr_node_t *child,
    const char *value)
{
    return flecs_asprintf("%.*s%s%.*s",
        flecs_ito(int, child->pos - node->pos), node->pos, value,
        flecs_ito(int, node->end - child->end), child->end);
}

static char* flecs_edit_member(
    const ecs_script_t *script,
    ecs_entity_t type,
    ecs_expr_node_t *node,
    const char *path,
    const char *value,
    ecs_script_component_source_t *source,
    int32_t depth)
{
    if (!path || !*path) {
        if (!value && node) {
            source->length = flecs_ito(int32_t, node->end - node->pos);
            source->constant = flecs_edit_literal(script, type, node);
        }
        return value ? ecs_os_strdup(value) : NULL;
    }
    if (!type || depth > ECS_PARSER_MAX_RECURSION_DEPTH) {
        return NULL;
    }
    ecs_expr_initializer_t *init = flecs_edit_initializer(node);
    bool boxed = type == ecs_id(ecs_value_t) ||
        ecs_has(script->world, type, EcsValue);
    if (node && !init && !boxed) {
        return NULL;
    }

    int32_t index = 0;
    char name_buf[ECS_MAX_TOKEN_SIZE];
    const char *name = NULL;
    if (*path == '[') {
        char *end;
        long n = strtol(path + 1, &end, 10);
        if (end == path + 1 || *end != ']' || n < 0 || n > INT32_MAX) {
            return NULL;
        }
        index = flecs_ito(int32_t, n);
        path = end + 1;
    } else {
        size_t len = strcspn(path, ".[");
        if (!len || len >= sizeof(name_buf)) {
            return NULL;
        }
        memcpy(name_buf, path, len);
        name_buf[len] = '\0';
        name = name_buf;
        path += len;
    }

    if (node && init && init->is_collection != (name == NULL)) {
        return NULL;
    }
    ecs_entity_t child_type = flecs_edit_type(script, type, name, &index);
    if (!child_type || (*path && *path != '.' && *path != '[') ||
        (*path == '.' && !path[1]))
    {
        return NULL;
    }
    ecs_expr_node_t *child = NULL;
    if (init) {
        ecs_expr_initializer_element_t *elems = ecs_vec_first(&init->elements);
        for (int32_t i = 0; i < ecs_vec_count(&init->elements); i ++) {
            if (elems[i].member ? name && !ecs_os_strcmp(elems[i].member, name)
                : i == index)
            {
                child = elems[i].value;
                break;
            }
        }
    }
    if (!child && (!value || !name)) {
        return NULL;
    }
    if (!value) {
        source->offset += flecs_ito(int32_t, child->pos - node->pos);
    }
    char *part = flecs_edit_member(script, child_type, child,
        *path == '.' ? path + 1 : path, value, source, depth + 1);
    if (!part) {
        return NULL;
    }
    char *out = child ? flecs_edit_replace(node, child, part) :
        flecs_edit_append_member(boxed ? NULL : init, name, part);
    ecs_os_free(part);
    return out;
}

static int flecs_edit_value(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t id,
    const char *path,
    ecs_script_component_source_t *source,
    ecs_script_edits_t *edits,
    const char *value)
{
    ecs_script_entity_t *node = flecs_script_edit_block(
        script, entity, id, &source->template_);
    if (!node) {
        return -1;
    }
    ecs_script_node_t *stmt = flecs_script_edit_find_stmt(node, id);
    char *text = NULL;
    if (stmt && stmt->kind == EcsAstComponent) {
        ecs_script_component_t *comp = (ecs_script_component_t*)stmt;
        if (!comp->value_pos || !comp->value_end) {
            return -1;
        }
        const char *pos = flecs_script_edit_skip_ws(
            comp->value_pos, comp->value_end);
        source->offset = flecs_ito(int32_t, pos - script->code);
        text = flecs_asprintf("%.*s", flecs_ito(int, comp->value_end - pos), pos);
    } else if (!edits) {
        return -1;
    }
    if (edits && text) {
        flecs_script_edit_key_t key = {entity, id};
        int32_t *index = flecs_hashmap_get(&edits->index, &key, int32_t);
        if (index && *index) {
            flecs_script_edit_t *prev = ecs_vec_get_t(
                &edits->edits, flecs_script_edit_t, *index - 1);
            if (prev->kind == FlecsScriptEditValue) {
                ecs_os_strset(&text, prev->text);
            }
        }
    }
    ecs_script_t *parsed = text ? flecs_edit_parse(script->world, text) : NULL;
    ecs_os_free(text);
    if (stmt && stmt->kind == EcsAstComponent && !parsed) {
        return -1;
    }
    ecs_entity_t type = ecs_get_typeid(script->world, id);
    char *out = flecs_edit_member(script, type,
        parsed ? flecs_script_impl(parsed)->expr : NULL,
        path, value, source, 0);
    if (parsed) {
        ecs_script_free(parsed);
    }
    if (!edits) {
        if (!source->length) {
            return -1;
        }
        flecs_script_pos_to_line_col(flecs_script_impl(ECS_CONST_CAST(ecs_script_t*, script)),
            script->code + source->offset, &source->line, &source->column);
        return 0;
    }
    if (!out) {
        return -1;
    }
    int result = ecs_script_edits_set_expr(edits, entity, id, out);
    ecs_os_free(out);
    return result;
}

bool ecs_script_member_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *path,
    ecs_script_component_source_t *source)
{
    ecs_script_component_source_t local = {0};
    int result = flecs_edit_value(script, entity, component, path, &local,
        NULL, NULL);
    if (source) {
        *source = local;
    }
    return result == 0;
}

bool ecs_script_component_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    ecs_script_component_source_t *source)
{
    return ecs_script_member_source(script, entity, component, NULL, source);
}

int ecs_script_edits_set_member(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *path,
    const char *expr)
{
    if (!path || !expr) {
        return -1;
    }
    if (!path[0]) {
        return ecs_script_edits_set_expr(edits, entity, component, expr);
    }
    ecs_script_component_source_t source = {0};
    return flecs_edit_value(edits->script, entity, component, path,
        &source, edits, expr);
}

static void flecs_edit_wrap(
    const ecs_script_edits_t *edits,
    ecs_expr_node_t *node,
    ecs_strbuf_t *buf,
    const char *indent,
    int32_t column)
{
    ecs_expr_initializer_t *init = flecs_edit_initializer(node);
    int32_t len = flecs_ito(int32_t, node->end - node->pos);
    if (!init || !ecs_vec_count(&init->elements) ||
        (len <= edits->width - column &&
        !memchr(node->pos, '\n', flecs_itosize(len))))
    {
        ecs_strbuf_appendstrn(buf, node->pos, len);
        return;
    }

    ecs_expr_initializer_element_t *elems = ecs_vec_first(&init->elements);
    if (elems[0].key) {
        ecs_strbuf_appendstrn(buf, node->pos, len);
        return;
    }
    char *child = flecs_asprintf("%s%s", indent, edits->step);
    ecs_strbuf_appendch(buf, node->pos[0]);
    for (int32_t i = 0; i < ecs_vec_count(&init->elements); i ++) {
        if (i) {
            ecs_strbuf_appendch(buf, ',');
        }
        ecs_strbuf_appendch(buf, '\n');
        ecs_strbuf_appendstr(buf, child);
        int32_t col = ecs_os_strlen(child);
        if (elems[i].member) {
            ecs_strbuf_append(buf, "%s: ", elems[i].member);
            col += ecs_os_strlen(elems[i].member) + 2;
        }
        flecs_edit_wrap(edits, elems[i].value, buf, child,
            col + (i + 1 < ecs_vec_count(&init->elements)));
    }
    ecs_os_free(child);
    ecs_strbuf_appendch(buf, '\n');
    ecs_strbuf_appendstr(buf, indent);
    ecs_strbuf_appendch(buf, node->end[-1]);
}

static char* flecs_edit_format(
    ecs_script_edits_t *edits,
    char *text,
    const char *pos,
    const char *insert_id)
{
    if (edits->width <= 0 || !text || !text[0] || !strchr("({[", text[0]) ||
        strstr(text, "//") || strstr(text, "/*"))
    {
        return text;
    }

    const char *code = edits->script->code;
    int32_t column = flecs_ito(int32_t,
        pos - flecs_script_edit_line_start(code, pos));
    char *indent = flecs_script_edit_indent_str(code, pos);
    if (insert_id) {
        char *child = flecs_asprintf("%s%s", indent, edits->step);
        ecs_os_free(indent);
        indent = child;
        column = ecs_os_strlen(indent) + ecs_os_strlen(insert_id) + 2;
    }

    if (ecs_os_strlen(text) > edits->width - column) {
        ecs_script_t *parsed = flecs_edit_parse(edits->script->world, text);
        if (parsed) {
            ecs_strbuf_t buf = ECS_STRBUF_INIT;
            flecs_edit_wrap(edits, flecs_script_impl(parsed)->expr, &buf,
                indent, column);
            ecs_os_free(text);
            text = ecs_strbuf_get(&buf);
            ecs_script_free(parsed);
        }
    }
    ecs_os_free(indent);
    return text;
}

static void flecs_edit_insert_lines(
    ecs_strbuf_t *buf,
    const char *text,
    const char *step,
    const char *indent)
{
    if (!step) {
        ecs_strbuf_appendstr(buf, text);
        return;
    }
    ecs_size_t len = ecs_os_strlen(text);
    char *tokens = ecs_os_malloc_n(char, len + 1);
    ecs_parser_t parser = {
        .code = text, .pos = text,
        .token_cur = tokens, .token_end = tokens + len + 1
    };
    const char *line = text, *ptr = text;
    int32_t depth = 0;
    while (*line) {
        const char *end = strchr(line, '\n');
        if (!end) {
            end = text + len;
        }
        bool first = line == text;
        if (!first) {
            ecs_strbuf_appendch(buf, '\n');
        }
        if (ptr <= line) {
            line += strspn(line, " \t");
            if (line < end && !first) {
                int32_t n = depth - (*line == '}' || *line == ']');
                ecs_strbuf_appendstr(buf, indent);
                for (int32_t i = 0; i < n; i ++) {
                    ecs_strbuf_appendstr(buf, step);
                }
            }
        }
        ecs_strbuf_appendstrn(buf, line, flecs_ito(int32_t, end - line));
        while (ptr < end) {
            ecs_token_t t;
            const char *pos = flecs_scan_whitespace_and_comment(
                &parser, ptr, NULL);
            if (!pos || pos >= end) {
                ptr = end;
                break;
            }
            ptr = flecs_token_peek(&parser, pos, &t);
            if (!ptr) {
                ptr = text + len;
                break;
            }
            depth += (t.kind == '{' || t.kind == '[') -
                (t.kind == '}' || t.kind == ']');
            if (depth > ECS_PARSER_MAX_RECURSION_DEPTH) {
                ptr = text + len;
            }
        }
        line = *end ? end + 1 : end;
    }
    ecs_os_free(tokens);
}

static int flecs_edit_insert_stmt(
    ecs_script_edits_t *edits,
    ecs_script_entity_t *node,
    ecs_entity_t entity,
    ecs_id_t component,
    char *stmt_str);

static int flecs_script_edit_set_text(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const void *value,
    const char *expr)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(component != 0, ECS_INVALID_PARAMETER, NULL);

    ecs_script_t *script = edits->script;
    const char *code = script->code;

    ecs_script_entity_t *node = flecs_script_edit_block(
        edits->script, entity, component, NULL);
    if (!node) {
        return -1;
    }

    ecs_script_node_t *stmt = flecs_script_edit_find_stmt(node, component);

    if (stmt && stmt->kind == EcsAstComponent) {
        ecs_script_component_t *comp = (ecs_script_component_t*)stmt;
        if (comp->value_pos && comp->value_end &&
            comp->value_pos >= code && comp->value_end > comp->value_pos)
        {
            const char *value_pos = comp->value_pos;
            const char *value_end = comp->value_end;

            while (value_pos < value_end &&
                isspace((unsigned char)value_pos[0]))
            {
                value_pos ++;
            }

            flecs_script_value_style_t style =
                flecs_script_edit_value_style(value_pos, value_end);
            char *text = flecs_script_edit_value_str(script->world, component,
                value, expr, style, value_pos[0] == '(');
            if (!text) {
                return -1;
            }

            text = flecs_edit_format(edits, text, value_pos, NULL);
            flecs_script_edit_add(edits, entity, component,
                FlecsScriptEditValue,
                flecs_ito(int32_t, value_pos - code),
                flecs_ito(int32_t, value_end - value_pos),
                text);

            return 0;
        }
    }

    char *id_str = ecs_script_id_str(script, entity, component);

    if (!id_str) {
        char *idstr = ecs_id_str(script->world, component);
        ecs_err("cannot write component '%s' to script '%s'",
            idstr ? idstr : "?", script->name);
        ecs_os_free(idstr);
        return -1;
    }

    char *value_str = flecs_script_edit_value_str(script->world, component,
        value, expr, FlecsScriptValueNamed, false);
    if (!value_str) {
        ecs_os_free(id_str);
        return -1;
    }

    value_str = flecs_edit_format(edits, value_str, node->node.pos, id_str);
    ecs_strbuf_t stmt_buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&stmt_buf, id_str);
    ecs_strbuf_appendlit(&stmt_buf, ": ");
    ecs_strbuf_appendstr(&stmt_buf, value_str);
    ecs_os_free(value_str);
    ecs_os_free(id_str);
    char *stmt_str = ecs_strbuf_get(&stmt_buf);

    if (stmt && stmt->kind == EcsAstTag && stmt->pos && stmt->end) {
        flecs_script_edit_add(edits, entity, component, FlecsScriptEditValue,
            flecs_ito(int32_t, stmt->pos - code),
            flecs_ito(int32_t, stmt->end - stmt->pos),
            stmt_str);
        return 0;
    }

    return flecs_edit_insert_stmt(edits, node, entity, component, stmt_str);
error:
    return -1;
}

static int flecs_edit_insert_stmt(
    ecs_script_edits_t *edits,
    ecs_script_entity_t *node,
    ecs_entity_t entity,
    ecs_id_t component,
    char *stmt_str)
{
    const char *code = edits->script->code;
    char *indent = flecs_script_edit_indent_str(code, node->node.pos);
    char *child_indent = flecs_asprintf("%s%s", indent, edits->step);

    ecs_script_scope_t *scope = node->scope;
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    int32_t offset, open_len = 0, close_len = 0;

    if (scope && scope->open && scope->node.end) {
        const char *close = scope->node.end - 1;
        const char *anchor = scope->open + 1;
        const char *last_indent = child_indent;
        char *stmt_indent = NULL;

        {
            ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
            int32_t i, count = ecs_vec_count(&scope->stmts);
            for (i = 0; i < count; i ++) {
                if (stmts[i]->end && stmts[i]->end > anchor &&
                    stmts[i]->end <= close)
                {
                    anchor = stmts[i]->end;
                    ecs_os_free(stmt_indent);
                    stmt_indent = flecs_script_edit_indent_str(
                        code, stmts[i]->pos);
                }
            }
        }

        if (stmt_indent) {
            last_indent = stmt_indent;
        }

        const char *newline = NULL;
        const char *cur;
        for (cur = anchor; cur < close; cur ++) {
            if (cur[0] == '\n') {
                newline = cur;
            }
        }

        if (!newline) {
            ecs_strbuf_appendlit(&buf, "\n");
        }

        ecs_strbuf_appendstr(&buf, last_indent);
        flecs_edit_insert_lines(&buf, stmt_str, component ? NULL : edits->step,
            last_indent);
        ecs_strbuf_appendlit(&buf, "\n");
        if (newline) {
            offset = flecs_ito(int32_t, (newline + 1) - code);
        } else {
            ecs_strbuf_appendstr(&buf, indent);
            offset = flecs_ito(int32_t, close - code);
            open_len = 1;
            close_len = ecs_os_strlen(indent);
        }

        ecs_os_free(stmt_indent);
    } else {
        ecs_strbuf_appendlit(&buf, " {\n");
        ecs_strbuf_appendstr(&buf, child_indent);
        flecs_edit_insert_lines(&buf, stmt_str, component ? NULL : edits->step,
            child_indent);
        ecs_strbuf_appendlit(&buf, "\n");
        ecs_strbuf_appendstr(&buf, indent);
        ecs_strbuf_appendlit(&buf, "}");
        offset = flecs_ito(int32_t, node->node.end - code);
        open_len = 3;
        close_len = ecs_os_strlen(indent) + 1;
    }

    ecs_os_free(stmt_str);
    ecs_os_free(indent);
    ecs_os_free(child_indent);

    flecs_script_edit_t *edit = flecs_script_edit_add(edits, entity, component,
        FlecsScriptEditValue, offset, 0, ecs_strbuf_get(&buf));
    edit->open_len = open_len;
    edit->close_len = close_len;

    return 0;
}

int flecs_script_edits_insert(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    const char *text)
{
    if (!text || !text[0]) {
        return -1;
    }
    if (entity) {
        ecs_script_entity_t *node = flecs_script_edit_entity(edits, entity);
        if (!node) {
            return -1;
        }
        return flecs_edit_insert_stmt(edits, node, entity, 0, ecs_os_strdup(text));
    }

    const char *code = edits->script->code;
    int32_t offset = ecs_os_strlen(code);
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    if (offset) {
        if (code[offset - 1] != '\n') {
            ecs_strbuf_appendch(&buf, '\n');
        }
        if (offset < 2 || code[offset - 1] != '\n' || code[offset - 2] != '\n') {
            ecs_strbuf_appendch(&buf, '\n');
        }
    }
    flecs_edit_insert_lines(&buf, text, edits->step, "");
    ecs_strbuf_appendch(&buf, '\n');
    flecs_script_edit_add(edits, 0, 0, FlecsScriptEditValue, offset, 0,
        ecs_strbuf_get(&buf));
    return 0;
}

int ecs_script_edits_set(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const void *value)
{
    ecs_check(value != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_edit_set_text(edits, entity, component, value, NULL);
error:
    return -1;
}

int ecs_script_edits_set_expr(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *expr)
{
    ecs_check(expr != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_edit_set_text(edits, entity, component, NULL, expr);
error:
    return -1;
}

int ecs_script_edits_remove(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(component != 0, ECS_INVALID_PARAMETER, NULL);

    ecs_script_entity_t *node = flecs_script_edit_block(
        edits->script, entity, component, NULL);
    if (!node) {
        return -1;
    }

    ecs_script_node_t *stmt = flecs_script_edit_find_stmt(node, component);
    if (!stmt) {
        return 0;
    }

    if (!stmt->pos || !stmt->end) {
        char *idstr = ecs_id_str(edits->script->world, component);
        ecs_err("cannot remove '%s': component is part of the entity statement",
            idstr ? idstr : "?");
        ecs_os_free(idstr);
        return -1;
    }

    int32_t offset, length;
    bool singleton = node->name && !ecs_os_strcmp(node->name, "$") &&
        ecs_vec_count(&node->scope->stmts) == 1;
    if (singleton) {
        stmt = &node->node;
    }
    flecs_script_edit_line_span(edits->script->code, stmt->pos, stmt->end,
        &offset, &length);
    if (singleton) {
        flecs_script_edit_collapse_blank(edits->script->code, &offset, &length);
    }

    flecs_script_edit_add(edits, entity, component, FlecsScriptEditRemove,
        offset, length, ecs_os_strdup(""));

    return 0;
error:
    return -1;
}

int ecs_script_edits_rename(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    const char *name)
{
    ecs_script_entity_t *node = flecs_script_edit_entity(edits, entity);
    if (!node || !node->name || node->name_expr || !name || !name[0]) {
        return -1;
    }

    const char *pos = node->node.pos;
    if (node->kind) {
        int32_t kind_len = ecs_os_strlen(node->kind);
        if (node->node.end - pos < kind_len) {
            return -1;
        }
        pos = flecs_script_edit_skip_ws(pos + kind_len, node->node.end);
    }
    int32_t len = ecs_os_strlen(node->name);
    if (node->node.end - pos < len || ecs_os_strncmp(pos, node->name, len)) {
        return -1;
    }

    flecs_script_edit_add(edits, entity, 0, FlecsScriptEditValue,
        flecs_ito(int32_t, pos - edits->script->code), len, ecs_os_strdup(name));
    return 0;
}

int ecs_script_edits_delete(
    ecs_script_edits_t *edits,
    ecs_entity_t entity)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_entity_t *node = flecs_script_edit_entity(edits, entity);
    if (!node) {
        return -1;
    }

    int32_t offset, length;
    const char *code = edits->script->code;
    const char *start = node->node.pos;
    while (start > code) {
        const char *line = flecs_script_edit_line_start(code, start);
        if (line == code) {
            break;
        }
        line = flecs_script_edit_line_start(code, line - 1);
        line += strspn(line, " \t");
        if (*line != '@') {
            break;
        }
        start = line;
    }
    flecs_script_edit_line_span(code, start,
        node->node.end, &offset, &length);
    flecs_script_edit_collapse_blank(edits->script->code, &offset, &length);

    flecs_script_edit_add(edits, entity, 0, FlecsScriptEditDelete,
        offset, length, ecs_os_strdup(""));

    return 0;
error:
    return -1;
}

int ecs_script_edits_clear(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);

    flecs_script_edit_key_t key = { entity, component };
    int32_t *index = flecs_hashmap_get(&edits->index, &key, int32_t);
    if (!index || !index[0]) {
        return -1;
    }

    int32_t i = index[0] - 1;
    flecs_script_edit_t *elems = ecs_vec_first(&edits->edits);
    ecs_os_free(elems[i].text);
    flecs_hashmap_remove_w_hash(&edits->index, &key, int32_t,
        flecs_script_edit_key_hash(&key));
    ecs_vec_remove_t(&edits->edits, flecs_script_edit_t, i);

    if (i < ecs_vec_count(&edits->edits)) {
        flecs_script_edit_key_t moved = { elems[i].entity, elems[i].component };
        int32_t *moved_index = flecs_hashmap_get(
            &edits->index, &moved, int32_t);
        ecs_assert(moved_index != NULL, ECS_INTERNAL_ERROR, NULL);
        moved_index[0] = i + 1;
    }

    return 0;
error:
    return -1;
}

int32_t ecs_script_edits_count(
    const ecs_script_edits_t *edits)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);

    return ecs_vec_count(&edits->edits);
error:
    return 0;
}

static int flecs_script_edit_compare(
    const void *a_ptr,
    const void *b_ptr)
{
    const flecs_script_edit_t *a = a_ptr;
    const flecs_script_edit_t *b = b_ptr;

    if (a->offset != b->offset) {
        return a->offset < b->offset ? -1 : 1;
    }

    if (a->kind != b->kind) {
        if (a->kind == FlecsScriptEditDelete) {
            return -1;
        }

        if (b->kind == FlecsScriptEditDelete) {
            return 1;
        }
    }

    if (a->length != b->length) {
        return a->length > b->length ? -1 : 1;
    }

    return a->seq < b->seq ? -1 : (a->seq > b->seq);
}

char* ecs_script_edits_apply(
    const ecs_script_edits_t *edits)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);

    const char *code = edits->script->code;
    if (!code) {
        code = "";
    }

    int32_t count = ecs_vec_count(&edits->edits);
    if (!count) {
        return ecs_os_strdup(code);
    }

    flecs_script_edit_t *sorted = ecs_os_malloc_n(flecs_script_edit_t, count);
    ecs_os_memcpy_n(sorted, ecs_vec_first(&edits->edits),
        flecs_script_edit_t, count);
    qsort(sorted, flecs_itosize(count),
        sizeof(flecs_script_edit_t), flecs_script_edit_compare);

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    int32_t i, cursor = 0, delete_start = 0, delete_end = 0;

    for (i = 0; i < count; i ++) {
        flecs_script_edit_t *edit = &sorted[i];

        if (edit->kind == FlecsScriptEditDelete && edit->offset >= cursor) {
            delete_start = edit->offset;
            delete_end = edit->offset + edit->length;
        }

        if (edit->offset < cursor) {
            if (edit->offset >= delete_start &&
                (edit->offset + edit->length) <= delete_end)
            {
                continue;
            }

            ecs_err("conflicting edits for script '%s'", edits->script->name);
            ecs_os_free(sorted);
            ecs_strbuf_reset(&buf);
            return NULL;
        }

        ecs_strbuf_appendstrn(&buf, &code[cursor], edit->offset - cursor);

        /* Inserts that open a scope for the same entity at the same offset
         * share the scope open and close text of the first insert. */
        int32_t last = i;
        if (!edit->length && (edit->open_len || edit->close_len)) {
            while ((last + 1) < count) {
                flecs_script_edit_t *next = &sorted[last + 1];
                if (next->offset != edit->offset || next->length ||
                    next->entity != edit->entity ||
                    (!next->open_len && !next->close_len))
                {
                    break;
                }

                last ++;
            }
        }

        if (last != i) {
            ecs_strbuf_appendstrn(&buf, edit->text, edit->open_len);
            int32_t j;
            for (j = i; j <= last; j ++) {
                flecs_script_edit_t *e = &sorted[j];
                ecs_strbuf_appendstrn(&buf, &e->text[e->open_len],
                    ecs_os_strlen(e->text) - e->open_len - e->close_len);
            }

            ecs_strbuf_appendstr(&buf,
                &edit->text[ecs_os_strlen(edit->text) - edit->close_len]);
            i = last;
        } else if (edit->text && edit->text[0]) {
            ecs_strbuf_appendstr(&buf, edit->text);
        }

        cursor = edit->offset + edit->length;
    }

    ecs_strbuf_appendstr(&buf, &code[cursor]);

    ecs_os_free(sorted);

    char *result = ecs_strbuf_get(&buf);
    if (!result) {
        result = ecs_os_strdup("");
    }

    return result;
error:
    return NULL;
}

static bool flecs_script_edit_expr_is_const(
    ecs_expr_node_t *node)
{
    if (!node) {
        return false;
    }

    switch(node->kind) {
    case EcsExprValue:
    case EcsExprEmptyInitializer:
        return true;
    case EcsExprInitializer: {
        ecs_expr_initializer_t *init = (ecs_expr_initializer_t*)node;
        ecs_expr_initializer_element_t *elems = ecs_vec_first(&init->elements);
        int32_t i, count = ecs_vec_count(&init->elements);
        for (i = 0; i < count; i ++) {
            if (elems[i].key && !flecs_script_edit_expr_is_const(elems[i].key)) {
                return false;
            }

            if (!flecs_script_edit_expr_is_const(elems[i].value)) {
                return false;
            }
        }

        return true;
    }
    case EcsExprIdentifier:
        return flecs_script_edit_expr_is_const(
            ((ecs_expr_identifier_t*)node)->expr);
    case EcsExprCast:
    case EcsExprCastNumber:
        return flecs_script_edit_expr_is_const(((ecs_expr_cast_t*)node)->expr);
    case EcsExprUnary:
        return flecs_script_edit_expr_is_const(((ecs_expr_unary_t*)node)->expr);
    case EcsExprBinary:
        return flecs_script_edit_expr_is_const(
            ((ecs_expr_binary_t*)node)->left) &&
            flecs_script_edit_expr_is_const(
                ((ecs_expr_binary_t*)node)->right);
    case EcsExprInterpolatedString:
    case EcsExprVariable:
    case EcsExprGlobalVariable:
    case EcsExprFunction:
    case EcsExprMethod:
    case EcsExprTemplate:
    case EcsExprMember:
    case EcsExprSwizzle:
    case EcsExprElement:
    case EcsExprComponent:
    case EcsExprHas:
    case EcsExprMatch:
    case EcsExprRange:
    case EcsExprNew:
    case EcsExprScript:
    case EcsExprLambda:
    case EcsExprIterate:
    default:
        return false;
    }
}

static bool flecs_script_edit_text_has_var(
    const char *pos,
    const char *end)
{
    while (pos < end) {
        char c = pos[0];
        if (c == '"' || c == '`' || c == '\'') {
            pos ++;
            while (pos < end && pos[0] != c) {
                if (pos[0] == '\\' && (pos + 1) < end) {
                    pos ++;
                }
                pos ++;
            }
        } else if (c == '$') {
            return true;
        }

        pos ++;
    }

    return false;
}

bool flecs_script_component_is_const(
    const ecs_script_component_t *stmt)
{
    return stmt->value_pos && stmt->value_end &&
        flecs_script_edit_expr_is_const(stmt->expr) &&
        !flecs_script_edit_text_has_var(stmt->value_pos, stmt->value_end);
}

static int flecs_script_edit_stmt_changed(
    ecs_world_t *world,
    ecs_script_t *script,
    ecs_entity_t entity,
    ecs_script_component_t *stmt,
    const void **current_out)
{
    ecs_id_t id = stmt->id.eval;
    *current_out = NULL;

    if (!id || !stmt->expr || stmt->id.interface) {
        return 0;
    }

    if (!ecs_owns_id(world, entity, id)) {
        return 0;
    }

    if (!ECS_IS_PAIR(id) && ecs_has(world, id, EcsScriptVisitor)) {
        return 0;
    }

    const ecs_type_info_t *ti = ecs_get_type_info(world, id);
    if (!ti || !stmt->expr->type_info) {
        return 0;
    }

    if (!flecs_script_component_is_const(stmt)) {
        return 0;
    }

    const void *current = ecs_get_id(world, entity, id);
    if (!current) {
        return 0;
    }

    int result = 0;
    char *current_str = NULL, *script_str = NULL;
    ecs_value_t value = {
        .ptr = ecs_os_malloc(ti->size),
        .type = ti->component
    };

    if (!ti->hooks.ctor) {
        ecs_os_memset(value.ptr, 0, ti->size);
    } else {
        flecs_type_info_ctor(value.ptr, 1, ti);
    }

    ecs_expr_eval_desc_t desc = {
        .name = script->name,
        .type = ti->component
    };

    if (flecs_expr_visit_eval(script, stmt->expr, &desc, &value)) {
        result = -1;
        goto done;
    }

    current_str = flecs_script_ptr_to_expr_precise(
        world, ti->component, current, true);
    script_str = flecs_script_ptr_to_expr_precise(
        world, ti->component, value.ptr, true);
    if (!current_str || !script_str) {
        result = -1;
        goto done;
    }

    if (ecs_os_strcmp(current_str, script_str)) {
        *current_out = current;
        result = 1;
    }

done:
    ecs_os_free(current_str);
    ecs_os_free(script_str);
    flecs_type_info_dtor(value.ptr, 1, ti);
    ecs_os_free(value.ptr);
    return result;
}

static int flecs_script_edit_entity_from_scene(
    ecs_world_t *world,
    ecs_script_edits_t *edits,
    ecs_entity_t entity)
{
    ecs_script_impl_t *impl = flecs_script_impl(edits->script);
    ecs_script_entity_t *node = flecs_script_edit_find(impl, entity);
    if (!node || !node->node.pos || !node->node.end || !node->scope) {
        return 0;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&node->scope->stmts);
    int32_t i, count = ecs_vec_count(&node->scope->stmts);
    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind != EcsAstComponent) {
            continue;
        }

        ecs_script_component_t *stmt = (ecs_script_component_t*)stmts[i];
        if (flecs_script_edit_find_stmt(node, stmt->id.eval) != stmts[i]) {
            continue;
        }

        const void *current = NULL;
        int changed = flecs_script_edit_stmt_changed(
            world, edits->script, entity, stmt, &current);
        if (changed == -1) {
            return -1;
        }

        if (!changed) {
            continue;
        }

        if (ecs_script_edits_set(edits, entity, stmt->id.eval, current)) {
            return -1;
        }
    }

    return 0;
}

int ecs_script_from_scene(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(script != 0, ECS_INVALID_PARAMETER, NULL);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    if (!s || !s->script || s->template_) {
        char *path = ecs_get_path(world, script);
        ecs_err("entity '%s' is not a managed script", path);
        ecs_os_free(path);
        return -1;
    }

    int result = 0;
    char *code = NULL;
    ecs_script_edits_t *edits = ecs_script_edits_new(s->script);
    if (!edits) {
        return -1;
    }

    ecs_iter_t it = ecs_each_pair_t(world, EcsScript, script);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (flecs_script_edit_entity_from_scene(
                world, edits, it.entities[i]))
            {
                ecs_iter_fini(&it);
                result = -1;
                goto done;
            }
        }
    }

    if (!ecs_script_edits_count(edits)) {
        goto done;
    }

    code = ecs_script_edits_apply(edits);
    if (!code) {
        result = -1;
        goto done;
    }

    if (s->code && !ecs_os_strcmp(code, s->code)) {
        goto done;
    }

    ecs_script_edits_free(edits);
    edits = NULL;

    if (ecs_script_reload(world, script, code)) {
        result = -1;
        goto done;
    }

    result = 1;

done:
    ecs_script_edits_free(edits);
    ecs_os_free(code);
    return result;
error:
    return -1;
}

int ecs_script_save(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(script != 0, ECS_INVALID_PARAMETER, NULL);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    if (!s) {
        char *path = ecs_get_path(world, script);
        ecs_err("entity '%s' is not a script", path);
        ecs_os_free(path);
        return -1;
    }

    if (!s->filename) {
        return 0;
    }

    const char *code = s->code ? s->code : "";
    if (flecs_save_to_file(s->filename, code, ecs_os_strlen(code))) {
        return -1;
    }

    EcsScript *ms = ecs_get_mut(world, script, EcsScript);
    ecs_os_strset(&ms->saved_code, code);
    ecs_modified(world, script, EcsScript);
    return 0;
error:
    return -1;
}

#endif
