/**
 * @file instantiate.c
 * @brief Functions for instantiating prefabs (IsA relationship).
 */

#include "../../private_api.h"

#ifdef FLECS_PREFAB

static int32_t flecs_child_type_insert(
    ecs_type_t *type,
    void **component_data,
    ecs_id_t id)
{
    int32_t i, count = type->count;
    for (i = 0; i < count; i ++) {
        ecs_id_t cur = type->array[i];
        if (cur == id) {
            /* Id is already part of type */
            return -1;
        }

        if (cur > id) {
            /* A larger id was found so id can't be part of the type. */
            break;
        }
    }

    /* Assumes that the array has enough memory to store the new element. */
    int32_t to_move = type->count - i;
    if (to_move) {
        ecs_os_memmove(&type->array[i + 1],
            &type->array[i], to_move * ECS_SIZEOF(ecs_id_t));
        ecs_os_memmove(&component_data[i + 1],
            &component_data[i], to_move * ECS_SIZEOF(void*));
    }

    component_data[i] = NULL;
    type->array[i] = id;
    type->count ++;

    return i;
}

ecs_entity_t flecs_instantiate_alloc_child_id(
    ecs_world_t *world,
    ecs_entity_t prefab_child,
    ecs_entity_t root_prefab,
    ecs_entity_t root_instance)
{
    if ((uint32_t)prefab_child < (uint32_t)root_prefab) {
        return flecs_new_id(world);
    }

    ecs_entity_t prefab_offset =
        (uint32_t)prefab_child - (uint32_t)root_prefab;
    ecs_assert(prefab_offset != 0, ECS_INTERNAL_ERROR, NULL);

    ecs_entity_t instance_child = (uint32_t)root_instance + prefab_offset;
    if (instance_child > UINT32_MAX ||
        flecs_entities_exists(world, instance_child))
    {
        return flecs_new_id(world);
    }

    flecs_entities_ensure(world, instance_child);
    return instance_child;
}

void flecs_instantiate_sparse(
    ecs_world_t *world,
    const ecs_table_range_t *base_child_range,
    const ecs_entity_t *base_children,
    ecs_table_t *instance_table,
    const ecs_entity_t *instance_children,
    bool emit_non_sparse)
{
    ecs_table_t *base_child_table = base_child_range->table;
    if (!emit_non_sparse && !(base_child_table->flags & EcsTableHasSparse)) {
        return;
    }

    ecs_table_record_t *trs = base_child_table->_->records;
    int32_t i, count = base_child_table->type.count;
    for (i = 0; i < count; i ++) {
        ecs_id_t id = base_child_table->type.array[i];
        ecs_component_record_t *cr = trs[i].hdr.cr;
        bool sparse = cr->flags & EcsIdSparse;
        if (!sparse && (!emit_non_sparse || 
            (id < FLECS_HI_COMPONENT_ID && !world->non_trivial_set[id])))
        {
            continue;
        }

        const ecs_type_info_t *ti = cr->type_info;
        if (!ti || !flecs_component_get_table(cr, instance_table)) {
            continue; /* Inherited or DontInherit component */
        }

        for (int32_t j = 0; j < base_child_range->count; j ++) {
            ecs_entity_t instance_child = instance_children[j];
            ecs_record_t *r = flecs_entities_try(world, instance_child);
            if (!r || !flecs_component_get_table(cr, r->table)) {
                continue; /* Hook or observer removed component */
            }

            void *dst_ptr = NULL;

            /* Sparse component values live outside the instance table, so they
             * are copied here. Non-sparse override values are already in place
             * (copied when the instance entered its table). */
            if (sparse) {
                ecs_entity_t child = base_children[j + base_child_range->offset];

                void *src_ptr = flecs_sparse_get(cr->sparse, ti->size, child);
                ecs_assert(src_ptr != NULL, ECS_INTERNAL_ERROR, NULL);

                dst_ptr = flecs_sparse_get(
                    cr->sparse, ti->size, instance_child);
                ecs_assert(dst_ptr != NULL, ECS_INTERNAL_ERROR, NULL);

                flecs_type_info_copy(dst_ptr, src_ptr, 1, ti);
            }

            /* Overriding already invoked the hook of a non-sparse component */
            flecs_notify_on_set_w_cr(world, r->table, ECS_RECORD_TO_ROW(r->row),
                1, cr, sparse || !instance_table->data.overrides, dst_ptr);
        }
    }
}

