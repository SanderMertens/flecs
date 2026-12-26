/**
 * @file addons/json/json.c
 * @brief JSON serializer utilities.
 */

#include "json.h"

#ifdef FLECS_JSON

static const char* flecs_json_token_str(
    ecs_json_token_t token_kind)
{
    switch(token_kind) {
    case JsonObjectOpen: return "{";
    case JsonObjectClose: return "}";
    case JsonArrayOpen: return "[";
    case JsonArrayClose: return "]";
    case JsonColon: return ":";
    case JsonComma: return ",";
    case JsonNumber: return "number";
    case JsonLargeInt: return "large integer";
    case JsonLargeString:
    case JsonString: return "string";
    case JsonBoolean: return "bool";
    case JsonTrue: return "true";
    case JsonFalse: return "false";
    case JsonNull: return "null";
    case JsonInvalid: return "invalid";
    default:
        ecs_throw(ECS_INTERNAL_ERROR, NULL);
    }
error:
    return "<<invalid token kind>>";
}

static const char* flecs_json_scan_string(
    const char *json,
    char *token,
    ecs_strbuf_t *buf)
{
    const char *start = json;
    char *ptr = token;
    for (json ++; json[0] != '"'; ) {
        char esc[4];
        const char *src = json;
        for (; json[0] && json[0] != '"' && json[0] != '\\'; json ++) { }
        int32_t len = flecs_ito(int32_t, json - src);
        if (!len && (!json[0] || !(json = flecs_chrparse(json, esc, &len)))) {
            return NULL;
        }

        src = src[0] == '\\' ? esc : src;

        if (token) {
            if (ptr - token + len >= ECS_MAX_TOKEN_SIZE) {
                return start;
            }

            ecs_os_memcpy(ptr, src, len);
            ptr += len;
        } else if (buf) {
            ecs_strbuf_appendstrn(buf, src, len);
        }
    }

    if (ptr) {
        ptr[0] = '\0';
    }

    return json + 1;
}

const char* flecs_json_next_token(
    const char *json,
    ecs_json_token_t *token_kind,
    char *token,
    double *number)
{
    ecs_assert(json != NULL, ECS_INTERNAL_ERROR, NULL);
    json = flecs_parse_ws_eol(json);

    const char *result;
    char ch = json[0];

    switch (ch) {
    case '{': token_kind[0] = JsonObjectOpen; return json + 1;
    case '}': token_kind[0] = JsonObjectClose; return json + 1;
    case '[': token_kind[0] = JsonArrayOpen; return json + 1;
    case ']': token_kind[0] = JsonArrayClose; return json + 1;
    case ':': token_kind[0] = JsonColon; return json + 1;
    case ',': token_kind[0] = JsonComma; return json + 1;
    }

    if (ch == '"') {
        const char *end = flecs_json_scan_string(json, token, NULL);
        token_kind[0] = !end ? JsonInvalid :
            end == json ? JsonLargeString : JsonString;
        return end;
    } else if ((isdigit(ch) || (ch == '-')) &&
        (result = flecs_parse_digit(json, token, ECS_MAX_TOKEN_SIZE)))
    {
        double sign = ch == '-' ? -1 : 1, value = 0 * sign;
        char *end = &token[ch == '-'];
        for (; isdigit(*end); end ++) {
            value = value * 10 + sign * (*end - '0');
        }

        token_kind[0] = end - token > 15 ? JsonLargeInt : JsonNumber;
        if (*end && result - json <= 16) {
            static const double pow10[] = {1, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7,
                1e8, 1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15, 1e16, 1e17, 1e18,
                1e19, 1e20, 1e21, 1e22};
            int64_t scale = 0;
            if (*end == '.') {
                for (end ++; isdigit(*end); end ++, scale --) {
                    value = value * 10 + sign * (*end - '0');
                }
            }

            if ((*end == 'e' || *end == 'E') && isdigit(end[-1])) {
                scale += strtol(end + 1, &end, 10);
            }

            if (scale < -22 || scale > 22) {
                end = token;
            } else {
                value = scale < 0 ? value / pow10[-scale] : value * pow10[scale];
            }
        }

        if (*end || !isdigit(end[-1])) {
            token_kind[0] = JsonNumber;
            value = strtod(token, &end);
        }

        if (end == &token[result - json]) {
            *number = value;
            return result;
        }
    } else if (isalpha(ch)) {
        if (!ecs_os_strncmp(json, "null", 4)) {
            token_kind[0] = JsonNull;
            json += 4;
        } else if (!ecs_os_strncmp(json, "true", 4)) {
            token_kind[0] = JsonTrue;
            json += 4;
        } else if (!ecs_os_strncmp(json, "false", 5)) {
            token_kind[0] = JsonFalse;
            json += 5;
        }

        if (!isalpha(json[0]) && !isdigit(json[0])) {
            return json;
        }
    }

    token_kind[0] = JsonInvalid;
    return NULL;
}

