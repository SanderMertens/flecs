/**
 * @file query/engine/trivial_iter.c
 * @brief Iterator for trivial queries.
 */

#include "../../private_api.h"

void flecs_query_trivial_set_ids(
    ecs_query_run_ctx_t *ctx)
{
    const ecs_query_t *q = &ctx->query->pub;
    ecs_iter_t *it = ctx->it;

    int32_t i;
    for (i = 0; i < q->term_count; i ++) {
        const ecs_term_t *term = &q->terms[i];
        it->ids[term->field_index] = term->id;
    }
}

static int32_t flecs_query_record_entities(
    const ecs_component_record_t *cr,
    const ecs_entity_t **entities)
{
    if (cr->flags & EcsIdOrderedChildren) {
        *entities = cr->pair->ordered_children.array;
        return ecs_vec_count(&cr->pair->ordered_children);
    } else if (cr->flags & EcsIdDontFragment) {
        *entities = flecs_sparse_ids(cr->sparse);
        return flecs_sparse_count(cr->sparse);
    }

    *entities = NULL;
    return flecs_table_cache_count(&cr->cache);
}

int8_t flecs_query_find_rarest(
    const ecs_query_run_ctx_t *ctx,
    int32_t table_count)
{
    const ecs_query_t *q = &ctx->query->pub;
    if (q->term_count == 1 || (q->flags & EcsQueryHasScopes)) {
        return -1;
    }

    ecs_flags32_t flags = ((q->flags & EcsQueryTableOnly) ||
        (ctx->it->flags & EcsIterMatchEmptyTables))
            ? 0 : (EcsTermNonFragmentingChildOf|EcsTermDontFragment);

    const ecs_entity_t *entities;
    int64_t max = table_count / 4;
    int8_t t, result = -1;
    for (t = 0; t < q->term_count; t ++) {
        const ecs_term_t *term = &q->terms[t];
        if (term->flags_ & EcsTermIsOr) {
            return -1;
        }

        if ((term->src.id & EcsTraverseFlags) != EcsSelf ||
            (!(term->flags_ & EcsTermIsTrivial) &&
                (!(term->flags_ & flags) || term->oper != EcsAnd ||
                    (term->flags_ & (EcsTermIdInherited|EcsTermTransitive|
                        EcsTermReflexive|EcsTermIsMember)) ||
                    !ecs_term_match_this(term) ||
                    ecs_id_is_wildcard(term->id))))
        {
            continue;
        }

        ecs_component_record_t *cr = ctx->qit->cr_cache[term->field_index];
        if (!cr) {
            cr = ctx->qit->cr_cache[term->field_index] =
                flecs_components_get(ctx->world, term->id);
        }

        if (cr) {
            int64_t count = flecs_query_record_entities(cr, &entities);
            if (count * count < max) {
                max = count * count;
                result = t;
            }
        }
    }

    return result;
}

const ecs_table_cache_elem_t* flecs_query_skip_tables(
    const ecs_query_run_ctx_t *ctx,
    const ecs_table_cache_t *cache,
    int32_t rarest,
    const ecs_table_cache_elem_t *cur,
    const ecs_table_cache_elem_t *end)
{
    const ecs_component_record_t *cr =
        ctx->qit->cr_cache[ctx->query->pub.terms[rarest].field_index];
    const ecs_table_cache_elem_t *elems = cache->records.array;
    if (cur < elems || end > &elems[ecs_vec_count(&cache->records)]) {
        return cur;
    }

    const ecs_entity_t *entities;
    int32_t i, count = flecs_query_record_entities(cr, &entities);
    for (i = 0; i < count; i ++) {
        const ecs_table_record_t *tr = ecs_table_cache_get(
            cache, entities
                ? flecs_entities_get(ctx->world, entities[i])->table
                : ecs_vec_get_t(&cr->cache.records,
                    ecs_table_cache_elem_t, i)->table);
        if (tr) {
            const ecs_table_cache_elem_t *elem =
                &elems[flecs_table_cache_index(cache, tr)];
            if (elem >= cur && elem < end) {
                end = elem;
            }
        }
    }

    return end;
}

static bool flecs_query_trivial_search_init(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    ecs_flags64_t term_set)
{
    const ecs_query_t *q = &ctx->query->pub;
    ecs_component_record_t **cr_cache = ctx->qit->cr_cache;
    int32_t t, start_from = -1;

    for (t = 0; t < q->term_count; t ++) {
        if (term_set && !(term_set & (1llu << t))) {
            continue;
        }

        ecs_component_record_t *cr = cr_cache[q->terms[t].field_index] =
            flecs_components_get(ctx->world, q->terms[t].id);
        if (q->terms[t].oper != EcsAnd) {
            continue;
        }

        if (!cr) {
            return false;
        }

        if (start_from == -1) {
            start_from = t;
        }
    }

    ecs_assert(start_from != -1, ECS_INTERNAL_ERROR, NULL);

    bool result = flecs_table_cache_queryable_iter(
        &cr_cache[q->terms[start_from].field_index]->cache, &op_ctx->it,
        (q->flags & EcsQueryMatchEmptyTables)
            ? EcsTableEmpty|EcsTableNotEmpty : EcsTableNotEmpty);
    op_ctx->start_from = start_from;
    int32_t count = flecs_ito(int32_t, op_ctx->it.end - op_ctx->it.elems);
    op_ctx->rarest = count >= FLECS_QUERY_RARE_TERM_MIN_TABLES
        ? flecs_query_find_rarest(ctx, count) : -1;
    return result;
}

