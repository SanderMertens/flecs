#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "script.h"

#define flecs_script_mut_key(parent, name)\
    (ECS_PAIR | flecs_script_for_key(parent, flecs_hash(name, ecs_os_strlen(name))))

typedef struct flecs_script_output_t {
    ecs_entity_t entity;
    const ecs_script_node_t *node;
    const ecs_script_entity_t *match;
    char *name;
    ecs_type_t type;
    ecs_entity_t parent;
    bool parent_component;
    bool is_decl;
    bool keep;
} flecs_script_output_t;

typedef struct flecs_script_write_t {
    ecs_entity_t entity;
    ecs_id_t id;
    ecs_value_t before;
    bool displaced;
} flecs_script_write_t;

typedef struct flecs_script_diff_t {
    ecs_script_impl_t *prev;
    ecs_script_impl_t *next;
    ecs_map_t index;
    ecs_map_t declared;
    ecs_vec_t entities;
    ecs_vec_t writes;
    bool reset;
} flecs_script_diff_t;

bool flecs_script_expr_is_const(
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
            if (elems[i].key && !flecs_script_expr_is_const(elems[i].key)) {
                return false;
            }

            if (!flecs_script_expr_is_const(elems[i].value)) {
                return false;
            }
        }

        return true;
    }
    case EcsExprIdentifier:
        return flecs_script_expr_is_const(
            ((ecs_expr_identifier_t*)node)->expr);
    case EcsExprCast:
    case EcsExprCastNumber:
        return flecs_script_expr_is_const(((ecs_expr_cast_t*)node)->expr);
    case EcsExprUnary:
        return flecs_script_expr_is_const(((ecs_expr_unary_t*)node)->expr);
    case EcsExprBinary:
        return flecs_script_expr_is_const(
            ((ecs_expr_binary_t*)node)->left) &&
            flecs_script_expr_is_const(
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

static bool flecs_script_text_has_var(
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
        flecs_script_expr_is_const(stmt->expr) &&
        !flecs_script_text_has_var(stmt->value_pos, stmt->value_end);
}

static void flecs_script_outputs(
    ecs_script_impl_t *impl,
    ecs_vec_t *out)
{
    ecs_iter_t it = ecs_each_pair_t(impl->pub.world, EcsScript, impl->entity);
    while (ecs_each_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            ecs_vec_append_t(NULL, out, flecs_script_output_t)[0] =
                (flecs_script_output_t){.entity = it.entities[i]};
        }
    }
}

static flecs_script_output_t* flecs_script_output(
    flecs_script_diff_t *diff,
    ecs_entity_t entity)
{
    return ecs_map_get_deref(&diff->index, flecs_script_output_t, entity);
}

static void flecs_script_static_outputs(
    flecs_script_diff_t *diff,
    ecs_script_scope_t *scope)
{
    ecs_script_node_t **nodes = ecs_vec_first(&scope->stmts);
    ecs_script_symbol_slot_t *slots = ecs_vec_first(&diff->prev->state.symbol_slots);
    for (int32_t i = 0; i < ecs_vec_count(&scope->stmts); i ++) {
        ecs_script_node_t *node = nodes[i];
        int32_t symbol;
        bool is_decl = false;
        if (node->kind == EcsAstEntity) {
            ecs_script_entity_t *n = (ecs_script_entity_t*)node;
            if (!n->name || n->name_expr) {
                continue;
            }
            symbol = n->symbol;
            is_decl = n->is_type;
            if (!is_decl) {
                flecs_script_static_outputs(diff, n->scope);
            }
        } else if (node->kind == EcsAstFunction) {
            symbol = ((ecs_script_function_node_t*)node)->symbol;
            is_decl = true;
        } else if (node->kind == EcsAstExportMut && !diff->reset) {
            symbol = ((ecs_script_var_node_t*)node)->symbol;
        } else {
            continue;
        }
        if (symbol >= 0 && symbol < ecs_vec_count(&diff->prev->state.symbol_slots)) {
            flecs_script_output_t *out = flecs_script_output(
                diff, slots[symbol].entity);
            if (out && is_decl) {
                out->is_decl = true;
            } else if (out) {
                out->node = node;
            }
        }
    }
}