const char* flecs_json_parse_large_string(
    const char *json,
    ecs_strbuf_t *buf)
{
    const char *result = flecs_json_scan_string(json, NULL, buf);
    if (!result) {
        ecs_strbuf_reset(buf);
    }

    return result;
}

const char* flecs_json_parse_next_member(
    const char *json,
    char *token,
    ecs_json_token_t *token_kind,
    const ecs_from_json_desc_t *desc)
{
    const char *next = flecs_parse_ws_eol(json);
    if (next[0] == '}') {
        *token_kind = JsonObjectClose;
        return next + 1;
    }

    if (next[0] != ',') {
        json = flecs_json_parse(json, token_kind, token);
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected } or ,");
        return NULL;
    }

    json = flecs_json_parse(next + 1, token_kind, token);
    if (*token_kind != JsonString) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected member name");
        return NULL;
    }

    next = flecs_parse_ws_eol(json);
    if (next[0] != ':') {
        json = flecs_json_parse(json, token_kind, token);
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected :");
        return NULL;
    }

    return next + 1;
}

const char* flecs_json_expect(
    const char *json,
    ecs_json_token_t token_kind,
    char *token,
    const ecs_from_json_desc_t *desc)
{
    /* Strings must be handled by flecs_json_expect_string for LargeString */
    ecs_assert(token_kind != JsonString, ECS_INTERNAL_ERROR, NULL);

    ecs_json_token_t kind = 0;
    const char *lah = flecs_json_parse(json, &kind, token);

    if (kind == JsonInvalid) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "invalid json");
        return NULL;
    } else if (kind != token_kind) {
        if (token_kind == JsonBoolean && 
            (kind == JsonTrue || kind == JsonFalse)) 
        {
            /* ok */
        } else {
            ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
                "expected %s, got %s",
                flecs_json_token_str(token_kind), flecs_json_token_str(kind));
            return NULL;
        }
    }

    return lah;
}

const char* flecs_json_expect_string(
    const char *json,
    char *token,
    char **out,
    const ecs_from_json_desc_t *desc)
{
    ecs_json_token_t token_kind = 0;
    json = flecs_json_parse(json, &token_kind, token);
    if (token_kind == JsonInvalid) {
        ecs_parser_error(
            desc->name, desc->expr, json - desc->expr, "invalid json");
        return NULL;
    } else if (token_kind != JsonString && token_kind != JsonLargeString) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected string");
        return NULL;
    }

    if (token_kind == JsonLargeString) {
        ecs_strbuf_t large_token = ECS_STRBUF_INIT;
        json = flecs_json_parse_large_string(json, &large_token);
        if (!json) {
            return NULL;
        }

        if (out) {
            *out = ecs_strbuf_get(&large_token);
        } else {
            ecs_strbuf_reset(&large_token);
        }
    } else if (out) {
        *out = token;
    }

    return json;
}

