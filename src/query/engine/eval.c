/**
 * @file query/engine/eval.c
 * @brief Query engine implementation.
 */

#include "../../private_api.h"

#ifdef FLECS_QUERY_PLANS

// #define FLECS_QUERY_TRACE

#ifdef FLECS_QUERY_TRACE
static int flecs_query_trace_indent = 0;
#endif

static bool flecs_query_dispatch(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx);

/* Test whether the type has to be searched to find the ids matched by a term
 * with component inheritance. A table record that was registered for a base id
 * describes the derived ids in the table exactly, so the record index/count can
 * be used as-is. A table that stores the base id itself can also store ids that
 * derive from it, which are not covered by the record. */
static
bool flecs_query_must_search_derived(
    const ecs_query_op_t *op,
    const ecs_component_record_t *cr,
    ecs_table_t *table,
    const ecs_table_record_t *tr)
{
    return (op->match_flags & EcsTermIdInherited) &&
        (cr->flags & EcsIdHasDerived) &&
        (table->flags & EcsTableHasDerived) &&
        !flecs_table_record_is_inherited(table, tr);
}

/* Find the first id in the table type that matches or derives from id. */
static
int16_t flecs_query_search_derived(
    const ecs_query_run_ctx_t *ctx,
    ecs_table_t *table,
    ecs_id_t id)
{
    int32_t column = flecs_table_offset_search_w_inherited(
        ctx->world, table, 0, id, NULL);
    ecs_assert(column != -1, ECS_INTERNAL_ERROR, NULL);
    return flecs_ito(int16_t, column);
}

bool flecs_query_select_w_id(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_id_t id,
    ecs_flags32_t filter_mask)
{
    ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);
    ecs_component_record_t *cr = op_ctx->cr;
    ecs_table_t *table = NULL;

    if (!redo) {
        if (!cr || cr->id != id) {
            cr = op_ctx->cr = flecs_components_get(ctx->world, id);
            if (!cr) {
                return false;
            }
        }

        if (ctx->query->pub.flags & EcsQueryMatchEmptyTables) {
            if (!flecs_table_cache_iter(&cr->cache, &op_ctx->it, EcsTableEmpty|EcsTableNotEmpty)) {
                return false;
            }
        } else {
            if (!flecs_table_cache_iter(&cr->cache, &op_ctx->it, EcsTableNotEmpty)) {
                return false;
            }
        }
    }

repeat: {
    bool next_table = !redo;

    if (redo) {
        ecs_assert(op_ctx->it.cur != NULL, ECS_INTERNAL_ERROR, NULL);
        table = op_ctx->it.cur->table;

        if (op_ctx->remaining <= 0) {
            next_table = true;
        } else if (op->match_flags & EcsTermIdInherited) {
            /* Derived ids are not stored consecutively in the table type */
            int32_t column = flecs_table_offset_search_w_inherited(
                ctx->world, table, op_ctx->column + 1, cr->id, NULL);
            if (column == -1) {
                next_table = true;
            } else {
                op_ctx->column = flecs_ito(int16_t, column);
                op_ctx->remaining --;
            }
        } else {
            op_ctx->column = flecs_query_next_column(
                table, cr->id, op_ctx->column);
            op_ctx->remaining --;
        }
    }

    if (next_table) {
        const ecs_table_cache_elem_t *elem = flecs_table_cache_next(
            &op_ctx->it);
        if (!elem) {
            return false;
        }

        table = elem->table;
        if (flecs_query_must_search_derived(op, cr, table, elem->tr)) {
            op_ctx->column = flecs_query_search_derived(ctx, table, cr->id);
            op_ctx->remaining = flecs_ito(int16_t, table->type.count - 1);
        } else {
            op_ctx->column = elem->index;
            op_ctx->remaining = flecs_ito(int16_t, elem->count - 1);
        }
    }

    flecs_query_var_set_range(op, op->src.var, table, 0, 0, ctx);
}

    if (flecs_query_table_filter(table, op->other, filter_mask)) {
        goto repeat;
    }

    if (!flecs_query_set_match(op, table, op_ctx->column, ctx)) {
        redo = true;
        goto repeat;
    }

    return true;
}

bool flecs_query_select(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_id_t id = 0;
    if (!redo) {
        id = flecs_query_op_get_id(op, ctx);
    }

    return flecs_query_select_w_id(op, redo, ctx, id, 
        (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled));
}

bool flecs_query_with(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);
    ecs_component_record_t *cr = op_ctx->cr;

    ecs_table_t *table = flecs_query_get_table(op, &op->src, EcsQuerySrc, ctx);
    if (!table) {
        return false;
    }

repeat:
    if (!redo) {
        const ecs_table_record_t *tr;
        if (cr && (op_ctx->prev_table == table) && !(op->flags &
            ((EcsQueryIsVar << EcsQueryFirst)|(EcsQueryIsVar << EcsQuerySecond))))
        {
            tr = op_ctx->prev_tr;
        } else {
            ecs_id_t id = flecs_query_op_get_id(op, ctx);
            if (!cr || cr->id != id) {
                int8_t field_index = op->field_index;
                if (field_index != -1) {
                    ecs_component_record_t **cr_cache = ctx->qit->cr_cache;
                    cr = cr_cache[field_index];
                    if (!cr || cr->id != id) {
                        cr = cr_cache[field_index] =
                            flecs_components_get(ctx->world, id);
                    }
                } else {
                    cr = flecs_components_get(ctx->world, id);
                }

                op_ctx->cr = cr;
                if (!cr) {
                    return false;
                }
            }

            if ((id < FLECS_HI_COMPONENT_ID) && 
                !(op->match_flags & EcsTermIdInherited))
            {
                int16_t res = table->component_map[id];
                if (res) {
                    int32_t type_index = res > 0 ?
                        table->column_map[table->type.count + (res - 1)] :
                        (-res - 1);
                    tr = &table->_->records[type_index];
                    ecs_assert(tr->hdr.cr == cr, ECS_INTERNAL_ERROR, NULL);
                } else {
                    tr = NULL;
                }
                op_ctx->it.cur = NULL;
            } else {
                const ecs_table_cache_elem_t *elem = 
                    flecs_table_cache_get_elem(&cr->cache, table);
                tr = elem ? elem->tr : NULL;
                op_ctx->it.cur = elem;
            }

            op_ctx->prev_table = table;
            op_ctx->prev_tr = tr;
        }

        if (!tr) {
            return false;
        }

        if (flecs_query_must_search_derived(op, cr, table, tr)) {
            op_ctx->column = flecs_query_search_derived(ctx, table, cr->id);
            op_ctx->remaining = flecs_ito(int16_t, table->type.count);
        } else {
            op_ctx->column = tr->index;
            op_ctx->remaining = flecs_ito(int16_t, tr->count);
        }
    } else {
        ecs_assert(op_ctx->remaining >= 0, ECS_INTERNAL_ERROR, NULL);
        if (--op_ctx->remaining <= 0) {
            return false;
        }

        if (op->match_flags & EcsTermIdInherited) {
            /* Derived ids are not stored consecutively in the table type */
            int32_t column = flecs_table_offset_search_w_inherited(
                ctx->world, table, op_ctx->column + 1, cr->id, NULL);
            if (column == -1) {
                return false;
            }

            op_ctx->column = flecs_ito(int16_t, column);
        } else {
            ecs_assert((op_ctx->remaining + op_ctx->column) < table->type.count, 
                ECS_INTERNAL_ERROR, NULL);
            op_ctx->column = flecs_query_next_column(
                table, cr->id, op_ctx->column);
            ecs_assert(op_ctx->column != -1, ECS_INTERNAL_ERROR, NULL);
        }
    }

    if (!flecs_query_set_match(op, table, op_ctx->column, ctx)) {
        redo = true;
        goto repeat;
    }

    return true;
}

