/**
 * @file addons/script/parser.c
 * @brief Script grammar parser.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT

#include "../parser/grammar.h"
#include "script.h"
#include "../query_dsl/query_dsl.h"

#define EcsTokEndOfStatement\
    case ';':\
    case '\n':\
    case '\0'

static ecs_script_scope_t* flecs_script_scope_enter(
    ecs_parser_t *parser,
    ecs_script_scope_t *scope,
    const char *pos)
{
    if (parser->scope_depth >= ECS_PARSER_MAX_RECURSION_DEPTH) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, pos),
            "maximum scope nesting depth exceeded");
        return NULL;
    }

    ecs_script_scope_t *prev = parser->scope;
    parser->scope_depth ++;
    parser->scope = scope;
    scope->open = pos - 1;
    return prev;
}

/* Parse scope (statements inside {}) */
static const char* flecs_script_scope(
    ecs_parser_t *parser,
    ecs_script_scope_t *scope,
    const char *pos)
{
    ParserBegin;

    ecs_assert(scope != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(pos[-1] == '{', ECS_INTERNAL_ERROR, NULL);

    ecs_script_scope_t *prev = flecs_script_scope_enter(parser, scope, pos);
    if (!prev) {
        return NULL;
    }

    Loop(
        LookAhead(
            case EcsTokScopeClose:
                Consume();
                goto scope_close;
            case EcsTokEnd:
                Error("unexpected end of script");
        )

        pos = flecs_script_stmt_w_separator(parser, pos);
        if (!pos) {
            goto error;
        }
    )

scope_close:
    parser->scope = prev;
    parser->scope_depth --;

    ecs_assert(pos[-1] == '}', ECS_INTERNAL_ERROR, NULL);
    scope->node.end = pos;
    return pos;

error:
    parser->scope = prev;
    parser->scope_depth --;
    return NULL;
}

static bool flecs_script_token_is_var(
    const ecs_token_t *token)
{
    const char *name = token->value;
    if (token->kind != EcsTokIdentifier || name[0] != '$' || !name[1]) {
        return false;
    }

    const char *ptr;
    for (ptr = &name[1]; ptr[0]; ptr ++) {
        if (!isalnum((unsigned char)ptr[0]) && ptr[0] != '_') {
            return false;
        }
    }

    return true;
}

static ecs_script_entity_t* flecs_script_insert_entity_w_token(
    ecs_parser_t *parser,
    const ecs_token_t *token,
    const char *pos)
{
    if (flecs_script_token_is_var(token)) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, pos - 1),
            "variable '%s' cannot be used as entity name", token->value);
        return NULL;
    }

    return flecs_script_insert_entity(parser, token->value);
}

/* Parse scope of entity */
static const char* flecs_script_entity_scope(
    ecs_parser_t *parser,
    ecs_script_entity_t *entity,
    const char *pos)
{
    if (!entity) {
        return NULL;
    }

    return flecs_script_scope(parser, entity->scope, pos);
}

static const char* flecs_script_entity_template(
    ecs_parser_t *parser,
    const char *pos)
{
    ecs_script_scope_t *scope = parser->scope;
    ecs_script_scope_t *parent = scope->parent;
    ecs_script_entity_t *entity = NULL;

    if (parent) {
        ecs_script_node_t **stmts = ecs_vec_first(&parent->stmts);
        int32_t i = ecs_vec_count(&parent->stmts);
        while (i --) {
            if (stmts[i]->kind == EcsAstEntity &&
                ((ecs_script_entity_t*)stmts[i])->scope == scope)
            {
                entity = (ecs_script_entity_t*)stmts[i];
                break;
            }
        }
    }

    if (!entity) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, pos - 1),
            "template without a name must be declared in an entity scope");
        return NULL;
    }

    if (!entity->name || entity->name_expr) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, pos - 1),
            "template without a name must be declared in the scope of an "
            "entity with a static name");
        return NULL;
    }

    if (entity->base_count > 1) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, pos - 1),
            "multiple template bases are not supported");
        return NULL;
    }

    parser->scope = parent;
    ecs_script_template_node_t *template = flecs_script_insert_template(
        parser, entity->name);
    parser->scope = scope;

    if (entity->base_count) {
        ecs_script_tag_t *base = ecs_vec_first_t(
            &scope->stmts, ecs_script_tag_t*)[0];
        template->base = base->id.second;
    }

    return flecs_script_scope(parser, template->scope, pos);
}

/* Parse base list (bases separated by ',') */
static const char* flecs_script_base_list(
    ecs_parser_t *parser,
    ecs_script_entity_t *entity,
    const char *base,
    const char *pos)
{
    ParserBegin;

    ecs_script_scope_t *prev = parser->scope;
    parser->scope = entity->scope;

    flecs_script_insert_pair_tag(parser, "IsA", base);
    entity->base_count ++;

    Loop(
        LookAhead_1(',',
            Consume();
            pos = flecs_parser_skip_newlines(parser, pos);

            LookAhead_1(EcsTokIdentifier,
                Consume();
                flecs_script_insert_pair_tag(parser, "IsA", Token(1));
                entity->base_count ++;
                continue;
            )
        )

        break;
    )

    parser->scope = prev;
    return pos;
error:
    parser->scope = prev;
    return NULL;
}

static const char* flecs_script_pair(
    ecs_parser_t *parser,
    const char *pos,
    const char **first,
    const char **second)
{
    ParserBegin;

    Parse(
        case EcsTokIdentifier:
        case EcsTokString:
            *first = Token(0);
            Parse_1(',',
                Parse(
                    case EcsTokIdentifier:
                    case EcsTokString:
                        *second = Token(2);
                        Parse_1(')',
                            EndOfRule;
                        )
                )
            )
    )

    ParserEnd;
}

/* Parse with expression (expression after 'with' keyword) */
static const char* flecs_script_with_expr(
    ecs_parser_t *parser,
    const char *pos)
{
    ParserBegin;

    const char *first = NULL, *second = NULL;

    Parse(
        // Position
        case EcsTokIdentifier: {
            first = Token(0);
            goto with_id;
        }

        // (Eats, Apples)
        case '(': {
            pos = flecs_script_pair(parser, pos, &first, &second);
            if (!pos) {
                goto error;
            }

            goto with_id;
        }
    )

with_id:
    // Position (
    // (Eats, Apples) (
    LookAhead_1('(',
        Consume();

        // Position ( expr )
        // (Eats, Apples) ( expr )
        Initializer(')',
            ecs_script_component_t *component =
                flecs_script_insert_pair_component(parser, first, second);
            component->node.kind = EcsAstWithComponent;
            component->expr = INITIALIZER;
            EndOfRule;
        )
    )

    ecs_script_tag_t *tag = flecs_script_insert_pair_tag(parser, first, second);
    tag->node.kind = EcsAstWithTag;
    EndOfRule;

    ParserEnd;
}

/* Parse with expression list (expression list after 'with' keyword) */
static const char* flecs_script_with(
    ecs_parser_t *parser,
    ecs_script_with_t *with,
    const char *pos)
{
    ParserBegin;

    Loop(
        Scope(with->expressions,
            pos = flecs_script_with_expr(parser, pos);
        )

        if (!pos) {
            goto error;
        }

        pos = flecs_parser_skip_newlines(parser, pos);

        Parse(
            case ',': {
                pos = flecs_parser_skip_newlines(parser, pos);
                continue;
            }
            case '{': {
                return flecs_script_scope(parser, with->scope, pos);
            }
        )
    )

    ParserEnd;
}

/* Annotations that take the rest of the line as value. All other annotations
 * add a component to the annotated entity. */
bool flecs_script_is_builtin_annot(
    const char *name,
    size_t len)
{
    static const char *builtin[] = {
        "name", "brief", "detail", "link", "color", "uuid", "tree"
    };

    for (size_t i = 0; i < sizeof(builtin) / sizeof(builtin[0]); i ++) {
        if (strlen(builtin[i]) == len && !strncmp(builtin[i], name, len)) {
            return true;
        }
    }

    return false;
}

