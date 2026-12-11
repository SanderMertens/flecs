/**
 * @file addons/script/ast.c
 * @brief Script AST implementation.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT
#include "script.h"

#define flecs_ast_new(parser, T, kind)\
    (T*)flecs_ast_new_(parser, ECS_SIZEOF(T), kind)
#define flecs_ast_vec(parser, vec, T) \
    ecs_vec_init_t(&parser->script->allocator, &vec, T*, 0)
#define flecs_ast_insert(parser, T, kind)\
    (T*)flecs_ast_insert_(parser, ECS_SIZEOF(T), kind)

static void* flecs_ast_new_(
    ecs_parser_t *parser,
    ecs_size_t size, 
    ecs_script_node_kind_t kind)
{
    ecs_assert(parser->script != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_allocator_t *a = &parser->script->allocator;
    ecs_script_node_t *result = flecs_calloc_w_dbg_info(
        a, size, "ecs_script_node_t");
    result->kind = kind;
    result->alloc_size = size;
    result->pos = parser->stmt_pos ? parser->stmt_pos : parser->pos;
    return result;
}

static void* flecs_ast_insert_(
    ecs_parser_t *parser,
    ecs_size_t size,
    ecs_script_node_kind_t kind)
{
    ecs_script_scope_t *scope = parser->scope;
    ecs_assert(scope != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_script_node_t *result = flecs_ast_new_(parser, size, kind);
    ecs_vec_append_t(&parser->script->allocator, &scope->stmts,
        ecs_script_node_t*)[0] = result;
    return result;
}

ecs_script_scope_t* flecs_script_scope_new(
    ecs_parser_t *parser)
{
    ecs_script_scope_t *result = flecs_ast_new(
        parser, ecs_script_scope_t, EcsAstScope);
    flecs_ast_vec(parser, result->stmts, ecs_script_node_t);
    ecs_vec_init_t(NULL, &result->components, ecs_id_t, 0);
    ecs_vec_init_t(NULL, &result->set_components, ecs_id_t, 0);
    result->parent = parser->scope;
    result->scope_slot = -1;
    return result;
}

bool flecs_scope_is_empty(
    ecs_script_scope_t *scope)
{
    return ecs_vec_count(&scope->stmts) == 0;
}

static void flecs_script_name_to_expr(
    ecs_parser_t *parser,
    const char *name,
    ecs_expr_node_t** out)
{
    if (name && flecs_string_is_interpolated(name)) {
        *out = (ecs_expr_node_t*)flecs_expr_interpolated_string(parser, name);
    }
}

/* Entity names cannot be paths (a.b). Interpolated expressions in a name can
 * contain any valid expression, which may include '.' characters. */
static bool flecs_script_name_is_path(
    const char *name)
{
    if (!name) {
        return false;
    }

    int32_t depth = 0;
    const char *ptr;
    for (ptr = name; ptr[0]; ptr ++) {
        if (ptr[0] == '\\') {
            if (ptr[1]) {
                ptr ++;
            }

            continue;
        }

        if (ptr[0] == '{') {
            depth ++;
        } else if (ptr[0] == '}') {
            if (depth) {
                depth --;
            }
        } else if (!depth && ptr[0] == '.') {
            return true;
        }
    }

    return false;
}

ecs_script_entity_t* flecs_script_insert_entity(
    ecs_parser_t *parser,
    const char *name)
{
    if (flecs_script_name_is_path(name)) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, parser->pos),
            "invalid path '%s' in entity name", name);
        return NULL;
    }

    ecs_script_entity_t *result = flecs_ast_insert(
        parser, ecs_script_entity_t, EcsAstEntity);
    result->symbol = -1;
    result->kind_symbol = -1;
    result->kind_sp = -1;

    if (name && !ecs_os_strcmp(name, "_")) {
        name = NULL;
    }

    result->name = name;

    flecs_script_name_to_expr(parser, name, &result->name_expr);

    result->scope = flecs_script_scope_new(parser);
    return result;
}

