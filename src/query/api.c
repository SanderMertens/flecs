/**
 * @file query/api.c
 * @brief User facing API for queries.
 */

#include "../private_api.h"

ecs_mixins_t ecs_query_t_mixins = {
    .type_name = "ecs_query_t",
    .elems = {
        [EcsMixinWorld] = offsetof(ecs_query_impl_t, pub.world),
        [EcsMixinEntity] = offsetof(ecs_query_impl_t, pub.entity),
        [EcsMixinDtor] = offsetof(ecs_query_impl_t, dtor)
    }
};

#ifdef FLECS_QUERY_PLANS

/* Placeholder arrays for queries that only have the $this variable */
ecs_query_var_t flecs_this_array = {
    .kind = EcsVarTable,
    .table_id = EcsVarNone
};
char *flecs_this_name_array = NULL;

int32_t ecs_query_find_var(
    const ecs_query_t *q,
    const char *name)
{
    flecs_poly_assert(q, ecs_query_t);

    ecs_query_impl_t *impl = flecs_query_impl(q);
    ecs_var_id_t var_id = flecs_query_find_var_id(impl, name, EcsVarEntity);
    if (var_id == EcsVarNone) {
        if (q->flags & EcsQueryMatchThis) {
            if (!ecs_os_strcmp(name, EcsThisName)) {
                var_id = 0;
            }
        }

        if (var_id == EcsVarNone) {
            return -1;
        }
    }

    return (int32_t)var_id;
}

const char* ecs_query_var_name(
    const ecs_query_t *q,
    int32_t var_id)
{
    flecs_poly_assert(q, ecs_query_t);

    if (var_id) {
        ecs_assert(var_id < flecs_query_impl(q)->var_count, 
            ECS_INVALID_PARAMETER, NULL);
        return flecs_query_impl(q)->vars[var_id].name;
    } else {
        return EcsThisName;
    }
}

bool ecs_query_var_is_entity(
    const ecs_query_t *q,
    int32_t var_id)
{
    flecs_poly_assert(q, ecs_query_t);

    return flecs_query_impl(q)->vars[var_id].kind == EcsVarEntity;
}

#endif // FLECS_QUERY_PLANS