static void flecs_script_match_outputs(
    flecs_script_diff_t *diff,
    ecs_script_scope_t *scope,
    ecs_entity_t parent)
{
    ecs_world_t *world = diff->prev->pub.world;
    ecs_script_node_t **nodes = ecs_vec_first(&scope->stmts);
    for (int32_t i = 0; i < ecs_vec_count(&scope->stmts); i ++) {
        if (nodes[i]->kind == EcsAstModule) {
            parent = ecs_lookup(world, ((ecs_script_module_t*)nodes[i])->name);
        } else if (nodes[i]->kind == EcsAstEntity) {
            ecs_script_entity_t *n = (ecs_script_entity_t*)nodes[i];
            if (!n->name || n->name_expr) {
                continue;
            }
            ecs_entity_t e = ecs_lookup_path_w_sep(
                world, parent, n->name, NULL, NULL, false);
            if (!e) {
                continue;
            }
            flecs_script_output_t *out = flecs_script_output(diff, e);
            if (out) {
                out->match = n;
            }
            flecs_script_match_outputs(diff, n->scope, e);
        }
    }
}

static ecs_script_entity_t* flecs_script_next_child(
    const ecs_script_entity_t *parent,
    int32_t *cursor)
{
    ecs_script_node_t **nodes = ecs_vec_first(&parent->scope->stmts);
    while (*cursor < ecs_vec_count(&parent->scope->stmts)) {
        ecs_script_node_t *node = nodes[(*cursor) ++];
        if (node->kind == EcsAstEntity) {
            return (ecs_script_entity_t*)node;
        }
    }
    return NULL;
}

static bool flecs_script_tree_changed(
    const ecs_script_entity_t *a,
    const ecs_script_entity_t *b)
{
    int32_t i = 0, j = 0;
    for (;;) {
        ecs_script_entity_t *x = flecs_script_next_child(a, &i);
        ecs_script_entity_t *y = flecs_script_next_child(b, &j);
        if (!x || !y) {
            return x != y;
        }
        if (!x->name || !y->name || ecs_os_strcmp(x->name, y->name) ||
            flecs_script_tree_changed(x, y))
        {
            return true;
        }
    }
}

static bool flecs_script_rebuild(
    flecs_script_diff_t *diff,
    flecs_script_output_t *out)
{
    if (!out->match || !out->node || out->node->kind != EcsAstEntity) {
        return true;
    }

    /* Rebuild functions, types and their members, also if another statement
     * adds components to them. The layout of a type in use can't be changed,
     * and functions can't be defined twice. */
    const flecs_script_output_t *decl = out;
    while (decl && !decl->is_decl) {
        decl = flecs_script_output(
            diff, ecs_get_parent(diff->prev->pub.world, decl->entity));
    }
    if (decl) {
        return true;
    }

    const ecs_script_entity_t *prev = (const ecs_script_entity_t*)out->node;
    if (prev->base_count != out->match->base_count) {
        return true;
    }

    ecs_script_tag_t **a = ecs_vec_first(&prev->scope->stmts);
    ecs_script_tag_t **b = ecs_vec_first(&out->match->scope->stmts);
    for (int32_t i = 0; i < prev->base_count; i ++) {
        if (ecs_os_strcmp(a[i]->id.second, b[i]->id.second)) {
            return true;
        }
        ecs_entity_t base = ecs_get_target(
            diff->prev->pub.world, out->entity, EcsIsA, i);
        flecs_script_output_t *old = flecs_script_output(diff, base);
        if (old && old->match && old->node && old->node->kind == EcsAstEntity &&
            flecs_script_tree_changed((const ecs_script_entity_t*)old->node,
                old->match))
        {
            return true;
        }
    }
    return false;
}

static bool flecs_script_runtime_children(
    ecs_world_t *world,
    ecs_entity_t entity)
{
    ecs_iter_t it = ecs_children(world, entity);
    while (ecs_children_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            ecs_entity_t child = it.entities[i];
            if (!ecs_get_target(world, child, ecs_id(EcsScript), 0) &&
                !ecs_get_target(world, child, EcsIsA, 0) &&
                !ecs_get_target(world, child, EcsScriptTemplate, 0))
            {
                ecs_iter_fini(&it);
                return true;
            }
        }
    }
    return false;
}

static bool flecs_script_is_prefab(
    ecs_world_t *world,
    ecs_entity_t entity)
{
    const ecs_table_t *table = ecs_get_table(world, entity);
    return table && (table->flags & EcsTableIsPrefab);
}

