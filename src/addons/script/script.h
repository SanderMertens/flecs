/**
 * @file addons/script/script.h
 * @brief Flecs script implementation.
 */

#ifndef FLECS_SCRIPT_PRIVATE_H
#define FLECS_SCRIPT_PRIVATE_H

#include "../../private_api.h"
#include "../parser/parser.h"

#ifdef FLECS_SCRIPT

typedef struct ecs_script_entity_t ecs_script_entity_t;
typedef struct ecs_script_ir_t ecs_script_ir_t;

#define flecs_script_impl(script) ((ecs_script_impl_t*)script)

#if defined(ECS_TARGET_GNU) || defined(ECS_TARGET_CLANG)
#define FLECS_SCRIPT_NOINLINE __attribute__((noinline))
#elif defined(ECS_TARGET_MSVC)
#define FLECS_SCRIPT_NOINLINE __declspec(noinline)
#else
#define FLECS_SCRIPT_NOINLINE
#endif

/* Context passed to script visitor callbacks. */
typedef struct ecs_script_visitor_ctx_t {
    ecs_world_t *world;
    ecs_entity_t entity;                         /* Entity being defined */
    ecs_entity_t kind;                           /* Kind with the visitor */
    struct ecs_expr_initializer_t *initializer;  /* Initializer AST */
    struct ecs_script_eval_visitor_t *eval;      /* Script evaluation context */
    void *ctx;                                   /* User context */
} ecs_script_visitor_ctx_t;

/* Script visitor callback. */
typedef int(*ecs_script_visitor_action_t)(
    const ecs_script_visitor_ctx_t *ctx);

/* Component that customizes how initializer syntax is interpreted. */
typedef struct EcsScriptVisitor {
    ecs_script_visitor_action_t visit;
    void *ctx;
} EcsScriptVisitor;

FLECS_API extern ECS_COMPONENT_DECLARE(EcsScriptVisitor);

/* Enum used to classify symbol kind for type resolver. */
typedef enum flecs_script_symbol_kind_t {
    FlecsScriptSymbolNone,
    FlecsScriptSymbolEntity,
    FlecsScriptSymbolEntitySlot,
    FlecsScriptSymbolVariable,
    FlecsScriptSymbolGlobalVariable
} flecs_script_symbol_kind_t;

/* Represents symbol during type resolver. */
typedef struct flecs_script_symbol_t {
    flecs_script_symbol_kind_t kind;
    ecs_entity_t entity;
    int32_t slot;
    int32_t sp;
} flecs_script_symbol_t;

typedef enum flecs_script_lookup_kind_t {
    FlecsScriptLookupEntity = 1,
    FlecsScriptLookupVariable = 2,
    FlecsScriptLookupAll = 3,
    FlecsScriptLookupDynamic = 4
} flecs_script_lookup_kind_t;

typedef enum flecs_script_unresolved_kind_t {
    FlecsScriptUnresolvedEntity,
    FlecsScriptUnresolvedComponent,
    FlecsScriptUnresolvedVariable
} flecs_script_unresolved_kind_t;

/* Stores unresolved reference so it can be resolved later. */
typedef struct ecs_script_unresolved_ref_t {
    const char *name;
    flecs_script_unresolved_kind_t kind;
    int32_t line;
    int32_t column;
    int32_t offset;
} ecs_script_unresolved_ref_t;

/* Stores unresolved component reference so that it can be resolved later. */
typedef struct ecs_script_unresolved_component_ref_t {
    ecs_entity_t entity;
    ecs_id_t component;
    bool is_has;
    int32_t line;
    int32_t column;
} ecs_script_unresolved_component_ref_t;

typedef struct ecs_script_region_t {
    int32_t scope_first;
    int32_t scope_count;
    int32_t for_first;
    int32_t for_count;
} ecs_script_region_t;

#include "reactivity/state.h"

typedef struct ecs_script_reads_t {
    ecs_vec_t refs;
    ecs_map_t index;
} ecs_script_reads_t;