static int flecs_query_set_caching_policy(
    ecs_query_impl_t *impl,
    const ecs_query_desc_t *desc)
{
    ecs_query_cache_kind_t kind = desc->cache_kind;
#ifndef FLECS_CACHED_QUERIES
    /* Cached query policies are unavailable without the addon. */
    kind = EcsQueryCacheNone;
#endif
    bool require_caching = desc->group_by || desc->group_by_callback || 
            desc->order_by || desc->order_by_callback || 
            (desc->flags & EcsQueryDetectChanges);

    /* If the query has a Cascade term it'll use group_by */
    int32_t i, term_count = impl->pub.term_count;
    const ecs_term_t *terms = impl->pub.terms;
    for (i = 0; i < term_count; i ++) {
        const ecs_term_t *term = &terms[i];
        if (term->src.id & EcsCascade) {
            require_caching = true;
            break;
        }
    }

#ifdef FLECS_DEFAULT_TO_UNCACHED_QUERIES
    if (kind == EcsQueryCacheDefault && !require_caching) {
        kind = EcsQueryCacheNone;
    }
#endif

    /* If caching policy is default, try to pick a policy that does the right
     * thing in most cases. */
    if (kind == EcsQueryCacheDefault) {
        if (desc->entity || require_caching) {
            /* If the query is created with an entity handle (typically 
             * indicating that the query is named or belongs to a system) the
             * chance is very high that the query will be reused, so enable
             * caching. 
             * Additionally, if the query uses features that require a cache
             * such as group_by/order_by, also enable caching. */
            kind = EcsQueryCacheAuto;
        } else {
            /* Be conservative in other scenarios, as caching adds significant
             * overhead to the cost of query creation which doesn't offset the
             * benefit of faster iteration if it's only used once. */
            kind = EcsQueryCacheNone;
        }
    }

    /* Don't cache query, even if it has cacheable terms */
    if (kind == EcsQueryCacheNone) {
        impl->pub.cache_kind = EcsQueryCacheNone;
        if (require_caching && !(impl->pub.flags & EcsQueryNested)) {
            ecs_err("cannot create uncached query with "
                "group_by/order_by/change detection");
            return -1;
        }

        return 0;
    }

#ifdef FLECS_CACHED_QUERIES
    /* Entire query must be cached */
    if (desc->cache_kind == EcsQueryCacheAll) {
        if (impl->pub.flags & EcsQueryIsCacheable) {
            impl->pub.cache_kind = EcsQueryCacheAll;
            return 0;
        } else {
            ecs_err("cannot enforce QueryCacheAll, "
                "query contains uncacheable terms");
            return -1;
        }
    }

    /* Only cache terms that are cacheable */
    if (kind == EcsQueryCacheAuto) {
        if (impl->pub.flags & EcsQueryIsCacheable) {
            /* If all terms of the query are cacheable, just set the policy to 
             * All which simplifies work for the compiler. */
            if (!(impl->pub.flags & EcsQueryCacheWithFilter)) {
                impl->pub.cache_kind = EcsQueryCacheAll;
            } else {
                impl->pub.cache_kind = EcsQueryCacheAuto;
            }
        } else if (!(impl->pub.flags & EcsQueryHasCacheable)) {
            /* Same for when the query has no cacheable terms */
            impl->pub.cache_kind = EcsQueryCacheNone;
        } else {
            /* Part of the query is cacheable. Make sure to only create a cache
             * if the cacheable part of the query contains more than just
             * Not/Optional terms, as this would build a cache that contains
             * all tables. */
            int32_t not_optional_terms = 0, cacheable_terms = 0;
            if (!require_caching) {
                for (i = 0; i < term_count; i ++) {
                    const ecs_term_t *term = &terms[i];
                    if (term->flags_ & EcsTermIsCacheable) {
                        cacheable_terms ++;
                        if (term->oper == EcsNot || term->oper == EcsOptional) {
                            not_optional_terms ++;
                        }
                    }
                }
            }

            if (require_caching || cacheable_terms != not_optional_terms) {
                impl->pub.cache_kind = EcsQueryCacheAuto;
            } else {
                impl->pub.cache_kind = EcsQueryCacheNone;
            }
        }
    }
#endif

    return 0;
}

#ifdef FLECS_CACHED_QUERIES

static int flecs_query_create_cache(
    ecs_query_impl_t *impl,
    ecs_query_desc_t *desc)
{
    ecs_query_t *q = &impl->pub;
    if ((q->cache_kind != EcsQueryCacheNone) && !q->entity) {
        /* Cached queries need an entity handle for observer components */
        q->entity = ecs_new(q->stage);
        desc->entity = q->entity;
    }

    if (q->cache_kind == EcsQueryCacheAll) {
        /* Create query cache for all terms */
        if (!flecs_query_cache_init(impl, desc)) {
            goto error;
        }
    } else if (q->cache_kind == EcsQueryCacheAuto) {
        /* Query is partially cached */
        ecs_query_desc_t cache_desc = *desc;
        ecs_os_memset_n(&cache_desc.terms, 0, ecs_term_t, FLECS_TERM_COUNT_MAX);
        cache_desc.expr = NULL;

        /* Maps field indices from cache to query */
        int8_t field_map[FLECS_TERM_COUNT_MAX];

        int32_t i, count = q->term_count, dst_count = 0, dst_field = 0;
        ecs_term_t *terms = q->terms;
        for (i = 0; i < count; i ++) {
            ecs_term_t *term = &terms[i];
            if (term->flags_ & EcsTermIsCacheable) {
                cache_desc.terms[dst_count] = *term;
                field_map[dst_field] = flecs_ito(int8_t, term->field_index);
                dst_count ++;
                if (i) {
                    dst_field += term->field_index != term[-1].field_index;
                } else {
                    dst_field ++;
                }
            }
        }

        if (dst_count) {
            if (!flecs_query_cache_init(impl, &cache_desc)) {
                goto error;
            }

            impl->cache->field_map = flecs_alloc_n(&impl->stage->allocator,
                int8_t, FLECS_TERM_COUNT_MAX);

            ecs_os_memcpy_n(impl->cache->field_map, field_map, int8_t, dst_count);
        }
    }

    return 0;
error:
    return -1;
}

