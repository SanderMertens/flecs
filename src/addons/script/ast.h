/**
 * @file addons/script/ast.h
 * @brief Script AST.
 */

#ifndef FLECS_SCRIPT_AST_H
#define FLECS_SCRIPT_AST_H

typedef enum ecs_script_node_kind_t {
    EcsAstScope,
    EcsAstTag,
    EcsAstComponent,
    EcsAstWithTag,
    EcsAstWithComponent,
    EcsAstWith,
    EcsAstUsing,
    EcsAstModule,
    EcsAstAnnotation,
    EcsAstTemplate,
    EcsAstProp,
    EcsAstMut,
    EcsAstConst,
    EcsAstExportConst,
    EcsAstExportMut,
    EcsAstEntity,
    EcsAstPairScope,
    EcsAstIf,
    EcsAstFor,
    EcsAstInclude,
    EcsAstFunction,
    EcsAstAwait,
    EcsAstTry,
    EcsAstContinue,
    EcsAstBreak,
    EcsAstEmit,
    EcsAstCall,
    EcsAstReturn,
    EcsAstAsync,
    EcsAstWhile,
    EcsAstAssign,
    EcsAstQuery
} ecs_script_node_kind_t;

#define FLECS_SCRIPT_INTERNAL_BITS (63)
#define FLECS_SCRIPT_INTERNAL_EXT ((uint64_t)1 << FLECS_SCRIPT_INTERNAL_BITS)

typedef struct ecs_script_internal_t {
    uint64_t bits;
    const uint64_t *ext;
} ecs_script_internal_t;

typedef struct ecs_script_node_t {
    ecs_script_node_kind_t kind;
    ecs_size_t alloc_size;
    const char *pos;
    const char *end;
    uint64_t input;
    uint64_t direct_input;

    /* Dependencies on computed template consts (secondary bitset) */
    ecs_script_internal_t internal;
    ecs_script_internal_t direct_internal;

    uint64_t enclosing_input;
    ecs_script_internal_t enclosing_internal;

    bool skip;
    int32_t region;
} ecs_script_node_t;

struct ecs_script_scope_t {
    ecs_script_node_t node;
    ecs_vec_t stmts;
    ecs_script_scope_t *parent;
    ecs_script_scope_t *alternative;
    const char *open;
    int32_t scope_slot;

    /* Array with component ids that are added in scope. Used to limit
     * archetype moves. */
    ecs_vec_t components; /* vec<ecs_id_t> */

    ecs_vec_t set_components; /* vec<ecs_id_t> */
};

typedef struct ecs_script_id_t {
    const char *first;
    const char *second;
    ecs_id_t flag;
    ecs_id_t eval;
    ecs_entity_t first_eval;
    ecs_entity_t second_eval;

    /* If first or second refer to a variable, these are the cached variable 
     * stack pointers so we don't have to lookup variables by name. */
    int32_t first_sp; 
    int32_t second_sp;
    int32_t first_symbol;
    int32_t second_symbol;

    /* If first is a template prop with a value type, this is the value type
     * that the resolved type must be accepted by. */
    ecs_entity_t interface;

    /* In case first/second are specified as interpolated strings. */
    ecs_expr_node_t *first_expr;
    ecs_expr_node_t *second_expr;

    /* If first refers to a vector template prop, this is the index expression
     * and the stack pointer of the vector variable. */
    ecs_expr_node_t *index_expr;
    int32_t index_sp;

    /* If true, the lookup result for this id cannot be cached. This is the case
     * for entities that are defined inside of templates, which have different
     * values for each instantiation. */
    bool dynamic;
} ecs_script_id_t;

typedef struct ecs_script_tag_t {
    ecs_script_node_t node;
    ecs_script_id_t id;
    int32_t component_slot;
} ecs_script_tag_t;

typedef struct ecs_script_component_t {
    ecs_script_node_t node;
    ecs_script_id_t id;
    ecs_expr_node_t *expr;
    const char *value_pos;
    const char *value_end;
    int32_t component_slot;
    bool is_collection;
    bool is_partial;
} ecs_script_component_t;