static bool flecs_query_all(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    int8_t field_index = op->field_index;
    ecs_iter_t *it = ctx->it;

    uint64_t written = ctx->written[ctx->op_index];
    if (written & (1ull << op->src.var)) {
        if (field_index != -1) {
            it->ids[field_index] = EcsWildcard;
        }

        return !redo;
    } else {
        ecs_query_all_ctx_t *op_ctx = flecs_op_ctx(ctx, all);
        ecs_world_t *world = ctx->world;
        ecs_sparse_t *tables = &world->store.tables;
        bool match_empty = ctx->query->pub.flags & EcsQueryMatchEmptyTables;
        ecs_table_t *table;

        if (!redo) {
            op_ctx->cur = 0;
            op_ctx->dummy_tr.column = -1;
            op_ctx->dummy_tr.index = -1;
            op_ctx->dummy_tr.count = 0;
            op_ctx->dummy_tr.hdr.cr = NULL;
            if (field_index != -1) {
                it->ids[field_index] = EcsWildcard;
                flecs_query_it_set_tr(it, field_index, &op_ctx->dummy_tr);
            }

            table = &world->store.root;
        } else if (op_ctx->cur < flecs_sparse_count(tables)) {
            table = flecs_sparse_get_dense_t(
                tables, ecs_table_t, op_ctx->cur);
        } else {
            return false;
        }

repeat:
        op_ctx->cur ++;

        if (match_empty || ecs_table_count(table)) {
            if (!flecs_query_table_filter(table, op->other, 
                (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled)))
            {
                op_ctx->dummy_tr.hdr.table = table;
                flecs_query_var_set_range(op, op->src.var, table, 0, 0, ctx);
                return true;
            }
        }

        if (op_ctx->cur < flecs_sparse_count(tables)) {
            table = flecs_sparse_get_dense_t(
                tables, ecs_table_t, op_ctx->cur);
            goto repeat;
        }

        return false;
    }
}

static bool flecs_query_select_dont_fragment(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);
    ecs_world_t *world = ctx->world;
    ecs_iter_t *it = ctx->it;
    int8_t field_index = op->field_index;

    if (!redo) {
        op_ctx->df_cr = world->cr_non_fragmenting_head;
        op_ctx->row = -1;
    }

    for (; op_ctx->df_cr; op_ctx->df_cr = op_ctx->df_cr->non_fragmenting.next) {
        ecs_component_record_t *cr = op_ctx->df_cr;
        if (ecs_id_is_wildcard(cr->id) || !cr->sparse) {
            continue;
        }

        const uint64_t *entities = flecs_sparse_ids(cr->sparse);
        int32_t count = flecs_sparse_count(cr->sparse);

        while (++ op_ctx->row < count) {
            ecs_record_t *r = flecs_entities_get(world, entities[op_ctx->row]);
            ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_table_t *table = r->table;

            if (flecs_query_table_filter(table, op->other,
                (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled)))
            {
                continue;
            }

            flecs_query_var_set_range(op, op->src.var, table,
                ECS_RECORD_TO_ROW(r->row), 1, ctx);
            if (field_index != -1) {
                it->ids[field_index] = cr->id;
                flecs_query_it_set_tr(it, field_index, NULL);
            }

            flecs_query_set_vars(op, cr->id, ctx);

            return true;
        }

        op_ctx->row = -1;
    }

    return false;
}

bool flecs_query_and(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    uint64_t written = ctx->written[ctx->op_index];
    if (written & (1ull << op->src.var)) {
        return flecs_query_with(op, redo, ctx);
    } else {
        ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);
        if (!redo) {
            op_ctx->non_fragmenting = false;
        }

        if (!op_ctx->non_fragmenting) {
            if (flecs_query_select(op, redo, ctx)) {
                return true;
            }

            ecs_id_t id = flecs_query_op_get_id(op, ctx);
            if (ECS_IS_PAIR(id) || !ecs_id_is_wildcard(id) ||
                !ctx->world->cr_non_fragmenting_head ||
                (ctx->query->pub.flags & EcsQueryTableOnly))
            {
                return false;
            }

            op_ctx->non_fragmenting = true;
            return flecs_query_select_dont_fragment(op, false, ctx);
        }

        return flecs_query_select_dont_fragment(op, true, ctx);
    }
}

bool flecs_query_and_any(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_flags16_t match_flags = op->match_flags;
    if (redo) {
        if (match_flags & EcsTermMatchAnySrc) {
            return false;
        }
    }

    uint64_t written = ctx->written[ctx->op_index];
    int32_t remaining = 1;
    bool result;
    if (flecs_ref_is_written(op, &op->src, EcsQuerySrc, written)) {
        result = flecs_query_with(op, redo, ctx);
    } else {
        result = flecs_query_select(op, redo, ctx);
        remaining = 0;
    }

    ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);

    if (match_flags & EcsTermMatchAny && op_ctx->remaining) {
        op_ctx->remaining = flecs_ito(int16_t, remaining);
    }

    int32_t field = op->field_index;
    if (field != -1) {
        ctx->it->ids[field] = flecs_query_op_get_id(op, ctx);
    }

    flecs_query_it_set_tr(ctx->it, field,
        op_ctx->it.cur ? op_ctx->it.cur->tr : ctx->it->trs[field]);

    return result;
}

static bool flecs_query_and_wctgt(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);
    if (!redo) {
        op_ctx->non_fragmenting = false;
    }
    
    bool sparse_redo = true;

    if (!op_ctx->non_fragmenting) {
        bool result = flecs_query_and(op, redo, ctx);
        if (result) {
            return true;
        }

        ecs_component_record_t *cr = op_ctx->cr;

        if (!cr) {
            return false;
        }

        if (!(cr->flags & (EcsIdMatchDontFragment|EcsIdDontFragment)) &&
             (cr->id != ecs_pair(EcsWildcard, EcsWildcard))) 
        {
            return false;
        }

        op_ctx->non_fragmenting = true;
        sparse_redo = false;
    }

    return flecs_query_sparse(op, sparse_redo, ctx);
}