/* Parse Save, Sync(rate: 10) or (Eats, Apples) after '@', and insert it in the
 * current scope as tag or component. */
static const char* flecs_script_annot_id(
    ecs_parser_t *parser,
    const char *pos)
{
    pos = flecs_script_with_expr(parser, pos);
    if (pos) {
        ecs_script_node_t *node = ecs_vec_last_t(
            &parser->scope->stmts, ecs_script_node_t*)[0];
        node->kind = node->kind == EcsAstWithTag
            ? EcsAstTag : EcsAstComponent;
    }

    return pos;
}

/* Types and functions are created before the other statements of a script are
 * evaluated, so they can't use tags that the script creates. Get the scope of a
 * second statement for the type or function, which is evaluated in order. */
static ecs_script_scope_t* flecs_script_decl_annot_scope(
    ecs_parser_t *parser,
    const ecs_script_node_t *decl,
    const char *name)
{
    ecs_script_node_t *last = ecs_vec_last_t(
        &parser->scope->stmts, ecs_script_node_t*)[0];
    if (last == decl) {
        last = &flecs_script_insert_entity(parser, name)->node;
    }

    return ((ecs_script_entity_t*)last)->scope;
}

/* Move a function in front of its builtin annotations, so that they are applied
 * to the second statement for the function. */
static void flecs_script_fn_annots(
    ecs_parser_t *parser,
    int32_t fn)
{
    ecs_script_scope_t *scope = parser->scope;
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    if (!fn || stmts[fn - 1]->kind != EcsAstAnnotation) {
        return;
    }

    ecs_script_node_t *node = stmts[fn];
    flecs_script_decl_annot_scope(
        parser, node, ((ecs_script_function_node_t*)node)->name);

    stmts = ecs_vec_first(&scope->stmts);
    for (; fn && stmts[fn - 1]->kind == EcsAstAnnotation; fn --) {
        stmts[fn] = stmts[fn - 1];
    }
    stmts[fn] = node;
}

static bool flecs_script_is_named_type(
    const ecs_script_entity_t *entity)
{
    const char *kind = entity->kind;
    return kind && entity->name && !entity->name_expr && (
        !ecs_os_strcmp(kind, "struct") || !ecs_os_strcmp(kind, "enum") ||
        !ecs_os_strcmp(kind, "bitmask") || !ecs_os_strcmp(kind, "vector") ||
        !ecs_os_strcmp(kind, "array") || !ecs_os_strcmp(kind, "map") ||
        !ecs_os_strcmp(kind, "value"));
}

/* Parse annotations in front of a struct member. The annotations are stored in
 * the scope of an entity statement for the member. */
const char* flecs_script_member_annots(
    ecs_parser_t *parser,
    const ecs_script_entity_t *struct_entity,
    const char *pos,
    ecs_script_entity_t **member)
{
    const char *expr_pos = parser->expr_pos;

    ParserBegin;

    Loop(
        bool is_annot = false;
        LookAhead_1('@',
            Consume();
            is_annot = true;
        )

        if (!is_annot) {
            parser->expr_pos = expr_pos;
            EndOfRule;
        }

        if (!*member) {
            Scope(flecs_script_decl_annot_scope(
                parser, &struct_entity->node, struct_entity->name),
                *member = flecs_script_insert_entity(parser, NULL);
            )
        }

        Scope((*member)->scope,
            pos = flecs_script_annot_id(parser, pos);
        )

        if (!pos) {
            goto error;
        }
    )

    ParserEnd;
}

/* Parse statement after an annotation, and move the annotation to its scope */
static const char* flecs_script_annot_stmt(
    ecs_parser_t *parser,
    const char *pos)
{
    ecs_script_scope_t *scope = parser->scope;
    const char *annot_pos = pos;

    if (parser->scope_depth >= ECS_PARSER_MAX_RECURSION_DEPTH) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, pos),
            "maximum scope nesting depth exceeded");
        return NULL;
    }

    pos = flecs_script_annot_id(parser, pos);
    if (!pos) {
        return NULL;
    }

    int32_t annot = ecs_vec_count(&scope->stmts) - 1, count;
    ecs_script_node_t *target;

    /* Skip builtin annotations between the annotation and the statement */
    parser->scope_depth ++;
    do {
        count = ecs_vec_count(&scope->stmts);
        pos = flecs_parser_skip_newlines(parser, pos);
        pos = flecs_script_stmt(parser, pos);
        if (!pos) {
            return NULL;
        }

        target = ecs_vec_last_t(&scope->stmts, ecs_script_node_t*)[0];
    } while (ecs_vec_count(&scope->stmts) != count &&
        target->kind == EcsAstAnnotation);
    parser->scope_depth --;

    ecs_script_scope_t *dst = NULL;
    if (ecs_vec_count(&scope->stmts) != count) {
        if (target->kind == EcsAstEntity) {
            ecs_script_entity_t *entity = (ecs_script_entity_t*)target;

            /* First statement after the annotations. This is not the target if
             * a statement was added for the annotations of a declaration. */
            ecs_script_node_t **next = ecs_vec_get_t(
                &scope->stmts, ecs_script_node_t*, annot + 1);
            while (next[0]->kind == EcsAstAnnotation) {
                next ++;
            }
            if (next[0]->kind == EcsAstEntity) {
                ((ecs_script_entity_t*)next[0])->annot_pos = annot_pos - 1;
            }

            dst = flecs_script_is_named_type(entity)
                ? flecs_script_decl_annot_scope(parser, target, entity->name)
                : entity->scope;
        } else if (target->kind == EcsAstFunction) {
            dst = flecs_script_decl_annot_scope(parser, target,
                ((ecs_script_function_node_t*)target)->name);
        } else if (target->kind == EcsAstTemplate) {
            dst = ((ecs_script_template_node_t*)target)->scope;
        }
    }

    if (!dst) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, annot_pos),
            "annotation must be applied to an entity, template or function");
        return NULL;
    }

    /* Insert before the statements of the {} block. Statements that are part of
     * the entity header, such as its bases, don't have an end position. */
    ecs_script_node_t *node = ecs_vec_get_t(
        &scope->stmts, ecs_script_node_t*, annot)[0];
    ecs_vec_remove_ordered_t(&scope->stmts, ecs_script_node_t*, annot);
    ecs_vec_append_t(parser->script->allocator, &dst->stmts,
        ecs_script_node_t*);
    ecs_script_node_t **stmts = ecs_vec_first(&dst->stmts);
    int32_t i = ecs_vec_count(&dst->stmts) - 1;
    for (; i && stmts[i - 1]->end; i --) {
        stmts[i] = stmts[i - 1];
    }
    stmts[i] = node;

    return pos;
}

/* Parenthesis expression */
static const char* flecs_script_paren_expr(
    ecs_parser_t *parser,
    const char *kind,
    ecs_script_entity_t *entity,
    const char *pos)
{
    ParserBegin;

    if (!ecs_os_strcmp(kind, "struct") && flecs_script_is_named_type(entity)) {
        parser->member_struct = entity;
    }

    Initializer(')',
        entity->kind_w_expr = true;

        Scope(entity->scope,
            ecs_script_component_t *component =
                flecs_script_insert_component(parser, kind);
            component->expr = INITIALIZER;
        )

        // Position spaceship (expr) {
        // Position spaceship (expr)\n{
        LookAheadSkipNewlines_1('{',
            Consume();
            return flecs_script_entity_scope(parser, entity, pos);
        )

        EndOfRule;
    )

    ParserEnd;
}

