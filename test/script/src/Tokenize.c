#include <script.h>

static void tokens_expect(
    const char *code,
    const char **texts,
    const ecs_script_token_kind_t *kinds,
    int32_t count)
{
    ecs_os_set_api_defaults();
    ecs_vec_t tokens;
    ecs_vec_init_t(NULL, &tokens, ecs_script_token_t, 0);
    test_int(ecs_script_tokenize(code, &tokens), count);
    test_int(ecs_vec_count(&tokens), count);
    ecs_script_token_t *t = ecs_vec_first_t(&tokens, ecs_script_token_t);
    for (int32_t i = 0; i < count && i < ecs_vec_count(&tokens); i ++) {
        char *text = flecs_asprintf("%.*s", t[i].end - t[i].start, &code[t[i].start]);
        if (ecs_os_strcmp(text, texts[i]) || t[i].kind != kinds[i]) {
            printf("token %d: '%s' kind %d, expected '%s' kind %d\n",
                i, text, t[i].kind, texts[i], kinds[i]);
        }
        test_str(text, texts[i]);
        test_int(t[i].kind, kinds[i]);
        ecs_os_free(text);
    }
    ecs_vec_fini_t(NULL, &tokens, ecs_script_token_t);
}

void Tokenize_entity_with_component(void) {
    const char *code = "e { Position: {x: 10, y: -2.5e3} }";
    const char *texts[] = {
        "e", "{", "Position", ":", "{", "x", ":", "10", ",", "y", ":", "-",
        "2.5e3", "}", "}"
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenIdentifier, EcsScriptTokenPunctuation,
        EcsScriptTokenType, EcsScriptTokenPunctuation,
        EcsScriptTokenPunctuation, EcsScriptTokenIdentifier,
        EcsScriptTokenPunctuation, EcsScriptTokenNumber,
        EcsScriptTokenPunctuation, EcsScriptTokenIdentifier,
        EcsScriptTokenPunctuation, EcsScriptTokenOperator,
        EcsScriptTokenNumber, EcsScriptTokenPunctuation,
        EcsScriptTokenPunctuation
    };
    tokens_expect(code, texts, kinds, 15);
}

void Tokenize_keywords_and_constants(void) {
    const char *code = "const x = true\nif $y == false { template T {} }";
    const char *texts[] = {
        "const", "x", "=", "true", "if", "$y", "==", "false", "{",
        "template", "T", "{", "}", "}"
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenKeyword, EcsScriptTokenIdentifier,
        EcsScriptTokenOperator, EcsScriptTokenConstant,
        EcsScriptTokenKeyword, EcsScriptTokenVariable,
        EcsScriptTokenOperator, EcsScriptTokenConstant,
        EcsScriptTokenPunctuation, EcsScriptTokenKeyword,
        EcsScriptTokenType, EcsScriptTokenPunctuation,
        EcsScriptTokenPunctuation, EcsScriptTokenPunctuation
    };
    tokens_expect(code, texts, kinds, 14);
}

void Tokenize_paths(void) {
    const char *code = "box.transform.Position flecs.core 0..10 a.b";
    const char *texts[] = {
        "box.transform.Position", "flecs.core", "0", "..", "10", "a.b"
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenType, EcsScriptTokenIdentifier,
        EcsScriptTokenNumber, EcsScriptTokenOperator,
        EcsScriptTokenNumber, EcsScriptTokenIdentifier
    };
    tokens_expect(code, texts, kinds, 6);
}

void Tokenize_comments(void) {
    const char *code = "a // line\n/* block\n x */ b /* open";
    const char *texts[] = {
        "a", "// line", "/* block\n x */", "b", "/* open"
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenIdentifier, EcsScriptTokenComment,
        EcsScriptTokenComment, EcsScriptTokenIdentifier,
        EcsScriptTokenComment
    };
    tokens_expect(code, texts, kinds, 5);
}

void Tokenize_strings(void) {
    const char *code = "\"a \\\" b\" 'c' \"open";
    const char *texts[] = {
        "\"a \\\" b\"", "'c'", "\"open"
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenString, EcsScriptTokenString, EcsScriptTokenString
    };
    tokens_expect(code, texts, kinds, 3);
}

void Tokenize_interpolation(void) {
    const char *code = "\"n: {x + 1}!\" \"\\{no}\"";
    const char *texts[] = {
        "\"n: ", "{", "x", "+", "1", "}", "!\"", "\"\\{no}\""
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenString, EcsScriptTokenPunctuation,
        EcsScriptTokenIdentifier, EcsScriptTokenOperator,
        EcsScriptTokenNumber, EcsScriptTokenPunctuation,
        EcsScriptTokenString, EcsScriptTokenString
    };
    tokens_expect(code, texts, kinds, 8);
}

void Tokenize_nested_interpolation(void) {
    const char *code = "\"{v({a: 1}).x}\"";
    const char *texts[] = {
        "\"", "{", "v", "(", "{", "a", ":", "1", "}", ")", ".", "x", "}", "\""
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenString, EcsScriptTokenPunctuation,
        EcsScriptTokenIdentifier, EcsScriptTokenPunctuation,
        EcsScriptTokenPunctuation, EcsScriptTokenIdentifier,
        EcsScriptTokenPunctuation, EcsScriptTokenNumber,
        EcsScriptTokenPunctuation, EcsScriptTokenPunctuation,
        EcsScriptTokenPunctuation, EcsScriptTokenIdentifier,
        EcsScriptTokenPunctuation, EcsScriptTokenString
    };
    tokens_expect(code, texts, kinds, 14);
}

void Tokenize_annotation(void) {
    const char *code = "@tree Parent\ne {}";
    const char *texts[] = {
        "@tree", "Parent", "e", "{", "}"
    };
    ecs_script_token_kind_t kinds[] = {
        EcsScriptTokenAnnotation, EcsScriptTokenType,
        EcsScriptTokenIdentifier, EcsScriptTokenPunctuation,
        EcsScriptTokenPunctuation
    };
    tokens_expect(code, texts, kinds, 5);
}

void Tokenize_empty(void) {
    ecs_os_set_api_defaults();
    ecs_vec_t tokens;
    ecs_vec_init_t(NULL, &tokens, ecs_script_token_t, 0);
    test_int(ecs_script_tokenize("", &tokens), 0);
    test_int(ecs_script_tokenize(NULL, &tokens), 0);
    test_int(ecs_script_tokenize("  \n\t ", &tokens), 0);
    test_int(ecs_vec_count(&tokens), 0);
    ecs_vec_fini_t(NULL, &tokens, ecs_script_token_t);
}

void Tokenize_appends(void) {
    ecs_os_set_api_defaults();
    ecs_vec_t tokens;
    ecs_vec_init_t(NULL, &tokens, ecs_script_token_t, 0);
    test_int(ecs_script_tokenize("a b", &tokens), 2);
    test_int(ecs_script_tokenize("c", &tokens), 1);
    test_int(ecs_vec_count(&tokens), 3);
    test_int(ecs_vec_get_t(&tokens, ecs_script_token_t, 2)->start, 0);
    ecs_vec_fini_t(NULL, &tokens, ecs_script_token_t);
}