static bool flecs_query_with_wctgt(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_and_ctx_t *op_ctx = flecs_op_ctx(ctx, and_);
    if (!redo) {
        op_ctx->non_fragmenting = false;
    }
    
    bool sparse_redo = true;

    if (!op_ctx->non_fragmenting) {
        bool result = flecs_query_with(op, redo, ctx);
        if (result) {
            return true;
        }

        if (!op_ctx->cr) {
            return false;
        }

        if (!(op_ctx->cr->flags &
            (EcsIdMatchDontFragment|EcsIdDontFragment)))
        {
            return false;
        }

        op_ctx->non_fragmenting = true;
        sparse_redo = false;
    }

    return flecs_query_sparse_with(op, sparse_redo, ctx, false);
}

static bool flecs_query_triv(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_trivial_ctx_t *op_ctx = flecs_op_ctx(ctx, trivial);
    ecs_flags64_t termset = op->src.entity;
    uint64_t written = ctx->written[ctx->op_index];
    ctx->written[ctx->op_index + 1] |= 1ull;
    if (written & 1ull) {
        flecs_query_set_iter_this(ctx->it, ctx);
        return flecs_query_trivial_test(ctx, redo, termset);
    } else {
        return flecs_query_trivial_search(ctx, op_ctx, redo, termset);
    }
}

#ifdef FLECS_CACHED_QUERIES
static bool flecs_query_cache(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    (void)op;

    uint64_t written = ctx->written[ctx->op_index];
    ctx->written[ctx->op_index + 1] |= 1ull;
    if (written & 1ull) {
        return flecs_query_cache_test(ctx, redo);
    } else {
        return flecs_query_cache_search(ctx, redo);
    }
}

static bool flecs_query_cache_dont_fragment(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_cache_df_ctx_t *op_ctx = flecs_op_ctx(ctx, cache_df);
    if (!redo) {
        op_ctx->dont_fragment = false;
    }

    if (!op_ctx->dont_fragment) {
        if (flecs_query_cache(op, redo, ctx)) {
            return true;
        }

        op_ctx->dont_fragment = true;
        redo = false;
    }

    if (!flecs_query_sparse(op, redo, ctx)) {
        return false;
    }

    ecs_iter_t *it = ctx->it;
    int8_t field_index = op->field_index;
    flecs_query_it_set_tr(it, field_index, NULL);
    ECS_TERMSET_SET(it->set_fields, 1llu << field_index);
    return true;
}

static bool flecs_query_is_cache(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    (void)op;

    uint64_t written = ctx->written[ctx->op_index];
    ctx->written[ctx->op_index + 1] |= 1ull;
    if (written & 1ull) {
        return flecs_query_is_cache_test(ctx, redo);
    } else {
        return flecs_query_is_cache_search(ctx, redo);
    }
}

#endif

static int32_t flecs_query_next_inheritable_id(
    const ecs_table_t *table,
    int32_t index)
{
    const ecs_table_record_t *records = table->_->records;
    int32_t i, count = table->type.count;
    for (i = index; i < count; i ++) {
        if (!(records[i].hdr.cr->flags & EcsIdOnInstantiateDontInherit)) {
            return i;
        }
    }

    return -1;
}

static bool flecs_query_x_from(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx,
    ecs_oper_kind_t oper)
{
    ecs_query_xfrom_ctx_t *op_ctx = flecs_op_ctx(ctx, xfrom);
    ecs_world_t *world = ctx->world;
    ecs_table_t *table;
    ecs_entity_t type_id;
    int32_t i;

    if (!redo) {
        /* Find entity that acts as the template from which we match the ids */
        type_id = flecs_query_op_get_id(op, ctx);
        op_ctx->type_id = type_id;
        ecs_assert(ecs_is_alive(world, type_id), ECS_INTERNAL_ERROR, NULL);
        ecs_record_t *r = flecs_entities_get(world, type_id);
        ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
        table = op_ctx->table = r->table;
        ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

        /* Find first id to test against. Skip ids with DontInherit flag. */
        op_ctx->first_id_index = flecs_query_next_inheritable_id(table, 0);
        op_ctx->cur_id_index = op_ctx->first_id_index;

        if (op_ctx->cur_id_index == -1) {
            return false; /* No ids to filter on */
        }
    } else {
        type_id = op_ctx->type_id;
        table = op_ctx->table;
    }

    ecs_id_t *ids = table->type.array;
    const ecs_table_record_t *records = table->_->records;
    int32_t type_count = table->type.count;

    /* Check if source is variable, and if it's already written */
    bool src_written = true;
    if (op->flags & (EcsQueryIsVar << EcsQuerySrc)) {
        uint64_t written = ctx->written[ctx->op_index];
        src_written = written & (1ull << op->src.var);
    }

    do {
        int32_t id_index = op_ctx->cur_id_index;

        /* If source is not yet written, find tables with first id */
        if (!src_written) {
            ecs_entity_t first_id = ids[id_index];

            if (!flecs_query_select_w_id(op, redo, ctx, 
                first_id, (EcsTableNotQueryable|EcsTableIsPrefab|EcsTableIsDisabled)))
            {
                if (oper == EcsOrFrom) {
                    id_index = flecs_query_next_inheritable_id(
                        table, id_index + 1);
                    if (id_index != -1) {
                        op_ctx->cur_id_index = id_index;
                        redo = false;
                        continue;
                    }
                }

                return false;
            }

            id_index ++; /* First id got matched */
        } else if (redo && src_written) {
            return false;
        }

        ecs_table_t *src_table = flecs_query_get_table(
            op, &op->src, EcsQuerySrc, ctx);
        if (!src_table) {
            continue;
        }

        redo = true;

        if (!src_written && oper == EcsOrFrom) {
            /* Eliminate duplicate matches from tables that have multiple 
             * components from the type list */
            if (op_ctx->cur_id_index != op_ctx->first_id_index) {
                for (i = op_ctx->first_id_index; i < op_ctx->cur_id_index; i ++) {
                    ecs_component_record_t *cr = records[i].hdr.cr;
                    if (cr->flags & EcsIdOnInstantiateDontInherit) {
                        continue;
                    }
                    
                    if (flecs_component_get_table(cr, src_table) != NULL) {
                        /* Already matched */
                        break;
                    }
                }

                if (i != op_ctx->cur_id_index) {
                    continue;
                }
            }

            goto match;
        }

        if (oper == EcsAndFrom || oper == EcsNotFrom || src_written) {
            for (i = id_index; i < type_count; i ++) {
                ecs_component_record_t *cr = records[i].hdr.cr;
                if (cr->flags & EcsIdOnInstantiateDontInherit) {
                    continue;
                }

                if (flecs_component_get_table(cr, src_table) == NULL) {
                    if (oper == EcsAndFrom) {
                        break; /* Must have all ids */
                    }
                } else {
                    if (oper == EcsNotFrom) {
                        break; /* Must have none of the ids */
                    } else if (oper == EcsOrFrom) {
                        goto match; /* Single match is enough */
                    }
                }
            }

            if (i == type_count) {
                if (oper == EcsAndFrom || oper == EcsNotFrom) {
                    break; /* All ids matched */
                }
            }
        }
    } while (true);

match:
    ctx->it->ids[op->field_index] = type_id;
    return true;
}

