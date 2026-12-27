/**
 * @file storage/sparse_storage.c
 * @brief Sparse component storage.
 */

#include "../private_api.h"

bool flecs_component_sparse_has(
    ecs_component_record_t *cr,
    ecs_entity_t entity)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(entity != 0, ECS_INTERNAL_ERROR, NULL);

    if (cr->sparse) {
        return flecs_sparse_has(cr->sparse, entity);
    }

    if (!(cr->flags & EcsIdMatchDontFragment)) {
        return false;
    }

    bool any_target = ECS_PAIR_SECOND(cr->id) == EcsWildcard;
    ecs_component_record_t *cur = cr;
    while ((cur = any_target ? flecs_component_first_next(cur) :
        flecs_component_second_next(cur)))
    {
        if (cur->sparse && flecs_sparse_has(cur->sparse, entity)) {
            return true;
        }
    }

    return false;
}

void* flecs_component_sparse_get(
    const ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_table_t *table,
    ecs_entity_t entity)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->flags & EcsIdSparse, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(entity != 0, ECS_INTERNAL_ERROR, NULL);

    if (!cr->pair || !ecs_id_is_wildcard(cr->id)) {
        ecs_sparse_t *sparse = cr->sparse;
        return flecs_sparse_get(sparse, sparse->size, entity);
    }

    /* Table should always be provided from context where wildcard is allowed */
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    if (!(cr->flags & EcsIdDontFragment)) {
        const ecs_table_record_t *tr = flecs_component_get_table(cr, table);
        ecs_assert(tr != NULL, ECS_INTERNAL_ERROR, NULL);

        /* Get the non-wildcard record */
        const ecs_table_record_t *ttr = &table->_->records[tr->index];
        cr = ttr->hdr.cr;
    } else {
        /* Find the target entity to replace the wildcard with */
        ecs_type_t tgts = flecs_component_get_targets(cr, entity);
        if (!tgts.count) {
            return NULL;
        }

        ecs_entity_t tgt = tgts.array[0];

        /* Find component record for the non-wildcard component */
        if (ECS_PAIR_FIRST(cr->id) == EcsWildcard) {
            cr = flecs_components_get(world, 
                ecs_pair(tgt, ECS_PAIR_SECOND(cr->id)));
        } else {
            /* Component record for (*, *) doesn't exist. */
            ecs_assert(ECS_PAIR_SECOND(cr->id) == EcsWildcard, 
                ECS_INTERNAL_ERROR, NULL);
            cr = flecs_components_get(world, 
                ecs_pair(ECS_PAIR_FIRST(cr->id), tgt));
        }
    }

    ecs_sparse_t *sparse = cr->sparse;
    return flecs_sparse_get(sparse, sparse->size, entity);
}

static FLECS_ALWAYS_INLINE ecs_entity_t flecs_component_sparse_remove_intern(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_table_t *table,
    int32_t row)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->flags & EcsIdSparse, ECS_INTERNAL_ERROR, NULL);

    ecs_entity_t entity = ecs_table_entities(table)[row];
    const ecs_type_info_t *ti = cr->type_info;

    if (!ti) {
        if (flecs_sparse_remove(cr->sparse, 0, entity)) {
            return entity;
        }

        return 0;
    }

    void *ptr = flecs_sparse_get(cr->sparse, ti->size, entity);
    if (!ptr) {
        return 0;
    }

    ecs_iter_action_t on_remove = ti->hooks.on_remove;
    if (on_remove) {
        flecs_invoke_hook(world, table, NULL, cr, -1, 1, row,
            &entity, cr->id, ti, EcsOnRemove, on_remove, ptr);
    }

    flecs_type_info_dtor(ptr, 1, ti);

    flecs_sparse_remove(cr->sparse, 0, entity);

    return entity;
}

static void flecs_component_sparse_dont_fragment_pair_remove(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_entity_t entity)
{
    ecs_component_record_t *parent = cr->pair->parent;
    ecs_assert(parent != NULL, ECS_INTERNAL_ERROR, NULL);
    if (!parent->sparse) {
        /* It's not the relationship that's non-fragmenting, but the target */
        return;
    }

    if (!(cr->flags & EcsIdExclusive)) {
        ecs_vec_t *tgts = flecs_sparse_get_t(parent->sparse, ecs_vec_t, entity);
        if (!tgts) {
            return;
        }

        ecs_entity_t *array = ecs_vec_first(tgts);
        uint32_t tgt = (uint32_t)ECS_PAIR_SECOND(cr->id);
        int32_t count = ecs_vec_count(tgts);
        int32_t i = flecs_type_lower_bound(array, count, tgt);
        while (i < count && (uint32_t)array[i] != tgt) {
            i ++;
        }

        ecs_vec_remove_ordered_t(tgts, ecs_entity_t, i);
        if (count != 1) {
            return;
        }

        ecs_vec_fini_t(&world->allocator, tgts, ecs_entity_t);
    }

    flecs_sparse_remove(parent->sparse, 0, entity);
}

