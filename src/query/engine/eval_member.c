/**
 * @file query/engine/eval_member.c
 * @brief Component member evaluation.
 */

#include "../../private_api.h"

#ifdef FLECS_QUERY_PLANS

static bool flecs_query_member_cmp(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx,
    bool neq)
{
    ecs_table_range_t range;
    if (op->other) {
        ecs_var_id_t table_var = flecs_itovar(op->other - 1);
        range = flecs_query_var_get_range(table_var, ctx);
    } else {
        range = flecs_query_get_range(op, &op->src, EcsQuerySrc, ctx);
    }

    ecs_table_t *table = range.table;
    if (!table) {
        return false;
    }

    ecs_query_membereq_ctx_t *op_ctx = flecs_op_ctx(ctx, op, membereq);
    ecs_iter_t *it = ctx->it;
    int8_t field_index = op->field_index;

    if (!range.count) {
        range.count = ecs_table_count(range.table); 
    }

    int32_t row, end = range.offset + range.count;
    void *data;
    if (!redo) {
        row = op_ctx->each.row = range.offset;

        /* The first time this runs, the field id is the component that the
         * previous operation matched. */
        if (!op_ctx->cr) {
            op_ctx->cr = flecs_components_get(ctx->world, it->ids[field_index]);
        }

        /* Populate data field so we have the array we can compare the member
         * value against. Sparse components are not stored in table columns. */
        data = op_ctx->data = (op_ctx->cr->flags & EcsIdSparse) ? NULL :
            ecs_table_get_column(range.table, it->trs[field_index]->column, 0);

        it->ids[field_index] = ctx->query->pub.terms[op->term_index].id;
    } else {
        row = ++ op_ctx->each.row;
        data = op_ctx->data;
    }

    int32_t offset = (int32_t)op->first.entity;
    int32_t size = (int32_t)(op->first.entity >> 32);
    const ecs_entity_t *entities = ecs_table_entities(table);
    ecs_entity_t e = 0;
    ecs_entity_t *val;

    ecs_assert(entities != NULL, ECS_INTERNAL_ERROR, NULL);

    bool second_written = true;
    if (op->flags & (EcsQueryIsVar << EcsQuerySecond)) {
        uint64_t written = ctx->written[ctx->op_index];
        second_written = written & (1ull << op->second.var);
    }

    ecs_entity_t second = 0;
    if (second_written) {
        ecs_flags16_t second_flags = flecs_query_ref_flags(
            op->flags, EcsQuerySecond);
        second = flecs_get_ref_entity(&op->second, second_flags, ctx);
    }

    for (; row < end; row ++) {
        e = entities[row];
        val = ECS_OFFSET(data ? ECS_ELEM(data, size, row) :
            flecs_sparse_get(op_ctx->cr->sparse, size, e), offset);
        if (second_written ? ((val[0] == second || second == EcsWildcard) != neq)
            : (val[0] != 0))
        {
            goto match;
        }
    }

    return false;
match:
    if (!second_written) {
        flecs_query_var_set_entity(op, op->second.var, val[0], ctx);
    }

    if (op->other) {
        ecs_assert(e != 0, ECS_INTERNAL_ERROR, NULL);
        flecs_query_var_set_entity(op, op->src.var, e, ctx);
    }

    ecs_entity_t mbr = ECS_PAIR_FIRST(it->ids[field_index]);
    it->ids[field_index] = ecs_pair(mbr, val[0]);

    op_ctx->each.row = row;

    return true;
}

bool flecs_query_member_eq(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    return flecs_query_member_cmp(op, redo, ctx, false);
}

bool flecs_query_member_neq(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    return flecs_query_member_cmp(op, redo, ctx, true);
}

#endif // FLECS_QUERY_PLANS
