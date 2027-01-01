/**
 * @file observer.c
 * @brief Observer implementation.
 * 
 * The observer implementation contains functions for creating, deleting and
 * invoking observers. The code is split up into single-term observers and 
 * multi-term observers. Multi-term observers are created from multiple single-
 * term observers.
 */

#include "private_api.h"

#define FLECS_FIXED_OBSERVERS_SCAN_MAX (8)

static bool flecs_observer_term_is_not(
    const ecs_term_t *term)
{
    if (term->id == ecs_pair(EcsChildOf, 0)) {
        return term->oper == EcsAnd || term->oper == EcsOr;
    }

    return term->oper == EcsNot;
}

static ecs_entity_t flecs_get_observer_event(
    const ecs_term_t *term,
    ecs_entity_t event)
{
    /* If operator is Not, reverse the event */
    if (term && flecs_observer_term_is_not(term)) {
        if (event == EcsOnAdd || event == EcsOnSet) {
            event = EcsOnRemove;
        } else if (event == EcsOnRemove) {
            event = EcsOnAdd;
        }
    }

    return event;
}

static ecs_flags32_t flecs_id_flag_for_event(
    ecs_entity_t e)
{
    if (e == EcsOnAdd) {
        return EcsIdHasOnAdd;
    }

    if (e == EcsOnRemove) {
        return EcsIdHasOnRemove;
    }

    if (e == EcsOnSet) {
        return EcsIdHasOnSet;
    }

    if (e == EcsOnTableCreate) {
        return EcsIdHasOnTableCreate;
    }

    if (e == EcsOnTableDelete) {
        return EcsIdHasOnTableDelete;
    }

    if (e == EcsWildcard) {
        return EcsIdHasOnAdd|EcsIdHasOnRemove|EcsIdHasOnSet|
            EcsIdHasOnTableCreate|EcsIdHasOnTableDelete;
    }

    return 0;
}

static void flecs_observer_set_table_flags(
    ecs_table_t *table,
    ecs_id_t id,
    ecs_flags32_t flags)
{
    table->flags |= flags;
    if (id && (flags == EcsTableHasOnAdd || flags == EcsTableHasOnRemove ||
        flags == EcsTableHasUpNotify))
    {
        flecs_table_edges_add_flags(table, id, flags);
    }
}

static void flecs_observer_set_tables_flags(
    ecs_world_t *world,
    ecs_id_t id,
    ecs_flags32_t flags)
{
    if (!flags || (world->flags & EcsWorldFini)) {
        return;
    }

    if (!id || id == EcsAny) {
        ecs_sparse_t *tables = &world->store.tables;
        int32_t count = flecs_sparse_count(tables);
        for (int32_t i = 1; i < count; i ++) {
            flecs_observer_set_table_flags(
                flecs_sparse_get_dense_t(tables, ecs_table_t, i), id, flags);
        }
    } else {
        ecs_component_record_t *cr = flecs_components_get(world, id);
        if (cr) {
            ecs_table_cache_iter_t it;
            flecs_table_cache_iter(&cr->cache, &it, EcsTableEmpty|EcsTableNotEmpty);
            const ecs_table_cache_elem_t *elem;
            while ((elem = flecs_table_cache_next(&it))) {
                flecs_observer_set_table_flags(elem->table, id, flags);
            }
        }
    }
}

static void flecs_inc_observer_count(
    ecs_world_t *world,
    ecs_entity_t event,
    ecs_event_record_t *evt,
    ecs_id_t id,
    int32_t value,
    bool up_notify)
{
    ecs_event_id_record_t *idt = flecs_event_id_record_ensure(world, evt, id);
    ecs_assert(idt != NULL, ECS_INTERNAL_ERROR, NULL);

    int32_t result = idt->observer_count += value;
    idt->up_notify_count += up_notify ? value : 0;
    int32_t category_result = up_notify
        ? idt->up_notify_count : result - idt->up_notify_count;

    ecs_flags32_t flags = up_notify
        ? EcsIdHasUpNotify : flecs_id_flag_for_event(event);
    if (category_result == (value > 0 ? value : 0)) {
        ecs_component_record_t *cr = flecs_components_get(world, id);
        if (value > 0) {
            flecs_observer_set_tables_flags(world, id, flags);
            if (cr) {
                cr->flags |= flags;
            }

            if (!up_notify && (event == EcsOnSet || event == EcsWildcard)) {
                if (id < FLECS_HI_COMPONENT_ID) {
                    world->non_trivial_set[id] = true;
                }

                if (id == EcsWildcard || id == EcsAny) {
                    ecs_os_memset_n(world->non_trivial_set, true, bool,
                        FLECS_HI_COMPONENT_ID);
                }
            }
        } else if (cr) {
            cr->flags &= ~flags;
            cr->flags |= flecs_component_event_flags(world, id);
        }
    }

    if (result == 0) {
        flecs_event_id_record_remove(evt, id);
        ecs_os_free(idt);
    }

    if (id == EcsAny || ECS_PAIR_FIRST(id) == EcsChildOf ||
        ECS_PAIR_FIRST(id) == EcsWildcard)
    {
        ecs_entity_t parent_event = event == EcsOnAdd ? EcsOnSet : event;
        ecs_event_record_t *parent_er = event == EcsOnAdd
            ? flecs_event_record_ensure(&world->observable, EcsOnSet) : evt;
        flecs_inc_observer_count(world, parent_event, parent_er,
            ecs_id(EcsParent), value, up_notify);
    }
}

static ecs_id_t flecs_observer_id(
    ecs_id_t id)
{
    if (id == ecs_pair(EcsChildOf, 0)) {
        return ecs_pair(EcsChildOf, EcsWildcard);
    }

    if (ECS_IS_PAIR(id)) {
        if (ECS_PAIR_FIRST(id) == EcsAny) {
            id = ecs_pair(EcsWildcard, ECS_PAIR_SECOND(id));
        }

        if (ECS_PAIR_SECOND(id) == EcsAny) {
            id = ecs_pair(ECS_PAIR_FIRST(id), EcsWildcard);
        }
    }

    return id;
}

static void flecs_observer_update_id(
    ecs_world_t *world,
    ecs_observer_t *o,
    size_t offset,
    ecs_id_t id,
    int32_t delta)
{
    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    const ecs_term_t *term = impl->term;
    ecs_entity_t trav = term ? term->trav : 0;
    bool up_notify = (impl->flags & EcsObserverIsUpNotify) != 0;
    ecs_entity_t src = impl->source;

    for (int32_t i = 0; i < o->event_count; i ++) {
        ecs_entity_t event = flecs_get_observer_event(term, o->events[i]);
        int32_t j = 0;
        while (event != flecs_get_observer_event(term, o->events[j])) {
            j ++;
        }

        if (i != j) {
            continue;
        }

        ecs_event_record_t *er = flecs_event_record_ensure(o->observable, event);
        ecs_event_id_record_t *idt = flecs_event_id_record_ensure(world, er, id);
        ecs_id_observers_t *id_observers = ECS_OFFSET(idt, offset);
        id_observers->count += delta;
        ecs_map_t *observers = &id_observers->observers;
        ecs_map_t *sources = &id_observers->sources;
        if (src) {
            ecs_map_init_if(sources, &world->allocator);
            observers = ecs_map_ensure_alloc_t(sources, ecs_map_t, src);
        }

        if (delta > 0) {
            ecs_map_init_if(observers, &world->allocator);
            ecs_map_insert_ptr(observers, impl->id, o);
        } else {
            ecs_map_remove(observers, impl->id);
            if (!ecs_map_count(observers)) {
                ecs_map_fini(observers);
                if (src) {
                    ecs_map_remove_free(sources, src);
                    if (!ecs_map_count(sources)) {
                        ecs_map_fini(sources);
                    }
                }
            }
        }

        flecs_inc_observer_count(world, event, er, id, delta, up_notify);
        if (trav && id != ecs_id(EcsParent) &&
            (event != EcsOnSet || (trav != EcsIsA && trav != EcsChildOf)))
        {
            flecs_inc_observer_count(world, event, er,
                ecs_pair(trav, EcsWildcard), delta, up_notify);
        }
    }
}

