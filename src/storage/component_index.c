/**
 * @file storage/component_index.c
 * @brief Index for looking up tables by component id.
 * 
 * A component record stores the administration for an in-use (component) id,
 * that is an id that has been used in tables.
 *
 * A component record contains a table cache, which stores the list of tables that
 * have the id. Each entry in the cache (a table record) stores the first 
 * occurrence of the id in the table and the number of occurrences of the id in
 * the table (in the case of wildcard ids).
 * 
 * Component records are used in lots of scenarios, like uncached queries, or for
 * getting a component array/component for an entity.
 */

#include "../private_api.h"

static ecs_id_record_elem_t* flecs_component_elem(
    ecs_component_record_t *head,
    ecs_id_record_elem_t *list,
    ecs_component_record_t *cr)
{
    return ECS_OFFSET(cr->pair, (uintptr_t)list - (uintptr_t)head->pair);
}

static void flecs_component_elem_insert(
    ecs_component_record_t *head,
    ecs_component_record_t *cr,
    ecs_id_record_elem_t *elem)
{
    ecs_id_record_elem_t *head_elem = flecs_component_elem(cr, elem, head);
    ecs_component_record_t *cur = head_elem->next;
    elem->next = cur;
    elem->prev = head;
    if (cur) {
        ecs_id_record_elem_t *cur_elem = flecs_component_elem(cr, elem, cur);
        cur_elem->prev = cr;
    }

    head_elem->next = cr;
}