#endif // FLECS_CACHED_QUERIES

void flecs_query_copy_arrays(
    ecs_query_t *q)
{
    ecs_allocator_t *a = &flecs_query_impl(q)->stage->allocator;
    q->terms = flecs_dup_n(a, ecs_term_t, q->term_count, q->terms);
    q->sizes = flecs_dup_n(a, ecs_size_t, q->term_count, q->sizes);
    q->ids = flecs_dup_n(a, ecs_id_t, q->term_count, q->ids);
}

static void flecs_query_free_arrays(
    ecs_query_t *q)
{
    ecs_allocator_t *a = &flecs_query_impl(q)->stage->allocator;
    flecs_free_n(a, ecs_term_t, q->term_count, q->terms);
    flecs_free_n(a, ecs_size_t, q->term_count, q->sizes);
    flecs_free_n(a, ecs_id_t, q->term_count, q->ids);
}

static void flecs_query_fini(
    ecs_query_impl_t *impl)
{
    ecs_stage_t *stage = impl->stage;
    ecs_assert(stage != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_allocator_t *a = &stage->allocator;

    if (impl->ctx_free) {
        impl->ctx_free(impl->pub.ctx);
    }

    if (impl->binding_ctx_free) {
        impl->binding_ctx_free(impl->pub.binding_ctx);
    }

#ifdef FLECS_QUERY_PLANS
    if (impl->vars != &flecs_this_array) {
        flecs_free(a, (ECS_SIZEOF(ecs_query_var_t) + ECS_SIZEOF(char*)) * 
            impl->var_size, impl->vars);
        flecs_name_index_fini(&impl->tvar_index);
        flecs_name_index_fini(&impl->evar_index);
    }

    flecs_free_n(a, ecs_query_op_t, impl->op_count, impl->ops);
    flecs_free_n(a, ecs_var_id_t, impl->pub.field_count, impl->src_vars);
#endif
    flecs_free_n(a, int32_t, impl->pub.field_count, impl->monitor);

    ecs_query_t *q = &impl->pub;
    if (q->flags & EcsQueryValid) {
        int i, count = q->term_count;
        for (i = 0; i < count; i ++) {
            ecs_term_t *term = &q->terms[i];

            if (!(ecs_world_get_flags(q->stage) & EcsWorldQuit) &&
                !(q->flags & EcsQueryDontKeepAlive))
            {
                if (!ecs_term_match_0(term)) {
                    flecs_component_unlock(q->world, term->id);
                }
            }
        }
    }

    if (impl->tokens) {
        flecs_free(&impl->stage->allocator, impl->tokens_len, impl->tokens);
    }

#ifdef FLECS_CACHED_QUERIES
    if (impl->cache) {
        flecs_free_n(a, int8_t, FLECS_TERM_COUNT_MAX, impl->cache->field_map);
        flecs_query_cache_fini(impl);
    }
#endif

    flecs_query_free_arrays(q);

    flecs_poly_fini(impl, ecs_query_t);
    flecs_bfree(&stage->allocators.query_impl, impl);
}

static void flecs_query_poly_fini(void *ptr) {
    flecs_query_fini(ptr);
}

static void flecs_query_add_self_ref(
    ecs_query_t *q)
{
    if (q->entity) {
        int32_t t, term_count = q->term_count;
        ecs_term_t *terms = q->terms;

        for (t = 0; t < term_count; t ++) {
            ecs_term_t *term = &terms[t];
            if (ECS_TERM_REF_ID(&term->src) == q->entity) {
                ecs_add_id(q->stage, q->entity, term->id);
            }
        }
    }
}

void ecs_query_fini(
    ecs_query_t *q)
{
    flecs_poly_assert(q, ecs_query_t);

    if (q->entity) {
        /* If query is associated with entity, use poly dtor path */
        ecs_delete(q->stage, q->entity);
    } else {
        flecs_query_fini(flecs_query_impl(q));
    }
}

static ecs_query_t* flecs_query_init(
    ecs_world_t *world,
    const ecs_query_desc_t *const_desc)
{
    ecs_world_t *world_arg = world;
    ecs_stage_t *stage = flecs_stage_from_world(&world);

    bool main_scope = false;
    flecs_commands_begin(world, stage);

    ecs_query_impl_t *result = flecs_bcalloc(&stage->allocators.query_impl);
    flecs_poly_init(result, ecs_query_t);

    ecs_query_desc_t desc = *const_desc;
    ecs_entity_t entity = const_desc->entity;

    /* Initialize the query */
    result->pub.entity = entity;
    result->pub.world = world;
    result->pub.stage = world_arg;
    result->stage = stage;

    ecs_assert(flecs_poly_is(result->pub.world, ecs_world_t),
        ECS_INTERNAL_ERROR, NULL);
    ecs_assert(flecs_poly_is(result->stage, ecs_stage_t),
        ECS_INTERNAL_ERROR, NULL);

    /* Validate input, translate input to canonical query representation */
    if (flecs_query_finalize_query(world, &result->pub, &desc)) {
        goto error;
    }

    /* If query terms have the query itself as source, add term ids to it. This
     * makes it easy to attach components to queries, which is one of the ways
     * applications can attach data to systems. */
    flecs_query_add_self_ref(&result->pub);

    /* Initialize static context */
    result->pub.ctx = const_desc->ctx;
    result->pub.binding_ctx = const_desc->binding_ctx;
    result->ctx_free = const_desc->ctx_free;
    result->binding_ctx_free = const_desc->binding_ctx_free;
    result->dtor = flecs_query_poly_fini;

    if (flecs_query_set_caching_policy(result, &desc)) {
        goto error;
    }

    if (result->pub.cache_kind != EcsQueryCacheNone) {
        flecs_check_exclusive_world_access_write(result->pub.world);
        ecs_check(!(world->flags & EcsWorldReadonly),
            ECS_INVALID_WHILE_READONLY,
            "cannot create cached query in readonly mode");
        if (stage != world->stages[0]) {
            flecs_commands_begin(world, world->stages[0]);
            main_scope = true;
        }
    } else {
        flecs_check_exclusive_world_access_read(result->pub.world);
    }

#ifdef FLECS_CACHED_QUERIES
    result->cache = NULL;

    /* Initialize query cache if necessary */
    if (flecs_query_create_cache(result, &desc)) {
        goto error;
    }
#endif

    if (flecs_query_compile(world, stage, result)) {
        goto error;
    }

    /* Entity could've been set during query finalization if query is cached */
    entity = result->pub.entity;
    if (entity) {
        EcsPoly *poly = flecs_poly_bind(world, entity, ecs_query_t);
        poly->poly = result;
        flecs_poly_modified(world, entity, ecs_query_t);
    }

    if (main_scope) {
        flecs_commands_end(world, world->stages[0]);
    }
    flecs_commands_end(world, stage);
    return &result->pub;
error:
    result->pub.entity = 0;
    ecs_query_fini(&result->pub);
    if (main_scope) {
        flecs_commands_end(world, world->stages[0]);
    }
    flecs_commands_end(world, stage);
    return NULL;
}

ecs_query_t* ecs_query_init(
    ecs_world_t *world,
    const ecs_query_desc_t *const_desc)
{
    ecs_os_perf_trace_push("flecs.query_init");

    ecs_query_t *result = NULL;
    ecs_entity_t entity = const_desc->entity;
    if (entity) {
        flecs_check_exclusive_world_access_write(ecs_get_world(world));
        ecs_check(!ecs_has_pair(world, entity, ecs_id(EcsPoly), EcsQuery),
            ECS_INVALID_OPERATION,
            "entity %s already is a query, use ecs_query_update() to modify",
                flecs_errstr(ecs_get_path(world, entity)));
    }

    result = flecs_query_init(world, const_desc);

error:
    ecs_os_perf_trace_pop("flecs.query_init");
    return result;
}

ecs_query_t* ecs_query_update(
    ecs_world_t *world,
    ecs_entity_t entity,
    const ecs_query_desc_t *const_desc)
{
    ecs_os_perf_trace_push("flecs.query_update");

    ecs_query_t *result = NULL;
    ecs_check(entity != 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!const_desc->entity || const_desc->entity == entity,
        ECS_INVALID_PARAMETER,
        "ecs_query_desc_t::entity does not match query entity");

    flecs_check_exclusive_world_access_write(ecs_get_world(world));

    /* Remove the existing query if any. */
    ecs_remove_pair(ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world)),
        entity, ecs_id(EcsPoly), EcsQuery);

    ecs_query_desc_t desc = *const_desc;
    desc.entity = entity;
    result = flecs_query_init(world, &desc);

