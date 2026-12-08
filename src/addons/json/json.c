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
        char ch_out[4];
        int32_t len;
        if (!json[0] || !(json = flecs_chrparse(json, ch_out, &len))) {
            return NULL;
        }

        if (token) {
            if (ptr - token + len >= ECS_MAX_TOKEN_SIZE) {
                return start;
            }

            ecs_os_memcpy(ptr, ch_out, len);
            ptr += len;
        } else if (buf) {
            ecs_strbuf_appendstrn(buf, ch_out, len);
        }
    }

    if (ptr) {
        ptr[0] = '\0';
    }

    return json + 1;
}

const char* flecs_json_parse(
    const char *json,
    ecs_json_token_t *token_kind,
    char *token)
{
    ecs_assert(json != NULL, ECS_INTERNAL_ERROR, NULL);
    json = flecs_parse_ws_eol(json);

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
    } else if (isdigit(ch) || (ch == '-')) {
        token_kind[0] = JsonNumber;
        const char *result = flecs_parse_digit(json, token, ECS_MAX_TOKEN_SIZE);
        char *end = NULL;
        if (result) {
            strtod(token, &end);
        }
        if (!result || end != &token[result - json]) {
            token_kind[0] = JsonInvalid;
            return NULL;
        }

        if (result - json > 15 && !strpbrk(token, ".eE")) {
            token_kind[0] = JsonLargeInt;
        }

        return result;
    } else if (isalpha(ch)) {
        if (!ecs_os_strncmp(json, "null", 4)) {
            token_kind[0] = JsonNull;
            json += 4;
        } else
        if (!ecs_os_strncmp(json, "true", 4)) {
            token_kind[0] = JsonTrue;
            json += 4;
        } else
        if (!ecs_os_strncmp(json, "false", 5)) {
            token_kind[0] = JsonFalse;
            json += 5;
        }

        if (isalpha(json[0]) || isdigit(json[0])) {
            token_kind[0] = JsonInvalid;
            return NULL;
        }

        return json;
    } else {
        token_kind[0] = JsonInvalid;
        return NULL;
    }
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
    json = flecs_json_parse(json, token_kind, token);
    if (*token_kind == JsonObjectClose) {
        return json;
    }

    if (*token_kind != JsonComma) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected } or ,");
        return NULL;
    }

    json = flecs_json_parse(json, token_kind, token);
    if (*token_kind != JsonString) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected member name");
        return NULL;
    }

    char temp_token[ECS_MAX_TOKEN_SIZE];
    ecs_json_token_t temp_token_kind;

    json = flecs_json_parse(json, &temp_token_kind, temp_token);
    if (temp_token_kind != JsonColon) {
        ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
            "expected :");
        return NULL;
    }

    return json;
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

    json = flecs_json_expect(json, JsonColon, token, desc);
    if (!json) {
        return NULL;
    }

    return json;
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
    ecs_json_token_t kind = JsonInvalid;
    uint64_t objects = 0;
    int32_t depth = 0;
    do {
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
            if (!depth || (objects & 1) != object) {
                return NULL;
            }
            objects >>= 1;
            depth --;
        } else if (!depth && (kind == JsonColon || kind == JsonComma)) {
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

void flecs_json_string_escape_ctrl(
    ecs_strbuf_t *buf,
    const char *value)
{
    if (!value) {
        ecs_strbuf_appendlit(buf, "null");
        return;
    }

    ecs_strbuf_appendch(buf, '"');

    const char *ptr;
    for (ptr = value; ptr[0]; ptr ++) {
        flecs_json_append_escaped_ch(buf, ptr[0]);
    }

    ecs_strbuf_appendch(buf, '"');
}

void flecs_json_member(
    ecs_strbuf_t *buf,
    const char *name)
{
    flecs_json_membern(buf, name, ecs_os_strlen(name));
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

void flecs_json_membern(
    ecs_strbuf_t *buf,
    const char *name,
    int32_t name_len)
{
    ecs_strbuf_list_appendch(buf, '"');
    int32_t start = ecs_strbuf_written(buf);
    ecs_strbuf_appendstrn(buf, name, name_len);
    flecs_json_escape_from(buf, start);
    ecs_strbuf_appendlit(buf, "\":");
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
<<<<<<< HEAD
        } else if (ECS_IS_NESTED_PAIR(id)) {
            flecs_json_id_member(buf, world, 
                ecs_pair_second_id(world, id), true);
=======
            ecs_strbuf_appendch(buf, '"');
>>>>>>> 45ec2d9ae9ab7f4d26d40dd00fd3a842c5e3aac3
        } else {
            flecs_json_path(buf, world, ecs_pair_second(world, id));
        }
    } else {
        flecs_json_path(buf, world, id & ECS_COMPONENT_MASK);
    }

    ecs_strbuf_appendch(buf, ']');
}

