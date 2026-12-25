/**
 * @file addons/script/expr/ast.h
 * @brief Script expression AST.
 */

#ifndef FLECS_SCRIPT_EXPR_AST_H
#define FLECS_SCRIPT_EXPR_AST_H

#define FLECS_EXPR_SWIZZLE_MAX (16)

typedef enum ecs_expr_node_kind_t {
    EcsExprValue,
    EcsExprInterpolatedString,
    EcsExprInitializer,
    EcsExprEmptyInitializer,
    EcsExprUnary,
    EcsExprBinary,
    EcsExprIdentifier,
    EcsExprVariable,
    EcsExprGlobalVariable,
    EcsExprFunction,
    EcsExprMethod,
    EcsExprTemplate,
    EcsExprMember,
    EcsExprSwizzle,
    EcsExprElement,
    EcsExprComponent,
    EcsExprHas,
    EcsExprCast,
    EcsExprCastNumber,
    EcsExprMatch,
    EcsExprRange,
    EcsExprNew,
    EcsExprScript,
    EcsExprLambda,
    EcsExprIterate,
    EcsExprSlice,
    EcsExprMutate
} ecs_expr_node_kind_t;

struct ecs_expr_node_t {
    ecs_expr_node_kind_t kind;
    ecs_size_t alloc_size;
    bool is_number;
    ecs_entity_t type;
    const ecs_type_info_t *type_info;
    const char *pos;
    const char *end;
};

typedef struct ecs_expr_value_node_t {
    ecs_expr_node_t node;
    void *ptr;
    ecs_expr_small_value_t storage;
} ecs_expr_value_node_t;

typedef struct ecs_expr_format_t {
    ecs_expr_node_t *width;
    ecs_expr_node_t *precision;
    char fill;
    char alignment;
    char notation;
    bool sign;
    bool leading_zero;
    bool is_present;
} ecs_expr_format_t;

typedef struct ecs_expr_fragment_t {
    char *text;
    ecs_expr_node_t *expr;
    ecs_expr_format_t format;
} ecs_expr_fragment_t;

typedef struct ecs_expr_interpolated_string_t {
    ecs_expr_node_t node;
    char *value;              /* modified by parser */
    char *buffer;             /* for storing expr tokens */
    ecs_size_t buffer_size;
    ecs_vec_t fragments;
} ecs_expr_interpolated_string_t;

typedef struct ecs_expr_initializer_element_t {
    const char *member;
    ecs_expr_node_t *key;
    ecs_expr_node_t *value;
    uintptr_t offset;
} ecs_expr_initializer_element_t;

typedef struct ecs_expr_initializer_t {
    ecs_expr_node_t node;
    ecs_vec_t elements;
    const ecs_type_info_t *elem_ti;
    bool is_collection;
    bool is_dynamic;
    bool is_partial;
} ecs_expr_initializer_t;

typedef struct ecs_expr_variable_t {
    ecs_expr_node_t node;
    const char *name;
    ecs_entity_t global; /* Entity of the global variable, if any */
    ecs_id_t global_component; /* Component that stores the global value. Is
                                * EcsScriptConstVar or EcsScriptMutVar. */
    int32_t sp; /* For fast variable lookups */
    bool owns_name; /* Whether name is allocated with script allocator */
} ecs_expr_variable_t;

typedef struct ecs_expr_identifier_t {
    ecs_expr_node_t node;
    const char *value;
    ecs_expr_node_t *expr;
    int32_t symbol;
} ecs_expr_identifier_t;

typedef struct ecs_expr_unary_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *expr;
    ecs_token_kind_t operator;
} ecs_expr_unary_t;

typedef enum ecs_expr_concat_kind_t {
    EcsExprConcatNone,
    EcsExprConcatString,
    EcsExprConcatVector,
    EcsExprConcatMap
} ecs_expr_concat_kind_t;

typedef int (*flecs_value_binary_t)(const void *left, const void *right,
    void *out, ecs_token_kind_t operator);

typedef struct ecs_expr_binary_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    ecs_expr_node_t *right;
    ecs_token_kind_t operator;
    flecs_value_binary_t number_op;

    /* For vector operations */
    ecs_entity_t vector_type;
    int32_t vector_count;

    /* For concatenation */
    ecs_expr_concat_kind_t concat;
    const ecs_type_info_t *concat_elem_ti;
    ecs_type_kind_t left_kind;
    ecs_type_kind_t right_kind;
    int32_t left_array_count;
    int32_t right_array_count;
} ecs_expr_binary_t;