void flecs_script_diff_begin(
    ecs_script_impl_t *next,
    ecs_script_impl_t *prev,
    bool reset)
{
    ecs_world_t *world = next->pub.world;
    flecs_script_diff_t *diff = next->diff = ecs_os_calloc_t(flecs_script_diff_t);
    *diff = (flecs_script_diff_t){ .prev = prev, .next = next, .reset = reset };
    ecs_map_init(&diff->index, NULL);
    ecs_map_init(&diff->declared, NULL);
    ecs_vec_init_t(NULL, &diff->entities, flecs_script_output_t, 0);
    ecs_vec_init_t(NULL, &diff->writes, flecs_script_write_t, 0);
    flecs_script_outputs(prev, &diff->entities);
    flecs_script_output_t *outputs = ecs_vec_first(&diff->entities);
    int32_t i, count = ecs_vec_count(&diff->entities);
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = outputs[i].entity;
        ecs_map_insert_ptr(&diff->index, e, &outputs[i]);
        if (flecs_script_is_prefab(world, e)) {
            flecs_tree_spawner_fini(world, e);
        }
    }
    flecs_script_static_outputs(diff, prev->root);
    flecs_script_match_outputs(diff, next->root, 0);
    for (i = 0; i < count; i ++) {
        flecs_script_output_t *out = &outputs[i];
        ecs_entity_t e = out->entity;
        ecs_entity_t tmpl = ecs_get_target(world, e, EcsScriptTemplate, 0);
        if (tmpl && !ecs_has_pair(world, tmpl, ecs_id(EcsScript), prev->entity)) {
            out->keep = true;
            continue;
        }
        if (flecs_script_rebuild(diff, out) ||
            (reset && flecs_script_runtime_children(world, e)))
        {
            const char *name = ecs_get_name(world, e);
            if (name) {
                out->name = ecs_os_strdup(name);
                ecs_set_name(world, e, NULL);
            }
            if (flecs_script_is_prefab(world, e) &&
                (out->parent = ecs_get_parent(world, e)))
            {
                out->parent_component = ecs_has(world, e, EcsParent);
                if (out->parent_component) {
                    ecs_remove(world, e, EcsParent);
                } else {
                    ecs_remove_pair(world, e, EcsChildOf, out->parent);
                }
            }
            if (name && out->node && out->node->kind == EcsAstExportMut) {
                ecs_map_ensure(&diff->index, flecs_script_mut_key(
                    ecs_get_parent(world, e), out->name))[0] = (uintptr_t)out;
            }
        } else {
            const ecs_type_t *type = ecs_get_type(world, e);
            out->type.count = type->count;
            out->type.array = ecs_os_memdup(type->array, ECS_SIZEOF(ecs_id_t) * type->count);
        }
    }
}

ecs_entity_t flecs_script_diff_mut(
    ecs_script_eval_visitor_t *v,
    ecs_script_var_node_t *node)
{
    flecs_script_diff_t *diff = v->base.script->diff;
    flecs_script_output_t *out = diff && node->node.kind == EcsAstExportMut
        ? flecs_script_output(diff, flecs_script_mut_key(v->parent, node->name))
        : NULL;
    const ecs_script_node_t *n = out ? out->node : NULL;
    if (!n || ecs_os_strcmp(node->name, out->name) ||
        ecs_get_parent(v->world, out->entity) != v->parent ||
        node->eval_type != ((const ecs_script_var_node_t*)n)->eval_type ||
        n->end - n->pos != node->node.end - node->node.pos ||
        ecs_os_strncmp(n->pos, node->node.pos, n->end - n->pos))
    {
        return 0;
    }

    ecs_set_name(v->world, out->entity, out->name);
    return out->entity;
}

