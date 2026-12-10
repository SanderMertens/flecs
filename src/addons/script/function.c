/**
 * @file addons/script/function.c
 * @brief Script function API.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "script.h"

ECS_COMPONENT_DECLARE(EcsScriptMutVarInit);

static void ecs_script_params_free(ecs_vec_t *params) {
    int32_t i, count = ecs_vec_count(params);
    ecs_script_parameter_t *array = ecs_vec_first(params);
    for (i = 0; i < count; i ++) {
        /* Safe, component owns string */
        ecs_os_free(ECS_CONST_CAST(char*, array[i].name));
        ecs_os_free(ECS_CONST_CAST(char*, array[i].brief));
    }

    ecs_vec_fini_t(NULL, params, ecs_script_parameter_t);
    ecs_os_zeromem(params);
}

static void ecs_script_params_copy(
    ecs_vec_t *dst,
    const ecs_vec_t *src)
{
    int32_t i, count = ecs_vec_count(src);
    if (!count) {
        ecs_os_zeromem(dst);
        return;
    }

    const ecs_script_parameter_t *src_array = ecs_vec_first(src);
    ecs_vec_init_t(NULL, dst, ecs_script_parameter_t, count);
    for (i = 0; i < count; i ++) {
        ecs_script_parameter_t *p = ecs_vec_append_t(
            NULL, dst, ecs_script_parameter_t);
        p->type = src_array[i].type;
        p->name = src_array[i].name ? ecs_os_strdup(src_array[i].name) : NULL;
        p->optional = src_array[i].optional;
        p->brief = src_array[i].brief ? ecs_os_strdup(src_array[i].brief) : NULL;
    }
}

static const ecs_type_info_t* flecs_script_var_value_type_info(
    const ecs_type_info_t *hook_ti,
    const EcsScriptConstVar *ptr)
{
    const ecs_type_info_t *ti = ptr->type_info;
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
    if (ptr->value.type == ti->component) {
        return ti;
    }

    /* A generic write to the value member replaced the value with a value of
     * another type. */
    ecs_world_t *world = hook_ti->hooks.lifecycle_ctx;
    ecs_assert(world != NULL, ECS_INTERNAL_ERROR, NULL);
    ti = ecs_get_type_info(world, ptr->value.type);
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
    return ti;
}

static void ecs_script_const_var_fini(
    const ecs_type_info_t *hook_ti,
    EcsScriptConstVar *ptr)
{
    if (!ptr->value.ptr) {
        return;
    }

    flecs_type_info_dtor(ptr->value.ptr, 1,
        flecs_script_var_value_type_info(hook_ti, ptr));

    ecs_os_free(ptr->value.ptr);
    ptr->value.ptr = NULL;
    ptr->value.type = 0;
    ptr->type_info = NULL;
}

static ECS_COPY(EcsScriptConstVar, dst, src, {
    ecs_script_const_var_fini(type_info, dst);
    dst->value.type = src->value.type;
    dst->type_info = src->type_info;

    if (src->value.ptr) {
        const ecs_type_info_t *value_ti = flecs_script_var_value_type_info(
            type_info, src);
        dst->value.ptr = ecs_os_calloc(value_ti->size);
        flecs_type_info_ctor(dst->value.ptr, 1, value_ti);
        flecs_type_info_copy(dst->value.ptr, src->value.ptr, 1, value_ti);
    }
})

static ECS_MOVE(EcsScriptConstVar, dst, src, {
    ecs_script_const_var_fini(type_info, dst);
    
    *dst = *src;

    src->value.ptr = NULL;
    src->value.type = 0;
    src->type_info = NULL;
})

static ECS_DTOR(EcsScriptConstVar, ptr, {
    ecs_script_const_var_fini(type_info, ptr);
})

