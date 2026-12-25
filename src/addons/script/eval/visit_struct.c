/**
 * @file addons/script/eval/visit_struct.c
 * @brief Visitor that implements the struct Position(x: f32, y: f32) syntax.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"
#include "../../meta/meta.h"

bool flecs_script_struct_member_is_inherited(
    ecs_world_t *world,
    ecs_entity_t struct_type,
    const char *name)
{
    const EcsStruct *st = ecs_get(world, struct_type, EcsStruct);
    if (!st) {
        return false;
    }

    int32_t i, inherited = flecs_struct_inherited_count(world, struct_type, st);
    const ecs_member_t *members = ecs_vec_first_t(&st->members, ecs_member_t);
    for (i = 0; i < inherited; i ++) {
        if (!ecs_os_strcmp(members[i].name, name)) {
            return true;
        }
    }

    return false;
}

int flecs_script_struct_visit(
    const ecs_script_visitor_ctx_t *ctx)
{
    ecs_world_t *world = ctx->world;
    ecs_script_eval_visitor_t *v = ctx->eval;
    ecs_script_t *script = &v->base.script->pub;
    ecs_expr_initializer_t *node = ctx->initializer;

    if (!node || node->node.kind == EcsExprEmptyInitializer ||
        !ecs_vec_count(&node->elements))
    {
        const EcsStruct *st = ecs_get(world, ctx->entity, EcsStruct);
        if (st && (flecs_struct_inherited_count(world, ctx->entity, st) > 0 ||
            (!ecs_vec_count(&st->members) &&
                ecs_has(world, ctx->entity, EcsType))))
        {
            return 0;
        }

        if (!ecs_struct_init(world, &(ecs_struct_desc_t){
            .entity = ctx->entity }))
        {
            flecs_script_eval_error(v, NULL,
                "invalid layout for struct '%s'",
                ecs_get_name(world, ctx->entity));
            return -1;
        }

        return 0;
    }

    ecs_expr_initializer_element_t *elems = ecs_vec_first(&node->elements);
    int32_t i, count = ecs_vec_count(&node->elements);
    bool batch = true;
    for (i = 0; i < count && batch; i ++) {
        batch = elems[i].value && (elems[i].value->kind == EcsExprValue ||
            elems[i].value->kind == EcsExprIdentifier);
    }

    batch = batch && flecs_struct_begin_members(world, ctx->entity);

    for (i = 0; i < count; i ++) {
        ecs_expr_initializer_element_t *elem = &elems[i];

        if (!elem->member) {
            flecs_expr_visit_error(script, elem->value,
                "missing name for struct member (expected 'name: type')");
            break;
        }

        if (!elem->value) {
            flecs_expr_visit_error(script, NULL,
                "missing type for struct member '%s'", elem->member);
            break;
        }

        if (flecs_script_struct_member_is_inherited(
            world, ctx->entity, elem->member))
        {
            flecs_expr_visit_error(script, elem->value,
                "member '%s' of struct '%s' is already defined by base type",
                elem->member, ecs_get_name(world, ctx->entity));
            break;
        }

        ecs_entity_t m = flecs_script_create_entity(v, elem->member, NULL);
        if (!m) {
            break;
        }

        if (!ecs_owns(world, m, EcsMember) &&
            flecs_struct_has_derived(world, ctx->entity))
        {
            flecs_expr_visit_error(script, elem->value,
                "cannot add member '%s' to struct '%s' that is the base of "
                "other structs", elem->member, ecs_get_name(world, ctx->entity));
            break;
        }

        /* Evaluate into temporary storage. Evaluating the expression can
         * move the member entity, which would invalidate a pointer into
         * the component storage. */
        EcsMember member = {0};
        bool is_init = elem->value->kind == EcsExprInitializer ||
            elem->value->kind == EcsExprEmptyInitializer;
        ecs_value_t value = is_init
            ? (ecs_value_t){ .ptr = &member, .type = ecs_id(EcsMember) }
            : (ecs_value_t){ .ptr = &member.type, .type = ecs_id(ecs_entity_t) };
        if (flecs_script_eval_expr(v, &elem->value, &value)) {
            break;
        }

        if (member.type == ctx->entity &&
            (i || ecs_has(world, member.type, EcsType)))
        {
            flecs_expr_visit_error(script, elem->value,
                "member '%s' of struct '%s' cannot be of its own type",
                elem->member, ecs_get_name(world, ctx->entity));
            break;
        }

        if ((!is_init && !member.type) ||
            (member.type && (!ecs_is_valid(world, member.type) ||
                !ecs_has(world, member.type, EcsType))))
        {
            flecs_expr_visit_error(script, elem->value,
                "invalid type for struct member '%s'", elem->member);
            break;
        }

        if (member.count < 0) {
            flecs_expr_visit_error(script, elem->value,
                "invalid count %d for member '%s' of struct '%s'",
                member.count, elem->member,
                ecs_get_name(world, ctx->entity));
            break;
        }

        ecs_set_ptr(world, m, EcsMember, &member);
    }

    if (batch) {
        flecs_struct_end_members(world, ctx->entity);
    }

    if (i != count) {
        return -1;
    }

    const EcsComponent *comp = ecs_get(world, ctx->entity, EcsComponent);
    if (!comp || comp->size <= 0) {
        flecs_script_eval_error(v, NULL,
            "invalid layout for struct '%s'",
            ecs_get_name(world, ctx->entity));
        return -1;
    }

    return 0;
}

#endif
