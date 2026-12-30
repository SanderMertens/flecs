/**
 * @file query/engine/eval_sparse.c
 * @brief Sparse component evaluation.
 */

#include "../../private_api.h"

#ifdef FLECS_QUERY_PLANS

static bool flecs_query_sparse_init_sparse(
    ecs_query_sparse_ctx_t *op_ctx,
    ecs_component_record_t *cr)
{
    if (!cr) {
        return false;
    }

    ecs_assert(cr->flags & EcsIdDontFragment, ECS_INTERNAL_ERROR, NULL);

    op_ctx->sparse = cr->sparse;
    op_ctx->cur = flecs_sparse_count(cr->sparse);
    return op_ctx->cur != 0;
}

static bool flecs_query_sparse_init_range(
    const ecs_query_op_t *op,
    const ecs_query_run_ctx_t *ctx,
    ecs_query_sparse_ctx_t *op_ctx)
{
    ecs_table_range_t range = flecs_get_ref_range(&op->src,
        flecs_query_ref_flags(op->flags, EcsQuerySrc), ctx);
    if (!range.table) {
        return false;
    }

    if (!range.count) {
        range.count = ecs_table_count(range.table);
    }

    op_ctx->range = range;
    op_ctx->cur = range.offset - 1; 
    return true;
}

static FLECS_ALWAYS_INLINE int32_t flecs_query_sparse_find_row(
    const ecs_query_run_ctx_t *ctx,
    const ecs_query_sparse_ctx_t *op_ctx,
    int32_t cur,
    int32_t end)
{
    const uint64_t *ids = flecs_sparse_ids(op_ctx->sparse);
    int32_t i, count = flecs_sparse_count(op_ctx->sparse);
    for (i = 0; i < count; i ++) {
        ecs_record_t *r = flecs_entities_get(ctx->world, ids[i]);
        int32_t row = ECS_RECORD_TO_ROW(r->row);
        if (r->table == op_ctx->range.table && row >= cur && row < end) {
            end = row;
        }
    }

    return end;
}

static bool flecs_query_sparse_next_entity(
    const ecs_query_op_t *op,
    const ecs_query_run_ctx_t *ctx,
    ecs_query_sparse_ctx_t *op_ctx,
    bool not,
    void **ptr_out)
{
    ecs_table_range_t range = op_ctx->range;
    int32_t cur = op_ctx->cur + 1, end = range.count + range.offset;
    const ecs_entity_t *entities = ecs_table_entities(range.table);
    const ecs_sparse_t *sparse = op_ctx->sparse;
    int64_t count = flecs_sparse_count(sparse);
    bool rare = count * count < range.count / 32;

    if (!not && rare) {
        cur = flecs_query_sparse_find_row(ctx, op_ctx, cur, end);
    }

    while (cur != end && flecs_sparse_has(sparse, entities[cur]) == not) {
        cur ++;
    }

    op_ctx->cur = cur;
    if (cur == end) {
        flecs_query_src_set_range(op, &range, ctx);
        return false;
    }

    if (ptr_out) {
        *ptr_out = flecs_sparse_get_w_check(
            sparse, sparse->size, entities[cur], false);
    } else if ((op->flags & (EcsQueryIsVar << EcsQuerySrc)) && !op->src.var) {
        int32_t next = cur + 1;
        if (not && rare) {
            next = flecs_query_sparse_find_row(ctx, op_ctx, next, end);
        }

        while (next != end && flecs_sparse_has(sparse, entities[next]) != not) {
            next ++;
        }

        op_ctx->cur = next - 1;
        range.offset = cur;
        range.count = next - cur;
        if (range.count != 1) {
            flecs_query_src_set_range(op, &range, ctx);
            return true;
        }
    }

    flecs_query_src_set_single(op, cur, ctx);

    return true;
}

static bool flecs_query_sparse_select_id(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_flags32_t table_mask,
    ecs_id_t id)
{
    ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);
    ecs_iter_t *it = ctx->it;
    int8_t field_index = op->field_index;

    if (!redo) {
        ecs_component_record_t *cr = flecs_components_get(ctx->world, id);
        if (!flecs_query_sparse_init_sparse(op_ctx, cr)) {
            return false;
        }
    }