static void flecs_script_mut_var_on_set(
    ecs_iter_t *it)
{
    ecs_world_t *world = it->world;
    EcsScriptMutVar *vars = ecs_field(it, EcsScriptMutVar, 0);

    int32_t i, count = it->count;
    for (i = 0; i < count; i ++) {
        EcsScriptMutVar *var = &vars[i];
        const ecs_type_info_t *ti = var->type_info;
        if (!ti || var->value.type == ti->component) {
            continue;
        }

        ecs_value_t src = var->value;
        var->value.type = ti->component;
        var->value.ptr = ecs_os_calloc(ti->size);
        flecs_type_info_ctor(var->value.ptr, 1, ti);

        if (src.ptr && src.type) {
            ecs_meta_cursor_t cur = ecs_meta_cursor(
                world, var->value.type, var->value.ptr);
            if (ecs_meta_set_value(&cur, &src)) {
                ecs_err("cannot assign value of type '%s' to mut variable "
                    "'%s' of type '%s'",
                    flecs_errstr(ecs_get_path(world, src.type)),
                    flecs_errstr_1(ecs_get_path(world, it->entities[i])),
                    flecs_errstr_2(ecs_get_path(world, ti->component)));
            }
        }

        ecs_value_fini(world, &src);
    }
}

static void flecs_script_function_fini(
    EcsScriptFunction *ptr)
{
    ecs_script_params_free(&ptr->params);
    if (ptr->binding_ctx && ptr->binding_ctx_free) {
        ptr->binding_ctx_free(ptr->binding_ctx);
    }

    ptr->binding_ctx = NULL;
    ptr->binding_ctx_free = NULL;
}

static ECS_COPY(EcsScriptFunction, dst, src, {
    flecs_script_function_fini(dst);
    *dst = *src;
    dst->binding_ctx = NULL;
    dst->binding_ctx_free = NULL;
    ecs_script_params_copy(&dst->params, &src->params);
})

static ECS_MOVE(EcsScriptFunction, dst, src, {
    flecs_script_function_fini(dst);
    *dst = *src;
    ecs_os_zeromem(src);
})

static ECS_DTOR(EcsScriptFunction, ptr, {
    flecs_script_function_fini(ptr);
})