ecs_entity_t flecs_get_on_instantiate_children(
    const ecs_world_t *world,
    const ecs_table_t *table)
{
    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_pair(EcsOnInstantiateChildren, EcsWildcard));
    if (!cr) {
        return 0;
    }

    const ecs_table_record_t *tr = flecs_component_get_table(cr, table);
    if (!tr) {
        return 0;
    }

    return ECS_PAIR_SECOND(table->type.array[tr->index]);
}

static void flecs_instantiate_children_inherit(
    ecs_world_t *world,
    ecs_entity_t instance,
    ecs_table_range_t child_range,
    const ecs_instantiate_ctx_t *ctx,
    int32_t depth)
{
    ecs_table_t *child_table = child_range.table;
    const ecs_entity_t *children = ecs_table_entities(child_table);

    ecs_id_t name_id = ecs_pair_t(EcsIdentifier, EcsName);
    int32_t name_column = child_table->name_column;

    EcsIdentifier *names = NULL;
    if (name_column != -1) {
        names = ecs_table_get_column(
            child_table, name_column, child_range.offset);
    }

    int32_t j;
    for (j = 0; j < child_range.count; j ++) {
        ecs_entity_t child = children[j + child_range.offset];
        ecs_check(child != instance, ECS_INVALID_PARAMETER, 
            "cycle detected in IsA relationship");

        ecs_table_t *i_table = ecs_table_add_id(world, NULL, ecs_isa(child));
        if (names) {
            i_table = ecs_table_add_id(world, i_table, name_id);
        }

        i_table = ecs_table_add_id(world, i_table, ecs_childof(instance));
        ecs_assert(i_table != NULL, ECS_INTERNAL_ERROR, NULL);

        ecs_table_diff_t diff = {
            .added = i_table->type,
            .added_flags = (i_table->flags & EcsTableAddEdgeFlags) | 
                EcsTableHasOnAdd | EcsTableEdgeReparent
        };

        void **component_data = NULL;
        if (names) {
            int32_t type_count = i_table->type.count;
            component_data = ecs_os_alloca_n(void*, type_count);
            ecs_os_memset_n(component_data, 0, void*, type_count);
            component_data[ecs_table_column_to_type_index(
                i_table, i_table->name_column)] = &names[j];
        }

        ecs_entity_t child_id = flecs_instantiate_alloc_child_id(
            world, child, ctx->root_prefab, ctx->root_instance);

        int32_t child_row;
        const ecs_entity_t *i_child = flecs_bulk_new(world, i_table, 
            &child_id, &diff.added, 1, component_data, false, &child_row, 
            &diff);

        flecs_instantiate(world, child, i_child[0], ctx, depth + 1);
    }

error:
    return;
}