static void flecs_script_set_id(
    ecs_parser_t *parser,
    ecs_script_id_t *id,
    const char *first,
    const char *second)
{
    ecs_assert(first != NULL, ECS_INTERNAL_ERROR, NULL);
    id->first = first;
    id->second = second;
    id->first_sp = -1;
    id->second_sp = -1;
    id->index_sp = -1;
    id->first_symbol = -1;
    id->second_symbol = -1;

    flecs_script_name_to_expr(parser, first, &id->first_expr);
    flecs_script_name_to_expr(parser, second, &id->second_expr);
    id->dynamic = id->first_expr || id->second_expr;
}

ecs_script_pair_scope_t* flecs_script_insert_pair_scope(
    ecs_parser_t *parser,
    const char *first,
    const char *second)
{
    ecs_script_pair_scope_t *result = flecs_ast_insert(
        parser, ecs_script_pair_scope_t, EcsAstPairScope);

    flecs_script_set_id(parser, &result->id, first, second);

    result->scope = flecs_script_scope_new(parser);
    return result;
}

ecs_script_tag_t* flecs_script_insert_pair_tag(
    ecs_parser_t *parser,
    const char *first,
    const char *second)
{
    ecs_script_tag_t *result = flecs_ast_insert(
        parser, ecs_script_tag_t, EcsAstTag);
    result->component_slot = -1;

    flecs_script_set_id(parser, &result->id, first, second);

    return result;
}

ecs_script_tag_t* flecs_script_insert_tag(
    ecs_parser_t *parser,
    const char *name)
{
    return flecs_script_insert_pair_tag(parser, name, NULL);
}

ecs_script_component_t* flecs_script_insert_pair_component(
    ecs_parser_t *parser,
    const char *first,
    const char *second)
{
    ecs_script_component_t *result = flecs_ast_insert(
        parser, ecs_script_component_t, EcsAstComponent);
    result->component_slot = -1;
    result->value_pos = parser->expr_pos;
    result->value_end = parser->expr_end;

    flecs_script_set_id(parser, &result->id, first, second);

    return result;
}

ecs_script_component_t* flecs_script_insert_component(
    ecs_parser_t *parser,
    const char *name)
{
    return flecs_script_insert_pair_component(parser, name, NULL);
}

ecs_script_with_t* flecs_script_insert_with(
    ecs_parser_t *parser)
{
    ecs_script_with_t *result = flecs_ast_insert(
        parser, ecs_script_with_t, EcsAstWith);

    result->expressions = flecs_script_scope_new(parser);
    result->scope = flecs_script_scope_new(parser);
    return result;
}

ecs_script_using_t* flecs_script_insert_using(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_using_t *result = flecs_ast_insert(
        parser, ecs_script_using_t, EcsAstUsing);

    result->name = name;
    return result;
}

ecs_script_module_t* flecs_script_insert_module(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_module_t *result = flecs_ast_insert(
        parser, ecs_script_module_t, EcsAstModule);

    result->name = name;
    result->symbol = -1;
    return result;
}

ecs_script_annot_t* flecs_script_insert_annot(
    ecs_parser_t *parser,
    const char *name,
    const char *expr)
{
    ecs_script_annot_t *result = flecs_ast_insert(
        parser, ecs_script_annot_t, EcsAstAnnotation);

    result->name = name;
    result->expr = expr;
    return result;
}

ecs_script_template_node_t* flecs_script_insert_template(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_template_node_t *result = flecs_ast_insert(
        parser, ecs_script_template_node_t, EcsAstTemplate);
    result->symbol = -1;
    result->symbol_offset = -1;
    result->symbol_count = -1;
    result->root_symbol = -1;
    result->name = name;
    result->scope = flecs_script_scope_new(parser);
    return result;
}

