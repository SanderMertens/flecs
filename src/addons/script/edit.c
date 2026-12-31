/**
 * @file addons/script/edit.c
 * @brief Source preserving script edits.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT

#include "script.h"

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
    ecs_vec_t scopes; /* vec<ecs_entity_t> with the scopes of the using
                       * statements, resolved once per edit session */
    ecs_map_t id_strs; /* map<ecs_id_t, char*> with the identifier written for
                        * a component, resolved once per edit session */
    bool scopes_init;
    int32_t seq;
    int32_t width; /* Column a value that does not fit before it is written
                    * with an element per line, 0 for one line */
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

typedef struct flecs_script_edit_index_t {
    ecs_script_impl_t *impl;
    int32_t rank;
} flecs_script_edit_index_t;

static int flecs_script_edit_index_node(
    ecs_script_entity_t *entity,
    void *ctx)
{
    flecs_script_edit_index_t *index = ctx;
    ecs_script_impl_t *impl = index->impl;
    int32_t rank = index->rank ++;
    if (entity->symbol >= 0 && entity->symbol < impl->entity_nodes_count) {
        ecs_script_entity_t **node = ecs_vec_get_t(
            &impl->entity_nodes, ecs_script_entity_t*, entity->symbol);
        if (!node[0]) {
            node[0] = entity;
            ecs_vec_get_t(&impl->entity_ranks, int32_t, entity->symbol)[0] =
                rank;
        }
    }

    return 0;
}

static void flecs_script_edit_index_add(
    ecs_script_impl_t *impl,
    int32_t symbol,
    ecs_entity_t entity)
{
    if (!entity || !ecs_vec_get_t(
        &impl->entity_nodes, ecs_script_entity_t*, symbol)[0])
    {
        return;
    }

    const int32_t *ranks = ecs_vec_first(&impl->entity_ranks);
    ecs_map_val_t *cur = ecs_map_ensure(&impl->entity_index, entity);
    if (!cur[0] || ranks[symbol] < ranks[(int32_t)cur[0] - 1]) {
        cur[0] = (ecs_map_val_t)symbol + 1;
    }
}

static void flecs_script_edit_index(
    ecs_script_impl_t *impl)
{
    int32_t i, count = ecs_vec_count(&impl->state.symbol_slots);
    if (!impl->entity_index_init) {
        ecs_map_init(&impl->entity_index, NULL);
        ecs_vec_init_t(NULL, &impl->entity_nodes, ecs_script_entity_t*, 0);
        ecs_vec_init_t(NULL, &impl->entity_ranks, int32_t, 0);
        impl->entity_nodes_count = -1;
        impl->entity_index_init = true;
    }

    if (impl->entity_nodes_count != count) {
        ecs_vec_set_count_t(NULL, &impl->entity_nodes,
            ecs_script_entity_t*, count);
        ecs_vec_set_count_t(NULL, &impl->entity_ranks, int32_t, count);
        if (count) {
            ecs_os_memset_n(ecs_vec_first(&impl->entity_nodes), 0,
                ecs_script_entity_t*, count);
        }

        impl->entity_nodes_count = count;
        flecs_script_edit_index_t index = { impl, 0 };
        flecs_script_edit_walk_t walk = {flecs_script_edit_index_node, &index};
        flecs_script_edit_walk(impl->root, &walk);
    }

    ecs_map_clear(&impl->entity_index);
    const ecs_script_symbol_slot_t *slots =
        ecs_vec_first(&impl->state.symbol_slots);
    for (i = 0; i < count; i ++) {
        flecs_script_edit_index_add(impl, i, slots[i].entity);
    }

    impl->entity_index_valid = true;
    impl->entity_index_visit = impl->state.visit;
}

void flecs_script_edit_symbol_changed(
    ecs_script_impl_t *impl,
    int32_t symbol,
    ecs_entity_t prev,
    ecs_entity_t entity)
{
    if (!impl->entity_index_valid) {
        return;
    }

    if (symbol >= impl->entity_nodes_count) {
        impl->entity_index_valid = false;
        return;
    }

    if (prev) {
        ecs_map_val_t *cur = ecs_map_get(&impl->entity_index, prev);
        if (cur && cur[0] == (ecs_map_val_t)symbol + 1) {
            impl->entity_index_valid = false;
            return;
        }
    }

    flecs_script_edit_index_add(impl, symbol, entity);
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

    if (!impl->entity_index_valid ||
        impl->entity_index_visit != impl->state.visit)
    {
        flecs_script_edit_index(impl);
    }

    ecs_map_val_t *symbol = ecs_map_get(&impl->entity_index, entity);
    if (!symbol) {
        return NULL;
    }

    return ecs_vec_get_t(&impl->entity_nodes, ecs_script_entity_t*,
        (int32_t)symbol[0] - 1)[0];
}

void flecs_script_edit_cache_fini(
    ecs_script_impl_t *impl)
{
    if (impl->entity_index_init) {
        ecs_map_fini(&impl->entity_index);
        ecs_vec_fini_t(NULL, &impl->entity_nodes, ecs_script_entity_t*);
        ecs_vec_fini_t(NULL, &impl->entity_ranks, int32_t);
        impl->entity_index_init = false;
        impl->entity_index_valid = false;
    }

    if (impl->line_index_code) {
        ecs_vec_fini_t(NULL, &impl->line_index, int32_t);
        impl->line_index_code = NULL;
    }
}

/* Index the start offset of every line of the script source, so the line and
 * column of a position can be found without scanning the source again. */
static void flecs_script_edit_line_index(
    ecs_script_impl_t *impl)
{
    const char *code = impl->pub.code;
    if (impl->line_index_code == code) {
        return;
    }

    if (impl->line_index_code) {
        ecs_vec_fini_t(NULL, &impl->line_index, int32_t);
    }

    ecs_vec_init_t(NULL, &impl->line_index, int32_t, 0);
    ecs_vec_append_t(NULL, &impl->line_index, int32_t)[0] = 0;

    const char *ptr;
    for (ptr = code; ptr[0]; ptr ++) {
        if (ptr[0] == '\n') {
            ecs_vec_append_t(NULL, &impl->line_index, int32_t)[0] =
                flecs_ito(int32_t, (ptr + 1) - code);
        }
    }

    impl->line_index_code = code;
    impl->line_index_len = flecs_ito(int32_t, ptr - code);
}