static void flecs_observer_update_registration(
    ecs_world_t *world,
    ecs_observer_t *o,
    int32_t delta)
{
    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    const ecs_term_t *term = impl->term;
    ecs_flags64_t flags = term ? ECS_TERM_REF_FLAGS(&term->src) : EcsSelf;
    ecs_id_t id = flecs_observer_id(impl->register_id);
    if (flags & (EcsSelf|EcsUp)) {
        size_t offset;
        if (impl->flags & EcsObserverIsUpNotify) {
            offset = offsetof(ecs_event_id_record_t, up_notify);
        } else if (flags & EcsSelf) {
            offset = flags & EcsUp ? offsetof(ecs_event_id_record_t, self_up)
                                   : offsetof(ecs_event_id_record_t, self);
        } else {
            offset = offsetof(ecs_event_id_record_t, up);
        }

        flecs_observer_update_id(world, o, offset, id, delta);
    }

    if (!term || !(impl->flags & EcsObserverTableOnly) ||
        ecs_term_match_0(term))
    {
        return;
    }

    if (term->trav == EcsChildOf || ECS_HAS_RELATION(id, EcsChildOf)) {
        flecs_observer_update_id(world, o, offsetof(ecs_event_id_record_t, self),
            ecs_id(EcsParent), delta);
    }

    if (term->trav) {
        flecs_observer_update_id(world, o, offsetof(ecs_event_id_record_t, self),
            ecs_pair(term->trav, EcsWildcard), delta);
    }
}

static bool flecs_observer_ignore_table(
    ecs_observer_impl_t *impl,
    ecs_table_t *table)
{
    ecs_flags32_t table_flags = table->flags, query_flags = impl->flags;

    return ((table_flags & EcsTableIsPrefab) &&
            !(query_flags & EcsQueryMatchPrefab)) ||
        ((table_flags & EcsTableIsDisabled) &&
            !(query_flags & EcsQueryMatchDisabled));
}