static void flecs_component_elem_remove(
    ecs_component_record_t *cr,
    ecs_id_record_elem_t *elem)
{
    ecs_component_record_t *prev = elem->prev;
    ecs_component_record_t *next = elem->next;
    ecs_assert(prev != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_id_record_elem_t *prev_elem = flecs_component_elem(cr, elem, prev);
    prev_elem->next = next;
    if (next) {
        ecs_id_record_elem_t *next_elem = flecs_component_elem(cr, elem, next);
        next_elem->prev = prev;
    }
}

static void flecs_insert_id_elem(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_id_t wildcard,
    ecs_component_record_t *wcr)
{
    ecs_assert(ecs_id_is_wildcard(wildcard), ECS_INTERNAL_ERROR, NULL);
    if (!wcr) {
        wcr = flecs_components_ensure(world, wildcard);
    }

    ecs_assert(wcr != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_pair_record_t *pair = cr->pair;
    ecs_assert(pair != NULL, ECS_INTERNAL_ERROR, NULL);

    if (ECS_PAIR_SECOND(wildcard) == EcsWildcard) {
        ecs_assert(ECS_PAIR_FIRST(wildcard) != EcsWildcard, 
            ECS_INTERNAL_ERROR, NULL);
        flecs_component_elem_insert(wcr, cr, &pair->first);
    } else {
        ecs_assert(ECS_PAIR_FIRST(wildcard) == EcsWildcard, 
            ECS_INTERNAL_ERROR, NULL);
        flecs_component_elem_insert(wcr, cr, &pair->second);

        if (cr->flags & EcsIdTraversable) {
            flecs_component_elem_insert(wcr, cr, &pair->trav);
        }
    }
}

static void flecs_remove_id_elem(
    ecs_component_record_t *cr,
    ecs_id_t wildcard)
{
    ecs_assert(ecs_id_is_wildcard(wildcard), ECS_INTERNAL_ERROR, NULL);

    ecs_pair_record_t *pair = cr->pair;
    ecs_assert(pair != NULL, ECS_INTERNAL_ERROR, NULL);

    if (ECS_PAIR_SECOND(wildcard) == EcsWildcard) {
        ecs_assert(ECS_PAIR_FIRST(wildcard) != EcsWildcard, 
            ECS_INTERNAL_ERROR, NULL);
        flecs_component_elem_remove(cr, &pair->first);
    } else {
        ecs_assert(ECS_PAIR_FIRST(wildcard) == EcsWildcard, 
            ECS_INTERNAL_ERROR, NULL);
        if (pair->second.prev) {
            flecs_component_elem_remove(cr, &pair->second);
        }

        if (cr->flags & EcsIdTraversable) {
            flecs_component_elem_remove(cr, &pair->trav);
        }
    }
}

static ecs_id_t flecs_component_hash(
    ecs_id_t id)
{
    id = ecs_strip_generation(id);
    if (ECS_IS_PAIR(id)) {
        ecs_entity_t r = ECS_PAIR_FIRST(id);
        ecs_entity_t t = ECS_PAIR_SECOND(id);

        if (ECS_IS_VALUE_PAIR(id)) {
            id = ecs_value_pair(r, t);
        } else {
            if (r == EcsAny) {
                r = EcsWildcard;
            }

            if (t == EcsAny) {
                t = EcsWildcard;
            }

            id = ecs_pair(r, t);
        }
    }

    return id;
}

void flecs_component_init_sparse(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    if (!ecs_id_is_wildcard(cr->id)) {
        if (!cr->sparse && (cr->flags & EcsIdSparse)) {
            bool is_pair = ECS_IS_PAIR(cr->id);
            cr->sparse = flecs_walloc_t(world, ecs_sparse_t);
            flecs_sparse_init(cr->sparse, is_pair ? &world->allocator : NULL,
                is_pair ? &world->allocators.sparse_chunk : NULL,
                cr->type_info ? cr->type_info->size : 0);
        }

        if (cr->id < FLECS_HI_COMPONENT_ID) {
            world->non_trivial_lookup[cr->id] |= EcsNonTrivialIdSparse;
        }
    } else if (ECS_IS_PAIR(cr->id)) {
        if (cr->flags & EcsIdDontFragment) {
            if (cr->sparse) {
                ecs_assert(flecs_sparse_count(cr->sparse) == 0,
                    ECS_INTERNAL_ERROR, NULL);
                flecs_sparse_fini(cr->sparse);
            } else {
                cr->sparse = flecs_walloc_t(world, ecs_sparse_t);
            }

            if (cr->flags & EcsIdExclusive) {
                flecs_sparse_init_t(cr->sparse, NULL, NULL, ecs_entity_t);
            } else {
                flecs_sparse_init_t(cr->sparse, NULL, NULL, ecs_vec_t);
            }
        }
    }
}

static bool flecs_component_dont_fragment_is_child(
    const ecs_component_record_t *cr)
{
    return cr->pair && cr->pair->parent &&
        (cr->pair->parent->flags & EcsIdDontFragment);
}

static void flecs_component_record_fini_dont_fragment(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    ecs_id_record_elem_t *elem = &cr->non_fragmenting;
    if (world->cr_non_fragmenting_head == cr) {
        world->cr_non_fragmenting_head = elem->next;
    }

    if (elem->prev) {
        elem->prev->non_fragmenting.next = elem->next;
    }

    if (elem->next) {
        elem->next->non_fragmenting.prev = elem->prev;
    }

    *elem = (ecs_id_record_elem_t){0};
}

void flecs_component_record_init_dont_fragment(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    if (!flecs_component_dont_fragment_is_child(cr)) {
        if (world->cr_non_fragmenting_head) {
            world->cr_non_fragmenting_head->non_fragmenting.prev = cr;
        }

        cr->non_fragmenting.next = world->cr_non_fragmenting_head;
        world->cr_non_fragmenting_head = cr;
    }

    ecs_component_record_t *cur = ecs_id_is_wildcard(cr->id) ? cr : NULL;
    while (cur && (cur = flecs_component_first_next(cur))) {
        flecs_component_record_fini_dont_fragment(world, cur);
    }

    if (cr->id < FLECS_HI_COMPONENT_ID) {
        world->non_trivial_lookup[cr->id] |= EcsNonTrivialIdNonFragmenting;
        world->non_trivial_set[cr->id] = true;
    }

    flecs_component_init_sparse(world, cr);
}

void flecs_component_dont_fragment_with_invalidate(
    ecs_world_t *world)
{
    ecs_component_record_t *cr = world->cr_non_fragmenting_head;
    while (cr) {
        flecs_type_free(world, &cr->dont_fragment_with);
        cr->dont_fragment_with = (ecs_type_t){0};
        cr = flecs_component_dont_fragment_next(cr);
    }
}

void flecs_component_record_init_exclusive(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    flecs_component_init_sparse(world, cr);
}

static void flecs_component_fini_sparse(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    if (cr->sparse) {
        ecs_assert(cr->flags & EcsIdSparse, ECS_INTERNAL_ERROR, NULL);
        if (cr->flags & EcsIdDontFragment) {
            flecs_component_sparse_remove_all(world, cr);
        }

        flecs_sparse_fini(cr->sparse);
        flecs_wfree_t(world, ecs_sparse_t, cr->sparse);
    }
}

static ecs_flags32_t flecs_component_event_flags(
    const ecs_world_t *world,
    ecs_id_t id)
{
    const ecs_observable_t *o = &world->observable;
    ecs_flags32_t result = 0;
    result |= flecs_observers_get_flags(o, id, EcsOnAdd, EcsIdHasOnAdd);
    result |= flecs_observers_get_flags(o, id, EcsOnRemove, EcsIdHasOnRemove);
    result |= flecs_observers_get_flags(o, id, EcsOnSet, EcsIdHasOnSet);
    result |= flecs_observers_get_flags(
        o, id, EcsOnTableCreate, EcsIdHasOnTableCreate);
    result |= flecs_observers_get_flags(
        o, id, EcsOnTableDelete, EcsIdHasOnTableDelete);
    result |= flecs_observers_get_flags(o, id, EcsWildcard,
         EcsIdHasOnAdd
        |EcsIdHasOnRemove
        |EcsIdHasOnSet
        |EcsIdHasOnTableCreate
        |EcsIdHasOnTableDelete);

    return result;
}

static ecs_flags32_t flecs_component_get_flags_intern(
    const ecs_world_t *world,
    ecs_id_t id,
    ecs_entity_t rel,
    ecs_entity_t tgt,
    const ecs_type_info_t *ti)
{
    ecs_flags32_t result = 0;

    if (id & ECS_ID_FLAGS_MASK) {
        if (!ECS_IS_PAIR(id)) {
            return 0;
        }
    }

    ecs_record_t *r = flecs_entities_get_any(world, rel);
    ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_table_t *table = r->table;

    result = table->trait_flags;

    if (tgt) {
        if (ti && (ti->component == tgt) && !(result & EcsIdExclusive)) {
            /* Target determines the type, so unset storage flags */
            result &= ~EcsIdSparse;
            result &= ~EcsIdDontFragment;

            if (ecs_owns_id(world, tgt, EcsSparse)) {
                result |= EcsIdSparse;
            }

            if (ecs_owns_id(world, tgt, EcsDontFragment)) {
                result |= EcsIdDontFragment;
            }
        }
    } else if (!ECS_IS_VALUE_PAIR(id)) {
        /* Disable flags that only apply to pairs */
        result &= ~(EcsIdExclusive|EcsIdTraversable|EcsIdPairIsTag|EcsIdIsTransitive);
    }

    return result;
}

ecs_flags32_t flecs_component_get_flags(
    const ecs_world_t *world,
    ecs_id_t id)
{
    const ecs_component_record_t *cr = flecs_components_get(world, id);
    if (cr) {
        return cr->flags;
    }

    const ecs_type_info_t *ti = flecs_determine_type_info_for_component(world, id);
    ecs_entity_t rel = 0, tgt = 0;

    if (ECS_IS_PAIR(id)) {
        rel = ECS_PAIR_FIRST(id);
        rel = flecs_entities_get_alive(world, rel);

        if (!ECS_IS_VALUE_PAIR(id)) {
            tgt = ECS_PAIR_SECOND(id);
            tgt = flecs_entities_get_alive(world, tgt);
        }
    } else {
        rel = id & ECS_COMPONENT_MASK;
        ecs_assert(rel != 0, ECS_INTERNAL_ERROR, NULL);
    }

    return flecs_component_get_flags_intern(world, id, rel, tgt, ti);
}

static void flecs_component_record_check_constraints(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    (void)world;
    (void)cr;
#ifdef FLECS_DEBUG
    flecs_check_valid_w_code(flecs_validate_constraints(world, cr->id),
        ECS_CONSTRAINT_VIOLATED);
    flecs_check_valid_w_code(flecs_validate_inherit(world, cr->id),
        ECS_INVALID_OPERATION);
error:
    return;
#endif
}

static ecs_component_record_t* flecs_component_new(
    ecs_world_t *world,
    ecs_id_t id)
{
    ecs_component_record_t *cr, *cr_t = NULL;
    ecs_id_t hash = flecs_component_hash(id);
    cr = flecs_bcalloc_w_dbg_info(
        &world->allocators.component_record, "ecs_component_record_t");

    if (hash >= FLECS_HI_ID_RECORD_ID) {
        ecs_map_insert_ptr(&world->id_index_hi, hash, cr);
    } else {
        world->id_index_lo[hash] = cr;
    }

    ecs_table_cache_init(world, &cr->cache);

    /* (R, Any) and (R, *) share a record, so store the normalized pair */
    if (ECS_IS_PAIR(id)) {
        id = hash;
    }

    cr->id = id;
    cr->refcount = 1;

    bool is_wildcard = ecs_id_is_wildcard(id);
    bool is_pair = ECS_IS_PAIR(id);
    bool is_value_pair = ECS_IS_VALUE_PAIR(id);

    ecs_entity_t rel = 0, tgt = 0;
    ecs_table_t *tgt_table = NULL;
    ecs_record_t *tgt_r = NULL;

    if (is_pair) {
        cr->pair = flecs_bcalloc_w_dbg_info(
            &world->allocators.pair_record, "ecs_pair_record_t");
        cr->pair->reachable.current = -1;

        rel = ECS_PAIR_FIRST(id);
        if (!is_value_pair) {
            tgt = ECS_PAIR_SECOND(id);
        }

        /* Link with (R, *) record so we can easily find all matching pairs. */
        if (!is_wildcard && (rel != EcsFlag)) {
            ecs_id_t parent_id = ecs_pair(rel, EcsWildcard);
            ecs_component_record_t *cr_r = flecs_components_ensure(
                world, parent_id);
            cr->pair->parent = cr_r;
            cr->flags = cr_r->flags &
                ~(EcsIdSparse|EcsIdDontFragment|EcsIdMatchDontFragment);

            /* If pair is not a wildcard, append it to wildcard lists. These
             * allow for quickly enumerating all relationships for a target,
             * or all targets for a relationship. */
            flecs_insert_id_elem(world, cr, parent_id, cr_r);

            if (tgt) {
                ecs_id_t wc_tgt = ecs_pair(EcsWildcard, tgt);
                cr_t = flecs_components_ensure(world, wc_tgt);
                flecs_insert_id_elem(world, cr, wc_tgt, cr_t);
            }
        }

        /* Relationship target can be 0, as tables without a ChildOf
         * relationship are added to the (ChildOf, 0) component record */
        if (tgt) {
            ecs_entity_t alive_tgt = flecs_entities_get_alive(world, tgt);
            ecs_assert(alive_tgt != 0, ECS_INVALID_PARAMETER,
                "target '%s' of pair '%s' is not alive",
                    flecs_errstr(ecs_id_str(world, tgt)), 
                    flecs_errstr_1(ecs_id_str(world, cr->id)));

            tgt = alive_tgt;

            if (tgt != EcsWildcard) {
                tgt_r = flecs_entities_get(world, tgt);
                ecs_assert(tgt_r != NULL, ECS_INTERNAL_ERROR, NULL);
                tgt_table = tgt_r->table;

                /* Enable flag that indicates entity is a target. */
                flecs_record_add_flag(tgt_r, EcsEntityIsTarget);

                /* ChildOf records can be created often and since we already know
                 * the traits a ChildOf record will have, set them directly. */
                if (rel == EcsChildOf) {
                    /* Add flag to indicate that children are prefab children. 
                     * This is used to determine whether to build the lookup map 
                     * that allows for:
                     *   instance_child = instance.target(prefab_child);
                     */
                    if (tgt_table->flags & EcsTableIsPrefab) {
                        cr->flags |= EcsIdPrefabChildren;
                    }

                    /* Check if we should keep a list of ordered children for 
                     * parent */
                    if (ecs_table_has_id(
                        world, tgt_table, EcsOrderedChildren)) 
                    {
                        flecs_ordered_children_init(world, cr);
                    }

                    flecs_component_update_childof_depth(
                        world, cr, tgt, tgt_r);

                    cr->flags |= EcsIdOnDeleteTargetDelete | 
                        EcsIdOnInstantiateDontInherit | EcsIdTraversable | 
                        EcsIdPairIsTag | EcsIdExclusive;

                    /* (ChildOf, tgt) pairs are always traversable. */
                    flecs_record_add_flag(tgt_r, EcsEntityIsTraversable);
                }
            }
        }
    } else {
        rel = id & ECS_COMPONENT_MASK;
        ecs_assert(rel != 0, ECS_INTERNAL_ERROR, NULL);   
    }

    /* Wildcards don't need trait flags, ChildOf is already initialized */
    if (rel != EcsWildcard && rel != EcsChildOf) {
        rel = flecs_entities_get_alive(world, rel);

        cr->type_info = flecs_determine_type_info_for_component(world, id);
        cr->flags |= flecs_component_get_flags_intern(
            world, id, rel, tgt, cr->type_info);

        /* Set flag that indicates entity is used as component/relationship. */
        flecs_add_flag(world, rel, EcsEntityIsId);

        if (tgt && tgt != EcsWildcard) {
            if (cr->flags & EcsIdTraversable) {
                /* Flag used to determine if target should be traversed when
                 * propagating events or with traversal queries */
                ecs_assert(tgt_r != NULL, ECS_INTERNAL_ERROR, NULL);
                flecs_record_add_flag(tgt_r, EcsEntityIsTraversable);
            }
        }

        /* Initialize Sparse storage */
        if (cr->flags & EcsIdSparse) {
            flecs_component_init_sparse(world, cr);
        }

        /* Initialize DontFragment storage */
        if (cr->flags & EcsIdDontFragment) {
            flecs_component_record_init_dont_fragment(world, cr);
            
            if (cr_t) {
                /* Mark (*, tgt) record with HasDontFragment so that queries
                 * can quickly detect if there are any non-fragmenting
                 * records to consider for a (*, tgt) query. */
                cr_t->flags |= EcsIdMatchDontFragment;
            }

            ecs_component_record_t *cr_r = cr->pair ? cr->pair->parent : NULL;
            if (cr_r && !(cr_r->flags & EcsIdDontFragment)) {
                cr_r->flags |= EcsIdMatchDontFragment;
            }
        }
    }

    /* Set flags that indicate whether there are observers for component */
    cr->flags |= flecs_component_event_flags(world, id);

    flecs_component_record_check_constraints(world, cr);

    /* Mark entities that are used as component/pair ids. When a tracked
     * entity is deleted, cleanup policies are applied so that the store
     * won't contain any tables with deleted ids. */

    if (ecs_should_log_1()) {
        char *id_str = ecs_id_str(world, id);
        ecs_dbg_1("#[green]component record#[normal] %s #[green]created", id_str);
        ecs_os_free(id_str);
    }

#ifdef FLECS_DEBUG_INFO
    cr->str = ecs_id_str(world, cr->id);
#endif

    /* Update counters */
    world->info.id_create_total ++;
    world->info.component_id_count += cr->type_info != NULL;
    world->info.tag_id_count += cr->type_info == NULL;
    world->info.pair_id_count += is_pair;
    world->cr_flag_count += is_pair && (ECS_PAIR_FIRST(id) == EcsFlag);

    return cr;
}

static void flecs_component_assert_empty(
    ecs_component_record_t *cr)
{
    (void)cr;
    ecs_assert(flecs_table_cache_count(&cr->cache) == 0, 
        ECS_INTERNAL_ERROR, NULL);
}

static void flecs_component_free(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    flecs_poly_assert(world, ecs_world_t);
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_id_t id = cr->id;

    flecs_component_assert_empty(cr);

    if (ECS_IS_PAIR(id)) {
        ecs_entity_t rel = ECS_PAIR_FIRST(id);
        ecs_entity_t tgt = ECS_PAIR_SECOND(id);
        if (!ecs_id_is_wildcard(id)) {
            if (ECS_PAIR_FIRST(id) != EcsFlag) {
                /* If id is not a wildcard, remove it from the wildcard lists */
                flecs_remove_id_elem(cr, ecs_pair(rel, EcsWildcard));
                if (!ECS_IS_VALUE_PAIR(id)) {
                    flecs_remove_id_elem(cr, ecs_pair(EcsWildcard, tgt));
                }
            }
        } else {
            ecs_log_push_2();

            /* If id is a wildcard, it means that all id records that match the
             * wildcard are also empty, so release them */
            if (ECS_PAIR_FIRST(id) == EcsWildcard) {
                /* Iterate (*, Target) list */
                ecs_component_record_t *cur, *next = cr->pair->second.next;
                while ((cur = next)) {
                    flecs_component_assert_empty(cur);
                    next = cur->pair->second.next;
                    flecs_component_release(world, cur);
                }

                if (!(world->flags & EcsWorldFini)) {
                    flecs_record_remove_traversable(
                        flecs_entities_get_any(world, tgt));
                }
            } else {
                /* Iterate (Relationship, *) list */
                ecs_assert(ECS_PAIR_SECOND(id) == EcsWildcard, 
                    ECS_INTERNAL_ERROR, NULL);
                ecs_component_record_t *cur, *next = cr->pair->first.next;
                while ((cur = next)) {
                    flecs_component_assert_empty(cur);
                    next = cur->pair->first.next;
                    flecs_component_release(world, cur);
                }
            }

            ecs_log_pop_2();
        }
    }

    /* Cleanup sparse storage */
    flecs_component_fini_sparse(world, cr);

    if (cr->flags & EcsIdDontFragment) {
        flecs_component_record_fini_dont_fragment(world, cr);
    }

    flecs_type_free(world, &cr->dont_fragment_with);

    /* Update counters */
    world->info.id_delete_total ++;
    world->info.pair_id_count -= ECS_IS_PAIR(id);
    world->info.component_id_count -= cr->type_info != NULL;
    world->info.tag_id_count -= cr->type_info == NULL;
    world->cr_flag_count -= ECS_IS_PAIR(id) && (ECS_PAIR_FIRST(id) == EcsFlag);

    /* Unregister the component record from the world & free resources */
    ecs_table_cache_fini(&cr->cache);

    if (cr->pair) {
        flecs_ordered_children_fini(world, cr);
        flecs_name_index_free(cr->pair->name_index);
        ecs_vec_fini_t(&world->allocator, &cr->pair->reachable.ids, 
            ecs_reachable_elem_t);
        flecs_bfree_w_dbg_info(&world->allocators.pair_record, 
                cr->pair, "ecs_pair_record_t");
    }

    ecs_id_t hash = flecs_component_hash(id);
    if (hash >= FLECS_HI_ID_RECORD_ID) {
        ecs_map_remove(&world->id_index_hi, hash);
    } else {
        world->id_index_lo[hash] = NULL;
    }

#ifdef FLECS_DEBUG_INFO
    ecs_os_free(cr->str);
#endif

    flecs_bfree_w_dbg_info(&world->allocators.component_record, 
        cr, "ecs_component_record_t");

    if (ecs_should_log_1()) {
        char *id_str = ecs_id_str(world, id);
        ecs_dbg_1("#[green]component record#[normal] %s #[red]deleted", id_str);
        ecs_os_free(id_str);
    }
}

ecs_component_record_t* flecs_components_ensure(
    ecs_world_t *world,
    ecs_id_t id)
{
    ecs_component_record_t *cr = flecs_components_get(world, id);
    if (!cr) {
        cr = flecs_component_new(world, id);
    }

    return cr;
}

ecs_component_record_t* flecs_components_get(
    const ecs_world_t *world,
    ecs_id_t id)
{
    flecs_poly_assert(world, ecs_world_t);

    if (id < FLECS_HI_ID_RECORD_ID) {
        return world->id_index_lo[id];
    }

    ecs_id_t hash = flecs_component_hash(id);
    ecs_component_record_t *cr = NULL;
    if (hash >= FLECS_HI_ID_RECORD_ID) {
        cr = ecs_map_get_deref(&world->id_index_hi, ecs_component_record_t, hash);
    } else {
        cr = world->id_index_lo[hash];
    }

    return cr;
}

void flecs_component_claim(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    (void)world;
    cr->refcount ++;
}

int32_t flecs_component_release(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    int32_t rc = -- cr->refcount;

    ecs_assert(rc >= 0, ECS_INTERNAL_ERROR, "%s",
        flecs_errstr(ecs_id_str(world, cr->id)));

    if (!rc) {
        flecs_component_free(world, cr);
    }

    return rc;
}

bool flecs_component_release_tables(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    bool remaining = false;

    ecs_table_cache_t *cache = &cr->cache;
    int32_t i = 0;
    while (i < ecs_vec_count(&cache->records)) {
        ecs_table_cache_elem_t *elem = ecs_vec_get_t(
            &cache->records, ecs_table_cache_elem_t, i);
        ecs_table_t *table = elem->table;

        if (table->keep || ecs_table_count(table)) {
            remaining = true;
            i ++;
            continue;
        }

        flecs_table_fini(world, table);
    }

    return remaining;
}

bool flecs_component_set_type_info(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    const ecs_type_info_t *ti)
{
    bool is_wildcard = ecs_id_is_wildcard(cr->id);
    if (!is_wildcard) {
        if (ti) {
            if (!cr->type_info) {
                world->info.tag_id_count --;
                world->info.component_id_count ++;
            }
        } else {
            if (cr->type_info) {
                world->info.tag_id_count ++;
                world->info.component_id_count --;
            }
        }
    }

    bool changed = cr->type_info != ti;
    cr->type_info = ti;

    return changed;
}

const ecs_type_info_t* flecs_component_get_type_info(
    const ecs_component_record_t *cr)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    return cr->type_info;
}

ecs_sparse_t* flecs_component_get_sparse(
    const ecs_component_record_t *cr)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    return cr->sparse;
}