static void flecs_script_edit_line_col(
    ecs_script_impl_t *impl,
    const char *pos,
    int32_t *line,
    int32_t *column)
{
    const char *code = impl->pub.code;
    line[0] = 0;
    column[0] = 0;

    if (!code || !pos || pos < code) {
        return;
    }

    flecs_script_edit_line_index(impl);

    int32_t offset = flecs_ito(int32_t, pos - code);
    if (offset > impl->line_index_len) {
        return;
    }

    int32_t *starts = ecs_vec_first(&impl->line_index);
    int32_t low = 0, high = ecs_vec_count(&impl->line_index) - 1;

    while (low < high) {
        int32_t mid = low + ((high - low + 1) / 2);
        if (starts[mid] <= offset) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }

    line[0] = low + 1;
    column[0] = (offset - starts[low]) + 1;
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

/* Find the template statement of a script that declared a template entity. */
static ecs_script_template_node_t* flecs_script_edit_find_template(
    ecs_script_impl_t *impl,
    ecs_entity_t entity)
{
    ecs_world_t *world = impl->pub.world;
    if (!world || !entity || !ecs_is_alive(world, entity)) {
        return NULL;
    }

    const EcsScript *sc = ecs_get(world, entity, EcsScript);
    if (!sc || !sc->template_ || sc->script != &impl->pub) {
        return NULL;
    }

    ecs_script_template_node_t *node = sc->template_->node;
    if (!node || !node->node.pos || !node->node.end) {
        return NULL;
    }

    return node;
}

static ecs_script_node_t* flecs_script_edit_find_stmt(
    ecs_script_entity_t *entity,
    ecs_id_t component);

typedef struct flecs_script_edit_singleton_t {
    ecs_script_impl_t *impl;
    ecs_id_t component;
    ecs_script_entity_t *first;
    ecs_script_entity_t *found;
} flecs_script_edit_singleton_t;

static int flecs_script_edit_find_singleton_scope(
    ecs_script_entity_t *node,
    void *ctx)
{
    flecs_script_edit_singleton_t *find = ctx;
    ecs_script_impl_t *impl = find->impl;
    if (node->symbol < 0 ||
        node->symbol >= ecs_vec_count(&impl->state.symbol_slots))
    {
        return 0;
    }

    ecs_script_symbol_slot_t *slot = ecs_vec_get_t(
        &impl->state.symbol_slots, ecs_script_symbol_slot_t, node->symbol);
    if (slot->entity != EcsVariable || !node->node.pos || !node->node.end) {
        return 0;
    }

    if (!find->first) {
        find->first = node;
    }

    if (find->component && flecs_script_edit_find_stmt(node, find->component)) {
        find->found = node;
        return 1;
    }

    return 0;
}

/* Find the singleton scope ($) that declares a component, or the first
 * singleton scope of the script when none does. */
static ecs_script_entity_t* flecs_script_edit_find_singleton(
    ecs_script_impl_t *impl,
    ecs_id_t component)
{
    flecs_script_edit_singleton_t find = { impl, component, NULL, NULL };
    flecs_script_edit_walk_t walk = {
        flecs_script_edit_find_singleton_scope, &find };
    flecs_script_edit_walk(impl->root, &walk);
    return find.found ? find.found : find.first;
}

static ecs_script_entity_t* flecs_script_edit_find_for(
    ecs_script_impl_t *impl,
    ecs_entity_t entity,
    ecs_id_t component,
    ecs_entity_t *template_out)
{
    if (entity == EcsVariable) {
        if (template_out) {
            template_out[0] = 0;
        }

        return flecs_script_edit_find_singleton(impl, component);
    }

    return flecs_script_edit_find_w_template(impl, entity, template_out);
}

bool ecs_script_entity_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_script_source_t *source)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));

    ecs_script_template_node_t *template_node =
        flecs_script_edit_find_template(impl, entity);
    if (template_node) {
        if (source) {
            const char *pos = template_node->node.pos;
            source->offset = flecs_ito(int32_t, pos - script->code);
            source->length = flecs_ito(int32_t, template_node->node.end - pos);
            source->has_scope = template_node->scope != NULL &&
                template_node->scope->open != NULL;
            source->template_ = 0;
            flecs_script_edit_line_col(impl, pos, &source->line, &source->column);
        }

        return true;
    }

    ecs_entity_t template_entity = 0;
    ecs_script_entity_t *node = flecs_script_edit_find_w_template(
        impl, entity, &template_entity);
    if (!node) {
        return false;
    }

    if (source) {
        source->offset = flecs_ito(int32_t, node->node.pos - script->code);
        source->length = flecs_ito(int32_t, node->node.end - node->node.pos);
        source->has_scope = node->scope != NULL && node->scope->open != NULL;
        source->template_ = template_entity;
        flecs_script_edit_line_col(impl, node->node.pos,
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

static ecs_entity_t flecs_script_edit_lookup(
    ecs_world_t *world,
    const ecs_vec_t *scopes,
    const char *name)
{
    ecs_entity_t result = ecs_lookup_path_w_sep(
        world, 0, name, ".", NULL, false);
    if (result) {
        return result;
    }

    ecs_entity_t *elems = ecs_vec_first(scopes);
    int32_t i, count = ecs_vec_count(scopes);
    for (i = 0; i < count; i ++) {
        result = ecs_lookup_path_w_sep(
            world, elems[i], name, ".", NULL, false);
        if (result) {
            return result;
        }
    }

    return 0;
}

/* Test if a script declares a variable with a name: a const, prop or mut
 * statement or the variable of a for loop, in any scope. */
static bool flecs_script_edit_declares_var(
    const char *code,
    const char *name,
    int32_t len)
{
    static const char *keywords[] = { "const", "prop", "mut", "for" };
    const char *pos = code;
    while (pos[0]) {
        const char *start = pos;
        if (!isalpha((unsigned char)pos[0]) && pos[0] != '_') {
            pos ++;
            continue;
        }

        while (flecs_script_edit_is_ident(pos[0])) {
            pos ++;
        }

        int32_t k, word = flecs_ito(int32_t, pos - start);
        for (k = 0; k < 4; k ++) {
            if (word == ecs_os_strlen(keywords[k]) &&
                !ecs_os_strncmp(start, keywords[k], word))
            {
                const char *var = pos;
                while (var[0] == ' ' || var[0] == '(') {
                    var ++;
                }

                if (!ecs_os_strncmp(var, name, len) &&
                    !flecs_script_edit_is_ident(var[len]))
                {
                    return true;
                }
            }
        }
    }

    return false;
}

/* Test if the text of a value is written with literals only: numbers,
 * strings, booleans, enum and bitmask constants and entities, with no
 * operators, calls or variables. A variable that is known when the script is
 * parsed is folded into the expression, which leaves only the text to tell it
 * from a literal. */
static bool flecs_script_edit_text_is_literal(
    ecs_script_impl_t *impl,
    const char *pos,
    const char *end)
{
    ecs_world_t *world = impl->pub.world;
    bool result = true;
    ecs_vec_t scopes;
    ecs_vec_init_t(NULL, &scopes, ecs_entity_t, 0);
    flecs_script_edit_using_scopes(impl, &scopes);

    /* The arguments of a template instance are written in parentheses */
    pos = flecs_script_edit_skip_ws(pos, end);
    if (pos < end && pos[0] == '(' && end[-1] == ')') {
        pos ++;
        end --;
    }

    while (pos < end && result) {
        char c = pos[0];
        if (c == '"' || c == '`') {
            pos ++;
            while (pos < end && pos[0] != c) {
                if (pos[0] == '\\' && (pos + 1) < end) {
                    pos ++;
                }
                pos ++;
            }
            pos ++;
        } else if (isalpha((unsigned char)c) || c == '_') {
            const char *start = pos;
            while (pos < end && flecs_script_edit_is_ident(pos[0])) {
                pos ++;
            }

            int32_t len = flecs_ito(int32_t, pos - start);
            const char *next = flecs_script_edit_skip_ws(pos, end);
            if (next < end && next[0] == ':') {
                continue;
            }

            char *name = flecs_asprintf("%.*s", len, start);
            ecs_entity_t e = flecs_script_edit_lookup(world, &scopes, name);
            if (e) {
                result = !ecs_has(world, e, EcsScriptConstVar) &&
                    !ecs_has(world, e, EcsScriptMutVar);
            } else {
                result = !flecs_script_edit_declares_var(
                    impl->pub.code, name, len);
            }
            ecs_os_free(name);
        } else if (isdigit((unsigned char)c)) {
            while (pos < end && (isalnum((unsigned char)pos[0]) ||
                pos[0] == '.' || ((pos[0] == '-' || pos[0] == '+') &&
                    (pos[-1] == 'e' || pos[-1] == 'E'))))
            {
                pos ++;
            }
        } else if (c == '#' && (pos + 1) < end &&
            isdigit((unsigned char)pos[1]))
        {
            pos ++;
            while (pos < end && isdigit((unsigned char)pos[0])) {
                pos ++;
            }
        } else if (c == '-') {
            const char *next = flecs_script_edit_skip_ws(pos + 1, end);
            result = next < end &&
                (isdigit((unsigned char)next[0]) || next[0] == '.');
            pos ++;
        } else {
            result = isspace((unsigned char)c) || c == '{' || c == '}' ||
                c == '[' || c == ']' || c == ',' || c == ':' || c == '|' ||
                c == '.';
            pos ++;
        }
    }

    ecs_vec_fini_t(NULL, &scopes, ecs_entity_t);

    return result;
}

bool ecs_script_component_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    ecs_script_component_source_t *source)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));

    ecs_entity_t template_entity = 0;
    ecs_script_entity_t *node = flecs_script_edit_find_for(
        impl, entity, component, &template_entity);
    if (!node) {
        return false;
    }

    ecs_script_node_t *stmt = flecs_script_edit_find_stmt(node, component);
    if (!stmt) {
        return false;
    }

    if (source) {
        int32_t column;
        ecs_os_zeromem(source);
        source->template_ = template_entity;
        source->constant = true;
        flecs_script_edit_line_col(impl, stmt->pos, &source->line, &column);

        if (stmt->kind == EcsAstComponent) {
            ecs_script_component_t *c = (ecs_script_component_t*)stmt;
            if (c->value_pos && c->value_end) {
                source->offset = flecs_ito(int32_t,
                    c->value_pos - script->code);
                source->length = flecs_ito(int32_t,
                    c->value_end - c->value_pos);
                source->constant = flecs_script_edit_text_is_literal(
                    impl, c->value_pos, c->value_end);
            }
        }
    }

    return true;