static bool flecs_query_and_from(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    return flecs_query_x_from(op, redo, ctx, EcsAndFrom);
}

static bool flecs_query_not_from(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    return flecs_query_x_from(op, redo, ctx, EcsNotFrom);
}

static bool flecs_query_or_from(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    return flecs_query_x_from(op, redo, ctx, EcsOrFrom);
}

static bool flecs_query_ids_in_use(
    ecs_component_record_t *cur)
{
    ecs_table_cache_iter_t it;
    flecs_table_cache_iter(&cur->cache, &it, EcsTableNotEmpty);
    if (flecs_table_cache_next(&it)) {
        return true;
    }

    if (cur->sparse && flecs_sparse_count(cur->sparse)) {
        return true;
    }

    if (cur->flags & EcsIdOrderedChildren) {
        ecs_assert(cur->pair != NULL, ECS_INTERNAL_ERROR, NULL);
        if (ecs_vec_count(&cur->pair->ordered_children)) {
            return true;
        }
    }

    return false;
}

static bool flecs_query_ids(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    ecs_component_record_t *cur;
    ecs_id_t id = flecs_query_op_get_id(op, ctx);

    {
        cur = flecs_components_get(ctx->world, id);
        if (!cur) {
            return false;
        }

        if (!flecs_query_ids_in_use(cur)) {
            return false;
        }
    }

    flecs_query_set_vars(op, cur->id, ctx);

    if (op->field_index != -1) {
        ecs_iter_t *it = ctx->it;
        it->ids[op->field_index] = id;
        it->sources[op->field_index] = EcsWildcard;
        flecs_query_it_set_tr(it, op->field_index, NULL); /* Mark field as set */
    }

    return true;
}

static bool flecs_query_idsright(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_ids_ctx_t *op_ctx = flecs_op_ctx(ctx, ids);
    ecs_component_record_t *cur;
    ecs_iter_t *it = ctx->it;

    if (!redo) {
        ecs_id_t id = flecs_query_op_get_id(op, ctx);
        cur = op_ctx->cur = flecs_components_get(ctx->world, id);
        if (!ecs_id_is_wildcard(id)) {
            /* If id is not a wildcard, we can directly return it. This can
             * happen if a variable was constrained by an iterator. */
            op_ctx->cur = NULL;
            if (!cur) {
                return false;
            }

            flecs_query_set_vars(op, id, ctx);
            it->ids[op->field_index] = id;
            it->sources[op->field_index] = EcsWildcard;
            ECS_CONST_CAST(int16_t*, it->columns)[op->field_index] = -1;
            ECS_TERMSET_SET(it->set_fields, 1llu << op->field_index);
            return flecs_query_ids_in_use(cur);
        }

        if (!cur) {
            return false;
        }
    } else {
        if (!op_ctx->cur) {
            return false;
        }
    }

next:
    do {
        cur = op_ctx->cur = flecs_component_first_next(op_ctx->cur);
    } while (cur && !flecs_query_ids_in_use(cur)); /* Skip empty ids */

    if (!cur) {
        return false;
    }

    if (cur->id == ecs_pair(EcsChildOf, 0) ||
        !flecs_query_set_vars(op, cur->id, ctx))
    {
        /* Skip the special (ChildOf, 0) entry for root entities, as 0 is
         * not a valid target and could be matched by (ChildOf, *) */
        goto next;
    }

    if (op->field_index != -1) {
        ecs_id_t id = flecs_query_op_get_id_w_written(op, op->written, ctx);
        it->ids[op->field_index] = id;
        it->sources[op->field_index] = EcsWildcard;
        ECS_CONST_CAST(int16_t*, it->columns)[op->field_index] = -1;
        ECS_TERMSET_SET(it->set_fields, 1llu << op->field_index);
    }

    return true;
}

static bool flecs_query_idsleft(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_ids_ctx_t *op_ctx = flecs_op_ctx(ctx, ids);
    ecs_component_record_t *cur;

    if (!redo) {
        ecs_id_t id = flecs_query_op_get_id(op, ctx);
        if (!ecs_id_is_wildcard(id)) {
            /* If id is not a wildcard, we can directly return it. This can 
             * happen if a variable was constrained by an iterator. */
            op_ctx->cur = NULL;
            flecs_query_set_vars(op, id, ctx);
            return true;
        }

        cur = op_ctx->cur = flecs_components_get(ctx->world, id);
        if (!cur) {
            return false;
        }
    } else {
        if (!op_ctx->cur) {
            return false;
        }
    }

    do {
        cur = op_ctx->cur = flecs_component_second_next(op_ctx->cur);
    } while (cur && !flecs_query_ids_in_use(cur)); /* Skip empty ids */

    if (!cur) {
        return false;
    }

    flecs_query_set_vars(op, cur->id, ctx);

    if (op->field_index != -1) {
        ecs_iter_t *it = ctx->it;
        ecs_id_t id = flecs_query_op_get_id_w_written(op, op->written, ctx);
        it->ids[op->field_index] = id;
        it->sources[op->field_index] = EcsWildcard;
        ECS_CONST_CAST(int16_t*, it->columns)[op->field_index] = -1;
        ECS_TERMSET_SET(it->set_fields, 1llu << op->field_index);
    }

    return true;
}

static bool flecs_query_idsall_match(
    ecs_component_record_t *cur,
    bool want_pair,
    bool collapse_first,
    bool collapse_second)
{
    ecs_id_t id = cur->id;

    if (!flecs_query_ids_in_use(cur)) {
        return false;
    }

    if (ECS_IS_PAIR(id) != want_pair) {
        return false;
    }

    if (!want_pair) {
        return !(id & ECS_ID_FLAGS_MASK) && !ecs_id_is_wildcard(id);
    }

    if (id == ecs_pair(EcsChildOf, 0)) {
        return false;
    }

    /* An Any element (_) is collapsed to the (R, *) or (*, T) wildcard record,
     * a variable or wildcard element is enumerated as a concrete id. */
    bool first_wildcard = ECS_PAIR_FIRST(id) == EcsWildcard;
    bool second_wildcard = ECS_PAIR_SECOND(id) == EcsWildcard;

    if (collapse_first != first_wildcard) {
        return false;
    }

    if (collapse_second != second_wildcard) {
        return false;
    }

    return true;
}