ecs_type_t flecs_component_get_targets(
    const ecs_component_record_t *cr,
    ecs_entity_t entity)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->flags & EcsIdDontFragment, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(ecs_id_is_wildcard(cr->id), ECS_INTERNAL_ERROR, NULL);

    if (cr->flags & EcsIdExclusive) {
        ecs_entity_t *tgt = flecs_sparse_get_t(
            cr->sparse, ecs_entity_t, entity);
        return (ecs_type_t){ .array = tgt, .count = tgt && *tgt };
    }

    ecs_vec_t *tgts = flecs_sparse_get_t(cr->sparse, ecs_vec_t, entity);
    return (ecs_type_t){
        .array = tgts ? tgts->array : NULL, .count = tgts ? tgts->count : 0 };
}

ecs_component_record_t* flecs_component_dont_fragment_first(
    const ecs_world_t *world)
{
    world = ecs_get_world(world);
    return world->cr_non_fragmenting_head;
}

ecs_component_record_t* flecs_component_dont_fragment_next(
    const ecs_component_record_t *cr)
{
    ecs_assert(cr != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_component_record_t *next;
    do {
        bool is_child = flecs_component_dont_fragment_is_child(cr);
        next = is_child || ecs_id_is_wildcard(cr->id)
            ? cr->pair->first.next : NULL;
        if (!next) {
            next = (is_child ? cr->pair->parent : cr)->non_fragmenting.next;
        }
    } while ((cr = next) && !(cr->flags & EcsIdDontFragment));

    return next;
}

ecs_component_record_t* flecs_dont_fragment_match_next(
    ecs_component_record_t *cr,
    ecs_id_t id)
{
    bool all = id == ecs_pair(EcsWildcard, EcsWildcard);
    do {
        if (all) {
            cr = flecs_component_dont_fragment_next(cr);
        } else if (ECS_PAIR_FIRST(id) == EcsWildcard) {
            cr = cr->pair->second.next;
        } else {
            cr = cr->pair->first.next;
        }
    } while (cr && (!(cr->flags & EcsIdDontFragment) ||
        (all && (!ECS_IS_PAIR(cr->id) || ecs_id_is_wildcard(cr->id)))));
    return cr;
}

ecs_component_record_t* flecs_dont_fragment_match_first(
    const ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_id_t id)
{
    if (!ecs_id_is_wildcard(id)) {
        if (cr->flags & EcsIdDontFragment) {
            return cr;
        }

        return NULL;
    }

    if (!ECS_IS_PAIR(id)) {
        return NULL;
    }

    if (id == ecs_pair(EcsWildcard, EcsWildcard)) {
        cr = world->cr_non_fragmenting_head;
        if (cr && (!ECS_IS_PAIR(cr->id) || ecs_id_is_wildcard(cr->id))) {
            cr = flecs_dont_fragment_match_next(cr, id);
        }

        return cr;
    }

    if (ECS_PAIR_FIRST(id) == EcsWildcard) {
        if (!(cr->flags & EcsIdMatchDontFragment)) {
            return NULL;
        }
    } else if (!(cr->flags & (EcsIdDontFragment|EcsIdMatchDontFragment))) {
        return NULL;
    }

    return flecs_dont_fragment_match_next(cr, id);
}

ecs_component_record_t* flecs_dont_fragment_next(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_dont_fragment_iter_t *it)
{
    ecs_component_record_t *cr;
    while ((cr = it->cr)) {
        if (cr->sparse && flecs_sparse_has(cr->sparse, entity)) {
            bool wildcard = ecs_id_is_wildcard(cr->id);
            ecs_type_t tgts = wildcard ? flecs_component_get_targets(cr, entity)
                : (ecs_type_t){ .count = 1 };
            it->remaining = ECS_MIN(it->remaining, tgts.count) - 1;
            if (it->remaining >= 0) {
                ecs_assert(!wildcard || tgts.array != NULL,
                    ECS_INTERNAL_ERROR, NULL);
                return !wildcard ? cr : flecs_components_get(world, ecs_pair(
                    ECS_PAIR_FIRST(cr->id), tgts.array[it->remaining]));
            }
        }

        it->cr = cr->non_fragmenting.next;
        it->remaining = INT32_MAX;
    }

    return NULL;
}

ecs_hashmap_t* flecs_component_name_index_ensure(
    ecs_world_t *world,
    ecs_component_record_t *cr)
{
    ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_hashmap_t *map = cr->pair->name_index;
    if (!map) {
        map = cr->pair->name_index = flecs_name_index_new(&world->allocator);
    }

    return map;
}

ecs_hashmap_t* flecs_component_name_index_get(
    const ecs_world_t *world,
    ecs_component_record_t *cr)
{
    flecs_poly_assert(world, ecs_world_t);
    (void)world;
    return cr->pair->name_index;
}

const ecs_table_record_t* flecs_component_get_table(
    const ecs_component_record_t *cr,
    const ecs_table_t *table)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    return ecs_table_cache_get(&cr->cache, table);
}

