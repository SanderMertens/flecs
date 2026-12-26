/**
 * @file addons/script/vars.c
 * @brief Script variables.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "script.h"

#define FLECS_SCRIPT_VARS_INLINE_MAX (16)

static bool flecs_script_vars_is_inline(
    const ecs_script_vars_t *vars)
{
    return vars->vars.array == (const void*)&vars[1];
}

ecs_script_vars_t* flecs_script_vars_push(
    ecs_script_vars_t *parent,
    ecs_stack_t *stack,
    ecs_allocator_t *allocator,
    int32_t count)
{
    ecs_check(stack || parent, ECS_INVALID_PARAMETER, 
        "must provide either parent scope or stack allocator");
    ecs_check(allocator || parent, ECS_INVALID_PARAMETER, 
        "must provide either parent scope or allocator");

    if (!stack) {
        stack = parent->stack;
    } else if (parent) {
        ecs_check(stack == parent->stack, ECS_INVALID_PARAMETER, 
            "provided stack allocator is different from parent scope");
    }

    if (!allocator) {
        allocator = parent->allocator;
    } else if (parent) {
        ecs_check(allocator == parent->allocator, ECS_INVALID_PARAMETER, 
            "provided allocator is different from parent scope");        
    }

    ecs_stack_cursor_t *cursor = flecs_stack_get_cursor(stack);
    int32_t size = count > 0 && count <= FLECS_SCRIPT_VARS_INLINE_MAX
        ? count : 1;
    ecs_script_vars_t *result = flecs_stack_alloc(stack,
        ECS_SIZEOF(ecs_script_vars_t) + size * ECS_SIZEOF(ecs_script_var_t),
        ECS_ALIGNOF(ecs_script_vars_t));
    ecs_os_zeromem(result);
    ecs_vec_init_t(allocator, &result->vars, ecs_script_var_t, 0);
    result->vars.array = &result[1];
    result->vars.size = size;
    result->parent = parent;
    if (parent) {
        result->world = parent->world;
        result->sp =
            parent->sp + ecs_vec_count(&parent->vars);
    }

    result->stack = stack;
    result->allocator = allocator;
    result->cursor = cursor;
    ecs_script_vars_set_size(result, count);
    return result;
error:
    return NULL;
}

ecs_script_vars_t* ecs_script_vars_init(
    ecs_world_t *world)
{
    ecs_script_vars_t *result = flecs_script_vars_push(NULL, 
        flecs_stage_get_stack_allocator(world),
        flecs_stage_get_allocator(world), FLECS_SCRIPT_SCOPE_VARS);
    result->world = ecs_get_world(world); /* Provided world can be stage */
    return result;
}

void ecs_script_vars_fini(
    ecs_script_vars_t *vars)
{
    ecs_check(vars->parent == NULL, ECS_INVALID_PARAMETER,
        "ecs_script_vars_fini can only be called on the root scope");
    ecs_script_vars_pop(vars);
error:
    return;
}

