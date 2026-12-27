/**
 * @file commands.c
 * @brief Command queue implementation.
 */

#include "private_api.h"

static ecs_cmd_t* flecs_cmd_new(
    ecs_stage_t *stage,
    ecs_cmd_kind_t kind,
    ecs_entity_t entity,
    ecs_id_t id)
{
    ecs_cmd_t *cmd = ecs_vec_append_t(&stage->allocator, &stage->cmd->queue, 
        ecs_cmd_t);
    cmd->kind = kind;
    cmd->prev_for_entity = -1;
    cmd->id = id;
    cmd->entity = entity;
    cmd->is._1.value = NULL;
    cmd->is._1.ti = NULL;
    cmd->system = stage->system;
    return cmd;
}

static void* flecs_cmd_new_w_value(
    ecs_stage_t *stage,
    ecs_cmd_kind_t kind,
    ecs_entity_t entity,
    ecs_id_t id,
    const ecs_type_info_t *ti)
{
    ecs_cmd_t *cmd = flecs_cmd_new(stage, kind, entity, id);
    if (ti->hooks.dtor) {
        flecs_type_info_claim(cmd->is._1.ti = ti);
    }

    cmd->is._1.size = ti->size;
    return cmd->is._1.value = flecs_stack_alloc(
        &stage->cmd->stack, ti->size, ti->alignment);
}

static void flecs_cmd_value_free(
    ecs_cmd_t *cmd)
{
    flecs_stack_free(cmd->is._1.value, cmd->is._1.size);
    cmd->is._1.value = NULL;
    if (cmd->is._1.ti) {
        flecs_type_info_release(cmd->is._1.ti);
    }
}

static ecs_cmd_entry_t* flecs_cmd_entry_get(
    const ecs_commands_t *commands,
    ecs_entity_t entity)
{
    ecs_cmd_entry_t *entry = flecs_sparse_get_t(
        &commands->entries, ecs_cmd_entry_t, entity);
    if (!entry || entry->last >= commands->indexed) {
        return NULL;
    }

    const ecs_cmd_t *cmds = ecs_vec_first_t(&commands->queue, ecs_cmd_t);
    return cmds[entry->last].entity == entity ? entry : NULL;
}

static uint64_t flecs_cmd_id_mask(
    const ecs_cmd_t *cmd)
{
    switch(cmd->kind) {
    case EcsCmdRemove:
        if (ecs_id_is_wildcard(cmd->id)) {
            return UINT64_MAX;
        }
        return 1llu << (cmd->id & 63);
    case EcsCmdSet:
    case EcsCmdEnsure:
    case EcsCmdEmplace:
        return 1llu << (cmd->id & 63);
    case EcsCmdClone:
    case EcsCmdClear:
    case EcsCmdDelete:
        return UINT64_MAX;
    case EcsCmdBulkNew:
    case EcsCmdAdd:
    case EcsCmdModified:
    case EcsCmdPath:
    case EcsCmdOnDeleteAction:
    case EcsCmdEnable:
    case EcsCmdDisable:
    case EcsCmdEvent:
    case EcsCmdScriptUpdate:
    case EcsCmdSkip:
        break;
    }

    return 0;
}

static void flecs_commands_index(
    ecs_commands_t *commands)
{
    ecs_cmd_t *cmds = ecs_vec_first_t(&commands->queue, ecs_cmd_t);
    int32_t count = ecs_vec_count(&commands->queue);
    for (; commands->indexed < count; commands->indexed ++) {
        ecs_cmd_t *cmd = &cmds[commands->indexed];
        if (cmd->kind == EcsCmdOnDeleteAction) {
            cmd->prev_for_entity = commands->last_on_delete;
            commands->last_on_delete = commands->indexed;
            continue;
        }

        uint64_t mask = flecs_cmd_id_mask(cmd);
        if (!mask) {
            continue;
        }

        ecs_cmd_entry_t *entry = flecs_cmd_entry_get(commands, cmd->entity);
        if (entry) {
            cmd->prev_for_entity = entry->last;
        } else {
            entry = flecs_sparse_ensure_fast_t(
                &commands->entries, ecs_cmd_entry_t, cmd->entity);
            entry->ids = 0;
        }

        entry->last = commands->indexed;
        entry->ids |= mask;
    }
}

static int32_t flecs_cmd_find_last(
    const ecs_commands_t *commands,
    ecs_entity_t entity,
    ecs_id_t id)
{
    const ecs_cmd_entry_t *entry = flecs_cmd_entry_get(commands, entity);
    if (!entry || !(entry->ids & (1llu << (id & 63)))) {
        return -1;
    }

    const ecs_cmd_t *cmds = ecs_vec_first_t(&commands->queue, ecs_cmd_t);
    int32_t cur;
    for (cur = entry->last; cur != -1; cur = cmds[cur].prev_for_entity) {
        const ecs_cmd_t *cmd = &cmds[cur];
        switch(cmd->kind) {
        case EcsCmdSet:
        case EcsCmdEnsure:
        case EcsCmdEmplace:
            if (cmd->id == id) {
                return cur;
            }
            break;
        case EcsCmdRemove:
            if (ecs_id_match(id, cmd->id)) {
                return cur;
            }
            break;
        case EcsCmdClone:
        case EcsCmdClear:
        case EcsCmdDelete:
            return cur;
        case EcsCmdBulkNew:
        case EcsCmdAdd:
        case EcsCmdModified:
        case EcsCmdPath:
        case EcsCmdOnDeleteAction:
        case EcsCmdEnable:
        case EcsCmdDisable:
        case EcsCmdEvent:
        case EcsCmdScriptUpdate:
        case EcsCmdSkip:
            break;
        }
    }

    return -1;
}

