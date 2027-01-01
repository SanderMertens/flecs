/**
 * @file query/engine/eval_tree.c
 * @brief Hierarchy evaluation (ChildOf pairs/Parent components).
 */

#include "../../private_api.h"

#ifdef FLECS_QUERY_PLANS

const EcsParent* flecs_query_tree_get_parents(
    ecs_table_range_t range)
{
    int32_t parent_column = range.table->component_map[ecs_id(EcsParent)];
    ecs_assert(parent_column > 0, ECS_INTERNAL_ERROR, NULL);
    return ecs_table_get_column(range.table, parent_column - 1, range.offset);
}

static bool flecs_query_children_need_filter(
    const ecs_query_op_t *op,
    ecs_component_record_t *cr)
{
    uint32_t filter = flecs_ito(uint32_t, op->other) &
        (EcsTableIsDisabled|EcsTableIsPrefab);
    if (!filter) {
        return false;
    }

    ecs_pair_record_t *pr = cr->pair;
    if (((filter & EcsTableIsDisabled) && pr->disabled_children) ||
        ((filter & EcsTableIsPrefab) && pr->prefab_children))
    {
        return true;
    }

    ecs_table_cache_iter_t it;
    if (flecs_table_cache_iter(&cr->cache, &it, EcsTableNotEmpty)) {
        const ecs_table_cache_elem_t *elem;
        while ((elem = flecs_table_cache_next(&it))) {
            if (elem->table->flags & filter) {
                return true;
            }
        }
    }

    return false;
}

static ecs_table_range_t flecs_query_tree_next_children(
    const ecs_query_run_ctx_t *ctx,
    const ecs_vec_t *children,
    int32_t *cur,
    int32_t count)
{
    bool single = ctx->query->pub.flags & EcsQueryMatchSingleChildren;
    ecs_table_range_t range = flecs_range_from_entities(ctx->world,
        ecs_vec_get_t(children, ecs_entity_t, *cur), single ? 1 : count - *cur);
    *cur += range.count;
    return range;
}

static bool flecs_query_tree_select_children(
    const ecs_query_op_t *op,
    const ecs_query_run_ctx_t *ctx,
    const ecs_vec_t *children,
    int32_t *cur,
    int32_t count)
{
    while (*cur < count) {
        ecs_table_range_t range = flecs_query_tree_next_children(
            ctx, children, cur, count);
        if (!flecs_query_table_filter(range.table, op->other,
            (EcsTableIsDisabled|EcsTableIsPrefab)))
        {
            flecs_query_var_set_range(op, op->src.var,
                range.table, range.offset, range.count, ctx);
            return true;
        }
    }

    return false;
}

static bool flecs_query_tree_with_children(
    const ecs_query_op_t *op,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_tree_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree);
    ecs_table_range_t range = op_ctx->range;
    int32_t end = range.offset + range.count;

    while (op_ctx->cur < op_ctx->count) {
        ecs_table_range_t r = flecs_query_tree_next_children(
            ctx, op_ctx->children, &op_ctx->cur, op_ctx->count);
        int32_t skip = ECS_MAX(range.offset - r.offset, 0);
        r.offset += skip;
        r.count = ECS_MIN(r.count - skip, end - r.offset);
        if (r.table != range.table || r.count <= 0) {
            continue;
        }

        flecs_query_iter_set_id(ctx->it, op->field_index,
            ecs_childof(op_ctx->tgt));
        flecs_query_src_set_range(op, &r, ctx);
        return true;
    }

    flecs_query_src_set_range(op, &op_ctx->range, ctx);
    return false;
}

static bool flecs_query_tree_with_parent(
    const ecs_query_op_t *op,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_tree_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree);
    ecs_table_range_t range = op_ctx->range;
    const EcsParent *parents = op_ctx->parents;
    bool single = ctx->query->pub.flags & EcsQueryMatchSingleChildren;

    ecs_entity_t tgt = op_ctx->tgt;
    int32_t i = op_ctx->cur;

    for (; i < range.count; i ++) {
        ecs_entity_t parent = parents[i].value;
        if (tgt != EcsWildcard && (uint32_t)parent != tgt) {
            continue;
        }

        ecs_table_range_t r = { range.table, range.offset + i, 1 };
        while (++ i < range.count && !single && parents[i].value == parent) {
            r.count ++;
        }

        op_ctx->cur = i;
        ecs_id_t actual_id = flecs_query_iter_set_id(
            ctx->it, op->field_index, ecs_childof(parent));
        if (tgt == EcsWildcard) {
            flecs_query_set_vars(op, actual_id, ctx);
        }

        flecs_query_src_set_range(op, &r, ctx);
        return true;
    }

    flecs_query_src_set_range(op, &op_ctx->range, ctx);
    return false;
}