const char* flecs_json_expect_member(
    const char *json,
    char *token,
    const ecs_from_json_desc_t *desc)
{
    char *out = NULL;
    json = flecs_json_expect_string(json, token, &out, desc);
    if (!json) {
        return NULL;
    }

    if (out != token) {
        ecs_os_free(out);
        ecs_parser_error(desc->name, desc->expr, json - desc->expr,
            "member name exceeds maximum length (%d)", ECS_MAX_TOKEN_SIZE);
        return NULL;
    }

    return flecs_json_expect(json, JsonColon, token, desc);
}

const char* flecs_json_expect_member_name(
    const char *json,
    char *token,
    const char *member_name,
    const ecs_from_json_desc_t *desc)
{
    json = flecs_json_expect_member(json, token, desc);
    if (!json) {
        return NULL;
    }

    if (ecs_os_strcmp(token, member_name)) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected member '%s'", member_name);
        return NULL;
    }

    return json;
}

const char* flecs_json_skip_value(
    const char *json,
    char *token)
{
    ecs_json_token_t kind = JsonInvalid, prev;
    uint64_t objects = 0;
    int32_t depth = 0;
    do {
        prev = kind;
        json = flecs_json_parse(json, &kind, token);
        uint64_t object = kind == JsonObjectOpen || kind == JsonObjectClose;
        if (kind == JsonLargeString) {
            json = flecs_json_scan_string(json, NULL, NULL);
        } else if (kind == JsonObjectOpen || kind == JsonArrayOpen) {
            if (depth == 64) {
                return NULL;
            }
            objects = (objects << 1) | object;
            depth ++;
        } else if (kind == JsonObjectClose || kind == JsonArrayClose) {
            if (!depth || prev == JsonColon || (objects & 1) != object) {
                return NULL;
            }
            objects >>= 1;
            depth --;
        } else if ((!depth || prev == JsonColon) &&
            (kind == JsonColon || kind == JsonComma))
        {
            return NULL;
        }
    } while (json && depth);

    return json;
}

void flecs_json_next(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_list_next(buf);
}

void flecs_json_number(
    ecs_strbuf_t *buf,
    double value)
{
    ecs_strbuf_appendflt(buf, value, '"');
}

void flecs_json_u32(
    ecs_strbuf_t *buf,
    uint32_t value)
{
    ecs_strbuf_appendint(buf, flecs_uto(int64_t, value));
}

void flecs_json_true(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_appendlit(buf, "true");
}

void flecs_json_false(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_appendlit(buf, "false");
}

void flecs_json_bool(
    ecs_strbuf_t *buf,
    bool value)
{
    if (value) {
        flecs_json_true(buf);
    } else {
        flecs_json_false(buf);
    }
}

void flecs_json_null(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_appendlit(buf, "null");
}

void flecs_json_array_push(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_list_push(buf, "[", ", ");
}

void flecs_json_array_pop(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_list_pop(buf, "]");
}

void flecs_json_object_push(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_list_push(buf, "{", ", ");
}

void flecs_json_object_pop(
    ecs_strbuf_t *buf)
{
    ecs_strbuf_list_pop(buf, "}");
}

static void flecs_json_append_escaped(
    ecs_strbuf_t *buf,
    const char *str)
{
    for (const char *ptr = str; ; str = ++ ptr) {
        while (*ptr != '"' && *ptr != '\\' && (unsigned char)*ptr >= 0x20) {
            ptr ++;
        }

        ecs_strbuf_appendstrn(buf, str, flecs_ito(int32_t, ptr - str));
        if (!*ptr) {
            return;
        }

        flecs_json_append_escaped_ch(buf, *ptr);
    }
}

void flecs_json_string_escape_ctrl(
    ecs_strbuf_t *buf,
    const char *value)
{
    if (!value) {
        ecs_strbuf_appendlit(buf, "null");
        return;
    }

    ecs_strbuf_appendch(buf, '"');
    flecs_json_append_escaped(buf, value);
    ecs_strbuf_appendch(buf, '"');
}

