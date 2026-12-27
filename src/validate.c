/**
 * @file validate.c
 * @brief Validation of operations against world invariants.
 */

#include "private_api.h"
#include "addons/meta/type_support/type_support.h"

char* flecs_invalid(
    const ecs_world_t *world,
    const char *fmt,
    ...)
{
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    va_list args;
    va_start(args, fmt);
    for (const char *ch = fmt; *ch; ch ++) {
        if (ch[0] != '%' || !ch[1]) {
            ecs_strbuf_appendch(&buf, *ch);
        } else if (*(++ ch) == 's') {
            const char *str = va_arg(args, const char*);
            ecs_strbuf_appendstr(&buf, str ? str : "(null)");
        } else if (*ch == 'd') {
            ecs_strbuf_appendint(&buf, va_arg(args, int));
        } else if (*ch == 'I') {
            ecs_id_str_buf(world, va_arg(args, ecs_id_t), &buf);
        } else {
            ecs_strbuf_appendch(&buf, *ch);
        }
    }
    va_end(args);
    return ecs_strbuf_get(&buf);
}

const char* flecs_id_invalid_reason(
    const ecs_world_t *world,
    ecs_id_t id)
{
    if (!id) {
        return "components cannot be 0 (is the component registered?)";
    }

    if (ecs_id_is_wildcard(id)) {
        return "cannot add wildcards";
    }

    if (ECS_IS_VALUE_PAIR(id) || ECS_HAS_ID_FLAG(id, PAIR)) {
        if (!ECS_PAIR_FIRST(id)) {
            return "invalid pair: first element is 0 (is the relationship registered?)";
        }

        if (!ECS_IS_VALUE_PAIR(id) && !ECS_PAIR_SECOND(id)) {
            return "invalid pair: second element is 0";
        }
    } else if (id & ECS_ID_FLAGS_MASK) {
        if (!ecs_is_valid(world, id & ECS_COMPONENT_MASK)) {
            return "id contains an entity that is not valid";
        }
    }

    return NULL;
}

bool flecs_entity_is_builtin(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    return entity == EcsFlecs || entity == EcsFlecsCore ||
        (ecs_get_table(world, entity)->flags & EcsTableHasBuiltins);
}

char* flecs_validate_entity(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    const char *reason = NULL;
    if (!world) {
        return ecs_os_strdup("world cannot be NULL");
    } else if (!entity) {
        reason = "entity id cannot be 0";
    } else if (entity & ECS_PAIR) {
        reason = "cannot use a pair as an entity";
    } else if (entity & ECS_ID_FLAGS_MASK) {
        reason = "entity id contains flag bits (TOGGLE or AUTO_OVERRIDE)";
    } else if (entity & ~(ECS_ENTITY_MASK | ECS_GENERATION_MASK)) {
        reason = "entity id is not a valid bit pattern for an entity";
    } else if (!ecs_is_alive(world, entity)) {
        reason = "entity is not alive";
    }

    return reason ? flecs_invalid(world, "invalid entity '%I': %s",
        entity, reason) : NULL;
}

char* flecs_validate_args(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id,
    bool allow_wildcard)
{
    char *err = flecs_validate_entity(world, entity);
    if (err || (allow_wildcard && id && ecs_id_is_wildcard(id))) {
        return err;
    }

    const char *reason = flecs_id_invalid_reason(world, id);
    return reason ? flecs_invalid(world, "invalid component '%I': %s",
        id, reason) : NULL;
}