error:
    ecs_os_perf_trace_pop("flecs.query_update");
    return result;
}

bool ecs_query_has(
    const ecs_query_t *q,
    ecs_entity_t entity,
    ecs_iter_t *it)
{
    flecs_poly_assert(q, ecs_query_t);
    ecs_check(q->flags & EcsQueryMatchThis, ECS_INVALID_PARAMETER, NULL);

    *it = ecs_query_iter(q->stage, q);
    ecs_iter_set_var(it, 0, entity);
    return ecs_query_next(it);
error:
    return false;
}

static bool flecs_query_term_is_self_parent(
    const ecs_term_t *term)
{
    if (term->oper != EcsAnd || !ecs_term_match_this(term)) {
        return false;
    }

    if ((term->src.id & EcsTraverseFlags) != EcsSelf) {
        return false;
    }

    if (term->flags_ & (EcsTermIsScope|EcsTermIsOr)) {
        return false;
    }

    if (!ECS_IS_PAIR(term->id) || ECS_PAIR_FIRST(term->id) != EcsChildOf) {
        return false;
    }

    return ECS_PAIR_SECOND(term->id) != 0 && !ecs_id_is_wildcard(term->id);
}

static bool flecs_query_range_has_parent(
    const ecs_world_t *world,
    const ecs_table_t *table,
    int32_t offset,
    int32_t count,
    ecs_id_t pair)
{
    if (table->flags & EcsTableHasChildOf) {
        return ecs_table_get_type_index(world, table, pair) != -1;
    }

    if (!(table->flags & EcsTableHasParent)) {
        return false;
    }

    if (!count) {
        return true;
    }

    uint32_t parent = (uint32_t)ECS_PAIR_SECOND(pair);
    const EcsParent *parents = ecs_table_get_column(table,
        table->component_map[ecs_id(EcsParent)] - 1, offset);
    int32_t i;
    for (i = 0; i < count; i ++) {
        if ((uint32_t)parents[i].value == parent) {
            return true;
        }
    }

    return false;
}