static bool flecs_query_tree_select(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_tree_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree);

    if (!redo) {
        ecs_id_t id = flecs_query_op_get_id(op, ctx);
        ecs_assert(ECS_PAIR_FIRST(id) == EcsChildOf, 
            ECS_INTERNAL_ERROR, NULL);
        op_ctx->tgt = ECS_PAIR_SECOND(id);
        op_ctx->cur = 0;

        ecs_component_record_t *cr = flecs_components_get(ctx->world, id);
        if (!cr) {
            return false;
        }

        if (!(cr->flags & EcsIdOrderedChildren)) {
            op_ctx->tgt = 0;
            return flecs_query_and(op, redo, ctx);
        }

        ecs_assert(op_ctx->tgt != EcsWildcard, ECS_INTERNAL_ERROR, NULL);
        ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
        op_ctx->children = &cr->pair->ordered_children;
        op_ctx->count = ecs_vec_count(op_ctx->children);
    } else {
        if (!op_ctx->tgt) {
            return flecs_query_and(op, redo, ctx);
        }
    }

    return flecs_query_tree_select_children(
        op, ctx, op_ctx->children, &op_ctx->cur, op_ctx->count);
}

static bool flecs_query_tree_select_any(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_id_t pair)
{
    ecs_query_tree_wildcard_ctx_t *op_ctx = flecs_op_ctx(
        ctx, op, tree_wildcard);
    ecs_iter_t *it = ctx->it;
    int8_t field_index = op->field_index;
    ecs_assert(field_index >= 0, ECS_INTERNAL_ERROR, NULL);

    if (!redo) {
        op_ctx->cr = ctx->world->cr_childof_wildcard;
        ecs_assert(op_ctx->cr != NULL, ECS_INTERNAL_ERROR, NULL);
        op_ctx->state = EcsQueryTreeIterEntities;
    }

next:
    switch(op_ctx->state) {
    case EcsQueryTreeIterEntities: {
        bool result = flecs_query_select_w_id(
            op, redo, ctx, ecs_id(EcsParent), 
                (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled));
        if (!result) {
            op_ctx->state = EcsQueryTreeIterTables;
            redo = false;
            goto next;
        }

        it->ids[field_index] = ecs_pair(EcsChildOf, EcsWildcard);
        return true;
    }
    case EcsQueryTreeIterTables: {
        bool result = flecs_query_select_w_id(
            op, redo, ctx, pair, 
                (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled));
        if (!result) {
            return false;
        }

        if (op->match_flags & EcsTermMatchAny) {
            it->ids[field_index] = pair;
        }
        return true;
    }
    case EcsQueryTreeIterNext:
    default:
        return false;
    }
}