char* flecs_validate_constraints(
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_entity_t rel = id & ECS_COMPONENT_MASK, tgt = 0;
    if (ECS_IS_PAIR(id)) {
        rel = ecs_pair_first(world, id);
        tgt = ECS_IS_VALUE_PAIR(id) ? 0 : ecs_pair_second(world, id);
    }

    if (!rel || rel == EcsFlag || !ecs_is_alive(world, rel)) {
        return NULL;
    }

#ifdef FLECS_CONSTRAINT_TRAITS
    const char *reason = NULL;
    if (!ECS_IS_PAIR(id)) {
        if (ecs_has_id(world, rel, EcsRelationship)) {
            reason = "has the Relationship trait and must be used in a pair";
        } else if (ecs_has_id(world, rel, EcsTarget)) {
            reason = "has the Target trait and must be used as pair target";
        }
    } else if (ecs_has_id(world, rel, EcsTarget)) {
        reason = "has the Target trait and cannot be used as relationship";
    } else if (tgt && ecs_has_id(world, tgt, EcsRelationship) &&
        !ecs_id_is_wildcard(rel) && !ecs_has_id(world, rel, EcsTrait))
    {
        rel = tgt;
        reason = "has the Relationship trait and cannot be used as target";
    } else if (tgt && rel == EcsIsA && ecs_has_id(world, tgt, EcsFinal)) {
        rel = tgt;
        reason = "has the Final trait and cannot be inherited from";
    } else {
        reason = flecs_target_kind_invalid_reason(world, rel, id);
    }

    if (reason) {
        return flecs_invalid(world, "invalid component '%I': '%I' %s",
            id, rel, reason);
    }

    ecs_entity_t oneof = tgt && !ecs_id_is_wildcard(tgt)
        ? flecs_get_oneof(world, rel) : 0;
    if (oneof && !ecs_has_pair(world, tgt, EcsChildOf, oneof)) {
        return flecs_invalid(world, "invalid component '%I': '%I' has the "
            "OneOf trait and '%I' is not a child of '%I'",
                id, rel, tgt, oneof);
    }
#else
    (void)tgt;
#endif

    return NULL;
}

char* flecs_validate_inherit(
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_entity_t tgt = ECS_HAS_RELATION(id, EcsIsA)
        ? ecs_pair_second(world, id) : 0;
    if (!tgt || ecs_id_is_wildcard(tgt) ||
        ecs_has_id(world, tgt, EcsInheritable) ||
        ecs_has_pair(world, tgt, EcsIsA, EcsWildcard) ||
        !flecs_component_is_trait_locked(
            ECS_CONST_CAST(ecs_world_t*, world), tgt))
    {
        return NULL;
    }

    return flecs_invalid(world, "invalid component '%I': '%I' is already "
        "queried for (add the Inheritable trait before creating queries)",
            id, tgt);
}

char* flecs_validate_hooks(
    const ecs_world_t *world,
    const ecs_type_info_t *ti,
    ecs_flags32_t illegal)
{
    illegal = flecs_hooks_illegal(ti, illegal);
    if (!illegal) {
        return NULL;
    }

    const char *op = "moved";
    if (illegal & ECS_TYPE_HOOK_CTOR_ILLEGAL) {
        op = "constructed";
    } else if (illegal & ECS_TYPE_HOOK_DTOR_ILLEGAL) {
        op = "destructed";
    } else if (illegal &
        (ECS_TYPE_HOOK_COPY_ILLEGAL|ECS_TYPE_HOOK_COPY_CTOR_ILLEGAL))
    {
        op = "copied";
    } else if (illegal &
        (ECS_TYPE_HOOK_CMP_ILLEGAL|ECS_TYPE_HOOK_EQUALS_ILLEGAL))
    {
        op = "compared";
    }

    return world
        ? flecs_invalid(world, "values of type '%I' cannot be %s",
            ti->component, op)
        : flecs_invalid(world, "values of type '%s' cannot be %s",
            ti->name, op);
}

char* flecs_validate_clone_value(
    const ecs_world_t *world,
    const ecs_type_info_t *ti)
{
    /* Without a copy hook values are copied with memcpy, which for a type with
     * a destructor results in two values that own the same resources. */
    return (ti->hooks.dtor && !ti->hooks.copy) ? flecs_invalid(world,
        "values of type '%I' cannot be cloned: type has a destructor but no "
        "copy hook", ti->component) : NULL;
}

char* flecs_validate_value(
    const ecs_world_t *world,
    ecs_id_t id,
    const ecs_type_info_t *ti)
{
    return ti ? NULL : flecs_invalid(world,
        "'%I' is not a component with a value", id);
}