error:
    return false;
}

/* Test if a character is part of the name of a member. */
static bool flecs_script_edit_is_member_char(
    char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

/* An element of an initializer: its name when it is written as name: value,
 * and the text of its value. */
typedef struct flecs_script_edit_elem_t {
    const char *name;
    int32_t name_len;
    const char *expr;
    const char *expr_end;
} flecs_script_edit_elem_t;

/* Where a member is, or would be, in the text of a value. */
typedef struct flecs_script_edit_member_t {
    const char *start;     /* Text of the member, when it is written */
    const char *end;
    const char *open;      /* Initializer the member is missing from */
    const char *close;
    const char *last_end;  /* End of its last element, NULL when it has none */
    const char *rest;      /* The part of the path that is not written */
    bool replace;          /* The value at start holds another type, so the
                            * rest replaces it */
} flecs_script_edit_member_t;

static const char* flecs_script_edit_trim_end(
    const char *pos,
    const char *end)
{
    while (end > pos && isspace((unsigned char)end[-1])) {
        end --;
    }
    return end;
}

/* Get the next element of an initializer. pos is after the opening bracket or
 * after the previous element, end is the closing bracket. */
static const char* flecs_script_edit_next_elem(
    const char *pos,
    const char *end,
    flecs_script_edit_elem_t *elem)
{
    pos = flecs_script_edit_skip_ws(pos, end);
    if (pos < end && pos[0] == ',') {
        pos = flecs_script_edit_skip_ws(pos + 1, end);
    }

    if (pos >= end) {
        return NULL;
    }

    elem->name = NULL;
    elem->name_len = 0;
    if (isalpha((unsigned char)pos[0]) || pos[0] == '_') {
        const char *cur = pos;
        while (cur < end && flecs_script_edit_is_member_char(cur[0])) {
            cur ++;
        }

        const char *next = flecs_script_edit_skip_ws(cur, end);
        if (next < end && next[0] == ':' &&
            ((next + 1) >= end || next[1] != ':'))
        {
            elem->name = pos;
            elem->name_len = flecs_ito(int32_t, cur - pos);
            pos = flecs_script_edit_skip_ws(next + 1, end);
        }
    }

    elem->expr = pos;
    int32_t depth = 0;
    while (pos < end && (depth || pos[0] != ',')) {
        char c = pos[0];
        if (c == '"' || c == '`') {
            pos ++;
            while (pos < end && pos[0] != c) {
                if (pos[0] == '\\' && (pos + 1) < end) {
                    pos ++;
                }
                pos ++;
            }
        } else if (c == '{' || c == '[' || c == '(') {
            depth ++;
        } else if (c == '}' || c == ']' || c == ')') {
            depth --;
        }
        pos ++;
    }

    if (pos > end) {
        pos = end;
    }

    elem->expr_end = flecs_script_edit_trim_end(elem->expr, pos);

    return pos;
}

/* Get the index of a member of a struct by name, -1 if it has none. */
static int32_t flecs_script_edit_member_index(
    const ecs_world_t *world,
    ecs_entity_t type,
    const char *name,
    int32_t len,
    ecs_entity_t *member_type)
{
    const EcsStruct *st = type ? ecs_get(world, type, EcsStruct) : NULL;
    if (!st) {
        return -1;
    }

    ecs_member_t *members = ecs_vec_first(&st->members);
    int32_t i, count = ecs_vec_count(&st->members);
    for (i = 0; i < count; i ++) {
        if (ecs_os_strlen(members[i].name) == len &&
            !ecs_os_strncmp(members[i].name, name, len))
        {
            if (member_type) {
                member_type[0] = members[i].type;
            }
            return i;
        }
    }

    return -1;
}

/* Find the type a member path names inside a value, such as f32 in
 * value.f32: a type by its symbol, or a primitive by its name. */
static ecs_entity_t flecs_script_edit_value_type(
    const ecs_world_t *world,
    const char *name,
    int32_t len)
{
    char *str = flecs_asprintf("%.*s", len, name);
    ecs_entity_t result = ecs_lookup_symbol(world, str, true, true);
    if (!result) {
        result = ecs_lookup_child(world, ecs_lookup(world, "flecs.meta"), str);
    }

    ecs_os_free(str);
    return result;
}

/* Find a member in the text of a value by its path, such as color.r or
 * interval[2]. A value member is followed by the type of what it holds, as in
 * value.f32. Returns 0 when the member is written, 1 when it is not, in
 * which case the initializer it is missing from is returned, or the value
 * that holds another type, and -1 when the path is not a member of the type
 * or the value, or a value on the path, is not written as an initializer. */
static int flecs_script_edit_member_find(
    const ecs_world_t *world,
    ecs_entity_t type,
    const char *pos,
    const char *end,
    const char *path,
    flecs_script_edit_member_t *out)
{
    ecs_os_zeromem(out);

    while (true) {
        pos = flecs_script_edit_skip_ws(pos, end);
        end = flecs_script_edit_trim_end(pos, end);
        if (!path[0]) {
            out->start = pos;
            out->end = end;
            return 0;
        }

        const EcsType *mt = type ? ecs_get(world, type, EcsType) : NULL;
        if (mt && mt->kind == EcsValueType && path[0] != '[') {
            const char *name_end = path;
            while (flecs_script_edit_is_member_char(name_end[0])) {
                name_end ++;
            }

            int32_t len = flecs_ito(int32_t, name_end - path);
            ecs_entity_t held = flecs_script_edit_value_type(world, path, len);
            if (!held || (name_end[0] && name_end[0] != '.')) {
                return -1;
            }

            flecs_script_edit_elem_t elem;
            const char *next = pos < end && pos[0] == '{' && end[-1] == '}' ?
                flecs_script_edit_next_elem(pos + 1, end - 1, &elem) : NULL;
            bool written = next && elem.name && elem.name_len == len &&
                !ecs_os_strncmp(elem.name, path, len) &&
                !flecs_script_edit_next_elem(next, end - 1, &elem);
            if (!written) {
                out->start = pos;
                out->end = end;
                out->rest = path;
                out->replace = true;
                return 1;
            }

            flecs_script_edit_next_elem(pos + 1, end - 1, &elem);
            pos = elem.expr;
            end = elem.expr_end;
            path = name_end[0] == '.' ? name_end + 1 : name_end;
            type = held;
            continue;
        }

        if (pos >= end || (pos[0] != '{' && pos[0] != '[' && pos[0] != '(')) {
            return -1;
        }

        char close = pos[0] == '{' ? '}' : pos[0] == '[' ? ']' : ')';
        if (end[-1] != close) {
            return -1;
        }

        int32_t target = -1;
        ecs_entity_t next_type = type;
        const char *next_path;
        if (path[0] == '[') {
            char *num_end = NULL;
            long index = strtol(path + 1, &num_end, 10);
            if (num_end == path + 1 || num_end[0] != ']' || index < 0) {
                return -1;
            }

            const EcsArray *array = type ? ecs_get(world, type, EcsArray) : NULL;
            const EcsVector *vector = type ? ecs_get(world, type, EcsVector) : NULL;
            if (array) {
                next_type = array->type;
            } else if (vector) {
                next_type = vector->type;
            }
            target = flecs_ito(int32_t, index);
            next_path = num_end + 1;
        } else {
            const char *name_end = path;
            while (flecs_script_edit_is_member_char(name_end[0])) {
                name_end ++;
            }

            target = flecs_script_edit_member_index(world, type, path,
                flecs_ito(int32_t, name_end - path), &next_type);
            if (target == -1) {
                return -1;
            }
            next_path = name_end;
        }

        if (next_path[0] == '.') {
            next_path ++;
        }

        flecs_script_edit_elem_t elem, found = {0};
        const char *cur = pos + 1, *body_end = end - 1, *last_end = NULL;
        int32_t index = 0;
        bool match = false;
        while (!match &&
            (cur = flecs_script_edit_next_elem(cur, body_end, &elem)))
        {
            if (elem.name) {
                index = flecs_script_edit_member_index(
                    world, type, elem.name, elem.name_len, NULL);
            }

            match = index == target;
            found = elem;
            last_end = elem.expr_end;
            index ++;
        }

        if (!match) {
            while (cur &&
                (cur = flecs_script_edit_next_elem(cur, body_end, &elem)))
            {
                last_end = elem.expr_end;
            }

            out->open = pos;
            out->close = body_end;
            out->last_end = last_end;
            out->rest = path;
            return 1;
        }

        pos = found.expr;
        end = found.expr_end;
        path = next_path;
        type = next_type;
    }
}

/* Find the text of the value a script assigns to a component. */
static bool flecs_script_edit_component_value(
    ecs_script_impl_t *impl,
    ecs_script_entity_t *node,
    ecs_id_t component,
    const char **pos_out,
    const char **end_out)
{
    ecs_script_node_t *stmt = flecs_script_edit_find_stmt(node, component);
    if (!stmt || stmt->kind != EcsAstComponent) {
        return false;
    }

    ecs_script_component_t *c = (ecs_script_component_t*)stmt;
    if (!c->value_pos || !c->value_end || c->value_pos < impl->pub.code ||
        c->value_end <= c->value_pos)
    {
        return false;
    }

    pos_out[0] = c->value_pos;
    end_out[0] = c->value_end;

    return true;
}

bool ecs_script_member_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *member,
    ecs_script_component_source_t *source)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(member != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));

    ecs_script_component_source_t component_source;
    if (!ecs_script_component_source(
        script, entity, component, &component_source))
    {
        return false;
    }

    ecs_entity_t template_entity = 0;
    ecs_script_entity_t *node = flecs_script_edit_find_for(
        impl, entity, component, &template_entity);
    const char *pos, *end;
    if (!node || !flecs_script_edit_component_value(
        impl, node, component, &pos, &end))
    {
        return false;
    }

    flecs_script_edit_member_t m;
    int r = flecs_script_edit_member_find(script->world,
        ecs_get_typeid(script->world, component), pos, end, member, &m);
    if (r == 1) {
        return false;
    }

    if (source) {
        source[0] = component_source;
        if (!r) {
            source->offset = flecs_ito(int32_t, m.start - script->code);
            source->length = flecs_ito(int32_t, m.end - m.start);
            source->constant = flecs_script_edit_text_is_literal(
                impl, m.start, m.end);
        }
    }

    return true;