next:
    if (!(op_ctx->cur--)) {
        return false;
    }

    ecs_assert(op_ctx->cur >= 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(op_ctx->cur < flecs_sparse_count(op_ctx->sparse),
        ECS_INVALID_OPERATION, "sparse iterator invalidated while iterating");

    const uint64_t *sparse_ids = flecs_sparse_ids(op_ctx->sparse);
    ecs_entity_t e = sparse_ids[op_ctx->cur];
    ecs_record_t *r = flecs_entities_get(ctx->world, e);
    ecs_table_t *table = r->table;
    int32_t row = ECS_RECORD_TO_ROW(r->row);
    int32_t count = 1;

    if (flecs_query_table_filter(table, op->other, table_mask)) {
        goto next;
    }

    while (!op->src.var && op_ctx->cur > 0) {
        ecs_record_t *r_next = flecs_entities_get(
            ctx->world, sparse_ids[op_ctx->cur - 1]);
        if (r_next->table != table) {
            break;
        }

        int32_t row_next = ECS_RECORD_TO_ROW(r_next->row);
        if (row_next == row - 1) {
            row --;
        } else if (row_next != row + count) {
            break;
        }

        count ++;
        op_ctx->cur --;
    }

    flecs_query_var_set_range(op, op->src.var, table, row, count, ctx);
    it->ids[field_index] = id;
    flecs_query_set_vars(op, it->ids[field_index], ctx);

    return true;
}

static bool flecs_query_sparse_with_id(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool not,
    ecs_component_record_t *cr,
    void **ptr_out)
{
    ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);

    if (!redo) {
        if (!flecs_query_sparse_init_sparse(op_ctx, cr) ||
            !flecs_query_sparse_init_range(op, ctx, op_ctx))
        {
            op_ctx->sparse = NULL;
            op_ctx->range = (ecs_table_range_t){0};
            return not;
        }
    } else if (!op_ctx->range.table) {
        return false;
    }

    return flecs_query_sparse_next_entity(op, ctx, op_ctx, not, ptr_out);
}

static bool flecs_query_sparse_with_targets(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_id_t id)
{
    ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);
    ecs_component_record_t *cr = op_ctx->cr;
    void *tgt_ptr = &op_ctx->tgt;
    if (op_ctx->range.count == 1 && ecs_id_is_wildcard(cr->id)) {
        int32_t i = redo ? op_ctx->cur : 0;
        if (!redo) {
            op_ctx->sparse = cr->sparse;
            op_ctx->tgt = UINT64_MAX;
        } else if (!flecs_query_sparse_init_range(op, ctx, op_ctx)) {
            return false;
        }

        int32_t row = op_ctx->range.offset;
        ecs_type_t tgts = flecs_component_get_targets(
            cr, ecs_table_entities(op_ctx->range.table)[row]);
        if (i >= tgts.count || tgts.array[i] != op_ctx->tgt) {
            i = flecs_type_lower_bound(tgts.array, tgts.count, op_ctx->tgt);
        }

        if (!i) {
            return false;
        }

        op_ctx->cur = i - 1;
        op_ctx->tgt = tgts.array[i - 1];
        flecs_query_src_set_single(op, row, ctx);
    } else if (!flecs_query_sparse_with_id(op, redo, ctx, false, cr, &tgt_ptr)) {
        return false;
    }

    ecs_id_t actual_id = ecs_pair(
        ECS_PAIR_FIRST(cr->id), *(ecs_entity_t*)tgt_ptr);
    ctx->it->ids[op->field_index] =
        op->match_flags & EcsTermMatchAny ? id : actual_id;
    flecs_query_set_vars(op, actual_id, ctx);
    return true;
}

static FLECS_ALWAYS_INLINE bool flecs_query_sparse_wildcard(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_id_t id,
    bool select,
    bool not,
    ecs_flags32_t table_mask)
{
    ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);
    bool all = id == ecs_pair(EcsWildcard, EcsWildcard);
    if (!redo) {
        ecs_component_record_t *cr = flecs_components_get(ctx->world, id);
        if (cr && (select || !cr->sparse ||
            !flecs_query_sparse_init_range(op, ctx, op_ctx) ||
            (!(cr->flags & EcsIdExclusive) && op_ctx->range.count != 1)))
        {
            cr = flecs_dont_fragment_match_first(ctx->world, cr, id);
        }

        op_ctx->cr = cr;
    }

    if (!select && (ECS_PAIR_FIRST(id) != EcsWildcard) && op_ctx->cr &&
        ((op_ctx->cr->flags & EcsIdExclusive) || op_ctx->cr->id == id))
    {
        return flecs_query_sparse_with_targets(op, redo, ctx, id);
    }

    while (op_ctx->cr) {
        ecs_id_t actual_id = op_ctx->cr->id;
        if (!redo && !flecs_query_sparse_init_sparse(op_ctx, op_ctx->cr)) {
            op_ctx->cr = flecs_dont_fragment_match_next(op_ctx->cr, id);
            continue;
        }

        bool result = select
            ? flecs_query_sparse_select_id(op, true, ctx, table_mask, actual_id)
            : flecs_query_sparse_with_id(op, redo, ctx, not, op_ctx->cr, NULL);
        if (result) {
            if (!select) {
                ctx->it->ids[op->field_index] = actual_id;
                flecs_query_set_vars(op, actual_id, ctx);
            }

            if (!all && (op->match_flags & EcsTermMatchAny)) {
                ctx->it->ids[op->field_index] = id;
            }

            return true;
        }

        op_ctx->cr = flecs_dont_fragment_match_next(op_ctx->cr, id);
        redo = false;
    }
    return false;
}