static bool flecs_query_tree_select_wildcard(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool bulk_return)
{
    ecs_iter_t *it = ctx->it;
    int8_t field_index = op->field_index;
    ecs_assert(field_index >= 0, ECS_INTERNAL_ERROR, NULL);

    ecs_id_t id = flecs_query_op_get_id(op, ctx);
    ecs_assert(ECS_PAIR_FIRST(id) == EcsChildOf, 
        ECS_INTERNAL_ERROR, NULL);
    ecs_entity_t tgt = ECS_PAIR_SECOND(id);
    if (tgt != EcsWildcard) {
        it->ids[field_index] = id;

        /* Happens when variable has been constrained */
        if (bulk_return) {
            return flecs_query_children(op, redo, ctx);
        } else {
            return flecs_query_tree_select(op, redo, ctx);
        }
    }

    ecs_query_tree_wildcard_ctx_t *op_ctx = flecs_op_ctx(
        ctx, op, tree_wildcard);

    if (!redo) {
        op_ctx->cr = ctx->world->cr_childof_wildcard;
        ecs_assert(op_ctx->cr != NULL, ECS_INTERNAL_ERROR, NULL);
        op_ctx->state = EcsQueryTreeIterNext;
    }

next:
    switch(op_ctx->state) {

    /* Select next (ChildOf, parent) pair */
    case EcsQueryTreeIterNext: {
        ecs_component_record_t *cr = op_ctx->cr =
            flecs_component_first_next(op_ctx->cr);
        if (!cr) {
            return false;
        }

        if (cr == ctx->world->cr_childof_0) {
            goto next;
        }

        flecs_query_var_reset(op->src.var, ctx);
        if (op->match_flags & EcsTermMatchAny) {
            it->ids[field_index] = ecs_childof(EcsWildcard);
        } else {
            it->ids[field_index] = op_ctx->cr->id;
        }

        if (cr->flags & EcsIdOrderedChildren) {
            ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_vec_t *v_children = &cr->pair->ordered_children;
            if (bulk_return && !flecs_query_children_need_filter(op, cr)) {
                op_ctx->state = EcsQueryTreeIterNext;
                it->table = NULL;
                it->offset = 0;
                it->entities = ecs_vec_first_t(v_children, ecs_entity_t);
                it->count = ecs_vec_count(v_children);
                goto done;
            } else {
                op_ctx->count = ecs_vec_count(v_children);
                op_ctx->cur = 0;
                op_ctx->state = EcsQueryTreeIterEntities;
                goto next;
            }
        } else {
            if (!flecs_component_iter(cr, &op_ctx->it)) {
                op_ctx->state = EcsQueryTreeIterNext;
            } else {
                op_ctx->state = EcsQueryTreeIterTables;
            }
        }

        goto next;
    }

    /* Iterate tables for (ChildOf, parent) */
    case EcsQueryTreeIterTables: {
        const ecs_table_record_t *tr = flecs_component_next(&op_ctx->it);
        if (!tr) {
            op_ctx->state = EcsQueryTreeIterNext;
            goto next;
        } else {
            ecs_table_t *table = tr->hdr.table;
            if (!ecs_table_count(table) || (table->flags & EcsTableNotQueryable) ||
                flecs_query_table_filter(table, op->other, 
                    (EcsTableIsDisabled|EcsTableIsPrefab)))
            {
                goto next;
            }

            flecs_query_it_set_tr(it, field_index, tr);
            flecs_query_var_set_range(op, op->src.var, table, 0, 0, ctx);
            goto done;
        }
    }

    /* Return ordered entities for (ChildOf, parent) */
    case EcsQueryTreeIterEntities: {
        if (!flecs_query_tree_select_children(op, ctx,
            &op_ctx->cr->pair->ordered_children, &op_ctx->cur, op_ctx->count))
        {
            op_ctx->state = EcsQueryTreeIterNext;
            goto next;
        }
    }
    }

done:
    flecs_query_set_vars(op, it->ids[field_index], ctx);
    return true;
}

