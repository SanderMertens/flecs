/**
 * @file addons/meta/meta.h
 * @brief Private functions for meta addon.
 */

#ifndef FLECS_META_PRIVATE_H
#define FLECS_META_PRIVATE_H

#include "../../private_api.h"

#ifdef FLECS_META

#define flecs_meta_set_t(T, ptr, value)\
    ((T*)ptr)[0] = ((T)value)

bool flecs_meta_valid_digit(
    const char *str);

bool flecs_meta_type_is_integer(
    const ecs_world_t *world,
    ecs_entity_t type);

void flecs_meta_type_serializer_init(
    ecs_iter_t *it);

void flecs_type_serializer_dtor(
    EcsTypeSerializer *ptr);

ecs_meta_op_kind_t flecs_meta_primitive_to_op_kind(
    ecs_primitive_kind_t kind);

ecs_entity_t flecs_meta_primitive_type(
    ecs_primitive_kind_t kind);

ecs_entity_t flecs_meta_op_kind_to_type(
    ecs_meta_op_kind_t kind);

const char* flecs_meta_op_kind_str(
    ecs_meta_op_kind_t kind);

int flecs_value_blit_u64(
    const ecs_world_t *world,
    const ecs_value_t *key_value,
    uint64_t *key_out);

typedef enum flecs_meta_format_t {
    EcsMetaStr,
    EcsMetaExpr,
    EcsMetaExprPrecise,
    EcsMetaJson,
    EcsMetaExprPositional,
    EcsMetaExprPrecisePositional
} flecs_meta_format_t;

int flecs_meta_serialize(
    const ecs_world_t *world,
    const ecs_vec_t *ops,
    const void *ptr,
    ecs_strbuf_t *str,
    flecs_meta_format_t format);

int flecs_meta_ser_primitive(
    const ecs_world_t *world,
    ecs_primitive_kind_t kind,
    const void *base,
    ecs_strbuf_t *str,
    bool is_expr);

int flecs_meta_ser_enum(
    const ecs_world_t *world,
    ecs_entity_t enum_type,
    ecs_meta_op_kind_t op_kind,
    ecs_map_t *constants,
    const void *ptr,
    ecs_strbuf_t *str);

int flecs_meta_ser_bitmask(
    const ecs_world_t *world,
    ecs_entity_t bitmask_type,
    ecs_map_t *constants,
    const void *ptr,
    const char *delim,
    ecs_strbuf_t *str);

int flecs_meta_parse_bitmask(
    const ecs_world_t *world,
    ecs_entity_t type,
    ecs_map_t *constants,
    void *out,
    const char *value);

int flecs_meta_parse_enum(
    const ecs_world_t *world,
    ecs_entity_t type,
    ecs_map_t *constants,
    void *out,
    const char *value);

int flecs_meta_find_constant(
    const ecs_world_t *world,
    const ecs_map_t *constants,
    const char *name,
    uint64_t *value_out);

int flecs_meta_ser_map_key(
    const ecs_world_t *world,
    const ecs_meta_op_t *op,
    ecs_map_key_t key,
    ecs_strbuf_t *str);

void flecs_meta_map_clear(
    ecs_map_t *map,
    const ecs_type_info_t *value_ti,
    bool fini);

void* flecs_meta_map_elem_ptr(
    ecs_size_t size,
    ecs_map_val_t *val);

void* flecs_meta_map_ensure(
    ecs_map_t *map,
    ecs_map_key_t key,
    const ecs_type_info_t *value_ti);

void flecs_meta_map_remove(
    ecs_map_t *map,
    ecs_map_key_t key,
    const ecs_type_info_t *value_ti);

void flecs_rtt_init_default_hooks(
    ecs_iter_t *it);

void flecs_meta_lifecycle_ctx_free_nop(
    void *ctx);

int flecs_value_ensure_type(
    const ecs_world_t *world,
    ecs_value_t *v,
    ecs_entity_t type);

void flecs_meta_value_init(
    ecs_world_t *world);

void flecs_value_hooks(
    ecs_world_t *world,
    ecs_type_hooks_t *hooks);

bool flecs_type_is_value(
    const ecs_world_t *world,
    ecs_entity_t type);

ecs_entity_t flecs_value_type_constraint(
    const ecs_world_t *world,
    ecs_entity_t value_type);

char* flecs_validate_value_type(
    const ecs_world_t *world,
    ecs_entity_t constraint,
    ecs_entity_t type);

void flecs_meta_value_type_str(
    const ecs_world_t *world,
    ecs_entity_t type,
    ecs_strbuf_t *str);

void flecs_meta_import_definitions(
    ecs_world_t *world);

int32_t flecs_struct_inherited_count(
    ecs_world_t *world,
    ecs_entity_t struct_type,
    const EcsStruct *s);

bool flecs_struct_begin_members(
    ecs_world_t *world,
    ecs_entity_t struct_type);

void flecs_struct_end_members(
    ecs_world_t *world,
    ecs_entity_t struct_type);

bool flecs_struct_has_derived(
    ecs_world_t *world,
    ecs_entity_t struct_type);

bool flecs_struct_is_derived_from(
    const ecs_world_t *world,
    ecs_entity_t derived,
    ecs_entity_t base);

#endif

#endif