/* Parse a single statement */
static const char* flecs_script_if_stmt(
    ecs_parser_t *parser,
    const char *pos)
{
    ParserBegin;

    // if expr
    Expr(
        ecs_script_if_t *stmt = flecs_script_insert_if(parser);
        stmt->expr = EXPR;
        pos = flecs_parser_skip_newlines(parser, pos);

        // if expr {
        Parse_1('{', {
            pos = flecs_script_scope(parser, stmt->if_true, pos);
            if (!pos) {
                goto error;
            }

            // if expr { }\n else
            LookAheadSkipNewlines_1(EcsTokKeywordElse,
                // if expr { } else\n
                Consume();
                pos = flecs_parser_skip_newlines(parser, pos);

                Parse(
                    // if expr { } else if
                    case EcsTokKeywordIf: {
                        parser->scope_depth ++;
                        Scope(stmt->if_false,
                            pos = flecs_script_if_stmt(parser, pos);
                        )
                        parser->scope_depth --;
                        if (!pos) {
                            goto error;
                        }

                        return pos;
                    }

                    // if expr { } else {
                    case '{': {
                        return flecs_script_scope(
                            parser, stmt->if_false, pos);
                    }
                )
            )

            EndOfRule;
        });
    )

    ParserEnd;
}

static const char* flecs_script_for_in(
    ecs_parser_t *parser,
    const char *pos,
    ecs_script_for_t *stmt)
{
    ParserBegin;

    Expr({
        stmt->expr = EXPR;

        pos = flecs_parser_skip_newlines(parser, pos);

        Parse(
            case EcsTokRange: {
                stmt->from = EXPR;
                stmt->expr = NULL;

                Expr({
                    stmt->to = EXPR;

                    pos = flecs_parser_skip_newlines(parser, pos);

                    Parse_1('{', {
                        return flecs_script_scope(parser, stmt->scope, pos);
                    })
                })
            }

            case '{': {
                if (EXPR->kind == EcsExprRange) {
                    ecs_expr_range_t *range = (ecs_expr_range_t*)EXPR;
                    stmt->from = range->from;
                    stmt->to = range->to;
                    range->from = NULL;
                    range->to = NULL;
                    stmt->expr = NULL;
                    flecs_expr_visit_free(&parser->script->pub, EXPR);
                }

                return flecs_script_scope(parser, stmt->scope, pos);
            }
        )
    })

    ParserEnd;
}

static const char* flecs_script_query_stmt(
    ecs_parser_t *parser,
    const char *name,
    const char *pos)
{
    const char *start = pos, *end = flecs_token_skip_group(parser, pos, '{');
    if (!end) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, start - 1),
            "missing '}' after query expression");
        return NULL;
    }

    end --;
    while (start < end && isspace(start[0])) {
        start ++;
    }

    const char *expr_end = end;
    while (expr_end > start && isspace(expr_end[-1])) {
        expr_end --;
    }

    if (start == expr_end) {
        ecs_parser_error(parser->name, parser->code,
            flecs_parser_errpos(parser, end),
            "missing expression for query '%s'", name);
        return NULL;
    }

    ecs_size_t expr_len = flecs_ito(ecs_size_t, expr_end - start);
    char *terminator = ECS_CONST_CAST(char*, expr_end);
    char terminated = terminator[0];
    terminator[0] = '\0';

    ecs_size_t token_buffer_size = expr_len * 2 + 1;
    char *token_buffer = ecs_os_malloc(token_buffer_size);
    ecs_term_t *terms = ecs_os_calloc_n(ecs_term_t, FLECS_TERM_COUNT_MAX);
    int32_t term_count = 0;
    int result = flecs_terms_parse_at(parser->script->pub.world, parser->name,
        parser->code, start, token_buffer, token_buffer_size,
        terms, &term_count);
    ecs_os_free(terms);
    ecs_os_free(token_buffer);
    terminator[0] = terminated;

    if (result) {
        return NULL;
    }

    ecs_script_query_node_t *stmt = flecs_script_insert_query(parser, name);
    stmt->expr = ecs_os_malloc(expr_len + 1);
    ecs_os_memcpy(stmt->expr, start, expr_len);
    stmt->expr[expr_len] = '\0';
    stmt->expr_pos = start;

    return end + 1;
}

/* 'await Event' is a shorthand for 'await Event()' */
static ecs_expr_node_t* flecs_script_await_expr(
    ecs_parser_t *parser,
    ecs_expr_node_t *expr)
{
    if (expr->kind != EcsExprIdentifier) {
        return expr;
    }

    ecs_expr_function_t *call = flecs_expr_function(parser);
    ecs_expr_initializer_t *args = flecs_expr_initializer(parser);
    args->node.kind = EcsExprEmptyInitializer;
    call->left = expr;
    call->args = args;
    call->node.pos = expr->pos;
    call->node.end = expr->end;
    return (ecs_expr_node_t*)call;
}

static const char* flecs_script_parse_compound_assign(
    ecs_parser_t *parser,
    const char *pos,
    ecs_script_assign_t *stmt,
    ecs_token_kind_t assign_oper,
    ecs_expr_node_t *left)
{
    ParserBegin;
    (void)tokenizer;

    ecs_token_kind_t oper = EcsTokAdd;
    switch(assign_oper) {
    case EcsTokSubAssign: oper = EcsTokSub; break;
    case EcsTokMulAssign: oper = EcsTokMul; break;
    case EcsTokDivAssign: oper = EcsTokDiv; break;
    default: break;
    }

    ecs_expr_binary_t *binary = flecs_expr_binary(parser);
    binary->left = left;
    binary->operator = oper;
    stmt->expr = (ecs_expr_node_t*)binary;
    stmt->compound = true;

    // value += expr\n
    Expr({
        binary->right = EXPR;
        binary->node.end = EXPR->end;
        EndOfRule;
    })

    ParserEnd;
}

static bool flecs_script_is_index_call(
    ecs_parser_t *parser,
    const char *pos)
{
    ecs_token_t t;
    while ((pos = flecs_token_skip_group(parser, pos, '[')) &&
        (pos = flecs_token_peek(parser, pos, &t)))
    {
        if (t.kind == EcsTokMember) {
            if (!(pos = flecs_token_peek(parser, pos, &t)) ||
                t.kind != EcsTokIdentifier ||
                !(pos = flecs_token_peek(parser, pos, &t)))
            {
                return false;
            }

            if (t.kind == '(') {
                return true;
            }
        }

        if (t.kind != '[') {
            return false;
        }
    }

    return false;
}

/* Parse assignment target after the first '[': value[expr].member[expr] */
static const char* flecs_script_parse_assign_target(
    ecs_parser_t *parser,
    const char *pos,
    ecs_script_assign_t *stmt)
{
    ParserBegin;

    ecs_allocator_t *a = parser->script->allocator;
    bool is_index = true;
    Loop(
        if (ecs_vec_count(&stmt->steps) >= (FLECS_SCRIPT_ASSIGN_INDEX_MAX * 2)) {
            Error("assignment target has too many elements");
        }

        ecs_script_assign_step_t *step = ecs_vec_append_t(
            a, &stmt->steps, ecs_script_assign_step_t);
        ecs_os_zeromem(step);

        if (is_index) {
            bool is_slice = false;
            LookAhead_1(EcsTokRange, {
                Consume();
                is_slice = true;
            })

            if (!is_slice) {
                Expr({
                    step = ecs_vec_last_t(
                        &stmt->steps, ecs_script_assign_step_t);
                    step->index = EXPR;
                })

                LookAhead_1(EcsTokRange, {
                    Consume();
                    is_slice = true;
                })
            }

            if (is_slice) {
                step = ecs_vec_last_t(&stmt->steps, ecs_script_assign_step_t);
                step->is_slice = true;
                stmt->slice = true;

                bool open_end = false;
                LookAhead_1(']', {
                    Consume();
                    open_end = true;
                })

                if (!open_end) {
                    Expr({
                        step = ecs_vec_last_t(
                            &stmt->steps, ecs_script_assign_step_t);
                        step->index_to = EXPR;
                    })

                    Parse_1(']', {});
                }

                LookAhead(
                    case '[':
                    case '.':
                        Error("slice must be the last element of an "
                            "assignment target");
                )

                EndOfRule;
            }

            Parse_1(']', {});
        } else {
            Parse_1(EcsTokIdentifier, {
                step->member = t->value;
            })
        }

        LookAhead(
            case '[':
                Consume();
                is_index = true;
                continue;
            case '.':
                Consume();
                is_index = false;
                continue;
        )

        EndOfRule;
    )

    ParserEnd;
}