struct ecs_script_entity_t {
    ecs_script_node_t node;
    ecs_script_entity_t *parent;
    const char *kind;
    const char *name;
    bool kind_w_expr;
    bool non_fragmenting_parent;
    bool tree_annot;
    int32_t type_index;
    int32_t base_count;
    ecs_script_scope_t *scope;
    ecs_expr_node_t *name_expr;

    ecs_entity_t eval;
    ecs_entity_t eval_kind;
    int32_t kind_symbol;
    int32_t kind_sp;
    int32_t symbol;
    bool is_type;
    bool is_event;
};

typedef struct ecs_script_with_t {
    ecs_script_node_t node;
    ecs_script_scope_t *expressions;
    ecs_script_scope_t *scope;
} ecs_script_with_t;

typedef struct ecs_script_pair_scope_t {
    ecs_script_node_t node;
    ecs_script_id_t id;
    ecs_script_scope_t *scope;
} ecs_script_pair_scope_t;

typedef struct ecs_script_using_t {
    ecs_script_node_t node;
    const char *name;
    ecs_entity_t eval;
} ecs_script_using_t;

typedef struct ecs_script_module_t {
    ecs_script_node_t node;
    const char *name;
    ecs_entity_t eval;
    int32_t symbol;
} ecs_script_module_t;

typedef struct ecs_script_annot_t {
    ecs_script_node_t node;
    const char *name;
    const char *expr;
} ecs_script_annot_t;

typedef struct ecs_script_template_node_t {
    ecs_script_node_t node;
    const char *name;
    const char *base;
    ecs_entity_t eval_base;
    const char *parent;
    ecs_entity_t eval_parent;
    ecs_script_scope_t* scope;
    int32_t symbol;
    int32_t symbol_offset;
    int32_t symbol_count;
    int32_t root_symbol;
} ecs_script_template_node_t;

#define FLECS_SCRIPT_TYPE_DIMS_MAX (4)

typedef struct ecs_script_type_dim_t {
    int32_t count;
    ecs_expr_node_t *count_expr;
} ecs_script_type_dim_t;

typedef struct ecs_script_type_dims_t {
    ecs_script_type_dim_t dims[FLECS_SCRIPT_TYPE_DIMS_MAX];
    int32_t count;
} ecs_script_type_dims_t;

typedef struct ecs_script_var_node_t {
    ecs_script_node_t node;
    const char *name;
    const char *type;
    ecs_expr_node_t *type_args;
    ecs_script_type_dims_t type_dims;
    ecs_expr_node_t *expr;
    ecs_entity_t eval_type;
    int32_t sp;
    int32_t symbol;
    /* 0 if not cached, otherwise computed slot index + 1 */
    int32_t computed;
    int32_t base_member;
    bool is_await;
    bool is_local_mut;
} ecs_script_var_node_t;

typedef struct ecs_script_await_t {
    ecs_script_node_t node;
    ecs_expr_node_t *expr;
} ecs_script_await_t;

typedef struct ecs_script_continue_t {
    ecs_script_node_t node;
} ecs_script_continue_t;

typedef struct ecs_script_break_t {
    ecs_script_node_t node;
} ecs_script_break_t;

typedef struct ecs_script_call_t {
    ecs_script_node_t node;
    ecs_expr_node_t *expr;
} ecs_script_call_t;

typedef struct ecs_script_return_t {
    ecs_script_node_t node;
    ecs_expr_node_t *expr;
} ecs_script_return_t;

typedef struct ecs_script_emit_t {
    ecs_script_node_t node;
    const char *name;
    ecs_expr_node_t *expr;
    ecs_entity_t event;
    ecs_entity_t eval_type;
    bool has_payload;
} ecs_script_emit_t;