<<<<<<< HEAD
static void flecs_json_id_member_second(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id,
    bool fullpath)
{
    if (ECS_IS_NESTED_PAIR(id)) {
        ecs_id_t nested = ecs_pair_second_id(world, id);
        if (nested) {
            flecs_json_id_member(buf, world, nested, fullpath);
            return;
        }
    }

    ecs_entity_t second = ecs_pair_second(world, id);
    if (fullpath) {
        ecs_get_path_w_sep_buf(world, 0, second, ".", "", buf, true);
    } else {
        const char *lbl = flecs_json_entity_label(world, second);
        if (lbl) {
            ecs_strbuf_appendstr(buf, lbl);
        }
    }
}

static void flecs_json_id_member_fullpath(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id)
{
    if (ECS_IS_PAIR(id)) {
        ecs_strbuf_appendch(buf, '(');
        ecs_entity_t first = ecs_pair_first(world, id);
        ecs_get_path_w_sep_buf(world, 0, first, ".", "", buf, true);
        ecs_strbuf_appendch(buf, ',');
        flecs_json_id_member_second(buf, world, id, true);
        ecs_strbuf_appendch(buf, ')');
    } else {
        ecs_get_path_w_sep_buf(world, 0, id & ECS_COMPONENT_MASK, ".", "", buf, true);
    }
}

