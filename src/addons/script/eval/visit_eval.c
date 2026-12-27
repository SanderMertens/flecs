/**
 * @file addons/script/eval/visit_eval.c
 * @brief Script evaluation visitor.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"
#include "../../meta/meta.h"

static bool flecs_script_valid_lookup_path(
    const char *path)
{
    int32_t template_nesting = 0;
    char ch;
    for (; (ch = path[0]); path ++) {
        if (ch == '<') {
            template_nesting ++;
        } else if (ch == '>') {
            template_nesting --;
            if (template_nesting < 0) {
                return false;
            }
        }
    }

    return template_nesting == 0;
}

static void flecs_script_eval_log(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    bool warn,
    const char *fmt,
    va_list args)
{
    char *msg = flecs_vasprintf(fmt, args);

    if (!node) {
        node = v->base.node;
    }

    const char *name = v->base.script->pub.name;
    const char *code = v->base.script->pub.code;
    const char *pos = node ? node->pos : NULL;

    int64_t column = 0;
    if (code && pos && (pos >= code) && (pos <= &code[ecs_os_strlen(code)])) {
        column = pos - code;
    } else {
        code = NULL;
    }

    if (warn) {
        ecs_parser_warning(name, code, column, "%s", msg);
    } else {
        ecs_parser_error(name, code, column, "%s", msg);
    }

    ecs_os_free(msg);
}

void flecs_script_eval_error_(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    flecs_script_eval_log(v, node, false, fmt, args);
    va_end(args);
}

void flecs_script_eval_warn_(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    flecs_script_eval_log(v, node, true, fmt, args);
    va_end(args);
}

ecs_value_t* flecs_script_with_append(
    ecs_script_eval_visitor_t *v,
    const ecs_type_info_t *ti)
{
    ecs_script_with_value_t *elem = ecs_vec_append_t(
        v->r->allocator, &v->r->with, ecs_script_with_value_t);
    elem->ti = ti;
    return &elem->value;
}

void flecs_script_with_set_count(
    ecs_script_eval_visitor_t *v,
    int32_t count)
{
    ecs_script_with_value_t *with = ecs_vec_first(&v->r->with);
    int32_t i = count, until = ecs_vec_count(&v->r->with);
    for (; i < until; i ++) {
        ecs_value_t *val = &with[i].value;
        const ecs_type_info_t *ti = with[i].ti;
        if (ti) {
            if (ti->hooks.dtor) {
                flecs_type_info_dtor(val->ptr, 1, ti);
            }

            flecs_stack_free(val->ptr, ti->size);
        }
    }

    ecs_vec_set_count_t(v->r->allocator, &v->r->with,
        ecs_script_with_value_t, count);
}

int flecs_script_invalid(
    ecs_script_eval_visitor_t *v,
    const void *node,
    char *err)
{
    if (!err) {
        return 0;
    }

    flecs_script_eval_error(v, node, "%s", err);
    ecs_os_free(err);
    return -1;
}

const ecs_type_info_t* flecs_script_get_type_info(
    ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_id_t id)
{
    if (flecs_script_invalid(v, node, flecs_validate_id(v->world, id))) {
        return NULL;
    }

    const ecs_type_info_t *ti = flecs_components_ensure(v->world, id)->type_info;
    return flecs_script_invalid(v, node,
        flecs_validate_value(v->world, id, ti)) ? NULL : ti;
}

int flecs_script_value_init(
    ecs_script_eval_visitor_t *v,
    const ecs_type_info_t *ti,
    const void *existing,
    int32_t set_prop_count,
    bool from_ref,
    void *ptr)
{
    const EcsStruct *st = set_prop_count
        ? ecs_get(v->world, ti->component, EcsStruct) : NULL;
    if ((st && ecs_vec_count(&st->members) == set_prop_count) ||
        !flecs_type_info_ctor(ptr, 1, ti))
    {
        ecs_os_memset(ptr, 0, ti->size);
    }

    if (from_ref && v->id_ref && v->id_ref->ptr) {
        return flecs_script_template_ref_apply(v->world, v->id_ref, ti, ptr);
    }

    if (existing) {
        ecs_ptr_copy_w_type_info(v->world, ti, ptr, existing);
    }

    return 0;
}

static int32_t flecs_script_symbol_runtime_slot(
    const ecs_script_eval_visitor_t *v,
    int32_t slot)
{
    if (slot >= v->symbol_offset) {
        return slot - v->symbol_offset;
    }

    return slot;
}

static ecs_script_symbol_slot_t* flecs_script_symbol_slot(
    const ecs_script_eval_visitor_t *v,
    int32_t slot)
{
    ecs_assert(v != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(slot >= 0, ECS_INTERNAL_ERROR, NULL);

    if (slot >= v->symbol_offset) {
        int32_t index = slot - v->symbol_offset;
        ecs_assert(index < ecs_vec_count(&v->state->symbol_slots),
            ECS_INTERNAL_ERROR, NULL);
        return ecs_vec_get_t(
            &v->state->symbol_slots, ecs_script_symbol_slot_t, index);
    }

    ecs_vec_t *slots = &v->base.script->state.symbol_slots;
    ecs_assert(slot < ecs_vec_count(slots), ECS_INTERNAL_ERROR, NULL);
    return ecs_vec_get_t(slots, ecs_script_symbol_slot_t, slot);
}

ecs_entity_t flecs_script_symbol_entity(
    const ecs_script_eval_visitor_t *v,
    int32_t slot)
{
    return flecs_script_symbol_slot(v, slot)->entity;
}

void flecs_script_symbol_set(
    ecs_script_eval_visitor_t *v,
    int32_t slot,
    ecs_entity_t entity)
{
    ecs_assert(v != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(slot >= 0, ECS_INTERNAL_ERROR, NULL);

    ecs_script_symbol_slot_t *symbol = flecs_script_symbol_slot(v, slot);
    symbol->entity = entity;
    if (entity && v->scope_slot >= 0) {
        symbol->scope_slot = v->scope_slot;
    }
}

ecs_entity_t flecs_script_lookup_path(
    const ecs_world_t *world,
    ecs_entity_t parent,
    const ecs_vec_t *scopes,
    const char *name)
{
    ecs_entity_t result = ecs_lookup_path_w_sep(
        world, FlecsMeta, name, NULL, NULL, false);

    if (!result && scopes) {
        result = ecs_lookup_path_w_sep(
            world, parent, name, NULL, NULL, true);
    }

    if (!result && scopes) {
        int32_t i, using_count = ecs_vec_count(scopes);
        ecs_entity_t *using = ecs_vec_first(scopes);
        for (i = using_count - 1; i >= 0 && !result; i --) {
            if (ecs_is_alive(world, using[i])) {
                result = ecs_lookup_path_w_sep(
                    world, using[i], name, NULL, NULL, false);
            }
        }
    }

    return result;
}

int flecs_script_symbol_lookup(
    const ecs_script_t *script,
    const ecs_expr_eval_desc_t *desc,
    ecs_entity_t from,
    const char *name,
    ecs_flags32_t lookup_kind,
    flecs_script_symbol_t *symbol)
{
    ecs_assert(script != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(name != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(symbol != NULL, ECS_INTERNAL_ERROR, NULL);

    *symbol = (flecs_script_symbol_t){ .slot = -1, .sp = -1 };
    ecs_script_eval_visitor_t *v = desc ? desc->script_visitor : NULL;
    const ecs_script_vars_t *vars = desc ? desc->vars : NULL;
    bool explicit_var = name[0] == '$';
    const char *var_name = explicit_var ? &name[1] : name;

    if ((lookup_kind & FlecsScriptLookupVariable) && vars) {
        ecs_script_var_t *var = ecs_script_vars_lookup(vars, var_name);
        if (var) {
            symbol->kind = FlecsScriptSymbolVariable;
            symbol->var = var;
            symbol->sp = var->sp;
            return 0;
        }
    }

    if (explicit_var || !(lookup_kind & FlecsScriptLookupEntity)) {
        return -1;
    }

    if (v && v->type_visitor && !from &&
        !(lookup_kind & FlecsScriptLookupDynamic))
    {
        int result = flecs_script_type_symbol_lookup(
            v->type_visitor, name, symbol);
        if (!result) {
            return 0;
        }
    }

    ecs_world_t *world = script->world;
    ecs_entity_t result = 0;
    bool valid_path = flecs_script_valid_lookup_path(name);
    if (from && valid_path) {
        result = ecs_lookup_path_w_sep(
            world, from, name, NULL, NULL, false);
    } else if (valid_path) {
        result = flecs_script_lookup_path(
            world, v ? v->parent : 0, v ? &v->r->using : NULL, name);
        if (!result && desc && desc->lookup_action) {
            result = desc->lookup_action(world, name, desc->lookup_ctx);
        }
    }

    if (!result) {
        return -1;
    }

    if (v) {
        flecs_script_dependency(v, result);
    }
    symbol->entity = result;
    if (flecs_script_global_var_get(world, result, NULL).ptr) {
        symbol->kind = FlecsScriptSymbolGlobalVariable;
    } else {
        symbol->kind = FlecsScriptSymbolEntity;
    }

    return 0;
}

int flecs_script_id_elem_lookup(
    const ecs_script_t *script,
    const ecs_expr_eval_desc_t *desc,
    ecs_entity_t first,
    const char *name,
    ecs_flags32_t lookup_kind,
    ecs_entity_t *from_out,
    flecs_script_symbol_t *symbol)
{
    ecs_entity_t from = 0;
    if (first) {
        from = flecs_get_oneof(script->world, first);
    }

    if (from_out) {
        from_out[0] = from;
    }

    return flecs_script_symbol_lookup(
        script, desc, from, name, lookup_kind, symbol);
}

int flecs_script_id_lookup(
    const ecs_script_t *script,
    const ecs_expr_eval_desc_t *desc,
    const char *first_name,
    const char *second_name,
    ecs_flags32_t lookup_kind,
    ecs_entity_t *first_out,
    ecs_id_t *id_out,
    const char **unresolved)
{
    flecs_script_symbol_t symbol;
    if (flecs_script_id_elem_lookup(script, desc, 0, first_name,
        lookup_kind, NULL, &symbol) || !symbol.entity)
    {
        if (unresolved) {
            unresolved[0] = first_name;
        }

        return -1;
    }

    ecs_entity_t first = symbol.entity;
    if (first_out) {
        first_out[0] = first;
    }

    if (!second_name) {
        id_out[0] = first;
        return 0;
    }

    if (flecs_script_id_elem_lookup(script, desc, first, second_name,
        lookup_kind, NULL, &symbol) || !symbol.entity)
    {
        if (unresolved) {
            unresolved[0] = second_name;
        }

        return -1;
    }

    id_out[0] = ecs_pair(first, symbol.entity);
    return 0;
}

ecs_entity_t flecs_script_lookup_name(
    ecs_script_eval_visitor_t *v,
    const char *name)
{
    flecs_script_symbol_t symbol;
    ecs_expr_eval_desc_t desc = flecs_script_expr_desc(v, 0);
    if (flecs_script_symbol_lookup(&v->base.script->pub, &desc, 0, name,
        FlecsScriptLookupEntity | FlecsScriptLookupDynamic, &symbol))
    {
        return 0;
    }

    return symbol.entity;
}

static int flecs_script_eval_name(
    ecs_script_eval_visitor_t *v,
    ecs_expr_node_t **expr,
    char **out)
{
    ecs_value_t value = { .type = ecs_id(ecs_string_t), .ptr = out };
    return flecs_script_eval_expr(v, expr, &value);
}

static bool flecs_script_owns_entity(
    const ecs_script_eval_visitor_t *v,
    ecs_entity_t e)
{
    ecs_id_t tag = v->body_template
        ? ecs_pair(EcsScriptTemplate, v->body_template) : v->script_tag;
    return tag ? ecs_has_id(v->world, e, tag)
        : !flecs_entity_is_builtin(v->world, e);
}

static bool flecs_script_owns_type(
    const ecs_script_eval_visitor_t *v,
    ecs_entity_t e,
    const EcsType *type)
{
    return type->existing || e == v->script_entity || v->script_entity ==
        ecs_get_target(v->world, e, ecs_id(EcsScript), 0);
}

static bool flecs_script_owned_by_other(
    const ecs_script_eval_visitor_t *v,
    ecs_entity_t e)
{
    if (!e || !v->script_entity || v->body_template) {
        return false;
    }

    ecs_entity_t owner = ecs_get_target(v->world, e, ecs_id(EcsScript), 0);
    return owner && owner != v->script_entity;
}

int flecs_script_eval_owner_check(
    ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_id_t id)
{
    if (v->entity && v->entity->owned_by_other) {
        flecs_script_eval_error(v, node, "cannot modify '%s': entity is "
            "owned by another script",
                flecs_errstr(ecs_get_path(v->world, v->entity->eval)));
        return -1;
    }

    /* A template can't add a singleton to its instances */
    if (v->body_template && v->entity && v->entity->eval != EcsVariable &&
        (flecs_component_get_flags(v->world, id) & EcsIdSingleton) &&
        (uint32_t)v->entity->eval != (uint32_t)(ECS_IS_PAIR(id)
            ? ECS_PAIR_FIRST(id) : id))
    {
        flecs_script_eval_error(v, node, "cannot add singleton '%s' to '%s': "
            "singleton must be added to itself",
                flecs_errstr(ecs_id_str(v->world, id)),
                flecs_errstr_1(ecs_get_path(v->world, v->entity->eval)));
        return -1;
    }

    return 0;
}

static int flecs_script_apply_with(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t entity)
{
    if (flecs_script_owned_by_other(v, entity)) {
        return 0;
    }

    ecs_script_with_value_t *with = ecs_vec_first(&v->r->with);
    int32_t i, count = ecs_vec_count(&v->r->with);
    for (i = 0; i < count; i ++) {
        ecs_value_t *value = &with[i].value;
        if (v->visit && !v->force && ecs_owns_id(v->world, entity, value->type)) {
            continue;
        }
        if (flecs_script_invalid(v, NULL,
            flecs_validate_add(v->world, entity, value->type)))
        {
            return -1;
        }
        flecs_script_diff_pair(v, entity, value->type);
        if (value->ptr) {
            const ecs_type_info_t *ti = with[i].ti;
            ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_set_id(v->world, entity, value->type,
                flecs_ito(size_t, ti->size), value->ptr);
        } else {
            ecs_add_id(v->world, entity, value->type);
        }
    }

    return 0;
}

static FLECS_SCRIPT_NOINLINE ecs_entity_t flecs_script_new_child(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t parent,
    const char *name,
    flecs_script_entity_state_t *state)
{
    const ecs_flags32_t flags = EcsTableHasOnAdd | EcsTableHasAddHooks |
        EcsTableHasSparse | EcsTableHasIsA;
    ecs_world_t *world = v->world;
    ecs_table_t *table = flecs_child_table(world,
        flecs_components_ensure(world, ecs_childof(parent))->pair, name);
    const ecs_vec_t *ids = state ? &state->node->scope->components : NULL;
    ecs_table_t *base = table;
    int32_t i = -2, count = i;
    if (state && parent != v->script_entity &&
        !ecs_vec_count(&v->r->with) && !ecs_vec_count(&v->r->annot) &&
        !(ecs_get_table(world, parent)->flags & EcsTableIsPrefab) &&
        !(table->flags & (EcsTableHasOnSet | flags)))
    {
        count = state->node->kind ? 0 : ecs_vec_count(ids);
    }

    for (; i < count; i ++) {
        ecs_id_t id = i == -2 ? v->script_tag : i == -1
            ? v->body_template
                ? ecs_pair(EcsScriptTemplate, v->body_template) : 0
            : ecs_vec_get_t(ids, ecs_id_t, i)[0];
        ecs_table_t *next = id ? ecs_table_add_id(world, table, id) : table;
        if ((next->flags & flags) ||
            (id && next->type.count != table->type.count + 1))
        {
            table = base;
            break;
        }

        table = next;
        base = i < 0 ? next : base;
    }

    ecs_entity_t result = flecs_new_w_parent(world, parent, name, table);
    if (i >= 0 && ecs_get_table(world, result) == table) {
        state->id_count = i < count ? 1 : count + 1;
    }

    return result;
}