static bool flecs_query_idsall(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_ids_ctx_t *op_ctx = flecs_op_ctx(ctx, ids);
    ecs_iter_t *it = ctx->it;
    ecs_component_record_t *cur;

    bool want_pair = ECS_IS_PAIR(flecs_query_op_get_id(op, ctx));
    bool collapse_first = false, collapse_second = false;
    if (want_pair) {
        const ecs_term_t *term = &ctx->query->pub.terms[op->term_index];
        collapse_first = ECS_TERM_REF_ID(&term->first) == EcsAny;
        collapse_second = ECS_TERM_REF_ID(&term->second) == EcsAny;
    }

    if (!redo) {
        op_ctx->components_it = (ecs_components_iter_t){0};
    }

    do {
        cur = flecs_components_next(ctx->world, &op_ctx->components_it);
        if (!cur) {
            return false;
        }
    } while (!flecs_query_idsall_match(
        cur, want_pair, collapse_first, collapse_second) ||
        !flecs_query_set_vars(op, cur->id, ctx));

    if (op->field_index != -1) {
        it->ids[op->field_index] = cur->id;
        it->sources[op->field_index] = EcsWildcard;
        ECS_CONST_CAST(int16_t*, it->columns)[op->field_index] = -1;
        ECS_TERMSET_SET(it->set_fields, 1llu << op->field_index);
    }

    return true;
}

static bool flecs_query_each(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    ecs_query_each_ctx_t *op_ctx = flecs_op_ctx(ctx, each);
    int32_t row;

    ecs_table_range_t range = flecs_query_var_get_range(op->first.var, ctx);
    ecs_table_t *table = range.table;
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    if (!redo) {
        if (!ecs_table_count(table)) {
            return false;
        }

        row = op_ctx->row = range.offset;
    } else {
        int32_t end = range.count;
        if (end) {
            end += range.offset;
        } else {
            end = ecs_table_count(table);
        }

        row = ++ op_ctx->row;
        if (op_ctx->row >= end) {
            return false;
        }
    }

    ecs_assert(row < ecs_table_count(table), ECS_INTERNAL_ERROR, NULL);
    const ecs_entity_t *entities = ecs_table_entities(table);
    flecs_query_var_set_entity(op, op->src.var, entities[row], ctx);

    return true;
}

static bool flecs_query_reset(
    const ecs_query_op_t *op,
    bool redo,
    const ecs_query_run_ctx_t *ctx)
{
    if (!redo) {
        return true;
    } else {
        flecs_query_var_reset(op->src.var, ctx);
        return false;
    }
}

static bool flecs_query_lookup(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    const ecs_query_impl_t *query = ctx->query;
    ecs_entity_t first = flecs_query_var_get_entity(op->first.var, ctx);
    ecs_query_var_t *var = &query->vars[op->src.var];

    ecs_entity_t result = ecs_lookup_path_w_sep(ctx->world, first, var->lookup,
        NULL, NULL, false);
    if (!result) {
        flecs_query_var_set_entity(op, op->src.var, EcsWildcard, ctx);
        return false;
    }

    flecs_query_var_set_entity(op, op->src.var, result, ctx);

    return true;
}

static bool flecs_query_setvars(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    (void)op;

    const ecs_query_impl_t *query = ctx->query;
    const ecs_query_t *q = &query->pub;
    ecs_var_id_t *src_vars = query->src_vars;
    ecs_iter_t *it = ctx->it;

    if (redo) {
        return false;
    }

    int32_t i;
    ecs_termset_t up_fields = it->up_fields;
    for (i = 0; i < q->field_count; i ++) {
        ecs_var_id_t var_id = src_vars[i];
        if (!var_id) {
            continue;
        }

        if (up_fields & (1llu << i)) {
            continue;
        }

        it->sources[i] = flecs_query_var_get_entity(var_id, ctx);
        ECS_CONST_CAST(int16_t*, it->columns)[i] = -1;
    }

    return true;
}

static bool flecs_query_setthis(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    ecs_query_setthis_ctx_t *op_ctx = flecs_op_ctx(ctx, setthis);
    ecs_var_t *vars = ctx->vars;
    ecs_var_t *this_var = &vars[op->first.var];

    if (!redo) {
        /* Save values so we can restore them later */
        op_ctx->range = vars[0].range;

        /* Constrain This table variable to a single entity from the table */
        vars[0].range = flecs_range_from_entity(ctx->world, this_var->entity);
        vars[0].entity = this_var->entity;
        return true;
    } else {
        /* Restore previous values, so that instructions that are operating on
         * the table variable use all the entities in the table. */
        vars[0].range = op_ctx->range;
        vars[0].entity = 0;
        return false;
    }
}

static bool flecs_query_setfixed(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    (void)op;
    const ecs_query_impl_t *query = ctx->query;
    const ecs_query_t *q = &query->pub;
    ecs_iter_t *it = ctx->it;

    if (redo) {
        return false;
    }

    int32_t i;
    for (i = 0; i < q->term_count; i ++) {
        const ecs_term_t *term = &q->terms[i];
        const ecs_term_ref_t *src = &term->src;
        if ((src->id & EcsIsEntity) || (ECS_TERM_REF_ID(src) == EcsWildcard)) {
            it->sources[term->field_index] = ECS_TERM_REF_ID(src);
            ECS_CONST_CAST(int16_t*, it->columns)[term->field_index] = -1;
        }
    }

    return true;
}

bool flecs_query_setids(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    (void)op;

    if (redo) {
        return false;
    }

    flecs_query_trivial_set_ids(ctx);
    return true;
}

static bool flecs_query_setid(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    ecs_assert(op->field_index != -1, ECS_INTERNAL_ERROR, NULL);
    ctx->it->ids[op->field_index] = op->first.entity;
    return true;
}

/* Check if entity is stored in table */
static bool flecs_query_contain(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    ecs_var_id_t src_id = op->src.var;
    ecs_var_id_t first_id = op->first.var;

    ecs_table_t *table = flecs_query_var_get_table(src_id, ctx);

    ecs_entity_t e = flecs_query_var_get_entity(first_id, ctx);
    return table == ecs_get_table(ctx->world, e);
}

/* Check if first and second id of pair from last operation are the same */
static bool flecs_query_pair_eq(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    ecs_iter_t *it = ctx->it;
    ecs_id_t id = it->ids[op->field_index];
    return ECS_PAIR_FIRST(id) == ECS_PAIR_SECOND(id);
}

