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

    if (!node && v->base.depth > 0) {
        node = v->base.nodes[v->base.depth - 1];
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

const ecs_type_info_t* flecs_script_get_type_info(
    ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_id_t id)
{
    ecs_component_record_t *cr = flecs_components_ensure(v->world, id);
    if (!cr) {
        goto error;
    }

    if (!cr->type_info) {
        goto error;
    }

    return cr->type_info;
error:
    {
        char *idstr = ecs_id_str(v->world, id);
        flecs_script_eval_error(v, node, 
            "cannot set value of '%s': not a component", idstr);
        ecs_os_free(idstr);
    }
    return NULL;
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

static bool flecs_script_is_callable(
    const ecs_world_t *world,
    ecs_entity_t e)
{
    if (!e) {
        return false;
    }

    if (ecs_has(world, e, EcsScriptFunction) ||
        flecs_script_kind_component(world, e))
    {
        return true;
    }

    const EcsScript *script = ecs_get(world, e, EcsScript);
    return script && script->template_;
}

static ecs_entity_t flecs_script_lookup_callable(
    const ecs_world_t *world,
    ecs_entity_t scope,
    const char *name)
{
    ecs_entity_t result;
    for (;;) {
        result = ecs_lookup_path_w_sep(world, scope, name, NULL, NULL, false);
        if (flecs_script_is_callable(world, result)) {
            return result;
        }

        if (!scope) {
            break;
        }

        scope = ecs_get_parent(world, scope);
    }

    const ecs_entity_t *lookup_path = ecs_get_lookup_path(world);
    int32_t count = 0;
    while (lookup_path && lookup_path[count]) {
        count ++;
    }

    while (count --) {
        result = ecs_lookup_path_w_sep(
            world, lookup_path[count], name, NULL, NULL, false);
        if (flecs_script_is_callable(world, result)) {
            return result;
        }
    }

    return 0;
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
            symbol->sp = var->sp;
            return 0;
        }
    }

    if (explicit_var || !(lookup_kind & FlecsScriptLookupEntity)) {
        return -1;
    }

    ecs_world_t *world = script->world;
    bool callable = (lookup_kind & FlecsScriptLookupCallable) != 0;

    if (v && v->type_visitor && !from &&
        !(lookup_kind & FlecsScriptLookupDynamic))
    {
        int result = flecs_script_type_symbol_lookup(
            v->type_visitor, name, symbol);
        if (!result) {
            if (!callable || flecs_script_is_callable(world, symbol->entity)) {
                return 0;
            }

            *symbol = (flecs_script_symbol_t){ .slot = -1, .sp = -1 };
        }
    }

    ecs_entity_t result = 0;
    bool valid_path = flecs_script_valid_lookup_path(name);
    if (from && valid_path) {
        result = ecs_lookup_path_w_sep(
            world, from, name, NULL, NULL, false);
    } else if (valid_path) {
        result = ecs_lookup_path_w_sep(
            world, FlecsMeta, name, NULL, NULL, false);
        if (callable && !flecs_script_is_callable(world, result)) {
            result = 0;
        }

        if (!result && v) {
            if (callable) {
                result = flecs_script_lookup_callable(world, v->parent, name);
            } else {
                result = ecs_lookup_path_w_sep(
                    world, v->parent, name, NULL, NULL, true);
            }
        }

        if (!result && v) {
            int32_t i, using_count = ecs_vec_count(&v->r->using);
            ecs_entity_t *using = ecs_vec_first(&v->r->using);
            for (i = using_count - 1; i >= 0; i --) {
                result = ecs_lookup_path_w_sep(
                    world, using[i], name, NULL, NULL, false);
                if (callable && !flecs_script_is_callable(world, result)) {
                    result = 0;
                }
                if (result) {
                    break;
                }
            }
        }

        if (!result && desc && desc->lookup_action) {
            result = desc->lookup_action(world, name, desc->lookup_ctx);
            if (callable && !flecs_script_is_callable(world, result)) {
                result = 0;
            }
        }
    }

    if (!result) {
        return -1;
    }

    if (!v || !v->template_instance) {
        flecs_script_dependency_add(flecs_script_impl(
            ECS_CONST_CAST(ecs_script_t*, script)), result);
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

bool flecs_script_is_builtin(
    const ecs_world_t *world,
    ecs_entity_t e)
{
    return ecs_has_pair(world, e, EcsChildOf, EcsFlecsCore);
}

static bool flecs_script_is_script_scope(
    const ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t e)
{
    while (script) {
        if (script == e) {
            return true;
        }

        script = ecs_get_target(world, script, EcsChildOf, 0);
    }
    return false;
}

bool flecs_script_can_own_entity(
    const ecs_world_t *world,
    ecs_entity_t script,
    ecs_entity_t e)
{
    if (flecs_script_is_builtin(world, e)) {
        return false;
    }

    if (flecs_script_is_script_scope(world, script, e)) {
        return false;
    }

    if (!script) {
        return true;
    }

    if (ecs_has_id(world, e, EcsModule)) {
        return false;
    }

    ecs_entity_t owner = ecs_get_target(world, e, ecs_id(EcsScript), 0);
    if (owner && (owner != script)) {
        return false;
    }

    ecs_entity_t parent = ecs_get_parent(world, e);
    if (parent && !ecs_has_pair(world, parent, ecs_id(EcsScript), script)) {
        if (ecs_has(world, parent, EcsStruct) ||
            ecs_has(world, parent, EcsEnum) ||
            ecs_has(world, parent, EcsBitmask))
        {
            return false;
        }
    }

    return true;
}

static void flecs_script_apply_with(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t entity)
{
    ecs_script_with_value_t *with = ecs_vec_first(&v->r->with);
    int32_t i, count = ecs_vec_count(&v->r->with);
    for (i = 0; i < count; i ++) {
        ecs_value_t *value = &with[i].value;
        if (value->ptr) {
            const ecs_type_info_t *ti = with[i].ti;
            ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_set_id(v->world, entity, value->type,
                flecs_ito(size_t, ti->size), value->ptr);
        } else {
            ecs_add_id(v->world, entity, value->type);
        }
    }
}

ecs_entity_t flecs_script_new_entity(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t parent,
    const char *name,
    bool non_fragmenting_parent)
{
    ecs_entity_desc_t desc = {0};
    if (non_fragmenting_parent) {
        desc.id = ecs_new_w_parent(v->world, parent, name);
    } else {
        desc.parent = parent;
        desc.name = name;
    }

    ecs_entity_t result = ecs_entity_init(v->world, &desc);
    if (result && v->script_tag && flecs_script_can_own_entity(
        v->world, v->script_entity, result))
    {
        ecs_add_id(v->world, result, v->script_tag);
    }

    if (result && !v->template_instance) {
        flecs_script_dependency_add(v->base.script, result);
    }

    if (result) {
        flecs_script_reconcile_entered(v, result);
    }

    return result;
}

ecs_entity_t flecs_script_create_entity(
    ecs_script_eval_visitor_t *v,
    const char *name)
{
    ecs_entity_t result = flecs_script_new_entity(v, v->parent, name,
        v->entity && v->entity->node && v->entity->node->non_fragmenting_parent);
    if (result) {
        flecs_script_apply_with(v, result);
    }

    return result;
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

int flecs_script_eval_expr(
    ecs_script_eval_visitor_t *v,
    ecs_expr_node_t **expr_ptr,
    ecs_value_t *value)
{
    ecs_assert(*expr_ptr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert((*expr_ptr)->type_info != NULL || !(*expr_ptr)->type,
        ECS_INTERNAL_ERROR, NULL);

    ecs_expr_eval_desc_t desc = flecs_script_expr_desc(v, value->type);
    return flecs_expr_visit_eval(
        &v->base.script->pub, *expr_ptr, &desc, value);
}

static void flecs_script_eval_scope_enter(
    ecs_script_eval_visitor_t *v,
    ecs_script_scope_t *node,
    flecs_script_scope_state_t *state)
{
    state->parent = v->parent;
    state->scope_slot = v->scope_slot;
    v->scope_slot = node->scope_slot;
    if (node->scope_slot >= 0 &&
        node->scope_slot < ecs_vec_count(&v->state->scope_slots))
    {
        ecs_vec_get_t(&v->state->scope_slots,
            int32_t, node->scope_slot)[0] = v->visit;
    }

    for (int32_t i = v->base.depth - 2; i >= 0; i --) {
        if (v->base.nodes[i]->kind == EcsAstScope) {
            node->parent = (ecs_script_scope_t*)v->base.nodes[i];
            break;
        }
    }

    v->vars = flecs_script_vars_push(v->vars, &v->r->stack, v->r->allocator);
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

static void flecs_script_add_entity_kind(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t entity,
    ecs_entity_t kind,
    bool w_expr)
{
    ecs_world_t *world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(v->world));
    ecs_stage_t *stage = world->stages[0];
    const ecs_stage_ensure_t *ensure_add = stage->ensure_add;
    ecs_stage_ensure_t ensure_add_type = { entity, { &kind, 1 } };
    if (w_expr) {
        stage->ensure_add = &ensure_add_type;
    }

    ecs_add_id(v->world, entity, kind);
    stage->ensure_add = ensure_add;
}

void flecs_script_scope_add_ids(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t entity,
    ecs_script_scope_t *scope,
    const ecs_id_t *ids,
    int32_t count)
{
    ecs_world_t *world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(v->world));
    ecs_stage_t *stage = world->stages[0];
    const ecs_stage_ensure_t *ensure_add = stage->ensure_add;
    ecs_stage_ensure_t ensure_add_type = { entity, {
        ecs_vec_first_t(&scope->set_components, ecs_id_t),
        ecs_vec_count(&scope->set_components)
    }};
    if (ensure_add_type.ids.count) {
        stage->ensure_add = &ensure_add_type;
    }

    flecs_add_ids(v->world, entity, ids, count);
    stage->ensure_add = ensure_add;
}

static ecs_entity_t flecs_script_create_entity_wo_ids(
    ecs_script_eval_visitor_t *v,
    const char *name,
    bool apply_with)
{
    if (apply_with) {
        return flecs_script_create_entity(v, name);
    }

    return flecs_script_new_entity(v, v->parent, name,
        v->entity && v->entity->node && v->entity->node->non_fragmenting_parent);
}

static ecs_entity_t flecs_script_create_entity_w_ids(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    flecs_script_entity_state_t *state,
    const char *name,
    bool apply_with)
{
    ecs_script_scope_t *scope = node->scope;
    ecs_entity_t kind = state->eval_kind;
    int32_t component_count = scope ? ecs_vec_count(&scope->components) : 0;
    int32_t set_count = scope ? ecs_vec_count(&scope->set_components) : 0;

    if (ecs_is_stage(v->world) || !v->parent || v->script_tag ||
        !v->entity || !v->entity->node ||
        !v->entity->node->non_fragmenting_parent ||
        ecs_vec_count(&v->r->with) || ecs_vec_count(&v->r->annot) ||
        (component_count + 2) > FLECS_ID_DESC_MAX ||
        (set_count + 1) > FLECS_ID_DESC_MAX)
    {
        return flecs_script_create_entity_wo_ids(v, name, apply_with);
    }

    if (kind && (ecs_id_is_wildcard(kind) || ((node->kind_symbol != -1 ||
        node->kind_sp != -1) && !ecs_is_alive(v->world, kind))))
    {
        return flecs_script_create_entity_wo_ids(v, name, apply_with);
    }

    ecs_id_t ids[FLECS_ID_DESC_MAX];
    int32_t count = 0;
    if (v->body_template) {
        ids[count ++] = ecs_pair(EcsScriptTemplate, v->body_template);
    }

    if (kind) {
        ids[count ++] = kind;
    }

    if (component_count) {
        ecs_os_memcpy_n(&ids[count], ecs_vec_first(&scope->components),
            ecs_id_t, component_count);
        count += component_count;
    }

    ecs_id_t set_ids_array[FLECS_ID_DESC_MAX];
    ecs_type_t set_ids = {
        .array = set_count
            ? ecs_vec_first_t(&scope->set_components, ecs_id_t) : NULL,
        .count = set_count
    };

    if (kind && node->kind_w_expr) {
        if (set_count) {
            ecs_os_memcpy_n(set_ids_array, set_ids.array, ecs_id_t, set_count);
        }
        set_ids_array[set_count] = kind;
        set_ids.array = set_ids_array;
        set_ids.count = set_count + 1;
    }

    bool created = false;
    ecs_entity_t result = flecs_new_w_parent_w_ids(
        v->world, v->parent, name, ids, count, &set_ids, &created);
    state->ids_added = created;
    if (result && !v->template_instance) {
        flecs_script_dependency_add(v->base.script, result);
    }

    return result;
}

static ecs_entity_t flecs_script_eval_create_entity(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    flecs_script_entity_state_t *state,
    const char *name,
    bool apply_with)
{
    if (v->bulk) {
        ecs_entity_t result = flecs_script_ir_bulk_create(v, node, state, name);
        if (result) {
            return result;
        }
    }

    return flecs_script_create_entity_w_ids(
        v, node, state, name, apply_with);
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

static bool flecs_script_order_scope_owns(
    ecs_script_eval_visitor_t *v,
    const ecs_script_scope_t *scope,
    ecs_entity_t entity);

static bool flecs_script_order_stmt_owns(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    ecs_entity_t entity)
{
    switch(node->kind) {
    case EcsAstFor: {
        const ecs_script_for_t *loop = (const ecs_script_for_t*)node;
        if (loop->for_slot >= 0 &&
            loop->for_slot < ecs_vec_count(&v->state->for_slots) &&
            flecs_script_for_slot_tracked(ecs_vec_get_t(&v->state->for_slots,
                ecs_script_for_slot_t, loop->for_slot), entity))
        {
            return true;
        }

        return flecs_script_order_scope_owns(v, loop->scope, entity);
    }
    case EcsAstIf: {
        const ecs_script_if_t *cond = (const ecs_script_if_t*)node;
        return flecs_script_order_scope_owns(v, cond->if_true, entity) ||
            flecs_script_order_scope_owns(v, cond->if_false, entity);
    }
    case EcsAstWith:
        return flecs_script_order_scope_owns(
            v, ((const ecs_script_with_t*)node)->scope, entity);
    case EcsAstPairScope:
        return flecs_script_order_scope_owns(
            v, ((const ecs_script_pair_scope_t*)node)->scope, entity);
    case EcsAstScope:
        return flecs_script_order_scope_owns(
            v, (const ecs_script_scope_t*)node, entity);
    default:
        return false;
    }
}

static bool flecs_script_order_scope_owns(
    ecs_script_eval_visitor_t *v,
    const ecs_script_scope_t *scope,
    ecs_entity_t entity)
{
    if (!scope) {
        return false;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (flecs_script_order_stmt_owns(v, stmts[i], entity)) {
            return true;
        }
    }

    return false;
}

static ecs_entity_t flecs_script_order_scope_child(
    ecs_script_eval_visitor_t *v,
    const ecs_script_scope_t *scope,
    const ecs_entities_t *children,
    ecs_entity_t parent,
    bool last);

/* Find the child of parent that a statement produced, the last one in the
 * order of the children when last is true, otherwise the first one. */
static ecs_entity_t flecs_script_order_stmt_child(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    const ecs_entities_t *children,
    ecs_entity_t parent,
    bool last)
{
    switch(node->kind) {
    case EcsAstEntity: {
        const ecs_script_entity_t *entity = (const ecs_script_entity_t*)node;
        if (entity->symbol == -1) {
            return 0;
        }

        ecs_entity_t e = flecs_script_symbol_entity(v, entity->symbol);
        if (e && ecs_is_alive(v->world, e) &&
            ecs_get_target(v->world, e, EcsChildOf, 0) == parent)
        {
            return e;
        }

        return 0;
    }
    case EcsAstFor: {
        int32_t i, count = children->count;
        for (i = 0; i < count; i ++) {
            ecs_entity_t e = children->ids[last ? count - 1 - i : i];
            if (flecs_script_order_stmt_owns(v, node, e)) {
                return e;
            }
        }

        return 0;
    }
    case EcsAstIf: {
        const ecs_script_if_t *cond = (const ecs_script_if_t*)node;
        ecs_entity_t e = flecs_script_order_scope_child(
            v, cond->if_true, children, parent, last);
        if (!e) {
            e = flecs_script_order_scope_child(
                v, cond->if_false, children, parent, last);
        }

        return e;
    }
    case EcsAstWith:
        return flecs_script_order_scope_child(v,
            ((const ecs_script_with_t*)node)->scope, children, parent, last);
    case EcsAstPairScope:
        return flecs_script_order_scope_child(v,
            ((const ecs_script_pair_scope_t*)node)->scope, children, parent,
                last);
    case EcsAstScope:
        return flecs_script_order_scope_child(v,
            (const ecs_script_scope_t*)node, children, parent, last);
    default:
        return 0;
    }
}

static ecs_entity_t flecs_script_order_scope_child(
    ecs_script_eval_visitor_t *v,
    const ecs_script_scope_t *scope,
    const ecs_entities_t *children,
    ecs_entity_t parent,
    bool last)
{
    if (!scope) {
        return 0;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t i, count = ecs_vec_count(&scope->stmts);
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = flecs_script_order_stmt_child(v,
            stmts[last ? count - 1 - i : i], children, parent, last);
        if (e) {
            return e;
        }
    }

    return 0;
}

/* Find the statement of an outer scope that contains scope as a scope of its
 * own, for statements that keep the parent of the entities in scope. */
static int32_t flecs_script_order_scope_index(
    const ecs_script_scope_t *outer,
    const ecs_script_scope_t *scope)
{
    ecs_script_node_t **stmts = ecs_vec_first(&outer->stmts);
    int32_t i, count = ecs_vec_count(&outer->stmts);
    for (i = 0; i < count; i ++) {
        const ecs_script_node_t *node = stmts[i];
        bool found = false;
        switch(node->kind) {
        case EcsAstFor:
            found = ((const ecs_script_for_t*)node)->scope == scope;
            break;
        case EcsAstIf:
            found = ((const ecs_script_if_t*)node)->if_true == scope ||
                ((const ecs_script_if_t*)node)->if_false == scope;
            break;
        case EcsAstWith:
            found = ((const ecs_script_with_t*)node)->scope == scope;
            break;
        case EcsAstPairScope:
            found = ((const ecs_script_pair_scope_t*)node)->scope == scope;
            break;
        case EcsAstScope:
            found = (const ecs_script_scope_t*)node == scope;
            break;
        default:
            break;
        }

        if (found) {
            return i;
        }
    }

    return -1;
}

/* Find the closest existing child of parent that is declared before (or after)
 * the statement at index in scope, in the scope or in the scopes around it that
 * declare children of the same parent. */
static ecs_entity_t flecs_script_order_sibling(
    ecs_script_eval_visitor_t *v,
    const ecs_script_scope_t *scope,
    int32_t index,
    const ecs_entities_t *children,
    ecs_entity_t parent,
    bool before)
{
    while (scope) {
        ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
        int32_t i, count = ecs_vec_count(&scope->stmts);
        if (before) {
            for (i = index - 1; i >= 0; i --) {
                ecs_entity_t e = flecs_script_order_stmt_child(
                    v, stmts[i], children, parent, true);
                if (e) {
                    return e;
                }
            }
        } else {
            for (i = index + 1; i < count; i ++) {
                ecs_entity_t e = flecs_script_order_stmt_child(
                    v, stmts[i], children, parent, false);
                if (e) {
                    return e;
                }
            }
        }

        const ecs_script_scope_t *outer = scope->parent;
        if (!outer) {
            break;
        }

        index = flecs_script_order_scope_index(outer, scope);
        if (index == -1) {
            break;
        }

        scope = outer;
    }

    return 0;
}

/* Count the ordered children of the parent of the entities a statement
 * creates, when a reactive update that creates one has to place it in the
 * order of the declarations. Returns -1 when no entity has to be placed. */
static int32_t flecs_script_order_count(
    const ecs_script_eval_visitor_t *v)
{
    ecs_world_t *world = v->world;
    if (v->input == UINT64_MAX || !v->parent || ecs_is_stage(world) ||
        (world->flags & (EcsWorldReadonly|EcsWorldMultiThreaded)))
    {
        return -1;
    }

    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_childof(v->parent));
    if (!cr || (cr->flags & (EcsIdOrderedChildren|EcsIdPrefabChildren)) !=
        EcsIdOrderedChildren)
    {
        return -1;
    }

    return ecs_vec_count(&cr->pair->ordered_children);
}

/* Move an entity that a reactive update created to the position its
 * declaration has among the children that the script declares: after the
 * closest existing child declared before it, or before the closest one
 * declared after it. */
static void flecs_script_order_place(
    ecs_script_eval_visitor_t *v,
    const ecs_script_entity_t *node,
    ecs_entity_t entity,
    int32_t prev_count)
{
    ecs_world_t *world = v->world;
    ecs_entity_t parent = v->parent;
    const ecs_script_scope_t *scope = node->scope ? node->scope->parent : NULL;
    if (!scope || ecs_get_target(world, entity, EcsChildOf, 0) != parent) {
        return;
    }

    ecs_entities_t children = ecs_get_ordered_children(world, parent);
    if (children.count != prev_count + 1 || children.count < 2 ||
        children.ids[children.count - 1] != entity)
    {
        return;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    int32_t index, count = ecs_vec_count(&scope->stmts);
    for (index = 0; index < count; index ++) {
        if (stmts[index] == (const ecs_script_node_t*)node) {
            break;
        }
    }

    if (index == count) {
        return;
    }

    ecs_entities_t others = { .ids = children.ids,
        .count = children.count - 1 };
    int32_t at = -1, i;
    ecs_entity_t sibling = flecs_script_order_sibling(
        v, scope, index, &others, parent, true);
    if (sibling) {
        for (i = 0; i < others.count; i ++) {
            if (others.ids[i] == sibling) {
                at = i + 1;
                break;
            }
        }
    } else {
        sibling = flecs_script_order_sibling(
            v, scope, index, &others, parent, false);
        for (i = 0; sibling && i < others.count; i ++) {
            if (others.ids[i] == sibling) {
                at = i;
                break;
            }
        }
    }

    if (at == -1 || at == others.count) {
        return;
    }

    ecs_entity_t *result = flecs_alloc_n(
        &world->allocator, ecs_entity_t, children.count);
    ecs_os_memcpy_n(result, others.ids, ecs_entity_t, at);
    result[at] = entity;
    ecs_os_memcpy_n(&result[at + 1], &others.ids[at], ecs_entity_t,
        others.count - at);
    ecs_set_child_order(world, parent, result, children.count);
    flecs_free_n(&world->allocator, ecs_entity_t, children.count, result);
}

int flecs_script_eval_entity_enter_w_name(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    const ecs_value_t *name,
    flecs_script_entity_state_t *state)
{
    state->node = node;
    state->eval = 0;
    state->eval_kind = 0;
    state->prev_entity = v->entity;
    state->prev_is_with_scope = v->is_with_scope;
    state->prev_template_entity = v->template_entity;
    state->prev_force = v->force;
    state->prev_run_all = v->run_all;
    state->symbol = -1;
    state->for_slot = -1;
    state->created = false;
    state->ids_added = false;
    state->pending = false;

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

    if (node->symbol != -1) {
        state->symbol = flecs_script_symbol_runtime_slot(v, node->symbol);
        state->eval = flecs_script_symbol_entity(v, node->symbol);
        if (state->eval && (!ecs_is_alive(v->world, state->eval) ||
            (v->bulk && !ecs_get_table(v->world, state->eval)) ||
            ecs_get_target(v->world, state->eval, EcsChildOf, 0) != v->parent))
        {
            state->eval = 0;
        }
    } else if (node->eval && ecs_is_alive(v->world, node->eval)) {
        state->eval = node->eval;
    }

    bool apply_with = state->eval != 0;
    uint64_t for_key = 0;
    if (node->name_expr) {
        bool is_ref = name && name->type == ecs_id(ecs_entity_t);
        if (!name || (!is_ref && !*(char**)name->ptr)) {
            flecs_script_eval_error(v, node, "failed to evaluate entity name");
            return -1;
        }

        int32_t order_count = is_ref ? -1 : flecs_script_order_count(v);
        ecs_entity_t eval = is_ref
            ? *(ecs_entity_t*)name->ptr
            : flecs_script_eval_create_entity(
                v, node, state, *(char**)name->ptr, false);
        if (!eval) {
            return -1;
        }

        if (order_count != -1) {
            flecs_script_order_place(v, node, eval, order_count);
        }

        bool known = state->eval == eval;
        if (!known && v->for_slot >= 0 &&
            v->for_slot < ecs_vec_count(&v->state->for_slots))
        {
            known = flecs_script_for_slot_tracked(ecs_vec_get_t(
                &v->state->for_slots, ecs_script_for_slot_t, v->for_slot),
                eval);
        }

        if (v->force || !known) {
            flecs_script_apply_with(v, eval);
        }

        if (!is_ref && state->eval && state->eval != eval &&
            ecs_is_alive(v->world, state->eval))
        {
            ecs_delete(v->world, state->eval);
        }

        state->eval = eval;
        state->created = true;
    } else if (!state->eval) {
        ecs_script_for_slot_t *for_slot = NULL;
        if (!node->name && v->for_slot >= 0 &&
            v->for_slot < ecs_vec_count(&v->state->for_slots))
        {
            for_slot = ecs_vec_get_t(
                &v->state->for_slots, ecs_script_for_slot_t, v->for_slot);
            for_key = flecs_script_for_key(v->for_key, (uintptr_t)node);
            state->eval = flecs_script_for_slot_find(
                v->world, for_slot, &for_key, v->parent, v->visit);
            apply_with = state->eval != 0;
        }

        if (!state->eval) {
            int32_t order_count = flecs_script_order_count(v);
            state->eval = flecs_script_eval_create_entity(
                v, node, state, node->name, true);
            state->created = true;
            if (order_count != -1 && state->eval) {
                flecs_script_order_place(v, node, state->eval, order_count);
            }
        }
    }

    if (apply_with && !node->name_expr && v->force) {
        flecs_script_apply_with(v, state->eval);
    }

    if (v->for_order && !(node->name_expr &&
        name->type == ecs_id(ecs_entity_t)))
    {
        flecs_script_for_order_add(v, state->eval);
    }

    if (node->symbol != -1) {
        flecs_script_symbol_set(v, node->symbol, state->eval);
    }

    if (v->for_slot >= 0 &&
        v->for_slot < ecs_vec_count(&v->state->for_slots) &&
        (state->pending || !flecs_script_is_builtin(v->world, state->eval)))
    {
        ecs_script_for_slot_t *for_slot = ecs_vec_get_t(
            &v->state->for_slots, ecs_script_for_slot_t, v->for_slot);
        ecs_script_for_dep_t producer = flecs_script_for_dep(v, &node->node);
        if (flecs_script_for_slot_track(v->world, for_slot, state->eval,
            for_key, &producer, state->pending &&
                (node->name || node->name_expr)))
        {
            state->for_slot = v->for_slot;
            if (!v->force && !state->pending &&
                flecs_script_for_slot_sync_components(
                    v->world, for_slot, state->eval))
            {
                v->run_all = true;
            }
        }
    }

    if (v->body_template && !state->ids_added &&
        (state->created || v->force))
    {
        ecs_add_pair(
            v->world, state->eval, EcsScriptTemplate, v->body_template);
    }

    v->entity = state;

    if (state->eval_kind && !state->ids_added && flecs_script_eval_force(
        v, &node->node, state->created || v->force))
    {
        if (state->eval_kind == state->eval && flecs_script_self_template_check(
            v, node, state->eval_kind, node->kind))
        {
            goto error;
        }

        if (ecs_id_is_wildcard(state->eval_kind)) {
            flecs_script_eval_error(v, node,
                "cannot use wildcard '%s' as kind of entity '%s'",
                node->kind, node->name);
            goto error;
        }

        flecs_script_add_entity_kind(
            v, state->eval, state->eval_kind, node->kind_w_expr);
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

    v->is_with_scope = false;
    v->template_entity = 0;
    v->force = flecs_script_eval_force(v, &node->node, state->prev_force);

    return 0;
error:
    v->entity = state->prev_entity;
    v->force = state->prev_force;
    v->run_all = state->prev_run_all;
    return -1;
}

int flecs_script_eval_entity_enter(
    ecs_script_eval_visitor_t *v,
    ecs_script_entity_t *node,
    flecs_script_entity_state_t *state)
{
    ecs_value_t name = {0};
    if (node->name_expr) {
        name.type = node->name_expr->type;
        if (flecs_script_eval_expr(v, &node->name_expr, &name)) {
            return -1;
        }
    }

    int result = flecs_script_eval_entity_enter_w_name(
        v, node, name.ptr ? &name : NULL, state);
    if (name.ptr) {
        ecs_ptr_free(v->world, name.type, name.ptr);
    }

    return result;
}

void flecs_script_eval_entity_leave(
    ecs_script_eval_visitor_t *v,
    flecs_script_entity_state_t *state)
{
    ecs_script_entity_t *node = state->node;

    v->template_entity = state->prev_template_entity;
    v->is_with_scope = state->prev_is_with_scope;
    v->force = state->prev_force;
    v->run_all = state->prev_run_all;

    if (state->eval_kind) {
        if (!node->kind_w_expr) {
            if (ecs_get_type_info(v->world, state->eval_kind) != NULL) {
                ecs_modified_id(v->world, state->eval, state->eval_kind);
            }
        }
    }

    v->entity = state->prev_entity;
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

bool flecs_script_can_default_ctor(
    ecs_world_t *world,
    ecs_id_t component)
{
    /* Check if tag is a component, and if so, if it can be default 
     * constructed. */
    ecs_entity_t type = ecs_get_typeid(world, component);
    if (type) {
        const ecs_type_info_t *ti = ecs_get_type_info(world, type);
        ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
        if (ti->hooks.flags & ECS_TYPE_HOOK_CTOR_ILLEGAL) {
            return false;
        }
    }

    return true;
}

bool flecs_script_component_retained(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    ecs_entity_t src,
    ecs_id_t component)
{
    if (v->force || (node->input & v->input) ||
        flecs_script_internal_changed(v, &node->internal))
    {
        return false;
    }

    if (!v->entity || src != v->entity->eval || v->entity->for_slot < 0 ||
        v->entity->for_slot >= ecs_vec_count(&v->state->for_slots))
    {
        return false;
    }

    return flecs_script_for_slot_retain_component(ecs_vec_get_t(
        &v->state->for_slots, ecs_script_for_slot_t, v->entity->for_slot),
        src, component, node, v->visit);
}

void flecs_script_track_component(
    ecs_script_eval_visitor_t *v,
    const ecs_script_node_t *node,
    int32_t component_slot,
    ecs_id_t component)
{
    if (v->entity && v->entity->for_slot >= 0 &&
        v->entity->for_slot < ecs_vec_count(&v->state->for_slots))
    {
        ecs_script_for_dep_t dep = flecs_script_for_dep(v, node);
        flecs_script_for_slot_track_component(ecs_vec_get_t(
            &v->state->for_slots, ecs_script_for_slot_t, v->entity->for_slot),
            v->entity->eval, component, &dep);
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
}

static int flecs_script_default_ctor_check(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const ecs_script_id_t *id,
    ecs_id_t eval)
{
    if (flecs_script_can_default_ctor(v->world, eval)) {
        return 0;
    }

    if (id->second) {
        flecs_script_eval_error(v, node,
            "cannot add (%s, %s), type is not default constructible",
            id->first, id->second);
    } else {
        flecs_script_eval_error(v, node,
            "cannot add %s, type is not default constructible", id->first);
    }

    return -1;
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

    void *value = ecs_os_alloca(ti->size);
    if (!flecs_type_info_ctor(value, 1, ti)) {
        ecs_os_memset(value, 0, ti->size);
    }

    int result = flecs_script_template_ref_apply(
        v->world, v->id_ref, ti, value);
    if (!result) {
        ecs_set_id(v->world, src, id, flecs_itosize(ti->size), value);
    }

    flecs_type_info_dtor(value, 1, ti);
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

int flecs_script_eval_tag_id(
    ecs_script_eval_visitor_t *v,
    const ecs_script_tag_t *node,
    ecs_id_t id,
    bool resolved)
{
    if (id == ecs_id(EcsParent)) {
        flecs_script_eval_error(v, node,
            "Parent component cannot be added as tag (set to valid parent)");
        return -1;
    }

    if (node->id.interface && id && !ECS_IS_PAIR(id) &&
        !ecs_is_alive(v->world, id))
    {
        flecs_script_eval_interface_id(v, node, &node->id, &id);
        return -1;
    }

    if (!resolved && flecs_script_default_ctor_check(v, node, &node->id, id)) {
        return -1;
    }

    ecs_assert(v->entity != NULL, ECS_INTERNAL_ERROR, NULL);

    if (v->entity->eval_kind == ecs_id(EcsStruct) && ECS_IS_PAIR(id) &&
        ECS_PAIR_FIRST(id) == EcsIsA &&
        flecs_script_eval_struct_base(v, node, id))
    {
        return -1;
    }

    ecs_entity_t src = flecs_script_get_src(v->world, v->entity->eval, id);
    if (node->id.interface && v->id_ref && v->id_ref->ptr) {
        if (flecs_script_set_template_ref(v, node, src, id)) {
            return -1;
        }
    } else if (!flecs_script_reconcile_retained(v, node, src, id)) {
        ecs_add_id(v->world, src, id);
    }

    flecs_script_track_component(v, &node->node, node->component_slot, id);
    return 0;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_tag(
    ecs_script_eval_visitor_t *v,
    ecs_script_tag_t *node)
{
    bool resolved = node->id.eval != 0;
    if (flecs_script_eval_id(v, node, &node->id)) {
        return -1;
    }

    return flecs_script_eval_tag_id(v, node, node->id.eval, resolved);
}

int flecs_script_eval_component_check(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id,
    bool resolved)
{
    if (!resolved && flecs_script_default_ctor_check(v, node, &node->id, id)) {
        return -1;
    }

    ecs_assert(v->entity != NULL, ECS_INTERNAL_ERROR, NULL);
    if (flecs_script_get_src(v->world, v->entity->eval, id) == id) {
        return flecs_script_self_template_check(v, node, id, node->id.first);
    }

    return 0;
}

int flecs_script_eval_partial_check(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id,
    bool check_released)
{
    ecs_entity_t src = flecs_script_get_src(v->world, v->entity->eval, id);
    if (!ecs_has_id(v->world, src, id) ||
        (check_released && flecs_script_component_released(v, src, id)))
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

    ecs_script_visitor_ctx_t ctx = {
        .world = v->world,
        .entity = v->entity->eval,
        .kind = id,
        .initializer = (ecs_expr_initializer_t*)node->expr,
        .eval = v,
        .ctx = visitor->ctx
    };

    ecs_assert(visitor->visit != NULL, ECS_INVALID_OPERATION,
        "EcsScriptVisitor component without visit callback");

    return visitor->visit(&ctx);
}

int flecs_script_eval_component_add(
    ecs_script_eval_visitor_t *v,
    const ecs_script_component_t *node,
    ecs_id_t id)
{
    ecs_entity_t src = flecs_script_get_src(v->world, v->entity->eval, id);
    if (node->id.interface) {
        if (flecs_script_set_template_ref(v, node, src, id)) {
            return -1;
        }
    } else if (!flecs_script_reconcile_retained(v, node, src, id)) {
        ecs_add_id(v->world, src, id);
    }

    flecs_script_track_component(v, &node->node, node->component_slot, id);
    return 0;
}

static int flecs_script_eval_component(
    ecs_script_eval_visitor_t *v,
    ecs_script_component_t *node)
{
    bool resolved = node->id.eval != 0;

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

    if (flecs_script_eval_component_check(v, node, node->id.eval, resolved)) {
        return -1;
    }

    if (node->is_partial &&
        flecs_script_eval_partial_check(v, node, node->id.eval, true))
    {
        return -1;
    }

    ecs_entity_t src = flecs_script_get_src(
        v->world, v->entity->eval, node->id.eval);

    if (node->expr) {
        if (flecs_script_component_retained(
            v, &node->node, src, node->id.eval))
        {
            return 0;
        }

        const ecs_type_info_t *ti = flecs_script_get_type_info(
            v, node, node->id.eval);
        if (!ti) {
            return -1;
        }

        bool needs_set = ti->hooks.on_replace != NULL;

        const void *existing = NULL;
        if (node->is_partial) {
            existing = ecs_get_id(v->world, src, node->id.eval);
        }

        /* Evaluate into temporary storage. Evaluating the expression can move
         * the entity, which would invalidate a pointer into the component
         * storage while members are still being assigned. */
        ecs_value_t value = {
            .ptr = ecs_os_alloca(ti->size),
            .type = ti->component
        };

        /* For full assignments, assign entire value including members not set
         * by expression. This prevents uninitialized or unexpected values. For
         * partial assignments, members not set by the expression keep the
         * existing component value. */
        if (!ti->hooks.ctor) {
            ecs_os_memset(value.ptr, 0, ti->size);
        } else {
            flecs_type_info_ctor(value.ptr, 1, ti);
        }

        if (node->id.interface && v->id_ref && v->id_ref->ptr) {
            if (flecs_script_template_ref_apply(
                v->world, v->id_ref, ti, value.ptr))
            {
                flecs_type_info_dtor(value.ptr, 1, ti);
                return -1;
            }
        } else if (existing) {
            ecs_ptr_copy_w_type_info(v->world, ti, value.ptr, existing);
        }

        if (!src) {
            flecs_script_eval_error(v, node,
                "cannot set component '%s' on invalid entity", node->id.first);
            flecs_type_info_dtor(value.ptr, 1, ti);
            return -1;
        }

        if (flecs_script_eval_expr(v, &node->expr, &value)) {
            flecs_type_info_dtor(value.ptr, 1, ti);
            return -1;
        }

        if (flecs_script_reconcile_unchanged(
            v, node, src, node->id.eval, ti, value.ptr))
        {
            flecs_type_info_dtor(value.ptr, 1, ti);
        } else if (needs_set) {
            ecs_set_id(v->world, src, node->id.eval,
                flecs_itosize(ti->size), value.ptr);
            flecs_type_info_dtor(value.ptr, 1, ti);
        } else {
            void *dst = ecs_ensure_id(v->world, src, node->id.eval,
                flecs_ito(size_t, ti->size));
            flecs_type_info_move_dtor(dst, value.ptr, 1, ti);
            ecs_modified_id(v->world, src, node->id.eval);
        }
    } else {
        return flecs_script_eval_component_add(v, node, node->id.eval);
    }

    flecs_script_track_component(
        v, &node->node, node->component_slot, node->id.eval);

    return 0;
}

int flecs_script_eval_with_tag_id(
    ecs_script_eval_visitor_t *v,
    const ecs_script_tag_t *node,
    ecs_id_t id)
{
    if (node->id.interface && v->id_ref && v->id_ref->ptr) {
        const ecs_type_info_t *ti = flecs_script_get_type_info(v, node, id);
        if (!ti) {
            return -1;
        }

        ecs_value_t *value = flecs_script_with_append(v, ti);
        value->type = id;
        value->ptr = flecs_stack_alloc(&v->r->stack, ti->size, ti->alignment);
        flecs_type_info_ctor(value->ptr, 1, ti);
        return flecs_script_template_ref_apply(
            v->world, v->id_ref, ti, value->ptr);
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

    flecs_type_info_ctor(value->ptr, 1, ti);

    if (node->id.interface && flecs_script_template_ref_apply(
        v->world, v->id_ref, ti, value->ptr))
    {
        return -1;
    }

    if (flecs_script_eval_expr(v, &node->expr, value)) {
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

    int32_t depth = v->base.depth;
    ecs_script_node_t **nodes = ecs_vec_first(&node->expressions->stmts);
    int32_t i, count = ecs_vec_count(&node->expressions->stmts);
    ecs_assert(depth + 1 < ECS_SCRIPT_VISIT_MAX_DEPTH,
        ECS_INTERNAL_ERROR, NULL);
    v->base.nodes[v->base.depth ++] = (ecs_script_node_t*)node->expressions;
    for (i = 0; i < count; i ++) {
        v->base.prev = i ? nodes[i - 1] : NULL;
        v->base.next = i + 1 < count ? nodes[i + 1] : NULL;
        ecs_assert(v->base.depth < ECS_SCRIPT_VISIT_MAX_DEPTH,
            ECS_INTERNAL_ERROR, NULL);
        v->base.nodes[v->base.depth ++] = nodes[i];
        if (flecs_script_eval_node(&v->base, nodes[i])) {
            v->base.depth = depth;
            flecs_script_eval_with_leave(v, state);
            return -1;
        }

        v->base.depth --;
    }

    v->base.depth = depth;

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
    ecs_assert(node->eval != 0, ECS_INTERNAL_ERROR, NULL);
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

static bool flecs_script_computed_equals(
    const ecs_type_info_t *ti,
    const void *a,
    const void *b)
{
    if (ti->hooks.equals && !(ti->hooks.flags & ECS_TYPE_HOOK_EQUALS_ILLEGAL)) {
        return flecs_type_info_equals(a, b, ti);
    }

    if (!ti->hooks.ctor && !ti->hooks.copy && !ti->hooks.move &&
        !ti->hooks.dtor)
    {
        return !ecs_os_memcmp(a, b, ti->size);
    }

    return false;
}

bool flecs_script_internal_ext_changed(
    const ecs_vec_t *changed,
    const uint64_t *ext)
{
    const uint64_t *words = changed->array;
    int32_t i, first = (int32_t)ext[0], count = (int32_t)ext[1];
    if (first + count > changed->count) {
        count = changed->count - first;
    }

    for (i = 0; i < count; i ++) {
        if (ext[i + 2] & words[first + i]) {
            return true;
        }
    }

    return false;
}

bool flecs_script_computed_store(
    ecs_script_eval_visitor_t *v,
    ecs_script_computed_t *slot,
    int32_t index,
    const ecs_type_info_t *ti,
    const void *value)
{
    bool changed = true;
    if (!slot->ptr) {
        slot->ptr = ecs_os_malloc(ti->size);
        flecs_type_info_ctor(slot->ptr, 1, ti);
        slot->ti = ti;
    } else if (slot->ti != ti) {
        if (slot->ti && slot->ti->hooks.dtor) {
            flecs_type_info_dtor(slot->ptr, 1, slot->ti);
        }

        ecs_os_free(slot->ptr);
        slot->ptr = ecs_os_malloc(ti->size);
        flecs_type_info_ctor(slot->ptr, 1, ti);
        slot->ti = ti;
        slot->valid = false;
    } else if (slot->valid) {
        changed = !flecs_script_computed_equals(ti, slot->ptr, value);
    }

    if (changed) {
        if (ti->hooks.copy) {
            ti->hooks.copy(slot->ptr, value, 1, ti);
        } else {
            ecs_os_memcpy(slot->ptr, value, ti->size);
        }

        if (index < FLECS_SCRIPT_INTERNAL_BITS) {
            v->internal |= (uint64_t)1 << index;
        } else {
            ecs_vec_t *words = &v->state->computed_changed;
            if (!(v->internal & FLECS_SCRIPT_INTERNAL_EXT)) {
                ecs_os_memset_n(words->array, 0, uint64_t, words->count);
                v->internal |= FLECS_SCRIPT_INTERNAL_EXT;
            }

            int32_t bit = index - FLECS_SCRIPT_INTERNAL_BITS;
            ecs_assert(bit / 64 < words->count, ECS_INTERNAL_ERROR, NULL);
            ((uint64_t*)words->array)[bit / 64] |= (uint64_t)1 << (bit % 64);
        }
    }

    slot->valid = true;
    return changed;
}

static ecs_script_var_t* flecs_script_const_declare(
    ecs_script_eval_visitor_t *v,
    ecs_script_var_node_t *node)
{
    ecs_script_var_t *var = ecs_script_vars_declare(v->vars,
        v->template_entity ? NULL : node->name);
    if (!var) {
        flecs_script_eval_error(v, node,
            "variable '%s' redeclared", node->name);
    }

    return var;
}

int flecs_script_eval_const_cached(
    ecs_script_eval_visitor_t *v,
    ecs_script_var_node_t *node)
{
    ecs_script_computed_t *slot = flecs_script_computed_get(v, node);
    ecs_assert(slot != NULL && slot->valid, ECS_INTERNAL_ERROR, NULL);
    ecs_script_var_t *var = flecs_script_const_declare(v, node);
    if (!var) {
        return -1;
    }

    flecs_script_const_var_init(
        var, slot->ti, node->eval_type, slot->ptr, false);
    return 0;
}

int flecs_script_eval_const(
    ecs_script_eval_visitor_t *v,
    ecs_script_var_node_t *node,
    bool export)
{
    const char *kind_str =
        node->node.kind == EcsAstExportMut ? "mut" : "const";

    /* Declare variable. If this variable is declared while instantiating a
     * template, the variable sp has already been resolved in all expressions
     * that used it, so we don't need to create the variable with a name. */
    ecs_script_var_t *var = NULL;
    if (!export) {
        var = flecs_script_const_declare(v, node);
        if (!var) {
            return -1;
        }
    }

    ecs_entity_t type = node->eval_type;
    ecs_assert(type != 0, ECS_INTERNAL_ERROR, NULL);
    const ecs_type_info_t *ti = ecs_get_type_info(v->world, type);
    if (!ti) {
        flecs_script_eval_error(v, node,
            "invalid type %s for variable '%s'",
            flecs_errstr(ecs_get_path(v->world, type)), node->name);
        return -1;
    }

    ecs_value_t result = {
        .type = type,
        .ptr = flecs_stack_calloc(&v->r->stack, ti->size, ti->alignment)
    };
    flecs_type_info_ctor(result.ptr, 1, ti);

    int ret = -1;
    if (flecs_script_eval_expr(v, &node->expr, &result)) {
        flecs_script_eval_error(v, node,
            "failed to evaluate expression for %s variable '%s'",
                kind_str, node->name);
        goto done;
    }

    if (!export) {
        ecs_script_computed_t *slot = flecs_script_computed_get(v, node);
        if (!slot) {
            flecs_script_const_var_init(var, ti, type, result.ptr, true);
            return 0;
        }

        flecs_script_computed_store(v, slot, node->computed - 1, ti,
            result.ptr);
        flecs_script_const_var_init(var, ti, type, slot->ptr, false);
        ret = 0;
        goto done;
    }

    void *value = result.ptr;
    if (node->node.kind == EcsAstExportMut) {
        const ecs_script_mut_var_saved_t *saved = flecs_script_mut_var_saved(
            v->world, v->script_tag,
            v->parent ? v->parent : ecs_get_scope(v->world), node->name);
        if (saved && saved->value.type == type && saved->init.type == type &&
            flecs_script_computed_equals(ti, saved->init.ptr, result.ptr))
        {
            value = saved->value.ptr;
        }
    }

    ecs_entity_t const_var = node->node.kind == EcsAstExportMut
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
            .value = result.ptr
        });
    if (!const_var) {
        flecs_script_eval_error(v, node,
            "failed to create exported %s variable '%s'",
                kind_str, node->name);
        goto done;
    }

    if (v->script_tag) {
        ecs_add_id(v->world, const_var, v->script_tag);
        if (node->node.kind == EcsAstExportMut) {
            ecs_set(v->world, const_var, EcsScriptMutVarInit, {
                .value = result,
                .type_info = ti
            });
        }
    }

    if (node->symbol != -1) {
        flecs_script_symbol_set(v, node->symbol, const_var);
    }

    ret = 0;
done:
    if (ti->hooks.dtor) {
        flecs_type_info_dtor(result.ptr, 1, ti);
    }

    flecs_stack_free(result.ptr, ti->size);
    return ret;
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

    *out = flecs_script_create_entity(v, str);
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
    const ecs_value_t *argv,
    bool named)
{
    ecs_allocator_t *a = v->r->allocator;
    int32_t i, count = ecs_vec_count(&uf->using);
    ecs_entity_t *using = ecs_vec_first(&uf->using);
    for (i = 0; i < count; i ++) {
        ecs_vec_append_t(a, &v->r->using, ecs_entity_t)[0] = using[i];
    }

    v->vars = flecs_script_vars_push(v->vars, &v->r->stack, a);

    ecs_script_fn_param_t *params = ecs_vec_first(&uf->node->params);
    count = ecs_vec_count(&uf->node->params);
    for (i = 0; i < argc && i < count; i ++) {
        const ecs_type_info_t *ti = ecs_get_type_info(v->world, argv[i].type);
        ecs_script_var_t *var = ecs_script_vars_declare(
            v->vars, named ? params[i].name : NULL);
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

static void flecs_script_function_eval(
    ecs_world_t *world,
    const ecs_script_user_function_t *uf,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    ecs_script_eval_desc_t desc = {
        .runtime = flecs_script_runtime_acquire_call(runtime)
    };

    ecs_script_eval_visitor_t v;
    flecs_script_eval_visit_init(flecs_script_impl(uf->script), &v, &desc);
    flecs_script_user_function_bind(&v, uf, argc, argv, true);
    v.fn_result = result;

    bool failed = false;
    ecs_script_scope_t *body = uf->node->body;
    int32_t i, count = ecs_vec_count(&body->stmts);
    ecs_script_node_t **stmts = ecs_vec_first(&body->stmts);
    for (i = 0; i < count; i ++) {
        if (flecs_script_eval_node((ecs_script_visit_t*)&v, stmts[i])) {
            failed = true;
            break;
        }
    }

    v.vars = ecs_script_vars_pop(v.vars);
    flecs_script_eval_visit_fini(&v, &desc);
    flecs_script_runtime_release_call(runtime, desc.runtime);

    if (failed) {
        runtime->error = true;
    }
}

static void flecs_script_function_run(
    ecs_world_t *world,
    const ecs_script_user_function_t *uf,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_script_runtime_t *runtime = flecs_script_runtime_get(world);
    ecs_script_eval_desc_t desc = {
        .runtime = flecs_script_runtime_acquire_call(runtime)
    };

    ecs_script_runner_t runner;
    flecs_script_eval_visit_init(flecs_script_impl(uf->script), &runner.v, &desc);
    flecs_script_user_function_bind(&runner.v, uf, argc, argv, true);
    runner.v.force = true;
    runner.v.fn_result = result;
    flecs_script_runner_init(&runner, &runner.v);

    bool failed = flecs_script_runner_run_scope(
        &runner, uf->node->body) != FlecsScriptRunDone;

    runner.v.vars = ecs_script_vars_pop(runner.v.vars);
    flecs_script_runner_fini(&runner, &desc);
    flecs_script_runtime_release_call(runtime, desc.runtime);

    if (failed) {
        runtime->error = true;
    }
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
    const EcsScriptFunction *fcomp = ecs_get(
        real_world, ctx->function, EcsScriptFunction);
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

    runtime->fn_depth ++;

    if (flecs_script_impl(uf->script)->ir_enabled) {
        flecs_script_ir_call_function(ctx, uf, argc, argv, result);
    } else if (node->is_simple) {
        flecs_script_function_eval(world, uf, argc, argv, result);
    } else {
        flecs_script_function_run(world, uf, argc, argv, result);
    }

    runtime->fn_depth --;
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

typedef struct flecs_script_function_refs_t {
    ecs_vec_t refs;
    bool reactive;
} flecs_script_function_refs_t;

static int flecs_script_function_ref(
    const ecs_script_ref_t *ref,
    ecs_expr_node_t *dynamic,
    void *ctx)
{
    flecs_script_function_refs_t *fn_refs = ctx;
    if (ref->entity) {
        flecs_script_ref_ensure(&fn_refs->refs, ref);
    }

    if (dynamic) {
        fn_refs->reactive = true;
    }

    return 0;
}

static int flecs_script_function_scope_refs(
    const ecs_script_t *script,
    const ecs_script_scope_t *scope,
    flecs_script_function_refs_t *refs);

static int flecs_script_function_expr_refs(
    const ecs_script_t *script,
    ecs_expr_node_t *expr,
    flecs_script_function_refs_t *refs)
{
    if (!expr) {
        return 0;
    }

    return flecs_expr_visit_refs(script, expr, flecs_script_function_ref, refs);
}

static int flecs_script_function_node_refs(
    const ecs_script_t *script,
    ecs_script_node_t *node,
    flecs_script_function_refs_t *refs)
{
    switch(node->kind) {
    case EcsAstScope:
        return flecs_script_function_scope_refs(
            script, (ecs_script_scope_t*)node, refs);
    case EcsAstConst:
        return flecs_script_function_expr_refs(
            script, ((ecs_script_var_node_t*)node)->expr, refs);
    case EcsAstReturn:
        return flecs_script_function_expr_refs(
            script, ((ecs_script_return_t*)node)->expr, refs);
    case EcsAstCall:
        return flecs_script_function_expr_refs(
            script, ((ecs_script_call_t*)node)->expr, refs);
    case EcsAstEmit:
        return flecs_script_function_expr_refs(
            script, ((ecs_script_emit_t*)node)->expr, refs);
    case EcsAstAssign: {
        ecs_script_assign_t *n = (ecs_script_assign_t*)node;
        ecs_script_assign_step_t *steps = ecs_vec_first(&n->steps);
        int32_t i, count = ecs_vec_count(&n->steps);
        for (i = 0; i < count; i ++) {
            if (flecs_script_function_expr_refs(script, steps[i].index, refs) ||
                flecs_script_function_expr_refs(
                    script, steps[i].index_to, refs))
            {
                return -1;
            }
        }

        return flecs_script_function_expr_refs(script, n->expr, refs);
    }
    case EcsAstIf: {
        ecs_script_if_t *n = (ecs_script_if_t*)node;
        if (flecs_script_function_expr_refs(script, n->expr, refs) ||
            flecs_script_function_scope_refs(script, n->if_true, refs))
        {
            return -1;
        }

        return flecs_script_function_scope_refs(script, n->if_false, refs);
    }
    case EcsAstFor: {
        ecs_script_for_t *n = (ecs_script_for_t*)node;
        if (flecs_script_function_expr_refs(script, n->from, refs) ||
            flecs_script_function_expr_refs(script, n->to, refs) ||
            flecs_script_function_expr_refs(script, n->expr, refs))
        {
            return -1;
        }

        return flecs_script_function_scope_refs(script, n->scope, refs);
    }
    case EcsAstWhile: {
        ecs_script_while_t *n = (ecs_script_while_t*)node;
        if (flecs_script_function_expr_refs(script, n->expr, refs)) {
            return -1;
        }

        return flecs_script_function_scope_refs(script, n->scope, refs);
    }
    default:
        return 0;
    }
}

static int flecs_script_function_scope_refs(
    const ecs_script_t *script,
    const ecs_script_scope_t *scope,
    flecs_script_function_refs_t *refs)
{
    if (!scope) {
        return 0;
    }

    int32_t i, count = ecs_vec_count(&scope->stmts);
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (flecs_script_function_node_refs(script, stmts[i], refs)) {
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

    flecs_script_function_refs_t fn_refs = {0};
    ecs_vec_init_t(NULL, &fn_refs.refs, ecs_script_ref_t, 0);

    if (flecs_script_function_scope_refs(
        &v->base.script->pub, node->body, &fn_refs))
    {
        ecs_vec_fini_t(NULL, &fn_refs.refs, ecs_script_ref_t);
        return -1;
    }

    ecs_script_user_function_t *uf = ecs_os_calloc_t(
        ecs_script_user_function_t);
    uf->script = &v->base.script->pub;
    v->base.script->refcount ++;
    uf->node = node;
    uf->refs = fn_refs.refs;
    uf->using = ecs_vec_copy_t(NULL, &v->r->using, ecs_entity_t);

    EcsScriptFunction *fcomp = ecs_ensure(world, fn_entity, EcsScriptFunction);
    if (fcomp->binding_ctx && fcomp->binding_ctx_free) {
        fcomp->binding_ctx_free(fcomp->binding_ctx);
    }

    fcomp->binding_ctx = uf;
    fcomp->binding_ctx_free = flecs_script_user_function_ctx_free;
    fcomp->reactive = fn_refs.reactive;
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
        if (!dst) {
            return -1;
        }

        return action(v, node, dst, ctx);
    }

    if (node->global) {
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

        void *dst = flecs_script_assign_target(
            v, node, mv->value.ptr, indices);
        if (!dst) {
            return -1;
        }

        if (action(v, node, dst, ctx)) {
            return -1;
        }

        ecs_modified(world, node->global, EcsScriptMutVar);
        return 0;
    }

    ecs_entity_t instance = v->template_instance;
    if (node->entity) {
        instance = entity;
        if (!instance || !ecs_is_alive(world, instance)) {
            flecs_script_eval_error(v, node,
                "cannot assign to '%s': entity is not alive", node->name);
            return -1;
        }

        if (!ecs_has_id(world, instance, node->component)) {
            char *entity_str = ecs_get_path(world, instance);
            char *component_str = ecs_get_path(world, node->component);
            flecs_script_eval_error(v, node,
                "cannot assign to '%s': entity '%s' does not have "
                "component '%s'", node->name, entity_str, component_str);
            ecs_os_free(entity_str);
            ecs_os_free(component_str);
            return -1;
        }
    } else if (node->parent && instance && ecs_is_alive(world, instance)) {
        instance = ecs_get_parent(world, instance);
    }

    if (!instance || !ecs_is_alive(world, instance) ||
        !ecs_has_id(world, instance, node->component))
    {
        flecs_script_eval_error(v, node,
            "cannot assign to '%s': template instance is no longer alive",
            node->name);
        return -1;
    }

    ecs_id_t component = node->component;
    ecs_search(world, ecs_get_table(world, instance), component, &component);

    const ecs_type_info_t *comp_ti = ecs_get_type_info(world, component);
    ecs_assert(comp_ti != NULL, ECS_INTERNAL_ERROR, NULL);

    const void *cur = ecs_get_id(world, instance, component);
    ecs_assert(cur != NULL, ECS_INTERNAL_ERROR, NULL);
    void *copy = ecs_ptr_new_w_type_info(world, comp_ti);
    ecs_ptr_copy_w_type_info(world, comp_ti, copy, cur);

    int result = -1;
    void *dst = flecs_script_assign_target(v, node, copy, indices);
    if (dst && !action(v, node, dst, ctx)) {
        ecs_set_id(world, instance, component,
            flecs_ito(size_t, comp_ti->size), copy);
        result = 0;
    }

    ecs_ptr_free_w_type_info(world, comp_ti, copy);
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
        const ecs_type_info_t *ti = ecs_get_type_info(
            v->world, node->eval_type);
        ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
        ecs_ptr_copy_w_type_info(v->world, ti, dst, c->src);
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
    ecs_entity_t type = node->eval_type;
    ecs_assert(type != 0, ECS_INTERNAL_ERROR, NULL);
    const ecs_type_info_t *ti = ecs_get_type_info(v->world, type);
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

    ecs_value_t value = { .type = type };
    value.ptr = flecs_stack_calloc(&v->r->stack, ti->size, ti->alignment);
    flecs_type_info_ctor(value.ptr, 1, ti);

    int result = 0;
    if (flecs_script_eval_expr(v, &node->expr, &value)) {
        flecs_script_eval_error(v, node,
            "failed to evaluate expression for assignment to '%s'",
            node->name);
        result = -1;
    } else {
        result = flecs_script_assign_value(
            v, node, entity, indices, value.ptr);
    }

    if (ti->hooks.dtor) {
        flecs_type_info_dtor(value.ptr, 1, ti);
    }

    flecs_stack_free(value.ptr, ti->size);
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

    ecs_value_t value = { .type = node->eval_type };
    value.ptr = flecs_stack_calloc(&v->r->stack, ti->size, ti->alignment);
    flecs_type_info_ctor(value.ptr, 1, ti);

    int result = 0;
    if (flecs_script_eval_expr(v, &node->expr, &value)) {
        flecs_script_eval_error(v, node,
            "failed to evaluate value for event '%s'", node->name);
        result = -1;
    } else {
        flecs_script_event_emit(
            v->world, node->event, node->eval_type, value.ptr);
    }

    if (ti->hooks.dtor) {
        flecs_type_info_dtor(value.ptr, 1, ti);
    }

    flecs_stack_free(value.ptr, ti->size);
    return result;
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

    ecs_value_t value = { .type = node->expr->type };
    value.ptr = flecs_stack_calloc(&v->r->stack, ti->size, ti->alignment);
    flecs_type_info_ctor(value.ptr, 1, ti);

    int result = flecs_script_eval_expr(v, &node->expr, &value);

    if (ti->hooks.dtor) {
        flecs_type_info_dtor(value.ptr, 1, ti);
    }

    flecs_stack_free(value.ptr, ti->size);
    return result;
}

static FLECS_SCRIPT_NOINLINE int flecs_script_eval_return(
    ecs_script_eval_visitor_t *v,
    ecs_script_return_t *node)
{
    ecs_assert(v->fn_result != NULL, ECS_INTERNAL_ERROR, NULL);
    return flecs_script_eval_expr(v, &node->expr, v->fn_result);
}

int flecs_script_value_to_bool(
    ecs_script_eval_visitor_t *v,
    const void *node,
    const ecs_value_t *value,
    bool *out)
{
    if (value->type == ecs_id(ecs_bool_t)) {
        *out = *(bool*)value->ptr;
        return 0;
    }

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
    ecs_value_t condval = { .type = 0, .ptr = NULL };
    if (flecs_script_eval_expr(v, expr, &condval)) {
        return -1;
    }

    int result = 0;
    if (condval.type == ecs_id(ecs_bool_t)) {
        *cond_out = *(bool*)condval.ptr;
    } else {
        result = flecs_script_value_to_bool(v, node, &condval, cond_out);
    }

    ecs_ptr_free(v->world, condval.type, condval.ptr);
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
            v, (ecs_script_var_node_t*)node, false);
    case EcsAstExportConst:
    case EcsAstExportMut:
        return 0;
    case EcsAstInclude:
        return flecs_script_eval_include(
            v, (ecs_script_include_t*)node);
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
    int32_t i;
    for (i = 1; i < (int32_t)(sizeof(r->frames) / sizeof(r->frames[0])); i ++) {
        ecs_os_free(r->frames[i]);
    }
}

static flecs_script_frame_t* flecs_script_frame_push(
    ecs_script_runner_t *r,
    ecs_script_node_t *node)
{
    ecs_script_visit_t *bv = &r->v.base;

    /* The parser enforces ECS_PARSER_MAX_RECURSION_DEPTH, which bounds the
     * frame and node stacks of any parsed script. */
    ecs_assert(bv->depth < ECS_SCRIPT_VISIT_MAX_DEPTH,
        ECS_INTERNAL_ERROR, NULL);
    ecs_assert(r->frame_count < ECS_SCRIPT_VISIT_MAX_DEPTH,
        ECS_INTERNAL_ERROR, NULL);

    bv->nodes[bv->depth ++] = node;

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
            flecs_script_eval_entity_leave(v, &frame->state.entity);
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
    flecs_script_frame_pop(r);
}

void flecs_script_frame_pop(
    ecs_script_runner_t *r)
{
    ecs_script_visit_t *bv = &r->v.base;
    bv->depth --;
    ecs_assert(bv->nodes[bv->depth] ==
        flecs_script_frame_at(r, r->frame_count - 1)->node, ECS_INTERNAL_ERROR, NULL);
    r->frame_count --;
}

void flecs_script_scope_push(
    ecs_script_runner_t *r,
    ecs_script_scope_t *scope)
{
    flecs_script_frame_t *frame = flecs_script_frame_push(
        r, (ecs_script_node_t*)scope);

    ecs_script_eval_visitor_t *v = &r->v;
    flecs_script_eval_scope_enter(v, scope, &frame->state.scope);

    if (v->entity && !(v->entity->ids_added &&
        v->entity->node->scope == scope))
    {
        ecs_entity_t src = v->entity->eval;
        int32_t count = ecs_vec_count(&scope->components);
        if (src != EcsVariable && count) {
            flecs_script_scope_add_ids(v, src, scope,
                ecs_vec_first(&scope->components), count);
        }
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

    return v->force || v->run_all || flecs_script_stmt_support(node) ||
        ((node->input & v->input) != 0) ||
        flecs_script_internal_changed(v, &node->internal);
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
            return 1;
        }
#endif

        ecs_script_node_t *stmt = nodes[frame->pc];
        v->base.prev = frame->pc ? nodes[frame->pc - 1] : NULL;
        v->base.next = (frame->pc + 1) < count ? nodes[frame->pc + 1] : NULL;

        if (!flecs_script_stmt_run(v, stmt)) {
            ecs_script_computed_t *slot = stmt->kind == EcsAstConst
                ? flecs_script_computed_get(v, (ecs_script_var_node_t*)stmt)
                : NULL;
            if (!slot || slot->valid) {
                if (slot) {
                    if (flecs_script_eval_const_cached(
                        v, (ecs_script_var_node_t*)stmt))
                    {
                        return -1;
                    }
                }

                flecs_script_mark_node(v, stmt);
                frame->pc ++;
                continue;
            }
        }

        if (stmt->kind == EcsAstContinue) {
            v->base.nodes[v->base.depth] = stmt;
            return 2;
        }

        if (stmt->kind == EcsAstBreak) {
            v->base.nodes[v->base.depth] = stmt;
            return 3;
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
            ecs_assert(v->base.depth < ECS_SCRIPT_VISIT_MAX_DEPTH,
                ECS_INTERNAL_ERROR, NULL);
            v->base.nodes[v->base.depth ++] = stmt;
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

            v->base.depth --;
            if (res) {
                return res;
            }

            frame->pc ++;
        }
    }

    flecs_script_eval_scope_leave(v, &frame->state.scope);
    flecs_script_frame_pop(r);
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
    flecs_script_eval_entity_leave(&r->v, &frame->state.entity);
    flecs_script_frame_pop(r);
    return 0;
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
        if (flecs_script_eval_cond(v, &node->node, &node->expr, &cond)) {
            return -1;
        }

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

#ifdef FLECS_SCRIPT_ASYNC
        /* Code that runs from an async block (like a function it calls) can
         * delete the instance that owns the block, which cancels it. Stop
         * before the next statement, as if the block was suspended. */
        if (r->async.cancelled) {
            return FlecsScriptRunSuspended;
        }
#endif

        flecs_script_frame_t *frame = flecs_script_frame_at(r, r->frame_count - 1);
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

        if (res == -1) {
            if (!flecs_script_runner_unwind(r)) {
                return FlecsScriptRunError;
            }
        } else if (res == 1) {
            return FlecsScriptRunSuspended;
        } else if (res == 2) {
            if (!flecs_script_runner_continue(r)) {
                flecs_script_eval_error(&r->v, frame->node,
                    "continue is only allowed inside a loop");
                if (!flecs_script_runner_unwind(r)) {
                    return FlecsScriptRunError;
                }
            }
        } else if (res == 3) {
            if (flecs_script_runner_continue(r)) {
                flecs_script_frame_leave(r,
                    flecs_script_frame_at(r, r->frame_count - 1));
            } else {
                flecs_script_eval_error(&r->v, frame->node,
                    "break is only allowed inside a loop");
                if (!flecs_script_runner_unwind(r)) {
                    return FlecsScriptRunError;
                }
            }
        }
    }

    return FlecsScriptRunDone;
}

void flecs_script_runner_init(
    ecs_script_runner_t *r,
    const ecs_script_eval_visitor_t *v)
{
    r->v = *v;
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
        flecs_script_runner_init(&runner, v);
    } else {
        flecs_script_eval_visit_init(
            (const ecs_script_impl_t*)script, &runner.v, &desc);
        flecs_script_runner_init(&runner, &runner.v);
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
        flecs_script_runner_frames_fini(&runner);
    } else {
        if (vars) {
            flecs_script_eval_pop_vars(&runner.v);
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
    /* The node stack is not zeroed: it is large, and nodes are always written
     * before they are read. */
    v->base.script = ECS_CONST_CAST(ecs_script_impl_t*, script);
    v->base.prev = NULL;
    v->base.next = NULL;
    v->base.depth = 0;
    ecs_os_memset(&v->world, 0, ECS_SIZEOF(ecs_script_eval_visitor_t) - 
        (ecs_size_t)offsetof(ecs_script_eval_visitor_t, world));
    v->world = script->pub.world;
    v->r = desc ? desc->runtime : NULL;
    v->state = ECS_CONST_CAST(ecs_script_state_t*, &script->state);
    v->input = UINT64_MAX;
    v->scope_slot = -1;
    v->for_slot = -1;
    v->force = true;

    if (!v->r) {
        v->r = ecs_script_runtime_new();
    }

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
    int32_t visit)
{
    v->input = input;
    v->internal = 0;
    v->visit = visit;
    v->scope_slot = -1;
    v->for_slot = -1;
    v->for_input = 0;
    v->for_internal = (ecs_script_internal_t){0};
    v->for_order = NULL;
    v->force = input == UINT64_MAX;
}

static bool flecs_script_slot_visited(
    const ecs_vec_t *scope_slots,
    int32_t visit,
    int32_t slot)
{
    if (slot < 0 || slot >= ecs_vec_count(scope_slots)) {
        return true;
    }

    return ((const int32_t*)scope_slots->array)[slot] == visit;
}

bool flecs_script_scope_visited(
    ecs_script_eval_visitor_t *v,
    int32_t slot)
{
    return flecs_script_slot_visited(&v->state->scope_slots, v->visit, slot);
}

bool flecs_script_component_released(
    ecs_script_eval_visitor_t *v,
    ecs_entity_t src,
    ecs_id_t component)
{
    const ecs_script_component_slot_t *slots = ecs_vec_first(
        &v->state->component_slots);
    int32_t i, count = ecs_vec_count(&v->state->component_slots);
    bool released = false;
    for (i = 0; i < count; i ++) {
        const ecs_script_component_slot_t *slot = &slots[i];
        if (slot->component != component ||
            flecs_script_state_component_src(v->world, v->state, slot) != src)
        {
            continue;
        }

        if (flecs_script_scope_visited(v, slot->scope_slot)) {
            return false;
        }

        released = true;
    }

    return released;
}

static void flecs_script_cleanup_slots(
    ecs_script_eval_visitor_t *v)
{
    ecs_vec_t scope_slots = v->state->scope_slots;
    int32_t visit = v->visit;

    {
        ecs_script_component_slot_t *slots = ecs_vec_first(
            &v->state->component_slots);
        int32_t i, j, count = ecs_vec_count(&v->state->component_slots);
        for (i = 0; i < count; i ++) {
            ecs_script_component_slot_t *slot = &slots[i];
            if (!slot->component ||
                flecs_script_slot_visited(
                    &scope_slots, visit, slot->scope_slot))
            {
                continue;
            }

            ecs_entity_t src = flecs_script_state_component_src(
                v->world, v->state, slot);
            bool active = false;
            for (j = 0; j < count; j ++) {
                if (i == j || slots[j].component != slot->component) {
                    continue;
                }

                if (!flecs_script_slot_visited(
                    &scope_slots, visit, slots[j].scope_slot))
                {
                    continue;
                }

                if (slots[j].entity_slot == slot->entity_slot) {
                    active = true;
                    break;
                }

                if (src && flecs_script_state_component_src(
                    v->world, v->state, &slots[j]) == src)
                {
                    active = true;
                    break;
                }
            }

            if (src && ecs_is_alive(v->world, src) && !active) {
                ecs_remove_id(v->world, src, slot->component);
            }

            ecs_os_zeromem(slot);
        }
    }

    ecs_vec_t *symbol_slots = &v->state->symbol_slots;
    ecs_script_symbol_slot_t *symbols = ecs_vec_first(symbol_slots);
    int32_t i, j, count = ecs_vec_count(symbol_slots);
    for (i = 0; i < count; i ++) {
        ecs_script_symbol_slot_t *slot = &symbols[i];
        if (!slot->entity ||
            flecs_script_slot_visited(&scope_slots, visit, slot->scope_slot))
        {
            continue;
        }

        if (ecs_is_alive(v->world, slot->entity) &&
            flecs_script_is_builtin(v->world, slot->entity))
        {
            continue;
        }

        bool active = false;
        for (j = 0; j < count; j ++) {
            if (i == j || symbols[j].entity != slot->entity) {
                continue;
            }

            if (flecs_script_slot_visited(
                &scope_slots, visit, symbols[j].scope_slot))
            {
                active = true;
                break;
            }
        }

        if (!active && ecs_is_alive(v->world, slot->entity)) {
            ecs_delete(v->world, slot->entity);
        }

        ecs_os_zeromem(slot);
    }
}

void flecs_script_eval_cleanup(
    ecs_script_eval_visitor_t *v,
    bool dirty)
{
    if (dirty || v->input == UINT64_MAX) {
        flecs_script_cleanup_slots(v);
    }

#ifdef FLECS_SCRIPT_ASYNC
    if (dirty && v->template_instance) {
        flecs_script_async_cleanup(v);
    }
#endif

    {
        ecs_script_for_slot_t *slots = ecs_vec_first(&v->state->for_slots);
        int32_t i, count = ecs_vec_count(&v->state->for_slots);
        for (i = 0; i < count; i ++) {
            ecs_script_for_slot_t *slot = &slots[i];
            if (!flecs_script_scope_visited(v, slot->scope_slot)) {
                flecs_script_for_slot_clear(v->world, slot);
            } else {
                flecs_script_for_slot_purge(v->world, slot, v->visit,
                    v->input, v->internal, &v->state->computed_changed);
            }
        }
    }
}

void flecs_script_eval_push_vars(
    ecs_script_eval_visitor_t *v,
    const ecs_script_vars_t *vars)
{
    /* Safe const cast, evaluated code only contains an entity statement and
     * won't modify the variables. */
    v->vars = flecs_script_vars_push(
        v->vars, &v->r->stack, v->r->allocator);
    v->vars->parent = ECS_CONST_CAST(ecs_script_vars_t*, vars);
    v->vars->sp = ecs_vec_count(&vars->vars);
}

void flecs_script_eval_pop_vars(
    ecs_script_eval_visitor_t *v)
{
    v->vars = ecs_script_vars_pop(v->vars);
}

int flecs_script_eval_run(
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

    flecs_script_eval_cleanup(&runner->v, true);
    return 0;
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
    flecs_script_runner_init(&runner, &runner.v);
    int r = flecs_script_compile(&runner.v);
    if (!r && input) {
        runner.v.run_refs = &impl->run_refs;
        flecs_script_eval_begin(&runner.v, input,
            flecs_script_state_next(&impl->state));
        ecs_script_runtime_t *rt = flecs_script_runtime_get(script->world);
        ecs_vec_t *prev_reads = rt->reads;
        rt->reads = NULL;
        runtime->eval_depth ++;
        r = flecs_script_eval_run(&runner, &impl->root->node);
        runtime->eval_depth --;
        rt->reads = prev_reads;
    }

    flecs_script_runner_fini(&runner, &priv_desc);

    runtime->current_tag = prev_tag;

    if (runtime->error) {
        runtime->error = false;
        r = -1;
    }

    if (result) {
        result->error = flecs_log_capture_pop();
        flecs_log_get_captured_error_pos(&result->line, &result->column);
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