void flecs_json_member(
    ecs_strbuf_t *buf,
    const char *name)
{
    ecs_strbuf_list_appendch(buf, '"');
    flecs_json_append_escaped(buf, name);
    ecs_strbuf_appendlit(buf, "\":");
}

static void flecs_json_escape_from(
    ecs_strbuf_t *buf,
    int32_t start)
{
    int32_t i, len = ecs_strbuf_written(buf);
    for (i = start; i < len; i ++) {
        char ch = buf->content[i];
        if (ch == '"' || ch == '\\' || (unsigned char)ch < 0x20) {
            break;
        }
    }

    if (i == len) {
        return;
    }

    char *raw = ecs_os_memdup_n(&buf->content[i], char, len - i);
    buf->length = i;
    for (start = i; i < len; i ++) {
        flecs_json_append_escaped_ch(buf, raw[i - start]);
    }

    ecs_os_free(raw);
}

static void flecs_json_entity_str(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_entity_t e,
    bool path)
{
    const char *lbl = NULL;
    if (path) {
        ecs_get_path_w_sep_buf(world, 0, e, ".", "", buf, false);
        return;
    } else if (!e) {
        lbl = "#0";
    } else {
#ifdef FLECS_DOC
        lbl = ecs_doc_get_name(world, e);
#else
        lbl = ecs_get_name(world, e);
#endif
    }

    if (lbl) {
        ecs_strbuf_appendstr(buf, lbl);
    } else {
        ecs_strbuf_appendch(buf, '#');
        ecs_strbuf_appendint(buf, (uint32_t)e);
    }
}

void flecs_json_path_or_label(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_entity_t e,
    bool path)
{
    ecs_strbuf_appendch(buf, '"');
    int32_t start = ecs_strbuf_written(buf);
    flecs_json_entity_str(buf, world, e, path);
    flecs_json_escape_from(buf, start);
    ecs_strbuf_appendch(buf, '"');
}

void flecs_json_path(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_entity_t e)
{
    flecs_json_path_or_label(buf, world, e, true);
}

void flecs_json_id_str(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_strbuf_appendch(buf, '"');
    int32_t start = ecs_strbuf_written(buf);
    ecs_id_str_buf(world, id, buf);
    flecs_json_escape_from(buf, start);
    ecs_strbuf_appendch(buf, '"');
}

void flecs_json_id(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id)
{
    ecs_strbuf_appendch(buf, '[');
    if (ECS_IS_PAIR(id)) {
        flecs_json_path(buf, world, ecs_pair_first(world, id));
        ecs_strbuf_appendch(buf, ',');
        if (ECS_IS_VALUE_PAIR(id)) {
            ecs_strbuf_appendlit(buf, "\"@");
            ecs_strbuf_appendint(buf, ECS_PAIR_SECOND(id));
            ecs_strbuf_appendch(buf, '"');
        } else {
            flecs_json_path(buf, world, ecs_pair_second(world, id));
        }
    } else {
        flecs_json_path(buf, world, id & ECS_COMPONENT_MASK);
    }

    ecs_strbuf_appendch(buf, ']');
}

void flecs_json_id_member(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id,
    bool fullpath)
{
    ecs_strbuf_appendch(buf, '"');
    int32_t start = ecs_strbuf_written(buf);
    if (id & ECS_AUTO_OVERRIDE) {
        ecs_strbuf_appendlit(buf, "auto_override|");
    }

    if (id & ECS_TOGGLE) {
        ecs_strbuf_appendlit(buf, "toggle|");
    }

    id &= ~(ECS_AUTO_OVERRIDE | ECS_TOGGLE);
    if (ECS_IS_PAIR(id)) {
        ecs_strbuf_appendch(buf, '(');
        flecs_json_entity_str(buf, world, ecs_pair_first(world, id), fullpath);
        ecs_strbuf_appendch(buf, ',');
        flecs_json_entity_str(
            buf, world, ecs_pair_second(world, id), fullpath);
        ecs_strbuf_appendch(buf, ')');
    } else {
        flecs_json_entity_str(buf, world, id & ECS_COMPONENT_MASK, fullpath);
    }

    flecs_json_escape_from(buf, start);
    ecs_strbuf_appendch(buf, '"');
}

