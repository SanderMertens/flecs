/**
 * @file addons/parser/parser.h
 * @brief Parser addon.
 */

#ifndef FLECS_PARSER_H
#define FLECS_PARSER_H

#include "../../private_api.h"

#ifdef FLECS_PARSER

typedef struct ecs_script_impl_t ecs_script_impl_t;

#ifndef ECS_PARSER_MAX_RECURSION_DEPTH
#define ECS_PARSER_MAX_RECURSION_DEPTH (64)
#endif
#define ECS_PARSER_MAX_EXPR_CHAIN_DEPTH (ECS_PARSER_MAX_RECURSION_DEPTH * 8)

typedef struct ecs_parser_t ecs_parser_t;

#include "tokenizer.h"

struct ecs_parser_t {
    const char *name;
    const char *code;

    const char *pos;
    const char *fixed_pos;
    const char *stmt_pos;
    ecs_token_scan_t last_scan;
    const char *token_ends[8];
    int32_t token_ends_i;
    const char *expr_pos;
    const char *expr_end;
    char *token_cur;
    char *token_end;
    char *token_keep;
    bool significant_newline;
    bool merge_variable_members;
    bool async_scope;
    int16_t scope_depth;
    int16_t expr_depth;
    int16_t elem_depth;
    int16_t chain_depth;

    ecs_world_t *world;

    /* For script parser */
    ecs_script_impl_t *script;
    struct ecs_script_scope_t *scope;
    struct ecs_script_entity_t *member_struct; /* Struct with members in () */

    /* For term parser */
    ecs_term_t *term;
    ecs_oper_kind_t extra_oper;
    ecs_term_ref_t *extra_args;
};

#endif

#endif