static const char* flecs_script_parse_type_count(
    ecs_parser_t *parser,
    const char *pos,
    int32_t *type_count,
    ecs_expr_node_t **type_count_expr)
{
    ParserBegin;

    LookAhead_1('[',
        Consume();

        // i32[]
        LookAhead_1(']',
            Consume();
            *type_count = -1;
            EndOfRule;
        )

        // i32[10]
        LookAhead_2(EcsTokNumber, ']',
            Parse_1(EcsTokNumber, {
                int64_t count = atoll(t->value);
                if (count <= 0 || count > INT32_MAX) {
                    Error("invalid array size '%s'", t->value);
                }

                *type_count = flecs_ito(int32_t, count);
                Parse_1(']', {
                    EndOfRule;
                })
            })
        )

        // i32[N]
        Expr(
            *type_count_expr = EXPR;
            Parse_1(']', {
                EndOfRule;
            })
        )
    )

    EndOfRule;

    ParserEnd;
}

static const char* flecs_script_parse_type_dims(
    ecs_parser_t *parser,
    const char *pos,
    ecs_script_type_dims_t *dims)
{
    do {
        ecs_script_type_dim_t dim = {0};
        const char *next = flecs_script_parse_type_count(
            parser, pos, &dim.count, &dim.count_expr);
        if (!next) {
            flecs_expr_visit_free(&parser->script->pub, dim.count_expr);
            return NULL;
        }

        if (!dim.count && !dim.count_expr) {
            return next;
        }

        if (dims->count == FLECS_SCRIPT_TYPE_DIMS_MAX) {
            flecs_expr_visit_free(&parser->script->pub, dim.count_expr);
            ecs_parser_error(parser->name, parser->code,
                flecs_parser_errpos(parser, pos),
                "too many array/vector dimensions for type (max %d)",
                FLECS_SCRIPT_TYPE_DIMS_MAX);
            return NULL;
        }

        dims->dims[dims->count ++] = dim;
        pos = next;
    } while (true);
}

static const char* flecs_script_parse_var(
    ecs_parser_t *parser,
    const char *pos,
    ecs_script_node_kind_t kind)
{
    ParserBegin;

    Parse_1(EcsTokIdentifier,
        ecs_script_var_node_t *var = flecs_script_insert_var(
            parser, Token(0));
        var->node.kind = kind;
        if (kind == EcsAstMut && parser->async_scope) {
            var->node.kind = EcsAstConst;
            var->is_local_mut = true;
        }

        bool is_prop = kind == EcsAstProp;
        bool is_mut = kind == EcsAstMut || kind == EcsAstExportMut;
        const char *kind_str = is_prop ? "prop" : (is_mut ? "mut" : "const");

        Parse(
            // const color =
            case '=': {
                LookAhead_1(EcsTokKeywordAwait,
                    Consume();
                    Expr(
                        var->is_await = true;
                        var->expr = flecs_script_await_expr(parser, EXPR);
                        EndOfRule;
                    )
                )

                // const color = Color :
                LookAhead_2(EcsTokIdentifier, ':',
                    Error("'%s %s = %s: ...' is invalid, did you mean "
                        "'%s %s: %s = ...' instead?",
                        kind_str, var->name, Token(2),
                        kind_str, var->name, Token(2));
                )

                // const PI = expr\n
                Expr(
                    var->expr = EXPR;
                    EndOfRule;
                )
            }

            case ':': {
                LookAhead_1(EcsTokIdentifier,
                    Consume();

                    var->type = Token(2);

                    goto var_type;
                )

                goto var_type_error;
            }
        )

    var_type: {
        LookAhead_1('(',
            Consume();
            Initializer(')',
                var->type_args = INITIALIZER;
            )
        )

        // const value: i32[], const value: i32[10]
        pos = flecs_script_parse_type_dims(parser, pos, &var->type_dims);
        if (!pos) {
            goto error;
        }

        LookAhead(
            case '=': {
                Consume();
                pos = flecs_parser_skip_newlines(parser, pos);

                LookAhead_1(EcsTokKeywordAwait,
                    Error("'%s %s: %s = await ...' is invalid, "
                        "await variables derive their type from the "
                        "awaited expression, use '%s %s = await ...' "
                        "instead",
                        kind_str, var->name, var->type,
                        kind_str, var->name);
                )

                Expr(
                    var->expr = EXPR;
                    LookAhead(
                        case ')':
                        case ']':
                        case ',':
                        case ':':
                            Error("expected newline");
                    )
                    EndOfRule;
                )
            }

            // prop color: Color\n
            EcsTokEndOfStatement:
            case EcsTokScopeClose: {
                if (is_prop) {
                    EndOfRule;
                }

                break;
            }
        )

    var_type_error:
        Error("expected type name followed by '=', did you mean "
            "'%s %s = ...' or '%s %s: type = ...' instead?",
            kind_str, var->name, kind_str, var->name);
    }
    )

error:
    return NULL;
}

static const char* flecs_script_fn_params(
    ecs_parser_t *parser,
    ecs_script_function_node_t *fn,
    const char *pos)
{
    ParserBegin;

    Loop(
        LookAhead(
            case EcsTokParenClose: {
                Consume();
                EndOfRule;
            }
            case EcsTokIdentifier: {
                Consume();

                Parse_2(EcsTokColon, EcsTokIdentifier, {
                    ecs_script_fn_param_t *p = ecs_vec_append_t(
                        parser->script->allocator, &fn->params,
                        ecs_script_fn_param_t);
                    ecs_os_zeromem(p);
                    p->node = (ecs_script_node_t){ .pos = parser->pos };
                    p->sp = -1;
                    p->name = Token(0);
                    p->type = Token(2);

                    LookAhead_1('(',
                        Consume();
                        Initializer(')',
                            p->type_args = INITIALIZER;
                        )
                    )

                    pos = flecs_script_parse_type_dims(
                        parser, pos, &p->type_dims);
                    if (!pos) {
                        goto error;
                    }

                    LookAhead_1(EcsTokComma,
                        Consume();
                        continue;
                    )

                    LookAhead_1(EcsTokParenClose,
                        Consume();
                        EndOfRule;
                    )

                    Error("expected ',' or ')' after parameter");
                })
            }
        )
        Error("expected parameter or ')'");
    )

    ParserEnd;
}

static bool flecs_script_fn_stmt_is_expr(
    ecs_parser_t *parser,
    const char *pos)
{
    ecs_token_t token;
    int32_t index = 0;
    bool emit = false;

    do {
        if (!(pos = flecs_token_peek(parser, pos, &token))) {
            return true;
        }

        if (!index) {
            if (token.kind == EcsTokIdentifier) {
                emit = !ecs_os_strcmp(token.value, "emit");
            } else if (token.kind > EcsTokNumber &&
                token.kind != EcsTokKeywordMatch &&
                token.kind != EcsTokKeywordNew)
            {
                return false;
            }
        } else if (index == 1 && emit && token.kind == EcsTokIdentifier) {
            return false;
        }

        index ++;

        switch(token.kind) {
        case EcsTokScopeOpen:
        case EcsTokParenOpen:
        case EcsTokBracketOpen:
        case EcsTokHasBracketOpen:
            if (!(pos = flecs_token_skip_group(parser, pos, token.kind))) {
                return true;
            }
            break;
        case EcsTokAssign:
        case EcsTokAddAssign:
        case EcsTokSubAssign:
        case EcsTokMulAssign:
        case EcsTokDivAssign:
            return false;
        case EcsTokScopeClose:
        EcsTokEndOfStatement:
            return true;
        default:
            break;
        }
    } while (true);
}