void flecs_script_diff_pair(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t src,
    ecs_id_t id)
{
    flecs_script_diff_t *diff = v->base.script->diff;
    if (!diff || !ECS_IS_PAIR(id) || ECS_IS_VALUE_PAIR(id)) {
        return;
    }

    ecs_world_t *world = v->world;
    ecs_entity_t rel = ecs_pair_first(world, id);
    if (!ecs_has_id(world, rel, EcsExclusive)) {
        return;
    }

    ecs_entity_t target = ecs_get_target(world, src, rel, 0);
    ecs_id_t prev = ecs_pair(rel, target);
    if (!target || prev == id || !ecs_owns_id(world, src, prev)) {
        return;
    }

    flecs_script_write_t *write = ecs_vec_append_t(
        NULL, &diff->writes, flecs_script_write_t);
    *write = (flecs_script_write_t){.entity = src, .id = prev, .displaced = true};
    const ecs_type_info_t *ti = ecs_get_type_info(world, prev);
    if (ti && !(ti->hooks.flags & ECS_TYPE_HOOK_COPY_ILLEGAL)) {
        ecs_value_set(world, &write->before, ti->component, ecs_get_id(world, src, prev));
    }
}

bool flecs_script_diff_write(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t src,
    ecs_id_t id,
    const ecs_type_info_t *ti,
    const void *value,
    const ecs_script_component_t *node)
{
    flecs_script_diff_t *diff = v->base.script->diff;
    if (!diff || !ecs_owns_id(v->world, src, id)) {
        flecs_script_diff_pair(v, src, id);
        return false;
    }
    const void *cur = ecs_get_id(v->world, src, id);
    bool equal = ti->hooks.equals && !(ti->hooks.flags & ECS_TYPE_HOOK_EQUALS_ILLEGAL)
        ? flecs_type_info_equals(cur, value, ti)
        : !ti->hooks.dtor && !ecs_os_memcmp(cur, value, ti->size);
    if (equal && !ecs_has(v->world, ti->component, EcsScript) &&
        flecs_script_component_is_const(node))
    {
        return true;
    }
    if (!(ti->hooks.flags & ECS_TYPE_HOOK_COPY_ILLEGAL)) {
        flecs_script_write_t *write = ecs_vec_append_t(
            NULL, &diff->writes, flecs_script_write_t);
        *write = (flecs_script_write_t){.entity = src, .id = id};
        ecs_value_set(v->world, &write->before, ti->component, cur);
    }
    return false;
}

static bool flecs_script_has_declaration(
    flecs_script_diff_t *diff,
    ecs_script_impl_t *impl,
    ecs_entity_t e,
    ecs_id_t id)
{
    ecs_map_t *declared = ecs_map_ensure_alloc_t(
        &diff->declared, ecs_map_t, (uintptr_t)impl);
    if (!ecs_map_is_init(declared)) {
        impl->refcount ++;
        ecs_map_init(declared, NULL);
        const ecs_vec_t *list = &impl->state.component_slots;
        ecs_script_component_slot_t *slots = ecs_vec_first(list);
        for (int32_t i = 0; i < ecs_vec_count(list); i ++) {
            if (slots[i].component) {
                ecs_map_ensure(declared, flecs_script_component_key(
                    flecs_script_state_component_src(
                        impl->pub.world, &impl->state, &slots[i]),
                    slots[i].component));
            }
        }
    }
    return ecs_map_get(declared, flecs_script_component_key(e, id)) != NULL;
}

static void flecs_script_update_instances(
    flecs_script_diff_t *diff,
    ecs_entity_t prefab,
    ecs_id_t id,
    ecs_entity_t event,
    const void *value,
    size_t size)
{
    ecs_world_t *world = diff->next->pub.world;
    ecs_entity_t root = prefab, parent;
    while ((parent = ecs_get_parent(world, root)) &&
        flecs_script_is_prefab(world, parent))
    {
        root = parent;
    }

    char *path = root != prefab ? ecs_get_path_w_sep(
        world, root, prefab, ".", NULL) : NULL;
    ecs_iter_t it = ecs_each_pair(world, EcsIsA, root);
    ecs_vec_t targets;
    ecs_vec_init_t(NULL, &targets, ecs_entity_t, 0);
    while (ecs_each_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            ecs_entity_t target = path ?
                ecs_lookup_path_w_sep(world, e, path, ".", NULL, false) : e;
            if (target && ecs_owns_id(world, target, id) != (event == EcsOnAdd)) {
                ecs_vec_append_t(NULL, &targets, ecs_entity_t)[0] = target;
            }
        }
    }
    ecs_os_free(path);

    ecs_entity_t *ids = ecs_vec_first(&targets);
    for (int32_t i = 0; i < ecs_vec_count(&targets); i ++) {
        ecs_entity_t target = ids[i];
        if (!ecs_is_alive(world, target)) {
            continue;
        }
        ecs_entity_t owner = ecs_get_target(world, target, ecs_id(EcsScript), 0);
        const EcsScript *s = owner ? ecs_get(world, owner, EcsScript) : NULL;
        ecs_script_impl_t *script = s ? flecs_script_impl(s->script) : diff->next;
        if (script && flecs_script_has_declaration(diff, script, target, id)) {
            continue;
        }
        if (event == EcsOnRemove) {
            ecs_remove_id(world, target, id);
        } else if (value) {
            ecs_set_id(world, target, id, size, value);
        } else {
            ecs_add_id(world, target, id);
        }
        if (flecs_script_is_prefab(world, target)) {
            flecs_script_update_instances(diff, target, id, event, value, size);
        }
    }
    ecs_vec_fini_t(NULL, &targets, ecs_entity_t);
}