typedef struct ecs_script_catch_t {
    const char *error; /* Error entity to catch. NULL for catch-all clause. */
    ecs_script_scope_t *scope;
    ecs_entity_t eval_error;
    int32_t error_symbol;
} ecs_script_catch_t;

typedef struct ecs_script_try_t {
    ecs_script_node_t node;
    ecs_script_scope_t *try_scope;
    ecs_vec_t catches; /* vec<ecs_script_catch_t> */
} ecs_script_try_t;

typedef struct ecs_script_async_t {
    ecs_script_node_t node;
    ecs_script_scope_t *scope;
    uint64_t restart_input;
    ecs_vec_t events; /* vec<ecs_entity_t>, events awaited by the block */
} ecs_script_async_t;

typedef struct ecs_script_while_t {
    ecs_script_node_t node;
    ecs_expr_node_t *expr;
    ecs_script_scope_t *scope;
} ecs_script_while_t;

#define FLECS_SCRIPT_ASSIGN_INDEX_MAX (8)
#define FLECS_SCRIPT_FN_DEPTH_MAX (64)

typedef struct ecs_script_assign_step_t {
    const char *member;    /* Member path, NULL if step is an index */
    ecs_expr_node_t *index;
    ecs_expr_node_t *index_to;
    int32_t offset;        /* Offset of member(s) in value */
    int32_t elem_size;
    int32_t count;         /* Array size, 0 for vectors */
    int32_t reg;           /* Register with index value, used by IR */
    int32_t reg_to;
    bool is_slice;
} ecs_script_assign_step_t;

#define FLECS_SCRIPT_SLICE_OPEN INT64_MIN

typedef struct ecs_script_assign_t {
    ecs_script_node_t node;
    const char *name;
    ecs_vec_t steps;       /* vec<ecs_script_assign_step_t> */
    ecs_expr_node_t *expr;
    ecs_expr_node_t *entity; /* Entity expression if first step is a component */
    int32_t entity_reg;    /* Register with entity value, used by IR */
    ecs_entity_t eval_type;
    ecs_entity_t root_type;
    ecs_entity_t component;
    ecs_entity_t global;
    int32_t offset;
    int32_t sp;
    bool parent;
    bool local;
    bool compound;
    bool append;
    bool slice;
} ecs_script_assign_t;

typedef struct ecs_script_if_t {
    ecs_script_node_t node;
    ecs_script_scope_t *if_true;
    ecs_script_scope_t *if_false;
    ecs_expr_node_t *expr;
} ecs_script_if_t;

#ifndef FLECS_SCRIPT_FOR_VAR_MAX
#define FLECS_SCRIPT_FOR_VAR_MAX (16)
#endif

typedef struct ecs_script_query_bind_t {
    int32_t var;
    int32_t sp;
} ecs_script_query_bind_t;

typedef struct ecs_script_query_node_t {
    ecs_script_node_t node;
    const char *name;
    char *expr;
    const char *expr_pos;
    char *unresolved;
    ecs_query_t *query;
    ecs_script_query_bind_t binds[FLECS_SCRIPT_QUERY_BIND_MAX];
    int32_t bind_count;
    uint64_t input;
    int32_t sp;
    int32_t query_slot;
    int32_t computed;
} ecs_script_query_node_t;

typedef struct ecs_script_for_t {
    ecs_script_node_t node;
    const char *loop_vars[FLECS_SCRIPT_FOR_VAR_MAX];
    int32_t loop_var_sp[FLECS_SCRIPT_FOR_VAR_MAX];
    int32_t loop_var_count;
    ecs_script_query_node_t *query;
    int32_t query_sp;
    ecs_expr_node_t *from;
    ecs_expr_node_t *to;
    ecs_expr_node_t *expr;
    ecs_script_scope_t *scope;
    int32_t for_slot;
    bool sequential;
} ecs_script_for_t;

typedef struct ecs_script_include_t {
    ecs_script_node_t node;
    const char *filename;
} ecs_script_include_t;