static void flecs_query_reset_after_block(
    const ecs_query_op_t *start_op,
    ecs_query_run_ctx_t *ctx,
    ecs_query_ctrl_ctx_t *op_ctx,
    bool result)
{
    ecs_query_lbl_t op_index = start_op->next;
    const ecs_query_op_t *op = &ctx->qit->ops[op_index];

    int32_t field = op->field_index;
    if (field == -1) {
        goto done;
    }

    /* Set/unset field */
    ecs_iter_t *it = ctx->it;
    if (result) {
        ECS_TERMSET_SET(it->set_fields, 1llu << field);
        return;
    }

    /* Reset state after a field was not matched */
    ctx->written[op_index] = ctx->written[ctx->op_index];
    ctx->op_index = op_index;
    ECS_TERMSET_CLEAR(it->set_fields, 1llu << field);

    /* Ignore variables written by Not operation */
    uint64_t *written = ctx->written;
    uint64_t written_cur = written[op->prev + 1];
    ecs_flags16_t flags_1st = flecs_query_ref_flags(op->flags, EcsQueryFirst);
    ecs_flags16_t flags_2nd = flecs_query_ref_flags(op->flags, EcsQuerySecond);

    /* Overwrite id with cleared out variables */
    ecs_id_t id = flecs_query_op_get_id(op, ctx);
    if (id) {
        it->ids[field] = id;
    }

    flecs_query_it_set_tr(it, field, NULL);

    /* Reset variables */
    if (flags_1st & EcsQueryIsVar) {
        if (!flecs_ref_is_written(op, &op->first, EcsQueryFirst, written_cur)){
            flecs_query_var_reset(op->first.var, ctx);
        }
    }

    if (flags_2nd & EcsQueryIsVar) {
        if (!flecs_ref_is_written(op, &op->second, EcsQuerySecond, written_cur)){
            flecs_query_var_reset(op->second.var, ctx);
        }
    }

    /* If term has entity src, set it because no other instruction might */
    if (op->flags & (EcsQueryIsEntity << EcsQuerySrc)) {
        it->sources[field] = op->src.entity;
        ECS_CONST_CAST(int16_t*, it->columns)[field] = -1;
    }

done:
    op_ctx->op_index = op_index;
}

static bool flecs_query_run_block(
    bool redo,
    ecs_query_run_ctx_t *ctx,
    ecs_query_ctrl_ctx_t *op_ctx)
{
    ecs_iter_t *it = ctx->it;
    ecs_query_iter_t *qit = &it->priv_.iter.query;

    if (!redo) {
        op_ctx->op_index = flecs_itolbl(ctx->op_index + 1);
    } else if (ctx->qit->ops[op_ctx->op_index].kind == EcsQueryEnd) {
        return false;
    }

    ctx->written[ctx->op_index + 1] = ctx->written[ctx->op_index];

    const ecs_query_op_t *op = &ctx->qit->ops[ctx->op_index];
    bool result = flecs_query_run_until(
        redo, ctx, qit->ops, ctx->op_index, op_ctx->op_index, op->next);

    op_ctx->op_index = flecs_itolbl(ctx->op_index - 1);
    return result;
}

static ecs_query_lbl_t flecs_query_last_op_for_or_cond(
    const ecs_query_op_t *ops,
    ecs_query_lbl_t cur,
    ecs_query_lbl_t last)
{
    const ecs_query_op_t *cur_op, *last_op = &ops[last];

    do {
        cur_op = &ops[cur];
        cur ++;
    } while (cur_op->next != last && cur_op != last_op);

    return cur;
}

static bool flecs_query_run_until_for_select_or(
    bool redo,
    ecs_query_run_ctx_t *ctx,
    const ecs_query_op_t *ops,
    ecs_query_lbl_t first,
    ecs_query_lbl_t cur,
    int32_t last)
{
    ecs_query_lbl_t last_for_cur = flecs_query_last_op_for_or_cond(
        ops, cur, flecs_itolbl(last));
    if (redo) {
        /* If redoing, start from the last instruction of the last executed 
         * sequence */
        cur = flecs_itolbl(last_for_cur - 1);
    }

    flecs_query_run_until(redo, ctx, ops, first, cur, last_for_cur);
#ifdef FLECS_QUERY_TRACE
    printf("%*s%s (or)\n", (flecs_query_trace_indent + 1)*2, "",
        ctx->op_index == last ? "true" : "false");
#endif
    return ctx->op_index == last;
}

static bool flecs_query_select_or(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    ecs_iter_t *it = ctx->it;
    ecs_query_iter_t *qit = &it->priv_.iter.query;
    ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);

    ecs_query_lbl_t first = flecs_itolbl(ctx->op_index + 1);
    if (!redo) {
        op_ctx->op_index = first;
    }

    const ecs_query_op_t *ops = qit->ops;
    const ecs_query_op_t *first_op = &ops[first - 1];
    ecs_query_lbl_t last = first_op->next;
    const ecs_query_op_t *last_op = &ops[last];
    const ecs_query_op_t *cur_op = &ops[op_ctx->op_index];
    bool result = false;

    do {
        ecs_query_lbl_t cur = op_ctx->op_index;
        ctx->op_index = cur;
        ctx->written[cur] = ctx->written[last] =
            ctx->written[first - 1] | op->written;
        if (!redo) {
            flecs_reset_source_set_flag(it, op->field_index);
            flecs_query_it_set_tr(it, op->field_index, NULL);
        }

        result = flecs_query_run_until_for_select_or(
            redo, ctx, ops, flecs_itolbl(first - 1), cur, last);

        if (result) {
            if (first == cur) {
                break;
            }

            /* If a previous operation in the OR chain returned a result for the
             * same matched source, skip it so we don't yield for each matching
             * element in the chain. */

            /* Copy written status so that the variables we just wrote will show
             * up as written for the test. This ensures that the instructions
             * match against the result we already found, vs. starting a new
             * search (the difference between select & with). */
            ecs_query_lbl_t prev = first;
            bool dup_found = false;

            /* While terms of an OR chain always operate on the same source, it
             * is possible that a table variable is resolved to an entity 
             * variable. When checking for duplicates, copy the entity variable
             * to the table, to ensure we're only testing the found entity. */
            const ecs_query_op_t *prev_op = &ops[cur - 1];
            ecs_var_t old_table_var;
            ecs_os_memset_t(&old_table_var, 0, ecs_var_t);
            bool restore_table_var = false;

            if (prev_op->flags & (EcsQueryIsVar << EcsQuerySrc)) {
                if (first_op->src.var != prev_op->src.var) {
                    restore_table_var = true;
                    old_table_var = ctx->vars[first_op->src.var];
                    ctx->vars[first_op->src.var] = 
                        ctx->vars[prev_op->src.var];
                }
            }

            int16_t field_index = op->field_index;
            ecs_id_t prev_id = it->ids[field_index];
            const ecs_table_record_t *prev_tr = it->trs[field_index];
            int16_t prev_column = it->columns[field_index];
            ecs_termset_t prev_up_fields = it->up_fields;

            ctx->written[prev] = ctx->written[last];

            int32_t i, ctx_count = cur - first;
            ecs_allocator_t *a = flecs_query_get_allocator(it);
            ecs_query_op_ctx_t *op_ctx_ptr = &ctx->op_ctx[first];
            ecs_query_op_ctx_t *tmp_op_ctx = flecs_alloc_n(
                a, ecs_query_op_ctx_t, ctx_count);
            ecs_os_memcpy_n(tmp_op_ctx, op_ctx_ptr, ecs_query_op_ctx_t, ctx_count);
            ecs_os_memset_n(op_ctx_ptr, 0, ecs_query_op_ctx_t, ctx_count);

            flecs_query_run_until(false, ctx, ops, flecs_itolbl(first - 1), 
                prev, cur);

            for (i = 0; i < ctx_count; i ++) {
                flecs_query_op_ctx_fini(it, &ops[first + i], &op_ctx_ptr[i]);
            }

            ecs_os_memcpy_n(op_ctx_ptr, tmp_op_ctx, ecs_query_op_ctx_t, ctx_count);
            flecs_free_n(a, ecs_query_op_ctx_t, ctx_count, tmp_op_ctx);

            if (ctx->op_index == last) {
                /* Duplicate match was found, find next result */
                redo = true;
                dup_found = true;
            }

            /* Restore table variable to full range for next result */
            if (restore_table_var) {
                ctx->vars[first_op->src.var] = old_table_var;
            }

            if (dup_found) {
                continue;
            }

            /* Restore id in case op set it */
            it->ids[field_index] = prev_id;
            it->trs[field_index] = prev_tr;
            ECS_CONST_CAST(int16_t*, it->columns)[field_index] = prev_column;
            it->up_fields = prev_up_fields;
            break;
        }

        /* No result was found, go to next operation in chain */
        op_ctx->op_index = flecs_query_last_op_for_or_cond(
            ops, op_ctx->op_index, last);
        cur_op = &qit->ops[op_ctx->op_index];

        redo = false;
    } while (cur_op != last_op);

    return result;
}