void flecs_component_sparse_remove(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_table_t *table,
    ecs_table_t *other_table,
    int32_t row,
    int32_t count)
{
    ecs_id_t id = cr->id;
    bool dont_fragment = cr->flags & EcsIdDontFragment;

    /* If id is a wildcard, remove entity from all matching ids. */
    if (dont_fragment && ecs_id_is_wildcard(cr->id)) {
        /* A wildcard by itself can't be marked sparse, so it must be a pair. */
        ecs_assert(ECS_IS_PAIR(id), ECS_INTERNAL_ERROR, NULL);
        ecs_assert(ECS_PAIR_SECOND(id) == EcsWildcard, 
            ECS_UNSUPPORTED,
            "remove(*, T) not supported for DontFragment targets");
        ecs_assert(count == 1, ECS_INTERNAL_ERROR, NULL);
        ecs_entity_t entity = ecs_table_entities(table)[row];
        ecs_type_t tgts = flecs_component_get_targets(cr, entity);
        tgts = flecs_type_copy(world, &tgts);

        int32_t i;
        for (i = 0; i < tgts.count; i ++) {
            ecs_component_record_t *cur = flecs_components_get(world,
                ecs_pair(ECS_PAIR_FIRST(id), tgts.array[i]));
            ecs_assert(cur != NULL, ECS_INTERNAL_ERROR, NULL);

            flecs_component_sparse_remove(world, cur, table, NULL, row, 1);
        }

        flecs_type_free(world, &tgts);

        return;
    }

    for (int32_t end = row + count; row < end; row ++) {
        if (dont_fragment) {
            flecs_dont_fragment_emit(
                world, EcsOnRemove, cr, table, other_table, row);
        }

        ecs_entity_t entity =
            flecs_component_sparse_remove_intern(world, cr, table, row);

        if (entity && dont_fragment) {
            flecs_increment_table_version(world, table); /* Invalidate refs */
            if (ECS_IS_PAIR(id)) {
                flecs_component_sparse_dont_fragment_pair_remove(
                    world, cr, entity);
            }
        }
    }
}

static void flecs_component_sparse_remove_all_id(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    ecs_id_t component_id = cr->id;

    ecs_sparse_t *sparse = cr->sparse;
    const ecs_entity_t *entities = flecs_sparse_ids(sparse);
    int32_t i, count = flecs_sparse_count(sparse);

    const ecs_type_info_t *ti = cr->type_info;
    if (ti) {
        ecs_iter_action_t on_remove = ti->hooks.on_remove;
        bool dtor = ti->hooks.dtor != NULL;

        if (on_remove) {
            for (i = 0; i < count; i ++) {
                ecs_entity_t e = entities[i];
                ecs_record_t *r = flecs_entities_get(world, e);
                flecs_invoke_hook(world, r->table, NULL, cr, -1, 1,
                    ECS_RECORD_TO_ROW(r->row), &entities[i], component_id, ti,
                    EcsOnRemove, on_remove, NULL);
            }
        }

        if (dtor) {
            for (i = 0; i < count; i ++) {
                void *ptr = flecs_sparse_get_dense(sparse, 0, i);
                flecs_type_info_dtor(ptr, 1, ti);
            }
        }
    }

    if (ECS_IS_PAIR(component_id)) {
        for (i = 0; i < count; i ++) {
            flecs_component_sparse_dont_fragment_pair_remove(
                world, cr, entities[i]);
        }
    }
}

static void flecs_component_sparse_remove_all_wildcard(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    ecs_id_t component_id = cr->id;
    
    if (!ECS_IS_PAIR(component_id)) {
        return;
    }

    if (cr->flags & EcsIdExclusive) {
        return;
    }

    ecs_sparse_t *sparse = cr->sparse;
    int32_t i, count = flecs_sparse_count(sparse);
    for (i = 0; i < count; i ++) {
        ecs_vec_t *tgts = flecs_sparse_get_dense_t(sparse, ecs_vec_t, i);
        ecs_vec_fini_t(&world->allocator, tgts, ecs_entity_t);
    }
}