error:
    return false;
}

static char* flecs_script_edit_entity_name(
    ecs_script_impl_t *impl,
    const ecs_vec_t *scopes,
    ecs_entity_t entity)
{
    ecs_world_t *world = impl->pub.world;

    char *best = ecs_get_path_w_sep(world, 0, entity, ".", NULL);
    if (!best) {
        return NULL;
    }

    ecs_size_t best_len = ecs_os_strlen(best);

    ecs_entity_t *elems = ecs_vec_first(scopes);
    int32_t i, count = ecs_vec_count(scopes);
    for (i = 0; i < count; i ++) {
        if (!elems[i] || elems[i] == entity) {
            continue;
        }

        char *rel = ecs_get_path_w_sep(world, elems[i], entity, ".", NULL);
        if (!rel) {
            continue;
        }

        ecs_size_t rel_len = ecs_os_strlen(rel);
        if (!rel_len || rel_len >= best_len ||
            flecs_script_edit_lookup(world, scopes, rel) != entity)
        {
            ecs_os_free(rel);
            continue;
        }

        ecs_os_free(best);
        best = rel;
        best_len = rel_len;
    }

    return best;
}

static char* flecs_script_edit_id_str(
    ecs_script_impl_t *impl,
    const ecs_vec_t *scopes,
    ecs_id_t id)
{
    ecs_world_t *world = impl->pub.world;

    if (ECS_IS_PAIR(id)) {
        char *first = flecs_script_edit_entity_name(
            impl, scopes, ecs_pair_first(world, id));
        char *second = flecs_script_edit_entity_name(
            impl, scopes, ecs_pair_second(world, id));
        if (!first || !second) {
            ecs_os_free(first);
            ecs_os_free(second);
            return NULL;
        }

        ecs_strbuf_t buf = ECS_STRBUF_INIT;
        ecs_strbuf_appendlit(&buf, "(");
        ecs_strbuf_appendstr(&buf, first);
        ecs_strbuf_appendlit(&buf, ", ");
        ecs_strbuf_appendstr(&buf, second);
        ecs_strbuf_appendlit(&buf, ")");
        ecs_os_free(first);
        ecs_os_free(second);
        return ecs_strbuf_get(&buf);
    }

    if (id & ECS_ID_FLAGS_MASK) {
        return NULL;
    }

    return flecs_script_edit_entity_name(impl, scopes, id);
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

static int32_t flecs_script_edit_indent_step(
    const char *code)
{
    int32_t step = 0;
    bool comment = false;
    const char *line = code;

    while (line && line[0]) {
        const char *cur = line;
        while (cur[0] == ' ' || cur[0] == '\t') {
            cur ++;
        }

        int32_t len = flecs_ito(int32_t, cur - line);
        bool content = cur[0] && cur[0] != '\n' && cur[0] != '\r';
        if (!comment && content && len) {
            if (line[0] == '\t') {
                if (!step) {
                    return -1;
                }
            } else if (!step || len < step) {
                step = len;
            }
        }

        const char *end = strchr(cur, '\n');
        const char *stop = end ? end : cur + ecs_os_strlen(cur);
        for (; cur < stop; cur ++) {
            if (!comment && cur[0] == '/' && cur[1] == '/') {
                break;
            }
            if (!comment && cur[0] == '/' && cur[1] == '*') {
                comment = true;
                cur ++;
            } else if (comment && cur[0] == '*' && cur[1] == '/') {
                comment = false;
                cur ++;
            }
        }

        line = end ? end + 1 : NULL;
    }

    return step;
}

static char* flecs_script_edit_child_indent(
    const char *code,
    const char *indent)
{
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&buf, indent);

    int32_t step = flecs_script_edit_indent_step(code);
    if (step < 0 || (!step && strchr(indent, 0x09))) {
        ecs_strbuf_appendlit(&buf, "\t");
    } else if (!step) {
        ecs_strbuf_appendlit(&buf, "  ");
    } else {
        int32_t i;
        for (i = 0; i < step; i ++) {
            ecs_strbuf_appendlit(&buf, " ");
        }
    }

    return ecs_strbuf_get(&buf);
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
    ecs_vec_init_t(NULL, &result->scopes, ecs_entity_t, 0);
    ecs_map_init(&result->id_strs, NULL);
    flecs_hashmap_init(&result->index, flecs_script_edit_key_t, int32_t,
        flecs_script_edit_key_hash, flecs_script_edit_key_compare, NULL);
    return result;
error:
    return NULL;
}