ecs_entity_t flecs_script_new_entity(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t parent,
    const char *name,
    bool non_fragmenting_parent,
    flecs_script_entity_state_t *state)
{
    ecs_entity_t result = name ? ecs_lookup_path_w_sep(
        v->world, parent, name, NULL, NULL, false) : 0;
    if (result) {
        flecs_script_dependency(v, result);
        if (v->script_entity && v->script_entity != result &&
            ecs_has(v->world, result, EcsScript) &&
            !ecs_get_target(v->world, result, ecs_id(EcsScript), 0) &&
            !ecs_get(v->world, result, EcsScript)->template_)
        {
            ecs_add_id(v->world, result, v->script_tag);
        }
        return result;
    }

    if (non_fragmenting_parent && flecs_script_invalid(v, NULL,
        flecs_validate_children(v->world, parent, v->script_tag)))
    {
        return 0;
    }

    if (parent && ecs_get_depth(v->world, parent, EcsChildOf) >=
        FLECS_DAG_DEPTH_MAX)
    {
        flecs_script_eval_error(v, NULL, "hierarchy exceeds maximum depth");
        return 0;
    }

    if (non_fragmenting_parent) {
        result = flecs_script_new_child(v, parent, name, state);
        if (state && state->id_count) {
            return result;
        }
    } else {
        result = ecs_entity(v->world, { .parent = parent, .name = name });
    }

    if (result && v->script_tag && parent != v->script_entity) {
        ecs_add_id(v->world, result, v->script_tag);
    }

    return result;
}

ecs_entity_t flecs_script_create_entity(
    ecs_script_eval_visitor_t *v,
    const char *name,
    flecs_script_entity_state_t *state)
{
    ecs_entity_t result = flecs_script_new_entity(v, v->parent, name,
        v->entity && v->entity->node &&
            v->entity->node->non_fragmenting_parent, state);
    return result && !flecs_script_apply_with(v, result) ? result : 0;
}

int flecs_script_eval_id_elem(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const char *const *name,
    ecs_entity_t eval,
    int32_t slot,
    int32_t sp,
    ecs_entity_t *elem)
{
    ecs_entity_t result = eval;
    v->id_ref = NULL;
    if (name) {
        if (!name[0]) {
            flecs_script_eval_error(v, node, "failed to evaluate entity name");
            return -1;
        }

        result = flecs_script_lookup_name(v, name[0]);
    } else if (slot != -1) {
        result = flecs_script_symbol_entity(v, slot);
    } else if (sp != -1) {
        ecs_script_var_t *var = ecs_script_vars_from_sp(v->vars, sp);
        result = 0;
        if (var && var->value.ptr) {
            if (var->value.type == ecs_id(ecs_entity_t)) {
                result = *(ecs_entity_t*)var->value.ptr;
            } else if (flecs_type_is_value(v->world, var->value.type)) {
                v->id_ref = var->value.ptr;
                result = v->id_ref->type;
            }
        }
    }

    if (result == EcsWildcard || result == EcsAny) {
        flecs_script_eval_error(v, node,
            "cannot use wildcard entity as id element");
        return -1;
    }

    if (result && flecs_script_invalid(v, node,
        flecs_validate_entity(v->world, result)))
    {
        return -1;
    }

    elem[0] = result;
    return 0;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_index_elem(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const ecs_script_id_t *id,
    int32_t index,
    ecs_entity_t *out)
{
    ecs_script_var_t *var = ecs_script_vars_from_sp(v->vars, id->index_sp);
    const ecs_vec_t *vec = var ? var->value.ptr : NULL;
    int32_t count = vec ? ecs_vec_count(vec) : 0;
    v->id_ref = NULL;

    if (index < 0 || index >= count) {
        flecs_script_eval_error(v, node,
            "index %d out of range for vector prop '%s' with %d element(s)",
            index, id->first, count);
        return -1;
    }

    const ecs_value_t *ref = ecs_vec_get_t(vec, ecs_value_t, index);
    ecs_entity_t elem = ref->type;
    if (!elem || !ecs_is_alive(v->world, elem) || (id->interface &&
        !ecs_value_type_accepts(v->world, id->interface, elem)))
    {
        flecs_script_eval_error(v, node,
            "'%s' at index %d of vector prop '%s' is not %s",
            elem ? flecs_errstr(ecs_get_path(v->world, elem)) : "0",
            index, id->first, flecs_errstr_1(
                flecs_script_template_expected_str(v->world, id->interface)));
        return -1;
    }

    v->id_ref = ref;
    *out = elem;
    return 0;
}

int flecs_script_eval_id_resolve(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const ecs_script_id_t *id,
    const char *first_name,
    const char *second_name,
    int32_t index,
    ecs_id_t *out)
{
    ecs_entity_t first, second;
    if (id->index_expr) {
        if (flecs_script_eval_index_elem(v, node, id, index, &first)) {
            return -1;
        }
    } else if (flecs_script_eval_id_elem(v, node,
        id->first_expr ? &first_name : NULL, id->first_eval,
        id->first_symbol, id->first_sp, &first))
    {
        return -1;
    }

    if (!first) {
        flecs_script_eval_error(v, node,
            "unresolved identifier '%s'", id->first);
        return -1;
    }

    if (!id->second) {
        *out = id->flag | first;
        return 0;
    }

    if (flecs_script_eval_id_elem(v, node,
        id->second_expr ? &second_name : NULL, id->second_eval,
        id->second_symbol, id->second_sp, &second))
    {
        return -1;
    }

    if (!second) {
        flecs_script_eval_error(v, node,
            "unresolved identifier '%s'", id->second);
        return -1;
    }

    *out = id->flag | ecs_pair(first, second);
    return 0;
}

typedef struct flecs_script_id_args_t {
    char *first;
    char *second;
    int32_t index;
} flecs_script_id_args_t;

static int flecs_script_eval_id_args(
    ecs_script_eval_visitor_t *v,
    ecs_script_id_t *id,
    flecs_script_id_args_t *args)
{
    ecs_os_zeromem(args);
    if (id->first_expr &&
        flecs_script_eval_name(v, &id->first_expr, &args->first))
    {
        return -1;
    }

    if (id->second_expr &&
        flecs_script_eval_name(v, &id->second_expr, &args->second))
    {
        return -1;
    }

    if (id->index_expr) {
        ecs_value_t value = { .type = ecs_id(ecs_i32_t), .ptr = &args->index };
        return flecs_script_eval_expr(v, &id->index_expr, &value);
    }

    return 0;
}

static int flecs_script_eval_id(
    ecs_script_eval_visitor_t *v,
    void *node,
    ecs_script_id_t *id)
{
    if (!id->first_expr && !id->second_expr && !id->index_expr) {
        return flecs_script_eval_id_resolve(
            v, node, id, NULL, NULL, 0, &id->eval);
    }

    flecs_script_id_args_t args;
    int result = flecs_script_eval_id_args(v, id, &args);
    if (!result) {
        result = flecs_script_eval_id_resolve(v, node, id,
            args.first, args.second, args.index, &id->eval);
    }

    ecs_os_free(args.first);
    ecs_os_free(args.second);
    return result;
}

int flecs_script_eval_interface_id(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const ecs_script_id_t *id,
    ecs_id_t *out)
{
    ecs_entity_t tmpl;
    if (flecs_script_eval_id_elem(v, node, NULL, id->first_eval,
        id->first_symbol, id->first_sp, &tmpl))
    {
        return -1;
    }

    const char *expected = flecs_script_template_interface_error(
        v->world, tmpl, id->interface);
    if (!expected) {
        *out = id->flag | tmpl;
        return 0;
    }

    if (!tmpl) {
        flecs_script_eval_error(v, node,
            "template prop '%s' has no value: expected %s",
            id->first, expected);
    } else {
        flecs_script_eval_error(v, node,
            "'%s' passed to template prop '%s' is not %s",
            flecs_errstr(ecs_get_path(v->world, tmpl)), id->first, expected);
    }

    return -1;
}

ecs_expr_eval_desc_t flecs_script_expr_desc(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t type)
{
    return (ecs_expr_eval_desc_t){
        .name = v->base.script->pub.name,
        .vars = v->vars,
        .type = type,
        .runtime = v->r,
        .disable_dynamic_variable_binding = true,
        .script_visitor = v
    };
}

static void flecs_script_eval_scope_leave(
    ecs_script_eval_visitor_t *v,
    const flecs_script_scope_state_t *state)
{
    v->vars = ecs_script_vars_pop(v->vars);
    v->parent = state->parent;
    v->scope_slot = state->scope_slot;
}

typedef struct flecs_script_tree_ctx_t {
    bool non_fragmenting_parent;
    bool annotated;
} flecs_script_tree_ctx_t;

static int flecs_script_apply_tree_scope(
    ecs_script_scope_t *scope,
    void *ctx)
{
    const flecs_script_tree_ctx_t *tree = ctx;
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    for (int32_t i = 0; i < ecs_vec_count(&scope->stmts); i ++) {
        ecs_script_node_t *stmt = stmts[i];
        if (stmt->kind == EcsAstTemplate || stmt->kind == EcsAstFunction) {
            continue;
        }

        if (stmt->kind == EcsAstEntity) {
            ecs_script_entity_t *entity = (ecs_script_entity_t*)stmt;
            entity->non_fragmenting_parent = tree->non_fragmenting_parent;
            if (tree->annotated) {
                entity->tree_annot = true;
            }
        }

        if (stmt->kind == EcsAstScope) {
            flecs_script_apply_tree_scope((ecs_script_scope_t*)stmt, ctx);
        } else {
            flecs_script_visit_scopes(stmt, flecs_script_apply_tree_scope, ctx);
        }
    }

    return 0;
}

void flecs_script_apply_tree(
    ecs_script_entity_t *node,
    bool non_fragmenting_parent,
    bool annotated)
{
    flecs_script_tree_ctx_t ctx = {
        .non_fragmenting_parent = non_fragmenting_parent,
        .annotated = annotated
    };

    node->non_fragmenting_parent = non_fragmenting_parent;
    if (annotated) {
        node->tree_annot = true;
    }

    if (node->scope) {
        flecs_script_apply_tree_scope(node->scope, &ctx);
    }
}

void flecs_script_apply_tree_annot(
    ecs_script_annot_t *annot,
    ecs_script_entity_t *node)
{
    if (ecs_os_strcmp(annot->name, "tree")) {
        return;
    }

    if (!ecs_os_strcmp(annot->expr, "Parent")) {
        flecs_script_apply_tree(node, true, true);
    } else if (!ecs_os_strcmp(annot->expr, "ChildOf")) {
        flecs_script_apply_tree(node, false, true);
    }
}

int flecs_script_apply_annot(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    ecs_entity_t entity,
    ecs_script_annot_t *annot)
{
    ecs_entity_t e = entity;

    if (!ecs_os_strcmp(annot->name, "name")) {
        ecs_doc_set_name(v->world, e, annot->expr);
    } else
    if (!ecs_os_strcmp(annot->name, "brief")) {
        ecs_doc_set_brief(v->world, e, annot->expr);
    } else 
    if (!ecs_os_strcmp(annot->name, "detail")) {
        ecs_doc_set_detail(v->world, e, annot->expr);
    } else
    if (!ecs_os_strcmp(annot->name, "link")) {
        ecs_doc_set_link(v->world, e, annot->expr);
    } else
    if (!ecs_os_strcmp(annot->name, "color")) {
        ecs_doc_set_color(v->world, e, annot->expr);
    } else
    if (!ecs_os_strcmp(annot->name, "uuid")) {
        ecs_doc_set_uuid(v->world, e, annot->expr);
    } else
    if (!ecs_os_strcmp(annot->name, "tree")) {
        if (ecs_os_strcmp(annot->expr, "Parent") &&
            ecs_os_strcmp(annot->expr, "ChildOf"))
        {
            flecs_script_eval_error(v, annot, 
                "invalid value for tree annotation: '%s' (expected 'Parent' or 'ChildOf')",
                annot->expr);
            return -1;            
        }

        flecs_script_apply_tree_annot(annot, node);
    } else {
        flecs_script_eval_error(v, annot, "unknown annotation '%s'",
            annot->name);
        return -1;
    }
    
    return 0;
}

static void flecs_script_add_ids(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t entity,
    ecs_entity_t kind,
    const ecs_vec_t *ids,
    ecs_type_t set_ids)
{
    ecs_world_t *world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(v->world));
    ecs_stage_t *stage = world->stages[0];
    const ecs_stage_ensure_t *ensure_add = stage->ensure_add;
    ecs_stage_ensure_t ensure_add_type = { entity, set_ids };
    if (set_ids.count) {
        stage->ensure_add = &ensure_add_type;
    }

    if (kind) {
        ecs_add_id(v->world, entity, kind);
    } else {
        flecs_add_ids(v->world, entity, ecs_vec_first(ids), ecs_vec_count(ids));
    }

    stage->ensure_add = ensure_add;
}

void flecs_script_scope_add_ids(
    ecs_script_eval_visitor_t *v,
    const ecs_script_scope_t *scope)
{
    const flecs_script_entity_state_t *entity = v->entity;
    int32_t count = ecs_vec_count(&scope->components);
    if ((!v->force && !entity->created) || entity->eval == EcsVariable ||
        (entity->id_count > count && scope == entity->node->scope))
    {
        return;
    }

    for (int32_t i = 0; v->base.script->diff && i < count; i ++) {
        flecs_script_diff_pair(v, entity->eval,
            ecs_vec_get_t(&scope->components, ecs_id_t, i)[0]);
    }

    flecs_script_add_ids(v, entity->eval, 0, &scope->components, (ecs_type_t){
        ecs_vec_first(&scope->set_components),
        ecs_vec_count(&scope->set_components)
    });
}

static int flecs_script_self_template_check(
    ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_entity_t entity,
    const char *name)
{
    const EcsScript *tmpl = ecs_get(v->world, entity, EcsScript);
    if (tmpl && tmpl->template_) {
        flecs_script_eval_error(v, node,
            "cannot instantiate template '%s' on itself", name);
        return -1;
    }

    return 0;
}

static void flecs_script_child_order(
    const ecs_script_eval_visitor_t *v,
    ecs_entity_t parent,
    ecs_entity_t entity)
{
    if (!v->order || !parent || !entity ||
        !ecs_has_id(v->world, parent, EcsOrderedChildren))
    {
        return;
    }

    ecs_map_init_if(v->order, NULL);
    ecs_vec_t *children = ecs_map_ensure_alloc_t(v->order, ecs_vec_t, parent);
    ecs_vec_init_if_t(children, ecs_entity_t);
    ecs_vec_append_t(NULL, children, ecs_entity_t)[0] = entity;
}