void flecs_json_label(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx,
    ecs_json_label_t *local)
{
    bool full_paths = !desc || desc->serialize_full_paths;
    if (!ser_ctx->cached) {
        flecs_json_id_member(buf, world, id, full_paths);
        return;
    }

    ecs_json_label_t *label = local && local->id == id ? local :
        &ser_ctx->labels[(id ^ (id >> 32)) % FLECS_JSON_LABEL_COUNT];
    if (label->id == id && label->len) {
        flecs_strbuf_append_copy(buf, label->start, label->len);
    } else {
        int32_t start = ecs_strbuf_written(buf);
        flecs_json_id_member(buf, world, id, full_paths);
        *label = (ecs_json_label_t){
            id, start, ecs_strbuf_written(buf) - start };
    }

    if (local) {
        *local = *label;
    }
}

ecs_primitive_kind_t flecs_json_op_to_primitive_kind(
    ecs_meta_op_kind_t kind) 
{
    return kind - EcsOpPrimitive;
}

bool flecs_json_should_serialize(
    ecs_entity_t entity,
    const ecs_iter_t *it,
    const ecs_json_ser_ctx_t *ser_ctx)
{
    if (!ecs_map_is_init(&ser_ctx->serialized)) {
        return true;
    }

    if (ecs_map_get(&ser_ctx->serialized, entity) != NULL) {
        return false;
    }

    if (it->query) {
        ecs_iter_t temp_it;
        bool result = ecs_query_has(it->query, entity, &temp_it);
        if (result) {
            ecs_iter_fini(&temp_it);
        } else {
            return false;
        }
    }

    return true;
}

bool flecs_json_mark_serialized(
    ecs_entity_t entity,
    ecs_json_ser_ctx_t *ser_ctx)
{
    if (!ecs_map_is_init(&ser_ctx->serialized)) {
        return true;
    }

    ecs_map_val_t *serialized = ecs_map_ensure(&ser_ctx->serialized, entity);
    if (*serialized) {
        return false;
    }

    *serialized = 1;
    return true;
}

void flecs_json_accum_type_info(
    const ecs_world_t *world,
    const ecs_type_info_t *ti,
    ecs_json_ser_ctx_t *ser_ctx)
{
    if (!ti || !ser_ctx || !ser_ctx->type_info_buf) {
        return;
    }

    ecs_entity_t typeid = ti->component;
    if (ecs_map_get(&ser_ctx->type_info_seen, typeid) != NULL) {
        return;
    }

    ecs_map_ensure(&ser_ctx->type_info_seen, typeid);

    ecs_strbuf_t *buf = ser_ctx->type_info_buf;
    flecs_json_next(buf);
    flecs_json_path(buf, world, typeid);
    ecs_strbuf_appendch(buf, ':');
    if (ecs_type_info_to_json_buf(world, typeid, buf) != 0) {
        ecs_strbuf_appendlit(buf, "0");
    }
}

void flecs_json_type_info_accum_init(
    ecs_json_ser_ctx_t *ser_ctx,
    ecs_strbuf_t *type_info_buf,
    const ecs_world_t *world)
{
    ser_ctx->type_info_buf = type_info_buf;
    ecs_map_init(&ser_ctx->type_info_seen,
        &ECS_CONST_CAST(ecs_world_t*, world)->allocator);
    ecs_strbuf_appendlit(type_info_buf, "\"type_info\":");
    flecs_json_object_push(type_info_buf);
}

void flecs_json_type_info_accum_fini(
    ecs_json_ser_ctx_t *ser_ctx,
    ecs_strbuf_t *type_info_buf)
{
    if (ser_ctx->type_info_buf) {
        flecs_json_object_pop(type_info_buf);
        ecs_map_fini(&ser_ctx->type_info_seen);
    }
}