struct ecs_script_impl_t {
    ecs_script_t pub;
    ecs_entity_t entity; /* Set if script is managed (has EcsScript) */
    ecs_allocator_t allocator;
    ecs_script_scope_t *root;
    ecs_expr_node_t *expr; /* Only set if script is just an expression */
    char *token_buffer;
    char *token_remaining; /* Remaining space in token buffer */
    const char *next_token; /* First character after expression */
    int32_t token_buffer_size;
    int32_t refcount;
    int32_t task_refcount;
    ecs_vec_t async_tasks; /* vec<ecs_script_task_t*>, owned */
    ecs_vec_t refs;
    ecs_script_reads_t run_refs;
    ecs_script_state_t state;
    ecs_vec_t regions;
    ecs_vec_t internal_ext;
    ecs_vec_t unresolved_refs;
    ecs_vec_t unresolved_component_refs;
    ecs_vec_t failed_includes;
    ecs_vec_t includes; /* vec<ecs_entity_t>, managed scripts the last eval included */
    ecs_vec_t owned_includes; /* vec<ecs_entity_t>, includes the script owns */
    ecs_vec_t script_deps;
    ecs_vec_t skip_unknown_warned; /* vec<const char*> */
    ecs_script_ir_t *ir;
    struct ecs_script_ref_index_t *dyn_index;
    ecs_map_t entity_index;
    ecs_vec_t entity_nodes;
    ecs_vec_t entity_ranks;
    int32_t entity_nodes_count;
    int32_t entity_index_visit;
    bool entity_index_valid;
    bool entity_index_init;
    ecs_vec_t line_index; /* vec<int32_t> with the offset of each line start */
    const char *line_index_code; /* Code the line index was built for */
    int32_t line_index_len; /* Length of the code the line index was built for */
    int32_t input_count;
    uint64_t eval_chain;
    bool evaluating;
    bool compiled;
    bool skip_unknown;
    bool ir_enabled;
};

#define flecs_script_is_skip_unknown(script)\
    (flecs_script_impl(script)->skip_unknown)

void flecs_script_skip_unknown_warn(
    ecs_script_t *script,
    const char *name,
    const char *msg);

typedef struct ecs_function_calldata_t {
    ecs_entity_t function;
    struct {
        ecs_function_callback_t callback;
        ecs_vector_function_callback_t vector_callback;
    } is;
    int32_t vector_elem_count;
#ifdef FLECS_SCRIPT_ASYNC
    ecs_async_function_callback_t async_callback;
    ecs_async_function_cancel_t async_cancel;
#endif
    void *ctx;
} ecs_function_calldata_t;

#include "ast.h"
#include "expr/expr.h"
#include "visit.h"
#include "eval/eval.h"
#include "reactivity/refs.h"
#include "reactivity/template.h"
#include "reactivity/deps.h"
#include "reactivity/query.h"
#include "ir/ir.h"

ecs_script_t* flecs_script_new(
    ecs_world_t *world);

void flecs_script_pos_to_line_col(
    const char *code,
    const char *pos,
    int32_t *line,
    int32_t *column);

void flecs_script_unresolved_ref_add(
    ecs_script_impl_t *impl,
    const char *pos,
    const char *name,
    flecs_script_unresolved_kind_t kind);

int flecs_script_update(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t instance,
    const char *code,
    ecs_script_runtime_t *eval_runtime);

typedef struct ecs_script_reconcile_t ecs_script_reconcile_t;

ecs_script_reconcile_t* flecs_script_reconcile_begin(
    ecs_world_t *world,
    ecs_entity_t script,
    ecs_script_impl_t *prev,
    ecs_script_impl_t *next,
    bool reset);

void flecs_script_reconcile_commit(
    ecs_script_reconcile_t *plan);

void flecs_script_reconcile_end(
    ecs_script_reconcile_t *plan,
    bool success);

bool flecs_script_reconcile_retained(
    const ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_entity_t src,
    ecs_id_t id);

bool flecs_script_reconcile_unchanged(
    const ecs_script_eval_visitor_t *v,
    const void *node,
    ecs_entity_t src,
    ecs_id_t id,
    const ecs_type_info_t *ti,
    const void *value);

void flecs_script_reconcile_cycle_push(
    ecs_world_t *world);

void flecs_script_reconcile_cycle_pop(
    ecs_world_t *world);

void flecs_script_reconcile_entered(
    const ecs_script_eval_visitor_t *v,
    ecs_entity_t entity);

void flecs_script_report_error(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *name,
    bool failed,
    char *error);

ecs_script_scope_t* flecs_script_scope_new(
    ecs_parser_t *parser);

typedef int (*flecs_script_scope_action_t)(ecs_script_scope_t *scope, void *ctx);

