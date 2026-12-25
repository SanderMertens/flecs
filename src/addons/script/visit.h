/**
 * @file addons/script/visit.h
 * @brief Script AST visitor utilities.
 */

#ifndef FLECS_SCRIPT_VISIT_H
#define FLECS_SCRIPT_VISIT_H

typedef struct ecs_script_visit_t ecs_script_visit_t;

/* The runner tracks both scope nodes and statement nodes on the frame stack.
 * For deeply nested scopes this requires roughly 2x the parser nesting depth,
 * plus the root scope node. */
#define ECS_SCRIPT_VISIT_MAX_DEPTH ((ECS_PARSER_MAX_RECURSION_DEPTH * 2) + 4)

struct ecs_script_visit_t {
    ecs_script_impl_t *script;
    ecs_script_scope_t *scope;
    ecs_script_node_t *node, *prev, *next;
};

#endif