void flecs_components_init(
    ecs_world_t *world)
{
    /* Cache often used id records on world */
    world->cr_wildcard = flecs_components_ensure(world, EcsWildcard);
    world->cr_wildcard_wildcard = flecs_components_ensure(world, 
        ecs_pair(EcsWildcard, EcsWildcard));
    world->cr_any = flecs_components_ensure(world, EcsAny);
    world->cr_isa_wildcard = flecs_components_ensure(world, 
        ecs_pair(EcsIsA, EcsWildcard));
}

void flecs_components_fini(
    ecs_world_t *world)
{
    /* Id records can recursively delete each other, so always delete the first
     * element of a bucket until the bucket is empty. */
    ecs_bucket_t *b = world->id_index_hi.buckets;
    int32_t i;
    for (i = 0; i < world->id_index_hi.bucket_count; i ++) {
        while (b[i].first) {
            flecs_component_release(world, (void*)(uintptr_t)b[i].first->value);
        }
    }

    for (i = 0; i < FLECS_HI_ID_RECORD_ID; i ++) {
        ecs_component_record_t *cr = world->id_index_lo[i];
        if (cr) {
            flecs_component_release(world, cr);
        }
    }

    ecs_assert(ecs_map_count(&world->id_index_hi) == 0, 
        ECS_INTERNAL_ERROR, NULL);

    ecs_map_fini(&world->id_index_hi);
    ecs_os_free(world->id_index_lo);
}