static bool flecs_script_prefab_copies(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_id_t id)
{
    if (!flecs_script_is_prefab(world, e)) {
        return false;
    }
    ecs_flags32_t flags = flecs_component_get_flags(world, id);
    return !(flags & EcsIdOnInstantiateDontInherit) &&
        (!(flags & EcsIdOnInstantiateInherit) || ecs_owns_id(world, e, ECS_AUTO_OVERRIDE | id));
}

static void flecs_script_diff_commit(
    flecs_script_diff_t *diff)
{
    ecs_world_t *world = diff->next->pub.world;
    ecs_vec_t *symbols = &diff->next->state.symbol_slots;
    ecs_script_symbol_slot_t *slots = ecs_vec_first(symbols);
    for (int32_t i = 0; i < ecs_vec_count(symbols); i ++) {
        flecs_script_output_t *out = flecs_script_output(diff, slots[i].entity);
        if (out) {
            out->keep = true;
        }
    }

    ecs_script_impl_t *prev = diff->prev;
    ecs_vec_t *list = &prev->state.component_slots;
    ecs_script_component_slot_t *components = ecs_vec_first(list);
    for (int32_t i = 0; i < ecs_vec_count(list); i ++) {
        ecs_id_t id = components[i].component;
        ecs_entity_t e = flecs_script_state_component_src(
            world, &prev->state, &components[i]);
        flecs_script_output_t *out = flecs_script_output(diff, e);
        if (id && e && (!out || out->keep) && ecs_is_alive(world, e) && ecs_owns_id(world, e, id) &&
            !flecs_script_has_declaration(diff, diff->next, e, id))
        {
            if (flecs_script_prefab_copies(world, e, id)) {
                flecs_script_update_instances(diff, e, id, EcsOnRemove, NULL, 0);
            }
            ecs_remove_id(world, e, id);
        }
    }

    list = &diff->next->state.component_slots;
    components = ecs_vec_first(list);
    for (int32_t i = 0; i < ecs_vec_count(list); i ++) {
        ecs_id_t id = components[i].component;
        ecs_entity_t e = flecs_script_state_component_src(
            world, &diff->next->state, &components[i]);
        flecs_script_output_t *out = flecs_script_output(diff, e);
        if (!id || !out || !out->keep || !ecs_is_alive(world, e) ||
            !flecs_script_prefab_copies(world, e, id) ||
            flecs_script_has_declaration(diff, prev, e, id) ||
            !ecs_owns_id(world, e, id))
        {
            continue;
        }

        ecs_value_t copy = {0};
        const ecs_type_info_t *ti = ecs_get_type_info(world, id);
        if (ti) {
            if (ti->hooks.flags & ECS_TYPE_HOOK_COPY_ILLEGAL) {
                continue;
            }
            ecs_value_set(world, &copy, ti->component, ecs_get_id(world, e, id));
        }
        flecs_script_update_instances(diff, e, id, EcsOnAdd, copy.ptr,
            ti ? flecs_itosize(ti->size) : 0);
        ecs_value_fini(world, &copy);
    }
}

static void flecs_script_restore_type(
    ecs_world_t *world,
    flecs_script_output_t *out)
{
    ecs_entity_t e = out->entity;
    const ecs_type_t *cur = ecs_get_type(world, e);
    for (int32_t i = cur->count - 1; i >= 0; i --) {
        ecs_id_t id = cur->array[i];
        int32_t j = 0;
        while (j < out->type.count && out->type.array[j] != id) {
            j ++;
        }
        if (j == out->type.count && ecs_owns_id(world, e, id)) {
            ecs_remove_id(world, e, id);
        }
    }
}