static const char* flecs_script_fn_body(
    ecs_parser_t *parser,
    ecs_script_function_node_t *fn,
    const char *pos)
{
    ParserBegin;

    ecs_script_scope_t *old_scope = flecs_script_scope_enter(
        parser, fn->body, pos);
    if (!old_scope) {
        return NULL;
    }

    bool old_async_scope = parser->async_scope;
    parser->async_scope = true;

    Loop(
        pos = flecs_parser_skip_newlines(parser, pos);

        LookAhead(
            case EcsTokScopeClose: {
                if (fn->return_type) {
                    Error("function body must end with an expression");
                }

                Consume();
                goto done;
            }
            case EcsTokSemiColon: {
                Consume();
                continue;
            }
            case EcsTokEnd:
                Error("unexpected end of script");
        )

        if (!flecs_script_fn_stmt_is_expr(parser, pos)) {
            pos = flecs_script_stmt_w_separator(parser, pos);
            if (!pos) {
                goto error;
            }

            continue;
        }

        parser->stmt_pos = pos;

        Expr({
            bool terminated = false;
            LookAhead(
                case EcsTokScopeClose:
                EcsTokEndOfStatement:
                    terminated = true;
                    break;
            )

            if (!terminated) {
                flecs_expr_visit_free(&parser->script->pub, EXPR);
                Error("missing ; or newline");
            }

            pos = flecs_parser_skip_newlines(parser, pos);

            if (fn->return_type) {
                LookAhead_1(EcsTokScopeClose,
                    Consume();
                    ecs_script_return_t *ret = flecs_script_insert_return(
                        parser);
                    ret->expr = EXPR;
                    goto done;
                )
            }

            ecs_script_call_t *call = flecs_script_insert_call(parser);
            call->expr = EXPR;
            if (EXPR->kind == EcsExprFunction) {
                ((ecs_expr_function_t*)EXPR)->is_stmt = true;
            }
        })
    )

done:
    fn->body->node.end = pos;
    parser->scope = old_scope;
    parser->scope_depth --;
    parser->async_scope = old_async_scope;
    return pos;
error:
    parser->scope = old_scope;
    parser->scope_depth --;
    parser->async_scope = old_async_scope;
    return NULL;
}

static
int32_t flecs_script_last_stmt_kind(
    ecs_script_scope_t *scope)
{
    int32_t count = ecs_vec_count(&scope->stmts);
    if (!count) {
        return -1;
    }

    return ecs_vec_last_t(&scope->stmts, ecs_script_node_t*)[0]->kind;
}