ecs_script_vars_t* ecs_script_vars_push(
    ecs_script_vars_t *parent)
{
    ecs_check(parent != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_vars_push(
        parent, NULL, NULL, FLECS_SCRIPT_SCOPE_VARS);
error:
    return NULL;
}

ecs_script_vars_t* ecs_script_vars_pop(
    ecs_script_vars_t *vars)
{
    ecs_script_vars_t *parent = vars->parent;
    ecs_stack_cursor_t *cursor = vars->cursor;
    int32_t i, count = ecs_vec_count(&vars->vars);
    if (count) {
        ecs_script_var_t *var_array = ecs_vec_first(&vars->vars);
        for (i = 0; i < count; i ++) {
            ecs_script_var_t *var = &var_array[i];
            if (!var->value.ptr || !var->owned) {
                continue;
            }

            ecs_assert(var->type_info != NULL, ECS_INTERNAL_ERROR, NULL);
            flecs_type_info_dtor(var->value.ptr, 1, var->type_info);
            flecs_stack_free(var->value.ptr, var->type_info->size);
        }

        flecs_name_index_fini(&vars->var_index);
    }

    if (!flecs_script_vars_is_inline(vars)) {
        ecs_vec_fini_t(vars->allocator, &vars->vars, ecs_script_var_t);
    }

    flecs_stack_restore_cursor(vars->stack, cursor);
    return parent;
}

ecs_script_var_t* ecs_script_vars_declare(
    ecs_script_vars_t *vars,
    const char *name)
{
    if (name) {
        if (flecs_name_index_is_init(&vars->var_index)) {
            if (flecs_name_index_find(&vars->var_index, name, 0, 0) != 0) {
                goto error;
            }
        } else {
            flecs_name_index_init(&vars->var_index, vars->allocator);
        }
    }

    if (vars->vars.count == vars->vars.size &&
        flecs_script_vars_is_inline(vars))
    {
        vars->vars = ecs_vec_copy_t(
            vars->allocator, &vars->vars, ecs_script_var_t);
    }

    ecs_script_var_t *var = ecs_vec_append_t(
        vars->allocator, &vars->vars, ecs_script_var_t);
    var->name = name;
    var->value.ptr = NULL;
    var->value.type = 0;
    var->type_info = NULL;
    var->sp = ecs_vec_count(&vars->vars) + vars->sp - 1;
    var->is_const = false;
    var->is_local_mut = false;
    var->owned = false;

    if (name) {
        flecs_name_index_ensure(&vars->var_index,
            flecs_ito(uint64_t, ecs_vec_count(&vars->vars)), name, 0, 0);
    }

    return var;
error:
    return NULL;
}

void ecs_script_vars_set_size(
    ecs_script_vars_t *vars,
    int32_t count)
{
    ecs_assert(!ecs_vec_count(&vars->vars), ECS_INVALID_OPERATION, 
        "variable scope must be empty for resize operation");
    if (!flecs_script_vars_is_inline(vars)) {
        ecs_vec_set_size_t(
            vars->allocator, &vars->vars, ecs_script_var_t, count);
    } else if (count > vars->vars.size) {
        ecs_vec_init_t(vars->allocator, &vars->vars, ecs_script_var_t, count);
    }
}

ecs_script_var_t* ecs_script_vars_define_id(
    ecs_script_vars_t *vars,
    const char *name,
    ecs_entity_t type)
{
    ecs_check(vars->world != NULL, ECS_INVALID_OPERATION, "variable scope is "
        "not associated with world, create scope with ecs_script_vars_init");

    const ecs_type_info_t *ti = ecs_get_type_info(vars->world, type);
    ecs_check(ti != NULL, ECS_INVALID_PARAMETER, 
        "the entity provided for the type parameter is not a type");

    ecs_script_var_t *result = ecs_script_vars_declare(vars, name);
    if (!result) {
        return NULL;
    }

    result->value.type = type;
    result->value.ptr = flecs_stack_alloc(vars->stack, ti->size, ti->alignment);
    result->type_info = ti;
    result->owned = true;

    flecs_type_info_ctor(result->value.ptr, 1, ti);

    return result;
error:
    return NULL;
}

ecs_script_var_t* ecs_script_vars_lookup(
    const ecs_script_vars_t *vars,
    const char *name)
{
    ecs_size_t length = vars ? ecs_os_strlen(name) : 0;
    uint64_t hash = vars ? flecs_hash(name, length) : 0;
    for (; vars; vars = vars->parent) {
        uint64_t var_id = !ecs_vec_count(&vars->vars) ? 0 :
            flecs_name_index_find(&vars->var_index, name, length, hash);
        if (var_id) {
            return ecs_vec_get_t(&vars->vars, ecs_script_var_t,
                flecs_uto(int32_t, var_id - 1));
        }
    }

    return NULL;
}

ecs_script_var_t* ecs_script_vars_from_sp(
    const ecs_script_vars_t *vars,
    int32_t sp)
{
    ecs_check(sp >= 0, ECS_INVALID_PARAMETER, NULL);

    if (sp < vars->sp) {
        ecs_assert(vars->parent != NULL, ECS_INTERNAL_ERROR, NULL);
        return ecs_script_vars_from_sp(vars->parent, sp);
    }

    sp -= vars->sp;
    ecs_check(sp < ecs_vec_count(&vars->vars), 
        ECS_INVALID_PARAMETER, NULL);

    return ecs_vec_get_t(&vars->vars, ecs_script_var_t, sp);
error:
    return NULL;
}

void ecs_script_vars_print(
    const ecs_script_vars_t *vars)
{
    if (vars->parent) {
        ecs_script_vars_print(vars->parent);
    }

    int32_t i, count = ecs_vec_count(&vars->vars);
    ecs_script_var_t *array = ecs_vec_first(&vars->vars);
    for (i = 0; i < count; i ++) {
        ecs_script_var_t *var = &array[i];
        if (!i) {
            printf("FRAME ");
        } else {
            printf("      ");
        }

        printf("%2d: %s\n", var->sp, var->name);
    }
}

/* Static names for iterator fields */
static const char* flecs_script_iter_field_names[] = {
     "0",  "1",  "2",  "3",  "4",  "5",  "6",  "7",
     "8",  "9", "10", "11", "12", "13", "14", "15",
    "16", "17", "18", "19", "20", "21", "22", "23",
    "24", "25", "26", "27", "28", "29", "30", "31"
};

static int flecs_script_vars_set_ref(
    ecs_script_vars_t *vars,
    int32_t index,
    const char *name,
    ecs_entity_t type,
    void *ptr)
{
    ecs_script_var_t *var = index < ecs_vec_count(&vars->vars)
        ? ecs_vec_get_t(&vars->vars, ecs_script_var_t, index) : NULL;
    if ((!var || var->name != name) &&
        !(var = ecs_script_vars_lookup(vars, name)))
    {
        var = ecs_script_vars_declare(vars, name);
        var->value.type = type;
    } else {
        ecs_check(var->value.type == type, ECS_INVALID_PARAMETER, NULL);
    }

    var->value.ptr = ptr;
    var->owned = false;
    return 0;
error:
    return -1;
}

void ecs_script_vars_from_iter(
    const ecs_iter_t *it,
    ecs_script_vars_t *vars,
    int offset)
{
    ecs_check(vars != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(it != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!offset || offset < it->count, ECS_INVALID_PARAMETER, NULL);

    /* Set variable for $this. Safe, variable value will never be written */
    int32_t index = 0;
    if (it->count && flecs_script_vars_set_ref(vars, index ++, "this",
        ecs_id(ecs_entity_t),
        ECS_CONST_CAST(ecs_entity_t*, &it->entities[offset])))
    {
        goto error;
    }

    /* Set variables for fields */
    {
        int8_t i, field_count = it->field_count;
        for (i = 0; i < field_count; i ++) {
            ecs_size_t size = it->sizes[i];
            if (!size) {
                continue;
            }

            /* Sparse fields are read per row */
            void *ptr = it->row_fields & (1llu << i)
                ? ecs_field_at_w_size(it, flecs_itosize(size), i, offset)
                : ecs_base_field_w_size(it, flecs_itosize(size), i);
            if (!ptr) {
                continue;
            }

            if (!it->sources[i] && !(it->row_fields & (1llu << i))) {
                ptr = ECS_OFFSET(ptr, offset *
                    flecs_uto(ecs_size_t, ecs_field_stride(it, i)));
            }

            if (flecs_script_vars_set_ref(vars, index ++,
                flecs_script_iter_field_names[i],
                ecs_get_typeid(it->world, it->ids[i]), ptr))
            {
                goto error;
            }
        }
    }

#ifdef FLECS_QUERY_PLANS
    /* Set variables for query variables */
    {
        if (it->query) {
            char **variable_names = it->query->vars;
            int32_t i, var_count = ecs_iter_get_var_count(it);
            for (i = 1 /* skip this variable */ ; i < var_count; i ++) {
                const ecs_entity_t *e_ptr = NULL;
                ecs_var_t *query_var = &ecs_iter_get_vars(it)[i];
                if (query_var->entity) {
                    e_ptr = &query_var->entity;
                } else {
                    ecs_table_range_t *range = &query_var->range;
                    if (range->count == 1) {
                        const ecs_entity_t *entities = 
                            ecs_table_entities(range->table);
                        e_ptr = &entities[range->offset];
                    }
                }

                if (!e_ptr) {
                    continue;
                }

                /* Safe, variable value will never be written */
                if (flecs_script_vars_set_ref(vars, INT32_MAX,
                    variable_names[i], ecs_id(ecs_entity_t),
                    ECS_CONST_CAST(ecs_entity_t*, e_ptr)))
                {
                    goto error;
                }
            }
        }
    }
#endif

error:
    return;
}

#endif
