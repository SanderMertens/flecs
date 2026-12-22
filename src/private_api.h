/**
 * @file private_api.h
 * @brief Private functions.
 */

#ifndef FLECS_PRIVATE_H
#define FLECS_PRIVATE_H

#if !defined(__MACH__) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stddef.h>

#include "flecs.h"
#include "ignored_warnings.h"

#ifdef ECS_TARGET_WINDOWS
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <windows.h>
#endif

#include "flecs/datastructures/bitset.h"

static FLECS_ALWAYS_INLINE
int32_t flecs_vec_count(
    const ecs_vec_t *v)
{
    return v->count;
}

static FLECS_ALWAYS_INLINE
int32_t flecs_vec_size(
    const ecs_vec_t *v)
{
    return v->size;
}

static FLECS_ALWAYS_INLINE
void* flecs_vec_get(
    const ecs_vec_t *v,
    ecs_size_t size,
    int32_t index)
{
    ecs_san_assert(size == v->elem_size, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(index >= 0, ECS_OUT_OF_RANGE, NULL);
    ecs_assert(index < v->count, ECS_OUT_OF_RANGE, NULL);
    return ECS_ELEM(v->array, size, index);
}

static FLECS_ALWAYS_INLINE
void* flecs_vec_first(
    const ecs_vec_t *v)
{
    return v->array;
}

#define ecs_vec_count(v) flecs_vec_count(v)
#define ecs_vec_size(v) flecs_vec_size(v)
#define ecs_vec_get(v, size, index) flecs_vec_get(v, size, index)
#define ecs_vec_first(v) flecs_vec_first(v)

#include "datastructures/name_index.h"
#include "datastructures/flatmap.h"
#include "storage/entity_index.h"
#include "storage/table_cache.h"
#include "storage/component_index.h"
#include "storage/table.h"
#include "storage/sparse_storage.h"
#include "storage/ordered_children.h"
#include "storage/non_fragmenting_childof.h"
#include "query/query.h"
#include "component_actions.h"
#include "entity_name.h"
#include "commands.h"
#include "entity.h"
#include "addons/prefab/prefab.h"
#include "observable.h"
#include "iter.h"
#include "poly.h"
#include "stage.h"
#include "world.h"
#include "addons/journal.h"
#ifdef FLECS_PIPELINE
#include "addons/pipeline/pipeline.h"
#endif

/* Used in id records to keep track of entities used with id flags */
extern const ecs_entity_t EcsFlag;

////////////////////////////////////////////////////////////////////////////////
//// Bootstrap API
////////////////////////////////////////////////////////////////////////////////

/* Bootstrap world */
void flecs_bootstrap(
    ecs_world_t *world);

/* Assert that a relationship isn't in use, so that its traits can be changed. */
void flecs_assert_relation_unused(
    ecs_world_t *world,
    ecs_entity_t rel,
    ecs_entity_t trait);

#define flecs_bootstrap_component(world, id_)\
    ecs_component_init(world, &(ecs_component_desc_t){\
        .entity = ecs_entity(world, { .id = ecs_id(id_), .name = #id_, .symbol = #id_ }),\
        .type.size = sizeof(id_),\
        .type.alignment = ECS_ALIGNOF(id_)\
    });

#define flecs_bootstrap_tag(world, name)\
    ecs_make_alive(world, name);\
    ecs_add_pair(world, name, EcsChildOf, ecs_get_scope(world));\
    ecs_set_name(world, name, (const char*)&#name[ecs_os_strlen(world->info.name_prefix)]);

void flecs_bootstrap_make_alive(
    ecs_world_t *world,
    ecs_entity_t e);

#include "addons/constraint_traits/constraint_traits.h"


////////////////////////////////////////////////////////////////////////////////
//// Safe(r) integer casting
////////////////////////////////////////////////////////////////////////////////

#define FLECS_CONVERSION_ERR(T, value)\
    "illegal conversion from value " #value " to type " #T

#define flecs_signed_char__ (CHAR_MIN < 0)
#define flecs_signed_short__ true
#define flecs_signed_int__ true
#define flecs_signed_long__ true
#define flecs_signed_size_t__ false
#define flecs_signed_int8_t__ true
#define flecs_signed_int16_t__ true
#define flecs_signed_int32_t__ true
#define flecs_signed_int64_t__ true
#define flecs_signed_intptr_t__ true
#define flecs_signed_uint8_t__ false
#define flecs_signed_uint16_t__ false
#define flecs_signed_uint32_t__ false
#define flecs_signed_uint64_t__ false
#define flecs_signed_uintptr_t__ false
#define flecs_signed_ecs_size_t__ true
#define flecs_signed_ecs_entity_t__ false

uint64_t flecs_ito_(
    size_t dst_size,
    bool dst_signed,
    bool lt_zero,
    uint64_t value,
    const char *err);

#ifndef FLECS_NDEBUG
#define flecs_ito(T, value)\
    (T)flecs_ito_(\
        sizeof(T),\
        flecs_signed_##T##__,\
        (value) < 0,\
        (uint64_t)(value),\
        FLECS_CONVERSION_ERR(T, (value)))

#define flecs_uto(T, value)\
    (T)flecs_ito_(\
        sizeof(T),\
        flecs_signed_##T##__,\
        false,\
        (uint64_t)(value),\
        FLECS_CONVERSION_ERR(T, (value)))
#else
#define flecs_ito(T, value) (T)(value)
#define flecs_uto(T, value) (T)(value)
#endif

#define flecs_itosize(value) flecs_ito(size_t, (value))
#define flecs_utosize(value) flecs_uto(ecs_size_t, (value))
#define flecs_itoi16(value) flecs_ito(int16_t, (value))
#define flecs_itoi32(value) flecs_ito(int32_t, (value))


////////////////////////////////////////////////////////////////////////////////
//// Utilities
////////////////////////////////////////////////////////////////////////////////

/* Check if component is valid, return reason if it's not */
const char* flecs_id_invalid_reason(
    const ecs_world_t *world,
    ecs_id_t id);

/* Generate 64bit hash from buffer. */
uint64_t flecs_hash(
    const void *data,
    ecs_size_t length);

/* Get next power of 2 */
int32_t flecs_next_pow_of_2(
    int32_t n);

/* Compare function for entity ids used for order_by */
int flecs_entity_compare(
    ecs_entity_t e1, 
    const void *ptr1, 
    ecs_entity_t e2, 
    const void *ptr2); 

/* Compare function for component ids used for qsort */
int flecs_id_qsort_cmp(
    const void *a, 
    const void *b);

/* Load file contents into string */
char* flecs_load_from_file(
    const char *filename);

bool flecs_strstr_i(
    const char *str,
    const char *match);

void flecs_json_append_escaped_ch(
    ecs_strbuf_t *buf,
    char ch);

void flecs_strbuf_appendflt32(
    ecs_strbuf_t *buf,
    float v,
    char nan_delim);

/* Test whether entity name is an entity id (starts with a #). */
bool flecs_name_is_id(
    const char *name);

/* Convert entity name to entity id. */
ecs_entity_t flecs_name_to_id(
    const char *name);

/* Replace #[color] tokens with terminal color symbols. */
void flecs_colorize_buf(
    char *msg,
    bool enable_colors,
    ecs_strbuf_t *buf);

/* Log message with the log function of the current thread. */
void flecs_log_write(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg);

/* Whether messages logged by the current thread use colors. */
bool flecs_log_has_colors(void);

/* Get line/column of first error logged during last log capture. */
void flecs_log_get_captured_error_pos(
    int32_t *line,
    int32_t *column);

bool flecs_log_capture_set_append(
    bool append);

void flecs_log_capture_push(
    bool try);

char* flecs_log_capture_pop(void);

void flecs_log_uncaptured(
    int32_t level,
    const char *fmt,
    ...);

/* Check whether id can be inherited. */
bool flecs_type_can_inherit_id(
    const ecs_world_t *world,
    const ecs_table_t *table,
    const ecs_component_record_t *cr,
    ecs_id_t id);

/* Search table type from offset for an id. */
int32_t flecs_table_offset_search(
    const ecs_table_t *table,
    int32_t offset,
    ecs_id_t id,
    ecs_id_t *id_out);

/* Search table type from offset, also matching derived components. */
int32_t flecs_table_offset_search_w_inherited(
    const ecs_world_t *world,
    const ecs_table_t *table,
    int32_t offset,
    ecs_id_t id,
    ecs_id_t *id_out);

/* Cleanup type info data. */
void flecs_fini_type_info(
    ecs_world_t *world);

const ecs_type_info_t* flecs_determine_type_info_for_component(
    const ecs_world_t *world,
    ecs_id_t component);

ecs_size_t flecs_type_size(
    ecs_world_t *world, 
    ecs_entity_t type);

/* Utility for using allocated strings in assert/error messages */
const char* flecs_errstr(
    char *str);
const char* flecs_errstr_1(
    char *str);
const char* flecs_errstr_2(
    char *str);
const char* flecs_errstr_3(
    char *str);
const char* flecs_errstr_4(
    char *str);
const char* flecs_errstr_5(
    char *str);

/* Portable count-trailing-zeros for 64-bit values. Input must be nonzero. */
int32_t flecs_ctz64(
    uint64_t v);

#endif