static bool flecs_query_range_has_self_ids(
    const ecs_query_t *q,
    const ecs_table_t *table,
    int32_t offset,
    int32_t count)
{
    if (!flecs_table_bloom_filter_test(table, q->bloom_filter)) {
        return false;
    }

    const ecs_term_t *terms = q->terms;
    int32_t i, term_count = q->term_count;
    for (i = 0; i < term_count; i ++) {
        const ecs_term_t *term = &terms[i];

        if (!(term->flags_ & EcsTermIsTrivial)) {
            if (flecs_query_term_is_self_parent(term) &&
                !flecs_query_range_has_parent(
                    q->world, table, offset, count, term->id))
            {
                return false;
            }

            continue;
        }

        if ((term->src.id & EcsTraverseFlags) != EcsSelf) {
            continue;
        }

        if (ecs_id_is_wildcard(term->id)) {
            continue;
        }

        if (term->id == ecs_pair(EcsChildOf, 0)) {
            if (table && (table->flags & (EcsTableHasChildOf|EcsTableHasParent))) {
                return false;
            }
            continue;
        }

        if (ecs_table_get_type_index(q->world, table, term->id) == -1) {
            return false;
        }
    }

    return true;
}

bool ecs_query_has_table(
    const ecs_query_t *q,
    ecs_table_t *table,
    ecs_iter_t *it)
{
    flecs_poly_assert(q, ecs_query_t);
    ecs_check(q->flags & EcsQueryMatchThis, ECS_INVALID_PARAMETER, NULL);

    if (!flecs_query_range_has_self_ids(q, table, 0, 0)) {
        /* Safe, only used for statistics */
        ECS_CONST_CAST(ecs_query_t*, q)->eval_count ++;
        return false;
    }

    *it = ecs_query_iter(q->stage, q);
    ecs_table_range_t range = { .table = table };
    ecs_iter_set_var_as_range(it, 0, &range);
    return ecs_query_next(it);
error:
    return false;
}