/* Parse a single statement */
static const char* flecs_script_stmt_parse(
    ecs_parser_t *parser,
    const char *pos)
{
    ParserBegin;

    const char *stmt_start = pos;

    const char *component_first = NULL, *component_second = NULL;
    bool component_collection = false;
    bool component_partial = false;
    ecs_expr_node_t *component_index = NULL;

    parser->stmt_pos = NULL;

    Parse(
        EcsTokEndOfStatement:         return stmt_start;
        case EcsTokIdentifier:        goto identifier;
        case EcsTokString:            goto identifier;
        case '{':                     goto anonymous_entity;
        case '(':                     goto paren;
        case '@':                     goto annotation;
        case EcsTokKeywordWith:       goto with_stmt;
        case EcsTokKeywordModule:     goto module_stmt;
        case EcsTokKeywordUsing:      goto using_stmt;
        case EcsTokKeywordTemplate:   goto template_stmt;
        case EcsTokKeywordProp:       goto prop_var;
        case EcsTokKeywordMut:        goto mut_var;
        case EcsTokKeywordConst:      goto const_var;
        case EcsTokKeywordExport:     goto export_var;
        case EcsTokKeywordIf:         goto if_stmt;
        case EcsTokKeywordFor:        goto for_stmt;
        case EcsTokKeywordInclude:    goto include_stmt;
        case EcsTokKeywordFn:         goto fn_stmt;
        case EcsTokKeywordAwait:      goto await_stmt;
        case EcsTokKeywordTry:        goto try_stmt;
        case EcsTokKeywordContinue:   goto continue_stmt;
        case EcsTokKeywordBreak:      goto break_stmt;
        case EcsTokKeywordAsync:      goto async_stmt;
        case EcsTokKeywordWhile:      goto while_stmt;
        case EcsTokKeywordQuery:      goto query_stmt;
    );

anonymous_entity: {
    return flecs_script_entity_scope(parser,
        flecs_script_insert_entity(parser, "_"), pos);
}

identifier: {
    LookAhead(
        // auto_override |
        case '|': {
            Consume();
            goto identifier_flag;
        }

        // Position:
        case ':': {
            Consume();
            goto identifier_colon;
        }

        // facade[
        case '[': {
            Consume();
            goto identifier_index;
        }

        // SpaceShip(
        case '(': {
            Consume();
            goto identifier_paren;
        }

        // value =
        case '=': {
            Consume();
            goto identifier_assign;
        }

        // value +=
        case EcsTokAddAssign:
        case EcsTokSubAssign:
        case EcsTokMulAssign:
        case EcsTokDivAssign: {
            Consume();
            goto identifier_compound_assign;
        }

        // Spaceship enterprise
        // Spaceship "enterprise"
        case EcsTokIdentifier:
        case EcsTokString: {
            Consume();
            goto identifier_identifier;
        }
    )

    // enterprise {
    // Npc\n{
    LookAheadSkipNewlines_1('{',
        Consume();
        return flecs_script_entity_scope(parser,
            flecs_script_insert_entity_w_token(
                parser, &tokenizer->tokens[0], pos), pos);
    )

    goto insert_tag;
}

// Npc
// facade[0]
insert_tag: {
    ecs_script_tag_t *tag = flecs_script_insert_tag(parser, Token(0));
    tag->id.index_expr = component_index;
    EndOfRule;
}

// @
annotation: {
    // @brief
    LookAhead_1(EcsTokIdentifier,
        if (flecs_script_is_builtin_annot(Token(1), strlen(Token(1)))) {
            Consume();

            // @brief value
            ecs_token_t value;
            pos = flecs_tokenizer_line(parser, pos, &value, false);
            if (!pos) {
                goto error;
            }
            flecs_script_insert_annot(parser, Token(1), value.value);
            EndOfRule;
        }
    )

    // @Save
    // @Sync(rate: 10)
    return flecs_script_annot_stmt(parser, pos);
}

// with
with_stmt: {
    ecs_script_with_t *with = flecs_script_insert_with(parser);
    pos = flecs_script_with(parser, with, pos);
    EndOfRule;
}

// using
using_stmt: {
    if (parser->scope != parser->script->root) {
        Error("'using' must be declared in the root scope of a script");
    }

    {
        int32_t last = flecs_script_last_stmt_kind(parser->scope);
        if (last != -1 && last != EcsAstModule && last != EcsAstInclude &&
            last != EcsAstUsing)
        {
            Error("'using' must be declared before other statements");
        }
    }

    // using flecs.meta\n
    Parse_1(EcsTokIdentifier,
        flecs_script_insert_using(parser, Token(1));
        EndOfRule;
    )
}

// module
module_stmt: {
    if (parser->scope != parser->script->root) {
        Error("'module' must be declared in the root scope of a script");
    }

    if (ecs_vec_count(&parser->scope->stmts)) {
        Error("'module' must be the first statement of a script");
    }

    // module flecs.meta\n
    Parse_1(EcsTokIdentifier,
        flecs_script_insert_module(parser, Token(1));
        EndOfRule;
    )
}

// template
template_stmt: {
    LookAheadSkipNewlines_1('{',
        Consume();
        return flecs_script_entity_template(parser, pos);
    )

    // template SpaceShip
    Parse_1(EcsTokIdentifier,
        ecs_script_template_node_t *template = flecs_script_insert_template(
            parser, Token(1));

        LookAhead_1(':',
            Consume();
            Loop(
                pos = flecs_parser_skip_newlines(parser, pos);

                Parse_1(EcsTokIdentifier,
                    if (!ecs_os_strcmp(Token(3), "parent")) {
                        if (template->parent) {
                            Error("duplicate parent constraint");
                        }

                        Parse_1(EcsTokIdentifier,
                            template->parent = Token(4);
                        )
                    } else {
                        if (template->base) {
                            Error("multiple template bases are not supported");
                        }

                        template->base = Token(3);
                    }

                    LookAhead_1(',',
                        Consume();
                        continue;
                    )
                )

                goto template_scope;
            )
        )

    template_scope:
        pos = flecs_parser_skip_newlines(parser, pos);

        // template SpaceShip {
        Parse_1('{',
            return flecs_script_scope(parser, template->scope, pos);
        )
    )
}

// prop
prop_var: {
    // prop color = Color:
    return flecs_script_parse_var(parser, pos, EcsAstProp);
}

// mut
mut_var: {
    return flecs_script_parse_var(parser, pos, EcsAstMut);
}

// export
export_var: {
    Parse(
        // export const
        case EcsTokKeywordConst:
            return flecs_script_parse_var(parser, pos, EcsAstExportConst);
        // export mut
        case EcsTokKeywordMut:
            return flecs_script_parse_var(parser, pos, EcsAstExportMut);
    )
}

// const
const_var: {
    // const color
    return flecs_script_parse_var(parser, pos, EcsAstConst);
}

// if
if_stmt: {
    return flecs_script_if_stmt(parser, pos);
}

// for
for_stmt: {
    ecs_script_for_t *stmt = flecs_script_insert_for(parser);

    Parse(
        case EcsTokIdentifier: {
            stmt->loop_vars[0] = Token(1);
            stmt->loop_var_count = 1;
            goto for_in_stmt;
        }

        case '(': {
            Loop(
                if (stmt->loop_var_count == FLECS_SCRIPT_FOR_VAR_MAX) {
                    Error("too many loop variables (max %d)",
                        FLECS_SCRIPT_FOR_VAR_MAX);
                }

                Parse_1(EcsTokIdentifier,
                    stmt->loop_vars[stmt->loop_var_count ++] = Token(2);
                )

                Parse(
                    case ',': continue;
                    case ')': goto for_in_stmt;
                )
            )
        }
    )

for_in_stmt:
    Parse_1(EcsTokKeywordIn,
        return flecs_script_for_in(parser, pos, stmt);
    )
}

query_stmt: {
    Parse_1(EcsTokIdentifier, {
        const char *name = Token(1);
        pos = flecs_parser_skip_newlines(parser, pos);
        Parse_1('{', {
            return flecs_script_query_stmt(parser, name, pos);
        })
    })
}

fn_stmt: {
    Parse_2(EcsTokIdentifier, '(', {
        ecs_script_function_node_t *fn = flecs_script_insert_function(
            parser, Token(1));

        bool significant_newline = parser->significant_newline;
        parser->significant_newline = false;
        pos = flecs_script_fn_params(parser, fn, pos);
        parser->significant_newline = significant_newline;
        if (!pos) {
            goto error;
        }

        pos = flecs_parser_skip_newlines(parser, pos);

        LookAhead_1(EcsTokArrow,
            Consume();
            pos = flecs_parser_skip_newlines(parser, pos);

            Parse_1(EcsTokIdentifier, {
                fn->return_type = Token(4);
                fn->return_type_node.pos = parser->pos;

                LookAhead_1('(',
                    Consume();
                    Initializer(')',
                        fn->return_type_args = INITIALIZER;
                    )
                )

                pos = flecs_script_parse_type_dims(
                    parser, pos, &fn->return_type_dims);
                if (!pos) {
                    goto error;
                }

                pos = flecs_parser_skip_newlines(parser, pos);
            })
        )

        Parse_1('{', {
            return flecs_script_fn_body(parser, fn, pos);
        })
    })
}

continue_stmt: {
    flecs_script_insert_continue(parser);
    EndOfRule;
}

break_stmt: {
    flecs_script_insert_break(parser);
    EndOfRule;
}

await_stmt: {
    Expr({
        ecs_script_await_t *await = flecs_script_insert_await(parser);
        await->expr = flecs_script_await_expr(parser, EXPR);
        EndOfRule;
    })
}

// async
async_stmt: {
    // async {
    Parse_1('{', {
        ecs_script_async_t *stmt = flecs_script_insert_async(parser);
        bool async_scope = parser->async_scope;
        parser->async_scope = true;
        pos = flecs_script_scope(parser, stmt->scope, pos);
        parser->async_scope = async_scope;
        return pos;
    })
}

// while
while_stmt: {
    // while expr
    Expr(
        ecs_script_while_t *stmt = flecs_script_insert_while(parser);
        stmt->expr = EXPR;
        pos = flecs_parser_skip_newlines(parser, pos);

        // while expr {
        Parse_1('{', {
            return flecs_script_scope(parser, stmt->scope, pos);
        })
    )
}

// value =
// Position =
identifier_assign: {
    if (!parser->async_scope) {
        component_first = Token(0);
        component_partial = true;
        goto component_assign;
    }

    ecs_script_assign_t *stmt = flecs_script_insert_assign(parser, Token(0));

    // value = expr\n
    Expr({
        stmt->expr = EXPR;
        EndOfRule;
    })
}

// emit Event
emit_stmt: {
    ecs_script_emit_t *stmt = flecs_script_insert_emit(parser, Token(1));

    // emit Event(
    LookAhead_1('(',
        Consume();

        // emit Event(expr)
        Initializer(')',
            stmt->expr = INITIALIZER;
            EndOfRule;
        )
    )

    ecs_expr_initializer_t *empty = flecs_expr_initializer(parser);
    empty->node.kind = EcsExprEmptyInitializer;
    stmt->expr = (ecs_expr_node_t*)empty;
    EndOfRule;
}

identifier_call: {
    pos = stmt_start;
    Expr({
        ecs_script_call_t *stmt = flecs_script_insert_call(parser);
        stmt->expr = EXPR;
        if (EXPR->kind == EcsExprFunction) {
            ((ecs_expr_function_t*)EXPR)->is_stmt = true;
        }

        EndOfRule;
    })
}

// value +=
identifier_compound_assign: {
    if (!parser->async_scope) {
        Error("compound assignment is only allowed in async blocks");
    }

    return flecs_script_parse_compound_assign(parser, pos,
        flecs_script_insert_assign(parser, Token(0)),
        tokenizer->tokens[1].kind,
        (ecs_expr_node_t*)flecs_expr_identifier(parser, Token(0)));
}

// value[
identifier_assign_target: {
    ecs_script_assign_t *stmt = flecs_script_insert_assign(parser, Token(0));
    const char *target = stmt_start;

    pos = flecs_script_parse_assign_target(parser, pos, stmt);
    if (!pos) {
        goto error;
    }

    ecs_script_assign_step_t *first = ecs_vec_first(&stmt->steps);
    if (first->index && first->index->kind == EcsExprIdentifier) {
        stmt->entity = (ecs_expr_node_t*)flecs_expr_identifier(
            parser, stmt->name);
        stmt->entity->pos = target;
        stmt->entity->end = target + ecs_os_strlen(stmt->name);
    }

    Parse(
        // value[0] = expr\n
        case '=': {
            Expr({
                stmt->expr = EXPR;
                EndOfRule;
            })
        }

        // value[0] += expr\n
        case EcsTokAddAssign:
        case EcsTokSubAssign:
        case EcsTokMulAssign:
        case EcsTokDivAssign: {
            ecs_expr_node_t *left = NULL;
            bool significant_newline = parser->significant_newline;
            parser->significant_newline = false;
            target = flecs_script_parse_expr(parser, target, 0, &left);
            parser->significant_newline = significant_newline;
            if (!target) {
                goto error;
            }

            return flecs_script_parse_compound_assign(
                parser, pos, stmt, t->kind, left);
        }
    )
}

// try
try_stmt: {
    // try {
    Parse_1('{', {
        ecs_script_try_t *stmt = flecs_script_insert_try(parser);
        pos = flecs_script_scope(parser, stmt->try_scope, pos);
        if (!pos) {
            goto error;
        }

        Loop(
            // try { } catch
            LookAheadSkipNewlines_1(EcsTokKeywordCatch,
                Consume();
                ecs_script_catch_t *clause = flecs_script_try_add_catch(
                    parser, stmt);

                Parse(
                    // try { } catch {
                    case '{': {
                        pos = flecs_script_scope(parser, clause->scope, pos);
                        if (!pos) {
                            goto error;
                        }

                        continue;
                    }

                    // try { } catch(
                    case '(': {
                        // try { } catch(Error)
                        Parse_2(EcsTokIdentifier, ')', {
                            if (Token(4)[0] == '$') {
                                Error("variable not allowed as catch error");
                            }

                            clause->error = Token(4);

                            // try { } catch(Error) {
                            Parse_1('{', {
                                pos = flecs_script_scope(
                                    parser, clause->scope, pos);
                                if (!pos) {
                                    goto error;
                                }

                                continue;
                            })
                        })
                    }
                )
            )

            if (!ecs_vec_count(&stmt->catches)) {
                Error("expected 'catch' after 'try' block");
            }

            EndOfRule;
        )
    })
}

// include foo.flecs
include_stmt: {
    if (parser->scope != parser->script->root) {
        Error("'include' must be declared in the root scope of a script");
    }

    {
        int32_t last = flecs_script_last_stmt_kind(parser->scope);
        if (last != -1 && last != EcsAstModule && last != EcsAstInclude) {
            Error(
                "'include' must be declared before statements other than "
                "'module'");
        }
    }

    {
        ecs_token_t filename;
        pos = flecs_tokenizer_line(parser, pos, &filename, true);
        if (!pos) {
            goto error;
        }
        if (!filename.value[0]) {
            Error("expected filename after 'include'");
        }

        flecs_script_insert_include(parser, filename.value);
        EndOfRule;
    }
}

// (
paren: {
    pos = flecs_script_pair(
        parser, pos, &component_first, &component_second);
    if (!pos) {
        goto error;
    }

    // (Likes, Apples):
    LookAhead_1(':',
        Consume();
        goto component_expr;
    )

    // (Likes, Apples) =
    LookAhead_1('=',
        Consume();
        component_partial = true;
        goto component_assign;
    )

    // (IsA, Machine) {
    LookAheadSkipNewlines_1('{',
        Consume();
        ecs_script_pair_scope_t *ps = flecs_script_insert_pair_scope(
            parser, component_first, component_second);
        return flecs_script_scope(parser, ps->scope, pos);
    )

    // (Likes, Apples)
    flecs_script_insert_pair_tag(parser, component_first, component_second);
    EndOfRule;
}

identifier_flag: {
    if (ecs_os_strcmp(Token(0), "auto_override")) {
        Error("invalid flag '%s'", Token(0));
    }

    Parse(
        case '(':
            pos = flecs_script_pair(
                parser, pos, &component_first, &component_second);
            if (!pos) {
                goto error;
            }

            goto flagged_id;
        case EcsTokIdentifier:
            component_first = Token(2);
            goto flagged_id;
    )
}

flagged_id: {
    ecs_script_tag_t *tag = flecs_script_insert_pair_tag(
        parser, component_first, component_second);
    tag->id.flag = ECS_AUTO_OVERRIDE;

    // auto_override | Position: {
    LookAhead_1(':',
        Consume();
        LookAhead_1('{',
            goto component_expr;
        )

        Error("expected '{' after ':'");
    )

    EndOfRule;
}

// facade[0]
identifier_index: {
    if (parser->async_scope) {
        if (flecs_script_is_index_call(parser, pos)) {
            goto identifier_call;
        }

        goto identifier_assign_target;
    }

    component_first = Token(0);

    LookAhead(
        case '}':
        case ']':
        EcsTokEndOfStatement: {
            Error("expected index expression after '%s['",
                component_first);
        }
    )

    Expr(
        component_index = EXPR;
    )

    Parse_1(']',
        // facade[0]:
        LookAhead_1(':',
            Consume();
            goto component_expr;
        )

        goto insert_tag;
    )
}

// Position:
identifier_colon: {
    component_first = Token(0);
    LookAhead(
        case '[':
            component_collection = true;
            goto component_expr;
        case '{':
        case EcsTokKeywordMatch:
            goto component_expr;
    )

    bool is_inherit = tokenizer->tokens[0].kind == EcsTokString;
    if (!is_inherit) {
        LookAheadAny_2(case EcsTokIdentifier:, case '{': case ',':,
            is_inherit = Token(2)[0] != '$';
        )
    }

    if (!is_inherit) {
        goto component_expr;
    }

    // enterprise : SpaceShip
    Parse_1(EcsTokIdentifier, {
        ecs_script_entity_t *entity = flecs_script_insert_entity_w_token(
            parser, &tokenizer->tokens[0], pos);
        if (!entity) {
            goto error;
        }

        if (!ecs_os_strcmp(Token(2), "Prefab")) {
            Warning("'%s : Prefab' creates a live instance, not a "
                "prefab; use 'prefab %s' instead", Token(0), Token(0));
        }

        pos = flecs_script_base_list(parser, entity, Token(2), pos);
        if (!pos) {
            goto error;
        }

        Parse(
            // enterprise : SpaceShip {
            case '{':
                return flecs_script_entity_scope(parser, entity, pos);
        )
    })
}

// Spaceship enterprise
identifier_identifier: {
    if (parser->async_scope && !ecs_os_strcmp(Token(0), "emit")) {
        goto emit_stmt;
    }

    ecs_script_entity_t *entity = flecs_script_insert_entity_w_token(
        parser, &tokenizer->tokens[1], pos);
    if (!entity) {
        goto error;
    }

    entity->kind = Token(0);

    // event Build(
    if (!ecs_os_strcmp(entity->kind, "event")) {
        entity->kind = "struct";
        entity->is_event = true;
    }

    // Spaceship enterprise :
    LookAhead_1(':', 
        Consume();

        Parse_1(EcsTokIdentifier, {
            pos = flecs_script_base_list(parser, entity, Token(3), pos);
            if (!pos) {
                goto error;
            }

            goto identifier_identifier_x;
        })
    )

identifier_identifier_x:
    // Spaceship enterprise(
    LookAhead_1('(',
        Consume();
        return flecs_script_paren_expr(parser, entity->kind, entity, pos);
    )

    // Spaceship enterprise {
    // Spaceship enterprise\n{
    LookAheadSkipNewlines_1('{',
        Consume();
        return flecs_script_entity_scope(parser, entity, pos);
    )

    EndOfRule;
}

// SpaceShip(
identifier_paren: {
    if (parser->async_scope) {
        goto identifier_call;
    }

    return flecs_script_paren_expr(parser, Token(0),
        flecs_script_insert_entity(parser, NULL), pos);
}

component_assign: {
    LookAhead_1('[',
        component_collection = true;
    )

    goto component_expr;
}

component_expr: {
    Expr({
        ecs_script_component_t *comp = flecs_script_insert_pair_component(
            parser, component_first, component_second);
        comp->expr = EXPR;
        comp->is_collection = component_collection;
        comp->is_partial = component_partial;
        comp->id.index_expr = component_index;
        EndOfRule;
    })
}

    Error("unexpected end of rule (parser error)");
error:
    flecs_expr_visit_free(&parser->script->pub, component_index);
    return NULL;
}