char* flecs_validate_size(
    const ecs_world_t *world,
    ecs_id_t id,
    const ecs_type_info_t *ti,
    ecs_size_t size)
{
    char *err = flecs_validate_value(world, id, ti);
    return err || size == ti->size ? err : flecs_invalid(world,
        "invalid size %d for component '%I' (expected %d)",
            size, id, ti->size);
}

char* flecs_validate_ref(
    const ecs_world_t *world,
    const ecs_ref_t *ref,
    ecs_id_t id)
{
    if (!world) {
        return ecs_os_strdup("world cannot be NULL");
    } else if (!ref || !ref->entity || !id) {
        return ecs_os_strdup("ref not initialized");
    }
#ifdef FLECS_DEBUG
    if (id != ref->id) {
        return ecs_os_strdup("id does not match ref");
    }
#endif
    return NULL;
}

char* flecs_validate_trait(
    const ecs_world_t *world,
    ecs_entity_t component,
    ecs_entity_t trait)
{
#ifdef FLECS_CONSTRAINT_TRAITS
    if (trait == EcsFinal && flecs_components_get(world, ecs_isa(component))) {
        return flecs_invalid(world, "cannot change trait '%I' for '%I': "
            "already inherited from", trait, component);
    }
#endif
    if (flecs_component_is_trait_locked(
        ECS_CONST_CAST(ecs_world_t*, world), component))
    {
        return flecs_invalid(world, "cannot change trait '%I' for '%I': "
            "already queried for (apply traits before creating queries)",
                trait, component);
    }

    return NULL;
}

char* flecs_validate_rename(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    world = ecs_get_world(world);
    char *err = flecs_validate_entity(world, entity);
    if (!err && !(world->flags & (EcsWorldInit|EcsWorldFini)) &&
        flecs_entity_is_builtin(world, entity))
    {
        err = flecs_invalid(world, "cannot rename or move builtin entity "
            "'%I'", entity);
    }

    return err;
}

char* flecs_validate_layout(
    const ecs_world_t *world,
    ecs_entity_t component,
    const EcsComponent *c)
{
    return !c->size != !c->alignment
        ? flecs_invalid(world, "invalid size/alignment (%d/%d) for "
            "component '%I'", c->size, c->alignment, component)
        : flecs_component_layout_locked(world, component, c)
        ? flecs_invalid(world, "cannot change size of component '%I' while "
            "in use", component) : NULL;
}

static const ecs_type_info_t* flecs_validate_type_info(
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_entity_t e = ECS_IS_PAIR(id) ? ecs_pair_first(world, id) : id;
    return e && ecs_is_alive(world, e) ? ecs_get_type_info(world, id) : NULL;
}

static char* flecs_validate_component(
    const ecs_world_t *world,
    ecs_id_t id,
    ecs_component_record_t **cr_out)
{
    const char *reason = flecs_id_invalid_reason(world, id);
    if (reason) {
        return flecs_invalid(world, "invalid component '%I': %s", id, reason);
    }

    *cr_out = flecs_components_get(world, id);
    if (*cr_out) {
        return NULL;
    }

    char *err = flecs_validate_constraints(world, id);
    return err ? err : flecs_validate_inherit(world, id);
}

char* flecs_validate_id(
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_component_record_t *cr;
    return flecs_validate_component(ecs_get_world(world), id, &cr);
}

char* flecs_validate_type_ops(
    const ecs_world_t *world,
    ecs_id_t id,
    ecs_flags32_t illegal)
{
    const ecs_type_info_t *ti = flecs_validate_type_info(world, id);
    if (!ti) {
        return flecs_invalid(world, "'%I' is not a type", id);
    }

    return flecs_validate_hooks(world, ti, illegal);
}

char* flecs_validate_get(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id)
{
    char *err = flecs_validate_args(world, entity, id, false);
    if (!err) {
        err = flecs_validate_value(
            world, id, flecs_validate_type_info(world, id));
    }

    if (!err && !ecs_has_id(world, entity, id)) {
        err = flecs_invalid(world, "entity '%I' does not have component '%I'",
            entity, id);
    }

    return err;
}

