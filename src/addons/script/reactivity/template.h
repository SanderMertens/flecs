/**
 * @file addons/script/reactivity/template.h
 * @brief Script template implementation.
 */

#ifndef FLECS_SCRIPT_TEMPLATE_H
#define FLECS_SCRIPT_TEMPLATE_H

/* Maximum number of template instantiations that can be nested. Guards against
 * templates that (indirectly) instantiate themselves. */
#ifndef FLECS_SCRIPT_TEMPLATE_DEPTH_MAX
#define FLECS_SCRIPT_TEMPLATE_DEPTH_MAX (64)
#endif

extern ECS_COMPONENT_DECLARE(EcsScriptTemplateRoot);

typedef struct ecs_script_template_member_t {
    const ecs_type_info_t *ti;
    const void *value;
    int32_t index;
    int32_t sp;
    uint64_t input;
    bool is_mut;
    bool is_vector;
    ecs_entity_t interface;
} ecs_script_template_member_t;

typedef struct {
    ecs_entity_t type;
    ecs_ref_t st;
    ecs_vec_t defaults;
} ecs_script_template_vars_t;

typedef struct ecs_script_template_capture_t {
    uint64_t outer_input;
    uint64_t outer_internal;
    uint64_t input;
} ecs_script_template_capture_t;

struct ecs_script_template_t {
    ecs_script_impl_t *script;
    ecs_script_template_vars_t props;
    ecs_script_template_vars_t muts;

    /* Template AST node */
    ecs_script_template_node_t *node;

    /* Hoisted using statements */
    ecs_vec_t using_;

    /* Hoisted variables */
    ecs_script_vars_t *vars;
    ecs_vec_t capture_sp;
    ecs_vec_t capture_input;

    /* Prop and mut members in variable declaration order */
    ecs_vec_t members;

    /* Type info for template component */
    const ecs_type_info_t *type_info;

    /* Annotations to apply to template instance */
    ecs_vec_t annot;

    /* Statically known component references used in the template body */
    ecs_vec_t refs;

    ecs_vec_t owned_ids;

    uint64_t async_input;
    int32_t symbol_offset;
    int32_t symbol_count;
    int32_t root_symbol;
    int32_t input_count;
    ecs_script_slot_counts_t slots;
    int32_t inherited_count;
    int32_t inherited_mut_count;
    ecs_entity_t base;
    ecs_entity_t parent_type;
    int32_t parent_sp;

    int32_t refcount;
    int32_t generation;

    /* Use non-fragmenting hierarchy */
    bool non_fragmenting_parent;

    /* Template has interface-typed members that need input validation */
    bool has_interface_members;
};

typedef struct ecs_script_async_block_t {
    ecs_entity_t entity;
    ecs_script_scope_t *scope;
    uint64_t restart_input;
    int32_t scope_slot;
} ecs_script_async_block_t;

typedef struct EcsScriptTemplateRoot {
    ecs_script_state_t state;
    ecs_vec_t observers;
    ecs_vec_t tasks; /* vec<ecs_script_task_t*>, owned. Created by async blocks */
    ecs_vec_t async_blocks;
    uint64_t changed;
    int32_t generation;
    int32_t depth; /* Nesting depth of the instance in template instances */
    uint64_t evaluating;
} EcsScriptTemplateRoot;

#ifdef FLECS_SCRIPT_ASYNC
/* Stop async blocks that depend on the changed input. Their async statements
 * are evaluated again as part of the template update, which restarts them. */
void flecs_script_async_blocks_restart(
    const ecs_world_t *world,
    EcsScriptTemplateRoot *root,
    uint64_t input);
#endif

const ecs_member_t* flecs_script_template_parent_member(
    ecs_world_t *world,
    const ecs_script_template_t *template,
    const char *name,
    ecs_entity_t *component);

int flecs_script_eval_template(
    ecs_script_eval_visitor_t *v,
    ecs_script_template_node_t *template);

int flecs_script_template_eval_var(
    ecs_script_eval_visitor_t *v,
    ecs_script_var_node_t *node,
    bool mut);

ecs_entity_t flecs_script_template_member_interface(
    const ecs_script_template_t *template,
    int32_t sp);

bool flecs_script_template_member_is_vector(
    const ecs_script_template_t *template,
    int32_t sp);

ecs_script_template_t* flecs_script_template_get(
    const ecs_world_t *world,
    ecs_entity_t template_entity);

bool flecs_script_template_base_declares(
    const ecs_world_t *world,
    const ecs_script_template_t *template,
    const char *name);

bool flecs_script_template_is_mut_type(
    const ecs_world_t *world,
    ecs_id_t component);

char* flecs_script_template_expected_str(
    const ecs_world_t *world,
    ecs_entity_t interface);

const char* flecs_script_template_interface_error(
    const ecs_world_t *world,
    ecs_entity_t value,
    ecs_entity_t interface);

ecs_entity_t flecs_script_template_type_interface(
    const ecs_world_t *world,
    ecs_entity_t type,
    bool *is_vector);

void flecs_script_template_ref_set(
    ecs_world_t *world,
    ecs_value_t *ref,
    ecs_entity_t type,
    void *value);

int flecs_script_template_ref_apply(
    ecs_world_t *world,
    const ecs_value_t *ref,
    const ecs_type_info_t *ti,
    void *dst);

void flecs_script_template_reeval(
    ecs_world_t *world,
    ecs_script_template_t *template,
    ecs_entity_t instance,
    uint64_t input);

int flecs_script_template_update_vars(
    ecs_script_eval_visitor_t *v,
    ecs_script_template_node_t *node);

void flecs_script_template_fini(
    ecs_script_impl_t *script,
    ecs_script_template_t *template);

void flecs_script_template_import(
    ecs_world_t *world);

#endif