ecs_script_var_node_t* flecs_script_insert_var(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_var_node_t *result = flecs_ast_insert(
        parser, ecs_script_var_node_t, EcsAstConst);
    result->sp = -1;
    result->symbol = -1;
    result->name = name;
    return result;
}

ecs_script_await_t* flecs_script_insert_await(
    ecs_parser_t *parser)
{
    return flecs_ast_insert(parser, ecs_script_await_t, EcsAstAwait);
}

ecs_script_async_t* flecs_script_insert_async(
    ecs_parser_t *parser)
{
    ecs_script_async_t *result = flecs_ast_insert(
        parser, ecs_script_async_t, EcsAstAsync);
    result->scope = flecs_script_scope_new(parser);
    ecs_vec_init_t(&parser->script->allocator, &result->events, ecs_entity_t, 0);
    return result;
}

ecs_script_while_t* flecs_script_insert_while(
    ecs_parser_t *parser)
{
    ecs_script_while_t *result = flecs_ast_insert(
        parser, ecs_script_while_t, EcsAstWhile);
    result->scope = flecs_script_scope_new(parser);
    return result;
}

ecs_script_assign_t* flecs_script_insert_assign(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_assign_t *result = flecs_ast_insert(
        parser, ecs_script_assign_t, EcsAstAssign);
    ecs_vec_init_t(&parser->script->allocator, &result->steps,
        ecs_script_assign_step_t, 0);
    result->name = name;
    result->sp = -1;
    return result;
}

ecs_script_continue_t* flecs_script_insert_continue(
    ecs_parser_t *parser)
{
    return flecs_ast_insert(parser, ecs_script_continue_t, EcsAstContinue);
}

ecs_script_call_t* flecs_script_insert_call(
    ecs_parser_t *parser)
{
    return flecs_ast_insert(parser, ecs_script_call_t, EcsAstCall);
}

ecs_script_return_t* flecs_script_insert_return(
    ecs_parser_t *parser)
{
    return flecs_ast_insert(parser, ecs_script_return_t, EcsAstReturn);
}

ecs_script_emit_t* flecs_script_insert_emit(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_emit_t *result = flecs_ast_insert(
        parser, ecs_script_emit_t, EcsAstEmit);
    result->name = name;
    return result;
}

ecs_script_break_t* flecs_script_insert_break(
    ecs_parser_t *parser)
{
    return flecs_ast_insert(parser, ecs_script_break_t, EcsAstBreak);
}

ecs_script_try_t* flecs_script_insert_try(
    ecs_parser_t *parser)
{
    ecs_script_try_t *result = flecs_ast_insert(
        parser, ecs_script_try_t, EcsAstTry);
    result->try_scope = flecs_script_scope_new(parser);
    ecs_vec_init_t(&parser->script->allocator, &result->catches,
        ecs_script_catch_t, 0);
    return result;
}

ecs_script_catch_t* flecs_script_try_add_catch(
    ecs_parser_t *parser,
    ecs_script_try_t *stmt)
{
    ecs_script_catch_t *result = ecs_vec_append_t(
        &parser->script->allocator, &stmt->catches, ecs_script_catch_t);
    ecs_os_zeromem(result);
    result->error_symbol = -1;
    result->scope = flecs_script_scope_new(parser);
    return result;
}

ecs_script_if_t* flecs_script_insert_if(
    ecs_parser_t *parser)
{
    ecs_script_if_t *result = flecs_ast_insert(
        parser, ecs_script_if_t, EcsAstIf);
    result->if_true = flecs_script_scope_new(parser);
    result->if_false = flecs_script_scope_new(parser);
    return result;
}

ecs_script_for_t* flecs_script_insert_for(
    ecs_parser_t *parser)
{
    ecs_script_for_t *result = flecs_ast_insert(
        parser, ecs_script_for_t, EcsAstFor);
    for (int32_t i = 0; i < FLECS_SCRIPT_FOR_VAR_MAX; i ++) {
        result->loop_var_sp[i] = -1;
    }
    result->query_sp = -1;
    result->for_slot = -1;
    result->scope = flecs_script_scope_new(parser);
    return result;
}