static bool flecs_query_term_ref_is_var(
    const ecs_term_ref_t *ref)
{
    return (ref->id & EcsIsVariable) &&
        ECS_TERM_REF_ID(ref) != EcsWildcard;
}

int flecs_query_table_match_self(
    const ecs_query_t *q,
    const ecs_table_t *table)
{
    if (!(q->flags & EcsQueryMatchThis) ||
        (q->flags & (EcsQueryHasPred|EcsQueryHasScopes)))
    {
        return -1;
    }

    const ecs_world_t *world = q->world;
    const ecs_term_t *terms = q->terms;
    int32_t i, count = q->term_count;
    for (i = 0; i < count; i ++) {
        const ecs_term_t *term = &terms[i];
        int16_t oper = term->oper;
        if (oper == EcsOptional) {
            continue;
        }

        if (oper != EcsAnd && oper != EcsNot) {
            return -1;
        }

        if (!ecs_term_match_this(term) || term->trav ||
            ((term->src.id & EcsTraverseFlags) != EcsSelf))
        {
            return -1;
        }

        if (term->flags_ & (EcsTermIsScope|EcsTermIsOr|EcsTermIsToggle|
            EcsTermIsSparse|EcsTermDontFragment|EcsTermMatchDontFragment|
            EcsTermTransitive|EcsTermReflexive|EcsTermIdInherited|
            EcsTermIsMember|EcsTermMatchAny|EcsTermMatchAnySrc))
        {
            return -1;
        }

        if (flecs_query_term_ref_is_var(&term->first) ||
            flecs_query_term_ref_is_var(&term->second))
        {
            return -1;
        }

        ecs_id_t id = term->id;
        bool has;
        if (ECS_IS_PAIR(id) && ECS_PAIR_FIRST(id) == EcsChildOf) {
            ecs_entity_t tgt = ECS_PAIR_SECOND(id);
            if (!tgt) {
                return -1;
            }

            if (tgt == EcsWildcard) {
                has = (table->flags &
                    (EcsTableHasChildOf|EcsTableHasParent)) != 0;
            } else if (table->flags & EcsTableHasChildOf) {
                has = ecs_table_get_type_index(world, table, id) != -1;
            } else if (table->flags & EcsTableHasParent) {
                if (oper == EcsNot) {
                    return -1;
                }

                has = true;
            } else {
                has = false;
            }
        } else {
            ecs_component_record_t *cr = flecs_components_get(world, id);
            has = cr && flecs_component_get_table(cr, table) != NULL;
        }

        if (has != (oper == EcsAnd)) {
            return 0;
        }
    }

    return 1;
}