bool flecs_query_sparse_select(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_flags32_t table_mask)
{
    ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);
    ecs_id_t id = redo ? op_ctx->id
        : (op_ctx->id = flecs_query_op_get_id(op, ctx));
    if (ecs_id_is_wildcard(id)) {
        return flecs_query_sparse_wildcard(
            op, redo, ctx, id, true, false, table_mask);
    }

    return flecs_query_sparse_select_id(op, redo, ctx, table_mask, id);
}

bool flecs_query_sparse_with(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool not)
{
    ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);
    ecs_id_t id = redo ? op_ctx->id
        : (op_ctx->id = flecs_query_op_get_id(op, ctx));
    bool wildcard = ecs_id_is_wildcard(id);
    if (wildcard && (!not || id == ecs_pair(EcsWildcard, EcsWildcard))) {
        return flecs_query_sparse_wildcard(op, redo, ctx, id, false, not, 0);
    }

    bool result = flecs_query_sparse_with_id(op, redo, ctx, not,
        redo ? NULL : flecs_components_get(ctx->world, id), NULL);
    if (result && (!not || wildcard) && op->field_index != -1) {
        ctx->it->ids[op->field_index] = id;
    }

    return result;
}

bool flecs_query_sparse_up(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        /* Can use regular up traversal since sparse components are resolved
         * by the traversal cache */
        return flecs_query_up_with(op, redo, ctx);
    } else {
        return flecs_query_up_select(op, redo, ctx, 
            FlecsQueryUpSelectUp, FlecsQueryUpSelectSparse);
    }
}

bool flecs_query_sparse_self_up(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);
        ecs_query_up_ctx_t *up_ctx = flecs_op_ctx(ctx, op, up);
        ecs_iter_t *it = ctx->it;

        if (!redo) {
            op_ctx->self = true;
        }

        if (op_ctx->self) {
            bool result = flecs_query_sparse_with(op, redo, ctx, false);
            if (result) {
                if (op->flags & (EcsQueryIsEntity << EcsQuerySrc)) {
                    it->sources[op->field_index] = op->src.entity;
                } else {
                    it->sources[op->field_index] = 0;
                }

                flecs_reset_source_set_flag(it, op->field_index);
                return true;
            }

            op_ctx->self = false;
            redo = false;
        } else if (up_ctx->cur == -1) {
            return flecs_query_sparse_next_entity(op, ctx, op_ctx, true, NULL);
        }

next_up:
        if (!flecs_query_up_with(op, redo, ctx)) {
            return false;
        }

        if (up_ctx->cur != -1) {
            ecs_table_range_t row = flecs_query_get_range(
                op, &op->src, EcsQuerySrc, ctx);
            ecs_entity_t e = ecs_table_entities(row.table)[row.offset];
            if (op_ctx->sparse && flecs_sparse_has(op_ctx->sparse, e)) {
                redo = true;
                goto next_up;
            }

            return true;
        }

        flecs_query_sparse_init_range(op, ctx, op_ctx);
        return flecs_query_sparse_next_entity(op, ctx, op_ctx, true, NULL);
    } else {
        ecs_query_sparse_ctx_t *op_ctx = flecs_op_ctx(ctx, op, sparse);

        if (!redo) {
            op_ctx->self = true;
        }

        bool up_redo = true;

        if (op_ctx->self) {
            if (flecs_query_sparse_select(op, redo, ctx, 
                (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled)))
            {
                return true;
            }

            op_ctx->self = false;
            up_redo = false;

            goto next_table;
        }

next_entity: {
            ecs_sparse_t *sparse = op_ctx->sparse;
            op_ctx->sparse = flecs_op_ctx(ctx, op, up)->cr_with->sparse;
            bool result = flecs_query_sparse_next_entity(
                op, ctx, op_ctx, true, NULL);
            op_ctx->sparse = sparse;
            if (!result) {
                op_ctx->cur = op_ctx->prev_cur;
                goto next_table;
            }

            return true;
        }

next_table: {
            if (!flecs_query_up_select(op, up_redo, ctx, 
                FlecsQueryUpSelectUp, FlecsQueryUpSelectSparse))
            {
                return false;
            }

            up_redo = true;
            op_ctx->prev_cur = op_ctx->cur;

            flecs_query_sparse_init_range(op, ctx, op_ctx);

            goto next_entity;
        }
    }
}