int flecs_script_visit_scopes(
    ecs_script_node_t *node,
    flecs_script_scope_action_t action,
    void *ctx);

int flecs_script_visit_free(
    ecs_script_t *script);

int flecs_script_visit_free_node(
    ecs_script_t *script,
    ecs_script_node_t *node);

ecs_script_vars_t* flecs_script_vars_push(
    ecs_script_vars_t *parent,
    ecs_stack_t *stack,
    ecs_allocator_t *allocator);

void flecs_script_register_builtin_functions(
    ecs_world_t *world);

#ifdef FLECS_SCRIPT_INPUT
void flecs_script_input_to_screen(
    ecs_world_t *world,
    ecs_entity_t entity,
    float local_x,
    float local_y,
    float *screen_x,
    float *screen_y);
#endif

int32_t flecs_script_function_required_params(
    const struct ecs_script_function_t *f);

void flecs_function_import(
    ecs_world_t *world);

typedef EcsScriptConstVar EcsScriptMutVarInit;

extern ECS_COMPONENT_DECLARE(EcsScriptMutVarInit);

/* Relationship from a managed script that an include loaded to each managed
 * script that includes it. The script is unloaded once no script includes it. */
extern ECS_DECLARE(EcsScriptIncludedBy);

extern ECS_DECLARE(EcsScriptReconcileDelete);

void flecs_script_mut_vars_save(
    ecs_world_t *world,
    ecs_entity_t script);

void flecs_script_mut_vars_release(
    ecs_world_t *world,
    ecs_entity_t script);

const ecs_script_mut_var_saved_t* flecs_script_mut_var_saved(
    ecs_world_t *world,
    ecs_id_t tag,
    ecs_entity_t parent,
    const char *name);

/* Returns the value of a global variable, which is either a const or a mut
 * variable. When component is provided it is set to the component that stores
 * the value, which tells const and mut variables apart. */
ecs_value_t flecs_script_global_var_get(
    const ecs_world_t *world,
    ecs_entity_t var,
    ecs_id_t *component);

ecs_entity_t flecs_script_array_type(
    ecs_world_t *world,
    ecs_entity_t elem_type,
    int32_t count);

ecs_entity_t flecs_script_vector_type(
    ecs_world_t *world,
    ecs_entity_t elem_type);

ecs_entity_t flecs_script_map_type(
    ecs_world_t *world,
    ecs_entity_t key_type,
    ecs_entity_t elem_type);

ecs_entity_t flecs_script_kind_component(
    const ecs_world_t *world,
    ecs_entity_t kind);

ecs_entity_t flecs_script_kind_type(
    ecs_world_t *world,
    ecs_entity_t component,
    const void *value);

bool flecs_script_is_anonymous_type(
    const ecs_world_t *world,
    ecs_entity_t type);

const char* flecs_script_stmt(
    ecs_parser_t *parser,
    const char *pos);

/* Set the indentation of the lines of script code to the depth of their scope */
char* flecs_script_reindent(
    const char *code);

void flecs_script_edit_cache_fini(
    ecs_script_impl_t *impl);

void flecs_script_edit_symbol_changed(
    ecs_script_impl_t *impl,
    int32_t symbol,
    ecs_entity_t prev,
    ecs_entity_t entity);

/* Write the shortest decimal string that parses back to the same value. */

/* Same as ecs_ptr_to_expr(), but writes floating point members with the
 * shortest decimal string that roundtrips to the same value. */
char* flecs_script_ptr_to_expr_precise(
    const ecs_world_t *world,
    ecs_entity_t type,
    const void *ptr,
    bool positional);

const char* flecs_script_stmt_w_separator(
    ecs_parser_t *parser,
    const char *pos);

ecs_script_t* flecs_script_parse_init(
    ecs_world_t *world,
    const char *name,
    const char *code,
    ecs_parser_t *parser);

ecs_script_t* flecs_script_parse_nested(
    const ecs_parser_t *outer,
    const char *code,
    const char **next);

int ecs_script_ast_node_to_buf(
    const ecs_script_t *script,
    ecs_script_node_t *node,
    ecs_strbuf_t *buf,
    bool colors,
    int32_t depth);

/* Script functions */
double flecs_lerp(
    double a,
    double b,
    double t);

void FlecsScriptMathPerlinImport(
    ecs_world_t *world);

#endif // FLECS_SCRIPT
#endif // FLECS_SCRIPT_PRIVATE_H
