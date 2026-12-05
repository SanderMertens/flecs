#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"

static void flecs_script_for_slot_init(
    ecs_script_for_slot_t *slot)
{
    ecs_os_zeromem(slot);
    slot->scope_slot = -1;
    ecs_map_init(&slot->entries, NULL);
    ecs_map_init(&slot->keys, NULL);
}

static void flecs_script_for_slot_fini(
    ecs_script_for_slot_t *slot)
{
    ecs_map_iter_t it = ecs_map_iter(&slot->entries);
    while (ecs_map_next(&it)) {
        ecs_script_for_entry_t *entry = ecs_map_ptr(&it);
        ecs_vec_fini_t(NULL, &entry->producers, ecs_script_for_dep_t);
        ecs_vec_fini_t(NULL, &entry->components, ecs_script_for_component_t);
        ecs_os_free(entry);
    }
    ecs_map_fini(&slot->entries);
    ecs_map_fini(&slot->keys);
}

static void flecs_script_for_slots_fini(
    ecs_vec_t *for_slots)
{
    ecs_script_for_slot_t *slots = ecs_vec_first(for_slots);
    int32_t i, count = ecs_vec_count(for_slots);
    for (i = 0; i < count; i ++) {
        flecs_script_for_slot_fini(&slots[i]);
    }

    ecs_vec_fini_t(NULL, for_slots, ecs_script_for_slot_t);
}

static void flecs_script_for_slots_init(
    ecs_vec_t *for_slots,
    int32_t count)
{
    flecs_script_for_slots_fini(for_slots);
    ecs_vec_init_t(NULL, for_slots, ecs_script_for_slot_t, count);
    ecs_vec_set_count_t(NULL, for_slots, ecs_script_for_slot_t, count);
    ecs_script_for_slot_t *slots = ecs_vec_first(for_slots);
    int32_t i;
    for (i = 0; i < count; i ++) {
        flecs_script_for_slot_init(&slots[i]);
    }
}

void flecs_script_query_slots_clear(
    ecs_vec_t *query_slots)
{
    ecs_script_query_slot_t *slots = ecs_vec_first(query_slots);
    int32_t i, j, count = ecs_vec_count(query_slots);
    for (i = 0; i < count; i ++) {
        for (j = 0; j < 2; j ++) {
            ecs_entity_t observer = slots[i].observers[j];
            if (slots[i].world && observer &&
                ecs_is_alive(slots[i].world, observer))
            {
                ecs_delete(slots[i].world, observer);
            }

            slots[i].observers[j] = 0;
        }
    }
}

static void flecs_script_query_slots_init(
    ecs_vec_t *query_slots,
    int32_t count)
{
    flecs_script_query_slots_clear(query_slots);
    ecs_vec_set_count_t(NULL, query_slots, ecs_script_query_slot_t, count);
    if (count) {
        ecs_os_memset_n(ecs_vec_first(query_slots), 0,
            ecs_script_query_slot_t, count);
    }
}

void flecs_script_slots_reset(
    ecs_vec_t *slots,
    ecs_size_t size,
    int32_t count)
{
    ecs_vec_set_count(NULL, slots, size, count);
    if (count) {
        ecs_os_memset(ecs_vec_first(slots), 0, size * count);
    }
}

void flecs_script_state_init(
    ecs_script_state_t *state)
{
    ecs_vec_init_t(NULL, &state->symbol_slots, ecs_script_symbol_slot_t, 0);
    ecs_vec_init_t(NULL, &state->component_slots, ecs_script_component_slot_t, 0);
    ecs_vec_init_t(NULL, &state->scope_slots, int32_t, 0);
    ecs_vec_init_t(NULL, &state->for_slots, ecs_script_for_slot_t, 0);
    ecs_vec_init_t(NULL, &state->query_slots, ecs_script_query_slot_t, 0);
    ecs_vec_init_t(NULL, &state->computed, ecs_script_computed_t, 0);
    state->visit = 0;
    state->initialized = false;
}