bool flecs_query_tree_with(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_tree_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree);

    if (redo) {
        if (op_ctx->tgt) {
            if (op_ctx->state == EcsQueryTreeIterEntities) {
                return flecs_query_tree_with_children(op, ctx);
            }
            return flecs_query_tree_with_parent(op, ctx);
        }

        flecs_query_src_set_range(op, &op_ctx->range, ctx);
        return false;
    }

    ecs_table_range_t range = flecs_query_get_range(
        op, &op->src, EcsQuerySrc, ctx);
    if (!range.count) {
        range.count = ecs_table_count(range.table);
    }

    op_ctx->range = range;
    op_ctx->tgt = 0;
    op_ctx->state = EcsQueryTreeIterTables;

    ecs_table_t *table = range.table;
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    /* Fragmenting childof */
    if (table->flags & EcsTableHasChildOf) {
        if (op->match_flags & EcsTermMatchAny) {
            return flecs_query_and_any(op, redo, ctx);
        } else {
            return flecs_query_with(op, redo, ctx);
        }
    }

    ecs_iter_t *it = ctx->it;
    ecs_id_t id = flecs_query_op_get_id(op, ctx);
    ecs_assert(ECS_IS_PAIR(id), ECS_INTERNAL_ERROR, NULL);
    ecs_assert(ECS_PAIR_FIRST(id) == EcsChildOf, ECS_INTERNAL_ERROR, NULL);
    ecs_entity_t tgt = ECS_PAIR_SECOND(id);

    /* Root */
    if (!(table->flags & EcsTableHasParent) ||
        (op->kind == EcsQueryTreeSelfUpPre && tgt))
    {
        if (!tgt) {
            int8_t field_index = op->field_index;
            it->set_fields &= (ecs_termset_t)~(1llu << field_index);
            flecs_query_iter_set_id(it, op->field_index, ecs_childof(EcsWildcard));
            return true;
        }

        return false;
    }

    /* Non-fragmenting childof */
    const EcsParent *parents = flecs_query_tree_get_parents(range);
    flecs_query_it_set_tr(it, op->field_index, NULL);

    /* Evaluating a single entity */
    if (range.count == 1) {
        ecs_entity_t parent = parents[0].value;

        /* Wildcard query */
        if (tgt == EcsWildcard) {
            if (op->match_flags & EcsTermMatchAny) {
                flecs_query_iter_set_id(it, op->field_index, ecs_childof(EcsWildcard));
            } else {
                ecs_id_t actual_id = flecs_query_iter_set_id(it, op->field_index, 
                    ecs_childof(parent));
                flecs_query_set_vars(op, actual_id, ctx);
            }

        /* Parent query */
        } else {
            if ((uint32_t)parent != tgt) {
                return false;
            }

            ecs_id_t actual_id = flecs_query_iter_set_id(it, op->field_index,
                ecs_childof(parent));
            flecs_query_set_vars(op, actual_id, ctx);
        }

    /* Evaluating an entity range */
    } else {
        /* Wildcard query */
        if (tgt == EcsWildcard) {
            if (op->match_flags & EcsTermMatchAny) {
                flecs_query_iter_set_id(it, op->field_index, ecs_childof(EcsWildcard));
            } else {
                op_ctx->parents = parents;
                op_ctx->tgt = tgt;
                op_ctx->cur = 0;
                return flecs_query_tree_with_parent(op, ctx);
            }

        /* Parent query */
        } else {
            ecs_component_record_t *cr = flecs_components_get(
                ctx->world, ecs_pair(EcsChildOf, tgt));
            if (!cr) {
                return false;
            }

            if (!flecs_component_has_non_fragmenting_childof(cr)) {
                return false;
            }

            ecs_vec_t *children = &cr->pair->ordered_children;
            int32_t count = ecs_vec_count(children);
            bool ordered = false;
#ifdef FLECS_CACHED_QUERIES
            ordered = ctx->query->cache &&
                ctx->query->cache->order_by_callback;
#endif
            if (count < range.count && !ordered) {
                op_ctx->children = children;
                op_ctx->count = count;
                op_ctx->cur = 0;
                op_ctx->tgt = tgt;
                op_ctx->state = EcsQueryTreeIterEntities;
                return flecs_query_tree_with_children(op, ctx);
            }

            op_ctx->parents = parents;
            op_ctx->tgt = tgt;
            op_ctx->cur = 0;

            return flecs_query_tree_with_parent(op, ctx);
        }
    }

    return true;
}

static bool flecs_query_tree_with_pre(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    ecs_table_range_t range = flecs_query_get_range(
        op, &op->src, EcsQuerySrc, ctx);

    if (range.table->flags & EcsTableHasChildOf) {
        bool result = flecs_query_with(op, redo, ctx);
        if (op->match_flags & EcsTermMatchAny) {
            flecs_query_iter_set_id(
                ctx->it, op->field_index, ecs_childof(EcsWildcard));
        }

        return result;
    }

    if ((range.table->flags & EcsTableHasParent) &&
        ctx->query->pub.terms[op->term_index].oper != EcsNot)
    {
        flecs_query_iter_set_id(
            ctx->it, op->field_index, ecs_pair(EcsChildOf, EcsWildcard));
        return true;
    }

    return false;
}