static bool flecs_cmd_find_value(
    ecs_stage_t *stage,
    ecs_entity_t entity,
    ecs_id_t id,
    void **value_out)
{
    ecs_commands_t *commands = stage->cmd;
    flecs_commands_index(commands);

    const ecs_cmd_t *cmds = ecs_vec_first_t(&commands->queue, ecs_cmd_t);
    int32_t last = flecs_cmd_find_last(commands, entity, id);
    int32_t cur = commands->last_on_delete;
    for (; cur > last; cur = cmds[cur].prev_for_entity) {
        if (ecs_id_match(id, cmds[cur].id)) {
            *value_out = NULL;
            return true;
        }
    }

    bool has_value = last != -1 && (cmds[last].kind == EcsCmdSet ||
        cmds[last].kind == EcsCmdEnsure || cmds[last].kind == EcsCmdEmplace);
    *value_out = has_value ? cmds[last].is._1.value : NULL;
    return last != -1;
}


void flecs_commands_grow(
    ecs_stage_t *stage)
{
    ecs_commands_t *cmd = stage->cmd;
    ecs_assert(cmd->next == NULL, ECS_INTERNAL_ERROR, NULL);
    cmd->next = ecs_os_calloc_t(ecs_commands_t);
    flecs_commands_init(stage, cmd->next);
    cmd->next->prev = cmd;
}


bool flecs_is_deferred(
    const ecs_stage_t *stage,
    bool deferred)
{
    if (deferred) {
        return true;
    }

    if (stage->world->flags & EcsWorldReadonly) {
        ecs_throw(ECS_INVALID_WHILE_READONLY,
            "cannot mutate world while readonly, use a stage");
error:
        return true;
    }

    flecs_check_exclusive_world_access_write(stage->world);
    return false;
}

bool flecs_defer_cmd(
    ecs_stage_t *stage,
    bool deferred)
{
    if (flecs_is_deferred(stage, deferred)) {
        return true;
    }

    flecs_commands_begin(stage->world, stage);
    return false;
}

bool flecs_defer_id(
    ecs_stage_t *stage,
    bool deferred,
    ecs_cmd_kind_t kind,
    ecs_entity_t entity,
    ecs_id_t id)
{
    if (flecs_defer_cmd(stage, deferred)) {
        flecs_cmd_new(stage, kind, entity, id);
        return true;
    }

    return false;
}

bool flecs_defer_clone(
    ecs_stage_t *stage,
    bool deferred,
    ecs_entity_t entity,
    ecs_entity_t src,
    bool clone_value)
{
    if (flecs_defer_cmd(stage, deferred)) {
        ecs_cmd_t *cmd = flecs_cmd_new(stage, EcsCmdClone, entity, src);
        cmd->is._1.clone_value = clone_value;
        return true;
    }

    return false;
}

void flecs_defer_path(
    ecs_stage_t *stage,
    ecs_entity_t parent,
    ecs_entity_t entity,
    const char *name)
{
    ecs_cmd_t *cmd = flecs_cmd_new(stage, EcsCmdPath, entity, parent);
    cmd->is._path = (ecs_cmd_path_t){ ecs_os_strdup(name), {-1, -1} };
}

bool flecs_defer_on_delete_action(
    ecs_stage_t *stage,
    bool deferred,
    ecs_id_t id,
    ecs_entity_t action,
    bool force_delete)
{
    if (flecs_defer_cmd(stage, deferred)) {
        ecs_cmd_t *cmd = flecs_cmd_new(stage, EcsCmdOnDeleteAction, action, id);
        cmd->is._1.force_delete = force_delete;
        return true;
    }

    return false;
}

bool flecs_defer_bulk_new(
    ecs_world_t *world,
    ecs_stage_t *stage,
    bool deferred,
    int32_t count,
    ecs_id_t id,
    const ecs_entity_t **ids_out)
{
    if (!flecs_defer_cmd(stage, deferred)) {
        return false;
    }

    ecs_entity_t *ids = ecs_os_malloc_n(ecs_entity_t, ECS_MAX(count, 1));
    bool lifecycle = flecs_lifecycle_observers_exist(world, EcsOnAdd);
    int32_t i;
    for (i = 0; i < count; i ++) {
        ids[i] = lifecycle ? ecs_new(world) : flecs_new_id(world);
    }

    if (!lifecycle) {
        flecs_table_appendn(world, &world->store.root, count, ids);
        for (i = 0; i < count; i ++) {
            flecs_journal(world, EcsJournalNew, ids[i], 0, 0);
        }
    }

    ecs_cmd_t *cmd = flecs_cmd_new(stage, EcsCmdBulkNew, 0, id);
    cmd->is._n.entities = ids;
    cmd->is._n.count = count;
    *ids_out = ids;
    return true;
}

static const ecs_type_info_t* flecs_defer_get_type_info(
    ecs_world_t *world,
    ecs_id_t id)
{
    ecs_component_record_t *cr = flecs_components_get(world, id);
    if (!cr) {
        if (world->flags & EcsWorldMultiThreaded) {
            return ecs_get_type_info(world, id);
        }

        cr = flecs_components_ensure(world, id);
        ecs_assert(cr != NULL, ECS_INTERNAL_ERROR, NULL);
    }

    return cr->type_info;
}

