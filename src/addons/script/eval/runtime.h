/**
 * @file addons/script/eval/runtime.h
 * @brief Script runtime.
 */

#ifndef FLECS_SCRIPT_RUNTIME_H
#define FLECS_SCRIPT_RUNTIME_H

typedef struct ecs_script_with_value_t {
    ecs_value_t value;
    const ecs_type_info_t *ti;
} ecs_script_with_value_t;

typedef struct ecs_script_mut_var_saved_t {
    ecs_id_t tag;
    char *parent;
    char *name;
    ecs_value_t value;
    ecs_value_t init;
} ecs_script_mut_var_saved_t;

struct ecs_script_runtime_t {
    ecs_script_runtime_t *parent;
    ecs_allocator_t *allocator;
    ecs_expr_stack_t *expr_stack;
    ecs_stack_t stack;
    ecs_vec_t using;
    ecs_vec_t with;
    ecs_vec_t annot;
    ecs_vec_t pending_resolves;
    ecs_vec_t deleted_scripts;
    ecs_vec_t missing_component_refs;
    int32_t missing_component_depth;
    ecs_vec_t mut_vars_saved;
    ecs_vec_t ir_vms;
    ecs_vec_t call_runtimes;

    /* Script and template instance updates whose evaluation is deferred until
     * the command queue is flushed. One marker event is enqueued per flush
     * instead of one event per update. */
    ecs_vec_t pending;
    ecs_map_t pending_index;
    ecs_map_t pending_instances;
    ecs_map_t pending_templates;
    int32_t pending_next;
    int32_t pending_start;
    int32_t pending_scan;
    uint32_t pending_scan_flips;
    uint32_t pending_flips;
    bool pending_marker;
    bool pending_active;
    bool updating_dependents;

    struct ecs_script_ir_bulk_t *template_bulk;
    ecs_entity_t template_bulk_script;
    int32_t template_bulk_scope;
    bool template_bulk_ready;

    /* Tasks created by async blocks. Only used by the world runtime, and
     * advanced by ecs_script_tasks_progress(). */
    ecs_vec_t async_tasks;
    ecs_vec_t async_ready;
    ecs_os_mutex_t async_lock;
    bool async_holes;
#ifdef FLECS_SCRIPT_ASYNC
    ecs_script_task_t *current_task;
    uint64_t event_pass;
    int32_t event_queued;
#endif
    bool async_progressing;

    /* Tag added to entities created by the currently evaluating managed
     * script. Carried on the world runtime so evaluation triggered from hooks
     * (such as template instantiation) inherits it. */
    ecs_id_t current_tag;

    struct ecs_script_reconcile_t *reconcile;
    ecs_map_t *reconcile_changed;
    ecs_map_t *reconcile_reshaped;
    ecs_map_t *reconcile_values;
    int32_t reconcile_depth;

    char *error_name;
    int32_t include_depth;

    /* Nesting level of include statements. Guards against scripts that
     * (indirectly) include themselves. */
    int32_t include_nesting;

    /* Nesting level of template instantiations. Guards against templates that
     * (indirectly) instantiate themselves. */
    int32_t template_depth;
    int32_t eval_depth;
    int32_t fn_depth;

    int32_t update_depth;
    ecs_vec_t updating;
    bool resolving;
    bool error;

    ecs_script_reads_t *reads;
    uint64_t reads_input;
};

ecs_script_runtime_t* flecs_script_runtime_get(
    ecs_world_t *world);

ecs_script_runtime_t* flecs_script_runtime_new_shared(
    ecs_script_runtime_t *parent);

ecs_expr_stack_t* flecs_script_runtime_expr_stack(
    ecs_script_runtime_t *r);

ecs_script_runtime_t* flecs_script_runtime_acquire_call(
    ecs_script_runtime_t *r);

void flecs_script_runtime_release_call(
    ecs_script_runtime_t *r,
    ecs_script_runtime_t *call);

void flecs_script_runtime_error_reset(
    ecs_script_runtime_t *r);

void ecs_script_runtime_clear(
    ecs_script_runtime_t *r);

void flecs_script_read(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component,
    bool is_has);

void flecs_script_read_child(
    ecs_world_t *world,
    ecs_entity_t parent,
    const char *name);

void flecs_script_read_query(
    ecs_world_t *world,
    const char *expr);

static inline FLECS_ALWAYS_INLINE
int flecs_function_calldata_invoke(
    ecs_world_t *world,
    const ecs_function_calldata_t *calldata,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    ecs_function_ctx_t ctx = {
        .world = world,
        .function = calldata->function,
        .ctx = calldata->ctx
    };

    if (calldata->vector_elem_count) {
        calldata->is.vector_callback(&ctx, argc, argv, result,
            calldata->vector_elem_count);
    } else {
        calldata->is.callback(&ctx, argc, argv, result);
    }

    ecs_script_runtime_t *r = flecs_script_runtime_get(world);
    if (r->error) {
        r->error = false;
        return -1;
    }

    return 0;
}

static inline FLECS_ALWAYS_INLINE
int flecs_expr_function_call(
    const ecs_script_t *script,
    const ecs_expr_function_t *node,
    ecs_script_reads_t *run_refs,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *out)
{
    const char *kind = node->node.kind == EcsExprMethod
        ? "method" : "function";

#ifdef FLECS_SCRIPT_ASYNC
    if (node->calldata.async_callback) {
        flecs_expr_visit_error(script, node,
            "async %s '%s' requires await", kind, node->function_name);
        return -1;
    }
#endif

    ecs_script_runtime_t *rt = NULL;
    ecs_script_reads_t *prev_reads = NULL;
    uint64_t prev_input = 0;
    if (node->dyn_input && run_refs) {
        rt = flecs_script_runtime_get(script->world);
        prev_reads = rt->reads;
        prev_input = rt->reads_input;
        rt->reads = run_refs;
        rt->reads_input = node->dyn_input;
    }

    int result = flecs_function_calldata_invoke(
        script->world, &node->calldata, argc, argv, out);

    if (rt) {
        rt->reads = prev_reads;
        rt->reads_input = prev_input;
    }

    if (result) {
        flecs_expr_visit_error(script, node,
            "error in script %s '%s'", kind, node->function_name);
        return -1;
    }

    return 0;
}

#endif