void ecs_script_edits_set_width(
    ecs_script_edits_t *edits,
    int32_t width)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(width >= 0, ECS_INVALID_PARAMETER, NULL);
    edits->width = width;
error:
    return;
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

    ecs_map_iter_t mit = ecs_map_iter(&edits->id_strs);
    while (ecs_map_next(&mit)) {
        ecs_os_free(ecs_map_ptr(&mit));
    }

    ecs_map_fini(&edits->id_strs);
    flecs_hashmap_fini(&edits->index);
    ecs_vec_fini_t(NULL, &edits->scopes, ecs_entity_t);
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
    ecs_entity_t entity,
    ecs_id_t component)
{
    ecs_script_impl_t *impl = flecs_script_impl(edits->script);
    ecs_script_entity_t *node = flecs_script_edit_find_for(
        impl, entity, component, NULL);
    if (!node) {
        char *path = ecs_get_path(edits->script->world, entity);
        ecs_err("entity '%s' is not declared by an editable statement in "
            "script '%s'", path ? path : "?", edits->script->name);
        ecs_os_free(path);
        return NULL;
    }

    return node;
}

/* Resolve the identifier that is written for a component. The identifier and
 * the scopes it is resolved against are cached for the edit session. */
static const char* flecs_script_edit_component_str(
    ecs_script_edits_t *edits,
    ecs_id_t component)
{
    ecs_map_val_t *cached = ecs_map_get(&edits->id_strs, component);
    if (cached) {
        return (const char*)(uintptr_t)cached[0];
    }

    ecs_script_impl_t *impl = flecs_script_impl(edits->script);
    if (!edits->scopes_init) {
        flecs_script_edit_using_scopes(impl, &edits->scopes);
        edits->scopes_init = true;
    }

    char *result = flecs_script_edit_id_str(impl, &edits->scopes, component);
    ecs_map_insert_ptr(&edits->id_strs, component, result);

    return result;
}