void flecs_script_state_clear_computed(
    ecs_script_state_t *state)
{
    ecs_script_computed_t *slots = ecs_vec_first(&state->computed);
    for (int32_t i = 0; i < ecs_vec_count(&state->computed); i ++) {
        if (slots[i].ptr) {
            if (slots[i].ti && slots[i].ti->hooks.dtor) {
                flecs_type_info_dtor(slots[i].ptr, 1, slots[i].ti);
            }

            ecs_os_free(slots[i].ptr);
        }

        slots[i] = (ecs_script_computed_t){0};
    }
}

void flecs_script_state_fini(
    ecs_script_state_t *state)
{
    flecs_script_state_clear_computed(state);
    ecs_vec_fini_t(NULL, &state->computed, ecs_script_computed_t);
    ecs_vec_fini_t(NULL, &state->symbol_slots, ecs_script_symbol_slot_t);
    ecs_vec_fini_t(NULL, &state->component_slots, ecs_script_component_slot_t);
    ecs_vec_fini_t(NULL, &state->scope_slots, int32_t);
    flecs_script_for_slots_fini(&state->for_slots);
    flecs_script_query_slots_clear(&state->query_slots);
    ecs_vec_fini_t(NULL, &state->query_slots, ecs_script_query_slot_t);
}

void flecs_script_state_resize(
    ecs_script_state_t *state,
    const ecs_script_slot_counts_t *counts)
{
    flecs_script_state_clear_computed(state);
    flecs_script_slots_reset_t(&state->computed, ecs_script_computed_t,
        counts->computed_count);
    flecs_script_slots_reset_t(&state->scope_slots, int32_t,
        counts->scope_count);
    flecs_script_slots_reset_t(&state->component_slots,
        ecs_script_component_slot_t, counts->component_count);
    flecs_script_for_slots_init(&state->for_slots, counts->for_count);
    flecs_script_query_slots_init(&state->query_slots, counts->query_count);
}

ecs_entity_t flecs_script_state_component_src(
    const ecs_world_t *world,
    const ecs_script_state_t *state,
    const ecs_script_component_slot_t *slot)
{
    if (slot->entity_slot < 0 ||
        slot->entity_slot >= ecs_vec_count(&state->symbol_slots))
    {
        return 0;
    }

    ecs_entity_t entity = ecs_vec_get_t(&state->symbol_slots,
        ecs_script_symbol_slot_t, slot->entity_slot)->entity;
    return entity
        ? flecs_script_get_src(world, entity, slot->component)
        : 0;
}

int32_t flecs_script_state_next(
    ecs_script_state_t *state)
{
    if (state->visit == INT32_MAX) {
        flecs_script_slots_reset_t(&state->scope_slots, int32_t,
            ecs_vec_count(&state->scope_slots));
        state->visit = 0;
    }

    return ++ state->visit;
}

void flecs_script_state_mark(
    ecs_script_state_t *state,
    const ecs_script_region_t *region,
    int32_t visit)
{
    int32_t scope_count = ecs_vec_count(&state->scope_slots);
    int32_t *scopes = ecs_vec_first(&state->scope_slots);
    for (int32_t i = 0; i < region->scope_count; i ++) {
        int32_t slot = region->scope_first + i;
        if (slot >= 0 && slot < scope_count) {
            scopes[slot] = visit;
        }
    }
}

void flecs_script_for_slot_remove_key(
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity,
    uint64_t key)
{
    if (!key) {
        return;
    }

    ecs_map_val_t *cur = ecs_map_get(&slot->keys, key);
    if (cur && (ecs_entity_t)cur[0] == entity) {
        ecs_map_remove(&slot->keys, key);
    }
}

static bool flecs_script_for_dep_alive(
    const ecs_script_for_dep_t *dep,
    int32_t visit,
    uint64_t input,
    uint64_t internal)
{
    if (dep->visit == visit) {
        return true;
    }

    return input != UINT64_MAX &&
        !(dep->input & input) && !(dep->internal & internal);
}

static void flecs_script_for_slot_add_dep(
    ecs_script_for_slot_t *slot,
    const ecs_script_for_dep_t *dep)
{
    slot->input |= dep->input;
    slot->internal |= dep->internal;
    slot->visit = dep->visit;
}