static ecs_flags32_t flecs_id_flags(
    ecs_world_t *world,
    ecs_id_t id)
{
    ecs_flags32_t cr_flags = flecs_component_get_flags(world, id);
    ecs_flags32_t extra_flags = 0;
    if (cr_flags & EcsIdOnInstantiateInherit) {
        extra_flags |= EcsIdHasOnAdd|EcsIdHasOnRemove;
    }

    return cr_flags|extra_flags;
}

ecs_flags32_t flecs_id_flags_get(
    ecs_world_t *world,
    ecs_id_t id)
{
    ecs_flags32_t result = flecs_id_flags(world, id);

    if (id != EcsAny) {
        result |= flecs_id_flags(world, EcsAny);
    }

    if (ECS_IS_PAIR(id)) {
        ecs_entity_t first = ECS_PAIR_FIRST(id);
        ecs_entity_t second = ECS_PAIR_SECOND(id);

        if (id != ecs_pair(first, EcsWildcard)) {
            result |= flecs_id_flags(world, ecs_pair(first, EcsWildcard));
        }

        if (id != ecs_pair(EcsWildcard, second)) {
            result |= flecs_id_flags(world, ecs_pair(EcsWildcard, second));
        }

        if (id != ecs_pair(EcsWildcard, EcsWildcard)) {
            result |= flecs_id_flags(world, ecs_pair(EcsWildcard, EcsWildcard));
        }

        if (first == EcsIsA) {
            result |= EcsIdHasOnAdd|EcsIdHasOnRemove;
        }
    } else if (id != EcsWildcard) {
        result |= flecs_id_flags(world, EcsWildcard);
    }

    return result;
}

