/**
 * @file addons/script/ast.h
 * @brief Script AST.
 */

#ifndef FLECS_SCRIPT_AST_H
#define FLECS_SCRIPT_AST_H

#define FLECS_SCRIPT_FN_DEPTH_MAX (64)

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