/* Append the text of a value so that its lines fit in width columns: an
 * initializer that does not fit on the rest of its line gets an
 * element per line, one indent step deeper than indent, and so on for the
 * initializers in it. Text that already spans lines is kept as it is. */
static void flecs_script_edit_wrap(
    ecs_strbuf_t *buf,
    const char *code,
    const char *expr,
    const char *end,
    const char *indent,
    int32_t column,
    int32_t width)
{
    int32_t len = flecs_ito(int32_t, end - expr);
    char open = len >= 2 ? expr[0] : 0;
    char close = open == '{' ? '}' : open == '[' ? ']' : open == '(' ? ')' : 0;
    flecs_script_edit_elem_t elem;
    if ((column + len) <= width || !close ||
        end[-1] != close || memchr(expr, '\n', flecs_itosize(len)) ||
        !flecs_script_edit_next_elem(expr + 1, end - 1, &elem))
    {
        ecs_strbuf_appendstrn(buf, expr, len);
        return;
    }

    char *child = flecs_script_edit_child_indent(code, indent);
    int32_t child_len = ecs_os_strlen(child);
    const char *cur = expr + 1;
    bool first = true;
    ecs_strbuf_appendch(buf, open);
    while ((cur = flecs_script_edit_next_elem(cur, end - 1, &elem))) {
        int32_t col = child_len;
        if (!first) {
            ecs_strbuf_appendch(buf, ',');
        }

        ecs_strbuf_appendch(buf, '\n');
        ecs_strbuf_appendstr(buf, child);
        if (elem.name) {
            ecs_strbuf_appendstrn(buf, elem.name, elem.name_len);
            ecs_strbuf_appendlit(buf, ": ");
            col += elem.name_len + 2;
        }

        flecs_script_edit_wrap(buf, code, elem.expr, elem.expr_end, child,
            col + 1, width);
        first = false;
    }

    ecs_strbuf_appendch(buf, '\n');
    ecs_strbuf_appendstr(buf, indent);
    ecs_strbuf_appendch(buf, close);
    ecs_os_free(child);
}

/* The text of a value wrapped by flecs_script_edit_wrap, or the text as it is
 * when the edit set has no width. */
static char* flecs_script_edit_wrapped(
    const ecs_script_edits_t *edits,
    char *text,
    const char *indent,
    int32_t column)
{
    if (!edits->width) {
        return text;
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    flecs_script_edit_wrap(&buf, edits->script->code, text,
        text + ecs_os_strlen(text), indent, column, edits->width);
    ecs_os_free(text);
    return ecs_strbuf_get(&buf);
}

/* The text of an expression written at a position in the code, wrapped when
 * the value it goes into already spans lines: a value on one line is wrapped
 * as a whole by flecs_script_edit_set_text. */
static char* flecs_script_edit_wrapped_at(
    const ecs_script_edits_t *edits,
    const char *expr,
    bool spans,
    const char *at,
    int32_t offset)
{
    char *text = ecs_os_strdup(expr);
    if (!spans || !at) {
        return text;
    }

    const char *code = edits->script->code;
    char *indent = flecs_script_edit_indent_str(code, at);
    text = flecs_script_edit_wrapped(edits, text, indent, offset +
        flecs_ito(int32_t, at - flecs_script_edit_line_start(code, at)));
    ecs_os_free(indent);
    return text;
}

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

    ecs_script_entity_t *node = flecs_script_edit_entity(
        edits, entity, component);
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

            char *line_indent = flecs_script_edit_indent_str(code, value_pos);
            text = flecs_script_edit_wrapped(edits, text, line_indent,
                flecs_ito(int32_t, value_pos -
                    flecs_script_edit_line_start(code, value_pos)));
            ecs_os_free(line_indent);

            flecs_script_edit_add(edits, entity, component,
                FlecsScriptEditValue,
                flecs_ito(int32_t, value_pos - code),
                flecs_ito(int32_t, value_end - value_pos),
                text);

            return 0;
        }
    }

    const char *id_str = flecs_script_edit_component_str(edits, component);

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
        return -1;
    }

    char *indent = flecs_script_edit_indent_str(code, node->node.pos);
    char *child_indent = flecs_script_edit_child_indent(code, indent);
    char *stmt_indent = NULL;
    ecs_script_scope_t *scope = node->scope;
    if (stmt && stmt->kind == EcsAstTag && stmt->pos && stmt->end) {
        stmt_indent = flecs_script_edit_indent_str(code, stmt->pos);
    } else if (scope && scope->open && scope->node.end) {
        ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
        int32_t i, count = ecs_vec_count(&scope->stmts);
        const char *anchor = scope->open + 1;
        for (i = 0; i < count; i ++) {
            if (stmts[i]->end && stmts[i]->end > anchor &&
                stmts[i]->end <= scope->node.end - 1)
            {
                anchor = stmts[i]->end;
                ecs_os_free(stmt_indent);
                stmt_indent = flecs_script_edit_indent_str(
                    code, stmts[i]->pos);
            }
        }
    }

    const char *value_indent = stmt_indent ? stmt_indent : child_indent;
    value_str = flecs_script_edit_wrapped(edits, value_str, value_indent,
        ecs_os_strlen(value_indent) + ecs_os_strlen(id_str) + 2);
    ecs_os_free(stmt_indent);

    ecs_strbuf_t stmt_buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&stmt_buf, id_str);
    ecs_strbuf_appendlit(&stmt_buf, ": ");
    ecs_strbuf_appendstr(&stmt_buf, value_str);
    ecs_os_free(value_str);
    char *stmt_str = ecs_strbuf_get(&stmt_buf);

    if (stmt && stmt->kind == EcsAstTag && stmt->pos && stmt->end) {
        flecs_script_edit_add(edits, entity, component, FlecsScriptEditValue,
            flecs_ito(int32_t, stmt->pos - code),
            flecs_ito(int32_t, stmt->end - stmt->pos),
            stmt_str);
        ecs_os_free(indent);
        ecs_os_free(child_indent);
        return 0;
    }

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
        ecs_strbuf_appendstr(&buf, stmt_str);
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
        ecs_strbuf_appendstr(&buf, stmt_str);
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
error:
    return -1;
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