int flecs_script_eval_entity_enter_w_name(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    const char *name,
    flecs_script_entity_state_t *state)
{
    *state = (flecs_script_entity_state_t){
        .node = node,
        .prev_entity = v->entity,
        .prev_is_with_scope = v->is_with_scope,
        .prev_template_entity = v->template_entity,
        .prev_force = v->force,
        .prev_for_row = v->for_row,
        .symbol = -1
    };

    if (v->entity && v->entity->eval_kind && !node->kind &&
        !ecs_vec_count(&node->scope->stmts) && ecs_has(
            v->world, v->entity->eval_kind, EcsScriptVisitor))
    {
        const char *parent_kind = v->entity->node->kind;
        flecs_script_eval_error(v, node,
            "invalid declaration for '%s', did you mean '%s %s(%s ...)'?",
                node->name ? node->name : "",
                parent_kind ? parent_kind : "struct",
                v->entity->node->name,
                node->name ? node->name : "");
        return -1;
    }

    if (node->kind) {
        state->eval_kind = node->eval_kind;
        if (node->kind_symbol != -1) {
            state->eval_kind = flecs_script_symbol_entity(
                v, node->kind_symbol);
        } else if (node->kind_sp != -1) {
            ecs_script_var_t *var = ecs_script_vars_from_sp(
                v->vars, node->kind_sp);
            if (var && var->value.ptr &&
                var->value.type == ecs_id(ecs_entity_t))
            {
                state->eval_kind = *(ecs_entity_t*)var->value.ptr;
            }
        }

        if (!state->eval_kind) {
            flecs_script_eval_error(v, node,
                "unresolved identifier '%s'", node->kind);
            return -1;
        }
    }

    uint64_t for_key = 0;
    ecs_script_for_entry_t *for_entry = NULL;
    ecs_entity_t prev = 0;
    if (node->symbol != -1) {
        ecs_script_symbol_slot_t *slot = flecs_script_symbol_slot(
            v, node->symbol);
        const ecs_record_t *r = flecs_entities_try(v->world, slot->entity);
        const ecs_table_t *table = r ? r->table : NULL;
        state->symbol = flecs_script_symbol_runtime_slot(v, node->symbol);
        state->eval = table && v->parent == (table->flags & EcsTableHasParent
            ? ((const EcsParent*)ecs_table_get_column(table,
                table->component_map[ecs_id(EcsParent)] - 1,
                ECS_RECORD_TO_ROW(r->row)))->value
            : ecs_get_parent(v->world, slot->entity)) ? slot->entity : 0;
        state->known = state->eval && table->id == slot->table_id &&
            !node->name_expr;
        if (state->known && !v->force && !state->eval_kind) {
            goto checked;
        }
    } else if (node->eval && ecs_is_alive(v->world, node->eval)) {
        state->eval = node->eval;
    }

    if (!node->name_expr) {
        name = node->name;
    } else if (!name) {
        flecs_script_eval_error(v, node, "failed to evaluate entity name");
        return -1;
    } else {
        prev = state->eval;
        state->eval = 0;
    }

    if (!state->eval) {
        if (!name && v->for_slot) {
            for_key = flecs_script_for_slot_key(v, v->for_row, node);
            for_entry = flecs_script_for_slot_find(v, &for_key);
            state->eval = for_entry ? for_entry->entity : 0;
        } else if ((v->for_slot || node->name_expr) && !v->force) {
            state->eval = ecs_lookup_path_w_sep(
                v->world, v->parent, name, NULL, NULL, false);
        }
        if (!state->eval) {
            state->eval = flecs_script_create_entity(v, name, state);
            state->created = true;
            if (!state->eval) {
                return -1;
            }
        }
    }

    if (prev && prev != state->eval && ecs_is_alive(v->world, prev) &&
        flecs_script_owns_entity(v, prev))
    {
        ecs_delete(v->world, prev);
    }

    ecs_entity_t e = state->eval;
    uint64_t table_id = 0;
    if (e && !state->id_count && ecs_is_alive(v->world, e)) {
        const EcsType *type = ecs_get(v->world, e, EcsType);
        if (type && !flecs_script_owns_type(v, e, type)) {
            flecs_script_eval_error(v, node, "'%s' is part of a type defined "
                "by another script", flecs_errstr(ecs_get_path(v->world, e)));
            return -1;
        }

        state->owned_by_other = flecs_script_owned_by_other(v, e);
        if (state->owned_by_other && (state->eval_kind ||
            ecs_vec_count(&v->r->annot) ||
            ecs_vec_count(&node->scope->components) ||
            ecs_vec_count(&v->r->with)))
        {
            flecs_script_eval_error(v, node, "cannot modify '%s': entity is "
                "owned by another script",
                    flecs_errstr(ecs_get_path(v->world, e)));
            return -1;
        }

        if (!type && !state->owned_by_other) {
            table_id = ecs_get_table(v->world, e)->id;
        }
    }

    if (!state->created && !node->name_expr && v->force &&
        flecs_script_apply_with(v, state->eval))
    {
        return -1;
    }

    if (node->symbol != -1) {
        flecs_script_symbol_set(v, node->symbol, state->eval);
        flecs_script_symbol_slot(v, node->symbol)->table_id = table_id;
    }

    if (v->body_template && !state->id_count && (state->created || v->force)) {
        if (flecs_script_invalid(v, node,
            flecs_validate_delete(v->world, state->eval)))
        {
            return -1;
        }

        ecs_add_pair(
            v->world, state->eval, EcsScriptTemplate, v->body_template);
    }

checked:
    if (v->for_slot &&
        (state->id_count || flecs_script_owns_entity(v, state->eval)) &&
        (for_key || ecs_get_name(v->world, state->eval)))
    {
        state->for_entry = flecs_script_for_slot_track(
            v, for_entry, state->eval, for_key);
    } else if (v->entity && v->entity->for_entry) {
        v->entity->for_entry->parent = EcsWildcard;
    }

    flecs_script_child_order(v, v->parent, state->eval);
    v->entity = state;

    if (state->eval_kind && flecs_script_eval_force(
        v, &node->node, state->created || v->force))
    {
        if (state->eval_kind == state->eval && flecs_script_self_template_check(
            v, node, state->eval_kind, node->kind))
        {
            goto error;
        }

        /* Like functions, types cannot be created in flecs.core */
        if (node->is_type && flecs_entity_is_builtin(v->world, state->eval)) {
            flecs_script_eval_error(v, node,
                "cannot declare builtin entity '%s' as type",
                    flecs_errstr(ecs_get_path(v->world, state->eval)));
            goto error;
        }

        if (flecs_script_invalid(v, node, flecs_validate_add(
            v->world, state->eval, state->eval_kind)))
        {
            goto error;
        }

        if (node->is_type &&
            !ecs_has_id(v->world, state->eval, state->eval_kind) &&
            flecs_script_invalid(v, node,
                flecs_validate_redefine(v->world, state->eval)))
        {
            goto error;
        }

        flecs_script_add_ids(v, state->eval, state->eval_kind, NULL,
            (ecs_type_t){ &state->eval_kind, node->kind_w_expr });
    }

    int32_t i, count = ecs_vec_count(&v->r->annot);
    if (count) {
        ecs_script_annot_t **annots = ecs_vec_first(&v->r->annot);
        for (i = 0; i < count ; i ++) {
            if (flecs_script_apply_annot(v, node, state->eval, annots[i])) {
                goto error;
            }
        }

        ecs_vec_clear(&v->r->annot);
    }

    if (node->is_for_row) {
        v->for_row = v->for_slot;
    }

    v->is_with_scope = false;
    v->template_entity = 0;
    v->force = v->for_slot
        ? state->created || state->prev_force
        : flecs_script_eval_force(v, &node->node, state->prev_force);

    return 0;
error:
    v->entity = state->prev_entity;
    v->force = state->prev_force;
    return -1;
}

int flecs_script_eval_entity_enter(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    flecs_script_entity_state_t *state)
{
    ecs_strbuf_t name;
    flecs_strbuf_init(&name);
    if (node->name_expr) {
        if (flecs_script_eval_expr_to_buf(v, node->name_expr, &name)) {
            return -1;
        }

        if (name.content) {
            ecs_strbuf_appendch(&name, '\0');
        }
    }

    int result = flecs_script_eval_entity_enter_w_name(
        v, node, name.content, state);
    ecs_strbuf_reset(&name);
    return result;
}

int flecs_script_eval_entity_leave(
    ecs_script_eval_visitor_t *v,
    flecs_script_entity_state_t *state,
    bool completed)
{
    ecs_script_entity_t *node = state->node;
    int result = 0;

    v->template_entity = state->prev_template_entity;
    v->is_with_scope = state->prev_is_with_scope;
    v->force = state->prev_force;
    v->for_row = state->prev_for_row;

    if (completed && node->is_static && state->for_entry) {
        state->for_entry->end = v->for_slot->tail;
    }

    if (state->eval_kind && !node->kind_w_expr &&
        ecs_is_alive(v->world, state->eval))
    {
        /* The scope of a new type can put the type in use before the type is
         * registered, which is validated at entity enter. */
        if (node->is_type && !ecs_has(v->world, state->eval, EcsType)) {
            result = flecs_script_invalid(v, node,
                flecs_validate_redefine(v->world, state->eval));
            if (!result && (ecs_id_in_use(v->world, state->eval) ||
                ecs_id_in_use(v->world, ecs_pair(state->eval, EcsWildcard))))
            {
                flecs_script_eval_error(v, node, "cannot declare '%s' as type: "
                    "entity is already in use", node->name);
                result = -1;
            }
        }
        if (!result && ecs_get_type_info(v->world, state->eval_kind) != NULL &&
            ecs_has_id(v->world, state->eval, state->eval_kind))
        {
            ecs_modified_id(v->world, state->eval, state->eval_kind);
        }
    }

    v->entity = state->prev_entity;
    return result;
}

ecs_entity_t flecs_script_get_src(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id)
{
    if (entity == EcsVariable) {
        if (ECS_IS_PAIR(id)) {
            return ecs_pair_first(world, id);
        } else {
            return id & ECS_COMPONENT_MASK;
        }
    }

    return entity;
}

bool flecs_script_component_known(
    const ecs_script_eval_visitor_t *v,
    int32_t component_slot,
    ecs_id_t id)
{
    if (!v->entity || !v->entity->known || component_slot < 0 ||
        component_slot >= ecs_vec_count(&v->state->component_slots))
    {
        return false;
    }

    const ecs_script_component_slot_t *slot = ecs_vec_get_t(
        &v->state->component_slots, ecs_script_component_slot_t, component_slot);
    const ecs_record_t *r = flecs_entities_try(v->world, v->entity->eval);
    return slot->table_id && r && r->table && r->table->id == slot->table_id &&
        slot->component == id && slot->entity_slot == v->entity->symbol;
}

void flecs_script_track_component(
    ecs_script_eval_visitor_t *v,
    int32_t component_slot,
    ecs_id_t component)
{
    if (v->entity && v->entity->for_entry) {
        flecs_script_for_track_component(v->entity->for_entry, component);
        return;
    }

    if (!v->entity || v->entity->symbol < 0 ||
        component_slot < 0 ||
        component_slot >= ecs_vec_count(&v->state->component_slots))
    {
        return;
    }

    int32_t entity_slot = v->entity->symbol;
    ecs_script_component_slot_t *slot = ecs_vec_get_t(
        &v->state->component_slots, ecs_script_component_slot_t, component_slot);
    if (slot->component &&
        (slot->component != component ||
         slot->entity_slot != entity_slot))
    {
        ecs_entity_t src = flecs_script_state_component_src(
            v->world, v->state, slot);
        if (src && ecs_is_alive(v->world, src)) {
            ecs_remove_id(v->world, src, slot->component);
        }
    }

    slot->entity_slot = entity_slot;
    slot->component = component;
    slot->scope_slot = v->scope_slot;
    slot->table_id = 0;
    if (v->entity->known && !flecs_validate_set_value_checked(component)) {
        const ecs_record_t *r = flecs_entities_try(v->world, v->entity->eval);
        if (r && r->table && ecs_table_get_column_index(
            v->world, r->table, component) != -1)
        {
            slot->table_id = r->table->id;
        }
    }
}

static int flecs_script_set_template_ref(
    ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_entity_t src,
    ecs_id_t id)
{
    const ecs_type_info_t *ti = flecs_script_get_type_info(v, node, id);
    if (!ti) {
        return -1;
    }

    void *value = flecs_stack_alloc(&v->r->stack, ti->size, ti->alignment);
    int result = flecs_script_value_init(v, ti, NULL, 0, true, value);
    if (!result) {
        ecs_set_id(v->world, src, id, flecs_itosize(ti->size), value);
    }

    flecs_type_info_dtor(value, 1, ti);
    flecs_stack_free(value, ti->size);
    return result;
}

static int flecs_script_eval_struct_base(
    ecs_script_eval_visitor_t *v,
    const ecs_script_tag_t *node,
    ecs_id_t id)
{
    const char *name = v->entity->node->name;
    ecs_entity_t base = ecs_pair_second(v->world, id);
    if (!ecs_has(v->world, base, EcsStruct)) {
        flecs_script_eval_error(v, node,
            "base '%s' of struct '%s' is not a struct type",
            node->id.second, name);
        return -1;
    }

    if (base == v->entity->eval) {
        flecs_script_eval_error(v, node,
            "struct '%s' cannot inherit from itself", name);
        return -1;
    }

    if (flecs_struct_is_derived_from(v->world, base, v->entity->eval)) {
        flecs_script_eval_error(v, node,
            "inheritance cycle between struct '%s' and base '%s'",
            name, node->id.second);
        return -1;
    }

    int32_t i = 0;
    ecs_entity_t existing;
    while ((existing = ecs_get_target(
        v->world, v->entity->eval, EcsIsA, i ++)))
    {
        if (existing != base && ecs_has(v->world, existing, EcsStruct)) {
            flecs_script_eval_error(v, node,
                "struct '%s' cannot have multiple base types", name);
            return -1;
        }
    }

    return 0;
}

static int flecs_script_add_component(
    ecs_script_eval_visitor_t *v,
    const void *node,
    int32_t component_slot,
    ecs_id_t id,
    bool from_ref)
{
    ecs_entity_t src = flecs_script_get_src(v->world, v->entity->eval, id);
    if (flecs_script_invalid(v, node, flecs_validate_add(v->world, src, id))) {
        return -1;
    }

    flecs_script_diff_pair(v, src, id);
    if (!from_ref) {
        ecs_add_id(v->world, src, id);
    } else if (flecs_script_set_template_ref(v, node, src, id)) {
        return -1;
    }

    flecs_script_track_component(v, component_slot, id);
    return 0;
}