void flecs_component_shrink(
    ecs_component_record_t *cr)
{
    ecs_map_reclaim(&cr->cache.index);

    if (cr->sparse) {
        flecs_sparse_shrink(cr->sparse);
    }

    ecs_pair_record_t *pr = cr->pair;
    if (pr) {
        if (pr->name_index) {
            ecs_map_reclaim(&pr->name_index->impl);
        }
    }
}

void flecs_component_delete_sparse(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_entity_t action)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->flags & EcsIdSparse, ECS_INTERNAL_ERROR, NULL);
    int32_t i, count = flecs_sparse_count(cr->sparse);
    if (!count) {
        return;
    }

    const ecs_type_info_t *ti = cr->type_info;
    const ecs_table_t *root = &world->store.root;
    if (action != EcsDelete && !ecs_id_is_wildcard(cr->id) &&
        !(ti && ti->hooks.on_remove) &&
        !flecs_dont_fragment_should_emit(world, root, cr, EcsOnRemove) &&
        !flecs_dont_fragment_should_emit(world, root, cr, EcsOnSet))
    {
        flecs_component_sparse_remove_all(world, cr);
        if (flecs_sparse_count(cr->sparse) == count) {
            flecs_sparse_clear(cr->sparse);
            return;
        }

        for (i = count - 1; i >= 0; i --) {
            flecs_sparse_remove(
                cr->sparse, 0, flecs_sparse_ids(cr->sparse)[i]);
        }

        return;
    }

    const uint64_t *entities = flecs_sparse_ids(cr->sparse);
    ecs_entity_t *to_delete = ecs_os_malloc_n(ecs_entity_t, count);
    ecs_os_memcpy_n(to_delete, entities, ecs_entity_t, count);

    for (i = 0; i < count; i ++) {
        if (action == EcsDelete) {
            ecs_delete(world, to_delete[i]);
        } else {
            ecs_remove_id(world, to_delete[i], cr->id);
        }
    }

    ecs_os_free(to_delete);
}