static bool flecs_script_for_producers_purge(
    ecs_script_for_slot_t *slot,
    ecs_vec_t *producers,
    int32_t visit,
    uint64_t input,
    uint64_t internal)
{
    ecs_script_for_dep_t *deps = ecs_vec_first(producers);
    int32_t i, count = ecs_vec_count(producers);
    for (i = count - 1; i >= 0; i --) {
        if (!flecs_script_for_dep_alive(&deps[i], visit, input, internal)) {
            ecs_vec_remove_t(producers, ecs_script_for_dep_t, i);
        } else {
            slot->input |= deps[i].input;
            slot->internal |= deps[i].internal;
        }
    }

    return ecs_vec_count(producers) != 0;
}

static void flecs_script_for_components_purge(
    ecs_world_t *world,
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity,
    ecs_vec_t *components,
    int32_t visit,
    uint64_t input,
    uint64_t internal)
{
    ecs_script_for_component_t *elems = ecs_vec_first(components);
    int32_t c, i, count = ecs_vec_count(components);
    for (c = count - 1; c >= 0; c --) {
        if (flecs_script_for_dep_alive(&elems[c].dep, visit, input, internal)) {
            slot->input |= elems[c].dep.input;
            slot->internal |= elems[c].dep.internal;
            continue;
        }

        ecs_id_t component = elems[c].component;
        ecs_vec_remove_t(components, ecs_script_for_component_t, c);
        count --;

        for (i = 0; i < count; i ++) {
            if (elems[i].component == component) {
                break;
            }
        }

        if (i == count) {
            ecs_remove_id(world, entity, component);
        }
    }
}

void flecs_script_for_slot_purge(
    ecs_world_t *world,
    ecs_script_for_slot_t *slot,
    int32_t visit,
    uint64_t input,
    uint64_t internal)
{
    if (input != UINT64_MAX && slot->visit != visit &&
        !(slot->input & input) && !(slot->internal & internal))
    {
        return;
    }

    slot->input = 0;
    slot->internal = 0;

    ecs_map_iter_t it = ecs_map_iter(&slot->entries);
    while (ecs_map_next(&it)) {
        ecs_entity_t entity = ecs_map_key(&it);
        ecs_script_for_entry_t *entry = ecs_map_ptr(&it);
        bool alive = ecs_is_alive(world, entity);
        if (alive && flecs_script_for_producers_purge(
            slot, &entry->producers, visit, input, internal))
        {
            flecs_script_for_components_purge(world, slot, entity,
                &entry->components, visit, input, internal);
            continue;
        }

        if (alive) {
            ecs_delete(world, entity);
        }

        flecs_script_for_slot_remove_key(slot, entity, entry->key);
        ecs_vec_fini_t(NULL, &entry->producers, ecs_script_for_dep_t);
        ecs_vec_fini_t(NULL, &entry->components, ecs_script_for_component_t);
        ecs_map_remove_free(&slot->entries, entity);
        slot->cache_entity = 0;
        slot->cache_entry = NULL;
    }
}

void flecs_script_for_slot_clear(
    ecs_world_t *world,
    ecs_script_for_slot_t *slot)
{
    flecs_script_for_slot_purge(world, slot, -1, UINT64_MAX, UINT64_MAX);
}

uint64_t flecs_script_for_key(
    uint64_t outer,
    uint64_t value)
{
    uint64_t data[2] = { outer, value };
    uint64_t result = flecs_hash(data, ECS_SIZEOF(data));
    return result ? result : 1;
}

ecs_entity_t flecs_script_for_slot_find(
    ecs_world_t *world,
    ecs_script_for_slot_t *slot,
    uint64_t *key,
    ecs_entity_t parent,
    int32_t visit)
{
    ecs_map_val_t *cur;
    while ((cur = ecs_map_get(&slot->keys, *key))) {
        ecs_entity_t entity = (ecs_entity_t)cur[0];
        ecs_script_for_entry_t *entry = ecs_map_get_deref(
            &slot->entries, ecs_script_for_entry_t, entity);
        if (entry && entry->visit == visit) {
            *key = flecs_script_for_key(*key, 0);
            continue;
        }

        if (ecs_is_alive(world, entity) &&
            ecs_get_target(world, entity, EcsChildOf, 0) == parent)
        {
            return entity;
        }

        return 0;
    }

    return 0;
}

