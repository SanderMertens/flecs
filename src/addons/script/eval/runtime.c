/**
 * @file addons/script/eval/runtime.c
 * @brief Script runtime.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "../script.h"

ecs_script_runtime_t* flecs_script_runtime_new_shared(
    ecs_script_runtime_t *parent)
{
    ecs_script_runtime_t *r = ecs_os_calloc_t(ecs_script_runtime_t);
    if (parent) {
        while (parent->parent) {
            parent = parent->parent;
        }

        r->parent = parent;
        r->allocator = parent->allocator;
    } else {
        r->allocator = ecs_os_calloc_t(ecs_allocator_t);
        flecs_allocator_init(r->allocator);
    }

    flecs_stack_init(&r->stack);
    ecs_vec_init_t(r->allocator, &r->using, ecs_entity_t, 0);
    ecs_vec_init_t(r->allocator, &r->with, ecs_script_with_value_t, 0);
    ecs_vec_init_t(r->allocator, &r->annot, ecs_script_annot_t*, 0);
    ecs_vec_init_t(r->allocator, &r->pending_resolves, ecs_entity_t, 0);
    ecs_vec_init_t(r->allocator, &r->updating, ecs_entity_t, 0);
    ecs_vec_init_t(r->allocator, &r->deleted_scripts, ecs_entity_t, 0);
    ecs_vec_init_t(r->allocator, &r->missing_component_refs,
        ecs_script_unresolved_component_ref_t, 0);
    ecs_vec_init_t(NULL, &r->mut_vars_saved, ecs_script_mut_var_saved_t, 0);
    ecs_vec_init_t(NULL, &r->ir_vms, ecs_script_ir_vm_t*, 0);
    ecs_vec_init_t(NULL, &r->call_runtimes, ecs_script_runtime_t*, 0);
    ecs_vec_init_t(NULL, &r->pending, ecs_script_pending_t, 0);
    ecs_map_init(&r->pending_index, NULL);
    ecs_map_init(&r->pending_instances, NULL);
    ecs_map_init(&r->pending_templates, NULL);
    ecs_vec_init_t(NULL, &r->async_tasks, void*, 0);
    ecs_vec_init_t(NULL, &r->async_ready, uint64_t, 0);
    return r;
}

ecs_script_runtime_t* ecs_script_runtime_new(void)
{
    return flecs_script_runtime_new_shared(NULL);
}

ecs_expr_stack_t* flecs_script_runtime_expr_stack(
    ecs_script_runtime_t *r)
{
    if (r->parent) {
        r = r->parent;
    }

    if (!r->expr_stack) {
        r->expr_stack = ecs_os_calloc_t(ecs_expr_stack_t);
        flecs_expr_stack_init(r->expr_stack);
    }

    return r->expr_stack;
}

void ecs_script_runtime_free(
    ecs_script_runtime_t *r)
{
    int32_t i, count = ecs_vec_count(&r->call_runtimes);
    ecs_script_runtime_t **calls = ecs_vec_first(&r->call_runtimes);
    for (i = 0; i < count; i ++) {
        ecs_script_runtime_free(calls[i]);
    }

    ecs_vec_fini_t(NULL, &r->call_runtimes, ecs_script_runtime_t*);
    if (r->expr_stack) {
        flecs_expr_stack_fini(r->expr_stack);
        ecs_os_free(r->expr_stack);
    }

    flecs_script_ir_vm_pool_fini(r);
    ecs_vec_fini_t(NULL, &r->mut_vars_saved, ecs_script_mut_var_saved_t);
    ecs_vec_fini_t(NULL, &r->pending, ecs_script_pending_t);
    ecs_map_fini(&r->pending_index);
    ecs_map_fini(&r->pending_instances);
    ecs_map_fini(&r->pending_templates);
    ecs_vec_fini_t(NULL, &r->async_tasks, void*);
    ecs_vec_fini_t(NULL, &r->async_ready, uint64_t);
    if (r->async_lock) {
        ecs_os_mutex_free(r->async_lock);
    }

    ecs_vec_fini_t(r->allocator, &r->pending_resolves, ecs_entity_t);
    ecs_vec_fini_t(r->allocator, &r->updating, ecs_entity_t);
    ecs_vec_fini_t(r->allocator, &r->deleted_scripts, ecs_entity_t);
    ecs_vec_fini_t(r->allocator, &r->missing_component_refs,
        ecs_script_unresolved_component_ref_t);
    ecs_vec_fini_t(r->allocator, &r->annot, ecs_script_annot_t*);
    ecs_vec_fini_t(r->allocator, &r->with, ecs_script_with_value_t);
    ecs_vec_fini_t(r->allocator, &r->using, ecs_entity_t);
    if (!r->parent) {
        flecs_allocator_fini(r->allocator);
        ecs_os_free(r->allocator);
    }

    flecs_stack_fini(&r->stack);
    ecs_os_free(r->error_name);
    ecs_os_free(r);
}

ecs_script_runtime_t* flecs_script_runtime_acquire_call(
    ecs_script_runtime_t *r)
{
    if (r->call_runtimes.count) {
        return ((ecs_script_runtime_t**)r->call_runtimes.array)
            [-- r->call_runtimes.count];
    }

    return ecs_script_runtime_new();
}

void flecs_script_runtime_release_call(
    ecs_script_runtime_t *r,
    ecs_script_runtime_t *call)
{
    ecs_script_runtime_clear(call);
    flecs_script_runtime_error_reset(call);
    ecs_vec_append_t(NULL, &r->call_runtimes, ecs_script_runtime_t*)[0] = call;
}

void flecs_script_runtime_error_reset(
    ecs_script_runtime_t *r)
{
    ecs_os_free(r->error_name);
    r->error_name = NULL;
    r->error = false;
}

void flecs_script_read(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component,
    bool is_has)
{
    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    if (r->reads) {
        flecs_script_record_dyn_ref(
            r->reads, entity, component, r->reads_input, is_has);
    }
}

void flecs_script_read_child(
    ecs_world_t *world,
    ecs_entity_t parent,
    const char *name)
{
    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    if (!r->reads || !name) {
        return;
    }

    flecs_script_record_dyn_child_ref(
        r->reads, parent, name, r->reads_input);

    ecs_entity_t child = ecs_lookup_child(world, parent, name);
    if (child) {
        flecs_script_record_dyn_ref(r->reads, child,
            ecs_pair(ecs_id(EcsIdentifier), EcsName), r->reads_input, false);
    }
}

void flecs_script_read_query(
    ecs_world_t *world,
    const char *expr)
{
    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    if (r->reads && expr) {
        flecs_script_record_dyn_query_ref(r->reads, expr, r->reads_input);
    }
}

void ecs_script_runtime_clear(
    ecs_script_runtime_t *r)
{
    ecs_vec_clear(&r->annot);
    ecs_vec_clear(&r->with);
    ecs_vec_clear(&r->using);
    r->error = false;
}

ecs_script_runtime_t* flecs_script_runtime_get(
    ecs_world_t *world)
{
    ecs_stage_t *stage;
    if (flecs_poly_is(world, ecs_stage_t)) {
        stage = (ecs_stage_t*)world;
    } else {
        stage = world->stages[0];
    }

    ecs_assert(stage != NULL, ECS_INTERNAL_ERROR, NULL);

    if (!stage->runtime) {
        stage->runtime = ecs_script_runtime_new();
    }

    return stage->runtime;
}

#endif
