/**
 * @file addons/script/expr/stack.c
 * @brief Script expression stack implementation.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"

void flecs_expr_stack_init(
    ecs_expr_stack_t *stack)
{
    stack->sp = 0;
    flecs_stack_init(&stack->stack);
}

void flecs_expr_stack_fini(
    ecs_expr_stack_t *stack)
{
    ecs_assert(stack->sp == 0, ECS_INTERNAL_ERROR, NULL);
    flecs_stack_fini(&stack->stack);
}

ecs_expr_value_t* flecs_expr_stack_result(
    ecs_expr_stack_t *stack,
    ecs_expr_node_t *node)
{
    ecs_assert(node != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(node->type_info != NULL, ECS_INTERNAL_ERROR, NULL);

    if (stack->sp >= FLECS_EXPR_STACK_MAX) {
        ecs_err("expression is too large to evaluate");
        return NULL;
    }

    ecs_expr_value_t *v = &stack->values[stack->sp ++];
    *v = (ecs_expr_value_t){
        .type_info = node->type_info,
        .value.type = node->type
    };
    if (node->kind != EcsExprComponent) {
        flecs_expr_stack_storage(stack, v);
    }

    return v;
}

static FLECS_SCRIPT_NOINLINE void flecs_expr_stack_alloc(
    ecs_expr_stack_t *stack,
    ecs_expr_value_t *v,
    ecs_expr_stack_storage_t *storage)
{
    const ecs_type_info_t *ti = v->type_info;
    ecs_stack_page_t *page = stack->stack.tail_page;
    storage->cursor.page = page;
    storage->cursor.sp = page ? page->sp : 0;
    v->value.ptr = flecs_stack_alloc(&stack->stack, ti->size, ti->alignment);
    flecs_type_info_ctor(v->value.ptr, 1, ti);
}

static FLECS_SCRIPT_NOINLINE void flecs_expr_stack_free(
    ecs_expr_stack_t *stack,
    ecs_expr_value_t *v,
    const ecs_expr_stack_storage_t *storage)
{
    flecs_type_info_dtor(v->value.ptr, 1, v->type_info);
    flecs_stack_free(v->value.ptr, v->type_info->size);

    ecs_stack_page_t *page = storage->cursor.page;
    stack->stack.tail_page = page ? page : stack->stack.first;
    if (stack->stack.tail_page) {
        stack->stack.tail_page->sp = flecs_ito(int16_t, storage->cursor.sp);
    }
}

void flecs_expr_stack_storage(
    ecs_expr_stack_t *stack,
    ecs_expr_value_t *v)
{
    ecs_type_info_t *ti = ECS_CONST_CAST(ecs_type_info_t*, v->type_info);
    ecs_expr_stack_storage_t *storage = &stack->storage[v - stack->values];
    v->owned = true;
    if (ti->hooks.ctor != flecs_default_ctor || ti->hooks.dtor ||
        ti->size > ECS_SIZEOF(storage->value) ||
        ti->alignment > ECS_ALIGNOF(ecs_expr_small_value_t))
    {
        flecs_expr_stack_alloc(stack, v, storage);
        return;
    }

    ti->hooks.flags |= ECS_TYPE_HOOK_IN_USE;
    ecs_os_zeromem(&storage->value);
    v->value.ptr = &storage->value;
}

void flecs_expr_stack_pop(
    ecs_expr_stack_t *stack,
    int32_t sp)
{
    while (stack->sp > sp) {
        int32_t i = -- stack->sp;
        ecs_expr_value_t *v = &stack->values[i];
        if (v->owned && v->value.ptr != &stack->storage[i].value) {
            flecs_expr_stack_free(stack, v, &stack->storage[i]);
        }
    }
}

#endif