bool ecs_query_has_range(
    const ecs_query_t *q,
    ecs_table_range_t *range,
    ecs_iter_t *it)
{
    flecs_poly_assert(q, ecs_query_t);

    ecs_table_t *table = range->table;

    if (q->flags & EcsQueryMatchThis) {
        if (table) {
            if ((range->offset + range->count) > ecs_table_count(table)) {
                return false;
            }
        }
    }

    if (!flecs_query_range_has_self_ids(
        q, table, range->offset, range->count))
    {
        /* Safe, only used for statistics */
        ECS_CONST_CAST(ecs_query_t*, q)->eval_count ++;
        return false;
    }

    *it = ecs_query_iter(q->stage, q);

    if (q->flags & EcsQueryMatchThis) {
        ecs_iter_set_var_as_range(it, 0, range);
    }

    return ecs_query_next(it);
}

#ifdef FLECS_CACHED_QUERIES
/* Counting a query that is fully served by a trivial cache does not need an
 * iterator: the cache already stores the matched tables, and a trivial cache
 * yields one result per non-empty table. This matters for the stats addon,
 * which counts every system query every collection interval. */
static
bool flecs_query_count_trivial_cache(
    const ecs_query_t *q,
    ecs_query_count_t *out)
{
    ecs_query_impl_t *impl = flecs_query_impl(q);
    ecs_query_cache_t *cache = impl->cache;

    if (!cache || !(q->flags & EcsQueryIsCacheable) ||
        (q->flags & (EcsQueryCacheWithFilter|EcsQueryHasChangeDetection)) ||
        cache->order_by_callback ||
        !(cache->query->flags & EcsQueryTrivialCache))
    {
        return false;
    }

#ifdef FLECS_QUERY_PLANS
    if (impl->ops) {
        return false;
    }
#endif

    bool match_empty = (q->flags & EcsQueryMatchEmptyTables) != 0;
    ecs_query_cache_group_t *group = cache->first_group;

    while (group) {
        ecs_vec_t *tables = &group->tables;
        int32_t i, count = ecs_vec_count(tables);
        ecs_query_triv_cache_match_t *elems = ecs_vec_first_t(
            tables, ecs_query_triv_cache_match_t);

        for (i = 0; i < count; i ++) {
            int32_t entities = ecs_table_count(elems[i].table);
            if (!entities && !match_empty) {
                continue;
            }

            out->results ++;
            out->entities += entities;
        }

        group = group->next;
    }

    return true;
}
#endif

ecs_query_count_t ecs_query_count(
    const ecs_query_t *q)
{
    flecs_poly_assert(q, ecs_query_t);
    ecs_query_count_t result = {0};

#ifdef FLECS_CACHED_QUERIES
    if (!flecs_query_count_trivial_cache(q, &result))
#endif
    {
        ecs_iter_t it = flecs_query_iter(q->stage, q);
        it.flags |= EcsIterNoData;

        while (ecs_query_next(&it)) {
            result.results ++;
            result.entities += it.count;
#ifdef FLECS_CACHED_QUERIES
            ecs_iter_skip(&it);
#endif
        }
    }

    if ((q->flags & EcsQueryMatchOnlySelf) && 
       !(q->flags & EcsQueryMatchWildcards)) 
    {
        result.tables = result.results;
    }
#ifdef FLECS_CACHED_QUERIES
    else if (q->flags & EcsQueryIsCacheable) {
        ecs_query_impl_t *impl = flecs_query_impl(q);
        if (impl->cache) {
            result.tables = ecs_map_count(&impl->cache->tables);
        }
    }
#endif

    return result;
}