ecs_script_query_node_t* flecs_script_insert_query(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_query_node_t *result = flecs_ast_insert(
        parser, ecs_script_query_node_t, EcsAstQuery);
    result->name = name;
    result->sp = -1;
    result->query_slot = -1;
    return result;
}

ecs_script_include_t* flecs_script_insert_include(
    ecs_parser_t *parser,
    const char *filename)
{
    ecs_script_include_t *result = flecs_ast_insert(
        parser, ecs_script_include_t, EcsAstInclude);
    result->filename = filename;
    return result;
}

ecs_script_function_node_t* flecs_script_insert_function(
    ecs_parser_t *parser,
    const char *name)
{
    ecs_script_function_node_t *result = flecs_ast_insert(
        parser, ecs_script_function_node_t, EcsAstFunction);
    result->symbol = -1;
    result->name = name;
    result->body = flecs_script_scope_new(parser);
    ecs_vec_init_t(&parser->script->allocator, &result->params,
        ecs_script_fn_param_t, 0);
    return result;
}

int flecs_script_visit_scopes(
    ecs_script_node_t *node,
    flecs_script_scope_action_t action,
    void *ctx)
{
    ecs_script_scope_t *scopes[2] = {0};
    switch (node->kind) {
    case EcsAstEntity:
        scopes[0] = ((ecs_script_entity_t*)node)->scope;
        break;
    case EcsAstWith:
        scopes[0] = ((ecs_script_with_t*)node)->expressions;
        scopes[1] = ((ecs_script_with_t*)node)->scope;
        break;
    case EcsAstTemplate:
        scopes[0] = ((ecs_script_template_node_t*)node)->scope;
        break;
    case EcsAstPairScope:
        scopes[0] = ((ecs_script_pair_scope_t*)node)->scope;
        break;
    case EcsAstIf:
        scopes[0] = ((ecs_script_if_t*)node)->if_true;
        scopes[1] = ((ecs_script_if_t*)node)->if_false;
        break;
    case EcsAstFor:
        scopes[0] = ((ecs_script_for_t*)node)->scope;
        break;
    case EcsAstFunction:
        scopes[0] = ((ecs_script_function_node_t*)node)->body;
        break;
    case EcsAstAsync:
        scopes[0] = ((ecs_script_async_t*)node)->scope;
        break;
    case EcsAstWhile:
        scopes[0] = ((ecs_script_while_t*)node)->scope;
        break;
    case EcsAstTry: {
        ecs_script_try_t *stmt = (ecs_script_try_t*)node;
        int result = stmt->try_scope ? action(stmt->try_scope, ctx) : 0;
        if (result) {
            return result;
        }

        ecs_script_catch_t *catches = ecs_vec_first(&stmt->catches);
        for (int32_t i = 0; i < ecs_vec_count(&stmt->catches); i ++) {
            result = catches[i].scope ? action(catches[i].scope, ctx) : 0;
            if (result) {
                return result;
            }
        }

        return 0;
    }
    default:
        break;
    }
    for (int32_t i = 0; i < 2; i ++) {
        int result = scopes[i] ? action(scopes[i], ctx) : 0;
        if (result) {
            return result;
        }
    }

    return 0;
}

static bool flecs_script_ast_is_mutable(
    const ecs_script_t *script)
{
    ecs_script_impl_t *impl = flecs_script_impl(
        ECS_CONST_CAST(ecs_script_t*, script));
    if (impl->compiled) {
        ecs_err("cannot modify the AST of a script that has been evaluated");
        return false;
    }

    return true;
}

static char* flecs_script_ast_own(
    ecs_script_impl_t *impl,
    char *str)
{
    ecs_vec_append_t(NULL, &impl->ast_strings, char*)[0] = str;
    return str;
}

