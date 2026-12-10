/**
 * @file addons/script/tokenize.c
 * @brief Split script code into tokens for syntax highlighting.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT

#include "script.h"

static const char *flecs_script_token_keywords[] = {
    "with", "using", "prop", "mut", "const", "match", "new", "export", "if",
    "else", "for", "in", "template", "module", "include", "fn", "await", "try",
    "catch", "continue", "break", "async", "while", "script", "query",
    "struct", "enum", NULL
};

static void flecs_script_token_add(
    const char *code,
    ecs_vec_t *tokens,
    const char *start,
    const char *end,
    ecs_script_token_kind_t kind)
{
    if (end > start) {
        ecs_script_token_t *t = ecs_vec_append_t(
            NULL, tokens, ecs_script_token_t);
        t->start = flecs_ito(int32_t, start - code);
        t->end = flecs_ito(int32_t, end - code);
        t->kind = kind;
    }
}

static bool flecs_script_token_ident_start(
    char c)
{
    return isalpha((unsigned char)c) || c == '_' || c == '$' || c == '#' ||
        (unsigned char)c >= 0x80;
}

static bool flecs_script_token_ident(
    char c)
{
    return flecs_script_token_ident_start(c) || isdigit((unsigned char)c);
}

static ecs_script_token_kind_t flecs_script_token_word(
    const char *start,
    const char *last,
    const char *end)
{
    if (start[0] == '$') {
        return EcsScriptTokenVariable;
    }

    ecs_size_t len = flecs_ito(ecs_size_t, end - start);
    if (last == start) {
        int32_t i;
        for (i = 0; flecs_script_token_keywords[i]; i ++) {
            const char *kw = flecs_script_token_keywords[i];
            if (ecs_os_strlen(kw) == len && !ecs_os_strncmp(kw, start, len)) {
                return EcsScriptTokenKeyword;
            }
        }

        if ((len == 4 && !ecs_os_strncmp(start, "true", 4)) ||
            (len == 5 && !ecs_os_strncmp(start, "false", 5)) ||
            (len == 4 && !ecs_os_strncmp(start, "null", 4)))
        {
            return EcsScriptTokenConstant;
        }
    }

    if (isupper((unsigned char)last[0])) {
        return EcsScriptTokenType;
    }

    return EcsScriptTokenIdentifier;
}

static const char* flecs_script_tokenize_code(
    const char *code,
    const char *pos,
    ecs_vec_t *tokens,
    bool nested);

/* A string or a char. The expressions a double quoted string interpolates are
 * split into tokens of their own. */
static const char* flecs_script_tokenize_string(
    const char *code,
    const char *pos,
    ecs_vec_t *tokens)
{
    char delim = pos[0];
    const char *start = pos;
    pos ++;

    while (pos[0] && pos[0] != delim) {
        if (pos[0] == '\\' && pos[1]) {
            pos += 2;
            continue;
        }

        if (delim == '"' && pos[0] == '{') {
            flecs_script_token_add(code, tokens, start, pos,
                EcsScriptTokenString);
            flecs_script_token_add(code, tokens, pos, pos + 1,
                EcsScriptTokenPunctuation);
            pos = flecs_script_tokenize_code(code, pos + 1, tokens, true);
            if (pos[0] == '}') {
                flecs_script_token_add(code, tokens, pos, pos + 1,
                    EcsScriptTokenPunctuation);
                pos ++;
            }

            start = pos;
            continue;
        }

        pos ++;
    }

    if (pos[0] == delim) {
        pos ++;
    }

    flecs_script_token_add(code, tokens, start, pos, EcsScriptTokenString);

    return pos;
}

static const char* flecs_script_tokenize_number(
    const char *pos)
{
    if (pos[0] == '0' && (pos[1] == 'x' || pos[1] == 'X')) {
        pos += 2;
        while (isxdigit((unsigned char)pos[0])) {
            pos ++;
        }

        return pos;
    }

    while (isdigit((unsigned char)pos[0]) ||
        (pos[0] == '.' && isdigit((unsigned char)pos[1])))
    {
        pos ++;
    }

    if ((pos[0] == 'e' || pos[0] == 'E') && (isdigit((unsigned char)pos[1]) ||
        ((pos[1] == '-' || pos[1] == '+') && isdigit((unsigned char)pos[2]))))
    {
        pos += 2;
        while (isdigit((unsigned char)pos[0])) {
            pos ++;
        }
    }

    return pos;
}