static FLECS_ALWAYS_INLINE bool flecs_query_trivial_next(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    bool skip,
    bool has_term_set,
    bool cond_set,
    ecs_flags64_t term_set)
{
    const ecs_query_t *q = &ctx->query->pub;
    const ecs_term_t *terms = q->terms;
    ecs_iter_t *it = ctx->it;
    int32_t t, term_count = q->term_count;
    uint64_t q_filter = q->bloom_filter;
    ecs_component_record_t **cr_cache = ctx->qit->cr_cache;
    int32_t first = (has_term_set || cond_set) ? op_ctx->start_from : 0;
    int32_t field = has_term_set ? terms[first].field_index : first;
    ecs_table_cache_iter_t table_it = op_ctx->it;

next:
    if (skip) {
        table_it.elems = flecs_query_skip_tables(ctx, &cr_cache[field]->cache,
            op_ctx->rarest, table_it.elems, table_it.end);
    }

    const ecs_table_cache_elem_t *elem = flecs_table_cache_next(&table_it);
    if (!elem) {
        return false;
    }

    ecs_table_t *table = elem->table;
    if (!flecs_table_bloom_filter_test(table, q_filter)) {
        goto next;
    }

    int16_t *columns = ECS_CONST_CAST(int16_t*, it->columns);
    for (t = cond_set ? 0 : (first + 1); t < term_count; t ++) {
        if ((has_term_set && !(term_set & (1llu << t))) ||
            (cond_set && t == first))
        {
            continue;
        }

        int32_t f = has_term_set ? terms[t].field_index : t;
        ecs_component_record_t *cr = cr_cache[f];
        if (cond_set && !cr) {
            cr = cr_cache[f] = flecs_components_get(ctx->world, terms[t].id);
        }

        ecs_assert(cr || cond_set, ECS_INTERNAL_ERROR, NULL);

        const ecs_table_record_t *tr = (cond_set && !cr)
            ? NULL : flecs_component_get_table(cr, table);
        if (cond_set ? terms[t].oper == (tr ? EcsNot : EcsAnd) : !tr) {
            goto next;
        }

        if (cond_set) {
            ECS_TERMSET_COND(it->set_fields, 1llu << f, tr);
        }

        it->trs[f] = tr;
        columns[f] = tr ? tr->column : -1;
    }

    op_ctx->it = table_it;
    it->trs[field] = elem->tr;
    columns[field] = elem->column;

    if (!has_term_set) {
        it->table = table;
        it->count = ecs_table_count(table);
        it->entities = ecs_table_entities(table);
#ifdef FLECS_QUERY_PLANS
    } else {
        ctx->vars[0].range = (ecs_table_range_t){ .table = table };
#endif
    }

    return true;
}

FLECS_NOINLINE bool flecs_query_trivial_next_generic(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    ecs_flags64_t term_set)
{
    return flecs_query_trivial_next(ctx, op_ctx, op_ctx->rarest != -1,
        term_set != 0,
        !term_set && (ctx->query->pub.flags & EcsQueryHasCondSet), term_set);
}

bool flecs_query_is_trivial_search(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    bool redo)
{
    if (!redo) {
        if (!flecs_query_trivial_search_init(ctx, op_ctx, 0)) {
            return false;
        }

        if (op_ctx->rarest != -1 ||
            (ctx->query->pub.flags & EcsQueryHasCondSet))
        {
            ctx->it->flags ^= EcsIterTrivialSearch|EcsIterTrivialGeneric;
            return flecs_query_trivial_next_generic(ctx, op_ctx, 0);
        }
    }

    return flecs_query_trivial_next(ctx, op_ctx, false, false, false, 0);
}

bool flecs_query_trivial_test(
    const ecs_query_run_ctx_t *ctx,
    bool redo,
    ecs_flags64_t term_set)
{
    if (redo) {
        return false;
    } else {
        const ecs_query_impl_t *impl = ctx->query;
        const ecs_query_t *q = &impl->pub;
        const ecs_term_t *terms = q->terms;
        ecs_iter_t *it = ctx->it;
        int32_t t, term_count = impl->pub.term_count;

        ecs_table_t *table = it->table;
        ecs_assert(table != NULL, ECS_INVALID_OPERATION,
            "the iterator constraint is missing a table");

        if (!flecs_table_bloom_filter_test(table, q->bloom_filter)) {
            return false;
        }

        int16_t *columns = ECS_CONST_CAST(int16_t*, it->columns);
        for (t = 0; t < term_count; t ++) {
            if (!(term_set & (1llu << t))) {
                continue;
            }

            const ecs_term_t *term = &terms[t];
            ecs_component_record_t *cr = flecs_components_get(q->world, term->id);
            if (!cr) {
                return false;
            }

            const ecs_table_record_t *tr = flecs_component_get_table(cr, table);
            if (!tr) {
                return false;
            }

            it->trs[term->field_index] = tr;
            columns[term->field_index] = tr->column;
        }

        it->entities = ecs_table_entities(table);
        if (it->entities) {
            it->entities = &it->entities[it->offset];
        }

        return true;
    }
}

#ifdef FLECS_QUERY_PLANS

bool flecs_query_trivial_search(
    const ecs_query_run_ctx_t *ctx,
    ecs_query_trivial_ctx_t *op_ctx,
    bool redo,
    ecs_flags64_t term_set)
{
    if (!redo && !flecs_query_trivial_search_init(ctx, op_ctx, term_set)) {
        return false;
    }

    return op_ctx->rarest == -1
        ? flecs_query_trivial_next(ctx, op_ctx, false, true, false, term_set)
        : flecs_query_trivial_next_generic(ctx, op_ctx, term_set);
}

#endif // FLECS_QUERY_PLANS