static void flecs_component_set_has_bases(
    ecs_component_record_t *cr,
    bool has_bases)
{
    if (has_bases) {
        cr->flags |= EcsIdHasBases;
    } else if (!(cr->flags & EcsIdMarkedForDelete)) {
        cr->flags &= ~EcsIdHasBases;
    }
}

void flecs_components_on_isa_change(
    ecs_world_t *world,
    const ecs_table_t *table,
    const ecs_entity_t *entities,
    int32_t count,
    bool has_bases)
{
    /* Changing the bases of a component invalidates the base ids registered for
     * existing tables, so only allow it while the component isn't in use.
     * Components that are being deleted are exempt, as their tables go too. */
    bool check_unused = 
        !(world->flags & (EcsWorldInit|EcsWorldFini|EcsWorldQuit)) &&
        !(table->flags & EcsTableMarkedForDelete);

    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_entity_t component = entities[i];
        ecs_record_t *r = flecs_entities_get(world, component);
        ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);
        if (!(r->row & EcsEntityIsId)) {
            continue; /* Entity isn't used as a component */
        }

        if (check_unused) {
            flecs_assert_relation_unused(world, component, EcsIsA);
        }

        ecs_component_record_t *cr = flecs_components_get(world, component);
        if (cr) {
            flecs_component_set_has_bases(cr, has_bases);
        }

        cr = flecs_components_get(world, ecs_pair(component, EcsWildcard));
        if (cr) {
            do {
                flecs_component_set_has_bases(cr, has_bases);
            } while ((cr = flecs_component_first_next(cr)));
        }
    }
}

ecs_component_record_t* flecs_component_first_next(
    ecs_component_record_t *cr)
{
    ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
    return cr->pair->first.next;
}

ecs_component_record_t* flecs_component_second_next(
    ecs_component_record_t *cr)
{
    ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
    return cr->pair->second.next;
}

ecs_component_record_t* flecs_component_trav_next(
    ecs_component_record_t *cr)
{
    ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
    return cr->pair->trav.next;
}