void flecs_script_diff_end(
    ecs_script_impl_t *next,
    bool success)
{
    ecs_world_t *world = next->pub.world;
    flecs_script_diff_t *diff = next->diff;
    next->diff = NULL;
    flecs_script_write_t *writes = ecs_vec_first(&diff->writes);
    for (int32_t i = ecs_vec_count(&diff->writes) - 1; i >= 0; i --) {
        flecs_script_write_t *w = &writes[i];
        const ecs_type_info_t *ti = ecs_get_type_info(world, w->id);
        if (w->displaced && (success || !ecs_id_is_valid(world, w->id))) {
            ecs_value_fini(world, &w->before);
            continue;
        }
        if (success && ti && ecs_is_alive(world, w->entity) &&
            flecs_script_is_prefab(world, w->entity) &&
            flecs_script_has_declaration(diff, diff->prev, w->entity, w->id))
        {
            const void *value = ecs_get_id(world, w->entity, w->id);
            if (value) {
                ecs_value_set(world, &w->before, w->before.type, value);
                flecs_script_update_instances(diff, w->entity, w->id, EcsOnSet,
                    w->before.ptr, flecs_itosize(ti->size));
            }
        } else if (!success && ecs_is_alive(world, w->entity)) {
            if (w->before.ptr && ti) {
                ecs_set_id(world, w->entity, w->id,
                    flecs_itosize(ti->size), w->before.ptr);
            } else if (w->displaced) {
                ecs_add_id(world, w->entity, w->id);
            }
        }
        ecs_value_fini(world, &w->before);
    }
    if (success) {
        if (!ecs_vec_count(&next->root->stmts)) {
            ecs_script_clear(world, next->entity, 0);
        } else {
            flecs_script_diff_commit(diff);
        }
    } else if (ecs_is_alive(world, next->entity)) {
        ecs_vec_t current;
        ecs_vec_init_t(NULL, &current, flecs_script_output_t, 0);
        flecs_script_outputs(next, &current);
        flecs_script_output_t *outputs = ecs_vec_first(&current);
        for (int32_t i = ecs_vec_count(&current) - 1; i >= 0; i --) {
            ecs_entity_t e = outputs[i].entity;
            if (!flecs_script_output(diff, e) && ecs_is_alive(world, e)) {
                ecs_delete(world, e);
            }
        }
        ecs_vec_fini_t(NULL, &current, flecs_script_output_t);
    }
    /* Delete removed outputs together, so they don't block each other's
     * cleanup, like deleting the base of a component that is still in use */
    ecs_entity_t removed = ecs_new(world);
    flecs_script_output_t *outputs = ecs_vec_first(&diff->entities);
    for (int32_t i = ecs_vec_count(&diff->entities) - 1; i >= 0; i --) {
        flecs_script_output_t *out = &outputs[i];
        ecs_entity_t e = out->entity;
        if (ecs_is_alive(world, e)) {
            if (success) {
                if (!out->keep) {
                    ecs_add_id(world, e, removed);
                }
            } else if (out->name || out->parent) {
                if (out->parent_component) {
                    ecs_set(world, e, EcsParent, {out->parent});
                } else if (out->parent) {
                    ecs_add_pair(world, e, EcsChildOf, out->parent);
                }
                ecs_set_name(world, e, out->name);
            } else if (out->type.array) {
                flecs_script_restore_type(world, out);
            }
        }
        ecs_os_free(out->name);
        ecs_os_free(out->type.array);
    }
    flecs_delete_with(world, removed, true);
    ecs_delete(world, removed);
    ecs_vec_fini_t(NULL, &diff->entities, flecs_script_output_t);
    ecs_vec_fini_t(NULL, &diff->writes, flecs_script_write_t);
    ecs_map_fini(&diff->index);
    ecs_map_iter_t it = ecs_map_iter(&diff->declared);
    while (ecs_map_next(&it)) {
        ecs_script_impl_t *impl = (void*)(uintptr_t)ecs_map_key(&it);
        ecs_map_fini(ecs_map_ptr(&it));
        ecs_os_free(ecs_map_ptr(&it));
        ecs_script_free(&impl->pub);
    }
    ecs_map_fini(&diff->declared);
    ecs_os_free(diff);
}

#endif