static bool flecs_query_with_or(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);

    bool result = flecs_query_run_block(redo, ctx, op_ctx);
    if (result) {
        /* If a match was found, no need to keep searching for this source */
        op_ctx->op_index = op->next;
    }

    return result;
}

static bool flecs_query_or(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (op->flags & (EcsQueryIsVar << EcsQuerySrc)) {
        uint64_t written = ctx->written[ctx->op_index];
        if (!(written & (1ull << op->src.var))) {
            return flecs_query_select_or(op, redo, ctx);
        }
    }

    return flecs_query_with_or(op, redo, ctx);
}

static bool flecs_query_run_block_w_reset(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);

    bool result = flecs_query_run_block(redo, ctx, op_ctx);
    flecs_query_reset_after_block(op, ctx, op_ctx, result);
    return result;
}

static bool flecs_query_not(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (redo) {
        return false;
    }

    return !flecs_query_run_block_w_reset(op, redo, ctx);
}

static bool flecs_query_optional(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{   
    bool result = flecs_query_run_block_w_reset(op, redo, ctx);

    ecs_query_optional_ctx_t *op_ctx = flecs_op_ctx(ctx, optional);
    
    if (!redo) {
        op_ctx->range = flecs_query_get_range(op, &op->src, EcsQuerySrc, ctx);
        return true; /* Return at least once */
    } else {
        if (!result) {
            ecs_table_range_t range = flecs_query_get_range(
                op, &op->src, EcsQuerySrc, ctx);
            if (range.offset != op_ctx->range.offset) {
                /* Different range is returned, so yield again. */
                result = true;
                op_ctx->range = range;
            }
        }

        return result;
    }
}

static bool flecs_query_eval_if(
    const ecs_query_op_t *op,
    ecs_query_run_ctx_t *ctx,
    const ecs_query_ref_t *ref,
    ecs_flags16_t ref_kind)
{
    bool result = true;
    if (flecs_query_ref_flags(op->flags, ref_kind) == EcsQueryIsVar) {
        result = ctx->vars[ref->var].entity != EcsWildcard;
        ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);
        flecs_query_reset_after_block(op, ctx, op_ctx, result);
        return result;
    }

    return true;
}

static bool flecs_query_if_var(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    if (!redo) {
        if (!flecs_query_eval_if(op, ctx, &op->src, EcsQuerySrc) ||
            !flecs_query_eval_if(op, ctx, &op->first, EcsQueryFirst) ||
            !flecs_query_eval_if(op, ctx, &op->second, EcsQuerySecond))
        {
            return true;
        }
    }

    ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);
    return flecs_query_run_block(redo, ctx, op_ctx);
}

static bool flecs_query_if_set(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    ecs_iter_t *it = ctx->it;
    int8_t field_index = flecs_ito(int8_t, op->other);

    ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);
    if (!redo) {
        op_ctx->is_set = ecs_field_is_set(it, field_index);
    }

    if (!op_ctx->is_set) {
        return !redo;
    }

    return flecs_query_run_block(redo, ctx, op_ctx);
}

static bool flecs_query_if_dont_fragment(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    const ecs_query_cache_df_ctx_t *cache_ctx =
        &ctx->op_ctx[op->other].is.cache_df;
    if (!cache_ctx->dont_fragment) {
        return !redo;
    }

    ecs_query_ctrl_ctx_t *op_ctx = flecs_op_ctx(ctx, ctrl);
    return flecs_query_run_block(redo, ctx, op_ctx);
}

static bool flecs_query_end(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    (void)op; (void)ctx;
    return !redo;
}