typedef struct ecs_script_fn_param_t {
    ecs_script_node_t node;
    const char *name;
    const char *type;
    ecs_expr_node_t *type_args;
    ecs_script_type_dims_t type_dims;
    ecs_entity_t eval_type;
    int32_t sp;
} ecs_script_fn_param_t;

typedef struct ecs_script_function_node_t {
    ecs_script_node_t node;
    ecs_script_node_t return_type_node;
    const char *name;
    const char *return_type;
    ecs_expr_node_t *return_type_args;
    ecs_script_type_dims_t return_type_dims;
    ecs_vec_t params;
    ecs_script_scope_t *body;
    ecs_entity_t eval_return_type;
    int32_t symbol;
    bool is_mut;
    bool is_simple;
} ecs_script_function_node_t;

bool flecs_scope_is_empty(
    ecs_script_scope_t *scope);

const char* flecs_script_node_kind_str(
    const ecs_script_node_t *node);

ecs_script_entity_t* flecs_script_insert_entity(
    ecs_parser_t *parser,
    const char *name);

ecs_script_pair_scope_t* flecs_script_insert_pair_scope(
    ecs_parser_t *parser,
    const char *first,
    const char *second);

ecs_script_with_t* flecs_script_insert_with(
    ecs_parser_t *parser);

ecs_script_using_t* flecs_script_insert_using(
    ecs_parser_t *parser,
    const char *name);

ecs_script_module_t* flecs_script_insert_module(
    ecs_parser_t *parser,
    const char *name);

ecs_script_template_node_t* flecs_script_insert_template(
    ecs_parser_t *parser,
    const char *name);

ecs_script_annot_t* flecs_script_insert_annot(
    ecs_parser_t *parser,
    const char *name,
    const char *expr);

ecs_script_var_node_t* flecs_script_insert_var(
    ecs_parser_t *parser,
    const char *name);

ecs_script_await_t* flecs_script_insert_await(
    ecs_parser_t *parser);

ecs_script_continue_t* flecs_script_insert_continue(
    ecs_parser_t *parser);

ecs_script_break_t* flecs_script_insert_break(
    ecs_parser_t *parser);

ecs_script_call_t* flecs_script_insert_call(
    ecs_parser_t *parser);

ecs_script_return_t* flecs_script_insert_return(
    ecs_parser_t *parser);

ecs_script_emit_t* flecs_script_insert_emit(
    ecs_parser_t *parser,
    const char *name);

ecs_script_try_t* flecs_script_insert_try(
    ecs_parser_t *parser);

ecs_script_catch_t* flecs_script_try_add_catch(
    ecs_parser_t *parser,
    ecs_script_try_t *stmt);

ecs_script_tag_t* flecs_script_insert_tag(
    ecs_parser_t *parser,
    const char *name);

ecs_script_tag_t* flecs_script_insert_pair_tag(
    ecs_parser_t *parser,
    const char *first,
    const char *second);

ecs_script_component_t* flecs_script_insert_component(
    ecs_parser_t *parser,
    const char *name);

ecs_script_component_t* flecs_script_insert_pair_component(
    ecs_parser_t *parser,
    const char *first,
    const char *second);

ecs_script_if_t* flecs_script_insert_if(
    ecs_parser_t *parser);

ecs_script_async_t* flecs_script_insert_async(
    ecs_parser_t *parser);

ecs_script_while_t* flecs_script_insert_while(
    ecs_parser_t *parser);

ecs_script_assign_t* flecs_script_insert_assign(
    ecs_parser_t *parser,
    const char *name);

ecs_script_for_t* flecs_script_insert_for(
    ecs_parser_t *parser);

ecs_script_query_node_t* flecs_script_insert_query(
    ecs_parser_t *parser,
    const char *name);

ecs_script_include_t* flecs_script_insert_include(
    ecs_parser_t *parser,
    const char *filename);

ecs_script_function_node_t* flecs_script_insert_function(
    ecs_parser_t *parser,
    const char *name);

#endif