void flecs_component_sparse_remove_all(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    ecs_assert(cr->flags & EcsIdDontFragment, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->sparse != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_id_t component_id = cr->id;
    if (ecs_id_is_wildcard(component_id)) {
        flecs_component_sparse_remove_all_wildcard(world, cr);
    } else {
        flecs_component_sparse_remove_all_id(world, cr);
    }
}

static FLECS_NOINLINE void flecs_component_sparse_dont_fragment_pair_insert(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_entity_t entity)
{
    ecs_component_record_t *parent = cr->pair->parent;
    
    ecs_assert(parent != NULL, ECS_INTERNAL_ERROR, NULL);
    if (!parent->sparse) {
        /* It's not the relationship that's non-fragmenting, but the target */
        return;
    }

    ecs_vec_t *tgts = flecs_sparse_ensure_t(
        parent->sparse, ecs_vec_t, entity, NULL);
    ecs_vec_init_if_t(tgts, ecs_entity_t);

    ecs_entity_t *array = ecs_vec_first(tgts);
    ecs_entity_t tgt = ecs_pair_second(world, cr->id);
    int32_t count = ecs_vec_count(tgts);
    int32_t i = flecs_type_lower_bound(array, count, tgt);
    ecs_vec_append_t(&world->allocator, tgts, ecs_entity_t);
    array = ecs_vec_first(tgts);
    ecs_os_memmove_n(&array[i + 1], &array[i], ecs_entity_t, count - i);
    array[i] = tgt;
}

static FLECS_NOINLINE void flecs_component_sparse_dont_fragment_exclusive_insert(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_table_t *table,
    int32_t row,
    ecs_entity_t entity)
{
    ecs_component_record_t *parent = cr->pair->parent;
    ecs_assert(parent != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(parent->sparse != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_id_t component_id = cr->id;
    ecs_entity_t tgt, *tgt_ptr = flecs_sparse_ensure_t(
        parent->sparse, ecs_entity_t, entity, NULL);
    ecs_assert(tgt_ptr != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_assert(flecs_sparse_has(parent->sparse, entity), 
        ECS_INTERNAL_ERROR, NULL);

    if ((tgt = *tgt_ptr)) {
        ecs_component_record_t *other = flecs_components_get(world,
            ecs_pair(ECS_PAIR_FIRST(component_id), tgt));
        ecs_assert(other != NULL, ECS_INTERNAL_ERROR, NULL);
        if (other != cr) {
            flecs_dont_fragment_emit(world, EcsOnRemove,
                other, table, NULL, row);
            flecs_component_sparse_remove_intern(world, other, table, row);
        }
    }

    ecs_assert(flecs_sparse_has(parent->sparse, entity), 
        ECS_INTERNAL_ERROR, NULL);

    *tgt_ptr = flecs_entities_get_alive(world, ECS_PAIR_SECOND(component_id));
}

static const void* flecs_component_sparse_get_base(
    const ecs_world_t *world,
    const ecs_table_t *table,
    ecs_component_record_t *cr)
{
    if (!table || !(table->flags & EcsTableHasIsA) ||
        !flecs_type_can_inherit_id(world, table, cr, cr->id))
    {
        return NULL;
    }

    const void *result = NULL;
    int32_t i = table->isa_index;
    for (; flecs_table_is_isa(table, i) && !result; i ++) {
        ecs_entity_t base = ECS_PAIR_SECOND(table->type.array[i]);
        ecs_table_t *t = flecs_entities_get_any(world, base)->table;
        if (t && (t->flags & EcsTableHasDerived) &&
            !(cr->flags & EcsIdDontFragment) &&
            flecs_component_get_table(cr, t))
        {
            result = ecs_get_id(world, ecs_get_alive(world, base), cr->id);
        } else {
            result = flecs_sparse_get(cr->sparse, cr->type_info->size, base);
            if (!result) {
                result = flecs_component_sparse_get_base(world, t, cr);
            }
        }
    }

    return result;
}

void* flecs_component_sparse_insert(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_table_t *table,
    int32_t row,
    int32_t count,
    bool construct,
    bool *is_new)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->flags & EcsIdSparse, ECS_INTERNAL_ERROR, NULL);

    const ecs_type_info_t *ti = cr->type_info;
    ecs_iter_action_t on_add = ti ? ti->hooks.on_add : NULL;
    bool dont_fragment = cr->flags & EcsIdDontFragment;
    bool pair = dont_fragment && ECS_IS_PAIR(cr->id);
    construct = construct && ti;
    bool find_base = construct;
    const void *base = NULL;
    void *ptr = NULL;

    for (int32_t i = row; i < row + count; i ++) {
        ecs_entity_t entity = ecs_table_entities(table)[i];
        bool added = true;
        ptr = flecs_sparse_ensure(cr->sparse, 0, entity, &added);

        if (pair) {
            if (cr->flags & EcsIdExclusive) {
                flecs_component_sparse_dont_fragment_exclusive_insert(
                    world, cr, table, i, entity);
            } else if (added) {
                flecs_component_sparse_dont_fragment_pair_insert(
                    world, cr, entity);
            }
        }

        if (!added) {
            continue;
        }

        if (find_base) {
            base = flecs_component_sparse_get_base(world, table, cr);
            find_base = on_add != NULL;
        }

        if (construct) {
            if (base && ti->hooks.copy_ctor) {
                flecs_type_info_copy_ctor(ptr, base, 1, ti);
            } else {
                flecs_type_info_ctor(ptr, 1, ti);
                if (base) {
                    ecs_os_memcpy(ptr, base, ti->size);
                }
            }
        }

        if (on_add) {
            flecs_invoke_hook(world, table, NULL, cr, -1, 1, i,
                &entity, cr->id, ti, EcsOnAdd, on_add, ptr);
        }

        if (dont_fragment) {
            flecs_increment_table_version(world, table);
            flecs_entities_get(world, entity)->row |= EcsEntityHasDontFragment;
            *is_new = true;
        }
    }

    return ptr;
}