int ecs_script_edits_set_member(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *member,
    const char *expr)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(member != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(expr != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_t *script = edits->script;
    ecs_script_impl_t *impl = flecs_script_impl(script);
    ecs_world_t *world = script->world;
    ecs_script_entity_t *node = flecs_script_edit_entity(
        edits, entity, component);
    if (!node) {
        return -1;
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    const char *pos = NULL, *end = NULL;
    flecs_script_edit_member_t m = {0};
    int r = 1;
    if (flecs_script_edit_component_value(impl, node, component, &pos, &end)) {
        pos = flecs_script_edit_skip_ws(pos, end);
        r = flecs_script_edit_member_find(world,
            ecs_get_typeid(world, component), pos, end, member, &m);
    } else {
        m.rest = member;
    }

    if (r == -1 || (r == 1 && strchr(m.rest, '['))) {
        char *idstr = ecs_id_str(world, component);
        ecs_err("cannot set member '%s' of '%s' in script '%s'",
            member, idstr ? idstr : "?", script->name);
        ecs_os_free(idstr);
        return -1;
    }

    bool spans = pos && end && memchr(pos, '\n', flecs_itosize(end - pos));
    if (!r) {
        char *text = flecs_script_edit_wrapped_at(
            edits, expr, spans, m.start, 0);
        ecs_strbuf_appendstrn(&buf, pos, flecs_ito(int32_t, m.start - pos));
        ecs_strbuf_appendstr(&buf, text);
        ecs_strbuf_appendstrn(&buf, m.end, flecs_ito(int32_t, end - m.end));
        ecs_os_free(text);
    } else {
        /* Write the part of the path that is missing as nested initializers */
        ecs_strbuf_t elem = ECS_STRBUF_INIT;
        const char *rest = m.rest;
        const char *at = NULL;
        int32_t depth = 0, offset = 0;
        if (m.replace) {
            at = m.start;
            offset = 1;
        } else if (m.open && !m.last_end) {
            at = m.open + 1;
        } else if (m.open) {
            const char *first = m.open + 1;
            bool own_line = false;
            while (first < m.last_end && isspace((unsigned char)first[0])) {
                own_line = own_line || first[0] == '\n';
                first ++;
            }

            at = own_line ? first : m.last_end;
            offset = own_line ? 0 : 2;
        }

        int32_t prefix = 0;
        while (rest[0]) {
            const char *name_end = rest;
            while (name_end[0] && name_end[0] != '.') {
                name_end ++;
            }

            ecs_strbuf_appendstrn(&elem, rest,
                flecs_ito(int32_t, name_end - rest));
            ecs_strbuf_appendlit(&elem, ": ");
            prefix += flecs_ito(int32_t, name_end - rest) + 2;
            rest = name_end;
            if (rest[0] == '.') {
                ecs_strbuf_appendlit(&elem, "{");
                prefix ++;
                depth ++;
                rest ++;
            }
        }

        char *text = flecs_script_edit_wrapped_at(
            edits, expr, spans, at, offset + prefix);
        ecs_strbuf_appendstr(&elem, text);
        ecs_os_free(text);
        while (depth --) {
            ecs_strbuf_appendlit(&elem, "}");
        }

        char *elem_str = ecs_strbuf_get(&elem);
        if (m.replace) {
            ecs_strbuf_appendstrn(&buf, pos, flecs_ito(int32_t, m.start - pos));
            ecs_strbuf_appendlit(&buf, "{");
            ecs_strbuf_appendstr(&buf, elem_str);
            ecs_strbuf_appendlit(&buf, "}");
            ecs_strbuf_appendstrn(&buf, m.end, flecs_ito(int32_t, end - m.end));
        } else if (!m.open) {
            ecs_strbuf_appendlit(&buf, "{");
            ecs_strbuf_appendstr(&buf, elem_str);
            ecs_strbuf_appendlit(&buf, "}");
        } else if (!m.last_end) {
            ecs_strbuf_appendstrn(&buf, pos,
                flecs_ito(int32_t, m.open + 1 - pos));
            ecs_strbuf_appendstr(&buf, elem_str);
            ecs_strbuf_appendstrn(&buf, m.close,
                flecs_ito(int32_t, end - m.close));
        } else {
            /* Follow the layout of the initializer: an element on a line of
             * its own gets a line of its own */
            const char *line = m.last_end, *first = m.open + 1;
            bool multiline = false;
            while (first < m.last_end && isspace((unsigned char)first[0])) {
                multiline = multiline || first[0] == '\n';
                first ++;
            }

            ecs_strbuf_appendstrn(&buf, pos,
                flecs_ito(int32_t, m.last_end - pos));
            ecs_strbuf_appendlit(&buf, ",");
            if (multiline) {
                while (line > script->code && line[-1] != '\n') {
                    line --;
                }

                const char *indent_end = line;
                while (indent_end[0] == ' ' || indent_end[0] == '\t') {
                    indent_end ++;
                }

                ecs_strbuf_appendlit(&buf, "\n");
                ecs_strbuf_appendstrn(&buf, line,
                    flecs_ito(int32_t, indent_end - line));
            } else {
                ecs_strbuf_appendlit(&buf, " ");
            }

            ecs_strbuf_appendstr(&buf, elem_str);
            ecs_strbuf_appendstrn(&buf, m.last_end,
                flecs_ito(int32_t, end - m.last_end));
        }

        ecs_os_free(elem_str);
    }

    char *value = ecs_strbuf_get(&buf);
    int result = flecs_script_edit_set_text(
        edits, entity, component, NULL, value);
    ecs_os_free(value);

    return result;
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

    ecs_script_entity_t *node = flecs_script_edit_entity(
        edits, entity, component);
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
    if (entity == EcsVariable && node->scope &&
        ecs_vec_count(&node->scope->stmts) == 1)
    {
        flecs_script_edit_line_span(edits->script->code, node->node.pos,
            node->node.end, &offset, &length);
        flecs_script_edit_collapse_blank(edits->script->code, &offset, &length);
    } else {
        flecs_script_edit_line_span(edits->script->code, stmt->pos, stmt->end,
            &offset, &length);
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
    ecs_script_entity_t *node = flecs_script_edit_entity(
        edits, entity, 0);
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

/* Replace the spaces and tabs in front of a line with one step per scope. */
static void flecs_script_edit_reindent_line(
    ecs_strbuf_t *buf,
    int32_t depth,
    int32_t step)
{
    int32_t i, count = step < 0 ? depth : depth * step;
    for (i = 0; i < count; i ++) {
        ecs_strbuf_appendch(buf, step < 0 ? '\t' : ' ');
    }
}

char* flecs_script_reindent(
    const char *code)
{
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_vec_t tokens;
    ecs_vec_init_t(NULL, &tokens, ecs_script_token_t, 0);
    int32_t t = 0, count = ecs_script_tokenize(code, &tokens);

    /* Depth of the line of each open bracket: those of one line indent once */
    ecs_vec_t open;
    ecs_vec_init_t(NULL, &open, int32_t, 0);
    const ecs_script_token_t *token = ecs_vec_first(&tokens);
    int32_t step = flecs_script_edit_indent_step(code);
    if (!step) {
        step = strstr(code, "\n\t") ? -1 : 2;
    }

    const char *line = code;
    while (line[0]) {
        const char *eol = strchr(line, '\n');
        const char *end = eol ? eol + 1 : line + ecs_os_strlen(line);
        int32_t start = flecs_ito(int32_t, line - code);
        int32_t stop = flecs_ito(int32_t, end - code);

        /* A line that starts inside a string or a comment keeps its spaces */
        bool inside = t < count && token[t].start < start;
        const char *text = line;
        while (!inside && (text[0] == ' ' || text[0] == '\t')) {
            text ++;
        }

        bool opened = false;
        int32_t lead = ecs_vec_count(&open)
            ? *ecs_vec_last_t(&open, int32_t) + 1 : 0;
        for (; t < count && token[t].start < stop; t ++) {
            char c = code[token[t].start];
            if (token[t].kind == EcsScriptTokenPunctuation) {
                if (c == '{' || c == '[' || c == '(') {
                    *ecs_vec_append_t(NULL, &open, int32_t) = lead;
                    opened = true;
                } else if ((c == '}' || c == ']' || c == ')') &&
                    ecs_vec_count(&open))
                {
                    lead = opened ? lead : *ecs_vec_last_t(&open, int32_t);
                    ecs_vec_remove_last(&open);
                }
            } else {
                opened = true;
            }

            if (token[t].end > stop) {
                break;
            }
        }

        if (!inside && text[0] != '\n' && text[0] != '\r' && text < end) {
            flecs_script_edit_reindent_line(&buf, lead, step);
        }

        ecs_strbuf_appendstrn(&buf, text, flecs_ito(int32_t, end - text));
        line = end;
    }

    ecs_vec_fini_t(NULL, &open, int32_t);
    ecs_vec_fini_t(NULL, &tokens, ecs_script_token_t);
    char *result = ecs_strbuf_get(&buf);
    return result ? result : ecs_os_strdup("");
}

int ecs_script_edits_delete(
    ecs_script_edits_t *edits,
    ecs_entity_t entity)
{
    ecs_check(edits != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_script_entity_t *node = flecs_script_edit_entity(edits, entity, 0);
    if (!node) {
        return -1;
    }

    int32_t offset, length;
    flecs_script_edit_line_span(edits->script->code, node->node.pos,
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
        if (c == '"' || c == '`') {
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

    if (!ECS_IS_PAIR(id) && ecs_has(world, id, EcsScriptVisitor)) {
        return 0;
    }

    if (!ecs_owns_id(world, entity, id)) {
        return 0;
    }

    const ecs_type_info_t *ti = ecs_get_type_info(world, id);
    if (!ti || !stmt->expr->type_info) {
        return 0;
    }

    if (!flecs_script_edit_expr_is_const(stmt->expr)) {
        return 0;
    }

    if (!stmt->value_pos || !stmt->value_end ||
        flecs_script_edit_text_has_var(stmt->value_pos, stmt->value_end))
    {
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

    FILE *file = ecs_os_fopen(s->filename, "w");
    if (!file) {
        ecs_err("cannot open file '%s' for writing", s->filename);
        return -1;
    }

    const char *code = s->code ? s->code : "";
    size_t len = (size_t)ecs_os_strlen(code);
    int result = 0;
    if (len && ecs_os_fwrite(code, len, 1, file) != 1) {
        ecs_err("failed to write file '%s'", s->filename);
        result = -1;
    }

    ecs_os_fclose(file);

    if (!result) {
        EcsScript *ms = ecs_get_mut(world, script, EcsScript);
        ecs_os_strset(&ms->saved_code, code);
        ecs_modified(world, script, EcsScript);
    }

    return result;
error:
    return -1;
}

#endif