static ecs_entity_t flecs_script_var_init(
    ecs_world_t *world,
    const char *name,
    ecs_entity_t parent,
    ecs_entity_t type,
    const void *value,
    ecs_entity_t component,
    const char *kind)
{
    flecs_poly_assert(world, ecs_world_t);
    ecs_check(name != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(type != 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(value != NULL, ECS_INVALID_PARAMETER, NULL);

    if (ecs_lookup_child(world, parent, name) != 0) {
        ecs_err("cannot redeclare %s variable entity '%s' in parent '%s'",
            kind, name, flecs_errstr(ecs_get_path(world, parent)));
        return 0;
    }

    const ecs_type_info_t *ti = ecs_get_type_info(world, type);
    ecs_check(ti != NULL, ECS_INVALID_PARAMETER,
        "ecs_%s_var_desc_t::type is not a valid type", kind);

    ecs_entity_t result = ecs_entity(world, {
        .name = name,
        .parent = parent
    });

    if (!result) {
        goto error;
    }

    EcsScriptConstVar *v = ecs_ensure_id(world, result, component,
        ECS_SIZEOF(EcsScriptConstVar));
    v->value.ptr = ecs_os_malloc(ti->size);
    v->value.type = type;
    v->type_info = ti;
    ecs_ptr_init(world, type, v->value.ptr);
    ecs_ptr_copy(world, type, v->value.ptr, value);
    ecs_modified_id(world, result, component);

    return result;
error:
    return 0;
}

static ecs_value_t flecs_script_var_get(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_entity_t component)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    const EcsScriptConstVar *v = ecs_get_id(world, entity, component);
    if (!v) {
        goto error;
    }

    return v->value;
error:
    return (ecs_value_t){0};
}

static void* flecs_script_var_get_w_type(
    const ecs_world_t *world,
    const char *name,
    ecs_entity_t type,
    ecs_size_t size,
    void *out,
    ecs_entity_t component,
    const char *kind)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(name != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(type != 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(out != NULL, ECS_INVALID_PARAMETER, NULL);

    world = ecs_get_world(world);

    ecs_entity_t var = ecs_lookup(world, name);
    const EcsScriptConstVar *v = NULL;
    if (var) {
        v = ecs_get_id(world, var, component);
    }

    if (!v) {
        ecs_err("%s variable '%s' not found", kind, name);
        goto error;
    }

    const ecs_type_info_t *ti = ecs_get_type_info(world, type);
    if (!ti) {
        ecs_err("requested type for %s variable '%s' is not a valid type",
            kind, name);
        goto error;
    }

    if (ti->size != size) {
        ecs_err("size of requested type for %s variable '%s' does not "
            "match size of provided type", kind, name);
        goto error;
    }

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, type, out);
    if (ecs_meta_set_value(&cur, &v->value)) {
        ecs_err("value of %s variable '%s' cannot be converted to "
            "requested type", kind, name);
        goto error;
    }

error:
    return out;
}

ecs_entity_t ecs_const_var_init(
    ecs_world_t *world,
    ecs_const_var_desc_t *desc)
{
    ecs_check(desc != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_var_init(world, desc->name, desc->parent, desc->type,
        desc->value, ecs_id(EcsScriptConstVar), "const");
error:
    return 0;
}

ecs_value_t ecs_const_var_get(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    return flecs_script_var_get(world, entity, ecs_id(EcsScriptConstVar));
}

void* ecs_const_var_get_w_type(
    const ecs_world_t *world,
    const char *name,
    ecs_entity_t type,
    ecs_size_t size,
    void *out)
{
    return flecs_script_var_get_w_type(world, name, type, size, out,
        ecs_id(EcsScriptConstVar), "const");
}

ecs_value_t flecs_script_global_var_get(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t *component)
{
    const EcsScriptConstVar *cv = ecs_get(world, entity, EcsScriptConstVar);
    if (cv) {
        if (component) {
            component[0] = ecs_id(EcsScriptConstVar);
        }

        return cv->value;
    }

    const EcsScriptMutVar *mv = ecs_get(world, entity, EcsScriptMutVar);
    if (mv) {
        if (component) {
            component[0] = ecs_id(EcsScriptMutVar);
        }

        return mv->value;
    }

    if (component) {
        component[0] = 0;
    }

    return (ecs_value_t){0};
}

ecs_entity_t ecs_mut_var_init(
    ecs_world_t *world,
    ecs_mut_var_desc_t *desc)
{
    ecs_check(desc != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_var_init(world, desc->name, desc->parent, desc->type,
        desc->value, ecs_id(EcsScriptMutVar), "mut");
error:
    return 0;
}

ecs_value_t ecs_mut_var_get(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    return flecs_script_var_get(world, entity, ecs_id(EcsScriptMutVar));
}

void* ecs_mut_var_get_w_type(
    const ecs_world_t *world,
    const char *name,
    ecs_entity_t type,
    ecs_size_t size,
    void *out)
{
    return flecs_script_var_get_w_type(world, name, type, size, out,
        ecs_id(EcsScriptMutVar), "mut");
}

int ecs_mut_var_set_w_type(
    ecs_world_t *world,
    const char *name,
    ecs_entity_t type,
    ecs_size_t size,
    const void *value)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(name != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(type != 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(value != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_entity_t var = ecs_lookup(world, name);
    EcsScriptMutVar *v = NULL;
    if (var) {
        v = ecs_get_mut(world, var, EcsScriptMutVar);
    }

    if (!v) {
        ecs_err("mut variable '%s' not found", name);
        goto error;
    }

    const ecs_type_info_t *ti = ecs_get_type_info(world, type);
    if (!ti) {
        ecs_err("provided type for mut variable '%s' is not a valid type",
            name);
        goto error;
    }

    if (ti->size != size) {
        ecs_err("size of provided type for mut variable '%s' does not "
            "match size of provided value", name);
        goto error;
    }

    ecs_meta_cursor_t cur = ecs_meta_cursor(
        ecs_get_world(world), v->value.type, v->value.ptr);
    ecs_value_t from = { .type = type, .ptr = ECS_CONST_CAST(void*, value) };
    if (ecs_meta_set_value(&cur, &from)) {
        ecs_err("provided value cannot be converted to type of mut "
            "variable '%s'", name);
        goto error;
    }

    ecs_modified(world, var, EcsScriptMutVar);

    return 0;
error:
    return -1;
}

void ecs_mut_var_modified(
    ecs_world_t *world,
    ecs_entity_t entity)
{
    ecs_modified(world, entity, EcsScriptMutVar);
}

/* Test if a type is declared by a script, or is a collection or struct of a
 * type that is. Clearing the script deletes such a type, which leaves a saved
 * value of it without the type that can move or free it. */
static bool flecs_script_type_declared_by(
    const ecs_world_t *world,
    ecs_entity_t type,
    ecs_id_t tag,
    int32_t depth)
{
    if (!type || depth > 8) {
        return false;
    }

    if (ecs_has_id(world, type, tag)) {
        return true;
    }

    const EcsVector *vec = ecs_get(world, type, EcsVector);
    if (vec) {
        return flecs_script_type_declared_by(world, vec->type, tag, depth + 1);
    }

    const EcsArray *arr = ecs_get(world, type, EcsArray);
    if (arr) {
        return flecs_script_type_declared_by(world, arr->type, tag, depth + 1);
    }

    const EcsStruct *st = ecs_get(world, type, EcsStruct);
    if (st) {
        const ecs_member_t *members = ecs_vec_first(&st->members);
        int32_t i, count = ecs_vec_count(&st->members);
        for (i = 0; i < count; i ++) {
            if (flecs_script_type_declared_by(
                world, members[i].type, tag, depth + 1))
            {
                return true;
            }
        }
    }

    return false;
}

void flecs_script_mut_vars_save(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    ecs_id_t tag = ecs_pair_t(EcsScript, script);

    ecs_iter_t it = ecs_each_pair_t(world, EcsScript, script);
    while (ecs_each_next(&it)) {
        if (it.table && !ecs_table_has_id(
            world, it.table, ecs_id(EcsScriptMutVarInit)))
        {
            continue;
        }

        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            const EcsScriptMutVar *var = ecs_get(world, e, EcsScriptMutVar);
            const EcsScriptMutVarInit *init = ecs_get(
                world, e, EcsScriptMutVarInit);
            if (!var || !init || !var->value.ptr || !init->value.ptr) {
                continue;
            }

            if (flecs_script_type_declared_by(
                    world, var->value.type, tag, 0) ||
                flecs_script_type_declared_by(
                    world, init->value.type, tag, 0))
            {
                continue;
            }

            ecs_entity_t parent = ecs_get_parent(world, e);
            ecs_script_mut_var_saved_t *saved = ecs_vec_append_t(
                NULL, &r->mut_vars_saved, ecs_script_mut_var_saved_t);
            saved->tag = tag;
            saved->parent = parent ? ecs_get_path(world, parent) : NULL;
            saved->name = ecs_os_strdup(ecs_get_name(world, e));
            saved->value = ecs_value_init(
                world, var->value.type, var->value.ptr);
            saved->init = ecs_value_init(
                world, init->value.type, init->value.ptr);
        }
    }
}

void flecs_script_mut_vars_release(
    ecs_world_t *world,
    ecs_entity_t script)
{
    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    ecs_id_t tag = ecs_pair_t(EcsScript, script);

    int32_t i = 0;
    while (i < ecs_vec_count(&r->mut_vars_saved)) {
        ecs_script_mut_var_saved_t *saved = ecs_vec_get_t(
            &r->mut_vars_saved, ecs_script_mut_var_saved_t, i);
        if (saved->tag != tag) {
            i ++;
            continue;
        }

        ecs_os_free(saved->parent);
        ecs_os_free(saved->name);
        ecs_value_fini(world, &saved->value);
        ecs_value_fini(world, &saved->init);
        ecs_vec_remove_t(&r->mut_vars_saved, ecs_script_mut_var_saved_t, i);
    }
}

const ecs_script_mut_var_saved_t* flecs_script_mut_var_saved(
    ecs_world_t *world,
    ecs_id_t tag,
    ecs_entity_t parent,
    const char *name)
{
    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    int32_t i, count = ecs_vec_count(&r->mut_vars_saved);
    if (!tag || !count) {
        return NULL;
    }

    ecs_script_mut_var_saved_t *elems = ecs_vec_first(&r->mut_vars_saved);
    char *parent_path = parent ? ecs_get_path(world, parent) : NULL;
    const ecs_script_mut_var_saved_t *result = NULL;
    for (i = 0; i < count; i ++) {
        ecs_script_mut_var_saved_t *saved = &elems[i];
        if (saved->tag != tag || ecs_os_strcmp(saved->name, name)) {
            continue;
        }

        if ((saved->parent == NULL) != (parent_path == NULL)) {
            continue;
        }

        if (parent_path && ecs_os_strcmp(saved->parent, parent_path)) {
            continue;
        }

        result = saved;
        break;
    }

    ecs_os_free(parent_path);
    return result;
}

#ifdef FLECS_DEBUG
static bool flecs_script_function_has_vector_args(
    const ecs_function_desc_t *desc)
{
    int32_t i;
    for (i = 0; i < FLECS_SCRIPT_FUNCTION_ARGS_MAX; i ++) {
        if (!desc->params[i].name) {
            break;
        }

        if (desc->params[i].type == EcsScriptVectorType) {
            return true;
        }
    }

    return false;
}

static int flecs_script_function_validate_desc(
    const ecs_function_desc_t *desc,
    bool async)
{
    ecs_check(desc != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(desc->name != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!async || desc->return_type != 0, ECS_INVALID_PARAMETER, NULL);

    int32_t i;
    bool optional = false;
    for (i = 0; i < FLECS_SCRIPT_FUNCTION_ARGS_MAX; i ++) {
        if (!desc->params[i].name) {
            break;
        }

        ecs_check(!optional || desc->params[i].optional, ECS_INVALID_PARAMETER,
            "function '%s': optional parameters must come last", desc->name);
        optional = desc->params[i].optional;
    }

    if (!flecs_script_function_has_vector_args(desc)) {
        ecs_check(async || desc->callback != NULL,
            ECS_INVALID_PARAMETER, "%s", desc->name);
        ecs_check(desc->return_type != EcsScriptVectorType, ECS_INVALID_PARAMETER,
            "function '%s' cannot have flecs.script.vector return type unless "
            "at least one argument is of type flecs.script.vector",
                desc->name);
    } else {
        for (i = 0; i < EcsPrimitiveKindLast; i ++) {
            if (desc->vector_callbacks[i]) {
                break;
            }
        }

        if (i == EcsPrimitiveKindLast) {
            ecs_throw(ECS_INVALID_PARAMETER, "function '%s' has vector "
                "arguments, must implement at least one element of "
                ".vector_callbacks", desc->name);
        }
    }

    return 0;
error:
    return -1;
}
#endif

static void flecs_script_function_parse_args(
    const ecs_function_desc_t *desc,
    ecs_vec_t *params)
{
    int32_t i;
    for (i = 0; i < FLECS_SCRIPT_FUNCTION_ARGS_MAX; i ++) {
        if (!desc->params[i].name) {
            break;
        }

        if (!i) {
            ecs_vec_init_t(NULL, params, ecs_script_parameter_t, 0);
        }

        ecs_script_parameter_t *p = ecs_vec_append_t(
            NULL, params, ecs_script_parameter_t);
        p->type = desc->params[i].type;
        p->name = ecs_os_strdup(desc->params[i].name);
        p->optional = desc->params[i].optional;
        p->brief = desc->params[i].brief ?
            ecs_os_strdup(desc->params[i].brief) : NULL;
    }
}

static ecs_entity_t flecs_script_function_init(
    ecs_world_t *world,
    const ecs_function_desc_t *desc,
    ecs_entity_t component,
    bool async)
{
    flecs_poly_assert(world, ecs_world_t);
    ecs_dbg_assert(!flecs_script_function_validate_desc(desc, async),
        ECS_INVALID_PARAMETER, NULL);

    (void)async;
    ecs_check(component != ecs_id(EcsScriptMethod) || desc->parent != 0,
        ECS_INVALID_PARAMETER, NULL);

    ecs_entity_t result = ecs_entity(world, { 
        .name = desc->name,
        .parent = desc->parent
    });

    if (!result) {
        goto error;
    }

    EcsScriptFunction *f = ecs_ensure_id(
        world, result, component, sizeof(EcsScriptFunction));
    ecs_script_params_free(&f->params);
    f->return_type = desc->return_type;
    f->callback = desc->callback;
#ifdef FLECS_SCRIPT_ASYNC
    f->async_callback = NULL;
    f->async_cancel = NULL;
#endif
    ecs_os_memcpy_n(f->vector_callbacks, desc->vector_callbacks, 
        ecs_vector_function_callback_t, FLECS_SCRIPT_VECTOR_FUNCTION_COUNT);
    f->ctx = desc->ctx;
    f->is_event = false;
    f->is_mut = desc->is_mut;
    f->reactive = desc->reactive;

    flecs_script_function_parse_args(desc, &f->params);

    return result;
error:
    return 0;
}

ecs_entity_t ecs_function_init(
    ecs_world_t *world,
    const ecs_function_desc_t *desc)
{
    ecs_entity_t result = flecs_script_function_init(
        world, desc, ecs_id(EcsScriptFunction), false);
    if (result) {
        ecs_modified(world, result, EcsScriptFunction);
    }

    return result;
}

#ifdef FLECS_SCRIPT_ASYNC
static ecs_entity_t flecs_script_async_function_init(
    ecs_world_t *world,
    const ecs_async_function_desc_t *desc,
    ecs_entity_t component)
{
    ecs_check(desc != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(desc->callback != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_function_desc_t fn_desc = {
        .name = desc->name,
        .parent = desc->parent,
        .return_type = desc->return_type,
        .ctx = desc->ctx
    };
    ecs_os_memcpy_n(fn_desc.params, desc->params,
        ecs_script_parameter_t, FLECS_SCRIPT_FUNCTION_ARGS_MAX);

    ecs_entity_t result = flecs_script_function_init(
        world, &fn_desc, component, true);
    if (!result) {
        goto error;
    }

    EcsScriptFunction *f = ecs_ensure_id(
        world, result, component, sizeof(EcsScriptFunction));
    f->async_callback = desc->callback;
    f->async_cancel = desc->cancel;
    ecs_modified_id(world, result, component);
    return result;
error:
    return 0;
}

ecs_entity_t ecs_async_function_init(
    ecs_world_t *world,
    const ecs_async_function_desc_t *desc)
{
    return flecs_script_async_function_init(
        world, desc, ecs_id(EcsScriptFunction));
}

ecs_entity_t ecs_async_method_init(
    ecs_world_t *world,
    const ecs_async_function_desc_t *desc)
{
    return flecs_script_async_function_init(
        world, desc, ecs_id(EcsScriptMethod));
}
#endif

ecs_entity_t ecs_method_init(
    ecs_world_t *world,
    const ecs_function_desc_t *desc)
{
    ecs_entity_t result = flecs_script_function_init(
        world, desc, ecs_id(EcsScriptMethod), false);
    if (result) {
        ecs_modified(world, result, EcsScriptMethod);
    }

    return result;
}

int32_t flecs_script_function_required_params(
    const struct ecs_script_function_t *f)
{
    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    int32_t i, count = ecs_vec_count(&f->params);
    for (i = 0; i < count; i ++) {
        if (params[i].optional) {
            break;
        }
    }

    return i;
}

static int flecs_script_function_check_args(
    const struct ecs_script_function_t *f,
    int32_t argc,
    const ecs_value_t *argv)
{
    (void)argv;
    ecs_check(argc >= 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(argc <= ecs_vec_count(&f->params), ECS_INVALID_PARAMETER,
        "expected %d arguments, got %d", ecs_vec_count(&f->params), argc);
    ecs_check(argc >= flecs_script_function_required_params(f),
        ECS_INVALID_PARAMETER, "expected at least %d arguments, got %d",
        flecs_script_function_required_params(f), argc);
    ecs_check(!argc || argv != NULL, ECS_INVALID_PARAMETER, NULL);

    const ecs_script_parameter_t *params = ecs_vec_first(&f->params);
    (void)params;
    int32_t i;
    for (i = 0; i < argc; i ++) {
        ecs_check(argv[i].type == params[i].type, ECS_INVALID_PARAMETER,
            "type of argument %d does not match parameter type", i);
        ecs_check(argv[i].ptr != NULL, ECS_INVALID_PARAMETER, NULL);
    }

    return 0;
error:
    return -1;
}

static int flecs_script_function_call(
    ecs_world_t *world,
    ecs_entity_t function,
    const struct ecs_script_function_t *f,
    const ecs_value_t *instance,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_check(f != NULL, ECS_INVALID_PARAMETER,
        "entity is not a script function or method");
#ifdef FLECS_SCRIPT_ASYNC
    ecs_check(f->async_callback == NULL, ECS_INVALID_OPERATION,
        "async functions must be called with ecs_async_function_call()");
#endif
    ecs_check(f->callback != NULL, ECS_UNSUPPORTED,
        "vector functions cannot be called directly");
    ecs_check(result != NULL, ECS_INVALID_PARAMETER, NULL);
    if (flecs_script_function_check_args(f, argc, argv)) {
        goto error;
    }

    if (instance) {
        ecs_entity_t method_type = ecs_get_parent(world, function);
        if (instance->type != method_type) {
            const EcsType *type = ecs_get(world, instance->type, EcsType);
            (void)type;
            ecs_check(type && (type->kind == EcsArrayType ||
                type->kind == EcsVectorType || type->kind == EcsMapType) &&
                method_type == ecs_lookup(world, "flecs.script.collection"),
                ECS_INVALID_PARAMETER,
                "instance type does not match method type");
        }

        ecs_check(instance->ptr != NULL, ECS_INVALID_PARAMETER, NULL);
    }

    ecs_check(!result->type || result->type == f->return_type,
        ECS_INVALID_PARAMETER, "result type does not match function return type");

    bool result_allocated = false;
    if (f->return_type && !result->ptr) {
        *result = ecs_value_new(world, f->return_type);
        ecs_check(result->ptr != NULL, ECS_INVALID_PARAMETER,
            "function return type is not a valid value type");
        result_allocated = true;
    } else if (f->return_type && !result->type) {
        result->type = f->return_type;
    }

    const ecs_value_t *call_argv = argv;
    if (instance) {
        ecs_value_t *method_argv = ecs_os_alloca_n(ecs_value_t, argc + 1);
        method_argv[0] = *instance;
        if (argc) {
            ecs_os_memcpy_n(&method_argv[1], argv, ecs_value_t, argc);
        }

        call_argv = method_argv;
    }

    ecs_function_calldata_t calldata = {
        .function = function,
        .is.callback = f->callback,
        .ctx = f->ctx
    };

    flecs_script_runtime_error_reset(flecs_script_runtime_get(world));
    if (flecs_function_calldata_invoke(
        world, &calldata, argc, call_argv, result))
    {
        if (result_allocated) {
            ecs_value_fini(world, result);
        }

        goto error;
    }

    return 0;
error:
    return -1;
}

void ecs_function_read(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t entity,
    ecs_id_t component)
{
    ecs_check(ctx != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_script_read(ctx->world, entity, component, false);
error:
    return;
}

void ecs_function_read_has(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t entity,
    ecs_id_t component)
{
    ecs_check(ctx != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_script_read(ctx->world, entity, component, true);
error:
    return;
}

void ecs_function_read_child(
    const ecs_function_ctx_t *ctx,
    ecs_entity_t parent,
    const char *name)
{
    ecs_check(ctx != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_script_read_child(ctx->world, parent, name);
error:
    return;
}

void ecs_function_read_query(
    const ecs_function_ctx_t *ctx,
    const char *expr)
{
    ecs_check(ctx != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_script_read_query(ctx->world, expr);
error:
    return;
}

int ecs_function_call(
    ecs_world_t *world,
    ecs_entity_t function,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_world_t *real_world = world;
    flecs_stage_from_world(&real_world);
    ecs_check(function != 0, ECS_INVALID_PARAMETER, NULL);

    const EcsScriptFunction *f = ecs_get(
        real_world, function, EcsScriptFunction);
    return flecs_script_function_call(
        world, function, f, NULL, argc, argv, result);
error:
    return -1;
}

int ecs_method_call(
    ecs_world_t *world,
    ecs_entity_t method,
    const ecs_value_t *instance,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_world_t *real_world = world;
    flecs_stage_from_world(&real_world);
    ecs_check(method != 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(instance != NULL, ECS_INVALID_PARAMETER, NULL);

    const EcsScriptMethod *f = ecs_get(
        real_world, method, EcsScriptMethod);
    return flecs_script_function_call(
        world, method, f, instance, argc, argv, result);
error:
    return -1;
}

#ifdef FLECS_SCRIPT_ASYNC
ecs_script_future_t* ecs_async_function_call(
    ecs_world_t *world,
    ecs_entity_t function,
    int32_t argc,
    const ecs_value_t *argv)
{
    ecs_world_t *real_world = world;
    flecs_stage_from_world(&real_world);
    ecs_check(function != 0, ECS_INVALID_PARAMETER, NULL);

    const EcsScriptFunction *f = ecs_get(
        real_world, function, EcsScriptFunction);
    ecs_check(f != NULL, ECS_INVALID_PARAMETER,
        "entity is not a script function");
    ecs_check(f->async_callback != NULL, ECS_INVALID_OPERATION,
        "function is not async, use ecs_function_call()");
    if (flecs_script_function_check_args(f, argc, argv)) {
        goto error;
    }

    ecs_function_calldata_t calldata = {
        .function = function,
        .async_callback = f->async_callback,
        .async_cancel = f->async_cancel,
        .ctx = f->ctx
    };

    return flecs_script_future_launch(
        world, &calldata, f->return_type, 0, argc, argv);
error:
    return NULL;
}
#endif

void flecs_function_import(
    ecs_world_t *world)
{
    ecs_set_name_prefix(world, "EcsScript");
    ECS_COMPONENT_DEFINE(world, EcsScriptConstVar);
    ECS_COMPONENT_DEFINE(world, EcsScriptMutVar);
    ECS_COMPONENT_DEFINE(world, EcsScriptMutVarInit);
    ECS_COMPONENT_DEFINE(world, EcsScriptFunction);
    ECS_COMPONENT_DEFINE(world, EcsScriptMethod);

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptConstVar),
        .members = {
            { .name = "value", .type = ecs_id(ecs_value_t) }
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptMutVar),
        .members = {
            { .name = "value", .type = ecs_id(ecs_value_t) }
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptFunction),
        .members = {
            { .name = "return_type", .type = ecs_id(ecs_entity_t) }
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptMethod),
        .members = {
            { .name = "return_type", .type = ecs_id(ecs_entity_t) }
        }
    });

    ecs_set_hooks(world, EcsScriptConstVar, {
        .ctor = flecs_default_ctor,
        .dtor = ecs_dtor(EcsScriptConstVar),
        .copy = ecs_copy(EcsScriptConstVar),
        .move = ecs_move(EcsScriptConstVar),
        .lifecycle_ctx = world
    });

    ecs_set_hooks(world, EcsScriptMutVar, {
        .ctor = flecs_default_ctor,
        .dtor = ecs_dtor(EcsScriptConstVar),
        .copy = ecs_copy(EcsScriptConstVar),
        .move = ecs_move(EcsScriptConstVar),
        .on_set = flecs_script_mut_var_on_set,
        .lifecycle_ctx = world
    });

    ecs_set_hooks(world, EcsScriptMutVarInit, {
        .ctor = flecs_default_ctor,
        .dtor = ecs_dtor(EcsScriptConstVar),
        .copy = ecs_copy(EcsScriptConstVar),
        .move = ecs_move(EcsScriptConstVar),
        .lifecycle_ctx = world
    });

    ecs_set_hooks(world, EcsScriptFunction, {
        .ctor = flecs_default_ctor,
        .dtor = ecs_dtor(EcsScriptFunction),
        .copy = ecs_copy(EcsScriptFunction),
        .move = ecs_move(EcsScriptFunction),
    });

    ecs_set_hooks(world, EcsScriptMethod, {
        .ctor = flecs_default_ctor,
        .dtor = ecs_dtor(EcsScriptFunction),
        .copy = ecs_copy(EcsScriptFunction),
        .move = ecs_move(EcsScriptFunction),
    });

    flecs_script_register_builtin_functions(world);
}

#endif