bool flecs_id_creates_cycle(
    const ecs_world_t *world,
    ecs_entity_t e,
    ecs_id_t id)
{
    if (!ECS_IS_PAIR(id) || ECS_IS_VALUE_PAIR(id)) {
        return false;
    }

    ecs_entity_t rel = ecs_pair_first(world, id);
    ecs_entity_t tgt = ecs_pair_second(world, id);
    if (!rel || !tgt) {
        return false;
    }

    if (rel != EcsChildOf) {
        return ecs_has_id(world, rel, EcsTraversable) && (tgt == e ||
            ecs_get_target_for_id(world, tgt, rel, ecs_pair(rel, e)) ||
            (rel == EcsIsA && flecs_id_creates_cycle(world, tgt, ecs_childof(e))));
    }

    for (int32_t depth = 0; tgt; tgt = ecs_get_parent(world, tgt)) {
        if (tgt == e || ++depth > FLECS_DAG_DEPTH_MAX) {
            return true;
        }
    }

    return false;
}

char* flecs_validate_add(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id)
{
    world = ecs_get_world(world);
    ecs_component_record_t *cr = NULL;
    char *err = flecs_validate_entity(world, entity);
    if (err || (err = flecs_validate_component(world, id, &cr))) {
        return err;
    }

    if ((id == ecs_id(EcsParent) || (ECS_HAS_RELATION(id, EcsChildOf) &&
        ECS_PAIR_SECOND(id) != (uint32_t)ecs_get_parent(world, entity))) &&
        (err = flecs_validate_rename(world, entity)))
    {
        return err;
    }

    ecs_entity_t tgt = ECS_PAIR_SECOND(id);
    if (((ECS_HAS_RELATION(id, EcsOnDelete) ||
        ECS_HAS_RELATION(id, EcsOnDeleteTarget)) &&
            (tgt < EcsRemove || tgt > EcsPanic))
#ifdef FLECS_PREFAB
        || (ECS_HAS_RELATION(id, EcsOnInstantiate) &&
            (tgt < EcsCopy || tgt > EcsDontInherit))
#endif
        )
    {
        return flecs_invalid(world, "invalid trait '%I': unsupported target",
            id);
    }

    if ((flecs_component_get_flags(world, id) & EcsIdSingleton) &&
        (uint32_t)entity != (uint32_t)(ECS_IS_PAIR(id) ? ECS_PAIR_FIRST(id) : id))
    {
        return flecs_invalid(world, "cannot add singleton component '%I' to "
            "'%I': singleton must be added to itself", id, entity);
    }

    if ((!cr || (cr->flags & EcsIdTraversable)) &&
        flecs_id_creates_cycle(world, entity, id))
    {
        return flecs_invalid(world, "cannot add '%I' to '%I': cycle detected",
            id, entity);
    }

#ifdef FLECS_META
    if (id == ecs_id(EcsType) && !flecs_validate_type_info(world, entity)) {
        return flecs_invalid(world, "cannot add '%I' to '%I': entity is not "
            "a component", id, entity);
    }

    /* The EcsEnum OnSet hook adds the Exclusive and PairIsTag traits */
    if (id == ecs_id(EcsEnum) && !(ecs_owns_id(world, entity, EcsExclusive) &&
        ecs_owns_id(world, entity, EcsPairIsTag)) &&
        (ecs_id_in_use(world, entity) ||
            ecs_id_in_use(world, ecs_pair(entity, EcsWildcard))))
    {
        return flecs_invalid(world, "cannot add '%I' to '%I': component is "
            "already in use", id, entity);
    }
#endif

    const ecs_type_info_t *ti = cr ? cr->type_info
        : flecs_validate_type_info(world, id);
    if (ti && (ti->hooks.flags & ECS_TYPE_HOOK_CTOR_ILLEGAL) &&
        !ecs_owns_id(world, entity, id))
    {
        return flecs_validate_hooks(world, ti, ECS_TYPE_HOOK_CTOR_ILLEGAL);
    }

    return NULL;
}