typedef struct ecs_expr_member_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    const char *member_name;
    uintptr_t offset;
} ecs_expr_member_t;

typedef struct ecs_expr_swizzle_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    const char *name;
    int32_t count;
    const ecs_type_info_t *elem_ti;
    uint16_t src[FLECS_EXPR_SWIZZLE_MAX];
    uint16_t dst[FLECS_EXPR_SWIZZLE_MAX];
    bool expand;
} ecs_expr_swizzle_t;

typedef struct ecs_expr_function_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    ecs_expr_initializer_t *args;
    const char *function_name;
    ecs_function_calldata_t calldata;
    uint64_t dyn_input;
    bool is_stmt;
} ecs_expr_function_t;

typedef struct ecs_expr_element_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    ecs_expr_node_t *index;
    const char *second;
    ecs_id_t component;
    uint64_t dyn_input;
    ecs_size_t elem_size;
    int32_t elem_count;
    ecs_type_kind_t collection_kind;
} ecs_expr_element_t;

typedef struct ecs_expr_has_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    ecs_expr_node_t *first;
    ecs_expr_node_t *second;
    ecs_id_t id;
    uint64_t dyn_input;
} ecs_expr_has_t;

typedef void (*flecs_expr_cast_t)(void *dst, const void *src);

typedef struct ecs_expr_cast_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *expr;
    flecs_expr_cast_t cast;
} ecs_expr_cast_t;

typedef struct ecs_expr_match_element_t {
    ecs_expr_node_t *compare;
    ecs_expr_node_t *expr; /* NULL if pattern shares expr with next element */
} ecs_expr_match_element_t;

typedef struct ecs_expr_match_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *expr;
    ecs_vec_t elements;
    ecs_expr_match_element_t any;
    bool is_conditional;
} ecs_expr_match_t;

typedef struct ecs_expr_range_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *from;
    ecs_expr_node_t *to;
} ecs_expr_range_t;

typedef struct ecs_expr_slice_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    ecs_expr_node_t *from;
    ecs_expr_node_t *to;
    const ecs_type_info_t *elem_ti;
    ecs_type_kind_t collection_kind;
    int32_t array_count;
} ecs_expr_slice_t;

typedef enum ecs_expr_mutate_kind_t {
    EcsExprMutatePush,
    EcsExprMutatePop,
    EcsExprMutateInsert,
    EcsExprMutateRemove,
    EcsExprMutateClear
} ecs_expr_mutate_kind_t;

typedef struct ecs_expr_mutate_t {
    ecs_expr_node_t node;
    ecs_expr_initializer_t *args;
    struct ecs_script_assign_t *assign;
    char *name;
    const char *function_name;
    ecs_expr_mutate_kind_t kind;
    ecs_entity_t elem_type;
    const ecs_type_info_t *elem_ti;
    ecs_entity_t key_type;
    bool is_map;
    bool is_stmt;
} ecs_expr_mutate_t;

typedef struct ecs_expr_new_t {
    ecs_expr_node_t node;
    ecs_script_entity_t *entity;
} ecs_expr_new_t;

typedef struct ecs_expr_script_t {
    ecs_expr_node_t node;
    ecs_script_t *script;
} ecs_expr_script_t;

#define FLECS_EXPR_LAMBDA_PARAM_MAX (3)

typedef struct ecs_expr_lambda_t {
    ecs_expr_node_t node;
    const char *params[FLECS_EXPR_LAMBDA_PARAM_MAX];
    int32_t param_count;
    ecs_expr_node_t *body;
} ecs_expr_lambda_t;

typedef enum ecs_expr_iterate_kind_t {
    EcsExprIterateMap,
    EcsExprIterateMapValues,
    EcsExprIterateFilter,
    EcsExprIterateReduce,
    EcsExprIterateSum,
    EcsExprIterateMin,
    EcsExprIterateMax,
    EcsExprIterateAny,
    EcsExprIterateAll,
    EcsExprIterateCount,
    EcsExprIterateContains,
    EcsExprIterateIndexOf,
    EcsExprIterateFirst,
    EcsExprIterateLast,
    EcsExprIterateReverse,
    EcsExprIterateSort
} ecs_expr_iterate_kind_t;