void* flecs_defer_emplace(
    ecs_world_t *world,
    ecs_stage_t *stage,
    ecs_entity_t entity,
    ecs_id_t id,
    ecs_size_t size,
    bool *is_new)
{
    const ecs_type_info_t *ti = flecs_defer_get_type_info(world, id);
    flecs_check_valid(size ? flecs_validate_size(world, id, ti, size)
        : flecs_validate_value(world, id, ti));

    void *pending;
    void *ptr = NULL;
    if (!flecs_cmd_find_value(stage, entity, id, &pending)) {
        ecs_record_t *r = flecs_entities_get(world, entity);
        ptr = flecs_get_mut(world, id, r, size).ptr;
    }

    if (is_new) {
        *is_new = !ptr;
    }

    if (ptr) {
        flecs_cmd_new(stage, EcsCmdAdd, entity, id);
        return ptr;
    }

    return flecs_cmd_new_w_value(stage, EcsCmdEmplace, entity, id, ti);
error:
    return NULL;
}

static const void* flecs_defer_get_base(
    ecs_world_t *world,
    ecs_table_t *table,
    ecs_id_t id,
    bool removed)
{
    if (!(table->flags & EcsTableHasIsA)) {
        return NULL;
    }

    ecs_component_record_t *cr = flecs_components_get(world, id);
    if (removed) {
        ecs_ref_t storage;
        const ecs_ref_t *o = flecs_table_get_override(
            world, table, id, cr, &storage);
        if (o) {
            const void *base = ecs_ref_get_id(
                world, ECS_CONST_CAST(ecs_ref_t*, o), id);
            if (base) {
                return base;
            }
        }
    }

    return flecs_get_base_component(world, table, id, cr, 0);
}

void* flecs_defer_ensure(
    ecs_world_t *world,
    ecs_stage_t *stage,
    ecs_entity_t entity,
    ecs_id_t id,
    ecs_size_t size)
{
    const ecs_type_info_t *ti = flecs_defer_get_type_info(world, id);
    flecs_check_valid(flecs_validate_size(world, id, ti, size));

    void *value;
    bool removed = flecs_cmd_find_value(stage, entity, id, &value);
    if (value) {
        return value;
    }

    ecs_record_t *r = flecs_entities_get(world, entity);
    const void *src = NULL;
    if (!removed) {
        void *ptr = flecs_get_mut(world, id, r, size).ptr;
        if (ptr && !ti->hooks.on_replace) {
            flecs_cmd_new(stage, EcsCmdAdd, entity, id);
            return ptr;
        }

        src = ptr;
    }

    if (!src) {
        src = flecs_defer_get_base(world, r->table, id, removed);
    }

    value = flecs_cmd_new_w_value(stage, EcsCmdEnsure, entity, id, ti);
    if (src) {
        flecs_type_info_copy_ctor(value, src, 1, ti);
    } else {
        flecs_type_info_ctor(value, 1, ti);
    }

    return value;
error:
    return NULL;
}