static bool flecs_query_children_select(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_tree_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree);
    ecs_assert(op_ctx->tgt == 0, ECS_INTERNAL_ERROR, NULL);
    ecs_iter_t *it = ctx->it;

    if (!redo) {
        ecs_id_t id = flecs_query_op_get_id(op, ctx);
        ecs_assert(ECS_PAIR_FIRST(id) == EcsChildOf, 
            ECS_INTERNAL_ERROR, NULL);

        ecs_entity_t tgt = ECS_PAIR_SECOND(id);
        ecs_assert(tgt != EcsWildcard, ECS_INTERNAL_ERROR, NULL);
        ecs_assert(tgt != EcsAny, ECS_INTERNAL_ERROR, NULL);
        (void)tgt;

        ecs_component_record_t *cr = flecs_components_get(ctx->world, id);
        if (!cr) {
            return false;
        }

        op_ctx->tgt = 0;
        if (!(cr->flags & EcsIdOrderedChildren)) {
            /* No vector with ordered children, forward to regular search. */
            op_ctx->state = EcsQueryTreeIterTables;
            goto next;
        }

        ecs_pair_record_t *pr = cr->pair;
        ecs_assert(pr != NULL, ECS_INTERNAL_ERROR, NULL);
        ecs_vec_t *v_children = &pr->ordered_children;

        if (!flecs_query_children_need_filter(op, cr)) {
            it->table = NULL;
            it->offset = 0;
            it->entities = ecs_vec_first_t(v_children, ecs_entity_t);
            it->count = ecs_vec_count(v_children);
            return true;
        } else {
           /* Flag that we're going to iterate each entity separately because we
            * need to filter out disabled entities. */
           op_ctx->state = EcsQueryTreeIterEntities;
           op_ctx->children = v_children;
           op_ctx->cur = 0;
           op_ctx->count = ecs_vec_count(v_children);
        }
    } else {
        if (!op_ctx->state) {
            return false;
        }
    }

next:
    if (op_ctx->state == EcsQueryTreeIterEntities) {
        while (op_ctx->cur < op_ctx->count) {
            ecs_entity_t *e = ecs_vec_get_t(
                op_ctx->children, ecs_entity_t, op_ctx->cur ++);
            if (!flecs_query_table_filter(ecs_get_table(ctx->world, *e),
                op->other, (EcsTableIsDisabled|EcsTableIsPrefab)))
            {
                it->entities = e;
                it->count = 1;
                return true;
            }
        }

        return false;
    } else {
        ecs_assert(op_ctx->state == EcsQueryTreeIterTables, 
            ECS_INTERNAL_ERROR, NULL);
        return flecs_query_and(op, redo, ctx);
    }
}

static bool flecs_query_children_with(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    ecs_table_range_t range = flecs_query_get_range(
        op, &op->src, EcsQuerySrc, ctx);
    if (range.table->flags & EcsTableHasChildOf) {
        return flecs_query_and(op, redo, ctx);
    }

    if (!(range.table->flags & EcsTableHasParent)) {
        /* If table doesn't have ChildOf or Parent, its entities don't have
         * parents. */
        return false;
    }

    ecs_id_t id = flecs_query_op_get_id(op, ctx);
    ecs_assert(ECS_PAIR_FIRST(id) == EcsChildOf, ECS_INTERNAL_ERROR, NULL);

    ecs_entity_t tgt = ECS_PAIR_SECOND(id);
    if (tgt == EcsWildcard || tgt == EcsAny) {
        /* Entities in table have parents, so wildcard will always match. */
        return true;
    }

    /* TODO: if a ChildOf query is constrained to a table with Parent component,
     * only some entities in the table may match the query. TBD on what the 
     * behavior should be in this case. For now the query engine only supports
     * constraining the query to a single entity or an entire table. */
    ecs_assert(range.count < 2, ECS_UNSUPPORTED, 
        "can only use set_var() to a single entity for ChildOf($this, parent) terms");

    if (range.count == 0) {
        /* If matching the entire table, return true. Even though not all 
         * entities in the table may match, this lets us add tables with the
         * Parent component to query caches. */
        return true;
    }

    if (flecs_query_table_filter(range.table, op->other, 
        EcsTableIsDisabled|EcsTableIsPrefab)) 
    {
        return false;
    }

    const EcsParent *parents = flecs_query_tree_get_parents(range);
    if ((uint32_t)parents->value == tgt) {
        return true;
    }

    return false;
}

bool flecs_query_children(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        return flecs_query_children_with(op, redo, ctx);
    } else {
        return flecs_query_children_select(op, redo, ctx);
    }
}

bool flecs_query_tree_and(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        return flecs_query_tree_with(op, redo, ctx);
    } else {
        return flecs_query_tree_select(op, redo, ctx);
    }
}