static bool flecs_query_dispatch(
    const ecs_query_op_t *op,
    bool redo,
    ecs_query_run_ctx_t *ctx)
{
    switch(op->kind) {
    case EcsQueryAll: return flecs_query_all(op, redo, ctx);
    case EcsQueryAnd: return flecs_query_and(op, redo, ctx);
    case EcsQueryAndAny: return flecs_query_and_any(op, redo, ctx);
    case EcsQueryAndWcTgt: return flecs_query_and_wctgt(op, redo, ctx);
    case EcsQueryTriv: return flecs_query_triv(op, redo, ctx);
#ifdef FLECS_CACHED_QUERIES
    case EcsQueryCache: return flecs_query_cache(op, redo, ctx);
    case EcsQueryIsCache: return flecs_query_is_cache(op, redo, ctx);
    case EcsQueryCacheDontFragment: return flecs_query_cache_dont_fragment(op, redo, ctx);
#endif
    case EcsQueryUp: return flecs_query_up(op, redo, ctx);
    case EcsQuerySelfUp: return flecs_query_self_up(op, redo, ctx);
    case EcsQueryWith: return flecs_query_with(op, redo, ctx);
    case EcsQueryWithWcTgt: return flecs_query_with_wctgt(op, redo, ctx);
    case EcsQueryTrav: return flecs_query_trav(op, redo, ctx);
    case EcsQueryAndFrom: return flecs_query_and_from(op, redo, ctx);
    case EcsQueryNotFrom: return flecs_query_not_from(op, redo, ctx);
    case EcsQueryOrFrom: return flecs_query_or_from(op, redo, ctx);
    case EcsQueryIds: return flecs_query_ids(op, redo, ctx);
    case EcsQueryIdsRight: return flecs_query_idsright(op, redo, ctx);
    case EcsQueryIdsLeft: return flecs_query_idsleft(op, redo, ctx);
    case EcsQueryIdsAll: return flecs_query_idsall(op, redo, ctx);
    case EcsQueryEach: return flecs_query_each(op, redo, ctx);
    case EcsQueryReset: return flecs_query_reset(op, redo, ctx);
    case EcsQueryOr: return flecs_query_or(op, redo, ctx);
    case EcsQueryOptional: return flecs_query_optional(op, redo, ctx);
    case EcsQueryIfVar: return flecs_query_if_var(op, redo, ctx);
    case EcsQueryIfSet: return flecs_query_if_set(op, redo, ctx);
    case EcsQueryIfDontFragment: return flecs_query_if_dont_fragment(op, redo, ctx);
    case EcsQueryEnd: return flecs_query_end(op, redo, ctx);
    case EcsQueryNot: return flecs_query_not(op, redo, ctx);
    case EcsQueryPredEq: return flecs_query_pred_eq(op, redo, ctx);
    case EcsQueryPredNeq: return flecs_query_pred_neq(op, redo, ctx);
    case EcsQueryPredEqName: return flecs_query_pred_eq_name(op, redo, ctx);
    case EcsQueryPredNeqName: return flecs_query_pred_neq_name(op, redo, ctx);
    case EcsQueryPredEqMatch: return flecs_query_pred_eq_match(op, redo, ctx);
    case EcsQueryPredNeqMatch: return flecs_query_pred_neq_match(op, redo, ctx);
    case EcsQueryMemberEq: return flecs_query_member_eq(op, redo, ctx);
    case EcsQueryMemberNeq: return flecs_query_member_neq(op, redo, ctx);
    case EcsQueryToggle: return flecs_query_toggle(op, redo, ctx);
    case EcsQueryToggleOption: return flecs_query_toggle_option(op, redo, ctx);
    case EcsQuerySparse: return flecs_query_sparse(op, redo, ctx);
    case EcsQuerySparseWith: return flecs_query_sparse_with(op, redo, ctx, false);
    case EcsQuerySparseNot: return flecs_query_sparse_with(op, redo, ctx, true);
    case EcsQuerySparseSelfUp: return flecs_query_sparse_self_up(op, redo, ctx);
    case EcsQuerySparseUp: return flecs_query_sparse_up(op, redo, ctx);
    case EcsQueryTree: return flecs_query_tree_and(op, redo, ctx);
    case EcsQueryTreeWildcard: return flecs_query_tree_and_wildcard(op, redo, ctx, false);
    case EcsQueryTreePre: return flecs_query_tree_pre(op, redo, ctx);
    case EcsQueryTreePost: return flecs_query_tree_post(op, redo, ctx);
    case EcsQueryTreeUpPre: return flecs_query_tree_up_pre(op, redo, ctx, false);
    case EcsQueryTreeSelfUpPre: return flecs_query_tree_up_pre(op, redo, ctx, true);
    case EcsQueryTreeUpPost: return flecs_query_tree_up_post(op, redo, ctx, false);
    case EcsQueryTreeSelfUpPost: return flecs_query_tree_up_post(op, redo, ctx, true);
    case EcsQueryTreeUpNot: return flecs_query_tree_up_not(op, redo, ctx, false);
    case EcsQueryTreeSelfUpNot: return flecs_query_tree_up_not(op, redo, ctx, true);
    case EcsQueryChildrenWc: return flecs_query_tree_and_wildcard(op, redo, ctx, true);
    case EcsQueryTreeWith: return flecs_query_tree_with(op, redo, ctx);
    case EcsQueryChildren: return flecs_query_children(op, redo, ctx);
    case EcsQueryLookup: return flecs_query_lookup(op, redo, ctx);
    case EcsQuerySetVars: return flecs_query_setvars(op, redo, ctx);
    case EcsQuerySetThis: return flecs_query_setthis(op, redo, ctx);
    case EcsQuerySetFixed: return flecs_query_setfixed(op, redo, ctx);
    case EcsQuerySetIds: return flecs_query_setids(op, redo, ctx);
    case EcsQuerySetId: return flecs_query_setid(op, redo, ctx);
    case EcsQueryContain: return flecs_query_contain(op, redo, ctx);
    case EcsQueryPairEq: return flecs_query_pair_eq(op, redo, ctx);
    case EcsQueryYield: return false;
    case EcsQueryNothing: return false;
    }
    return false;
}

bool flecs_query_run_until(
    bool redo,
    ecs_query_run_ctx_t *ctx,
    const ecs_query_op_t *ops,
    ecs_query_lbl_t first,
    ecs_query_lbl_t cur,
    int32_t last)
{
    ecs_assert(first >= -1, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cur >= 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cur > first, ECS_INTERNAL_ERROR, NULL);

    ctx->op_index = cur;
    const ecs_query_op_t *op = &ops[ctx->op_index];
    const ecs_query_op_t *last_op = &ops[last];
    ecs_assert(last > first, ECS_INTERNAL_ERROR, NULL);

#ifdef FLECS_QUERY_TRACE
    printf("%*sblock:\n", flecs_query_trace_indent*2, "");
    flecs_query_trace_indent ++;
#endif

    do {
        #ifdef FLECS_DEBUG
        ctx->qit->profile[ctx->op_index].count[redo] ++;
        #endif

#ifdef FLECS_QUERY_TRACE
        printf("%*s%d: %s\n", flecs_query_trace_indent*2, "", 
            ctx->op_index, flecs_query_op_str(op->kind));
#endif

        bool result = flecs_query_dispatch(op, redo, ctx);
        cur = (&op->prev)[result];
        redo = cur < ctx->op_index;

        if (!redo) {
            ctx->written[cur] |= ctx->written[ctx->op_index] | op->written;
        }

        ctx->op_index = cur;
        op = &ops[ctx->op_index];

        if (cur <= first) {
#ifdef FLECS_QUERY_TRACE
            printf("%*sfalse\n", flecs_query_trace_indent*2, "");
            flecs_query_trace_indent --;
#endif
            return false;
        }
    } while (op < last_op);
    
#ifdef FLECS_QUERY_TRACE
        printf("%*strue\n", flecs_query_trace_indent*2, "");
        flecs_query_trace_indent --;
#endif

    return true;
}

#endif // FLECS_QUERY_PLANS