/* An identifier or a path, which ends at a range operator (..). */
static const char* flecs_script_tokenize_word(
    const char *code,
    const char *pos,
    ecs_vec_t *tokens)
{
    const char *start = pos, *last = pos;
    bool var = pos[0] == '$';
    pos ++;

    while (pos[0]) {
        if (flecs_script_token_ident(pos[0])) {
            pos ++;
        } else if (!var && pos[0] == '.' && flecs_script_token_ident_start(pos[1])) {
            last = pos + 1;
            pos ++;
        } else if (pos[0] == '\\' && pos[1] == '.') {
            pos += 2;
        } else {
            break;
        }
    }

    flecs_script_token_add(code, tokens, start, pos,
        flecs_script_token_word(start, last, pos));

    return pos;
}

static const char* flecs_script_tokenize_operator(
    const char *code,
    const char *pos,
    ecs_vec_t *tokens)
{
    static const char *pairs[] = {
        "==", "!=", ">=", "<=", "&&", "||", "->", "+=", "-=", "*=", "/=", "<<",
        ">>", "..", "?[", NULL
    };

    int32_t i;
    for (i = 0; pairs[i]; i ++) {
        if (pos[0] == pairs[i][0] && pos[1] == pairs[i][1]) {
            flecs_script_token_add(code, tokens, pos, pos + 2,
                EcsScriptTokenOperator);
            return pos + 2;
        }
    }

    if (strchr("{}()[],;:.", pos[0])) {
        flecs_script_token_add(code, tokens, pos, pos + 1,
            EcsScriptTokenPunctuation);
    } else if (strchr("=+-*/%<>!&|^~?", pos[0])) {
        flecs_script_token_add(code, tokens, pos, pos + 1,
            EcsScriptTokenOperator);
    }

    return pos + 1;
}

/* Code up to its end, or for an interpolated expression up to the } that
 * closes it. */
static const char* flecs_script_tokenize_code(
    const char *code,
    const char *pos,
    ecs_vec_t *tokens,
    bool nested)
{
    int32_t depth = 0;

    while (pos[0]) {
        char c = pos[0];
        const char *start = pos;

        if (isspace((unsigned char)c)) {
            pos ++;
        } else if (nested && c == '}' && !depth) {
            break;
        } else if (c == '/' && pos[1] == '/') {
            while (pos[0] && pos[0] != '\n') {
                pos ++;
            }

            flecs_script_token_add(code, tokens, start, pos,
                EcsScriptTokenComment);
        } else if (c == '/' && pos[1] == '*') {
            pos += 2;
            while (pos[0] && !(pos[0] == '*' && pos[1] == '/')) {
                pos ++;
            }

            pos += pos[0] ? 2 : 0;
            flecs_script_token_add(code, tokens, start, pos,
                EcsScriptTokenComment);
        } else if (c == '"' || c == '\'' || c == '`') {
            pos = flecs_script_tokenize_string(code, pos, tokens);
        } else if (isdigit((unsigned char)c) ||
            (c == '.' && isdigit((unsigned char)pos[1])))
        {
            pos = flecs_script_tokenize_number(pos);
            flecs_script_token_add(code, tokens, start, pos,
                EcsScriptTokenNumber);
        } else if (c == '@') {
            pos ++;
            while (flecs_script_token_ident(pos[0])) {
                pos ++;
            }

            flecs_script_token_add(code, tokens, start, pos,
                EcsScriptTokenAnnotation);
        } else if (flecs_script_token_ident_start(c)) {
            pos = flecs_script_tokenize_word(code, pos, tokens);
        } else {
            if (c == '{') {
                depth ++;
            } else if (c == '}' && depth) {
                depth --;
            }

            pos = flecs_script_tokenize_operator(code, pos, tokens);
        }
    }

    return pos;
}

int32_t ecs_script_tokenize(
    const char *code,
    ecs_vec_t *tokens)
{
    ecs_check(tokens != NULL, ECS_INVALID_PARAMETER, NULL);

    int32_t count = ecs_vec_count(tokens);
    if (code) {
        flecs_script_tokenize_code(code, code, tokens, false);
    }

    return ecs_vec_count(tokens) - count;
error:
    return 0;
}

#endif