=======
>>>>>>> 45ec2d9ae9ab7f4d26d40dd00fd3a842c5e3aac3
void flecs_json_id_member(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id,
    bool fullpath)
{
<<<<<<< HEAD
    ecs_id_t flags = id & ECS_ID_FLAGS_MASK;

    if (ECS_HAS_RELATION(id, EcsAutoOverride)) {
        ecs_id_t concrete = ecs_pair_second_id(world, id);
        if (concrete) {
            ecs_strbuf_appendlit(buf, "auto_override|");
            flecs_json_id_member(buf, world, concrete, fullpath);
            return;
        }
=======
    ecs_strbuf_appendch(buf, '"');
    int32_t start = ecs_strbuf_written(buf);
    if (id & ECS_AUTO_OVERRIDE) {
        ecs_strbuf_appendlit(buf, "auto_override|");
>>>>>>> 45ec2d9ae9ab7f4d26d40dd00fd3a842c5e3aac3
    }

    if (id & ECS_TOGGLE) {
        ecs_strbuf_appendlit(buf, "toggle|");
    }

    id &= ~(ECS_AUTO_OVERRIDE | ECS_TOGGLE);
    if (ECS_IS_PAIR(id)) {
        ecs_strbuf_appendch(buf, '(');
<<<<<<< HEAD
        ecs_entity_t first = ecs_pair_first(world, id);
        {
            const char *lbl = flecs_json_entity_label(world, first);
            if (lbl) {
                ecs_strbuf_appendstr(buf, lbl);
            }
        }
        ecs_strbuf_appendch(buf, ',');
        flecs_json_id_member_second(buf, world, id, false);
=======
        flecs_json_entity_str(buf, world, ecs_pair_first(world, id), fullpath);
        ecs_strbuf_appendch(buf, ',');
        flecs_json_entity_str(
            buf, world, ecs_pair_second(world, id), fullpath);
>>>>>>> 45ec2d9ae9ab7f4d26d40dd00fd3a842c5e3aac3
        ecs_strbuf_appendch(buf, ')');
    } else {
        flecs_json_entity_str(buf, world, id & ECS_COMPONENT_MASK, fullpath);
    }

    flecs_json_escape_from(buf, start);
    ecs_strbuf_appendch(buf, '"');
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
    ecs_entity_t typeid,
    ecs_json_ser_ctx_t *ser_ctx)
{
    if (!typeid || !ser_ctx || !ser_ctx->type_info_buf) {
        return;
    }

    if (ecs_map_get(&ser_ctx->type_info_seen, typeid) != NULL) {
        return;
    }

    ecs_map_ensure(&ser_ctx->type_info_seen, typeid);

    ecs_strbuf_t *buf = ser_ctx->type_info_buf;
    flecs_json_next(buf);
    ecs_strbuf_appendch(buf, '"');
    ecs_get_path_w_sep_buf(world, 0, typeid, ".", "", buf, true);
    ecs_strbuf_appendlit(buf, "\":");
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

static void flecs_json_pretty_newline(
    ecs_strbuf_t *buf,
    int32_t indent)
{
    ecs_strbuf_appendch(buf, '\n');
    int32_t i;
    for (i = 0; i < indent; i ++) {
        ecs_strbuf_appendlit(buf, "  ");
    }
}

void ecs_json_pretty_buf(
    const char *json,
    ecs_strbuf_t *buf)
{
    ecs_assert(json != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(buf != NULL, ECS_INVALID_PARAMETER, NULL);

    const char *ptr = json;
    int32_t indent = 0;
    char ch;

    while ((ch = ptr[0])) {
        switch(ch) {
        case '"': {
            /* Copy strings verbatim, including escape sequences */
            const char *start = ptr ++;
            while ((ch = ptr[0]) && ch != '"') {
                if (ch == '\\' && ptr[1]) {
                    ptr ++;
                }
                ptr ++;
            }

            if (ch) {
                ptr ++;
            }

            ecs_strbuf_appendstrn(buf, start, flecs_ito(int32_t, ptr - start));
            continue;
        }
        case '{':
        case '[': {
            char close = (ch == '{') ? '}' : ']';
            ecs_strbuf_appendch(buf, ch);
            ptr = flecs_parse_ws_eol(ptr + 1);

            /* Don't spread empty scopes out over multiple lines */
            if (ptr[0] == close) {
                ecs_strbuf_appendch(buf, close);
                ptr ++;
            } else {
                indent ++;
                flecs_json_pretty_newline(buf, indent);
            }
            continue;
        }
        case '}':
        case ']':
            if (indent) {
                indent --;
            }
            flecs_json_pretty_newline(buf, indent);
            ecs_strbuf_appendch(buf, ch);
            break;
        case ',':
            ecs_strbuf_appendch(buf, ',');
            flecs_json_pretty_newline(buf, indent);
            break;
        case ':':
            ecs_strbuf_appendlit(buf, ": ");
            break;
        default:
            if (!isspace((unsigned char)ch)) {
                ecs_strbuf_appendch(buf, ch);
            }
            break;
        }

        ptr ++;
    }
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
    ecs_strbuf_t *out,
    ecs_strbuf_t *type_info_buf,
    ecs_strbuf_t *body_buf,
    bool pretty)
{
    if (pretty) {
        ecs_strbuf_t compact = ECS_STRBUF_INIT;
        flecs_json_assemble_output(&compact, type_info_buf, body_buf, false);
        char *json = ecs_strbuf_get(&compact);
        if (json) {
            ecs_json_pretty_buf(json, out);
            ecs_os_free(json);
        }
        return;
    }

    flecs_json_object_push(out);
    if (type_info_buf) {
        flecs_json_memberl(out, "type_info");
        ecs_strbuf_mergebuff(out, type_info_buf);
    }

    int32_t body_len = ecs_strbuf_written(body_buf);
    if (body_len > 2) {
        ecs_strbuf_list_next(out);
        ecs_strbuf_appendstrn(out, body_buf->content + 1, body_len - 2);
    }

    flecs_json_object_pop(out);
    ecs_strbuf_reset(body_buf);
}
#endif