typedef struct ecs_expr_iterate_t {
    ecs_expr_node_t node;
    ecs_expr_node_t *left;
    ecs_expr_node_t *init;
    ecs_expr_lambda_t *lambda;
    const char *function_name;
    ecs_expr_iterate_kind_t kind;
    ecs_type_kind_t collection_kind;
    ecs_entity_t acc_type;
    ecs_entity_t key_type;
    ecs_entity_t elem_type;
    const ecs_type_info_t *elem_ti;
    flecs_value_binary_t op;
    int32_t array_count;
    int32_t sp;
    int8_t acc_var;
    int8_t key_var;
    int8_t elem_var;
} ecs_expr_iterate_t;

ecs_expr_node_t* flecs_expr_fragment_expr(
    const ecs_expr_fragment_t *fragment);

ecs_expr_cast_t* flecs_expr_cast_fn(
    ecs_script_t *script,
    ecs_expr_node_t *expr,
    ecs_entity_t type,
    flecs_expr_cast_t fn);

#define flecs_expr_ast_from(script, node, T, kind)\
    (T*)flecs_expr_ast_from_(script, node, ECS_SIZEOF(T), kind)

void* flecs_expr_ast_from_(
    ecs_script_t *script,
    const ecs_expr_node_t *node,
    ecs_size_t size,
    ecs_expr_node_kind_t kind);

ecs_expr_value_node_t* flecs_expr_value_from(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    ecs_entity_t type);

ecs_expr_variable_t* flecs_expr_variable_from(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    const char *name);

ecs_expr_member_t* flecs_expr_member_from(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    const char *name);

ecs_expr_swizzle_t* flecs_expr_swizzle_from(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    ecs_expr_node_t *left,
    const char *name);

ecs_expr_value_node_t* flecs_expr_bool(
    ecs_parser_t *parser,
    bool value);

ecs_expr_value_node_t *flecs_expr_char(
    ecs_parser_t *parser,
    const char *value);

ecs_expr_value_node_t* flecs_expr_int(
    ecs_parser_t *parser,
    int64_t value);

ecs_expr_value_node_t* flecs_expr_uint(
    ecs_parser_t *parser,
    uint64_t value);

ecs_expr_value_node_t* flecs_expr_float(
    ecs_parser_t *parser,
    double value);

ecs_expr_value_node_t* flecs_expr_string(
    ecs_parser_t *parser,
    const char *value);

ecs_expr_interpolated_string_t* flecs_expr_interpolated_string(
    ecs_parser_t *parser,
    const char *value);

ecs_expr_initializer_t* flecs_expr_initializer(
    ecs_parser_t *parser);

ecs_expr_identifier_t* flecs_expr_identifier(
    ecs_parser_t *parser,
    const char *value);

ecs_expr_variable_t* flecs_expr_variable(
    ecs_parser_t *parser,
    const char *value);

ecs_expr_unary_t* flecs_expr_unary(
    ecs_parser_t *parser);

ecs_expr_binary_t* flecs_expr_binary(
    ecs_parser_t *parser);

ecs_expr_member_t* flecs_expr_member(
    ecs_parser_t *parser);

ecs_expr_function_t* flecs_expr_function(
    ecs_parser_t *parser);

ecs_expr_element_t* flecs_expr_element(
    ecs_parser_t *parser);

ecs_expr_has_t* flecs_expr_has(
    ecs_parser_t *parser);

ecs_expr_match_t* flecs_expr_match(
    ecs_parser_t *parser);

ecs_expr_range_t* flecs_expr_range(
    ecs_parser_t *parser);

ecs_expr_slice_t* flecs_expr_slice(
    ecs_parser_t *parser);

ecs_expr_new_t* flecs_expr_new(
    ecs_parser_t *parser);

ecs_expr_script_t* flecs_expr_script(
    ecs_parser_t *parser);

ecs_expr_lambda_t* flecs_expr_lambda(
    ecs_parser_t *parser);

ecs_expr_iterate_t* flecs_expr_iterate_from(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    ecs_expr_iterate_kind_t kind);

ecs_expr_mutate_t* flecs_expr_mutate_from(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    ecs_expr_mutate_kind_t kind);

ecs_script_vars_t* flecs_expr_iterate_vars_push(
    ecs_world_t *world,
    ecs_expr_iterate_t *node,
    const ecs_script_vars_t *parent);

bool flecs_expr_explicit_cast_allowed(
    ecs_world_t *world,
    ecs_entity_t from,
    ecs_entity_t to);

ecs_expr_cast_t* flecs_expr_cast(
    ecs_script_t *script,
    ecs_expr_node_t *node,
    ecs_entity_t type);

#endif
