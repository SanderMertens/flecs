/**
 * @file addons/json/json.h
 * @brief Internal functions for JSON addon.
 */

#ifndef FLECS_JSON_PRIVATE_H
#define FLECS_JSON_PRIVATE_H

#include "../../private_api.h"

#ifdef FLECS_JSON

/* Deserialize from JSON */
typedef enum ecs_json_token_t {
    JsonObjectOpen,
    JsonObjectClose,
    JsonArrayOpen,
    JsonArrayClose,
    JsonColon,
    JsonComma,
    JsonNumber,
    JsonString,
    JsonBoolean,
    JsonTrue,
    JsonFalse,
    JsonNull,
    JsonLargeInt,
    JsonLargeString,
    JsonInvalid
} ecs_json_token_t;

#define FLECS_JSON_LABEL_COUNT (64)

typedef struct ecs_json_label_t {
    ecs_id_t id;
    int32_t start;
    int32_t len;
} ecs_json_label_t;

typedef struct ecs_json_value_ser_ctx_t {
    const ecs_type_info_t *ti;
    const EcsTypeSerializer *ser;
    const void *ptr;
    int32_t start;
    int32_t len;
    int32_t misses;
    ecs_json_label_t label;
} ecs_json_value_ser_ctx_t;

/* Cached data for serializer */
typedef struct ecs_json_ser_ctx_t {
    bool cached;
    ecs_map_t serialized;
    ecs_strbuf_t *type_info_buf;
    ecs_map_t type_info_seen;
    ecs_json_label_t parent;
    int32_t value_count;
    ecs_json_label_t labels[FLECS_JSON_LABEL_COUNT];
    ecs_json_value_ser_ctx_t value_ctx[FLECS_TERM_COUNT_MAX];
} ecs_json_ser_ctx_t;

typedef struct ecs_json_this_data_t {
    const ecs_table_t *table;
    const ecs_entity_t *ids;
    ecs_entity_t parent;
    const EcsIdentifier *names;
    const EcsParent *parents;
    const EcsDocDescription *label;
    const EcsDocDescription *brief;
    const EcsDocDescription *detail;
    const EcsDocDescription *color;
    const EcsDocDescription *link;
    bool has_alerts;
} ecs_json_this_data_t;

const char* flecs_json_next_token(
    const char *json,
    ecs_json_token_t *token_kind,
    char *token,
    double *number);

#define flecs_json_parse(json, token_kind, token)\
    flecs_json_next_token(json, token_kind, token, &(double){0})

const char* flecs_json_parse_large_string(
    const char *json,
    ecs_strbuf_t *buf);

const char* flecs_json_parse_next_member(
    const char *json,
    char *token,
    ecs_json_token_t *token_kind,
    const ecs_from_json_desc_t *desc);

const char* flecs_json_expect(
    const char *json,
    ecs_json_token_t token_kind,
    char *token,
    const ecs_from_json_desc_t *desc);

const char* flecs_json_expect_string(
    const char *json,
    char *token,
    char **out,
    const ecs_from_json_desc_t *desc);

const char* flecs_json_expect_member(
    const char *json,
    char *token,
    const ecs_from_json_desc_t *desc);

const char* flecs_json_expect_member_name(
    const char *json,
    char *token,
    const char *member_name,
    const ecs_from_json_desc_t *desc);

const char* flecs_json_skip_value(
    const char *json,
    char *token);

/* Serialize to JSON */
void flecs_json_next(
    ecs_strbuf_t *buf);

void flecs_json_number(
    ecs_strbuf_t *buf,
    double value);

void flecs_json_u32(
    ecs_strbuf_t *buf,
    uint32_t value);

void flecs_json_true(
    ecs_strbuf_t *buf);

void flecs_json_false(
    ecs_strbuf_t *buf);

void flecs_json_bool(
    ecs_strbuf_t *buf,
    bool value);

void flecs_json_null(
    ecs_strbuf_t *buf);

void flecs_json_array_push(
    ecs_strbuf_t *buf);

void flecs_json_array_pop(
    ecs_strbuf_t *buf);

void flecs_json_object_push(
    ecs_strbuf_t *buf);

void flecs_json_object_pop(
    ecs_strbuf_t *buf);

void flecs_json_string_escape_ctrl(
    ecs_strbuf_t *buf,
    const char *value);