static bool flecs_ignore_observer(
    ecs_observer_t *o,
    ecs_table_t *table)
{
    ecs_assert(o != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    uint64_t filter = impl->bloom_filter;

#ifdef FLECS_SANITIZE
    filter &= EcsObserverIsDisabled|EcsObserverIsParentDisabled;
#endif

    return !flecs_table_bloom_filter_test(table, filter) ||
        flecs_observer_ignore_table(impl, table);
}

static void flecs_default_uni_observer_run_callback(ecs_iter_t *it) {
    ecs_observer_t *o = it->ctx;
    it->ctx = o->ctx;
    it->callback = o->callback;
    o->callback(it);
}

static bool flecs_term_ref_is_named_var(
    const ecs_term_ref_t *ref)
{
    return (ref->id & EcsIsVariable) && ref->name != NULL;
}

static FLECS_NOINLINE bool flecs_observer_query_iter_range(
    const ecs_observer_t *o,
    const ecs_query_t *query,
    ecs_table_range_t range,
    const ecs_iter_t *event_it,
    ecs_iter_t *user_it)
{
    ecs_iter_t tmp, *it = user_it ? user_it : &tmp;
    bool result;
#ifdef FLECS_QUERY_PLANS
    const ecs_term_t *term = &o->query->terms[event_it->term_index];
    bool first_var = flecs_term_ref_is_named_var(&term->first);
    bool second_var = flecs_term_ref_is_named_var(&term->second);
    if (first_var || second_var) {
        ecs_id_t event_id = event_it->event_id;
        bool is_pair = ECS_IS_PAIR(event_id);
        ecs_entity_t first = flecs_entities_get_alive(query->world,
            is_pair ? ECS_PAIR_FIRST(event_id) : event_id);
        ecs_entity_t second = is_pair ? flecs_entities_get_alive(
            query->world, ECS_PAIR_SECOND(event_id)) : 0;
        if ((first_var && !first) || (second_var && !second)) {
            return false;
        }

        *it = ecs_query_iter(query->stage, query);
        ecs_iter_set_var_as_range(it, 0, &range);
        if (first_var) {
            ecs_iter_set_var(
                it, ecs_query_find_var(query, term->first.name), first);
        }

        if (second_var) {
            ecs_iter_set_var(
                it, ecs_query_find_var(query, term->second.name), second);
        }

        result = ecs_query_next(it);
    } else
#else
    (void)o;
    (void)event_it;
#endif
    {
        result = ecs_query_has_range(query, &range, it);
    }

    if (result && !user_it) {
        it->flags |= EcsIterSkip; /* Prevent change detection on fini */
        ecs_iter_fini(it);
    }

    return result;
}

static FLECS_ALWAYS_INLINE bool flecs_observer_query_has_range(
    const ecs_observer_t *o,
    const ecs_query_t *query,
    ecs_table_range_t range,
    const ecs_iter_t *it,
    ecs_iter_t *user_it)
{
    ecs_assert(query != NULL, ECS_INVALID_PARAMETER, NULL);

    int result = -1;
    if (!user_it || (query == o->query &&
        !(flecs_observer_impl(o)->flags & EcsObserverIsMonitor)) ||
        (query->flags & (EcsQueryMatchOnlySelf|
            EcsQueryHasComponentInheritance)) == EcsQueryMatchOnlySelf)
    {
        result = flecs_query_trivial_has_range(query, user_it, it->stage,
            range.table, range.offset, range.count);
    }

    return result < 0 ?
        flecs_observer_query_iter_range(o, query, range, it, user_it) :
        result != 0;
}

static void flecs_observer_invoke(
    ecs_observer_t *o,
    ecs_iter_t *it)
{
    if (o->run) {
        it->next = flecs_default_next_callback;
        it->callback = o->callback;
        it->interrupted_by = 0;
        if (flecs_observer_impl(o)->flags & EcsObserverBypassQuery) {
            it->ctx = o;
        } else {
            it->ctx = o->ctx;
        }

        o->run(it);
        ECS_BIT_SET(it->flags, EcsIterIsValid);
        ECS_BIT_CLEAR(it->flags, EcsIterNoData);
    } else {
        it->callback = o->callback;
        o->callback(it);
    }
}

static void flecs_uni_observer_invoke(
    ecs_world_t *world,
    ecs_observer_t *o,
    ecs_iter_t *it,
    ecs_table_t *table,
    ecs_entity_t trav)
{
    if (flecs_ignore_observer(o, table)) {
        return;
    }

    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    const ecs_term_t *term = impl->term;
    if (term && trav && term->trav != trav) {
        return;
    }

    if ((it->flags & EcsEventLifecycle) && !table->type.count &&
        !(impl->flags & EcsObserverIsMonitor))
    {
        return;
    }

    if (ecs_should_log_3()) {
        char *path = ecs_get_path(world, it->system);
        ecs_dbg_3("observer: invoke %s", path);
        ecs_os_free(path);
    }

    ecs_log_push_3();

    ecs_query_t *query = o->query;
    it->system = o->entity;
    it->ctx = o->ctx;
    it->callback_ctx = o->callback_ctx;
    it->run_ctx = o->run_ctx;
    it->term_index = impl->term_index;

    ecs_entity_t event = it->event;
    int32_t event_cur = it->event_cur;
    ecs_entity_t old_system = flecs_stage_set_system(
        world->stages[0], o->entity);
    ecs_termset_t set_fields_cur = it->set_fields;
    it->set_fields = 1;

    it->query = query;

    if (!term) {
        /* Invoke trivial observer */
        flecs_observer_invoke(o, it);
    } else {
        ecs_assert(trav == 0 || it->sources[0] != 0, ECS_INTERNAL_ERROR, NULL);

        ecs_termset_t row_fields = it->row_fields;
        if (query) {
            bool is_filter = term->inout == EcsInOutNone;
            ECS_BIT_COND(it->flags, EcsIterNoData, is_filter);
            it->ref_fields = query->fixed_fields | query->row_fields;
            it->row_fields = query->row_fields;
        }

        it->event = flecs_get_observer_event(term, event);

        flecs_observer_invoke(o, it);

        it->row_fields = row_fields;

        if (query) {
            ECS_BIT_CLEAR(it->flags, EcsIterNoData);
            ecs_os_inc(&query->eval_count);
        }
    }

    flecs_stage_set_system(world->stages[0], old_system);

    it->event = event;
    it->event_cur = event_cur;
    it->set_fields = set_fields_cur;

    ecs_log_pop_3();

    world->info.observers_ran_total ++;
}

static ecs_table_t* flecs_observer_lock_table(
    const ecs_iter_t *it,
    ecs_table_t *table)
{
    if (it->event == EcsOnAdd || it->event == EcsOnRemove ||
        it->event == EcsOnSet)
    {
        return table;
    }
    return NULL;
}

static void flecs_observers_invoke_map(
    ecs_world_t *world,
    const ecs_map_t *observers,
    ecs_iter_t *it,
    ecs_table_t *table,
    ecs_entity_t trav)
{
    ecs_map_iter_t oit = ecs_map_iter(observers);
    while (ecs_map_next(&oit)) {
        ecs_observer_t *o = ecs_map_ptr(&oit);
        ecs_assert(!it->table || it->table == table, ECS_INTERNAL_ERROR, NULL);
        flecs_uni_observer_invoke(world, o, it, table, trav);

        ecs_assert(ecs_map_iter_valid(&oit), ECS_INVALID_OPERATION,
            "observer list modified while notifying: "
            "cannot create observer from observer");
    }
}

static FLECS_NOINLINE void flecs_fixed_observers_invoke(
    ecs_world_t *world,
    const ecs_map_t *sources,
    ecs_iter_t *it,
    ecs_table_t *table,
    ecs_entity_t trav)
{
    /* Not a $this field, translate the iterator data from a $this field to
     * a field with it->sources set. */
    const ecs_entity_t *entities = it->entities;
    int32_t i, count = it->count;
    ecs_entity_t src = it->sources[0];
    ecs_termset_t ref_fields = it->ref_fields;
    int16_t old_column = it->columns[0];

    it->entities = NULL;
    it->count = 0;
    it->table = NULL;
    it->ref_fields = 1;
    ECS_CONST_CAST(int16_t*, it->columns)[0] = -1;

    /* Only overwrite source if event wasn't forwarded or propagated from
     * another entity. */
    if (count == 1 || ecs_map_count(sources) > FLECS_FIXED_OBSERVERS_SCAN_MAX) {
        for (i = 0; i < count; i ++) {
            it->sources[0] = src ? src : entities[i];
            flecs_observers_invoke_map(world, ecs_map_get_deref(
                sources, ecs_map_t, entities[i]), it, table, trav);
        }
    } else {
        ecs_map_iter_t sit = ecs_map_iter(sources);
        while (ecs_map_next(&sit)) {
            for (i = 0; i < count; i ++) {
                if (entities[i] == ecs_map_key(&sit)) {
                    it->sources[0] = src ? src : entities[i];
                    flecs_observers_invoke_map(
                        world, ecs_map_ptr(&sit), it, table, trav);
                    break;
                }
            }
        }
    }

    /* Restore source */
    it->sources[0] = src;
    it->entities = entities;
    it->count = count;
    it->table = table;
    it->ref_fields = ref_fields;
    ECS_CONST_CAST(int16_t*, it->columns)[0] = old_column;
}

void flecs_observers_invoke_intern(
    ecs_world_t *world,
    const ecs_id_observers_t *observers,
    ecs_iter_t *it,
    ecs_table_t *table,
    ecs_entity_t trav)
{
    ecs_table_t *lock_table = flecs_observer_lock_table(it, table);
    (void)lock_table;
    ECS_TABLE_LOCK(it->world, lock_table);

    const ecs_map_t *sources = &observers->sources;
    if (ecs_map_is_init(sources)) {
        flecs_fixed_observers_invoke(world, sources, it, table, trav);
    }

    if (ecs_map_is_init(&observers->observers)) {
        flecs_observers_invoke_map(
            world, &observers->observers, it, table, trav);
    }

    ECS_TABLE_UNLOCK(it->world, lock_table);
}

static void flecs_multi_observer_invoke_user_it(
    ecs_observer_t *o,
    ecs_iter_t *it,
    ecs_iter_t *user_it,
    ecs_table_t *lock_table)
{
    ecs_world_t *world = it->world;
    int8_t pivot_term = it->term_index;
    int8_t pivot_field = o->query->terms[pivot_term].field_index;
    ecs_termset_t pivot_field_bit = ((ecs_termset_t)1 << pivot_field);
    (void)lock_table;

    /* Patch data from original iterator. If the observer query has
     * wildcards which triggered the original event, the component id that
     * got matched by ecs_query_has_range may not be the same as the one
     * that caused the event. We need to make sure to communicate the
     * component id that actually triggered the observer. */
    ecs_assert(pivot_field >= 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(pivot_field < user_it->field_count, ECS_INTERNAL_ERROR, NULL);
    const ecs_term_t *term = &o->query->terms[pivot_term];
    if (term->oper != EcsOptional || ecs_id_match(it->event_id, term->id)) {
        user_it->ids[pivot_field] = it->event_id;
        user_it->trs[pivot_field] = it->trs[0];
        user_it->sources[pivot_field] = it->sources[0];
        ECS_CONST_CAST(int16_t*, user_it->columns)[pivot_field] =
            (it->sources[0] || !(user_it->set_fields & pivot_field_bit))
                ? -1 : it->columns[0];
    }
    user_it->term_index = pivot_term;

    ecs_world_t *query_stage = user_it->stage;
    user_it->stage = it->stage;
    user_it->ctx = o->ctx;
    user_it->callback_ctx = o->callback_ctx;
    user_it->run_ctx = o->run_ctx;
    user_it->param = it->param;
    user_it->callback = o->callback;
    user_it->system = o->entity;
    user_it->event = it->event;
    user_it->event_id = it->event_id;
    user_it->other_table = it->other_table;

    ecs_entity_t old_system = flecs_stage_set_system(
        world->stages[0], o->entity);
    ECS_TABLE_LOCK(it->world, lock_table);

    if (o->run) {
        ecs_iter_next_action_t next = user_it->next;
        user_it->next = flecs_default_next_callback;
        o->run(user_it);
        user_it->next = next;
        user_it->interrupted_by = 0;
    } else {
        user_it->callback(user_it);
    }

    ECS_TABLE_UNLOCK(it->world, lock_table);
    flecs_stage_set_system(world->stages[0], old_system);

    /* Iterator resources are freed with the allocator of the query stage */
    user_it->stage = query_stage;
}

static void flecs_multi_observer_invoke_fixed_src(
    ecs_observer_t *o,
    ecs_iter_t *it)
{
    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    ecs_termset_t pivot_field_bit = (ecs_termset_t)1 << 
        o->query->terms[it->term_index].field_index;

    bool match = false;
    ecs_iter_t user_it = ecs_query_iter(it->stage, o->query);
    while (ecs_query_next(&user_it)) {
        match = true;
        impl->last_event_id[0] = it->event_cur;
        impl->last_event_field = pivot_field_bit;
        flecs_multi_observer_invoke_user_it(o, it, &user_it,
            flecs_observer_lock_table(it, user_it.table));
        user_it.flags |= EcsIterSkip;
    }

    if (!match) {
        o->query->eval_count --;
    }
}

static void flecs_multi_observer_invoke_intern(
    ecs_iter_t *it,
    bool any) 
{
    ecs_observer_t *o = it->ctx;
    flecs_poly_assert(o, ecs_observer_t);

    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    ecs_world_t *world = it->world;
    
    int8_t pivot_term = it->term_index;
    ecs_term_t *term = &o->query->terms[pivot_term];
    int8_t pivot_field = term->field_index;
    ecs_termset_t pivot_field_bit = ((ecs_termset_t)1 << pivot_field);

    if (impl->last_event_id[0] == it->event_cur &&
        !(impl->last_event_field & pivot_field_bit))
    {
        /* Already handled this event for a different field */
        return;
    }

    bool is_not = !any && flecs_observer_term_is_not(term);
    if (!any && !is_not && !ecs_term_match_this(term) &&
        (o->query->flags & EcsQueryMatchThis))
    {
        flecs_multi_observer_invoke_fixed_src(o, it);
        return;
    }

    ecs_table_t *table = it->table;
    ecs_table_t *prev_table = it->other_table;
    bool is_monitor = (impl->flags & EcsObserverIsMonitor) != 0;
    bool no_other = !it->other_table || (it->flags & EcsEventLifecycle);

    if (is_not) {
        if (is_monitor && no_other) {
            o->query->eval_count --;
            return;
        }

        table = it->other_table;
        prev_table = it->table;
    }

    ecs_table_t *lock_table = flecs_observer_lock_table(it, it->table);
    (void)lock_table;
    table = table ? table : &world->store.root;
    prev_table = prev_table ? prev_table : &world->store.root;

    ecs_iter_t user_it;

    bool match;
    if (is_not) {
        match = flecs_observer_query_has_range(
            o, o->query, (ecs_table_range_t){ .table = table }, it, NULL);
        bool row_match = !match && is_monitor &&
            (table->flags & prev_table->flags & EcsTableHasParent);
        for (int32_t i = 0; row_match && i < o->query->term_count; i ++) {
            ecs_term_t *t = &o->query->terms[i];
            if (t->oper == EcsNot && ecs_search(world, table, t->id, NULL) >= 0) {
                return;
            }
        }

        /* The target table matches but the entity hasn't moved to it yet.
         * Now match the not_query, which will populate the iterator with
         * data from the table the entity is still stored in. This can fail
         * when other ids changed in the same move or a term is matched per
         * entity, in which case the observer isn't invoked for this event. */
        match = (match || row_match) && flecs_observer_query_has_range(
            o, impl->not_query, (ecs_table_range_t){
                prev_table, it->offset, it->count }, it, &user_it);
    } else {
        match = flecs_observer_query_has_range(o, o->query,
            (ecs_table_range_t){ table, it->offset, it->count }, it, &user_it);
    }

    if (match) {
        /* Monitor observers only invoke when the query matches for the first
         * time with an entity */
        if (!is_monitor || no_other || !flecs_observer_query_has_range(
            o, o->query, (ecs_table_range_t){ .table = prev_table }, it, NULL))
        {
            impl->last_event_id[0] = it->event_cur;
            impl->last_event_field = pivot_field_bit;

            int32_t end, last = it->offset + it->count;
            do {
                flecs_multi_observer_invoke_user_it(
                    o, it, &user_it, lock_table);
                user_it.flags |= EcsIterSkip;
                end = user_it.offset + user_it.count;
            } while (user_it.count && end < last &&
                (user_it.flags & EcsIterIsValid) &&
                ecs_query_next(&user_it) && user_it.offset >= end);
        }

        if (user_it.flags & EcsIterIsValid) {
            user_it.flags |= EcsIterSkip; /* Prevent change detection on fini */
            ecs_iter_fini(&user_it);
        }
    } else {
        /* While the observer query was strictly speaking evaluated, it's more
         * useful to measure how often the observer was actually invoked. */
        o->query->eval_count --;
    }
}

static void flecs_multi_observer_invoke(
    ecs_iter_t *it)
{
    flecs_multi_observer_invoke_intern(it, false);
}

static void flecs_multi_observer_invoke_any(
    ecs_iter_t *it)
{
    flecs_multi_observer_invoke_intern(it, true);
}

static void flecs_multi_observer_invoke_no_query(
    ecs_iter_t *it) 
{
    ecs_observer_t *o = it->ctx;
    flecs_poly_assert(o, ecs_observer_t);

    ecs_world_t *world = it->world;
    ecs_entity_t old_system = flecs_stage_set_system(
        world->stages[0], o->entity);
    ecs_table_t *lock_table = flecs_observer_lock_table(it, it->table);
    (void)lock_table;
    ECS_TABLE_LOCK(it->world, lock_table);

    flecs_default_uni_observer_run_callback(it);
    it->ctx = o;

    ECS_TABLE_UNLOCK(it->world, lock_table);
    flecs_stage_set_system(world->stages[0], old_system);
}

/* For convenience, so applications can use a single run callback that uses 
 * ecs_iter_next to iterate results for systems/queries and observers. */
bool flecs_default_next_callback(ecs_iter_t *it) {
    if (it->interrupted_by) {
        return false;
    } else {
        /* Use interrupted_by to signal the next iteration must return false */
        it->interrupted_by = it->system ? it->system : EcsWildcard;
        return true;
    }
}

/* Run action for children of multi observer */
static void flecs_multi_observer_run(
    ecs_iter_t *it,
    ecs_iter_action_t callback)
{
    ecs_observer_t *o = it->ctx;

    if (o->run && (flecs_observer_impl(o)->flags & EcsObserverBypassQuery)) {
        it->next = flecs_default_next_callback;
        it->callback = callback;
        it->interrupted_by = 0;
        it->run_ctx = o->run_ctx;
        o->run(it);
    } else {
        callback(it);
    }
}

static void flecs_multi_observer_builtin_run(ecs_iter_t *it) {
    flecs_multi_observer_run(it, flecs_multi_observer_invoke);
}

static void flecs_multi_observer_any_run(ecs_iter_t *it) {
    flecs_multi_observer_run(it, flecs_multi_observer_invoke_any);
}

static void flecs_observer_yield_existing(
    ecs_world_t *world,
    ecs_observer_t *o,
    bool yield_on_remove)
{
    ecs_run_action_t run = o->run
        ? o->run : flecs_multi_observer_invoke_no_query;
    for (int32_t t = 0; o->query && t < o->query->term_count; t ++) {
        const ecs_term_ref_t *src = &o->query->terms[t].src;
        ecs_entity_t e = ECS_TERM_REF_ID(src);
        if ((src->id & EcsIsEntity) && e && !ecs_is_alive(world, e)) {
            return;
        }
    }

    flecs_commands_begin(world, flecs_stage_from_readonly_world(world));

    /* If yield existing is enabled, invoke for each thing that matches
     * the event, if the event is iterable. */
    int i, count = o->event_count;
    for (i = 0; i < count; i ++) {
        /* We only yield for OnRemove events if the observer is deleted. */
        if ((o->events[i] == EcsOnRemove) != yield_on_remove) {
            continue;
        }

        ecs_iter_t it;
        if (o->query) {
            it = ecs_query_iter(ecs_get_stage(world, 0), o->query);
        } else {
            it = ecs_each_id(ecs_get_stage(world, 0),
                flecs_observer_impl(o)->register_id);
        }

        it.system = o->entity;
        it.ctx = o;
        it.callback = flecs_default_uni_observer_run_callback;
        it.callback_ctx = o->callback_ctx;
        it.run_ctx = o->run_ctx;
        it.event = o->events[i];
        while (o->query ? ecs_query_next(&it) : ecs_each_next(&it)) {
            /* Query-less observers iterate all tables with the id, which
             * includes prefab and disabled tables */
            if (!o->query && flecs_observer_ignore_table(
                flecs_observer_impl(o), it.table))
            {
                continue;
            }

            it.event_id = it.ids[0];
            it.event_cur = (int32_t)++world->event_id;

            ecs_iter_next_action_t next = it.next;
            it.next = flecs_default_next_callback;
            run(&it);
            it.next = next;
            it.interrupted_by = 0;
        }
    }

    flecs_commands_end(world, flecs_stage_from_readonly_world(world));
}

static void flecs_observer_poly_fini(void *ptr) {
    flecs_observer_fini(ptr);
}

static ecs_observer_t* flecs_observer_new(
    ecs_world_t *world,
    ecs_entity_t entity,
    const ecs_observer_desc_t *desc)
{
    ecs_observer_impl_t *impl = flecs_calloc_t(
        &world->allocator, ecs_observer_impl_t);
    ecs_assert(impl != NULL, ECS_INTERNAL_ERROR, NULL);
    impl->id = ++ world->observable.last_observer_id;
    impl->dtor = flecs_observer_poly_fini;
    impl->flags = desc->flags_;
    impl->term_index = desc->term_index_;

    flecs_poly_init(impl, ecs_observer_t);
    ecs_observer_t *o = &impl->pub;
    o->run = desc->run;
    o->callback = desc->callback;
    o->ctx = desc->ctx;
    o->callback_ctx = desc->callback_ctx;
    o->run_ctx = desc->run_ctx;
    o->ctx_free = desc->ctx_free;
    o->callback_ctx_free = desc->callback_ctx_free;
    o->run_ctx_free = desc->run_ctx_free;
    o->observable = flecs_get_observable(world);
    o->world = world;
    o->entity = entity;
    return o;
}

static bool flecs_observer_term_is_trivial(
    const ecs_term_t *term,
    ecs_id_t component_id)
{
    return !flecs_observer_term_is_not(term) &&
        ((term->src.id & EcsTraverseFlags) == EcsSelf) && !term->trav &&
        ECS_PAIR_FIRST(component_id) != EcsChildOf;
}

static void flecs_uni_observer_init(
    ecs_world_t *world,
    ecs_observer_t *o,
    const ecs_term_t *term,
    ecs_id_t component_id)
{
    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    if (!impl->last_event_id) {
        impl->last_event_id = &impl->last_event_id_storage;
    }

    impl->register_id = component_id;
    impl->source = term && !ecs_term_match_this(term)
        ? ECS_TERM_REF_ID(&term->src) : 0;
    if (term && (o->query ||
        !flecs_observer_term_is_trivial(term, component_id)))
    {
        impl->term = term;
    }

    if (!o->query && !(impl->flags & EcsQueryDontKeepAlive)) {
        flecs_component_lock(world, component_id);
    }

    if (ecs_id_is_tag(world, component_id)) {
        /* If id is a tag, downgrade OnSet to OnAdd. */
        int32_t e, count = o->event_count;
        bool has_on_add = false;
        for (e = 0; e < count; e ++) {
            has_on_add |= o->events[e] == EcsOnAdd;
        }

        for (e = 0; e < count; e ++) {
            if (o->events[e] == EcsOnSet) {
                o->events[e] = has_on_add ? 0 : EcsOnAdd;
            }
        }
    }

    flecs_observer_update_registration(world, o, 1);
}

void flecs_observer_add_child(
    ecs_world_t *world,
    ecs_observer_t *o,
    const ecs_observer_desc_t *desc,
    const ecs_term_t *term,
    ecs_id_t component_id)
{
    ecs_observer_t *child = flecs_observer_new(world, o->entity, desc);
    ecs_observer_impl_t *impl = flecs_observer_impl(child);
    impl->last_event_id = desc->last_event_id;
    if (!o->query || (term && ecs_term_match_this(term) &&
        !flecs_observer_term_is_not(term)))
    {
        impl->bloom_filter = flecs_observer_impl(o)->bloom_filter;
    }

    int32_t i;
    for (i = 0; i < FLECS_EVENT_DESC_MAX && desc->events[i]; i ++) {
        child->events[i] = desc->events[i];
        child->event_count ++;
    }

    flecs_uni_observer_init(world, child, term, component_id);

    ecs_vec_t *children = &flecs_observer_impl(o)->children;
    ecs_vec_init_if_t(children, ecs_observer_t*);
    ecs_vec_append_t(&world->allocator, children, ecs_observer_t*)[0] = child;
}

static bool flecs_observer_term_is_optional(
    const ecs_observer_t *o,
    const ecs_term_t *term)
{
    return term->oper == EcsOptional || (!o->query && term->oper == EcsNot);
}

static int flecs_observer_validate_term(
    ecs_world_t *world,
    const ecs_term_t *term,
    ecs_id_t from_id)
{
    ecs_query_desc_t desc = { .terms[0] = *term, .flags = EcsQueryNested };
    if (from_id) {
        desc.terms[0].first.name = NULL;
        desc.terms[0].first.id = from_id;
        desc.terms[0].id = from_id;
    }

    if (from_id || term->oper == EcsOr) {
        desc.terms[0].oper = EcsAnd;
    }

    ecs_query_t *query = ecs_query_init(world, &desc);
    if (!query) {
        return -1;
    }

    ecs_query_fini(query);
    return 0;
}

static int flecs_multi_observer_init(
    ecs_world_t *world,
    ecs_observer_t *o,
    const ecs_query_t *query,
    const ecs_observer_desc_t *desc)
{
    ecs_observer_impl_t *impl = flecs_observer_impl(o);

    /* Create last event id for filtering out the same event that arrives from
     * more than one term */
    impl->last_event_id = ecs_os_calloc_t(int32_t);

    /* Mark observer as multi observer */
    impl->flags |= EcsObserverIsMulti;
    impl->bloom_filter = query->bloom_filter;

    /* Create a child observer for each term in the query */
    ecs_observer_desc_t child_desc = {
        .callback = flecs_multi_observer_builtin_run,
        .ctx = o,
        .last_event_id = impl->last_event_id,
        .flags_ = impl->flags & ~(EcsObserverIsMulti|
            EcsObserverYieldOnCreate|EcsObserverYieldOnDelete)
    };
    ecs_os_memcpy_n(child_desc.events, o->events, ecs_entity_t, o->event_count);

    int i, term_count = query->term_count;
    bool optional_only = query->flags & EcsQueryMatchThis;
    bool not_only = optional_only && desc->events[0] == EcsMonitor;
    bool has_not = false;
    for (i = 0; i < term_count; i ++) {
        if (!flecs_observer_term_is_optional(o, &query->terms[i]) &&
            ecs_term_match_this(&query->terms[i]))
        {
            optional_only = false;
            if (!flecs_observer_term_is_not(&query->terms[i])) {
                not_only = false;
            }
        }

        if (o->query && flecs_observer_term_is_not(&query->terms[i]) &&
            !flecs_term_is_builtin_pred(&query->terms[i]) &&
            (query->terms[i].inout != EcsInOutFilter)) 
        {
            has_not = true;
        }
    }

    /* If an observer is only interested in table events, we only need to
     * observe a single component, as each table event will be emitted for all
     * components of the source table. */
    bool only_table_events = true;
    for (i = 0; i < o->event_count; i ++) {
        ecs_entity_t e = o->events[i];
        if (e != EcsOnTableCreate && e != EcsOnTableDelete) {
            only_table_events = false;
            break;
        }
    }

    bool self_term_handled = false;
    for (i = 0; i < term_count; i ++) {
        if (query->terms[i].inout == EcsInOutFilter && !only_table_events) {
            continue;
        }

        const ecs_term_t *term = &query->terms[i];
        child_desc.term_index_ = flecs_ito(int8_t, i);

        /* Don't create observers for non-$this terms */
        if (!ecs_term_match_this(term) && (optional_only || (term->src.id & EcsIsVariable) ||
            (only_table_events && ecs_term_match_0(term))))
        {
            continue;
        }

        if (flecs_term_is_builtin_pred(term)) {
            continue;
        }

        int16_t oper = term->oper;
        ecs_id_t id = term->id;
        if (!o->query) {
            id &= ~ECS_TOGGLE;
        }

        if (only_table_events) {
            /* For table event observers, only observe a single $this|self 
             * term. Make sure to create observers for non-self terms, as those
             * require event propagation. */
            if (oper == EcsAnd && ecs_term_match_this(term) &&
               (term->src.id & EcsTraverseFlags) == EcsSelf)
            {
                if (self_term_handled) {
                    continue;
                }

                self_term_handled = true;
            }
        }

        /* AndFrom & OrFrom terms insert multiple observers */
        if (oper == EcsAndFrom || oper == EcsOrFrom) {
            const ecs_type_t *type = ecs_get_type(world, id);
            if (!type) {
                continue;
            }

            int32_t ti, ti_count = type->count;
            ecs_id_t *ti_ids = type->array;

            for (ti = 0; ti < ti_count; ti ++) {
                ecs_id_t ti_id = ti_ids[ti];
                ecs_component_record_t *cr = flecs_components_get(world, ti_id);
                if (cr->flags & EcsIdOnInstantiateDontInherit) {
                    continue;
                }

                if (flecs_observer_validate_term(world, term, ti_id)) {
                    return -1;
                }

                flecs_observer_add_child(world, o, &child_desc, term, ti_id);
            }

            continue;
        }

        /* If observer only contains optional terms, match everything */
        if (optional_only) {
            flecs_observer_add_child(world, o, &child_desc, NULL, EcsAny);
            break;
        }

        if (flecs_observer_term_is_optional(o, term)) {
            if (only_table_events || desc->events[0] == EcsMonitor) {
                /* For table events & monitors optional terms aren't necessary */
                continue;
            }
        }

        if (o->query && ((query->flags & EcsQueryHasScopes) ||
            flecs_term_ref_is_named_var(&term->first) ||
            flecs_term_ref_is_named_var(&term->second)) &&
            flecs_observer_validate_term(world, term, 0))
        {
            return -1;
        }

        flecs_observer_add_child(world, o, &child_desc, term, id);
    }

    if (not_only && !optional_only) {
        int32_t pivot = 0;
        for (i = 0; i < term_count; i ++) {
            if (ecs_term_match_this(&query->terms[i])) {
                pivot = i;
                break;
            }
        }

        child_desc.term_index_ = flecs_ito(int8_t, pivot);
        child_desc.callback = flecs_multi_observer_any_run;
        flecs_observer_add_child(world, o, &child_desc, NULL, EcsAny);
    }

    /* If observer has Not terms, we need to create a query that replaces Not
     * with Optional which we can use to populate the observer data for the 
     * table that the entity moved away from (or to, if it's an OnRemove 
     * observer). */
    if (has_not) {
        ecs_query_desc_t not_desc = desc->query;
        not_desc.expr = NULL;
        not_desc.cache_kind = EcsQueryCacheNone;

        ecs_os_memcpy_n(not_desc.terms, o->query->terms, 
            ecs_term_t, term_count); /* cast suppresses warning */
  
        for (i = 0; i < term_count; i ++) {
            ecs_term_t *not_term = &not_desc.terms[i];
            if (flecs_term_is_builtin_pred(not_term) ||
                !flecs_observer_term_is_not(not_term))
            {
                continue;
            }

            if (not_term->id == ecs_pair(EcsChildOf, 0)) {
                not_term->id = ecs_pair(EcsChildOf, EcsWildcard);
                not_term->second.id = EcsWildcard | EcsSelf | EcsIsVariable;
                ECS_BIT_CLEAR16(not_term->flags_, EcsTermMatchAny);
            }

            if (not_term->oper != EcsOr && (!i || not_term[-1].oper != EcsOr)) {
                not_term->oper = EcsOptional;
            }
        }

        flecs_observer_impl(o)->not_query = 
            ecs_query_init(world, &not_desc);
    }

    return 0;
}

static bool flecs_observer_init_trivial(
    ecs_world_t *world,
    const ecs_observer_desc_t *observer_desc,
    ecs_term_t *term,
    ecs_flags32_t *flags)
{
    const ecs_query_desc_t *desc = &observer_desc->query;
    if (observer_desc->events[0] == EcsMonitor ||
        (desc->expr && desc->expr[0]) || desc->order_by_callback ||
        desc->group_by_callback || !ecs_term_is_initialized(term) ||
        ecs_term_is_initialized(&desc->terms[1]))
    {
        return false;
    }

    ecs_query_validator_ctx_t ctx = {
        .world = world, .desc = desc, .term = term
    };
    if (flecs_term_finalize(world, term, &ctx)) {
        return false;
    }

    bool wildcard = ecs_id_is_wildcard(term->id);
    bool disabled = term->id == EcsDisabled;
#ifdef FLECS_PREFAB
    bool prefab = term->id == EcsPrefab;
#else
    bool prefab = false;
#endif
    bool special = wildcard || disabled || prefab;
#ifdef FLECS_SANITIZE
    if (!special) {
        return false;
    }
#endif
    bool fixed = (term->src.id & EcsIsEntity) && !ecs_term_match_0(term) &&
        !flecs_query_is_builtin_pred(ECS_TERM_REF_ID(&term->first)) &&
        !observer_desc->yield_existing && !(observer_desc->flags_ &
            (EcsObserverYieldOnCreate|EcsObserverYieldOnDelete));
    if (term->oper != EcsAnd || (!ecs_term_match_this(term) && !fixed) ||
        ((term->src.id & EcsTraverseFlags) != EcsSelf) || term->trav ||
        ECS_PAIR_FIRST(term->id) == EcsChildOf ||
        (term->flags_ & (EcsTermIsToggle|EcsTermDontFragment|EcsTermIsSparse|
            EcsTermTransitive|EcsTermReflexive|EcsTermIdInherited|EcsTermIsMember)) ||
        (!special && !fixed && !(term->flags_ & EcsTermIsTrivial)) ||
        ((!special || fixed) && term->inout) ||
        (wildcard && term->id != EcsAny && !(term->flags_ & EcsTermIsCacheable)))
    {
        return false;
    }

    ecs_component_record_t *cr = flecs_components_get(world, term->id);
    ecs_flags32_t cr_flags = cr ? cr->flags :
        flecs_component_get_flags(world, term->id);
    if (cr_flags & (EcsIdSparse|EcsIdDontFragment)) {
        return false;
    }
#ifdef FLECS_CONSTRAINT_TRAITS
    if (!desc->terms[0].src.id && !desc->terms[0].src.name &&
        (cr_flags & EcsIdSingleton))
    {
        return false;
    }
#endif
    *flags = desc->flags;
    if (disabled) {
        *flags |= EcsQueryMatchDisabled;
    }

    if (prefab) {
        *flags |= EcsQueryMatchPrefab;
    }

    return true;
}

ecs_observer_t* flecs_observer_init(
    ecs_world_t *world,
    ecs_entity_t entity,
    const ecs_query_t *query,
    const ecs_observer_desc_t *desc)
{
    ecs_assert(flecs_poly_is(world, ecs_world_t),
        ECS_INTERNAL_ERROR, NULL);
    ecs_check(desc->callback != NULL || desc->run != NULL, 
        ECS_INVALID_OPERATION,
            "cannot create observer: must at least specify callback or run");

    ecs_term_t trivial_term = desc->query.terms[0];
    bool match_any = (!desc->query.expr || !desc->query.expr[0]) &&
        !ecs_term_is_initialized(&trivial_term);
    if (match_any) {
        trivial_term.id = EcsAny;
    }

    const ecs_term_t *terms = &trivial_term;
    int32_t term_count = 1;
    ecs_flags32_t query_flags = 0;
    ecs_query_t *own_query = NULL;
    if (!query && !flecs_observer_init_trivial(
        world, desc, &trivial_term, &query_flags))
    {
        /* Make writable copy of query desc so that we can set name. This will
         * make debugging easier, as any error messages related to creating the
         * query will have the name of the observer. */
        ecs_query_desc_t query_desc = desc->query;
        query_desc.entity = 0;
        query_desc.cache_kind = EcsQueryCacheNone;
        if (match_any) {
            query_desc.expr = NULL;
            query_desc.terms[0].id = EcsAny;
        }

        query = own_query = ecs_query_init(world, &query_desc);
        if (!query) {
            return NULL;
        }
    }

    if (query) {
        terms = query->terms;
        term_count = query->term_count;
        query_flags = query->flags;
        if ((query_flags & EcsQueryTrivialCache) && query->bloom_filter) {
            while (!(terms->flags_ & EcsTermIsTrivial)) {
                terms ++;
            }

            term_count = 1;
        }
    }

    ecs_check(term_count > 0, ECS_INVALID_PARAMETER,
        "observer must have at least one term");

    int i;
#ifdef FLECS_QUERY_PLANS
    int var_count = 0;
    for (i = 0; i < term_count; i ++) {
        if (!ecs_term_match_this(&terms[i]) &&
            (terms[i].src.id & EcsIsVariable))
        {
            /* Term has a non-$this variable source */
            var_count ++;
        }
    }

    ecs_check(term_count > var_count, ECS_UNSUPPORTED,
        "observers with only non-$this variable sources are not yet supported");
    (void)var_count;
#endif

    ecs_observer_t *o = flecs_observer_new(world, entity, desc);
    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    o->query = own_query;
    impl->flags |= query_flags & (EcsQueryMatchPrefab|EcsQueryMatchDisabled|
        EcsQueryDontKeepAlive);
    ECS_BIT_COND(impl->flags, EcsObserverTableOnly,
        query_flags & EcsQueryTableOnly);

    ecs_check(!(desc->yield_existing && 
        (desc->flags_ & (EcsObserverYieldOnCreate|EcsObserverYieldOnDelete))), 
        ECS_INVALID_PARAMETER,
         "cannot set yield_existing and YieldOn* flags at the same time");

    /* Check if observer is monitor. Monitors are created as multi observers
     * since they require pre/post checking of the query to test if the
     * entity is entering/leaving the monitor. */
    for (i = 0; i < FLECS_EVENT_DESC_MAX; i ++) {
        ecs_entity_t event = desc->events[i];
        if (!event) {
            break;
        }

        if (event == EcsMonitor) {
            ecs_check(i == 0, ECS_INVALID_PARAMETER,
                "monitor observers can only have a single Monitor event");

            o->events[0] = EcsOnAdd;
            o->events[1] = EcsOnRemove;
            o->event_count ++;
            impl->flags |= EcsObserverIsMonitor;
            if (desc->yield_existing) {
                impl->flags |= EcsObserverYieldOnCreate|EcsObserverYieldOnDelete;
            }
        } else {
            o->events[i] = event;
            if (desc->yield_existing) {
                impl->flags |= event == EcsOnRemove
                    ? EcsObserverYieldOnDelete : EcsObserverYieldOnCreate;
            }
        }

        o->event_count ++;
    }

    /* Observer must have at least one event */
    ecs_check(o->event_count != 0, ECS_INVALID_PARAMETER,
        "observer must have at least one event");

    bool multi = term_count != 1 || (impl->flags & EcsObserverIsMonitor);
    if (!multi) {
        /* If the query has a single term but it is a *From operator, we
         * need to create a multi observer */
        multi |= (terms->oper == EcsAndFrom) || (terms->oper == EcsOrFrom);
        
        /* An observer with only optional terms is a special case that is
         * only handled by multi observers */
        multi |= flecs_observer_term_is_optional(o, terms);

        if (!(query_flags & EcsQueryNested)) {
            multi |= flecs_term_ref_is_named_var(&terms->first) ||
                flecs_term_ref_is_named_var(&terms->second);
        }
    }

    if (multi) {
        if (flecs_multi_observer_init(world, o, query, desc)) {
            flecs_observer_fini(o);
            goto error;
        }
    } else {
        ecs_id_t id = terms->id;
        if (query != own_query) {
            id &= ~ECS_TOGGLE;
            impl->bloom_filter = query->bloom_filter;
        }

        flecs_uni_observer_init(world, o, terms, id);
    }

    if (impl->flags & EcsObserverYieldOnCreate) {
        flecs_observer_yield_existing(world, o, false);
    }

    return o;
error:
    return NULL;
}

ecs_entity_t ecs_observer_init(
    ecs_world_t *world,
    const ecs_observer_desc_t *desc)
{
    ecs_entity_t entity = 0;
    flecs_poly_assert(world, ecs_world_t);
    ecs_check(desc != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(desc->_canary == 0, ECS_INVALID_PARAMETER,
        "ecs_observer_desc_t was not initialized to zero");
    ecs_check(!(world->flags & EcsWorldFini), ECS_INVALID_OPERATION,
        "cannot create observer while world is being deleted");

    bool entity_created = false;
    entity = desc->entity;
    if (!entity && !desc->global_observer) {
        entity = ecs_entity(world, {0});
        entity_created = true;
    }

    if (entity) {
        EcsPoly *poly = flecs_poly_bind(world, entity, ecs_observer_t);
        ecs_check(poly->poly == NULL, ECS_INVALID_OPERATION,
            "entity %s already is an observer, use ecs_observer_update() "
                "to modify",
                    flecs_errstr(ecs_get_path(world, entity)));
        (void)poly;
    }

    ecs_observer_t *o = flecs_observer_init(world, entity, NULL, desc);
    if (!o) {
        goto error;
    }

    if (!entity) {
        ecs_vec_append_t(NULL, &world->observable.global_observers,
            ecs_observer_t*)[0] = o;
    } else {
        ecs_assert(o->entity == entity, ECS_INTERNAL_ERROR, NULL);
        ecs_get_mut_pair(world, entity, EcsPoly, EcsObserver)->poly = o;

        /* EcsObserver is added before the poly object is installed. If the
         * entity was already disabled, initialize the observer flag now. */
        if (ecs_has_id(world, entity, EcsDisabled)) {
            flecs_observer_set_disable_bit(
                world, entity, EcsObserverIsDisabled, true);
        }

        if (ecs_get_name(world, entity)) {
            ecs_trace("#[green]observer#[reset] %s created",
                ecs_get_name(world, entity));
        }

        flecs_poly_modified(world, entity, ecs_observer_t);
    }

    return entity;
error:
    /* Only delete the entity if we created it ourselves; entities provided by
     * the caller must be preserved on failure. */
    if (entity_created) {
        ecs_delete(world, entity);
    }
    return 0;
}

ecs_entity_t ecs_observer_update(
    ecs_world_t *world,
    ecs_entity_t entity,
    const ecs_observer_desc_t *desc)
{
    flecs_poly_assert(world, ecs_world_t);
    ecs_check(desc != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(desc->_canary == 0, ECS_INVALID_PARAMETER,
        "ecs_observer_desc_t was not initialized to zero");
    ecs_check(entity != 0, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!desc->entity || desc->entity == entity, ECS_INVALID_PARAMETER,
        "ecs_observer_desc_t::entity does not match observer entity");
    ecs_check(!(world->flags & EcsWorldFini), ECS_INVALID_OPERATION,
        "cannot update observer while world is being deleted");

    ecs_observer_t *o = flecs_poly_get(world, entity, ecs_observer_t);
    ecs_check(o != NULL, ECS_INVALID_PARAMETER,
        "entity %s is not an observer, use ecs_observer_init() to create it",
            flecs_errstr(ecs_get_path(world, entity)));

    flecs_poly_update_ctx(&o->ctx, &o->ctx_free,
        desc->ctx, desc->ctx_free, true);
    flecs_poly_update_ctx(&o->callback_ctx, &o->callback_ctx_free,
        desc->callback_ctx, desc->callback_ctx_free, false);
    flecs_poly_update_ctx(&o->run_ctx, &o->run_ctx_free,
        desc->run_ctx, desc->run_ctx_free, false);

    if (desc->run || desc->callback) {
        o->run = desc->run;
        o->callback = desc->callback;
    }

    flecs_poly_modified(world, entity, ecs_observer_t);

    return entity;
error:
    return 0;
}

const ecs_observer_t* ecs_observer_get(
    const ecs_world_t *world,
    ecs_entity_t observer)
{
    return flecs_poly_get(world, observer, ecs_observer_t);
}

void flecs_observer_fini(
    ecs_observer_t *o)
{
    ecs_assert(o != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_world_t *world = o->world;

    flecs_poly_assert(world, ecs_world_t);
    ecs_observer_impl_t *impl = flecs_observer_impl(o);

    if (impl->flags & EcsObserverYieldOnDelete) {
        flecs_observer_yield_existing(world, o, true);
    }

    ecs_observer_t **children = ecs_vec_first(&impl->children);
    int32_t i, children_count = ecs_vec_count(&impl->children);
    for (i = 0; i < children_count; i ++) {
        flecs_observer_fini(children[i]);
    }

    if (impl->flags & EcsObserverIsMulti) {
        ecs_os_free(impl->last_event_id);
    } else {
        flecs_observer_update_registration(world, o, -1);
    }

    ecs_vec_fini_t(&world->allocator, &impl->children, ecs_observer_t*);

    /* Cleanup queries */
    if (o->query) {
        ecs_query_fini(o->query);
    } else if (impl->register_id && !(impl->flags & EcsQueryDontKeepAlive)) {
        flecs_component_unlock(world, impl->register_id);
    }

    if (impl->not_query) {
        ecs_query_fini(impl->not_query);
    }

    /* Cleanup context */
    if (o->ctx_free) {
        o->ctx_free(o->ctx);
    }

    if (o->callback_ctx_free) {
        o->callback_ctx_free(o->callback_ctx);
    }

    if (o->run_ctx_free) {
        o->run_ctx_free(o->run_ctx);
    }

    flecs_poly_fini(o, ecs_observer_t);
    flecs_free_t(&world->allocator, ecs_observer_impl_t, o);
}

void flecs_observer_set_disable_bit(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_flags64_t bit,
    bool cond)
{
    const EcsPoly *poly = ecs_get_pair(world, e, EcsPoly, EcsObserver);
    if (!poly || !poly->poly) {
        return;
    }

    ecs_observer_t *o = poly->poly;
    ecs_observer_impl_t *impl = flecs_observer_impl(o);
    if (impl->flags & EcsObserverIsMulti) {
        ecs_observer_t **children = ecs_vec_first(&impl->children);
        int32_t i, children_count = ecs_vec_count(&impl->children);
        for (i = 0; i < children_count; i ++) {
            ECS_BIT_COND(
                flecs_observer_impl(children[i])->bloom_filter, bit, cond);
        }
    } else {
        flecs_poly_assert(o, ecs_observer_t);
        ECS_BIT_COND(impl->bloom_filter, bit, cond);
    }
}

static void flecs_observer_disable_module(
    ecs_world_t *world,
    ecs_entity_t module,
    bool should_disable)
{
    ecs_iter_t child_it = ecs_children(world, module);
    while (ecs_children_next(&child_it)) {
        ecs_table_t *table = child_it.table;
        bool table_disabled = table->flags & EcsTableIsDisabled;
        int32_t i;

        /* Recursively walk modules, don't propagate to disabled modules */
        if (ecs_table_has_id(world, table, EcsModule) && !table_disabled) {
            for (i = 0; i < child_it.count; i ++) {
                flecs_observer_disable_module(
                    world, child_it.entities[i], should_disable);
            }

            continue;
        }

        /* Only disable observers */
        if (!ecs_table_has_id(world, table, EcsObserver)) {
            continue;
        }

        for (i = 0; i < child_it.count; i ++) {
            flecs_observer_set_disable_bit(world, child_it.entities[i],
                EcsObserverIsParentDisabled, should_disable);
        }
    }
}

void flecs_observer_table_disable(
    ecs_world_t *world,
    ecs_table_t *table,
    int32_t row,
    int32_t count,
    bool should_disable)
{
    bool is_module = (table->flags & EcsTableHasModule) &&
        ecs_table_has_id(world, table, EcsModule);
    if (!is_module && !ecs_table_has_id(world, table, EcsObserver)) {
        return;
    }

    const ecs_entity_t *entities = &ecs_table_entities(table)[row];
    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_entity_t e = entities[i];
        flecs_observer_set_disable_bit(
            world, e, EcsObserverIsDisabled, should_disable);

        if (is_module) {
            flecs_observer_disable_module(world, e, should_disable);
        }
    }
}