static int flecs_script_ast_set_parent(
    ecs_script_scope_t *scope,
    void *ctx)
{
    scope->parent = ctx;
    return 0;
}

static int16_t flecs_script_ast_scope_depth(
    const ecs_script_scope_t *scope)
{
    int16_t depth = 0;
    while ((scope = scope->parent)) {
        depth ++;
    }

    return depth;
}

ecs_script_scope_t* ecs_script_ast_root(
    const ecs_script_t *script)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_impl(ECS_CONST_CAST(ecs_script_t*, script))->root;
error:
    return NULL;
}

const char* ecs_script_ast_node_kind_str(
    const ecs_script_node_t *node)
{
    ecs_check(node != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_node_kind_str(node);
error:
    return NULL;
}

char* ecs_script_ast_node_to_str(
    const ecs_script_t *script,
    ecs_script_node_t *node,
    bool colors)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(node != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    if (ecs_script_ast_node_to_buf(script, node, &buf, colors, 0)) {
        ecs_strbuf_reset(&buf);
        return NULL;
    }

    return ecs_strbuf_get(&buf);
error:
    return NULL;
}

char* ecs_script_ast_expr_to_str(
    const ecs_script_t *script,
    const ecs_expr_node_t *expr,
    bool colors)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(expr != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    flecs_expr_to_str_buf(script, expr, &buf, colors);
    return ecs_strbuf_get(&buf);
error:
    return NULL;
}

static void flecs_script_ast_parser_init(
    ecs_script_impl_t *impl,
    ecs_script_scope_t *scope,
    const char *code,
    ecs_parser_t *parser)
{
    char *owned_code = flecs_script_ast_own(impl, ecs_os_strdup(code));
    ecs_size_t token_buffer_size = ecs_os_strlen(code) * 2 + 1;
    char *token_buffer = flecs_script_ast_own(
        impl, ecs_os_malloc(token_buffer_size));

    *parser = (ecs_parser_t){
        .world = impl->pub.world,
        .name = impl->pub.name,
        .code = owned_code,
        .pos = owned_code,
        .script = impl,
        .scope = scope,
        .significant_newline = true,
        .scope_depth = flecs_script_ast_scope_depth(scope),
        .token_cur = token_buffer,
        .token_end = &token_buffer[token_buffer_size]
    };
}

int32_t ecs_script_ast_parse(
    ecs_script_t *script,
    ecs_script_scope_t *scope,
    int32_t index,
    const char *code)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(scope != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(code != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(index >= 0 && index <= ecs_vec_count(&scope->stmts),
        ECS_INVALID_PARAMETER, "index out of range");

    if (!flecs_script_ast_is_mutable(script)) {
        return -1;
    }

    ecs_script_impl_t *impl = flecs_script_impl(script);
    ecs_parser_t parser;
    flecs_script_ast_parser_init(impl, scope, code, &parser);

    int32_t start = ecs_vec_count(&scope->stmts);
    const char *pos = parser.code;
    do {
        pos = flecs_script_stmt_w_separator(&parser, pos);
        if (!pos) {
            goto parse_error;
        }
    } while (pos[0]);

    int32_t count = ecs_vec_count(&scope->stmts) - start;
    if (count && index != start) {
        ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
        ecs_allocator_t *a = &impl->allocator;
        ecs_script_node_t **tmp = flecs_alloc_n(a, ecs_script_node_t*, count);
        ecs_os_memcpy_n(tmp, &stmts[start], ecs_script_node_t*, count);
        ecs_os_memmove_n(&stmts[index + count], &stmts[index],
            ecs_script_node_t*, start - index);
        ecs_os_memcpy_n(&stmts[index], tmp, ecs_script_node_t*, count);
        flecs_free_n(a, ecs_script_node_t*, count, tmp);
    }

    return count;
parse_error: {
        ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
        int32_t i, end = ecs_vec_count(&scope->stmts);
        for (i = start; i < end; i ++) {
            flecs_script_visit_free_node(script, stmts[i]);
        }

        ecs_vec_set_count_t(&impl->allocator, &scope->stmts,
            ecs_script_node_t*, start);
    }
error:
    return -1;
}

ecs_expr_node_t* ecs_script_ast_parse_expr(
    ecs_script_t *script,
    const char *code)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(code != NULL, ECS_INVALID_PARAMETER, NULL);

    if (!flecs_script_ast_is_mutable(script)) {
        return NULL;
    }

    ecs_script_impl_t *impl = flecs_script_impl(script);
    ecs_parser_t parser;
    flecs_script_ast_parser_init(impl, impl->root, code, &parser);
    parser.significant_newline = false;

    ecs_expr_node_t *result = NULL;
    const char *pos = flecs_script_parse_expr(&parser, parser.code, 0, &result);
    if (!pos) {
        goto error;
    }

    while (isspace((unsigned char)pos[0])) {
        pos ++;
    }

    if (pos[0]) {
        ecs_parser_error(parser.name, parser.code, pos - parser.code,
            "unexpected '%s' after expression", pos);
        flecs_expr_visit_free(script, result);
        goto error;
    }

    return result;
error:
    return NULL;
}

int ecs_script_ast_insert(
    ecs_script_t *script,
    ecs_script_scope_t *scope,
    int32_t index,
    ecs_script_node_t *node)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(scope != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(node != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(node->kind != EcsAstScope, ECS_INVALID_PARAMETER,
        "cannot insert a scope node as a statement");
    ecs_check(index >= 0 && index <= ecs_vec_count(&scope->stmts),
        ECS_INVALID_PARAMETER, "index out of range");

    if (!flecs_script_ast_is_mutable(script)) {
        return -1;
    }

    ecs_allocator_t *a = &flecs_script_impl(script)->allocator;
    int32_t count = ecs_vec_count(&scope->stmts);
    ecs_vec_append_t(a, &scope->stmts, ecs_script_node_t*);
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    ecs_os_memmove_n(&stmts[index + 1], &stmts[index],
        ecs_script_node_t*, count - index);
    stmts[index] = node;

    flecs_script_visit_scopes(node, flecs_script_ast_set_parent, scope);
    return 0;
error:
    return -1;
}

ecs_script_node_t* ecs_script_ast_detach(
    ecs_script_t *script,
    ecs_script_scope_t *scope,
    int32_t index)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(scope != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(index >= 0 && index < ecs_vec_count(&scope->stmts),
        ECS_INVALID_PARAMETER, "index out of range");

    if (!flecs_script_ast_is_mutable(script)) {
        return NULL;
    }

    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    ecs_script_node_t *result = stmts[index];
    int32_t count = ecs_vec_count(&scope->stmts);
    ecs_os_memmove_n(&stmts[index], &stmts[index + 1],
        ecs_script_node_t*, count - index - 1);
    ecs_vec_remove_last(&scope->stmts);
    return result;
error:
    return NULL;
}

int ecs_script_ast_remove(
    ecs_script_t *script,
    ecs_script_scope_t *scope,
    int32_t index)
{
    ecs_script_node_t *node = ecs_script_ast_detach(script, scope, index);
    if (!node) {
        return -1;
    }

    return flecs_script_visit_free_node(script, node);
}

void ecs_script_ast_node_free(
    ecs_script_t *script,
    ecs_script_node_t *node)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_script_visit_free_node(script, node);
error:
    return;
}

void ecs_script_ast_expr_free(
    ecs_script_t *script,
    ecs_expr_node_t *expr)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_expr_visit_free(script, expr);
error:
    return;
}

const char* ecs_script_ast_strdup(
    ecs_script_t *script,
    const char *str)
{
    ecs_check(script != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(str != NULL, ECS_INVALID_PARAMETER, NULL);
    return flecs_script_ast_own(flecs_script_impl(script), ecs_os_strdup(str));
error:
    return NULL;
}

#endif