static char* flecs_json_pretty_space(
    ecs_strbuf_t *buf,
    char *dst,
    char ch,
    int32_t indent,
    int64_t left)
{
    buf->length = flecs_ito(int32_t, dst - buf->content);
    dst = flecs_strbuf_reserve(buf, flecs_ito(int32_t, left + indent * 2 + 1));
    dst[0] = ch;
    ecs_os_memset(dst + 1, ' ', indent * 2);
    return dst + indent * 2 + 1;
}

void ecs_json_pretty_buf(
    const char *json,
    ecs_strbuf_t *buf)
{
    ecs_assert(json != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(buf != NULL, ECS_INVALID_PARAMETER, NULL);

    const char *ptr = flecs_parse_ws_eol(json), *end = ptr + ecs_os_strlen(ptr);
    if (ptr == end) {
        return;
    }

    char ch, *dst = flecs_strbuf_reserve(buf, flecs_ito(int32_t, end - ptr));
    int32_t indent = 0;

    while ((ch = *ptr ++)) {
        switch(ch) {
        case '"':
            /* Copy strings verbatim, including escape sequences */
            for (*dst ++ = ch; ptr[0] && ptr[0] != '"'; *dst ++ = *ptr ++) {
                if (ptr[0] == '\\' && ptr[1]) {
                    *dst ++ = *ptr ++;
                }
            }

            if (ptr[0]) {
                *dst ++ = *ptr ++;
            }
            break;
        case '{':
        case '[':
            *dst ++ = ch;
            ptr = flecs_parse_ws_eol(ptr);

            /* Don't spread empty scopes out over multiple lines */
            if (ptr[0] == (ch == '{' ? '}' : ']')) {
                *dst ++ = *ptr ++;
            } else {
                indent ++;
                dst = flecs_json_pretty_space(
                    buf, dst, '\n', indent, end - ptr);
            }
            break;
        case '}':
        case ']':
            indent -= indent > 0;
            dst = flecs_json_pretty_space(
                buf, dst, '\n', indent, end - ptr + 1);
            *dst ++ = ch;
            break;
        case ',':
        case ':':
            *dst ++ = ch;
            dst = flecs_json_pretty_space(buf, dst, ch == ',' ? '\n' : ' ',
                ch == ',' ? indent : 0, end - ptr);
            break;
        default:
            if (!isspace((unsigned char)ch)) {
                *dst ++ = ch;
            }
            break;
        }
    }

    buf->length = flecs_ito(int32_t, dst - buf->content);
}

char* ecs_json_pretty(
    const char *json)
{
    if (!json) {
        return NULL;
    }

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_json_pretty_buf(json, &buf);
    char *result = ecs_strbuf_get(&buf);
    if (!result) {
        /* Empty input */
        result = ecs_os_strdup("");
    }

    return result;
}

void flecs_json_assemble_output(
    ecs_strbuf_t *buf,
    int32_t start,
    ecs_strbuf_t *type_info_buf,
    bool pretty)
{
    if (type_info_buf) {
        int32_t end = ecs_strbuf_written(buf);
        if (end - start > 2) {
            ecs_strbuf_appendlit(type_info_buf, ", ");
        }

        int32_t len = ecs_strbuf_written(type_info_buf);
        ecs_strbuf_appendstrn(buf, type_info_buf->content, len);
        char *body = &buf->content[start + 1];
        ecs_os_memmove(body + len, body, end - start - 1);
        ecs_os_memcpy(body, type_info_buf->content, len);
        ecs_strbuf_reset(type_info_buf);
    }

    if (pretty) {
        ecs_strbuf_appendch(buf, '\0');
        char *json = ecs_os_strdup(&buf->content[start]);
        buf->length = start;
        ecs_json_pretty_buf(json, buf);
        ecs_os_free(json);
    }
}
#endif