static void flecs_instantiate_children(
    ecs_world_t *world,
    ecs_entity_t base,
    ecs_entity_t instance,
    ecs_table_range_t child_range,
    const ecs_instantiate_ctx_t *ctx,
    bool inherit,
    int32_t depth)
{
    if (!child_range.count) {
        return;
    }

    if (inherit) {
        flecs_instantiate_children_inherit(
            world, instance, child_range, ctx, depth);
        return;
    }

    ecs_table_t *child_table = child_range.table;
    ecs_type_t type = child_table->type;

    ecs_entity_t *ids = type.array;
    int32_t type_count = type.count;

    ecs_record_t *r = flecs_entities_get(world, instance);
    ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_table_t *table = r->table;
    ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

    /* Instantiate child table for each instance */

    /* Create component array for creating the table */
    ecs_table_diff_t diff = { .added = {0}};
    diff.added.array = ecs_os_alloca_n(ecs_entity_t, type_count + 1);
    void **component_data = ecs_os_alloca_n(void*, type_count + 1);

    /* Copy in component identifiers. Find the base index in the component
     * array, since we'll need this to replace the base with the instance id */
    int j, i, childof_base_index = -1;
    for (i = 0; i < type_count; i ++) {
        ecs_id_t id = ids[i];

        /* If id has DontInherit flag don't inherit it, except for the name
         * and ChildOf pairs. The name is preserved so applications can lookup
         * the instantiated children by name. The ChildOf pair is replaced later
         * with the instance parent. */
        if ((id != ecs_pair(ecs_id(EcsIdentifier), EcsName)) &&
            !ECS_HAS_RELATION(id, EcsChildOf))
        {
            ecs_table_record_t *tr = &child_table->_->records[i];
            ecs_component_record_t *cr = tr->hdr.cr;
            if (cr->flags & EcsIdOnInstantiateDontInherit) {
                continue;
            }
        }

        /* Keep track of the element that creates the ChildOf relationship with
         * the prefab parent. We need to replace this element to make sure the
         * created children point to the instance and not the prefab */ 
        if (ECS_HAS_RELATION(id, EcsChildOf) && 
           (ECS_PAIR_SECOND(id) == (uint32_t)base)) {
            childof_base_index = diff.added.count;
        }

        /* If this is a pure override, make sure we have a concrete version of the
         * component. This relies on the fact that overrides always come after
         * concrete components in the table type so we can check the components
         * that have already been added to the child table type. */
        if (ECS_HAS_ID_FLAG(id, AUTO_OVERRIDE)) {
            ecs_id_t concreteId = id & ~ECS_AUTO_OVERRIDE;
            if (flecs_component_get_flags(world, concreteId) & EcsIdDontFragment) {
                /* Component is added to the child when it is instantiated */
                continue;
            }

            int32_t insert_index = flecs_child_type_insert(
                &diff.added, component_data, concreteId);
            if (childof_base_index != -1 && insert_index != -1 &&
                insert_index <= childof_base_index)
            {
                childof_base_index ++;
            }

            continue;
        }

        int32_t column = ecs_table_type_to_column_index(child_table, i);
        if (column != -1) {
            component_data[diff.added.count] = ecs_table_get_column(
                child_table, column, child_range.offset);
        } else {
            component_data[diff.added.count] = NULL;
        }

        diff.added.array[diff.added.count] = id;
        diff.added.count ++;
    }

    /* Table must contain children of base */
    ecs_assert(childof_base_index != -1, ECS_INTERNAL_ERROR, NULL);

    /* If children are added to a prefab, make sure they are prefabs too */
    if (table->flags & EcsTableIsPrefab) {
        if (flecs_child_type_insert(
            &diff.added, component_data, EcsPrefab) != -1) 
        {
            childof_base_index ++;
        }
    }

    /* Instantiate the prefab child table for each new instance */
    ecs_entity_t *child_ids = flecs_walloc_n(
        world, ecs_entity_t, child_range.count);

    /* Replace ChildOf element in the component array with instance id */
    diff.added.array[childof_base_index] = ecs_pair(EcsChildOf, instance);

    /* Find or create table */
    ecs_table_t *i_table = flecs_table_find_or_create(world, &diff.added);

    ecs_assert(i_table != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(i_table->type.count == diff.added.count,
        ECS_INTERNAL_ERROR, NULL);

    const ecs_entity_t *children = ecs_table_entities(child_table);

    /* Attempt to reserve ids for children that have the same offset from
     * the instance as from the base prefab. This ensures stable ids for
     * instance children, even across networked applications. */
    for (j = 0; j < child_range.count; j ++) {
        ecs_entity_t prefab_child = children[j + child_range.offset];
        /* The instance is trying to instantiate from a base that is also
         * its parent. This would cause the hierarchy to instantiate itself,
         * which would cause infinite recursion. */
        ecs_check(prefab_child != instance, ECS_INVALID_PARAMETER,
            "cycle detected in IsA relationship");
        child_ids[j] = flecs_instantiate_alloc_child_id(
            world, prefab_child, ctx->root_prefab, ctx->root_instance);
    }

    /* Create children */
    int32_t child_row;
    diff.added_flags = EcsTableEdgeReparent |
        (i_table->flags & EcsTableAddEdgeFlags) |
        ((i_table->flags & EcsTableHasIsA) ? EcsTableHasOnAdd : 0);
    const ecs_entity_t *i_children = flecs_bulk_new(world, i_table, child_ids,
        &diff.added, child_range.count, component_data, false, &child_row, &diff);

    flecs_instantiate_sparse(
        world, &child_range, children, i_table, child_ids, false);

    /* If prefab child table has children itself, recursively instantiate */
    for (j = 0; j < child_range.count; j ++) {
        ecs_entity_t child = children[j + child_range.offset];
        flecs_instantiate(world, child, i_children[j], ctx, depth + 1);
    }

    flecs_wfree_n(world, ecs_entity_t, child_range.count, child_ids);
error:
    return;    
}

void flecs_instantiate_dont_fragment(
    ecs_world_t *world,
    ecs_entity_t base,
    ecs_entity_t instance)
{
    ecs_dont_fragment_iter_t it = ECS_DONT_FRAGMENT_ITER(world);
    ecs_component_record_t *cur;
    ecs_table_t *base_table = flecs_entities_get_any(world, base)->table;
    bool has_df = flecs_entities_get_any(world, base)->row & EcsEntityHasDontFragment;
    bool has_isa = ecs_has_id(world, instance, ecs_isa(base));

    while (has_df && (cur = flecs_dont_fragment_next(world, base, &it))) {
        bool inherit = (cur->flags & EcsIdOnInstantiateInherit) != 0;
        if ((has_isa && inherit) || 
            (cur->flags & EcsIdOnInstantiateDontInherit)) 
        {
            continue;
        }

        ecs_component_record_t *parent = cur->pair ? cur->pair->parent : NULL;
        if (flecs_sparse_has(cur->sparse, instance) || (parent &&
            (cur->flags & EcsIdExclusive) && parent->sparse &&
            flecs_sparse_has(parent->sparse, instance)))
        {
            continue;
        }

        void *base_ptr = flecs_component_sparse_get(world, cur, NULL, base);
        const ecs_type_info_t *ti = cur->type_info;
        ecs_record_t *r = flecs_entities_get(world, instance);

        bool is_new = false;
        void *ptr = flecs_component_sparse_insert(world, cur, r->table,
            ECS_RECORD_TO_ROW(r->row), 1, true, &is_new);

        if (ti) {
            ecs_assert(ptr != NULL, ECS_INTERNAL_ERROR, NULL);
            flecs_type_info_copy(ptr, base_ptr, 1, ti);
        }

        if (is_new) {
            flecs_dont_fragment_emit(world, EcsOnAdd,
                cur, r->table, NULL, ECS_RECORD_TO_ROW(r->row));
        }

        if (ti) {
            flecs_notify_on_set_w_cr(world, r->table,
                ECS_RECORD_TO_ROW(r->row), 1, cur, true, ptr);
        }
    }

    int32_t i, type_count = base_table->type.count;
    for (i = 0; i < type_count; i ++) {
        ecs_id_t id = base_table->type.array[i];
        if (!(id & ECS_AUTO_OVERRIDE)) {
            continue;
        }

        id &= ~ECS_AUTO_OVERRIDE;

        ecs_flags32_t flags = flecs_component_get_flags(world, id);
        if (!(flags & EcsIdDontFragment)) {
            continue;
        }

        ecs_add_id(world, instance, id);
    }

    for (i = base_table->isa_index; flecs_table_is_isa(base_table, i); i ++) {
        ecs_entity_t next = ECS_PAIR_SECOND(base_table->type.array[i]);
        if (next != (uint32_t)instance) { /* Prevent infinite recursion */
            flecs_instantiate_dont_fragment(world, next, instance);
        }
    }
}

void flecs_instantiate(
    ecs_world_t *world,
    ecs_entity_t base,
    ecs_entity_t instance,
    const ecs_instantiate_ctx_t *ctx,
    int32_t depth)
{
    ecs_record_t *record = flecs_entities_get_any(world, base);
    ecs_table_t *base_table = record->table;
    ecs_assert(base_table != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_check(depth <= FLECS_DAG_DEPTH_MAX, ECS_CYCLE_DETECTED, 
        "likely cycle detected during instantiation of base %s",
        flecs_errstr(ecs_get_path(world, base)));

    /* If base has non-fragmenting components, add to instance */
    flecs_instantiate_dont_fragment(world, base, instance);

    if (!(base_table->flags & EcsTableIsPrefab)) {
        /* Don't instantiate children from base entities that aren't prefabs */
        return;
    }

    ECS_TABLE_LOCK(world, base_table);

    ecs_component_record_t *cr = flecs_components_get(world, ecs_childof(base));
    ecs_entity_t on_instantiate = cr
        ? flecs_get_on_instantiate_children(world, base_table)
        : EcsDontInherit;
    if (on_instantiate != EcsDontInherit) {
        bool inherit = on_instantiate == EcsInherit;
        ecs_instantiate_ctx_t root_ctx = {base, instance};
        if (!ctx) {
            ctx = &root_ctx;
        }

        ecs_os_perf_trace_push("flecs.instantiate");

        if (flecs_component_has_non_fragmenting_childof(cr)) {
            EcsTreeSpawner *ts = flecs_get_mut(
                world, ecs_id(EcsTreeSpawner), record,
                sizeof(EcsTreeSpawner)).ptr;
            if (!ts || !ecs_vec_count(&ts->data[0].children)) {
                ts = flecs_prefab_spawner_build(world, base);
            }

            if (ts) {
                flecs_spawner_instantiate(world, ts, instance, ctx);
            }
        } else if (cr->flags & EcsIdOrderedChildren) {
            ecs_vec_t *children_vec = &cr->pair->ordered_children;
            int32_t i, count = ecs_vec_count(children_vec);
            ecs_entity_t *children = ecs_vec_first(children_vec);
            ecs_table_range_t range;
            for (i = 0; i < count; i += range.count) {
                range = flecs_range_from_entities(
                    world, &children[i], count - i);
                if (!(range.table->flags & EcsTableHasChildOf)) {
                    continue;
                }

                flecs_instantiate_children(
                    world, base, instance, range, ctx, inherit, depth);
            }
        } else {
            ecs_table_cache_iter_t it;
            if (flecs_table_cache_iter((ecs_table_cache_t*)cr, &it, EcsTableEmpty|EcsTableNotEmpty)) {
                const ecs_table_cache_elem_t *elem;
                while ((elem = flecs_table_cache_next(&it))) {
                    ecs_table_range_t range = {
                        elem->table,
                        0,
                        ecs_table_count(elem->table)
                    };

                    flecs_instantiate_children(
                        world, base, instance, range, ctx, inherit, depth);
                }
            }
        }

        ecs_os_perf_trace_pop("flecs.instantiate");
    }

    ECS_TABLE_UNLOCK(world, base_table);
error:
    return;
}

void* flecs_get_base_component(
    const ecs_world_t *world,
    ecs_table_t *table,
    ecs_id_t component,
    ecs_component_record_t *cr,
    int32_t recur_depth)
{
    ecs_check(recur_depth < ECS_MAX_RECURSION, ECS_INVALID_OPERATION,
        "cycle detected in IsA relationship");

    /* Table (and thus entity) does not have component, look for base */
    if (!(table->flags & EcsTableHasIsA)) {
        return NULL;
    }

    if (!(cr->flags & EcsIdOnInstantiateInherit)) {
        return NULL;
    }

    /* Exclude Name */
    if (component == ecs_pair(ecs_id(EcsIdentifier), EcsName)) {
        return NULL;
    }

    const ecs_table_t *src = table;
    int32_t i = src->isa_index;
    void *ptr = NULL;

    do {
        ecs_entity_t base = ECS_PAIR_SECOND(src->type.array[i ++]);
        ecs_record_t *r = flecs_entities_get_any(world, base);
        ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);

        table = r->table;
        ecs_assert(table != NULL, ECS_INTERNAL_ERROR, NULL);

        const ecs_table_record_t *tr = flecs_component_get_table(cr, table);
        if (!tr) {
            if (cr->flags & EcsIdDontFragment) {
                ptr = flecs_component_sparse_get(world, cr, table, base);
            }

            if (!ptr) {
                ptr = flecs_get_base_component(world, table, component, cr, 
                    recur_depth + 1);
            }
        } else {
            if (cr->flags & EcsIdSparse) {
                return flecs_component_sparse_get(world, cr, table, base);
            } else if (tr->column != -1) {
                int32_t row = ECS_RECORD_TO_ROW(r->row);
                return flecs_table_get_component(table, tr->column, row).ptr;
            }
        }
    } while (!ptr && flecs_table_is_isa(src, i));

    return ptr;
error:
    return NULL;
}

#else

void* flecs_get_base_component(
    const ecs_world_t *world,
    ecs_table_t *table,
    ecs_id_t component,
    ecs_component_record_t *cr,
    int32_t recur_depth)
{
    (void)world;
    (void)table;
    (void)component;
    (void)cr;
    (void)recur_depth;
    return NULL;
}

void flecs_instantiate(
    ecs_world_t *world,
    ecs_entity_t base,
    ecs_entity_t instance,
    const ecs_instantiate_ctx_t *ctx,
    int32_t depth)
{
    (void)world;
    (void)base;
    (void)instance;
    (void)ctx;
    (void)depth;
}

#endif