bool ecs_query_is_true(
    const ecs_query_t *q)
{
    flecs_poly_assert(q, ecs_query_t);

    ecs_iter_t it = flecs_query_iter(q->stage, q);
    return ecs_iter_is_true(&it);
}

#ifdef FLECS_CACHED_QUERIES

int32_t ecs_query_match_count(
    const ecs_query_t *q)
{
    flecs_poly_assert(q, ecs_query_t);

    ecs_query_impl_t *impl = flecs_query_impl(q);
    if (!impl->cache) {
        return 0;
    } else {
        return impl->cache->match_count;
    }
}

const ecs_query_t* ecs_query_get_cache_query(
    const ecs_query_t *q)
{
    ecs_query_impl_t *impl = flecs_query_impl(q);
    if (!impl->cache) {
        return NULL;
    } else {
        return impl->cache->query;
    }
}

#endif // FLECS_CACHED_QUERIES

const ecs_query_t* ecs_query_get(
    const ecs_world_t *world,
    ecs_entity_t query)
{
    const EcsPoly *poly_comp = ecs_get_pair(world, query, EcsPoly, EcsQuery);
    if (!poly_comp) {
        return NULL;
    } else {
        flecs_poly_assert(poly_comp->poly, ecs_query_t);
        return poly_comp->poly;
    }
}

#ifdef FLECS_CACHED_QUERIES

void ecs_iter_set_group(
    ecs_iter_t *it,
    uint64_t group_id)
{
    ecs_check(it != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(it->next == ecs_query_next, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!(it->flags & EcsIterIsValid), ECS_INVALID_PARAMETER, 
        "cannot set group during iteration");

    ecs_query_iter_t *qit = &it->priv_.iter.query;
    ecs_query_impl_t *q = flecs_query_impl(it->query);
    ecs_check(q != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_poly_assert(q, ecs_query_t);
    ecs_query_cache_t *cache = q->cache;
    ecs_check(cache != NULL, ECS_INVALID_PARAMETER, NULL);

    static ecs_vec_t empty_table = {0};

    ecs_query_cache_group_t *group = flecs_query_cache_get_group(
        cache, group_id);
    if (!group) {
        qit->tables = &empty_table; /* Dummy table to indicate empty result */
        qit->all_tables = &empty_table;
        qit->cur = 0;
        qit->group = NULL;
        qit->iter_single_group = true;
        return;
    }

    qit->tables = &group->tables;
    qit->all_tables = &group->tables;
    qit->cur = 0;
    qit->group = group;
    qit->iter_single_group = true; /* Prevent iterating next group */
    
error:
    return;
}

const ecs_query_group_info_t* ecs_query_get_group_info(
    const ecs_query_t *query,
    uint64_t group_id)
{
    flecs_poly_assert(query, ecs_query_t);
    ecs_query_cache_group_t *node = flecs_query_cache_get_group(
        flecs_query_impl(query)->cache, group_id);
    if (!node) {
        return NULL;
    }
    
    return &node->info;
}

void* ecs_query_get_group_ctx(
    const ecs_query_t *query,
    uint64_t group_id)
{
    flecs_poly_assert(query, ecs_query_t);
    const ecs_query_group_info_t *info = ecs_query_get_group_info(
        query, group_id);
    if (!info) {
        return NULL;
    } else {
        return info->ctx;
    }
}

const ecs_map_t* ecs_query_get_groups(
    const ecs_query_t *query)
{
    flecs_poly_assert(query, ecs_query_t);
    ecs_query_impl_t *q = flecs_query_impl(query);
    ecs_check(q->cache != NULL, ECS_INVALID_PARAMETER, 
        "ecs_query_get_groups is not valid for queries that don't use group_by");

    ecs_query_cache_t *cache = q->cache;
    ecs_check(cache->group_by != 0, ECS_INVALID_PARAMETER,
        "ecs_query_get_groups is not valid for queries that don't use group_by");

    return &cache->groups;
error:
    return NULL;
}

#endif // FLECS_CACHED_QUERIES