bool flecs_query_sparse(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (written & (1ull << op->src.var)) {
        return flecs_query_sparse_with(op, redo, ctx, false);
    } else {
        return flecs_query_sparse_select(op, redo, ctx, 
            (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled));
    }
}

bool flecs_query_trivial_sparse_search(
    const ecs_query_run_ctx_t *ctx,
    bool redo)
{
    ecs_iter_t *it = ctx->it;
    const ecs_query_t *q = &ctx->query->pub;
    ecs_query_sparse_trivial_ctx_t *op_ctx = &ctx->op_ctx->is.sparse_trivial;
    int8_t i, field_count = q->field_count;

    if (!redo) {
        op_ctx->entities = flecs_iter_alloc(it, ECS_SIZEOF(ecs_entity_t) *
            FLECS_QUERY_SPARSE_BATCH_SIZE, ECS_ALIGNOF(ecs_entity_t));

        if (field_count == 1) {
            ecs_component_record_t *cr = flecs_components_get(
                ctx->world, q->ids[0]);
            if (!cr || !cr->sparse) {
                return false;
            }

            op_ctx->lead_sparse = cr->sparse;
        } else {
            op_ctx->sparse = flecs_iter_calloc_n(
                it, ecs_sparse_t*, field_count);
            int8_t lead = 0;
            for (i = 0; i < field_count; i ++) {
                ecs_component_record_t *cr = flecs_components_get(
                    ctx->world, q->ids[i]);
                if (!cr || !cr->sparse) {
                    return false;
                }

                op_ctx->sparse[i] = cr->sparse;
                if (op_ctx->sparse[i]->count < op_ctx->sparse[lead]->count) {
                    lead = i;
                }
            }

            op_ctx->lead_sparse = op_ctx->sparse[lead];
            op_ctx->sparse[lead] = op_ctx->sparse[0];
            op_ctx->sparse[0] = op_ctx->lead_sparse;
        }

        op_ctx->cur = 0;
    }

    ecs_sparse_t *lead_sparse = op_ctx->lead_sparse;
    const uint64_t *ids = flecs_sparse_ids(lead_sparse);
    int32_t cur = op_ctx->cur, count = flecs_sparse_count(lead_sparse);
    ecs_entity_t *entities = op_ctx->entities;
    int32_t n = 0;

    if (field_count == 1) {
        ecs_table_t *prev_table = NULL;
        bool filtered = false;
        for (; cur < count && n < FLECS_QUERY_SPARSE_BATCH_SIZE; cur ++) {
            ecs_entity_t e = ids[cur];
            ecs_record_t *r = flecs_entities_get(ctx->world, e);
            ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_table_t *table = r->table;
            ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);
            if (table != prev_table) {
                prev_table = table;
                filtered = table->flags & (EcsTableNotQueryable|
                    EcsTableIsPrefab|EcsTableIsDisabled);
            }
            if (!filtered) {
                entities[n ++] = e;
            }
        }
        goto yield;
    }

    for (; cur < count && n < FLECS_QUERY_SPARSE_BATCH_SIZE; cur ++) {
        ecs_entity_t e = ids[cur];

        for (i = 1; i < field_count; i ++) {
            if (!flecs_sparse_has(op_ctx->sparse[i], e)) {
                goto next;
            }
        }

        {
            ecs_record_t *r = flecs_entities_get(ctx->world, e);
            ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_table_t *table = r->table;
            ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);
            if (table->flags & 
                (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled))
            {
                goto next;
            }
        }

        entities[n ++] = e;
next:
        continue;
    }

yield:
    op_ctx->cur = cur;

    if (!n) {
        return false;
    }

    it->table = NULL;
    it->offset = 0;
    it->count = n;
    it->entities = entities;

    return true;
}

#endif // FLECS_QUERY_PLANS