ecs_component_record_t* flecs_components_next(
    const ecs_world_t *world,
    ecs_components_iter_t *it)
{
    if (!it->hi) {
        while (it->lo < FLECS_HI_ID_RECORD_ID) {
            ecs_component_record_t *cur = world->id_index_lo[it->lo ++];
            if (cur) {
                return cur;
            }
        }

        it->hi = true;
        it->map_it = ecs_map_iter(&world->id_index_hi);
    }

    if (!ecs_map_next(&it->map_it)) {
        return NULL;
    }

    return ecs_map_ptr(&it->map_it);
}

bool flecs_component_iter(
    const ecs_component_record_t *cr,
    ecs_table_cache_iter_t *iter_out)
{
    return flecs_table_cache_iter(&cr->cache, iter_out, EcsTableEmpty|EcsTableNotEmpty);
}

const ecs_table_record_t* flecs_component_next(
    ecs_table_cache_iter_t *iter)
{
    const ecs_table_cache_elem_t *elem = flecs_table_cache_next(iter);
    return elem ? elem->tr : NULL;
}

ecs_id_t flecs_component_get_id(
    const ecs_component_record_t *cr)
{
    ecs_assert(cr != NULL, ECS_INVALID_PARAMETER, NULL);
    return cr->id;
}

int32_t flecs_component_get_childof_depth(
    const ecs_component_record_t *cr)
{
    ecs_assert(ECS_IS_PAIR(cr->id), ECS_INVALID_PARAMETER, NULL);
    ecs_assert(ECS_PAIR_FIRST(cr->id) == EcsChildOf, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(cr->pair != NULL, ECS_INVALID_PARAMETER, NULL);
    return cr->pair->depth;
}

void flecs_entities_update_childof_depth(
    ecs_world_t *world,
    const ecs_entity_t *entities,
    int32_t count,
    int32_t depth)
{
    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_entity_t tgt = entities[i];
        ecs_record_t *r = flecs_entities_get(world, tgt);
        ecs_assert(r != NULL, ECS_INTERNAL_ERROR, NULL);

        if (r->table->flags & EcsTableHasParent) {
            ecs_add_id(ecs_get_stage(world, 0), tgt,
                ecs_value_pair(EcsParentDepth, depth));
        }

        if (!(r->row & EcsEntityIsTraversable)) {
            continue;
        }

        ecs_component_record_t *tgt_cr = flecs_components_get(
            world, ecs_childof(tgt));
        if (tgt_cr) {
            flecs_component_update_childof_w_depth(world, tgt_cr, depth + 1);
        }
    }
}

void flecs_component_update_childof_w_depth(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    int32_t depth)
{
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_pair_record_t *pair = cr->pair;
    ecs_assert(pair != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(depth < (FLECS_DAG_DEPTH_MAX + 1), ECS_INVALID_OPERATION, 
        "possible cycle detected in ChildOf/Parent hierarchy");

    if (cr->flags & EcsIdMarkedForDelete) {
        return;
    }

    /* If depth changed, propagate downwards */
    if (depth != pair->depth) {
        pair->depth = depth;

        if (cr->flags & EcsIdOrderedChildren) {
            flecs_entities_update_childof_depth(world,
                ecs_vec_first(&pair->ordered_children),
                ecs_vec_count(&pair->ordered_children), depth);
            return;
        }

        /* If the component record doesn't have a children vector, iterate tables. */
        ecs_table_cache_iter_t it; flecs_component_iter(cr, &it);
        const ecs_table_record_t *tr;
        while ((tr = flecs_component_next(&it))) {
            ecs_table_t *table = tr->hdr.table;
            if (table->flags & EcsTableHasTraversable) {
                flecs_entities_update_childof_depth(world,
                    ecs_table_entities(table), ecs_table_count(table), depth);
            }
        }
    }
}

void flecs_component_update_childof_depth(
    ecs_world_t *world,
    ecs_component_record_t *cr,
    ecs_entity_t tgt,
    const ecs_record_t *tgt_r)
{
    ecs_assert(world != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(cr->pair != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(ECS_PAIR_SECOND(cr->id) == (uint32_t)tgt, 
        ECS_INTERNAL_ERROR, NULL);

    if (cr->flags & EcsIdMarkedForDelete) {
        return;
    }

    int32_t new_depth;
    if (tgt) {
        ecs_table_t *tgt_table = tgt_r->table;
        if (tgt_table->flags & EcsTableHasChildOf) {
            ecs_pair_record_t *tgt_childof_pr = flecs_table_get_childof_pr(
                world, tgt_table);
            new_depth = tgt_childof_pr->depth + 1;
        } else if (tgt_table->flags & EcsTableHasParent) {
            int32_t column = tgt_table->component_map[ecs_id(EcsParent)];
            ecs_assert(column > 0, ECS_INTERNAL_ERROR, NULL);

            EcsParent *data = tgt_table->data.columns[column - 1].data;
            ecs_entity_t parent = data[ECS_RECORD_TO_ROW(tgt_r->row)].value;
            ecs_component_record_t *cr_parent = flecs_components_get(world,
                ecs_childof(parent));
            ecs_assert(cr_parent != NULL, ECS_INTERNAL_ERROR, NULL);
            ecs_assert(cr_parent->pair != NULL, ECS_INTERNAL_ERROR, NULL);

            new_depth = cr_parent->pair->depth + 1;
        } else {
            new_depth = 1;
        }
    } else {
        new_depth = 0;
    }

    flecs_component_update_childof_w_depth(world, cr, new_depth);
}