char* flecs_validate_remove(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id)
{
    world = ecs_get_world(world);
    char *err = flecs_validate_args(world, entity, id, true);
    if (err || !ecs_owns_id(world, entity, id)) {
        return err;
    }

    if (flecs_entity_is_builtin(world, entity) &&
        !(world->flags & EcsWorldQuit))
    {
        return flecs_invalid(world, "cannot remove '%I' from builtin entity "
            "'%I'", id, entity);
    }

#ifdef FLECS_META
    if (ecs_id_match(ecs_id(EcsComponent), id) &&
        ecs_has(world, entity, EcsType))
    {
        return flecs_invalid(world, "cannot remove '%I' from '%I': component "
            "has reflection data", id, entity);
    }
#endif

    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_childof(entity));
    if (ecs_id_match(EcsOrderedChildren, id) && cr &&
        flecs_component_has_non_fragmenting_childof(cr))
    {
        return flecs_invalid(world, "cannot remove OrderedChildren from "
            "'%I': entity has children with the Parent component", entity);
    }

    const ecs_type_info_t *ti = ecs_id_is_wildcard(id)
        ? NULL : ecs_get_type_info(world, id);
    return ti ? flecs_validate_hooks(world, ti, ECS_TYPE_HOOK_DTOR_ILLEGAL)
        : NULL;
}

bool flecs_validate_set_value_checked(
    ecs_id_t id)
{
    return id == ecs_id(EcsParent) || id == ecs_id(EcsComponent)
#ifdef FLECS_META
        || id == ecs_id(EcsMember) || id == ecs_id(EcsStruct)
        || id == ecs_id(EcsType) || id == ecs_id(EcsEnum)
#endif
        ;
}

char* flecs_validate_set(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id,
    const void *value)
{
    char *err = flecs_validate_add(world, entity, id);
    if (err || (err = flecs_validate_value(
        world, id, flecs_validate_type_info(world, id))))
    {
        return err;
    }

    if (value && id == ecs_id(EcsParent)) {
        ecs_entity_t parent = ((const EcsParent*)value)->value;
        if ((err = flecs_validate_entity(world, parent)) ||
            (err = flecs_validate_add(world, entity, ecs_childof(parent))) ||
            parent == ecs_get_parent(world, entity))
        {
            return err;
        }

        ecs_id_t owner = 0;
#ifdef FLECS_SCRIPT
        ecs_entity_t script = ecs_get_target(
            world, entity, ecs_id(EcsScript), 0);
        owner = script ? ecs_pair_t(EcsScript, script) : 0;
#endif
        return flecs_validate_children(world, parent, owner);
    }

    if (value && id == ecs_id(EcsComponent)) {
        return flecs_validate_layout(world, entity, value);
    }

#ifdef FLECS_META
    if (value && id == ecs_id(EcsMember) && ((const EcsMember*)value)->type) {
        ecs_entity_t type = ((const EcsMember*)value)->type;
        return (err = flecs_validate_entity(world, type)) ||
            !flecs_meta_detect_cycles(ECS_CONST_CAST(ecs_world_t*, world),
                &(ecs_member_t){ .type = type }, 1, ecs_get_parent(world, entity))
            ? err : flecs_invalid(world, "cannot set '%I' of '%I': struct "
                "cannot contain itself", id, entity);
    }

    if (value && id == ecs_id(EcsEnum) && ((const EcsEnum*)value)->underlying_type) {
        return flecs_validate_entity(world, ((const EcsEnum*)value)->underlying_type);
    }

    if (value && id == ecs_id(EcsStruct)) {
        const ecs_vec_t *members = &((const EcsStruct*)value)->members;
        for (int32_t i = 0; i < ecs_vec_count(members); i ++) {
            const ecs_member_t *m = ecs_vec_get_t(members, ecs_member_t, i);
            const char *reason = !m->name ? "does not have a name"
                : !m->type ? "does not have a type"
                : m->type == entity ? "has the struct itself as type"
                : !ecs_is_valid(world, m->type) ? "has a type that is not alive"
                : NULL;
            if (reason) {
                return flecs_invalid(world, "cannot set '%I' of '%I': member "
                    "'%s' (index %d) %s", id, entity, m->name, i, reason);
            }
        }
    }

    if (value && id == ecs_id(EcsType)) {
        ecs_entity_t kinds[] = { ecs_id(EcsPrimitive), ecs_id(EcsBitmask),
            ecs_id(EcsEnum), ecs_id(EcsStruct), ecs_id(EcsArray),
            ecs_id(EcsVector), ecs_id(EcsOpaque), ecs_id(EcsMap), 0 };
        uint32_t kind = (uint32_t)((const EcsType*)value)->kind;
        return kind <= EcsTypeKindLast &&
            (!kinds[kind] || ecs_has_id(world, entity, kinds[kind]))
            ? NULL : flecs_invalid(world, "cannot set '%I' of '%I': type kind "
                "does not match reflection data", id, entity);
    }
#endif

    if (id == ecs_pair(ecs_id(EcsIdentifier), EcsName)) {
        return flecs_validate_rename(world, entity);
    }

    return NULL;
}