const char* flecs_script_stmt(
    ecs_parser_t *parser,
    const char *pos)
{
    ecs_script_scope_t *scope = parser->scope;
    int32_t first = scope ? ecs_vec_count(&scope->stmts) : 0;

    pos = flecs_script_stmt_parse(parser, pos);

    if (pos && scope) {
        const char *end = flecs_parser_stmt_end(parser, pos);
        ecs_script_node_t **stmts = ecs_vec_first_t(
            &scope->stmts, ecs_script_node_t*);
        int32_t i, count = ecs_vec_count(&scope->stmts);
        bool is_fn = first < count && stmts[first]->kind == EcsAstFunction;
        for (i = first; i < count; i ++) {
            /* Statements for the annotations of a function can't be edited */
            if (!stmts[i]->end && !(is_fn && i > first)) {
                stmts[i]->end = end;
            }
        }

        if (is_fn) {
            flecs_script_fn_annots(parser, first);
        }
    }

    return pos;
}

/* Parse a single statement, and verify that it is followed by a statement
 * separator (';', newline, end of scope or end of script). */
const char* flecs_script_stmt_w_separator(
    ecs_parser_t *parser,
    const char *pos)
{
    pos = flecs_script_stmt(parser, pos);
    if (!pos) {
        return NULL;
    }

    ecs_token_t token;
    const char *old_token_cur = parser->token_cur;
    const char *lookahead = flecs_token(parser, pos, &token, true);
    flecs_token_restore(parser, old_token_cur);

    if (!lookahead) {
        return NULL;
    }

    switch(token.kind) {
    EcsTokEndOfStatement:
        return lookahead;
    case EcsTokScopeClose:
        return pos;
    default:
        break;
    }

    ecs_parser_error(parser->name, parser->code,
        flecs_parser_errpos(parser, lookahead - 1), "missing ; or newline");

    return NULL;
}