bool flecs_query_tree_and_wildcard(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool bulk_return)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        return flecs_query_tree_with(op, redo, ctx);
    } else {
        if (op->match_flags & EcsTermMatchAny) {
            return flecs_query_tree_select_any(
                op, redo, ctx, ecs_pair(EcsChildOf, EcsWildcard));
        } else {
            return flecs_query_tree_select_wildcard(op, redo, ctx, bulk_return);
        }
    }
}

bool flecs_query_tree_pre(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        return flecs_query_tree_with_pre(op, redo, ctx);
    } else {
        ecs_id_t id = flecs_query_op_get_id(op, ctx);
        return flecs_query_tree_select_any(op, redo, ctx, id);
    }
}

bool flecs_query_tree_post(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    /* Source should have been written as this instruction can only be inserted
     * after a cache instruction has been evaluated. */
    uint64_t written = ctx->written[ctx->op_index];
    ecs_assert(flecs_ref_is_written(op, &op->src, EcsQuerySrc, written),
        ECS_INTERNAL_ERROR, NULL);
    (void)written;

    ecs_table_range_t range = flecs_query_get_range(
        op, &op->src, EcsQuerySrc, ctx);

    if (range.table->flags & EcsTableHasChildOf) {
        return !redo;
    }

    /* Shouldn't have gotten here if the table has neither ChildOf nor Parent */
    ecs_assert(range.table->flags & EcsTableHasParent, ECS_INTERNAL_ERROR, NULL);

    return flecs_query_tree_with(op, redo, ctx);
}

bool flecs_query_tree_up_pre(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool self)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        if (self) {
            return flecs_query_self_up(op, redo, ctx);
        } else {
            return flecs_query_up(op, redo, ctx);
        }
    } else {
        ecs_query_tree_pre_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree_pre);
        if (!redo) {
            op_ctx->state = EcsQueryTreeIterTables;
        }

        if (op_ctx->state == EcsQueryTreeIterTables) {
            bool result;
retry:
            if (self) {
                result = flecs_query_self_up(op, redo, ctx);
            } else {
                result = flecs_query_up(op, redo, ctx);
            }

            if (!result) {
                op_ctx->state = EcsQueryTreeIterEntities;
                redo = false;
            } else {
                ecs_table_range_t range = flecs_query_get_range(
                    op, &op->src, EcsQuerySrc, ctx);
                ecs_assert(range.table != NULL, ECS_INTERNAL_ERROR, NULL);
                if (range.table->flags & EcsTableHasParent) {
                    /* Skip tables with Parent, since we'll yield all tables 
                     * with Parent in the second phase. */
                    redo = true;
                    goto retry;
                }

                return true;
            }
        }

        bool result = flecs_query_select_w_id(op, redo, ctx, ecs_id(EcsParent), 
            (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled));
        if (result) {
            /* Signal this table needs post processing */
            ctx->it->sources[op->field_index] = EcsWildcard;
            ECS_CONST_CAST(int16_t*, ctx->it->columns)[op->field_index] = -1;
        }

        return result;
    }
}

static void flecs_query_tree_up_reset_field(
    const ecs_query_op_t *op,
    const ecs_query_run_ctx_t *ctx,
    ecs_id_t id)
{
    ecs_iter_t *it = ctx->it;
    if (id) {
        it->ids[op->field_index] = id;
        flecs_query_set_vars(op, id, ctx);
    }

    it->sources[op->field_index] = 0;
    flecs_query_it_set_tr(it, op->field_index, NULL);
    flecs_reset_source_set_flag(it, op->field_index);
}