char* flecs_validate_children(
    const ecs_world_t *world,
    ecs_entity_t parent,
    ecs_id_t owner)
{
    world = ecs_get_world(world);
    if ((world->flags & EcsWorldFini) || !ecs_is_alive(world, parent) ||
        !(ecs_get_table(world, parent)->flags & EcsTableIsPrefab))
    {
        return NULL;
    }

    /* Cleaning up the owner deletes its children, but not the prefab */
    if (owner && !ecs_owns_id(world, parent, owner)) {
        return flecs_invalid(world, "cannot add child to prefab '%I': prefab "
            "is not owned by '%I'", parent, owner);
    }

    for (ecs_entity_t p = parent; p; p = ecs_get_parent(world, p)) {
        const EcsTreeSpawner *ts = ecs_get(world, p, EcsTreeSpawner);
        if (ts && ecs_vec_count(&ts->data[0].children)) {
            return flecs_invalid(world, "cannot change children of prefab "
                "'%I' after it has been instantiated", p);
        }
    }

    return NULL;
}

char* flecs_validate_delete(
    const ecs_world_t *world,
    ecs_entity_t entity)
{
    world = ecs_get_world(world);
    if (!entity || !ecs_is_alive(world, entity)) {
        return entity ? NULL : flecs_validate_entity(world, entity);
    }

    const char *reason = NULL;
    if (ecs_has_pair(world, entity, EcsOnDelete, EcsPanic)) {
        reason = "entity has the (OnDelete, Panic) trait";
    } else if (flecs_entity_is_builtin(world, entity)) {
        reason = "entity is builtin";
    }

    ecs_component_record_t *cr = flecs_components_get(
        world, ecs_pair(EcsWildcard, entity));
    while (!reason && cr && (cr = flecs_component_second_next(cr))) {
        if ((cr->flags & EcsIdOnDeleteTargetPanic) &&
            flecs_table_cache_count(&cr->cache))
        {
            reason = "entity is used as target of a relationship with the "
                "(OnDeleteTarget, Panic) trait";
        }
    }

    return reason ? flecs_invalid(world, "cannot delete '%I': %s",
        entity, reason) : NULL;
}

char* flecs_validate_toggle(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t id)
{
    world = ecs_get_world(world);
    char *err = flecs_validate_args(world, entity, id, false);
    if (!err && !(flecs_component_get_flags(world, id) & EcsIdCanToggle)) {
        err = flecs_invalid(world, "cannot toggle '%I': component does not "
            "have the CanToggle trait", id);
    }

    return err;
}

#ifdef FLECS_META
char* flecs_validate_redefine(
    const ecs_world_t *world,
    ecs_entity_t type)
{
    const ecs_type_info_t *ti = flecs_validate_type_info(world, type);
    const EcsType *t = ti ? ecs_get(world, type, EcsType) : NULL;
    /* A type without type info is redefined by giving it a non-empty layout */
    return (t && !t->existing && flecs_component_in_use(world, type, ti)) ||
        (!ti && flecs_component_layout_locked(
            world, type, &(EcsComponent){1, 1}))
        ? flecs_invalid(world, "cannot redefine type '%I' while in use", type)
        : NULL;
}
#endif