ecs_script_t* flecs_script_parse_init(
    ecs_world_t *world,
    ecs_allocator_t *allocator,
    const char *name,
    const char *code,
    ecs_parser_t *parser)
{
    if (!code) {
        code = "";
    }

    ecs_script_t *script = flecs_script_new(world, allocator);
    script->name = ecs_os_strdup(name);
    script->code = ecs_os_strdup(code);

    ecs_script_impl_t *impl = flecs_script_impl(script);

    *parser = (ecs_parser_t){
        .world = world,
        .name = script->name,
        .code = script->code,
        .pos = script->code,
        .script = impl,
        .scope = impl->root,
        .significant_newline = true
    };

    /* Allocate a buffer that is able to store all parsed tokens. Multiply the
     * size of the script by two so that there is enough space to add \0
     * terminators and expression delimiters ('""')
     * The token buffer will exist for as long as the script object exists, and
     * ensures that AST nodes don't need to do separate allocations for the data
     * they contain. */
    impl->token_buffer_size = ecs_os_strlen(code) * 2 + 1;
    impl->token_buffer = ecs_os_malloc(impl->token_buffer_size);
    parser->token_cur = impl->token_buffer;
    parser->token_end = &impl->token_buffer[impl->token_buffer_size];

    return script;
}

static void flecs_script_append_using(
    ecs_script_scope_t *scope,
    ecs_strbuf_t *buf)
{
    if (scope->parent) {
        flecs_script_append_using(scope->parent, buf);
    }

    int32_t i, count = ecs_vec_count(&scope->stmts);
    ecs_script_node_t **stmts = ecs_vec_first(&scope->stmts);
    for (i = 0; i < count; i ++) {
        if (stmts[i]->kind == EcsAstUsing) {
            ecs_script_using_t *using_node = (ecs_script_using_t*)stmts[i];
            ecs_strbuf_appendlit(buf, "using ");
            for (const char *ch = using_node->name; *ch; ch ++) {
                if (!isalnum((unsigned char)*ch) && !strchr("_.$#", *ch)) {
                    ecs_strbuf_appendch(buf, '\\');
                }
                ecs_strbuf_appendch(buf, *ch);
            }
            ecs_strbuf_appendch(buf, ';');
        }
    }
}

ecs_script_t* flecs_script_parse_nested(
    ecs_parser_t *outer,
    const char *code,
    const char **next)
{
    const char *end = flecs_token_skip_group(outer, code, '{');
    if (!end) {
        end = &code[ecs_os_strlen(code)];
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    flecs_script_append_using(outer->scope, &buf);

    const char *outer_code = outer->code;
    const char *outer_open = &outer_code[flecs_parser_errpos(outer, code - 1)];
    const char *line_start = outer_code;
    const char *ptr;
    for (ptr = outer_code; ptr < outer_open; ptr ++) {
        if (ptr[0] == '\n') {
            ecs_strbuf_appendch(&buf, '\n');
            line_start = ptr + 1;
        }
    }

    int32_t column = flecs_ito(int32_t, outer_open - line_start);
    if (line_start == outer_code) {
        column -= ecs_strbuf_written(&buf);
    }

    for (; column > 0; column --) {
        ecs_strbuf_appendch(&buf, ' ');
    }

    int32_t open_offset = ecs_strbuf_written(&buf);
    ecs_strbuf_appendch(&buf, '{');
    ecs_strbuf_appendstrn(&buf, code, flecs_ito(int32_t, end - code));
    char *nested_code = ecs_strbuf_get(&buf);

    ecs_parser_t parser;
    ecs_script_t *script = flecs_script_parse_init(
        outer->script->pub.world, NULL, outer->name, nested_code, &parser);
    ecs_os_free(nested_code);
    parser.scope_depth = outer->scope_depth;
    parser.expr_depth = outer->expr_depth;
    ecs_script_impl_t *impl = flecs_script_impl(script);

    const char *open = &script->code[open_offset];
    const char *pos = flecs_parser_skip_newlines(&parser, script->code);
    while (pos < open) {
        pos = flecs_script_stmt_w_separator(&parser, pos);
        if (!pos) {
            goto error;
        }

        pos = flecs_parser_skip_newlines(&parser, pos);
    }

    ecs_assert(pos == open, ECS_INTERNAL_ERROR, NULL);
    pos = flecs_script_scope(&parser, impl->root, open + 1);
    if (!pos) {
        goto error;
    }

    *next = code + (pos - (open + 1));
    ECS_CONST_CAST(char*, open)[0] = ' ';
    ECS_CONST_CAST(char*, pos)[-1] = '\0';
    impl->token_remaining = parser.token_cur;
    return script;

error:
    ecs_script_free(script);
    return NULL;
}

ecs_script_t* ecs_script_parse(
    ecs_world_t *world,
    const char *name,
    const char *code,
    const ecs_script_eval_desc_t *desc,
    ecs_script_eval_result_t *result)
{
    if (result) {
        flecs_log_capture_push(true);
    }

    ecs_parser_t parser;
    ecs_script_t *script = flecs_script_parse_init(
        world, NULL, name, code, &parser);
    ecs_script_impl_t *impl = flecs_script_impl(script);

    if (desc && desc->skip_unknown) {
        impl->skip_unknown = true;
    }

    if (desc && desc->ir) {
        impl->ir_enabled = true;
    }

    /* Start parsing code */
    const char *pos = script->code;

    do {
        pos = flecs_script_stmt_w_separator(&parser, pos);
        if (!pos) {
            /* NULL means error */
            goto error;
        }

        if (!pos[0]) {
            /* \0 means end of input */
            break;
        }
    } while (true);

    impl->token_remaining = parser.token_cur;

    if (result) {
        ecs_os_free(flecs_log_capture_pop(NULL, NULL));
    }

    return script;
error:
    if (result) {
        result->error = flecs_log_capture_pop(
            &result->line, &result->column);
    }

    ecs_script_free(script);
    return NULL;
}

#endif