static void flecs_script_for_producer_set(
    ecs_vec_t *producers,
    const ecs_script_for_dep_t *producer)
{
    ecs_script_for_dep_t *deps = ecs_vec_first(producers);
    int32_t i, count = ecs_vec_count(producers);
    for (i = 0; i < count; i ++) {
        if (deps[i].node == producer->node) {
            deps[i] = *producer;
            return;
        }
    }

    ecs_vec_append_t(NULL, producers, ecs_script_for_dep_t)[0] = *producer;
}

bool flecs_script_for_slot_track(
    ecs_world_t *world,
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity,
    uint64_t key,
    const ecs_script_for_dep_t *producer)
{
    if (!key && !ecs_get_name(world, entity)) {
        return false;
    }

    ecs_script_for_entry_t *entry = ecs_map_ensure_alloc_t(
        &slot->entries, ecs_script_for_entry_t, entity);
    ecs_vec_init_if_t(&entry->producers, ecs_script_for_dep_t);
    ecs_vec_init_if_t(&entry->components, ecs_script_for_component_t);
    entry->visit = producer->visit;
    flecs_script_for_producer_set(&entry->producers, producer);
    flecs_script_for_slot_add_dep(slot, producer);
    if (key && entry->key != key) {
        flecs_script_for_slot_remove_key(slot, entity, entry->key);
        entry->key = key;
        ecs_map_ensure(&slot->keys, key)[0] = (ecs_map_val_t)entity;
    }

    slot->cache_entity = entity;
    slot->cache_entry = entry;
    return true;
}

static ecs_script_for_entry_t* flecs_script_for_slot_entry(
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity)
{
    if (slot->cache_entity == entity) {
        return slot->cache_entry;
    }

    ecs_script_for_entry_t *entry = ecs_map_get_deref(
        &slot->entries, ecs_script_for_entry_t, entity);
    if (entry) {
        slot->cache_entity = entity;
        slot->cache_entry = entry;
    }

    return entry;
}

static ecs_script_for_component_t* flecs_script_for_entry_component(
    ecs_script_for_entry_t *entry,
    ecs_id_t component,
    const void *node)
{
    ecs_script_for_component_t *components = ecs_vec_first(&entry->components);
    int32_t i, count = ecs_vec_count(&entry->components);
    for (i = 0; i < count; i ++) {
        if (components[i].component == component &&
            components[i].dep.node == node)
        {
            return &components[i];
        }
    }

    return NULL;
}

void flecs_script_for_slot_track_component(
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity,
    ecs_id_t component,
    const ecs_script_for_dep_t *dep)
{
    ecs_script_for_entry_t *entry = flecs_script_for_slot_entry(slot, entity);
    if (!entry) {
        return;
    }

    ecs_script_for_component_t *elem = flecs_script_for_entry_component(
        entry, component, dep->node);
    if (!elem) {
        elem = ecs_vec_append_t(
            NULL, &entry->components, ecs_script_for_component_t);
        elem->component = component;
    }

    elem->dep = *dep;
    flecs_script_for_slot_add_dep(slot, dep);
}

bool flecs_script_for_slot_tracked(
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity)
{
    return flecs_script_for_slot_entry(slot, entity) != NULL;
}

bool flecs_script_for_slot_retain_component(
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity,
    ecs_id_t component,
    const void *node,
    int32_t visit)
{
    ecs_script_for_entry_t *entry = flecs_script_for_slot_entry(slot, entity);
    if (!entry) {
        return false;
    }

    ecs_script_for_component_t *elem = flecs_script_for_entry_component(
        entry, component, node);
    if (!elem) {
        return false;
    }

    elem->dep.visit = visit;
    slot->visit = visit;
    return true;
}

bool flecs_script_for_slot_sync_components(
    const ecs_world_t *world,
    ecs_script_for_slot_t *slot,
    ecs_entity_t entity)
{
    ecs_script_for_entry_t *entry = flecs_script_for_slot_entry(slot, entity);
    if (!entry) {
        return false;
    }

    bool removed = false;
    ecs_script_for_component_t *components = ecs_vec_first(&entry->components);
    int32_t i, count = ecs_vec_count(&entry->components);
    for (i = count - 1; i >= 0; i --) {
        if (!ecs_owns_id(world, entity, components[i].component)) {
            ecs_vec_remove_t(&entry->components, ecs_script_for_component_t, i);
            removed = true;
        }
    }

    return removed;
}

#endif