void flecs_json_member(
    ecs_strbuf_t *buf,
    const char *name);

#define flecs_json_memberl(buf, name)\
    ecs_strbuf_list_appendlit(buf, "\"" name "\":")

void flecs_json_path(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_entity_t e);

void flecs_json_path_or_label(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_entity_t e,
    bool path);

void flecs_json_id_str(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id);

void flecs_json_id(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id);

void flecs_json_label(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx,
    ecs_json_label_t *local);

static inline ecs_json_value_ser_ctx_t* flecs_json_value_ctx(
    ecs_json_ser_ctx_t *ser_ctx,
    int32_t index)
{
    while (ser_ctx->value_count <= index) {
        ecs_os_zeromem(&ser_ctx->value_ctx[ser_ctx->value_count ++]);
    }

    return &ser_ctx->value_ctx[index];
}

void flecs_json_id_member(
    ecs_strbuf_t *buf,
    const ecs_world_t *world,
    ecs_id_t id,
    bool fullpath);

ecs_primitive_kind_t flecs_json_op_to_primitive_kind(
    ecs_meta_op_kind_t kind);

int flecs_json_serialize_iter_result(
    const ecs_world_t *world,
    const ecs_iter_t *it,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx);

void flecs_json_serialize_field(
    const ecs_world_t *world,
    const ecs_query_t *q,
    int field,
    ecs_strbuf_t *buf,
    ecs_json_ser_ctx_t *ctx);

void flecs_json_serialize_query(
    const ecs_world_t *world,
    const ecs_query_t *q,
    ecs_strbuf_t *buf);

int flecs_json_ser_ctx_value(
    const ecs_world_t *world,
    ecs_json_value_ser_ctx_t *ctx,
    const void *ptr,
    ecs_strbuf_t *buf,
    bool repeat);

bool flecs_json_serialize_get_value_ctx(
    const ecs_world_t *world,
    ecs_id_t id,
    ecs_json_value_ser_ctx_t *ctx);

int flecs_json_serialize_iter_result_table(
    const ecs_world_t *world, 
    const ecs_iter_t *it, 
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx,
    int32_t count,
    bool has_this,
    const ecs_json_this_data_t *this_data);

int flecs_json_serialize_iter_result_query(
    const ecs_world_t *world, 
    const ecs_iter_t *it, 
    ecs_strbuf_t *buf,
    ecs_json_ser_ctx_t *ser_ctx,
    const ecs_iter_to_json_desc_t *desc,
    int32_t count,
    bool has_this,
    const ecs_json_this_data_t *this_data);

bool flecs_json_serialize_iter_this(
    const ecs_iter_t *it,
    const ecs_json_this_data_t *this_data,
    int32_t row,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx);

bool flecs_json_serialize_vars(
    const ecs_world_t *world,
    const ecs_iter_t *it,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc);

int flecs_json_serialize_matches(
    const ecs_world_t *world,
    ecs_strbuf_t *buf,
    ecs_entity_t entity);

int flecs_json_serialize_refs(
    const ecs_world_t *world,
    ecs_strbuf_t *buf,
    ecs_entity_t entity,
    ecs_entity_t relationship);

int flecs_json_serialize_alerts(
    const ecs_world_t *world,
    ecs_strbuf_t *buf,
    ecs_entity_t entity);

int flecs_entity_to_json_buf(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx);

bool flecs_json_should_serialize(
    ecs_entity_t entity,
    const ecs_iter_t *it,
    const ecs_json_ser_ctx_t *ser_ctx);

bool flecs_json_mark_serialized(
    ecs_entity_t entity,
    ecs_json_ser_ctx_t *ser_ctx);

void flecs_json_accum_type_info(
    const ecs_world_t *world,
    const ecs_type_info_t *ti,
    ecs_json_ser_ctx_t *ser_ctx);

void flecs_json_type_info_accum_init(
    ecs_json_ser_ctx_t *ser_ctx,
    ecs_strbuf_t *type_info_buf,
    const ecs_world_t *world);

void flecs_json_type_info_accum_fini(
    ecs_json_ser_ctx_t *ser_ctx,
    ecs_strbuf_t *type_info_buf);

void flecs_json_assemble_output(
    ecs_strbuf_t *buf,
    int32_t start,
    ecs_strbuf_t *type_info_buf,
    bool pretty);

#endif

#endif /* FLECS_JSON_PRIVATE_H */
