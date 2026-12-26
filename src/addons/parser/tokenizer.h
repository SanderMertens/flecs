/**
 * @file addons/parser/tokenizer.h
 * @brief Parser tokenizer.
 */

#ifndef FLECS_PARSER_TOKENIZER_H
#define FLECS_PARSER_TOKENIZER_H

#ifndef ECS_PARSER_MAX_TOKENS
#define ECS_PARSER_MAX_TOKENS (32)
#endif

/* Tokenizer */
typedef enum ecs_token_kind_t {
    EcsTokEnd = '\0',
    EcsTokUnknown,
    EcsTokScopeOpen = '{',
    EcsTokScopeClose = '}',
    EcsTokParenOpen = '(',
    EcsTokParenClose = ')',
    EcsTokBracketOpen = '[',
    EcsTokBracketClose = ']',
    EcsTokMember = '.',
    EcsTokComma = ',',
    EcsTokSemiColon = ';',
    EcsTokColon = ':',
    EcsTokAssign = '=',
    EcsTokAdd = '+',
    EcsTokSub = '-',
    EcsTokMul = '*',
    EcsTokDiv = '/',
    EcsTokMod = '%',
    EcsTokBitwiseOr = '|',
    EcsTokBitwiseAnd = '&',
    EcsTokBitwiseXor = '^',
    EcsTokBitwiseNot = '~',
    EcsTokNot = '!',
    EcsTokOptional = '?',
    EcsTokAnnotation = '@',
    EcsTokNewline = '\n',
    EcsTokChar = '\'',
    EcsTokGt = '>',
    EcsTokLt = '<',
    EcsTokEq = 128,
    EcsTokNeq,
    EcsTokGtEq,
    EcsTokLtEq,
    EcsTokAnd,
    EcsTokOr,
    EcsTokMatch,
    EcsTokRange,
    EcsTokShiftLeft,
    EcsTokShiftRight,
    EcsTokAddAssign,
    EcsTokSubAssign,
    EcsTokMulAssign,
    EcsTokDivAssign,
    EcsTokHasBracketOpen,
    EcsTokArrow,
    EcsTokIdentifier,
    EcsTokString,
    EcsTokNumber,
    EcsTokKeywordWith,
    EcsTokKeywordUsing,
    EcsTokKeywordProp,
    EcsTokKeywordMut,
    EcsTokKeywordConst,
    EcsTokKeywordMatch,
    EcsTokKeywordNew,
    EcsTokKeywordExport,
    EcsTokKeywordIf,
    EcsTokKeywordElse,
    EcsTokKeywordFor,
    EcsTokKeywordIn,
    EcsTokKeywordTemplate,
    EcsTokKeywordModule,
    EcsTokKeywordInclude,
    EcsTokKeywordFn,
    EcsTokKeywordAwait,
    EcsTokKeywordTry,
    EcsTokKeywordCatch,
    EcsTokKeywordContinue,
    EcsTokKeywordBreak,
    EcsTokKeywordAsync,
    EcsTokKeywordWhile,
    EcsTokKeywordScript,
    EcsTokKeywordQuery,
    EcsTokLast
} ecs_token_kind_t;

typedef struct ecs_token_t {
    const char *value;
    ecs_token_kind_t kind;
} ecs_token_t;

typedef struct ecs_token_scan_t {
    const char *pos;
    const char *start;
    const char *end;
    char *token_cur;
    char *token_next;
    ecs_token_t token;
    bool significant_newline;
} ecs_token_scan_t;

typedef struct ecs_tokenizer_t {
    int32_t count;
    ecs_token_t stack[ECS_PARSER_MAX_TOKENS];
    ecs_token_t *tokens;
} ecs_tokenizer_t;

const char* flecs_tokenizer_line(
    ecs_parser_t *parser,
    const char *ptr,
    ecs_token_t *out,
    bool stmt_end);

const char* flecs_token_kind_str(
    ecs_token_kind_t kind);

const char* flecs_token_str(
    ecs_token_kind_t kind);

const char* flecs_token(
    ecs_parser_t *parser,
    const char *ptr,
    ecs_token_t *out,
    bool is_lookahead);

const char* flecs_token_peek(
    ecs_parser_t *parser,
    const char *pos,
    ecs_token_t *out);

const char* flecs_token_skip_group(
    ecs_parser_t *parser,
    const char *pos,
    ecs_token_kind_t open);

void flecs_token_restore(
    ecs_parser_t *parser,
    const char *token_cur);

const char* flecs_scan_whitespace(
    ecs_parser_t *parser,
    const char *pos);

const char* flecs_scan_whitespace_and_comment(
    ecs_parser_t *parser,
    const char *pos,
    bool *newline);

const char* flecs_parser_skip_newlines(
    ecs_parser_t *parser,
    const char *pos);

const char* flecs_tokenizer_identifier(
    ecs_parser_t *parser,
    const char *pos,
    ecs_token_t *out);

int64_t flecs_parser_errpos(
    const ecs_parser_t *parser,
    const char *pos);

const char* flecs_parser_stmt_end(
    const ecs_parser_t *parser,
    const char *pos);

#endif