static bool flecs_query_tree_up_rows(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_table_range_t range,
    bool not_oper,
    bool reset_field)
{
    ecs_query_tree_up_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree_up);
    ecs_query_up_ctx_t *up_ctx = &op_ctx->is.up_;
    ecs_iter_t *it = ctx->it;
    uint64_t field_bit = 1llu << op->field_index;

    if (!redo) {
        if (!range.count) {
            range.count = ecs_table_count(range.table);
        }

        op_ctx->range = range;
        op_ctx->cur = flecs_query_up_init(op, ctx, up_ctx) || !up_ctx->trav;
        if (!op_ctx->cur) {
            if (not_oper) {
                if (reset_field) {
                    flecs_query_tree_up_reset_field(op, ctx, up_ctx->with);
                }
            } else {
                it->set_fields &= (ecs_termset_t)~field_bit;
            }

            return true;
        }

        flecs_query_up_parent_begin(up_ctx, op_ctx->range);
    } else {
        if (!op_ctx->cur) {
            return false;
        }
    }

    ecs_trav_up_t up;
    bool found;
    while (flecs_query_up_parent_next(op, ctx, up_ctx, &up, &found)) {
        ecs_entity_t parent = up_ctx->parents[up_ctx->cur].value;
        bool self = parent && (ctx->query->pub.terms[op->term_index].src.id &
            EcsSelf) && ecs_id_match(ecs_childof(parent), up_ctx->with);
        if (not_oper && (found || self)) {
            continue;
        }

        if (reset_field) {
            flecs_query_tree_up_reset_field(op, ctx,
                self ? ecs_childof(parent) : up_ctx->with);
        }

        if (self || (found && flecs_query_up_set_fields(op, ctx, up_ctx, &up))) {
            it->set_fields |= (ecs_termset_t)field_bit;
        } else {
            it->set_fields &= (ecs_termset_t)~field_bit;
        }

        return true;
    }

    flecs_query_src_set_range(op, &op_ctx->range, ctx);
    return false;
}

bool flecs_query_tree_up_post(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool self)
{
    ecs_query_tree_up_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree_up);

    /* Source should have been written as this instruction can only be inserted
     * after a cache instruction has been evaluated. */
    uint64_t written = ctx->written[ctx->op_index];
    ecs_assert(flecs_ref_is_written(op, &op->src, EcsQuerySrc, written),
        ECS_INTERNAL_ERROR, NULL);
    (void)written;

    ecs_table_range_t range = flecs_query_get_range(
        op, &op->src, EcsQuerySrc, ctx);

    /* Passthrough tables with ChildOf pair */
    if (!(range.table->flags & EcsTableHasParent)) {
        return !redo;
    }

    if (!redo) {
        op_ctx->tgt = ctx->it->sources[op->field_index];
    }

    const ecs_term_t *term = &ctx->query->pub.terms[op->term_index];

    /* Passthrough tables that own the component */
    if (term->oper != EcsNot && term->trav && op_ctx->tgt != EcsWildcard) {
        return !redo;
    }

    bool result;
    if (term->oper == EcsNot) {
        result = flecs_query_tree_up_rows(op, redo, ctx, range, true, false);
    } else if (term->oper == EcsOptional) {
        result = flecs_query_tree_up_rows(op, redo, ctx, range, false, true);
    } else if (self) {
        result = flecs_query_self_up_with(op, redo, ctx);
    } else {
        result = flecs_query_up_with(op, redo, ctx);
    }

    if (!result) {
        ctx->it->sources[op->field_index] = op_ctx->tgt;
    }

    return result;
}

bool flecs_query_tree_up_not(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    bool self)
{
    ecs_table_range_t range = flecs_query_get_range(
        op, &op->src, EcsQuerySrc, ctx);
    if (!range.table) {
        return false;
    }

    ecs_query_tree_up_ctx_t *op_ctx = flecs_op_ctx(ctx, op, tree_up);
    bool not = ctx->query->pub.terms[op->term_index].oper == EcsNot &&
        !(op->match_flags & EcsTermIsToggle);
    if (redo ? op_ctx->matched : (!(range.table->flags & EcsTableHasParent) ||
        (self && flecs_query_with(op, false, ctx))))
    {
        bool result = self ? flecs_query_self_up_with(op, redo, ctx)
            : flecs_query_up_with(op, redo, ctx);
        op_ctx->matched = result;
        op_ctx->cur = 0;
        if (result) {
            ECS_TERMSET_SET(ctx->it->set_fields, 1llu << op->field_index);
            return !not;
        }

        if (redo) {
            return false;
        }

        ECS_TERMSET_CLEAR(ctx->it->set_fields, 1llu << op->field_index);
        flecs_query_tree_up_reset_field(op, ctx, flecs_query_op_get_id(op, ctx));
        return true;
    }

    op_ctx->matched = false;
    return flecs_query_tree_up_rows(op, redo, ctx, range, not, true);
}

#endif // FLECS_QUERY_PLANS