int flecs_script_eval_tag_id(
    ecs_script_eval_visitor_t *v,
    const ecs_script_tag_t *node,
    ecs_id_t id)
{
    if (node->id.interface && id && !ECS_IS_PAIR(id) &&
        !ecs_is_alive(v->world, id))
    {
        flecs_script_eval_interface_id(v, node, &node->id, &id);
        return -1;
    }

    ecs_assert(v->entity != NULL, ECS_INTERNAL_ERROR, NULL);

    if (flecs_script_eval_owner_check(v, node, id)) {
        return -1;
    }

    if (v->entity->eval_kind == ecs_id(EcsStruct) && ECS_IS_PAIR(id) &&
        ECS_PAIR_FIRST(id) == EcsIsA &&
        flecs_script_eval_struct_base(v, node, id))
    {
        return -1;
    }

    return flecs_script_add_component(v, node, node->component_slot, id,
        node->id.interface && v->id_ref && v->id_ref->ptr);
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_tag(
    ecs_script_eval_visitor_t *v,
    ecs_script_tag_t *node)
{
    if (flecs_script_eval_id(v, node, &node->id)) {
        return -1;
    }

    return flecs_script_eval_tag_id(v, node, node->id.eval);
}

int flecs_script_eval_component_check(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id)
{
    ecs_assert(v->entity != NULL, ECS_INTERNAL_ERROR, NULL);
    if (flecs_script_get_src(v->world, v->entity->eval, id) == id) {
        return flecs_script_self_template_check(v, node, id, node->id.first);
    }

    return 0;
}

static bool flecs_script_component_released(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t src,
    ecs_id_t component,
    int32_t end)
{
    const ecs_vec_t *slots = &v->state->component_slots;
    int32_t i = end, n = ecs_vec_count(slots);
    bool found = false, active = false;
    for (; n && !active; n --) {
        i = (i ? i : ecs_vec_count(slots)) - 1;
        const ecs_script_component_slot_t *slot = ecs_vec_get_t(
            slots, ecs_script_component_slot_t, i);
        if (slot->component == component && src ==
            flecs_script_state_component_src(v->world, v->state, slot))
        {
            active = flecs_script_scope_visited(v, slot->scope_slot);
            found = true;
        }
    }

    return found && !active;
}

int flecs_script_eval_partial_check(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id,
    bool check_released)
{
    ecs_entity_t src = flecs_script_get_src(v->world, v->entity->eval, id);
    if (!ecs_has_id(v->world, src, id) ||
        (check_released && flecs_script_component_released(
            v, src, id, ~node->component_slot)))
    {
        flecs_script_eval_error(v, node,
            "cannot assign to '%s': entity does not have component",
            flecs_errstr(ecs_id_str(v->world, id)));
        return -1;
    }

    return 0;
}

int flecs_script_eval_component_visit(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id,
    const EcsScriptVisitor *visitor)
{
    ecs_assert(v->entity != NULL, ECS_INTERNAL_ERROR, NULL);
    if (v->entity->eval == EcsVariable) {
        flecs_script_eval_error(v, node,
            "cannot use '%s' in singleton scope", node->id.first);
        return -1;
    }

    if (node->expr && node->expr->kind != EcsExprInitializer &&
        node->expr->kind != EcsExprEmptyInitializer)
    {
        flecs_script_eval_error(v, node,
            "expected initializer for '%s'", node->id.first);
        return -1;
    }

    if (flecs_script_eval_owner_check(v, node, id)) {
        return -1;
    }

    if (v->entity->for_entry) {
        v->entity->for_entry->parent = EcsWildcard;
    }

    ecs_script_visitor_ctx_t ctx = {
        .world = v->world,
        .entity = v->entity->eval,
        .kind = id,
        .initializer = (ecs_expr_initializer_t*)node->expr,
        .eval = v,
        .ctx = visitor->ctx
    };

    if (!visitor->visit) {
        flecs_script_eval_error(v, node,
            "'%s' has a ScriptVisitor without visit callback", node->id.first);
        return -1;
    }

    return visitor->visit(&ctx);
}

int flecs_script_eval_component_add(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id)
{
    return flecs_script_eval_owner_check(v, node, id) ||
        flecs_script_add_component(
            v, node, node->component_slot, id, node->id.interface) ? -1 : 0;
}

int flecs_script_set_component(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_entity_t src,
    ecs_id_t id,
    const ecs_type_info_t *ti,
    void *value,
    bool *moved)
{
    ecs_world_t *world = v->world;
    bool known = flecs_script_component_known(v, node->component_slot, id);
    if (!known && flecs_script_invalid(v, node,
        flecs_validate_set(world, src, id, value)))
    {
        return -1;
    }

    if (!flecs_script_diff_write(v, src, id, ti, value, node)) {
        ecs_stage_t *stage = flecs_stage_from_world(&world);
        flecs_commands_begin(world, stage);
        flecs_set_id_move(
            world, src, id, flecs_itosize(ti->size), value, EcsCmdSet);
        flecs_commands_end(world, stage);
        *moved = true;
    }

    if (!known) {
        flecs_script_track_component(v, node->component_slot, id);
    }

    return 0;
}

static int flecs_script_eval_component(
    ecs_script_eval_visitor_t *v,
    ecs_script_component_t *node)
{
    if (node->id.interface && !node->id.index_expr) {
        if (flecs_script_eval_interface_id(
            v, node, &node->id, &node->id.eval))
        {
            return -1;
        }
    } else if (flecs_script_eval_id(v, node, &node->id)) {
        return -1;
    }

    if (!node->id.second) {
        const EcsScriptVisitor *visitor = ecs_get(
            v->world, node->id.eval, EcsScriptVisitor);
        if (visitor) {
            return flecs_script_eval_component_visit(
                v, node, node->id.eval, visitor);
        }
    }

    if (flecs_script_eval_component_check(v, node, node->id.eval)) {
        return -1;
    }

    if (node->is_partial &&
        flecs_script_eval_partial_check(v, node, node->id.eval,
            v->dirty && v->visit > 1))
    {
        return -1;
    }

    if (node->expr && !flecs_script_component_known(
            v, node->component_slot, node->id.eval) &&
        flecs_script_eval_owner_check(v, node, node->id.eval))
    {
        return -1;
    }

    ecs_entity_t src = flecs_script_get_src(
        v->world, v->entity->eval, node->id.eval);

    if (node->expr) {
        const ecs_type_info_t *ti = flecs_script_get_type_info(
            v, node, node->id.eval);
        if (!ti) {
            return -1;
        }

        /* Evaluate into temporary storage. Evaluating the expression can move
         * the entity, which would invalidate a pointer into the component
         * storage while members are still being assigned. */
        ecs_value_t value = {
            .ptr = flecs_stack_alloc(&v->r->stack, ti->size, ti->alignment),
            .type = ti->component
        };

        /* For full assignments, assign entire value including members not set
         * by expression. This prevents uninitialized or unexpected values. For
         * partial assignments, members not set by the expression keep the
         * existing component value. */
        bool moved = false;
        int result = flecs_script_value_init(v, ti, node->is_partial
                    ? ecs_get_id(v->world, src, node->id.eval) : NULL,
                node->set_prop_count, node->id.interface != 0, value.ptr) ||
            flecs_script_eval_expr(v, &node->expr, &value) ||
            flecs_script_set_component(
                v, node, src, node->id.eval, ti, value.ptr, &moved);
        if (!moved) {
            flecs_type_info_dtor(value.ptr, 1, ti);
        }

        flecs_stack_free(value.ptr, ti->size);
        return result ? -1 : 0;
    }

    return flecs_script_eval_component_add(v, node, node->id.eval);
}

int flecs_script_eval_with_tag_id(
    ecs_script_eval_visitor_t *v,
    const ecs_script_tag_t *node,
    ecs_id_t id)
{
    if (flecs_script_invalid(v, node, flecs_validate_id(v->world, id))) {
        return -1;
    }

    if (node->id.interface && v->id_ref && v->id_ref->ptr) {
        const ecs_type_info_t *ti = flecs_script_get_type_info(v, node, id);
        if (!ti) {
            return -1;
        }

        ecs_value_t *value = flecs_script_with_append(v, ti);
        value->type = id;
        value->ptr = flecs_stack_alloc(&v->r->stack, ti->size, ti->alignment);
        return flecs_script_value_init(v, ti, NULL, 0, true, value->ptr);
    }

    ecs_value_t *value = flecs_script_with_append(v, NULL);
    value->type = id;
    value->ptr = NULL;
    return 0;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_with_tag(
    ecs_script_eval_visitor_t *v,
    ecs_script_tag_t *node)
{
    if (flecs_script_eval_id(v, node, &node->id)) {
        return -1;
    }

    return flecs_script_eval_with_tag_id(v, node, node->id.eval);
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_with_component(
    ecs_script_eval_visitor_t *v,
    ecs_script_component_t *node)
{
    if (flecs_script_eval_id(v, node, &node->id)) {
        return -1;
    }

    const ecs_type_info_t *ti = flecs_script_get_type_info(
        v, node, node->id.eval);
    if (!ti) {
        return -1;
    }

    ecs_value_t *value = flecs_script_with_append(v, ti);
    value->ptr = flecs_stack_alloc(&v->r->stack, ti->size, ti->alignment);
    value->type = ti->component; // Expression parser needs actual type
    if (flecs_script_value_init(v, ti, NULL, 0,
            node->id.interface != 0, value->ptr) ||
        flecs_script_eval_expr(v, &node->expr, value))
    {
        return -1;
    }

    value->type = node->id.eval; // Restore so we're adding actual id
    return 0;
}

int flecs_script_eval_with_enter(
    ecs_script_eval_visitor_t *v,
    ecs_script_with_t *node,
    flecs_script_with_state_t *state)
{
    state->with_count = ecs_vec_count(&v->r->with);
    state->cursor = flecs_stack_get_cursor(&v->r->stack);
    state->is_with_scope = v->is_with_scope;
    state->force = v->force;

    ecs_script_node_t *outer = v->base.node;
    ecs_script_node_t **nodes = ecs_vec_first(&node->expressions->stmts);
    int32_t i, count = ecs_vec_count(&node->expressions->stmts);
    int result = 0;
    for (i = 0; i < count && !result; i ++) {
        v->base.node = nodes[i];
        result = flecs_script_eval_node(&v->base, nodes[i]);
    }

    v->base.node = outer;
    if (result) {
        flecs_script_eval_with_leave(v, state);
        return -1;
    }

    v->is_with_scope = true;
    v->force = flecs_script_eval_force(v, &node->node, state->force);

    return 0;
}

void flecs_script_eval_with_leave(
    ecs_script_eval_visitor_t *v,
    const flecs_script_with_state_t *state)
{
    v->is_with_scope = state->is_with_scope;
    v->force = state->force;
    flecs_script_with_set_count(v, state->with_count);
    flecs_stack_restore_cursor(&v->r->stack, state->cursor);
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_using(
    ecs_script_eval_visitor_t *v,
    ecs_script_using_t *node)
{
    ecs_allocator_t *a = v->r->allocator;
    int32_t len = ecs_os_strlen(node->name);
    bool wildcard = len > 2 && !ecs_os_strcmp(&node->name[len - 2], ".*");
    ecs_entity_t from = node->eval;
    ecs_assert(from != 0, ECS_INTERNAL_ERROR, NULL);

    if (wildcard) {
        ecs_iter_t it = ecs_children(v->world, from);
        while (ecs_children_next(&it)) {
            int32_t i, count = it.count;
            for (i = 0; i < count; i ++) {
                ecs_vec_append_t(
                    a, &v->r->using, ecs_entity_t)[0] = it.entities[i];
            }
        }
    } else {
        ecs_vec_append_t(a, &v->r->using, ecs_entity_t)[0] = from;
    }

    return 0;
}

static int flecs_script_eval_module(
    ecs_script_eval_visitor_t *v,
    ecs_script_module_t *node)
{
    if (!ecs_is_alive(v->world, node->eval)) {
        flecs_script_eval_error(v, node, "module '%s' was deleted", node->name);
        return -1;
    }
    v->module = node->eval;
    v->parent = node->eval;
    return 0;
}

ecs_script_computed_t* flecs_script_computed_get(
    ecs_script_eval_visitor_t *v,
    const ecs_script_var_node_t *node)
{
    if (!node->computed ||
        node->computed > ecs_vec_count(&v->state->computed))
    {
        return NULL;
    }

    return ecs_vec_get_t(&v->state->computed,
        ecs_script_computed_t, node->computed - 1);
}

bool flecs_script_value_equals(
    const ecs_type_info_t *ti,
    const void *a,
    const void *b)
{
    if (!flecs_hooks_illegal(ti, ECS_TYPE_HOOK_EQUALS_ILLEGAL)) {
        return flecs_type_info_equals(a, b, ti);
    }

    if (!ti->hooks.ctor && !ti->hooks.copy && !ti->hooks.move &&
        !ti->hooks.dtor)
    {
        return !ecs_os_memcmp(a, b, ti->size);
    }

    return false;
}

void flecs_script_computed_store(
    ecs_script_eval_visitor_t *v,
    ecs_script_computed_t *slot,
    int32_t index,
    const ecs_type_info_t *ti,
    const void *value)
{
    bool changed = !slot->valid || slot->value.type != ti->component ||
        !flecs_script_value_equals(ti, slot->value.ptr, value);
    if (changed) {
        slot->world = v->world;
        if (slot->value.type == ti->component) {
            flecs_type_info_copy(slot->value.ptr, value, 1, ti);
        } else {
            ecs_value_set(v->world, &slot->value, ti->component, value);
        }

        ecs_vec_get_t(&v->state->changed, uint64_t, index / 64)[0] |=
            UINT64_C(1) << (index % 64);
    }

    slot->valid = true;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_var_error(
    ecs_script_eval_visitor_t *v,
    const ecs_script_var_node_t *node,
    const ecs_type_info_t *ti)
{
    if (!ti) {
        flecs_script_eval_error(v, node,
            "invalid type %s for variable '%s'",
            flecs_errstr(ecs_get_path(v->world, node->eval_type)), node->name);
    } else {
        flecs_script_eval_error(v, node,
            "failed to evaluate expression for %s variable '%s'",
            node->node.kind == EcsAstExportMut ? "mut" : "const", node->name);
    }

    return -1;
}

int flecs_script_eval_const(
    ecs_script_eval_visitor_t *v,
    const ecs_script_var_node_t *node,
    bool run)
{
    ecs_script_computed_t *slot = flecs_script_computed_get(v, node);
    const ecs_type_info_t *ti = ecs_get_type_info(v->world, node->eval_type);
    const void *value = slot && slot->valid && !run ? slot->value.ptr : NULL;
    if (!value && ti) {
        flecs_script_tmp_t tmp;
        bool number = slot && node->expr->is_number;
        value = number
            ? flecs_script_eval_number(v, node->expr, &tmp.number)
            : flecs_script_tmp_eval(v, node->expr, ti, slot != NULL, &tmp);
        if (value && slot) {
            flecs_script_computed_store(v, slot, node->computed - 1, ti, value);
            value = slot->value.ptr;
        }

        if (!number && (slot || !value)) {
            flecs_script_tmp_fini(v, &tmp);
        }
    }

    if (!value) {
        return flecs_script_eval_var_error(v, node, ti);
    }

    /* Declare variable. The type visitor has already resolved the variable sp
     * in all expressions that use it, so we don't need to create the variable
     * with a name. */
    flecs_script_const_declare(v, ti, node->eval_type,
        ECS_CONST_CAST(void*, value), !slot);
    return 0;
}

int flecs_script_eval_export(
    ecs_script_eval_visitor_t *v,
    ecs_script_var_node_t *node)
{
    ecs_entity_t type = node->eval_type;
    ecs_assert(type != 0, ECS_INTERNAL_ERROR, NULL);

    const ecs_type_info_t *ti = ecs_get_type_info(v->world, type);
    flecs_script_tmp_t tmp = { .sp = v->expr_stack->sp };
    void *value = !ti ? NULL
        : flecs_script_tmp_eval(v, node->expr, ti, false, &tmp);
    if (!value) {
        flecs_script_tmp_fini(v, &tmp);
        return flecs_script_eval_var_error(v, node, ti);
    }

    ecs_entity_t const_var = flecs_script_diff_mut(v, node);
    if (!const_var) {
        const_var = node->node.kind == EcsAstExportMut
            ? ecs_mut_var(v->world, {
                .parent = v->parent,
                .name = node->name,
                .type = type,
                .value = value
            })
            : ecs_const_var(v->world, {
                .parent = v->parent,
                .name = node->name,
                .type = type,
                .value = value
            });
    }

    flecs_script_tmp_fini(v, &tmp);
    if (!const_var) {
        flecs_script_eval_error(v, node,
            "failed to create exported %s variable '%s'",
            node->node.kind == EcsAstExportMut ? "mut" : "const", node->name);
        return -1;
    }

    if (v->script_tag) {
        ecs_add_id(v->world, const_var, v->script_tag);
    }

    if (node->symbol != -1) {
        flecs_script_symbol_set(v, node->symbol, const_var);
    }

    return 0;
}

int flecs_script_eval_pair_elem(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const char *const *name,
    const char *str,
    ecs_entity_t eval,
    int32_t symbol,
    int32_t sp,
    ecs_entity_t *out)
{
    if (flecs_script_eval_id_elem(v, node, name, eval, symbol, sp, out)) {
        return -1;
    }

    if (*out) {
        return 0;
    }

    if (symbol == -1) {
        flecs_script_eval_error(v, node, "unresolved identifier '%s'", str);
        return -1;
    }

    *out = flecs_script_create_entity(v, str, NULL);
    if (!*out) {
        return -1;
    }

    flecs_script_symbol_set(v, symbol, *out);
    return 0;
}

void flecs_script_eval_pair_scope_leave(
    ecs_script_eval_visitor_t *v,
    const flecs_script_pair_scope_state_t *state)
{
    if (state->second) {
        ecs_value_t *value = &ecs_vec_get_t(
            &v->r->with, ecs_script_with_value_t,
            v->with_relationship_sp)->value;
        value->type = ecs_pair(v->with_relationship, state->second);
    } else {
        flecs_script_with_set_count(v, v->with_relationship_sp);
    }

    v->with_relationship = state->with_relationship;
    v->with_relationship_sp = state->with_relationship_sp;
    v->force = state->force;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_annot(
    ecs_script_eval_visitor_t *v,
    ecs_script_annot_t *node)
{
    ecs_vec_append_t(v->r->allocator, &v->r->annot,
        ecs_script_annot_t*)[0] = node;
    return 0;
}

void flecs_script_user_function_bind(
    ecs_script_eval_visitor_t *v,
    const ecs_script_user_function_t *uf,
    int32_t argc,
    const ecs_value_t *argv)
{
    ecs_allocator_t *a = v->r->allocator;
    int32_t i, count = ecs_vec_count(&uf->using);
    ecs_entity_t *using = ecs_vec_first(&uf->using);
    for (i = 0; i < count; i ++) {
        ecs_vec_append_t(a, &v->r->using, ecs_entity_t)[0] = using[i];
    }

    v->vars = flecs_script_vars_push(
        v->vars, &v->r->stack, a, uf->node->body->var_count);

    count = ecs_vec_count(&uf->node->params);
    for (i = 0; i < argc && i < count; i ++) {
        const ecs_type_info_t *ti = ecs_get_type_info(v->world, argv[i].type);
        ecs_script_var_t *var = ecs_script_vars_declare(v->vars, NULL);
        var->value.type = argv[i].type;
        var->type_info = ti;

        if (ti) {
            var->value.ptr = flecs_stack_calloc(
                &v->r->stack, ti->size, ti->alignment);
            flecs_type_info_ctor(var->value.ptr, 1, ti);
            ecs_ptr_copy_w_type_info(v->world, ti, var->value.ptr, argv[i].ptr);
            var->owned = true;
        } else {
            var->value.ptr = argv[i].ptr;
            var->owned = false;
        }
    }
}

static int flecs_script_function_eval(
    const ecs_script_eval_desc_t *desc,
    const ecs_script_user_function_t *uf,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_script_eval_visitor_t v;
    flecs_script_eval_visit_init(flecs_script_impl(uf->script), &v, desc);
    flecs_script_user_function_bind(&v, uf, argc, argv);
    v.fn_result = result;

    int rc = 0;
    ecs_script_scope_t *body = uf->node->body;
    int32_t i, count = ecs_vec_count(&body->stmts);
    ecs_script_node_t **stmts = ecs_vec_first(&body->stmts);
    for (i = 0; i < count && !rc; i ++) {
        rc = flecs_script_eval_node(&v.base, stmts[i]);
    }

    v.vars = ecs_script_vars_pop(v.vars);
    flecs_script_eval_visit_fini(&v, desc);
    return rc;
}

static int flecs_script_function_run(
    const ecs_script_eval_desc_t *desc,
    const ecs_script_user_function_t *uf,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_script_runner_t runner;
    flecs_script_eval_visit_init(flecs_script_impl(uf->script), &runner.v, desc);
    flecs_script_user_function_bind(&runner.v, uf, argc, argv);
    runner.v.force = true;
    runner.v.fn_result = result;
    flecs_script_runner_init(&runner);

    int rc = flecs_script_runner_run_scope(
        &runner, uf->node->body) == FlecsScriptRunDone ? 0 : -1;

    runner.v.vars = ecs_script_vars_pop(runner.v.vars);
    flecs_script_runner_fini(&runner, desc);
    return rc;
}

void flecs_script_user_function_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_world_t *world = ctx->world;
    ecs_world_t *real_world = world;
    flecs_stage_from_world(&real_world);

    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    const EcsScriptFunction *fcomp = ecs_is_alive(real_world, ctx->function)
        ? ecs_get(real_world, ctx->function, EcsScriptFunction) : NULL;
    if (!fcomp || !fcomp->binding_ctx) {
        ecs_err("script function entity is missing binding context");
        runtime->error = true;
        return;
    }

    ecs_script_user_function_t *uf = fcomp->binding_ctx;
    ecs_script_function_node_t *node = uf->node;
    if (runtime->fn_depth >= FLECS_SCRIPT_FN_DEPTH_MAX) {
        ecs_err("too many nested calls to function '%s', "
            "does the function call itself?", node->name);
        runtime->error = true;
        return;
    }

    const ecs_function_ctx_t *prev = runtime->caller;
    runtime->caller = ctx;
    runtime->fn_depth ++;

    ecs_script_eval_desc_t desc = {
        .runtime = flecs_script_runtime_acquire_call(runtime)
    };

    ecs_script_impl_t *impl = flecs_script_impl(uf->script);
    int rc;
    if (impl->ir_enabled && impl->compiled) {
        rc = flecs_script_ir_call_function(&desc, uf, argc, argv, result);
    } else if (node->is_simple) {
        rc = flecs_script_function_eval(&desc, uf, argc, argv, result);
    } else {
        rc = flecs_script_function_run(&desc, uf, argc, argv, result);
    }

    flecs_script_runtime_release_call(runtime, desc.runtime);
    if (rc) {
        runtime->error = true;
    }

    runtime->fn_depth --;
    runtime->caller = prev;
}

void flecs_script_user_function_ctx_free(
    void *ctx)
{
    ecs_script_user_function_t *uf = ctx;
    if (uf->script) {
        ecs_script_free(uf->script);
    }

    ecs_vec_fini_t(NULL, &uf->refs, ecs_script_ref_t);
    ecs_vec_fini_t(NULL, &uf->using, ecs_entity_t);
    ecs_os_free(uf);
}

static int flecs_script_function_ref(
    const ecs_script_ref_t *ref,
    ecs_expr_node_t *dynamic,
    void *ctx)
{
    if (ref->entity || dynamic) {
        flecs_script_ref_ensure(ctx, ref);
    }

    return 0;
}

typedef struct flecs_script_function_refs_t {
    const ecs_script_t *script;
    ecs_vec_t refs;
} flecs_script_function_refs_t;

static int flecs_script_function_scope_refs(
    ecs_script_scope_t *scope,
    void *ctx);

static int flecs_script_function_node_refs(
    ecs_script_node_t *node,
    flecs_script_function_refs_t *ctx)
{
    ecs_expr_node_t *exprs[3] = {0};
    switch(node->kind) {
    case EcsAstScope:
        return flecs_script_function_scope_refs((ecs_script_scope_t*)node, ctx);
    case EcsAstConst:
        exprs[0] = ((ecs_script_var_node_t*)node)->expr;
        break;
    case EcsAstComponent:
        exprs[0] = ((ecs_script_component_t*)node)->expr;
        break;
    case EcsAstReturn:
        exprs[0] = ((ecs_script_return_t*)node)->expr;
        break;
    case EcsAstCall:
        exprs[0] = ((ecs_script_call_t*)node)->expr;
        break;
    case EcsAstEmit:
        exprs[0] = ((ecs_script_emit_t*)node)->expr;
        break;
    case EcsAstAssign: {
        ecs_script_assign_t *n = (ecs_script_assign_t*)node;
        ecs_script_assign_step_t *steps = ecs_vec_first(&n->steps);
        int32_t i, count = ecs_vec_count(&n->steps);
        for (i = 0; i < count; i ++) {
            exprs[0] = steps[i].index;
            exprs[1] = steps[i].index_to;
            if ((exprs[0] && flecs_expr_visit_refs(ctx->script, exprs[0],
                    flecs_script_function_ref, &ctx->refs)) ||
                (exprs[1] && flecs_expr_visit_refs(ctx->script, exprs[1],
                    flecs_script_function_ref, &ctx->refs)))
            {
                return -1;
            }
        }

        exprs[0] = n->expr;
        exprs[1] = NULL;
        break;
    }
    case EcsAstIf:
        exprs[0] = ((ecs_script_if_t*)node)->expr;
        break;
    case EcsAstFor:
        exprs[0] = ((ecs_script_for_t*)node)->from;
        exprs[1] = ((ecs_script_for_t*)node)->to;
        exprs[2] = ((ecs_script_for_t*)node)->expr;
        break;
    case EcsAstWhile:
        exprs[0] = ((ecs_script_while_t*)node)->expr;
        break;
    default:
        break;
    }

    for (int32_t i = 0; i < 3; i ++) {
        if (exprs[i] && flecs_expr_visit_refs(ctx->script, exprs[i],
            flecs_script_function_ref, &ctx->refs))
        {
            return -1;
        }
    }

    return flecs_script_visit_scopes(
        node, flecs_script_function_scope_refs, ctx);
}

static int flecs_script_function_scope_refs(
    ecs_script_scope_t *scope,
    void *ctx)
{
    int32_t i, count = ecs_vec_count(&scope->stmts);
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (flecs_script_function_node_refs(stmts[i], ctx)) {
            return -1;
        }
    }

    return 0;
}

int flecs_script_eval_function(
    ecs_script_eval_visitor_t *v,
    ecs_script_function_node_t *node,
    ecs_entity_t fn_entity)
{
    ecs_world_t *world = v->world;

    flecs_script_function_refs_t fn = { .script = &v->base.script->pub };
    ecs_vec_init_t(NULL, &fn.refs, ecs_script_ref_t, 0);

    if (flecs_script_function_scope_refs(node->body, &fn)) {
        ecs_vec_fini_t(NULL, &fn.refs, ecs_script_ref_t);
        return -1;
    }

    ecs_script_user_function_t *uf = ecs_os_calloc_t(
        ecs_script_user_function_t);
    uf->script = &v->base.script->pub;
    v->base.script->refcount ++;
    uf->node = node;
    uf->refs = fn.refs;
    uf->using = ecs_vec_copy_t(NULL, &v->r->using, ecs_entity_t);

    EcsScriptFunction *fcomp = ecs_ensure(world, fn_entity, EcsScriptFunction);
    if (fcomp->binding_ctx && fcomp->binding_ctx_free) {
        fcomp->binding_ctx_free(fcomp->binding_ctx);
    }

    ecs_script_ref_t *refs = ecs_vec_first(&uf->refs);
    fcomp->reactive = false;
    for (int32_t i = ecs_vec_count(&uf->refs) - 1; i >= 0; i --) {
        if (!refs[i].entity) {
            fcomp->reactive = true;
            ecs_vec_remove_t(&uf->refs, ecs_script_ref_t, i);
        }
    }

    fcomp->binding_ctx = uf;
    fcomp->binding_ctx_free = flecs_script_user_function_ctx_free;
    ecs_modified(world, fn_entity, EcsScriptFunction);

    return 0;
}

static void* flecs_script_assign_target(
    ecs_script_eval_visitor_t *v,
    ecs_script_assign_t *node,
    void *base,
    const int64_t *indices)
{
    void *ptr = ECS_OFFSET(base, node->offset);
    ecs_script_assign_step_t *steps = ecs_vec_first(&node->steps);
    int32_t i, count = ecs_vec_count(&node->steps), index = 0;
    for (i = node->entity != NULL; i < count; i ++) {
        ecs_script_assign_step_t *step = &steps[i];
        if (step->member) {
            ptr = ECS_OFFSET(ptr, step->offset);
            continue;
        }

        if (step->is_slice) {
            break;
        }

        void *array = ptr;
        int32_t elem_count = step->count;
        if (!elem_count) {
            array = ecs_vec_first((ecs_vec_t*)ptr);
            elem_count = ecs_vec_count((ecs_vec_t*)ptr);
        }

        int64_t elem = indices[index ++];
        if (elem < 0 || elem >= elem_count) {
            flecs_script_eval_error(v, node,
                "cannot assign to '%s': index %d is out of range for "
                "collection with %d elements",
                node->name, (int)elem, elem_count);
            return NULL;
        }

        ptr = ECS_ELEM(array, step->elem_size, (int32_t)elem);
    }

    return ptr;
}

int flecs_script_assign_apply(
    ecs_script_eval_visitor_t *v,
    ecs_script_assign_t *node,
    ecs_entity_t entity,
    const int64_t *indices,
    flecs_script_assign_action_t action,
    void *ctx)
{
    ecs_world_t *world = v->world;

    if (node->local) {
        ecs_script_var_t *var = ecs_script_vars_from_sp(v->vars, node->sp);
        ecs_assert(var != NULL, ECS_INTERNAL_ERROR, NULL);
        void *dst = flecs_script_assign_target(
            v, node, var->value.ptr, indices);
        return dst ? action(v, node, dst, ctx) : -1;
    }

    ecs_entity_t owner = node->global;
    ecs_id_t component = ecs_id(EcsScriptMutVar);
    const ecs_type_info_t *copy_ti = NULL;
    void *root = NULL;
    if (owner) {
        EcsScriptMutVar *mv = NULL;
        if (ecs_is_alive(world, node->global)) {
            mv = ecs_get_mut(world, node->global, EcsScriptMutVar);
        }

        if (!mv || mv->value.type != node->root_type) {
            flecs_script_eval_error(v, node,
                "cannot assign to '%s': mut variable is no longer alive",
                node->name);
            return -1;
        }

        root = mv->value.ptr;
    } else {
        owner = v->template_instance;
        component = node->component;
        if (node->entity) {
            owner = entity;
            if (flecs_script_invalid(v, node,
                flecs_validate_get(world, owner, component)))
            {
                return -1;
            }
        } else if (node->parent && owner && ecs_is_alive(world, owner)) {
            owner = ecs_get_parent(world, owner);
        }

        if (!owner || !ecs_is_alive(world, owner) ||
            !ecs_has_id(world, owner, component))
        {
            flecs_script_eval_error(v, node,
                "cannot assign to '%s': template instance is no longer alive",
                node->name);
            return -1;
        }

        ecs_search(world, ecs_get_table(world, owner), component, &component);
        const ecs_type_info_t *ti = ecs_get_type_info(world, component);
        ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);

        if (!ti->hooks.on_replace && !ecs_stage_is_readonly(world)) {
            root = ecs_get_mut_id(world, owner, component);
        }

        if (!root) {
            const void *cur = ecs_get_id(world, owner, component);
            ecs_assert(cur != NULL, ECS_INTERNAL_ERROR, NULL);
            copy_ti = ti;
            root = ecs_ptr_new_w_type_info(world, ti);
            ecs_ptr_copy_w_type_info(world, ti, root, cur);
        }
    }

    void *dst = flecs_script_assign_target(v, node, root, indices);
    int result = dst ? action(v, node, dst, ctx) : -1;
    if (!result && copy_ti) {
        ecs_set_id(ecs_stage_is_readonly(world)
            ? ecs_get_stage(world, 0) : world, owner, component,
            flecs_ito(size_t, copy_ti->size), root);
    } else if (!result) {
        ecs_modified_id(world, owner, component);
    }

    if (copy_ti) {
        ecs_ptr_free_w_type_info(world, copy_ti, root);
    }

    return result;
}

typedef struct flecs_script_assign_ctx_t {
    const int64_t *slice;
    const void *src;
} flecs_script_assign_ctx_t;

static int flecs_script_assign_copy_action(
    ecs_script_eval_visitor_t *v,
    ecs_script_assign_t *node,
    void *dst,
    void *ctx)
{
    const flecs_script_assign_ctx_t *c = ctx;
    if (dst != c->src) {
        ecs_assert(node->eval_ti != NULL, ECS_INTERNAL_ERROR, NULL);
        if (node->eval_ti->hooks.flags & ECS_TYPE_HOOK_COPY_ILLEGAL) {
            flecs_type_info_move(dst, ECS_CONST_CAST(void*, c->src), 1,
                node->eval_ti);
        } else {
            ecs_ptr_copy_w_type_info(v->world, node->eval_ti, dst, c->src);
        }
    }

    return 0;
}

static int flecs_script_assign_splice_action(
    ecs_script_eval_visitor_t *v,
    ecs_script_assign_t *node,
    void *dst,
    void *ctx)
{
    const flecs_script_assign_ctx_t *c = ctx;
    ecs_world_t *world = v->world;
    const EcsVector *vector_type = ecs_get(world, node->eval_type, EcsVector);
    ecs_assert(vector_type != NULL, ECS_INTERNAL_ERROR, NULL);
    const ecs_type_info_t *elem_ti = ecs_get_type_info(
        world, vector_type->type);
    ecs_assert(elem_ti != NULL, ECS_INTERNAL_ERROR, NULL);

    const ecs_vec_t *src = c->src;
    int32_t src_count = ecs_vec_count(src);
    const void *src_elems = ecs_vec_first(src);

    int32_t array_count = 0;
    if (node->slice) {
        array_count = ecs_vec_last_t(
            &node->steps, ecs_script_assign_step_t)->count;
    }

    int32_t count = array_count ? array_count : ecs_vec_count(dst);
    int64_t from = count, to = count;
    if (node->slice) {
        from = c->slice[0] == FLECS_SCRIPT_SLICE_OPEN ? 0 : c->slice[0];
        to = c->slice[1] == FLECS_SCRIPT_SLICE_OPEN ? count : c->slice[1];
        if (from < 0 || to < from || to > count) {
            flecs_script_eval_error(v, node,
                "cannot assign to '%s': slice [%d..%d] is out of range for "
                "collection with %d elements",
                node->name, (int)from, (int)to, count);
            return -1;
        }
    }

    if (array_count) {
        if ((to - from) != src_count) {
            flecs_script_eval_error(v, node,
                "cannot assign %d elements to slice of %d elements of "
                "array '%s'", src_count, (int)(to - from), node->name);
            return -1;
        }

        if (src_count) {
            flecs_type_info_copy(ECS_ELEM(dst, elem_ti->size, (int32_t)from),
                src_elems, src_count, elem_ti);
        }

        return 0;
    }

    flecs_value_vec_splice(elem_ti, dst, (int32_t)from, (int32_t)to,
        src_elems, src_count);
    return 0;
}

int flecs_script_assign_value(
    ecs_script_eval_visitor_t *v,
    ecs_script_assign_t *node,
    ecs_entity_t entity,
    const int64_t *indices,
    const void *src)
{
    flecs_script_assign_ctx_t ctx = { .src = src };
    if (node->slice) {
        ecs_script_assign_step_t *steps = ecs_vec_first(&node->steps);
        int32_t i, count = ecs_vec_count(&node->steps), index_count = 0;
        for (i = node->entity != NULL; i < count; i ++) {
            if (!steps[i].member && !steps[i].is_slice) {
                index_count ++;
            }
        }

        ctx.slice = &indices[index_count];
    }

    return flecs_script_assign_apply(v, node, entity, indices,
        node->slice || node->append
            ? flecs_script_assign_splice_action
            : flecs_script_assign_copy_action,
        &ctx);
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_assign(
    ecs_script_eval_visitor_t *v,
    ecs_script_assign_t *node)
{
    const ecs_type_info_t *ti = node->eval_ti;
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_entity_t entity = 0;
    if (node->entity) {
        ecs_value_t entity_value = {
            .type = ecs_id(ecs_entity_t), .ptr = &entity };
        if (flecs_script_eval_expr(v, &node->entity, &entity_value)) {
            flecs_script_eval_error(v, node,
                "failed to evaluate entity for assignment to '%s'",
                node->name);
            return -1;
        }
    }

    int64_t indices[FLECS_SCRIPT_ASSIGN_INDEX_MAX + 2];
    ecs_script_assign_step_t *steps = ecs_vec_first(&node->steps);
    int32_t i, count = ecs_vec_count(&node->steps), index_count = 0;
    for (i = node->entity != NULL; i < count; i ++) {
        if (steps[i].member) {
            continue;
        }

        ecs_expr_node_t **bounds[2] = { &steps[i].index, &steps[i].index_to };
        int32_t b, bound_count = steps[i].is_slice ? 2 : 1;
        for (b = 0; b < bound_count; b ++) {
            if (!bounds[b][0]) {
                indices[index_count ++] = FLECS_SCRIPT_SLICE_OPEN;
                continue;
            }

            ecs_value_t index = {
                .type = ecs_id(ecs_i64_t), .ptr = &indices[index_count ++] };
            if (flecs_script_eval_expr(v, bounds[b], &index)) {
                flecs_script_eval_error(v, node,
                    "failed to evaluate index for assignment to '%s'",
                    node->name);
                return -1;
            }
        }
    }

    int result = -1;
    flecs_script_tmp_t tmp;
    const void *value = flecs_script_tmp_eval(
        v, node->expr, ti, !ti->hooks.copy, &tmp);
    if (value) {
        result = flecs_script_assign_value(v, node, entity, indices, value);
    } else {
        flecs_script_eval_error(v, node,
            "failed to evaluate expression for assignment to '%s'",
            node->name);
    }

    flecs_script_tmp_fini(v, &tmp);
    return result;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_emit(
    ecs_script_eval_visitor_t *v,
    ecs_script_emit_t *node)
{
#ifdef FLECS_SCRIPT_ASYNC
    if (!node->has_payload) {
        bool value = true;
        flecs_script_event_emit(v->world, node->event, node->eval_type, &value);
        return 0;
    }

    const ecs_type_info_t *ti = ecs_get_type_info(v->world, node->eval_type);
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);

    flecs_script_tmp_t tmp;
    const void *value = flecs_script_tmp_eval(v, node->expr, ti, false, &tmp);
    if (value) {
        flecs_script_event_emit(v->world, node->event, node->eval_type, value);
    } else {
        flecs_script_eval_error(v, node,
            "failed to evaluate value for event '%s'", node->name);
    }

    flecs_script_tmp_fini(v, &tmp);
    return value ? 0 : -1;
#else
    flecs_script_eval_error(v, node, "emit requires FLECS_SCRIPT_ASYNC");
    return -1;
#endif
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_call(
    ecs_script_eval_visitor_t *v,
    ecs_script_call_t *node)
{
    const ecs_type_info_t *ti = node->expr->type_info;
    if (!ti) {
        ecs_value_t value = {0};
        return flecs_script_eval_expr(v, &node->expr, &value);
    }

    flecs_script_tmp_t tmp;
    const void *value = flecs_script_tmp_eval(v, node->expr, ti, true, &tmp);
    flecs_script_tmp_fini(v, &tmp);
    return value ? 0 : -1;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_return(
    ecs_script_eval_visitor_t *v,
    ecs_script_return_t *node)
{
    ecs_assert(v->fn_result != NULL, ECS_INTERNAL_ERROR, NULL);
    flecs_script_tmp_t tmp;
    void *value = flecs_script_tmp_eval(v, node->expr, ecs_get_type_info(
        v->world, v->fn_result->type), false, &tmp);
    if (value) {
        flecs_type_info_move_dtor(v->fn_result->ptr, value, 1, tmp.ti);
        flecs_type_info_ctor(value, 1, tmp.ti);
    }
    flecs_script_tmp_fini(v, &tmp);
    return value ? 0 : -1;
}

int flecs_script_value_to_bool(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const ecs_value_t *value,
    bool *out)
{
    const EcsType *type = ecs_get(v->world, value->type, EcsType);
    if (!type || (type->kind != EcsPrimitiveType &&
        type->kind != EcsEnumType && type->kind != EcsBitmaskType))
    {
        flecs_script_eval_error(v, node,
            "value of type '%s' cannot be used as condition",
            flecs_errstr(ecs_get_path(v->world, value->type)));
        return -1;
    }

    ecs_meta_cursor_t cur = ecs_meta_cursor(v->world, value->type, value->ptr);
    *out = ecs_meta_get_bool(&cur);
    return 0;
}

static int flecs_script_eval_cond(
    ecs_script_eval_visitor_t *v,
    ecs_script_node_t *node,
    ecs_expr_node_t **expr,
    bool *cond_out)
{
    flecs_script_tmp_t tmp;
    ecs_value_t value = { .type = (*expr)->type };
    value.ptr = flecs_script_tmp_eval(v, *expr, (*expr)->type_info, true, &tmp);
    int result = value.ptr ? 0 : -1;
    if (value.ptr && value.type == ecs_id(ecs_bool_t)) {
        *cond_out = *(bool*)value.ptr;
    } else if (value.ptr) {
        result = flecs_script_value_to_bool(v, node, &value, cond_out);
    }

    flecs_script_tmp_fini(v, &tmp);
    return result;
}

int flecs_script_eval_node(
    ecs_script_visit_t *_v,
    ecs_script_node_t *node)
{
    ecs_script_eval_visitor_t *v = (ecs_script_eval_visitor_t*)_v;
    ecs_assert(v != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(v->template == NULL, ECS_INTERNAL_ERROR, NULL);

    if (node->skip) {
        return 0;
    }

    switch(node->kind) {
    case EcsAstTag:
        return flecs_script_eval_tag(
            v, (ecs_script_tag_t*)node);
    case EcsAstComponent:
        return flecs_script_eval_component(
            v, (ecs_script_component_t*)node);
    case EcsAstWithTag:
        return flecs_script_eval_with_tag(
            v, (ecs_script_tag_t*)node);
    case EcsAstWithComponent:
        return flecs_script_eval_with_component(
            v, (ecs_script_component_t*)node);
    case EcsAstUsing:
        return flecs_script_eval_using(
            v, (ecs_script_using_t*)node);
    case EcsAstModule:
        return flecs_script_eval_module(
            v, (ecs_script_module_t*)node);
    case EcsAstAnnotation:
        return flecs_script_eval_annot(
            v, (ecs_script_annot_t*)node);
    case EcsAstTemplate:
        ecs_vec_clear(&v->r->annot);
        return flecs_script_template_update_vars(
            v, (ecs_script_template_node_t*)node);
    case EcsAstProp:
        return 0;
    case EcsAstMut:
        if (!v->template_entity) {
            flecs_script_eval_error(v, node,
                "mut variables are only allowed in templates");
            return -1;
        }
        return 0;
    case EcsAstConst:
        return flecs_script_eval_const(
            v, (ecs_script_var_node_t*)node, true);
    case EcsAstExportConst:
    case EcsAstExportMut:
        return 0;
    case EcsAstInclude:
        return 0;
    case EcsAstFunction:
        return 0;
    case EcsAstAsync:
#ifdef FLECS_SCRIPT_ASYNC
        return flecs_script_async_spawn(v, (ecs_script_async_t*)node);
#else
        flecs_script_eval_error(v, node,
            "async blocks require FLECS_SCRIPT_ASYNC");
        return -1;
#endif
    case EcsAstEmit:
        return flecs_script_eval_emit(v, (ecs_script_emit_t*)node);
    case EcsAstCall:
        return flecs_script_eval_call(v, (ecs_script_call_t*)node);
    case EcsAstReturn:
        return flecs_script_eval_return(v, (ecs_script_return_t*)node);
    case EcsAstAssign:
        return flecs_script_eval_assign(v, (ecs_script_assign_t*)node);
    case EcsAstQuery:
        return flecs_script_eval_query(v, (ecs_script_query_node_t*)node);
    default:
        break;
    }

    ecs_abort(ECS_INTERNAL_ERROR, "corrupt AST node kind");
}

/* Script runner. Evaluates statements iteratively with an explicit frame
 * stack, so execution can suspend at await statements and resume without
 * having to rebuild a C call stack. Each frame owns the evaluation state of
 * the statement it executes; the AST is never written to during evaluation. */

static flecs_script_frame_t* flecs_script_frame_at(
    const ecs_script_runner_t *r,
    int32_t frame_index)
{
    uint32_t index = flecs_ito(uint32_t, frame_index);
    return &r->frames[index / ECS_SCRIPT_FRAME_CHUNK_SIZE]
        [index % ECS_SCRIPT_FRAME_CHUNK_SIZE];
}

static void flecs_script_runner_frames_fini(
    ecs_script_runner_t *r)
{
    int32_t i, count = ECS_SIZEOF(r->frames) / ECS_SIZEOF(r->frames[0]);
    for (i = 1; i < count && r->frames[i]; i ++) {
        ecs_os_free(r->frames[i]);
    }
}

static flecs_script_frame_t* flecs_script_frame_push(
    ecs_script_runner_t *r,
    ecs_script_node_t *node)
{
    /* The parser enforces ECS_PARSER_MAX_RECURSION_DEPTH, which bounds the
     * frame stack of any parsed script. */
    ecs_assert(r->frame_count < ECS_SCRIPT_VISIT_MAX_DEPTH,
        ECS_INTERNAL_ERROR, NULL);

    r->v.base.node = node;

    uint32_t chunk = (uint32_t)r->frame_count / ECS_SCRIPT_FRAME_CHUNK_SIZE;
    if (!r->frames[chunk]) {
        r->frames[chunk] = ecs_os_malloc_n(
            flecs_script_frame_t, ECS_SCRIPT_FRAME_CHUNK_SIZE);
    }

    flecs_script_frame_t *frame = flecs_script_frame_at(r, r->frame_count ++);
    frame->node = node;
    frame->pc = 0;
    return frame;
}

static void flecs_script_frame_leave(
    ecs_script_runner_t *r,
    flecs_script_frame_t *frame)
{
    ecs_script_eval_visitor_t *v = &r->v;
    switch(frame->node->kind) {
    case EcsAstScope:
        flecs_script_eval_scope_leave(v, &frame->state.scope);
        break;
    case EcsAstEntity:
        if (frame->pc >= 1) {
            flecs_script_eval_entity_leave(v, &frame->state.entity, false);
        }
        break;
    case EcsAstWith:
        if (frame->pc >= 1) {
            flecs_script_eval_with_leave(v, &frame->state.with);
        }
        break;
    case EcsAstPairScope:
        if (frame->pc >= 1) {
            flecs_script_eval_pair_scope_leave(v, &frame->state.pair_scope);
        }
        break;
    case EcsAstFor:
        if (frame->pc >= 1) {
            flecs_script_eval_for_leave(v, &frame->state.for_);
        }
        break;
    case EcsAstIf:
        if (frame->pc >= 1) {
            v->force = frame->state.if_.force;
        }
        break;
    case EcsAstTry:
    case EcsAstWhile:
        break;
    default:
        ecs_abort(ECS_INTERNAL_ERROR, "corrupt script frame node");
    }
    r->frame_count --;
}

void flecs_script_scope_push(
    ecs_script_runner_t *r,
    ecs_script_scope_t *node)
{
    ecs_script_eval_visitor_t *v = &r->v;
    flecs_script_scope_state_t *state = &flecs_script_frame_push(
        r, (ecs_script_node_t*)node)->state.scope;
    state->parent = v->parent;
    state->scope_slot = v->scope_slot;
    v->scope_slot = node->scope_slot;
    if (node->scope_slot >= 0 &&
        node->scope_slot < ecs_vec_count(&v->state->scope_slots))
    {
        ecs_vec_get_t(&v->state->scope_slots,
            int64_t, node->scope_slot)[0] = v->visit;
    }

    v->vars = flecs_script_vars_push(
        v->vars, &v->r->stack, v->r->allocator, node->var_count);
    if (v->entity && ecs_vec_count(&node->components)) {
        flecs_script_scope_add_ids(v, node);
    }
}

static void flecs_script_mark_node(
    ecs_script_eval_visitor_t *v,
    ecs_script_node_t *node)
{
    if (!node->region) {
        return;
    }

    const ecs_script_region_t *region = ecs_vec_get_t(
        &v->base.script->regions, ecs_script_region_t, node->region - 1);
    flecs_script_state_mark(v->state, region, v->visit);
}

void flecs_script_set_dirty(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node)
{
    if (!v->dirty && node->region) {
        const ecs_script_region_t *region = ecs_vec_get_t(
            &v->base.script->regions, ecs_script_region_t, node->region - 1);
        flecs_script_state_mark(v->state,
            &(ecs_script_region_t){ 0, region->scope_first }, v->visit);
    }

    v->dirty = true;
}

static bool flecs_script_for_keep(
    const ecs_script_eval_visitor_t *v,
    ecs_script_for_entry_t *entry)
{
    ecs_script_for_entry_t *cur, **next;
    for (next = &entry; next != entry->end; next = &cur->next) {
        cur = *next;
        const ecs_record_t *r = flecs_entities_try(v->world, cur->entity);
        if (cur->visit != entry->visit || !r || !r->table ||
            ecs_get_parent(v->world, cur->entity) != cur->parent)
        {
            return false;
        }

        if (cur->table_id && r->table->id == cur->table_id) {
            continue;
        }

        if (!flecs_script_owns_entity(v, cur->entity) ||
            flecs_script_owned_by_other(v, cur->entity) ||
            ecs_has(v->world, cur->entity, EcsType))
        {
            return false;
        }

        const ecs_script_for_component_t *components =
            ecs_vec_first(&cur->components);
        for (int32_t i = 0; i < ecs_vec_count(&cur->components); i ++) {
            if (!ecs_owns_id(v->world, cur->entity, components[i].component)) {
                return false;
            }
        }

        if (!(r->row & EcsEntityHasDontFragment)) {
            cur->table_id = r->table->id;
        }
    }

    *v->for_slot->tail = entry;
    v->for_slot->tail = entry->end;
    for (next = &entry; next != entry->end; next = &cur->next) {
        cur = *next;
        cur->visit = v->visit;
        cur->repeat_count = 0;
        flecs_script_child_order(v, cur->parent, cur->entity);
    }

    return true;
}

bool flecs_script_revisit(
    const ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node)
{
    ecs_script_for_slot_t *slot = v->for_slot;
    const ecs_script_entity_t *e = node->kind == EcsAstEntity
        ? (const ecs_script_entity_t*)node : NULL;
    if (!slot) {
        if (e && e->symbol != -1) {
            flecs_script_child_order(
                v, v->parent, flecs_script_symbol_entity(v, e->symbol));
        }
        return false;
    }

    if (e && e->is_static && slot->invalid_visit < v->visit - 1 &&
        !(v->entity && v->entity->created) && !ecs_vec_count(&v->r->annot))
    {
        ecs_script_for_entry_t *entry = ecs_map_get_deref(
            &slot->keys, ecs_script_for_entry_t,
            flecs_script_for_slot_key(v, v->for_row, node));
        if (entry && entry->end && entry->parent == v->parent &&
            entry->visit > slot->invalid_visit && entry->visit != v->visit &&
            flecs_script_for_keep(v, entry))
        {
            return false;
        }

        slot->invalid_visit = v->visit - 1;
    } else if (node->kind == EcsAstComponent && v->entity) {
        const ecs_script_id_t *id = &((const ecs_script_component_t*)node)->id;
        if (v->entity->for_entry && id->eval && !id->dynamic &&
            ecs_owns_id(v->world, v->entity->eval, id->eval))
        {
            flecs_script_for_track_component(v->entity->for_entry, id->eval);
            return false;
        }
    }

    return true;
}

bool flecs_script_for_cond(
    const ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    bool *cond,
    bool store)
{
    if (!v->for_slot) {
        return false;
    }
    uint64_t key = flecs_script_for_slot_key(v, NULL, node);
    uint64_t *value = ecs_map_ensure(&v->for_slot->conditions, key);
    if (!store) {
        if (!*value || flecs_script_eval_force(v, node, v->force)) {
            return false;
        }
        *cond = (*value & 1) != 0;
    }
    *value = ((uint64_t)v->visit << 1) | *cond;
    return true;
}

bool flecs_script_stmt_support(
    const ecs_script_node_t *node)
{
    return (node->kind == EcsAstConst &&
            !((const ecs_script_var_node_t*)node)->computed) ||
        node->kind == EcsAstUsing ||
        node->kind == EcsAstModule ||
        node->kind == EcsAstQuery;
}

static bool flecs_script_stmt_run(
    ecs_script_eval_visitor_t *v,
    ecs_script_node_t *node)
{
    if (node->skip) {
        return false;
    }

    return v->force || flecs_script_stmt_support(node) ||
        ((node->input & v->input) != 0) ||
        flecs_script_changed(v, node->internal) ||
        flecs_script_revisit(v, node);
}

static int flecs_script_step_scope(
    ecs_script_runner_t *r,
    flecs_script_frame_t *frame)
{
    ecs_script_eval_visitor_t *v = &r->v;
    ecs_script_scope_t *scope = (ecs_script_scope_t*)frame->node;

    ecs_script_node_t **nodes = ecs_vec_first(&scope->stmts);
    int32_t count = ecs_vec_count(&scope->stmts);

    while (frame->pc < count) {
#ifdef FLECS_SCRIPT_ASYNC
        if (r->async.cancelled) {
            return -1;
        }
#endif
        ecs_script_node_t *stmt = nodes[frame->pc];
        bool run = flecs_script_stmt_run(v, stmt);
        if (!run && v->dirty) {
            flecs_script_mark_node(v, stmt);
        }

        if (stmt->kind == EcsAstConst && !stmt->skip &&
            ((ecs_script_var_node_t*)stmt)->computed)
        {
            v->base.node = stmt;
            if (flecs_script_eval_const(v, (ecs_script_var_node_t*)stmt, run)) {
                return -1;
            }

            frame->pc ++;
            continue;
        }

        if (!run) {
            if (!v->dirty && stmt->static_count && !v->force && !v->for_slot) {
                int32_t last = frame->pc + stmt->static_count;
                if (v->parent &&
                    ecs_has_id(v->world, v->parent, EcsOrderedChildren))
                {
                    while (frame->pc < last) {
                        flecs_script_revisit(v, nodes[++ frame->pc]);
                    }
                }

                frame->pc = last;
            }

            frame->pc ++;
            continue;
        }

        if (stmt->kind == EcsAstContinue || stmt->kind == EcsAstBreak) {
            return stmt->kind == EcsAstContinue ? 2 : 3;
        }

        if (stmt->kind == EcsAstScope) {
            frame->pc ++;
            flecs_script_scope_push(r, (ecs_script_scope_t*)stmt);
            return 0;
        } else if (stmt->kind == EcsAstEntity &&
            ((ecs_script_entity_t*)stmt)->is_type)
        {
            ecs_vec_clear(&v->r->annot);
            flecs_script_mark_node(v, stmt);
            frame->pc ++;
        } else if (stmt->kind == EcsAstEntity || stmt->kind == EcsAstIf ||
            stmt->kind == EcsAstFor || stmt->kind == EcsAstWith ||
            stmt->kind == EcsAstPairScope || stmt->kind == EcsAstWhile)
        {
            frame->pc ++;
            flecs_script_frame_push(r, stmt);
            return 0;
        } else if (stmt->kind == EcsAstTry) {
#ifdef FLECS_SCRIPT_ASYNC
            if (r->can_suspend) {
                frame->pc ++;
                flecs_script_frame_push(r, stmt);
                return 0;
            }
#endif
            flecs_script_eval_error(v, stmt,
                "try requires resumable script execution");
            return -1;
        } else {
            v->base.node = stmt;
            int res;
            if (stmt->kind == EcsAstAwait || (stmt->kind == EcsAstConst &&
                ((ecs_script_var_node_t*)stmt)->is_await))
            {
#ifdef FLECS_SCRIPT_ASYNC
                res = flecs_script_step_await(r, stmt);
#else
                flecs_script_eval_error(v, stmt,
                    "await requires resumable script execution");
                res = -1;
#endif
            } else {
                res = flecs_script_eval_node(&v->base, stmt);
            }

            if (res) {
                return res;
            }

            frame->pc ++;
        }
    }

    flecs_script_eval_scope_leave(v, &frame->state.scope);
    r->frame_count --;
    return 0;
}

static int flecs_script_step_entity(
    ecs_script_runner_t *r,
    flecs_script_frame_t *frame)
{
    ecs_script_entity_t *node = (ecs_script_entity_t*)frame->node;
    if (frame->pc == 0) {
        if (flecs_script_eval_entity_enter(
            &r->v, node, &frame->state.entity))
        {
            return -1;
        }

        frame->pc = 1;
        flecs_script_scope_push(r, node->scope);
        if (!r->v.template) {
            r->v.parent = frame->state.entity.eval;
        }

        return 0;
    }

    r->last_entity = frame->state.entity.eval;
    int result = flecs_script_eval_entity_leave(&r->v, &frame->state.entity, true);
    r->frame_count --;
    return result;
}

static int flecs_script_control_enter(
    ecs_script_runner_t *r,
    flecs_script_frame_t *frame)
{
    ecs_script_eval_visitor_t *v = &r->v;
    ecs_script_scope_t *scope;
    switch(frame->node->kind) {
    case EcsAstIf: {
        ecs_script_if_t *node = (ecs_script_if_t*)frame->node;
        frame->state.if_.force = v->force;
        bool cond;
        if (!flecs_script_for_cond(v, &node->node, &cond, false)) {
            if (flecs_script_eval_cond(v, &node->node, &node->expr, &cond)) {
                return -1;
            }
            flecs_script_for_cond(v, &node->node, &cond, true);
        }

        flecs_script_set_dirty(v, &node->node);
        v->force = flecs_script_eval_force(
            v, &node->node, frame->state.if_.force);
        scope = cond ? node->if_true : node->if_false;
        break;
    }
    case EcsAstWith: {
        ecs_script_with_t *node = (ecs_script_with_t*)frame->node;
        if (flecs_script_eval_with_enter(v, node, &frame->state.with)) {
            return -1;
        }

        scope = node->scope;
        break;
    }
    case EcsAstPairScope: {
        ecs_script_pair_scope_t *node = (ecs_script_pair_scope_t*)frame->node;
        flecs_script_id_args_t args;
        int res = flecs_script_eval_id_args(v, &node->id, &args);
        if (!res) {
            res = flecs_script_eval_pair_scope_enter(v, node,
                args.first, args.second, &frame->state.pair_scope);
        }

        ecs_os_free(args.first);
        ecs_os_free(args.second);
        if (res) {
            return -1;
        }

        scope = node->scope;
        break;
    }
#ifdef FLECS_SCRIPT_ASYNC
    case EcsAstTry:
        scope = ((ecs_script_try_t*)frame->node)->try_scope;
        break;
#endif
    default:
        ecs_abort(ECS_INTERNAL_ERROR, "corrupt script frame node");
    }

    frame->pc = 1;
    flecs_script_scope_push(r, scope);
    return 0;
}

void flecs_script_runner_abandon(
    ecs_script_runner_t *r)
{
    while (r->frame_count) {
        flecs_script_frame_leave(r, flecs_script_frame_at(r, r->frame_count - 1));
    }
}

/* Pop frames until the for loop that contains the continue statement is
 * reached. Returns false if the statement isn't inside a for loop. */
static bool flecs_script_runner_continue(
    ecs_script_runner_t *r)
{
    int32_t frame = r->frame_count;
    while (frame > 0) {
        ecs_script_node_kind_t kind =
            flecs_script_frame_at(r, frame - 1)->node->kind;
        if (kind == EcsAstFor || kind == EcsAstWhile) {
            break;
        }

        frame --;
    }

    if (!frame) {
        return false;
    }

    while (r->frame_count > frame) {
        flecs_script_frame_leave(r, flecs_script_frame_at(r, r->frame_count - 1));
    }

    return true;
}

/* Pop frames after an error until a try frame catches it. Returns true if a
 * catch clause was entered, false when the error propagates out of the
 * script. */
static bool flecs_script_runner_unwind(
    ecs_script_runner_t *r)
{
    while (r->frame_count) {
        flecs_script_frame_t *frame = flecs_script_frame_at(r, r->frame_count - 1);

#ifdef FLECS_SCRIPT_ASYNC
        if (flecs_script_try_catch(r, frame)) {
            return true;
        }
#endif

        flecs_script_frame_leave(r, frame);
    }

#ifdef FLECS_SCRIPT_ASYNC
    if (r->async.thrown) {
        /* Thrown error wasn't caught by a try block, report it */
        flecs_script_report_throw(&r->v, &r->async);
    }
#endif
    return false;
}

static int flecs_script_step_while(
    ecs_script_runner_t *r,
    flecs_script_frame_t *frame)
{
    ecs_script_eval_visitor_t *v = &r->v;
    ecs_script_while_t *node = (ecs_script_while_t*)frame->node;
    bool cond;
    if (flecs_script_eval_cond(v, &node->node, &node->expr, &cond)) {
        return -1;
    }

    if (cond) {
        frame->pc = 1;
        flecs_script_scope_push(r, node->scope);
        return 0;
    }

    flecs_script_frame_leave(r, frame);
    return 0;
}

static flecs_script_run_status_t flecs_script_runner_exec(
    ecs_script_runner_t *r)
{
    while (r->frame_count) {
        /* Code that runs while the script is evaluated (like a component hook)
         * can delete the script entity. Stop evaluating when that happens, as
         * the remaining statements would create entities for a script that no
         * longer exists. */
        if (r->v.script_entity &&
            !ecs_is_alive(r->v.world, r->v.script_entity))
        {
            return FlecsScriptRunError;
        }

        flecs_script_frame_t *frame = flecs_script_frame_at(r, r->frame_count - 1);
        r->v.base.node = frame->node;
        int res;
        switch(frame->node->kind) {
        case EcsAstScope:
            res = flecs_script_step_scope(r, frame);
            break;
        case EcsAstEntity:
            res = flecs_script_step_entity(r, frame);
            break;
        case EcsAstFor:
            res = flecs_script_step_for(r, frame);
            break;
        case EcsAstWhile:
            res = flecs_script_step_while(r, frame);
            break;
        default:
            if (!frame->pc) {
                res = flecs_script_control_enter(r, frame);
            } else {
                flecs_script_frame_leave(r, frame);
                res = 0;
            }

            break;
        }

        if (res >= 2 && !flecs_script_runner_continue(r)) {
            flecs_script_eval_error(&r->v, frame->node,
                "%s is only allowed inside a loop",
                res == 2 ? "continue" : "break");
            res = -1;
        } else if (res == 3) {
            flecs_script_frame_leave(r,
                flecs_script_frame_at(r, r->frame_count - 1));
        }

        if (res == -1 && !flecs_script_runner_unwind(r)) {
            return FlecsScriptRunError;
        } else if (res == 1) {
            return FlecsScriptRunSuspended;
        }
    }

    return FlecsScriptRunDone;
}

void flecs_script_runner_init(
    ecs_script_runner_t *r)
{
    ecs_os_memset(r->frames, 0, sizeof(r->frames));
    r->frames[0] = r->frame_storage;
    r->frame_count = 0;
    r->last_entity = 0;
    r->can_suspend = false;
#ifdef FLECS_SCRIPT_ASYNC
    ecs_os_zeromem(&r->async);
#endif
}

void flecs_script_runner_fini(
    ecs_script_runner_t *r,
    const ecs_script_eval_desc_t *desc)
{
    flecs_script_runner_abandon(r);
#ifdef FLECS_SCRIPT_ASYNC
    flecs_script_async_fini(&r->async);
#endif
    flecs_script_runner_frames_fini(r);
    flecs_script_eval_visit_fini(&r->v, desc);
}

flecs_script_run_status_t flecs_script_runner_run_scope(
    ecs_script_runner_t *r,
    ecs_script_scope_t *scope)
{
    if (!r->frame_count) {
        if (!scope) {
            return FlecsScriptRunError;
        }

        flecs_script_scope_push(r, scope);
    }

    return flecs_script_runner_exec(r);
}

int flecs_script_eval_entity(
    ecs_script_eval_visitor_t *v,
    const ecs_script_t *script,
    const ecs_script_vars_t *vars,
    ecs_script_entity_t *node,
    ecs_entity_t *out)
{
    ecs_script_runner_t runner;
    ecs_script_eval_desc_t desc = {0};

    if (v) {
        runner.v = *v;
        flecs_script_runner_init(&runner);
    } else {
        flecs_script_eval_visit_init(
            (const ecs_script_impl_t*)script, &runner.v, &desc);
        flecs_script_runner_init(&runner);
        if (vars) {
            flecs_script_eval_push_vars(&runner.v, vars);
        }
    }

    flecs_script_frame_push(&runner, (ecs_script_node_t*)node);
    flecs_script_run_status_t status = flecs_script_runner_exec(&runner);
    if (status == FlecsScriptRunDone && out) {
        *out = runner.last_entity;
    }

    ecs_assert(runner.frame_count == 0, ECS_INTERNAL_ERROR, NULL);
    if (v) {
        v->dirty = runner.v.dirty;
        flecs_script_runner_frames_fini(&runner);
    } else {
        if (vars) {
            runner.v.vars = ecs_script_vars_pop(runner.v.vars);
        }

        flecs_script_runner_fini(&runner, &desc);
    }

    return status == FlecsScriptRunDone ? 0 : -1;
}

/* Source position of the statement the runner is suspended on */
const char* flecs_script_runner_stmt_pos(
    const ecs_script_runner_t *r)
{
    int32_t i;
    for (i = r->frame_count - 1; i >= 0; i --) {
        const flecs_script_frame_t *frame = flecs_script_frame_at(r, i);
        if (frame->node->kind != EcsAstScope) {
            continue;
        }

        ecs_script_scope_t *scope = (ecs_script_scope_t*)frame->node;
        if (frame->pc < ecs_vec_count(&scope->stmts)) {
            ecs_script_node_t **nodes = ecs_vec_first(&scope->stmts);
            return nodes[frame->pc]->pos;
        }
    }

    return NULL;
}

void flecs_script_eval_visit_init(
    const ecs_script_impl_t *script,
    ecs_script_eval_visitor_t *v,
    const ecs_script_eval_desc_t *desc)
{
    ecs_os_zeromem(v);
    v->base.script = ECS_CONST_CAST(ecs_script_impl_t*, script);
    v->world = script->pub.world;
    v->r = desc ? desc->runtime : NULL;
    v->state = ECS_CONST_CAST(ecs_script_state_t*, &script->state);
    v->input = UINT64_MAX;
    v->scope_slot = -1;
    v->for_slot = NULL;
    v->force = true;

    if (!v->r) {
        v->r = ecs_script_runtime_new();
    }

    v->expr_stack = flecs_script_runtime_expr_stack(v->r);
    ecs_id_t tag = flecs_script_runtime_get(v->world)->current_tag;
    if (tag) {
        v->script_tag = tag;
        if (ECS_HAS_ID_FLAG(tag, PAIR)) {
            if (ECS_PAIR_FIRST(tag) == ecs_id(EcsScript)) {
                v->script_entity = ecs_pair_second(v->world, tag);
            }
        }
    }
}

void flecs_script_eval_visit_fini(
    ecs_script_eval_visitor_t *v,
    const ecs_script_eval_desc_t *desc)
{
    if (!desc || (v->r != desc->runtime)) {
        ecs_script_runtime_free(v->r);
    }
}

void flecs_script_eval_begin(
    ecs_script_eval_visitor_t *v,
    uint64_t input,
    int64_t visit)
{
    v->input = input;
    v->visit = visit;
    v->scope_slot = -1;
    v->for_slot = NULL;
    v->force = input == UINT64_MAX;
    v->dirty = v->force;
}

bool flecs_script_scope_visited(
    ecs_script_eval_visitor_t *v,
    int32_t slot)
{
    const ecs_vec_t *scope_slots = &v->state->scope_slots;
    if (slot < 0 || slot >= ecs_vec_count(scope_slots)) {
        return true;
    }

    return ((const int64_t*)scope_slots->array)[slot] == v->visit;
}

static void flecs_script_cleanup_slots(
    ecs_script_eval_visitor_t *v)
{
    ecs_map_t active = {0};
    ecs_script_component_slot_t *components = ecs_vec_first(
        &v->state->component_slots);
    int32_t i, j, count = ecs_vec_count(&v->state->component_slots);
    int32_t begin = 0, end = 0;
    uint64_t filter = 0;
    for (i = 0; filter != UINT64_MAX && i < count; i ++) {
        ecs_script_component_slot_t *slot = &components[i];
        if (slot->component &&
            !flecs_script_scope_visited(v, slot->scope_slot))
        {
            begin = filter ? begin : i;
            filter |= flecs_script_key_bit(flecs_script_component_key(
                flecs_script_state_component_src(v->world, v->state, slot),
                slot->component));
        }
    }

    for (i = count - 1; filter && i >= 0; i --) {
        ecs_script_component_slot_t *slot = &components[i];
        if (!slot->component) {
            continue;
        }

        if (!flecs_script_scope_visited(v, slot->scope_slot)) {
            end = end ? end : i;
        } else {
            uint64_t key = flecs_script_component_key(
                flecs_script_state_component_src(v->world, v->state, slot),
                slot->component);
            if (filter & flecs_script_key_bit(key)) {
                ecs_map_init_if(&active, NULL);
                ecs_map_ensure(&active, key)[0] = flecs_ito(uint64_t, i);
            }
        }
    }

    for (i = begin; filter && i <= end; i ++) {
        ecs_script_component_slot_t *slot = &components[i];
        if (!slot->component || flecs_script_scope_visited(v, slot->scope_slot)) {
            continue;
        }

        ecs_entity_t src = flecs_script_state_component_src(
            v->world, v->state, slot);
        ecs_map_val_t *first = !active.bucket_shift ? NULL : ecs_map_get(
            &active, flecs_script_component_key(src, slot->component));
        if (src && ecs_is_alive(v->world, src) &&
            (!first || flecs_script_component_released(
                v, src, slot->component, (int32_t)*first + 1)))
        {
            ecs_remove_id(v->world, src, slot->component);
        }

        ecs_os_zeromem(slot);
    }

    ecs_map_fini(&active);

    ecs_script_symbol_slot_t *symbols = ecs_vec_first(&v->state->symbol_slots);
    count = ecs_vec_count(&v->state->symbol_slots);
    for (i = 0, filter = 0; i < count; i ++) {
        ecs_script_symbol_slot_t *slot = &symbols[i];
        if (!slot->entity || flecs_script_scope_visited(v, slot->scope_slot) ||
            (ecs_is_alive(v->world, slot->entity) &&
                !flecs_script_owns_entity(v, slot->entity)))
        {
            continue;
        }

        if (!filter) {
            for (j = i; filter != UINT64_MAX && j < count; j ++) {
                if (!flecs_script_scope_visited(v, symbols[j].scope_slot)) {
                    filter |= flecs_script_key_bit(symbols[j].entity);
                }
            }

            for (j = 0; j < count; j ++) {
                if ((filter & flecs_script_key_bit(symbols[j].entity)) &&
                    flecs_script_scope_visited(v, symbols[j].scope_slot))
                {
                    ecs_map_init_if(&active, NULL);
                    ecs_map_ensure(&active, symbols[j].entity);
                }
            }
        }

        if (!(active.bucket_shift && ecs_map_get(&active, slot->entity)) &&
            ecs_is_alive(v->world, slot->entity))
        {
            ecs_delete(v->world, slot->entity);
        }

        ecs_os_zeromem(slot);
    }

    ecs_map_fini(&active);
}

void flecs_script_eval_cleanup(
    ecs_script_eval_visitor_t *v,
    bool dirty)
{
    if (!dirty && v->input != UINT64_MAX) {
        return;
    }

    flecs_script_cleanup_slots(v);

#ifdef FLECS_SCRIPT_ASYNC
    if (v->template_instance) {
        flecs_script_async_cleanup(v);
    }
#endif

    ecs_script_for_slot_t *slots = ecs_vec_first(&v->state->for_slots);
    int32_t i, count = ecs_vec_count(&v->state->for_slots);
    for (i = 0; i < count; i ++) {
        ecs_script_for_slot_t *slot = &slots[i];
        flecs_script_for_slot_purge(v->world, slot,
            flecs_script_scope_visited(v, slot->scope_slot) ? v->visit : -1);
    }
}

void flecs_script_eval_push_vars(
    ecs_script_eval_visitor_t *v,
    const ecs_script_vars_t *vars)
{
    /* Safe const cast, evaluated code only contains an entity statement and
     * won't modify the variables. */
    v->vars = flecs_script_vars_push(
        v->vars, &v->r->stack, v->r->allocator, FLECS_SCRIPT_SCOPE_VARS);
    v->vars->parent = ECS_CONST_CAST(ecs_script_vars_t*, vars);
    v->vars->sp = vars->sp + ecs_vec_count(&vars->vars);
}

static int flecs_script_eval_body(
    ecs_script_runner_t *runner,
    ecs_script_node_t *node)
{
    ecs_script_impl_t *impl = runner->v.base.script;
    if (impl->ir_enabled) {
        return flecs_script_ir_eval(&runner->v, impl, node);
    }

    ecs_script_scope_t *scope = node->kind == EcsAstTemplate
        ? ((ecs_script_template_node_t*)node)->scope
        : (ecs_script_scope_t*)node;
    if (flecs_script_runner_run_scope(runner, scope) != FlecsScriptRunDone) {
        return -1;
    }

    flecs_script_eval_cleanup(&runner->v, runner->v.dirty);
    return 0;
}

int flecs_script_eval_run(
    ecs_script_runner_t *runner,
    ecs_script_node_t *node)
{
    ecs_map_t order = {0};
    ecs_script_eval_visitor_t *v = &runner->v;
    if (v->visit > 1 || v->base.script->diff) {
        v->order = &order;
    }
    int result = flecs_script_eval_body(runner, node);
    v->order = NULL;

    ecs_map_iter_t it = ecs_map_iter(&order);
    while (ecs_map_next(&it)) {
        ecs_entity_t parent = ecs_map_key(&it);
        ecs_vec_t *children = ecs_map_ptr(&it);
        if (!result && ecs_vec_count(children) > 1 && ecs_is_alive(v->world, parent)) {
            ecs_entities_t current = ecs_get_ordered_children(v->world, parent);
            ecs_entity_t *ids = ecs_vec_first(children);
            int32_t i, j = 0, n = 0, count = ecs_vec_count(children);
            for (i = 0; i < current.count && n < count; i ++) {
                n += current.ids[i] == ids[n];
            }

            if (current.count && n != count) {
                ecs_map_t seen;
                ecs_map_init(&seen, NULL);
                for (i = 0, n = 0; i < count; i ++) {
                    if (ecs_map_get(&seen, ids[i]) || !ecs_is_alive(v->world, ids[i]) ||
                        ecs_get_parent(v->world, ids[i]) != parent)
                    {
                        continue;
                    }
                    ecs_map_insert(&seen, ids[i], 1);
                    ids[n ++] = ids[i];
                }

                ecs_entity_t *next = ecs_os_memdup_n(current.ids, ecs_entity_t, current.count);
                for (i = 0; i < current.count; i ++) {
                    if (ecs_map_get(&seen, next[i])) {
                        next[i] = ids[j ++];
                    }
                }
                if (j == n) {
                    ecs_set_child_order(v->world, parent, next, current.count);
                }
                ecs_os_free(next);
                ecs_map_fini(&seen);
            }
        }
        ecs_vec_fini_t(NULL, children, ecs_entity_t);
        ecs_os_free(children);
    }
    ecs_map_fini(&order);
    return result;
}

int flecs_script_compile(
    ecs_script_eval_visitor_t *v)
{
    ecs_script_impl_t *impl = v->base.script;
    if (impl->compiled) {
        return 0;
    }

    if (flecs_script_visit_include(v, impl->root) ||
        flecs_script_visit_type(v, impl->root) ||
        flecs_script_analyze_dependencies(v, impl->root))
    {
        return -1;
    }

    impl->compiled = true;
    return 0;
}

int flecs_script_eval(
    const ecs_script_t *script,
    const ecs_script_eval_desc_t *desc,
    ecs_id_t tag,
    uint64_t input,
    ecs_script_eval_result_t *result)
{
    ecs_script_runner_t runner;
    ecs_script_impl_t *impl = flecs_script_impl(
        /* Safe, script will only be used for reading by visitor */
        ECS_CONST_CAST(ecs_script_t*, script));

    ecs_script_eval_desc_t priv_desc = {0};
    if (desc) {
        priv_desc = *desc;
    }

    if (!priv_desc.runtime) {
        priv_desc.runtime = flecs_script_runtime_get(script->world);
    }

    ecs_script_runtime_t *runtime = flecs_script_runtime_get(script->world);
    flecs_script_runtime_error_reset(runtime);

    if (result) {
        flecs_log_capture_push(true);
    }

    ecs_id_t prev_tag = runtime->current_tag;
    runtime->current_tag = tag;

    bool use_ir = priv_desc.ir || impl->ir_enabled;
    if (use_ir) {
        impl->ir_enabled = true;
    }

    flecs_script_eval_visit_init(impl, &runner.v, &priv_desc);
    flecs_script_runner_init(&runner);
    int r = flecs_script_compile(&runner.v);
    if (!r && input) {
        runner.v.run_refs = &impl->run_refs;
        flecs_script_eval_begin(&runner.v, input,
            flecs_script_state_next(&impl->state));
        runtime->eval_depth ++;
        r = flecs_script_eval_run(&runner, &impl->root->node);
        runtime->eval_depth --;
    }

    flecs_script_runner_fini(&runner, &priv_desc);

    runtime->current_tag = prev_tag;

    if (runtime->error) {
        runtime->error = false;
        r = -1;
    }

    if (result) {
        result->error = flecs_log_capture_pop(
            &result->line, &result->column);
        if (!r && result->error) {
            ecs_err("%s", result->error);
            ecs_os_free(result->error);
            result->error = NULL;
        }
    }

    ecs_script_runtime_clear(priv_desc.runtime);

    return r;
}

int ecs_script_eval(
    const ecs_script_t *script,
    const ecs_script_eval_desc_t *desc,
    ecs_script_eval_result_t *result)
{
    ecs_entity_t prev_scope = ecs_set_scope(script->world, 0);
    int r = flecs_script_eval(script, desc, 0, UINT64_MAX, result);
    ecs_set_scope(script->world, prev_scope);
    return r;
}

#endif