void* flecs_defer_set(
    ecs_world_t *world,
    ecs_stage_t *stage,
    ecs_entity_t entity,
    ecs_id_t id,
    ecs_size_t size,
    const void *value)
{
    ecs_assert(value != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(size != 0, ECS_INTERNAL_ERROR, NULL);

    const ecs_type_info_t *ti = flecs_defer_get_type_info(world, id);
    flecs_check_valid(flecs_validate_size(world, id, ti, size));
    (void)size;

    void *dst = flecs_cmd_new_w_value(stage, EcsCmdSet, entity, id, ti);
    flecs_type_info_copy_ctor(dst, value, 1, ti);
    return dst;
error:
    return NULL;
}

void* flecs_defer_cpp_set(
    ecs_world_t *world,
    ecs_stage_t *stage,
    ecs_entity_t entity,
    ecs_id_t id,
    ecs_size_t size)
{
    const ecs_type_info_t *ti = flecs_defer_get_type_info(world, id);
    flecs_check_valid(flecs_validate_size(world, id, ti, size));
    (void)size;

    void *dst = flecs_cmd_new_w_value(stage, EcsCmdSet, entity, id, ti);
    flecs_type_info_ctor(dst, 1, ti);
    return dst;
error:
    return NULL;
}


void flecs_enqueue_script_update(
    ecs_stage_t *stage)
{
    flecs_cmd_new(stage, EcsCmdScriptUpdate, 0, 0);
}

void flecs_enqueue(
    ecs_world_t *world,
    ecs_stage_t *stage,
    ecs_event_desc_t *desc)
{
    ecs_cmd_t *cmd = flecs_cmd_new(stage, EcsCmdEvent, desc->entity, 0);

    ecs_stack_t *stack = &stage->cmd->stack;
    ecs_event_desc_t *desc_cmd = flecs_stack_alloc_t(stack, ecs_event_desc_t);
    ecs_os_memcpy_t(desc_cmd, desc, ecs_event_desc_t);

    if (desc->ids && desc->ids->count != 0) {
        ecs_type_t *type_cmd = flecs_stack_alloc_t(stack, ecs_type_t);
        int32_t id_count = desc->ids->count;
        type_cmd->count = id_count;
        type_cmd->array = flecs_stack_alloc_n(stack, ecs_id_t, id_count);
        ecs_os_memcpy_n(type_cmd->array, desc->ids->array, ecs_id_t, id_count);
        desc_cmd->ids = type_cmd;
    } else {
        desc_cmd->ids = NULL;
    }

    cmd->is._1.value = desc_cmd;
    cmd->is._1.size = ECS_SIZEOF(ecs_event_desc_t);

    if (desc->param || desc->const_param) {
        ecs_assert(!(desc->const_param && desc->param), ECS_INVALID_PARAMETER, 
            "cannot set param and const_param at the same time");

        const ecs_type_info_t *ti = ecs_get_type_info(world, desc->event);
        ecs_assert(ti != NULL, ECS_INVALID_PARAMETER, 
            "can only enqueue events with data for events that are components");

        void *param_cmd = flecs_stack_alloc(stack, ti->size, ti->alignment);
        ecs_assert(param_cmd != NULL, ECS_INTERNAL_ERROR, NULL);
        if (desc->param) {
            flecs_type_info_move_ctor(param_cmd, desc->param, 1, ti);
        } else {
            flecs_type_info_copy_ctor(param_cmd, desc->const_param, 1, ti);
        }

        desc_cmd->param = param_cmd;
        desc_cmd->const_param = NULL;
        flecs_type_info_claim(cmd->is._1.ti = ti);
    }
}


static void flecs_flush_bulk_new(
    ecs_world_t *world,
    ecs_cmd_t *cmd)
{
    ecs_entity_t *entities = cmd->is._n.entities;

    if (cmd->id) {
        int32_t i, first = cmd->is._n.count, count = first;
        ecs_table_t *root = &world->store.root;
        ecs_id_t id = cmd->id;
        ecs_table_diff_t diff = ECS_TABLE_DIFF_INIT;
        ecs_table_t *table = flecs_table_traverse_add(world, root, &id, &diff);

        for (i = count - 1; table != root && i >= 0; i --) {
            ecs_entity_t e = entities[i];
            ecs_record_t *r = flecs_entities_try(world, e);
            if (r && r->table == root && !(r->row & ECS_ROW_FLAGS_MASK)) {
                flecs_table_delete(
                    world, root, ECS_RECORD_TO_ROW(r->row), false);
                entities[i] = entities[-- first];
                entities[first] = e;
            }
        }

        if (first != count) {
            ecs_stage_t *stage = world->stages[0];
            flecs_commands_begin(world, stage);

            int32_t row = flecs_table_appendn(
                world, table, count - first, &entities[first]);
            flecs_actions_move_add(
                world, table, root, row, count - first, &diff, 0, true, 0);

            flecs_commands_end(world, stage);
        }

        for (i = 0; i < first; i ++) {
            if (flecs_entities_exists(world, entities[i]) &&
                !flecs_entities_is_alive(world, entities[i]))
            {
                continue; /* Entity was deleted before merge */
            }

            ecs_record_t *r = flecs_entities_ensure(world, entities[i]);
            if (!r->table) {
                flecs_add_to_root_table(world, entities[i]);
            }

            flecs_add_id(world, entities[i], id);
        }
    }

    ecs_os_free(entities);
}


static void flecs_free_cmd_event(
    ecs_cmd_t *cmd)
{
    ecs_event_desc_t *desc = cmd->is._1.value;
    if (desc->ids) {
        flecs_stack_free_n(desc->ids->array, ecs_id_t, desc->ids->count);
    }

    /* Safe const cast, command makes a copy of type object */
    flecs_stack_free_t(ECS_CONST_CAST(ecs_type_t*, desc->ids), 
        ecs_type_t);

    if (desc->param) {
        /* Safe const cast, command makes copy of value */
        void *param = ECS_CONST_CAST(void*, desc->param);
        flecs_type_info_dtor(param, 1, cmd->is._1.ti);
        flecs_stack_free(param, cmd->is._1.ti->size);
    }

    flecs_cmd_value_free(cmd);
}


static void flecs_discard_cmd(
    ecs_cmd_t *cmd)
{
    if (cmd->kind == EcsCmdBulkNew) {
        ecs_os_free(cmd->is._n.entities);
    } else if (cmd->kind == EcsCmdEvent) {
        flecs_free_cmd_event(cmd);
    } else if (cmd->kind == EcsCmdPath) {
        ecs_os_free(cmd->is._1.value);
    } else if (cmd->is._1.value) {
        if (cmd->is._1.ti) {
            flecs_type_info_dtor(cmd->is._1.value, 1, cmd->is._1.ti);
        }
        flecs_cmd_value_free(cmd);
    }
}


static bool flecs_remove_invalid(
    ecs_world_t *world,
    ecs_id_t id,
    ecs_id_t *id_out)
{
    if (!ECS_HAS_ID_FLAG(id, PAIR)) {
        if (!flecs_entities_is_valid(world, id & ECS_COMPONENT_MASK)) {
            /* After component is deleted we can no longer see what its
             * delete action was, so pretend this never happened */
            *id_out = 0;
        }
        return true;
    }

    ecs_entity_t rel = ECS_PAIR_FIRST(id);
    bool rel_valid = flecs_entities_is_valid(world, rel);
    if (rel_valid && flecs_entities_is_valid(world, ECS_PAIR_SECOND(id))) {
        return true;
    }

    /* Check the relationship's policy for deleted targets */
    ecs_component_record_t *cr = rel_valid
        ? flecs_components_get(world, ecs_pair(rel, EcsWildcard)) : NULL;
    ecs_entity_t action = cr ? ECS_ID_ON_DELETE_TARGET(cr->flags) : 0;
    if (action == EcsPanic) {
        /* If policy is Panic, this target should not have been deleted */
        flecs_throw_invalid_delete(world, id);
    } else {
        *id_out = 0;
    }

    return action != EcsDelete;
}


static bool flecs_cmd_parent_is_alive(
    ecs_world_t *world,
    const ecs_cmd_t *cmd)
{
    if (cmd->id != ecs_id(EcsParent) || !cmd->is._1.value) {
        return true;
    }

    const EcsParent *p = cmd->is._1.value;
    return flecs_entities_is_alive(world, p->value);
}

typedef struct ecs_cmd_run_t {
    ecs_table_t *src;
    ecs_id_t parent;
    ecs_table_diff_builder_t diff;
    ecs_vec_t assigned;
    uint64_t assigned_mask[4];
} ecs_cmd_run_t;

static bool flecs_cmd_run_has_assigned(
    const ecs_cmd_run_t *run,
    const ecs_type_t *type)
{
    const ecs_id_t *assigned = ecs_vec_first_t(&run->assigned, ecs_id_t);
    int32_t i, j, count = ecs_vec_count(&run->assigned);
    for (i = 0; i < type->count; i ++) {
        ecs_id_t id = type->array[i];
        if (!(run->assigned_mask[(id >> 6) & 3] & (1llu << (id & 63)))) {
            continue;
        }

        for (j = 0; j < count; j ++) {
            if (id == assigned[j]) {
                return true;
            }
        }
    }

    return false;
}

static bool flecs_cmd_run_is_reverted(
    const ecs_world_t *world,
    const ecs_cmd_run_t *run,
    const ecs_table_diff_t *diff)
{
    int32_t i, added = ecs_vec_count(&run->diff.added);
    int32_t removed = ecs_vec_count(&run->diff.removed);
    for (i = 0; removed && i < diff->added.count; i ++) {
        if (ecs_table_has_id(world, run->src, diff->added.array[i])) {
            return true;
        }
    }

    for (i = 0; added && i < diff->removed.count; i ++) {
        if (!ecs_table_has_id(world, run->src, diff->removed.array[i])) {
            return true;
        }
    }

    return false;
}

static FLECS_NOINLINE bool flecs_cmd_run_defer_parent(
    ecs_world_t *world,
    ecs_cmd_run_t *run,
    ecs_cmd_t *cmds,
    int32_t count)
{
    ecs_id_t parent = cmds[0].id;
    if (cmds[0].kind != EcsCmdAdd || run->src != &world->store.root ||
        !flecs_entities_is_valid(world, ECS_PAIR_SECOND(parent)))
    {
        return false;
    }

    int32_t i;
    for (i = 1; i < count && cmds[i].entity == cmds[0].entity; i ++) {
        ecs_id_t id = cmds[i].id;
        const ecs_component_record_t *cr = flecs_components_get(world, id);
        if (!cr || (cr->flags & EcsIdWith) || ECS_IS_PAIR(id) ||
#ifdef FLECS_PREFAB
            id == EcsPrefab ||
#endif
            id == ecs_id(EcsParent))
        {
            return false;
        }
    }

    ecs_vec_append_t(
        &world->allocator, &run->diff.added, ecs_id_t)[0] = parent;
    run->parent = parent;
    cmds[0].kind = EcsCmdSkip;
    return true;
}

static FLECS_NOINLINE ecs_table_t* flecs_cmd_run_add_parent(
    ecs_world_t *world,
    ecs_cmd_run_t *run,
    ecs_table_t *table)
{
    ecs_table_diff_t diff = ECS_TABLE_DIFF_INIT;
    table = flecs_table_traverse_add(world, table, &run->parent, &diff);

    ecs_vec_t *vec = &run->diff.added;
    int32_t count = ecs_vec_count(vec), insert = diff.added.count - 1;
    if (insert) {
        ecs_vec_set_count_t(&world->allocator, vec, ecs_id_t, count + insert);
        ecs_id_t *ids = ecs_vec_first(vec);
        ecs_os_memmove_n(&ids[insert + 1], &ids[1], ecs_id_t, count - 1);
        ecs_os_memcpy_n(ids, diff.added.array, ecs_id_t, insert + 1);
    }

    diff.added.count = 0;
    flecs_table_diff_build_append_table(world, &run->diff, &diff);
    return table;
}

static ecs_table_t* flecs_cmd_run_add(
    ecs_world_t *world,
    ecs_cmd_run_t *run,
    ecs_table_t *table,
    ecs_cmd_t *cmd)
{
    ecs_id_t id = cmd->id;
    ecs_table_diff_t diff = ECS_TABLE_DIFF_INIT;
    ecs_table_t *result;

    if (cmd->kind == EcsCmdRemove) {
        if (ecs_id_is_wildcard(id)) {
            return NULL;
        }

        result = flecs_table_traverse_remove(world, table, &id, &diff);
    } else {
        if (!flecs_cmd_parent_is_alive(world, cmd)) {
            return NULL;
        }

        if (id < FLECS_HI_COMPONENT_ID && table->component_map[id]) {
            return table;
        }

        if (ECS_IS_PAIR(id) && ECS_PAIR_FIRST(id) == EcsIsA &&
            ecs_vec_count(&run->diff.added))
        {
            return NULL;
        }

        if (!flecs_remove_invalid(world, id, &id) || !id) {
            return NULL;
        }

        result = flecs_table_traverse_add(world, table, &id, &diff);
    }

    if ((diff.added_flags | diff.removed_flags) & EcsTableEdgeDontFragment) {
        return NULL;
    }

    if (flecs_cmd_run_is_reverted(world, run, &diff) ||
        flecs_cmd_run_has_assigned(run, &diff.removed))
    {
        return NULL;
    }

    flecs_table_diff_build_append_table(world, &run->diff, &diff);

    const EcsParent *p = id == ecs_id(EcsParent) ? cmd->is._1.value : NULL;
    if (p && !(run->src->flags & EcsTableHasChildOf)) {
        run->parent = ecs_value_pair(EcsParentDepth, flecs_components_ensure(
            world, ecs_childof(p->value))->pair->depth);
        ecs_vec_append_t(
            &world->allocator, &run->diff.added, ecs_id_t)[0] = run->parent;
    }

    return result;
}

static bool flecs_cmd_assign(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_record_t *r,
    ecs_cmd_t *cmd,
    flecs_component_ptr_t dst)
{
    ecs_assert(dst.ptr != NULL, ECS_INTERNAL_ERROR, NULL);

    if (dst.ti->hooks.on_replace) {
        flecs_invoke_replace_hook(world, r->table, entity, cmd->id, dst.ptr,
            cmd->is._1.value, dst.ti);
    }

    ECS_TABLE_LOCK(world, r->table);
    flecs_type_info_move_dtor(dst.ptr, cmd->is._1.value, 1, dst.ti);
    ECS_TABLE_UNLOCK(world, r->table);
    flecs_cmd_value_free(cmd);
    flecs_table_mark_dirty(world, r->table, cmd->id);

    bool notify = cmd->kind == EcsCmdSet && (cmd->id >= FLECS_HI_COMPONENT_ID ||
        world->non_trivial_set[cmd->id]);
    cmd->kind = notify ? EcsCmdModified : EcsCmdSkip;
    return notify;
}

static bool flecs_cmd_run_assign(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_record_t *r,
    ecs_cmd_t *cmds,
    int32_t first,
    int32_t last)
{
    bool notify = false;
    int32_t i;
    for (i = first; i < last; i ++) {
        if (cmds[i].is._1.value) {
            notify |= flecs_cmd_assign(world, entity, r, &cmds[i],
                flecs_get_mut(world, cmds[i].id, r, cmds[i].is._1.size));
        }
    }

    return notify;
}

static bool flecs_cmd_exec_owned(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_record_t *r,
    ecs_cmd_t *cmd)
{
    ecs_id_t id = cmd->id;
    if (cmd->kind == EcsCmdAdd) {
        return id < FLECS_HI_COMPONENT_ID && r->table->component_map[id];
    }

    if (cmd->kind != EcsCmdSet || id == ecs_id(EcsParent)) {
        return false;
    }

    flecs_component_ptr_t dst = flecs_get_mut(world, id, r, cmd->is._1.size);
    if (!dst.ptr) {
        return false;
    }

    if (flecs_cmd_assign(world, entity, r, cmd, dst)) {
        flecs_notify_on_set(world, r->table, ECS_RECORD_TO_ROW(r->row),
            id, true, dst.ptr);
    }

    return true;
}

static bool flecs_cmd_run_commit(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_record_t *r,
    ecs_table_t *dst,
    ecs_cmd_run_t *run,
    ecs_cmd_t *cmds,
    int32_t first,
    int32_t last)
{
    ecs_table_t *src = r->table;
    ecs_table_diff_t diff;
    flecs_table_diff_build_noalloc(&run->diff, &diff);

    ecs_stage_t *stage = world->stages[0];
    const ecs_stage_ensure_t *prev_ensure_add = stage->ensure_add;
    ecs_stage_ensure_t ensure_add = { entity, {
        ecs_vec_first_t(&run->assigned, ecs_id_t),
        ecs_vec_count(&run->assigned) }};
    stage->ensure_add = &ensure_add;

    ecs_type_t added = diff.added;
    diff.added = (ecs_type_t){0};
    flecs_commit(world, entity, r, dst, &diff, 0, 0);
    diff.added = added;

    int32_t row = ECS_RECORD_TO_ROW(r->row);
    if (diff.added_flags & EcsTableHasSparse) {
        flecs_sparse_on_add(world, dst, row, 1, &added, 0);
    }

    bool notify = flecs_cmd_run_assign(world, entity, r, cmds, first, last);
    flecs_actions_move_add(world, dst, src, row, 1, &diff, 0, false, 0);
    stage->ensure_add = prev_ensure_add;
    return notify;
}

static bool flecs_cmd_run_merge(
    ecs_world_t *world,
    ecs_cmd_run_t *run,
    ecs_commands_t *commands)
{
    ecs_cmd_t *cmds = ecs_vec_first_t(&commands->queue, ecs_cmd_t);
    int32_t count = ecs_vec_count(&commands->queue);
    int32_t first = commands->cursor, cur = first + 1;
    ecs_entity_t entity = cmds[first].entity;
    ecs_cmd_kind_t kind = cmds[first].kind;

    commands->merged = cur;

    if (kind != EcsCmdAdd && kind != EcsCmdRemove && kind != EcsCmdSet &&
        kind != EcsCmdEnsure)
    {
        return false;
    }

    ecs_record_t *r = flecs_entities_try(world, entity);
    if (!r) {
        return false;
    }

    if (flecs_cmd_exec_owned(world, entity, r, &cmds[first])) {
        world->info.cmd.discard_count ++;
        commands->cursor = cur;
        return true;
    }

    if ((kind == EcsCmdAdd || kind == EcsCmdRemove) &&
        (cur == count || cmds[cur].entity != entity))
    {
        return false;
    }

    ecs_table_t *src = r->table, *dst = src;
    bool has_value = false, notify = false;

    flecs_table_diff_builder_clear(&run->diff);
    run->diff.added_flags = 0;
    run->diff.removed_flags = 0;
    ecs_vec_clear(&run->assigned);
    ecs_os_memset_n(run->assigned_mask, 0, uint64_t, 4);
    run->src = src;
    run->parent = 0;

    if (ECS_HAS_RELATION(cmds[first].id, EcsChildOf)) {
        first += flecs_cmd_run_defer_parent(
            world, run, &cmds[first], count - first);
    }

    for (cur = first; cur < count; cur ++) {
        ecs_cmd_t *cmd = &cmds[cur];
        if (cmd->entity != entity) {
            break;
        }

        kind = cmd->kind;

        bool is_value = kind == EcsCmdSet || kind == EcsCmdEnsure;
        if (is_value) {
            if (flecs_cmd_run_has_assigned(run, &(ecs_type_t){ &cmd->id, 1 })) {
                break;
            }
        } else if (kind != EcsCmdAdd && kind != EcsCmdRemove &&
            kind != EcsCmdModified)
        {
            break;
        }

        if (kind != EcsCmdModified) {
            ecs_table_t *next = flecs_cmd_run_add(world, run, dst, cmd);
            if (!next) {
                break;
            }

            dst = next;
        }

        if (is_value || kind == EcsCmdModified) {
            ecs_vec_append_t(
                &world->allocator, &run->assigned, ecs_id_t)[0] = cmd->id;
            run->assigned_mask[(cmd->id >> 6) & 3] |= 1llu << (cmd->id & 63);
            has_value |= is_value;
            notify |= !is_value;
        } else {
            cmd->kind = EcsCmdSkip;
        }
    }

    if (run->parent) {
        dst = flecs_cmd_run_add_parent(world, run, dst);
    } else if (cur == first) {
        return false;
    }

    commands->merged = cur;
    world->info.cmd.batched_entity_count ++;
    world->info.cmd.batched_command_count += cur - commands->cursor;

    if (has_value && dst == src) {
        notify |= flecs_cmd_run_assign(world, entity, r, cmds, first, cur);
    } else if (has_value) {
        notify |= flecs_cmd_run_commit(
            world, entity, r, dst, run, cmds, first, cur);
    } else {
        ecs_table_diff_t diff;
        flecs_table_diff_build_noalloc(&run->diff, &diff);
        flecs_commit(world, entity, r, dst, &diff, 0, 0);
    }

    if (!notify) {
        world->info.cmd.discard_count += cur - commands->cursor;
        commands->cursor = cur;
    }

    return true;
}

static void flecs_cmd_exec(
    ecs_world_t *world,
    ecs_stage_t *stage,
    ecs_cmd_t *cmd)
{
    ecs_cmd_kind_t kind = cmd->kind;
    ecs_entity_t e = cmd->entity;
    ecs_id_t id = cmd->id;

    if (kind == EcsCmdSkip ||
        (e && kind != EcsCmdPath && !flecs_entities_is_alive(world, e)))
    {
        world->info.cmd.discard_count ++;
        flecs_discard_cmd(cmd);
        return;
    }

    if (kind == EcsCmdAdd || kind == EcsCmdSet || kind == EcsCmdEnsure ||
        kind == EcsCmdEmplace)
    {
        bool keep_alive = flecs_cmd_parent_is_alive(world, cmd) &&
            flecs_remove_invalid(world, id, &id);
        if (!keep_alive || !id) {
            world->info.cmd.discard_count ++;
            flecs_discard_cmd(cmd);
            if (!keep_alive) {
                ecs_delete(world, e);
            }
            return;
        }
    }

    switch(kind) {
    case EcsCmdAdd:
        flecs_add_id_now(world, e, id);
        world->info.cmd.add_count ++;
        break;
    case EcsCmdRemove:
        flecs_remove_id_now(world, e, id);
        world->info.cmd.remove_count ++;
        break;
    case EcsCmdClone:
        if (flecs_entities_is_alive(world, id)) {
            ecs_clone(world, e, id, cmd->is._1.clone_value);
            world->info.cmd.other_count ++;
        } else {
            world->info.cmd.discard_count ++;
        }
        break;
    case EcsCmdEmplace: {
        bool is_new;
        ecs_emplace_id(world, e, id, flecs_itosize(cmd->is._1.size), &is_new);
        flecs_set_id_move(world, e, id, flecs_itosize(cmd->is._1.size),
            cmd->is._1.value, is_new ? EcsCmdEmplace : EcsCmdEnsure);
        world->info.cmd.ensure_count ++;
        break;
    }
    case EcsCmdSet:
    case EcsCmdEnsure:
        flecs_set_id_move(world, e, id, flecs_itosize(cmd->is._1.size),
            cmd->is._1.value, kind);
        world->info.cmd.set_count += kind == EcsCmdSet;
        world->info.cmd.ensure_count += kind == EcsCmdEnsure;
        break;
    case EcsCmdModified:
        flecs_modified_id_if(world, e, id);
        world->info.cmd.modified_count ++;
        break;
    case EcsCmdDelete:
        ecs_delete(world, e);
        world->info.cmd.delete_count ++;
        break;
    case EcsCmdClear:
        ecs_clear(world, e);
        world->info.cmd.clear_count ++;
        break;
    case EcsCmdOnDeleteAction:
        flecs_commands_begin(world, flecs_stage_from_readonly_world(world));
        flecs_on_delete(world, id, e, false, cmd->is._1.force_delete);
        flecs_commands_end(world, flecs_stage_from_readonly_world(world));
        world->info.cmd.other_count ++;
        break;
    case EcsCmdEnable:
    case EcsCmdDisable:
        ecs_enable_id(world, e, id, kind == EcsCmdEnable);
        world->info.cmd.other_count ++;
        break;
    case EcsCmdBulkNew:
        flecs_flush_bulk_new(world, cmd);
        world->info.cmd.other_count ++;
        return;
    case EcsCmdPath: {
        const char *name = cmd->is._1.value;
        ecs_make_alive(world, e);
        if (cmd->id && !ecs_is_alive(world, cmd->id)) {
            ecs_delete(world, e);
        } else {
            if (cmd->id && ecs_get_parent(world, e) != cmd->id) {
                ecs_add_pair(world, e, EcsChildOf, cmd->id);
            }

            /* Entity could have been deleted by an OnAdd hook or observer */
            const char *cur = ecs_is_alive(world, e) ? ecs_get_name(world, e) : name;
            if (!cmd->id || !cur || ecs_os_strcmp(cur, name)) {
                ecs_set_name(world, e, name);
            }
        }
        ecs_os_free(cmd->is._1.value);
        cmd->is._1.value = NULL;
        world->info.cmd.other_count ++;
        break;
    }
    case EcsCmdEvent: {
        ecs_event_desc_t *desc = cmd->is._1.value;
        ecs_assert(desc != NULL, ECS_INTERNAL_ERROR, NULL);
        ecs_emit((ecs_world_t*)stage, desc);
        flecs_free_cmd_event(cmd);
        world->info.cmd.event_count ++;
        break;
    }
    case EcsCmdScriptUpdate:
#ifdef FLECS_SCRIPT
        world->script_update_queued = false;
#endif
        world->info.cmd.other_count ++;
        break;
    case EcsCmdSkip:
        break;
    }

    if (cmd->is._1.value) {
        flecs_cmd_value_free(cmd);
    }
}

bool flecs_commands_flush(
    ecs_world_t *world,
    ecs_stage_t *stage)
{
    flecs_poly_assert(world, ecs_world_t);
    flecs_poly_assert(stage, ecs_stage_t);
    ecs_commands_t *commands = stage->cmd;
    if (!ecs_vec_count(&commands->queue)) {
        return false;
    }

    flecs_check_exclusive_world_access_write(world);
    world->flush_depth ++;

    ecs_stage_t *dst_stage = world->stages[0];
    ecs_commands_t *root = commands;
    ecs_cmd_run_t run = {0};
    flecs_table_diff_builder_init(world, &run.diff);
    ecs_vec_init_t(&world->allocator, &run.assigned, ecs_id_t, 0);

enter:
    ecs_os_perf_trace_push("flecs.commands.merge");
    flecs_commands_begin(world, stage);
    if (dst_stage != stage) {
        flecs_commands_begin(world, dst_stage);
    }

    if (world->on_commands_active) {
        world->on_commands_active(stage, &commands->queue,
            world->on_commands_ctx_active);
    }

    commands->cursor = 0;
    commands->merged = 0;

resume:;
    ecs_cmd_t *cmds = ecs_vec_first(&commands->queue);
    int32_t count = ecs_vec_count(&commands->queue);

    while (commands->cursor < count) {
        if (commands->cursor != commands->merged ||
            !flecs_cmd_run_merge(world, &run, commands))
        {
            flecs_cmd_exec(world, stage, &cmds[commands->cursor ++]);
        }

        if (dst_stage != stage && ecs_vec_count(&dst_stage->cmd->queue)) {
            flecs_commands_flush(world, dst_stage);
        }

        if (ecs_vec_count(&stage->cmd->queue)) {
            commands = stage->cmd;
            goto enter;
        }
    }

    if (dst_stage != stage) {
        flecs_commands_end(world, dst_stage);
    }

    stage->cmd = commands;
    flecs_stack_reset(&commands->stack);
    ecs_vec_clear(&commands->queue);
    commands->indexed = 0;
    commands->last_on_delete = -1;
    commands->first_path = -1;

    if (world->on_commands_active) {
        world->on_commands_active(stage, NULL, world->on_commands_ctx_active);
    }

    ecs_os_perf_trace_pop("flecs.commands.merge");

    if (commands != root) {
        commands = commands->prev;
        goto resume;
    }

    flecs_table_diff_builder_fini(world, &run.diff);
    ecs_vec_fini_t(&world->allocator, &run.assigned, ecs_id_t);

    world->flush_depth --;
#ifdef FLECS_SCRIPT
    if (!world->flush_depth) {
        flecs_script_flush_pending(world);
    }
#endif

    return true;
}


void flecs_commands_end(
    ecs_world_t *world,
    ecs_stage_t *stage)
{
    ecs_commands_t *cmd = stage->cmd;
    ecs_assert(cmd->prev != NULL, ECS_INTERNAL_ERROR, NULL);
    if (ecs_vec_count(&cmd->queue)) {
        flecs_commands_flush(world, stage);
    }
    stage->cmd = cmd->prev;
}

void flecs_defer_purge(
    ecs_stage_t *stage)
{
    ecs_assert(stage != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_commands_t *commands = stage->cmd;
    ecs_cmd_t *cmds = ecs_vec_first(&commands->queue);
    int32_t i, count = ecs_vec_count(&commands->queue);
    for (i = 0; i < count; i ++) {
        flecs_discard_cmd(&cmds[i]);
    }

    ecs_vec_fini_t(&stage->allocator, &commands->queue, ecs_cmd_t);
    flecs_stack_reset(&commands->stack);
    commands->indexed = 0;
    commands->last_on_delete = -1;
    commands->first_path = -1;
}

void flecs_commands_init(
    ecs_stage_t *stage,
    ecs_commands_t *cmd)
{
    cmd->indexed = 0;
    cmd->last_on_delete = -1;
    cmd->first_path = -1;
    flecs_stack_init(&cmd->stack);
    ecs_vec_init_t(&stage->allocator, &cmd->queue, ecs_cmd_t, 0);
    flecs_sparse_init_t(&cmd->entries, &stage->allocator,
        &stage->allocators.cmd_entry_chunk, ecs_cmd_entry_t);
}

void flecs_commands_fini(
    ecs_stage_t *stage,
    ecs_commands_t *cmd)
{
    ecs_assert(ecs_vec_count(&cmd->queue) == 0, ECS_INTERNAL_ERROR, NULL);

    flecs_stack_fini(&cmd->stack);
    ecs_vec_fini_t(&stage->allocator, &cmd->queue, ecs_cmd_t);
    flecs_sparse_fini(&cmd->entries);
}
