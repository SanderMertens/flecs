/**
 * @file addons/script/expr/util.c
 * @brief Script expression utilities.
 */

#include "flecs.h"
#include <math.h>

#ifdef FLECS_SCRIPT
#include "../script.h"
#include "../../meta/meta.h"
#include <inttypes.h>

void flecs_expr_visit_error_(
    const ecs_script_t *script,
    const void *node,
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    char *msg = flecs_vasprintf(fmt, args);
    va_end(args);

    const ecs_expr_node_t *expr_node = node;
    const char *code = script->code;
    const char *pos = expr_node ? expr_node->pos : NULL;

    if (code && pos && (pos >= code) && (pos <= &code[ecs_os_strlen(code)])) {
        ecs_parser_error(script->name, code, pos - code, "%s", msg);
    } else {
        ecs_parser_error(script->name, NULL, 0, "%s", msg);
    }

    ecs_os_free(msg);
}

flecs_expr_num_class_t flecs_expr_num_class(
    ecs_entity_t type,
    ecs_size_t *size)
{
    const flecs_expr_type_info_t *info = flecs_expr_type_info(type);
    *size = info->size;
    if (info->floating_point) {
        return EcsExprNumFloat;
    }

    if (info->integer) {
        return info->signed_integer ? EcsExprNumSigned : EcsExprNumUnsigned;
    }

    return EcsExprNumNone;
}

#define FLECS_EXPR_CAST(S, D)\
static void flecs_expr_cast_##S##_##D(void *dst, const void *src) {\
    *(D*)dst = (D)*(const S*)src;\
}

/* Casting an out of range float to an integer is undefined behavior in C, and
 * produces different results on different platforms. Saturate instead, and
 * cast NaN to 0. */
static int64_t flecs_expr_f64_to_i64(
    double v,
    int64_t min,
    int64_t max)
{
    if (v > (double)min) {
        return (v >= (double)max) ? max : (int64_t)v;
    }

    return (v <= (double)min) ? min : 0;
}

static uint64_t flecs_expr_f64_to_u64(
    double v,
    uint64_t max)
{
    if (v > 0) {
        return (v >= (double)max) ? max : (uint64_t)v;
    }

    return 0;
}

#define FLECS_EXPR_CAST_SAT_I(S, D, MIN, MAX)\
static void flecs_expr_cast_##S##_##D(void *dst, const void *src) {\
    *(D*)dst = (D)flecs_expr_f64_to_i64((double)*(const S*)src, MIN, MAX);\
}

#define FLECS_EXPR_CAST_SAT_U(S, D, MAX)\
static void flecs_expr_cast_##S##_##D(void *dst, const void *src) {\
    *(D*)dst = (D)flecs_expr_f64_to_u64((double)*(const S*)src, MAX);\
}

#define FLECS_EXPR_CAST_FLOAT_SOURCE(S)\
    FLECS_EXPR_CAST_SAT_I(S, int8_t, INT8_MIN, INT8_MAX)\
    FLECS_EXPR_CAST_SAT_I(S, int16_t, INT16_MIN, INT16_MAX)\
    FLECS_EXPR_CAST_SAT_I(S, int32_t, INT32_MIN, INT32_MAX)\
    FLECS_EXPR_CAST_SAT_I(S, int64_t, INT64_MIN, INT64_MAX)\
    FLECS_EXPR_CAST_SAT_U(S, uint8_t, UINT8_MAX)\
    FLECS_EXPR_CAST_SAT_U(S, uint16_t, UINT16_MAX)\
    FLECS_EXPR_CAST_SAT_U(S, uint32_t, UINT32_MAX)\
    FLECS_EXPR_CAST_SAT_U(S, uint64_t, UINT64_MAX)\
    FLECS_EXPR_CAST(S, float)\
    FLECS_EXPR_CAST(S, double)

#define FLECS_EXPR_CAST_TARGETS(M, S)\
    M(S, int8_t)\
    M(S, int16_t)\
    M(S, int32_t)\
    M(S, int64_t)\
    M(S, uint8_t)\
    M(S, uint16_t)\
    M(S, uint32_t)\
    M(S, uint64_t)\
    M(S, float)\
    M(S, double)

FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, int8_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, int16_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, int32_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, int64_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, uint8_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, uint16_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, uint32_t)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, uint64_t)
FLECS_EXPR_CAST_FLOAT_SOURCE(float)
FLECS_EXPR_CAST_FLOAT_SOURCE(double)
FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST, bool)

#undef FLECS_EXPR_CAST
#undef FLECS_EXPR_CAST_SAT_I
#undef FLECS_EXPR_CAST_SAT_U
#undef FLECS_EXPR_CAST_FLOAT_SOURCE
#define FLECS_EXPR_CAST_ENTRY(S, D) flecs_expr_cast_##S##_##D,

flecs_expr_cast_t flecs_expr_cast_handler(
    ecs_entity_t from,
    ecs_entity_t to)
{
    static const flecs_expr_cast_t handlers[11][10] = {
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, int8_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, int16_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, int32_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, int64_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, uint8_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, uint16_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, uint32_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, uint64_t)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, float)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, double)},
        {FLECS_EXPR_CAST_TARGETS(FLECS_EXPR_CAST_ENTRY, bool)},
    };
    static const int8_t indexes[4][9] = {
        [EcsExprNumSigned] = { [1] = 0, [2] = 1, [4] = 2, [8] = 3 },
        [EcsExprNumUnsigned] = { [1] = 4, [2] = 5, [4] = 6, [8] = 7 },
        [EcsExprNumFloat] = { [4] = 8, [8] = 9 }
    };
    ecs_size_t from_size, to_size;
    flecs_expr_num_class_t from_class = flecs_expr_num_class(from, &from_size);
    flecs_expr_num_class_t to_class = flecs_expr_num_class(to, &to_size);
    bool from_bool = from == ecs_id(ecs_bool_t);
    ecs_assert((from_class || from_bool) && to_class, ECS_INTERNAL_ERROR, NULL);
    return handlers[from_bool ? 10 : indexes[from_class][from_size]]
        [indexes[to_class][to_size]];
}

#undef FLECS_EXPR_CAST_ENTRY
#undef FLECS_EXPR_CAST_TARGETS

int flecs_expr_value_to_buf(
    const ecs_world_t *world,
    const ecs_value_t *value,
    ecs_strbuf_t *buf)
{
    ecs_entity_t type = value->type;
    const void *ptr = value->ptr;
    if (type == ecs_id(ecs_string_t)) {
        const char *str = *(char* const*)ptr;
        ecs_strbuf_appendstr(buf, str ? str : "");
        return 0;
    }

    int32_t size;
    switch(flecs_expr_num_class(type, &size)) {
    case EcsExprNumSigned:
        ecs_strbuf_appendint(buf,
            size == 1 ? *(const int8_t*)ptr :
            size == 2 ? *(const int16_t*)ptr :
            size == 4 ? *(const int32_t*)ptr : *(const int64_t*)ptr);
        return 0;
    case EcsExprNumUnsigned:
        if (size == 8 && *(const uint64_t*)ptr > INT64_MAX) {
            ecs_strbuf_append(buf, "%" PRIu64, *(const uint64_t*)ptr);
        } else {
            ecs_strbuf_appendint(buf,
                size == 1 ? *(const uint8_t*)ptr :
                size == 2 ? *(const uint16_t*)ptr :
                size == 4 ? *(const uint32_t*)ptr : *(const int64_t*)ptr);
        }
        return 0;
    case EcsExprNumFloat:
        flecs_strbuf_ftoa(buf, size == 4 ? (double)*(const float*)ptr :
            *(const double*)ptr, size == 4, 0);
        return 0;
    case EcsExprNumNone:
        break;
    }

    return ecs_ptr_to_expr_buf(world, type, ptr, buf);
}

bool flecs_expr_is_type_collection(
    const ecs_world_t *world,
    ecs_entity_t type)
{
    const EcsType *t = ecs_get(world, type, EcsType);
    return t && (t->kind == EcsArrayType || t->kind == EcsVectorType ||
        t->kind == EcsMapType);
}

bool flecs_value_collection_get(
    const ecs_world_t *world,
    ecs_entity_t type,
    const void *ptr,
    ecs_entity_t *elem_type,
    const void **elems,
    int32_t *count)
{
    const EcsArray *array = ecs_get(world, type, EcsArray);
    if (array) {
        *elem_type = array->type;
        *elems = ptr;
        *count = array->count;
        return true;
    }

    const EcsVector *vector = ecs_get(world, type, EcsVector);
    if (vector) {
        const ecs_vec_t *vec = ptr;
        *elem_type = vector->type;
        *elems = vec ? vec->array : NULL;
        *count = vec ? vec->count : 0;
        return true;
    }

    return false;
}

bool flecs_value_array_count_mismatch(
    const ecs_world_t *world,
    ecs_entity_t dst_type,
    const ecs_value_t *src,
    int32_t *src_count,
    int32_t *dst_count)
{
    const EcsArray *array = ecs_get(world, dst_type, EcsArray);
    if (!array || src->type == dst_type) {
        return false;
    }

    ecs_entity_t elem_type;
    const void *elems;
    if (!flecs_value_collection_get(
        world, src->type, src->ptr, &elem_type, &elems, src_count))
    {
        return false;
    }

    *dst_count = array->count;
    return *src_count != *dst_count;
}

static int flecs_value_copy_map(
    ecs_world_t *world,
    ecs_value_t *dst,
    const ecs_value_t *src)
{
    const EcsMap *src_type = ecs_get(world, src->type, EcsMap);
    const EcsMap *dst_type = ecs_get(world, dst->type, EcsMap);

    const ecs_type_info_t *ti = ecs_get_type_info(world, src_type->type);
    const ecs_type_info_t *dst_ti = ecs_get_type_info(world, dst_type->type);
    ecs_assert(ti != NULL && dst_ti != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_map_init_if(dst->ptr, NULL);
    flecs_meta_map_clear(dst->ptr, dst_ti, false);

    const ecs_map_t *map = src->ptr;
    if (ecs_map_is_init(map)) {
        ecs_map_iter_t it = ecs_map_iter(map);
        while (ecs_map_next(&it)) {
            ecs_map_key_t src_key = ecs_map_key(&it), key = src_key;
            if (src_type->key_type != dst_type->key_type) {
                key = 0;
                flecs_expr_cast_handler(src_type->key_type,
                    dst_type->key_type)(&key, &src_key);
            }

            ecs_value_t elem = {
                .type = dst_type->type,
                .ptr = flecs_meta_map_ensure(dst->ptr, key, dst_ti)
            };
            ecs_expr_value_t value = {
                .value = { .type = src_type->type,
                    .ptr = flecs_meta_map_elem_ptr(ti->size, &it.res[1]) },
                .type_info = ti
            };
            if (flecs_value_copy_to(world, &elem, &value)) {
                return -1;
            }
        }
    }

    return 0;
}

static int flecs_value_copy_collection(
    ecs_world_t *world,
    ecs_value_t *dst,
    const ecs_value_t *src)
{
    if (!flecs_expr_explicit_cast_allowed(world, src->type, dst->type)) {
        return -1;
    }

    if (ecs_has(world, src->type, EcsMap)) {
        return flecs_value_copy_map(world, dst, src);
    }

    ecs_entity_t src_type, dst_type;
    const void *src_elems, *dst_elems;
    int32_t i, count, dst_count;
    if (!flecs_value_collection_get(
        world, src->type, src->ptr, &src_type, &src_elems, &count) ||
        !flecs_value_collection_get(
        world, dst->type, dst->ptr, &dst_type, &dst_elems, &dst_count))
    {
        return -1;
    }

    const ecs_type_info_t *src_ti = ecs_get_type_info(world, src_type);
    const ecs_type_info_t *dst_ti = ecs_get_type_info(world, dst_type);
    if (ecs_has(world, dst->type, EcsVector)) {
        ecs_vec_init_if((ecs_vec_t*)dst->ptr, dst_ti->size);
        ecs_vec_set_count_w_type_info(
            NULL, dst->ptr, dst_ti->size, count, dst_ti);
        dst_elems = ecs_vec_first(dst->ptr);
    } else if (count > dst_count) {
        char *str = ecs_get_path(world, dst->type);
        ecs_err("cannot assign %d elements to array '%s' of %d elements",
            count, str, dst_count);
        ecs_os_free(str);
        return -1;
    }

    flecs_expr_cast_t cast = flecs_expr_is_type_number(src_type) &&
        flecs_expr_is_type_number(dst_type)
            ? flecs_expr_cast_handler(src_type, dst_type) : NULL;
    for (i = 0; i < count; i ++) {
        ecs_value_t elem = {
            .type = dst_type, .ptr = ECS_ELEM(dst_elems, dst_ti->size, i) };
        ecs_expr_value_t value = {
            .value = { .type = src_type,
                .ptr = ECS_ELEM(src_elems, src_ti->size, i) },
            .type_info = src_ti
        };
        if (cast) {
            cast(elem.ptr, value.value.ptr);
        } else if (flecs_value_copy_to(world, &elem, &value)) {
            return -1;
        }
    }

    return 0;
}

static bool flecs_expr_value_is_struct(
    const ecs_world_t *world,
    const ecs_value_t *value,
    ecs_entity_t type)
{
    if (!value->type) {
        return true;
    }

    return value->type == type ||
        flecs_struct_is_derived_from(world, value->type, type);
}

static bool flecs_expr_value_is_type_name(
    const ecs_world_t *world,
    const ecs_value_t *value)
{
    if (!value->type) {
        return false;
    }

    return !value->ptr || ecs_has(world, value->type, EcsStruct);
}

int flecs_value_copy_to(
    ecs_world_t *world,
    ecs_value_t *dst,
    const ecs_expr_value_t *src)
{
    ecs_assert(dst->type != 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(src->value.type != 0, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(src->value.ptr != 0, ECS_INTERNAL_ERROR, NULL);

    if (dst->type == ecs_id(ecs_entity_t) &&
        !flecs_expr_explicit_cast_allowed(world, src->value.type, dst->type))
    {
        return -1;
    }

    if (src->value.type == dst->type) {
        ecs_assert(src->type_info != NULL, ECS_INTERNAL_ERROR, NULL);
        ecs_ptr_copy_w_type_info(
            world, src->type_info, dst->ptr, src->value.ptr);
    } else if ((src->value.type == ecs_id(ecs_bool_t) ||
        flecs_expr_is_type_number(src->value.type)) &&
        flecs_expr_is_type_number(dst->type) &&
        (!flecs_expr_is_type_integer(src->value.type) ||
            !flecs_expr_is_type_integer(dst->type) ||
            flecs_expr_implicit_cast_allowed(src->value.type, dst->type)))
    {
        flecs_expr_cast_handler(src->value.type, dst->type)(
            dst->ptr, src->value.ptr);
    } else if (flecs_type_is_value(world, src->value.type) &&
        ecs_has(world, dst->type, EcsStruct) &&
        flecs_expr_value_is_struct(world, src->value.ptr, dst->type))
    {
        const ecs_value_t *ref = src->value.ptr;
        const ecs_type_info_t *ti = ecs_get_type_info(world, dst->type);
        ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
        if (ref->ptr) {
            ecs_ptr_copy_w_type_info(world, ti, dst->ptr, ref->ptr);
        } else {
            ecs_entity_t type = ref->type ? ref->type : dst->type;
            void *defaults = ecs_ptr_new(world, type);
            ecs_ptr_copy_w_type_info(world, ti, dst->ptr, defaults);
            ecs_ptr_free(world, type, defaults);
        }
    } else if (dst->type == ecs_id(ecs_string_t) &&
        flecs_type_is_value(world, src->value.type) &&
        flecs_expr_value_is_type_name(world, src->value.ptr))
    {
        const ecs_value_t *ref = src->value.ptr;
        ecs_os_free(*(char**)dst->ptr);
        *(char**)dst->ptr = ecs_get_path(world, ref->type);
    } else if (flecs_expr_is_type_collection(world, src->value.type) &&
        flecs_expr_is_type_collection(world, dst->type))
    {
        if (flecs_value_copy_collection(world, dst, &src->value)) {
            goto error;
        }
    } else {
        /* Cast value to desired output type */
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, dst->type, dst->ptr);
        if (ecs_meta_set_value(&cur, &src->value)) {
            goto error;
        }
    }

    return 0;
error:
    return -1;
}

int flecs_value_unary(
    const ecs_script_t *script,
    const ecs_value_t *expr,
    ecs_value_t *out,
    ecs_token_kind_t operator)
{
    if (operator == EcsTokNot) {
        ecs_assert(expr->type == ecs_id(ecs_bool_t), ECS_INTERNAL_ERROR, NULL);
        ecs_assert(out->type == ecs_id(ecs_bool_t), ECS_INTERNAL_ERROR, NULL);
        *(bool*)out->ptr = !*(bool*)expr->ptr;
    } else if (operator == EcsTokSub) {
        int64_t zero = 0;
        ecs_value_t left = { .type = expr->type, .ptr = &zero };
        return flecs_value_binary(script, NULL, &left, expr, out, EcsTokSub);
    } else if (operator == EcsTokBitwiseNot) {
#define FLECS_VALUE_BITWISE_NOT(T)\
        if (expr->type == ecs_id(T)) {\
            *(T*)out->ptr = (T)~*(const T*)expr->ptr;\
            return 0;\
        }
        FLECS_VALUE_BITWISE_NOT(ecs_i8_t)
        FLECS_VALUE_BITWISE_NOT(ecs_i16_t)
        FLECS_VALUE_BITWISE_NOT(ecs_i32_t)
        FLECS_VALUE_BITWISE_NOT(ecs_i64_t)
        FLECS_VALUE_BITWISE_NOT(ecs_iptr_t)
        FLECS_VALUE_BITWISE_NOT(ecs_u8_t)
        FLECS_VALUE_BITWISE_NOT(ecs_u16_t)
        FLECS_VALUE_BITWISE_NOT(ecs_u32_t)
        FLECS_VALUE_BITWISE_NOT(ecs_u64_t)
        FLECS_VALUE_BITWISE_NOT(ecs_uptr_t)
#undef FLECS_VALUE_BITWISE_NOT
        *(ecs_u32_t*)out->ptr = ~*(const ecs_u32_t*)expr->ptr;
    } else {
        ecs_abort(ECS_INTERNAL_ERROR, "invalid operator for unary expression");
    }

    return 0;
}

#define FLECS_VALUE_COMPARE(T)\
    case EcsTokEq: *(bool*)out = l == r; return 0;\
    case EcsTokNeq: *(bool*)out = l != r; return 0;\
    case EcsTokGt: *(bool*)out = l > r; return 0;\
    case EcsTokGtEq: *(bool*)out = l >= r; return 0;\
    case EcsTokLt: *(bool*)out = l < r; return 0;\
    case EcsTokLtEq: *(bool*)out = l <= r; return 0;

#define FLECS_VALUE_INTEGER(T, W)\
    case EcsTokAdd: *(T*)out = (T)((uint64_t)l + (uint64_t)r); return 0;\
    case EcsTokSub: *(T*)out = (T)((uint64_t)l - (uint64_t)r); return 0;\
    case EcsTokMul: *(T*)out = (T)((uint64_t)l * (uint64_t)r); return 0;\
    case EcsTokBitwiseAnd: *(T*)out = (T)(l & r); return 0;\
    case EcsTokBitwiseOr: *(T*)out = (T)(l | r); return 0;\
    case EcsTokBitwiseXor: *(T*)out = (T)(l ^ r); return 0;\
    case EcsTokShiftLeft: *(T*)out = (T)((uint64_t)l << (r & 63)); return 0;\
    case EcsTokShiftRight: *(T*)out = (T)((W)l >> (r & 63)); return 0;

#define FLECS_VALUE_SIGNED(T)\
    case EcsTokDiv: *(T*)out = (T)(r == -1 ? 0 - (uint64_t)l : (uint64_t)(l / r)); return 0;\
    case EcsTokMod: *(T*)out = (T)(r == -1 ? 0 : l % r); return 0;\
    FLECS_VALUE_INTEGER(T, int64_t)

#define FLECS_VALUE_UNSIGNED(T)\
    case EcsTokDiv: *(T*)out = (T)(l / r); return 0;\
    case EcsTokMod: *(T*)out = (T)(l % r); return 0;\
    FLECS_VALUE_INTEGER(T, uint64_t)

#define FLECS_VALUE_FLOAT(T)\
    case EcsTokMod: *(T*)out = (T)fmod((double)l, (double)r); return 0;\
    case EcsTokAdd: *(T*)out = (T)(l + r); return 0;\
    case EcsTokSub: *(T*)out = (T)(l - r); return 0;\
    case EcsTokMul: *(T*)out = (T)(l * r); return 0;\
    case EcsTokDiv: *(T*)out = (T)(l / r); return 0;

#define FLECS_VALUE_NONE(T)

#define FLECS_VALUE_BINARY(T, OPS)\
static int flecs_value_binary_##T(\
    const void *left, const void *right, void *out, ecs_token_kind_t operator)\
{\
    T l = *(const T*)left, r = *(const T*)right;\
    switch (operator) {\
    FLECS_VALUE_COMPARE(T)\
    OPS(T)\
    default: ecs_abort(ECS_INTERNAL_ERROR, "invalid binary operator");\
    }\
    return -1;\
}

FLECS_VALUE_BINARY(ecs_i8_t, FLECS_VALUE_SIGNED)
FLECS_VALUE_BINARY(ecs_i16_t, FLECS_VALUE_SIGNED)
FLECS_VALUE_BINARY(ecs_i32_t, FLECS_VALUE_SIGNED)
FLECS_VALUE_BINARY(ecs_i64_t, FLECS_VALUE_SIGNED)
FLECS_VALUE_BINARY(ecs_u8_t, FLECS_VALUE_UNSIGNED)
FLECS_VALUE_BINARY(ecs_u16_t, FLECS_VALUE_UNSIGNED)
FLECS_VALUE_BINARY(ecs_u32_t, FLECS_VALUE_UNSIGNED)
FLECS_VALUE_BINARY(ecs_u64_t, FLECS_VALUE_UNSIGNED)
FLECS_VALUE_BINARY(ecs_iptr_t, FLECS_VALUE_SIGNED)
FLECS_VALUE_BINARY(ecs_uptr_t, FLECS_VALUE_UNSIGNED)
#if defined(ECS_TARGET_GNU) || defined(ECS_TARGET_CLANG)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wfloat-equal"
#endif
FLECS_VALUE_BINARY(ecs_f32_t, FLECS_VALUE_FLOAT)
FLECS_VALUE_BINARY(ecs_f64_t, FLECS_VALUE_FLOAT)
#if defined(ECS_TARGET_GNU) || defined(ECS_TARGET_CLANG)
#pragma GCC diagnostic pop
#endif
FLECS_VALUE_BINARY(ecs_char_t, FLECS_VALUE_NONE)
FLECS_VALUE_BINARY(ecs_bool_t, FLECS_VALUE_NONE)
FLECS_VALUE_BINARY(ecs_entity_t, FLECS_VALUE_NONE)
FLECS_VALUE_BINARY(ecs_id_t, FLECS_VALUE_NONE)
FLECS_VALUE_BINARY(ecs_byte_t, FLECS_VALUE_NONE)

#undef FLECS_VALUE_BINARY
#undef FLECS_VALUE_INTEGER
#undef FLECS_VALUE_SIGNED
#undef FLECS_VALUE_UNSIGNED
#undef FLECS_VALUE_FLOAT
#undef FLECS_VALUE_NONE
#undef FLECS_VALUE_COMPARE

flecs_value_binary_t flecs_value_binary_handler(
    ecs_entity_t type)
{
#define FLECS_VALUE_DISPATCH(T)\
    if (type == ecs_id(T)) {\
        return flecs_value_binary_##T;\
    }
    FLECS_VALUE_DISPATCH(ecs_i8_t)
    FLECS_VALUE_DISPATCH(ecs_i16_t)
    FLECS_VALUE_DISPATCH(ecs_i32_t)
    FLECS_VALUE_DISPATCH(ecs_i64_t)
    FLECS_VALUE_DISPATCH(ecs_u8_t)
    FLECS_VALUE_DISPATCH(ecs_u16_t)
    FLECS_VALUE_DISPATCH(ecs_u32_t)
    FLECS_VALUE_DISPATCH(ecs_u64_t)
    FLECS_VALUE_DISPATCH(ecs_iptr_t)
    FLECS_VALUE_DISPATCH(ecs_uptr_t)
    FLECS_VALUE_DISPATCH(ecs_f32_t)
    FLECS_VALUE_DISPATCH(ecs_f64_t)
    FLECS_VALUE_DISPATCH(ecs_char_t)
    FLECS_VALUE_DISPATCH(ecs_bool_t)
    FLECS_VALUE_DISPATCH(ecs_entity_t)
    FLECS_VALUE_DISPATCH(ecs_id_t)
    FLECS_VALUE_DISPATCH(ecs_byte_t)
#undef FLECS_VALUE_DISPATCH
    ecs_abort(ECS_INTERNAL_ERROR, "invalid binary operand type");
}

int flecs_value_binary(
    const ecs_script_t *script,
    const ecs_expr_node_t *node,
    const ecs_value_t *left,
    const ecs_value_t *right,
    ecs_value_t *out,
    ecs_token_kind_t operator)
{
    if ((operator == EcsTokDiv || operator == EcsTokMod) && flecs_value_is_0(right)) {
        flecs_expr_visit_error(script, node, "division by zero");
        return -1;
    }

    if (operator == EcsTokAnd || operator == EcsTokOr) {
        bool l = *(bool*)left->ptr, r = *(bool*)right->ptr;
        *(bool*)out->ptr = operator == EcsTokAnd ? l && r : l || r;
        return 0;
    }

    if (right->type == ecs_id(ecs_string_t)) {
        char *l = *(char**)left->ptr, *r = *(char**)right->ptr;
        ecs_assert(operator == EcsTokEq || operator == EcsTokNeq, ECS_INTERNAL_ERROR, NULL);
        bool equal = l == r || (l && r && !ecs_os_strcmp(l, r));
        *(bool*)out->ptr = operator == EcsTokEq ? equal : !equal;
        return 0;
    }

    if (operator == EcsTokAdd || operator == EcsTokSub || operator == EcsTokMul ||
        operator == EcsTokDiv || operator == EcsTokMod || operator == EcsTokBitwiseAnd ||
        operator == EcsTokBitwiseOr || operator == EcsTokBitwiseXor || operator == EcsTokShiftLeft || operator == EcsTokShiftRight)
    {
        ecs_assert(out->type == right->type, ECS_INTERNAL_ERROR, NULL);
    }

    return flecs_value_binary_handler(right->type)(
        left->ptr, right->ptr, out->ptr, operator);
}

bool flecs_string_is_interpolated(
    const char *value)
{
    const char *ptr = value;

    for (ptr = strchr(ptr, '$'); ptr; ptr = strchr(ptr + 1, '$')) {
        if (ptr != value) {
            if (ptr[-1] == '\\') {
                continue; /* Escaped */
            }
        }

        if (isspace((unsigned char)ptr[1]) || !ptr[1]) {
            continue; /* $ by itself */
        }

        return true;
    }

    ptr = value;

    for (ptr = strchr(ptr, '{'); ptr; ptr = strchr(ptr + 1, '{')) {
        if (ptr != value) {
            if (ptr[-1] == '\\') {
                continue; /* Escaped */
            }
        }

        return true;
    }

    return false;
}

char* flecs_string_escape(
    char *str)
{
    const char *ptr;
    char *out = str, ch;

    for (ptr = str; ptr[0]; ) {
        if (ptr[0] == '\\') {
            if (ptr[1] == '{') { /* Escape string interpolation delimiter */
                ch = '{';
                ptr += 2;
            } else {
                int32_t len;
                ptr = flecs_chrparse(ptr, out, &len);
                if (!ptr) {
                    ecs_err("invalid escape sequence in string '%s'", str);
                    return NULL;
                }

                out += len;
                continue;
            }
        } else {
            ch = ptr[0];
            ptr ++;
        }

        out[0] = ch;
        out ++;
    }

    out[0] = '\0';

    return out + 1;
}

bool flecs_value_is_0(
    const ecs_value_t *value)
{
    const flecs_expr_type_info_t *info = flecs_expr_type_info(value->type);
    if (!(info->integer || info->floating_point || info->kind == EcsBool)) {
        return true;
    }

    uint64_t zero = 0;
    return !ecs_os_memcmp(value->ptr, &zero, info->size);
}

ecs_expr_swizzle_t* flecs_expr_expand_swizzle_get(
    ecs_expr_node_t *node)
{
    if (node->kind == EcsExprIdentifier) {
        node = ((ecs_expr_identifier_t*)node)->expr;
        if (!node) {
            return NULL;
        }
    }

    if (node->kind != EcsExprSwizzle) {
        return NULL;
    }

    ecs_expr_swizzle_t *swizzle = (ecs_expr_swizzle_t*)node;
    if (!swizzle->expand) {
        return NULL;
    }

    return swizzle;
}

int flecs_expr_identifier_set(
    const ecs_script_t *script,
    const ecs_expr_identifier_t *node,
    ecs_entity_t entity,
    const ecs_value_t *out)
{
    if (!entity) {
        flecs_expr_visit_error(script, node,
            "unresolved identifier '%s'", node->value);
        return -1;
    }

    if (out->type == ecs_id(ecs_entity_t)) {
        *(ecs_entity_t*)out->ptr = entity;
        return 0;
    }

    ecs_meta_cursor_t cur = ecs_meta_cursor(
        script->world, out->type, out->ptr);
    if (ecs_meta_set_entity(&cur, entity)) {
        flecs_expr_visit_error(script, node,
            "failed to assign identifier '%s'", node->value);
        return -1;
    }

    return 0;
}

const ecs_script_var_t* flecs_expr_var_check(
    const ecs_script_t *script,
    const ecs_expr_variable_t *node,
    const ecs_script_var_t *var)
{
    if (!var) {
        flecs_expr_visit_error(script, node,
            "unresolved variable '%s'", node->name);
        return NULL;
    }

    if (!var->value.ptr) {
        flecs_expr_visit_error(script, node,
            "variable '%s' is not a compile time constant", node->name);
        return NULL;
    }

    if (var->value.type != node->node.type) {
        flecs_expr_visit_error(script, node,
            "type of variable '%s' changed after parsing", node->name);
        return NULL;
    }

    return var;
}

int flecs_expr_element_get(
    const ecs_script_t *script,
    const ecs_expr_element_t *node,
    ecs_type_kind_t kind,
    const ecs_value_t *expr,
    const ecs_value_t *index,
    void **out)
{
    if (kind == EcsMapType) {
        ecs_map_key_t key = 0;
        if (flecs_value_blit_u64(script->world, index, &key)) {
            return -1;
        }

        const ecs_map_t *map = expr->ptr;
        ecs_map_val_t *val = NULL;
        if (ecs_map_is_init(map)) {
            val = ecs_map_get(map, key);
        }

        if (!val) {
            char *key_str = ecs_ptr_to_str(
                script->world, index->type, index->ptr);
            flecs_expr_visit_error(script, node,
                "map does not contain key '%s'", key_str);
            ecs_os_free(key_str);
            return -1;
        }

        *out = flecs_meta_map_elem_ptr(node->elem_size, val);
        return 0;
    }

    int64_t index_value = *(int64_t*)index->ptr;
    void *data = expr->ptr;
    int64_t elem_count = node->elem_count;
    const EcsOpaque *opaque = kind == EcsOpaqueType
        ? ecs_get(script->world, node->left->type, EcsOpaque) : NULL;
    if (opaque && opaque->count) {
        elem_count = flecs_uto(int64_t, opaque->count(data));
    } else if (kind == EcsVectorType) {
        data = ecs_vec_first(expr->ptr);
        if (!elem_count) {
            elem_count = ecs_vec_count(expr->ptr);
        }
    }

    if (index_value < 0 || index_value >= elem_count) {
        flecs_expr_visit_error(script, node,
            "index %" PRId64 " is out of range for collection (count = %"
                PRId64 ")", index_value, elem_count);
        return -1;
    }

    *out = opaque && opaque->ensure_element
        ? opaque->ensure_element(data, flecs_ito(size_t, index_value))
        : ECS_OFFSET(data, node->elem_size * index_value);
    return 0;
}

const void* flecs_expr_component_get(
    const ecs_script_t *script,
    struct ecs_script_eval_visitor_t *v,
    const ecs_expr_element_t *node,
    ecs_entity_t entity,
    ecs_entity_t component)
{
    ecs_world_t *world = script->world;
    if (!entity || !ecs_is_alive(world, entity)) {
        flecs_expr_visit_error(script, node,
            "cannot read component '%s' from invalid entity",
            flecs_errstr(ecs_id_str(world, component)));
        return NULL;
    }

    if (node->dyn_input && v && v->run_refs) {
        flecs_script_record_dyn_ref(v->run_refs, entity, component,
            node->dyn_input, false);
    } else if (flecs_script_runtime_get(world)->caller) {
        ecs_function_read(flecs_script_runtime_get(world)->caller, entity, component);
    }

    const void *ptr = ecs_get_id(world, entity, component);
    if (!ptr) {
        flecs_script_missing_component_ref(world, entity, component);
        flecs_expr_visit_error(script, node,
            "entity '%s' does not have component '%s'",
            flecs_errstr(ecs_get_path(world, entity)),
            flecs_errstr_1(ecs_id_str(world, component)));
    }

    return ptr;
}

bool flecs_expr_has_eval(
    const ecs_script_t *script,
    struct ecs_script_eval_visitor_t *v,
    const ecs_expr_has_t *node,
    ecs_entity_t entity)
{
    ecs_world_t *world = script->world;
    if (!entity || !ecs_is_alive(world, entity)) {
        return false;
    }

    if (node->dyn_input && v && v->run_refs) {
        flecs_script_record_dyn_ref(v->run_refs, entity, node->id,
            node->dyn_input, true);
    } else if (flecs_script_runtime_get(world)->caller) {
        ecs_function_read_has(flecs_script_runtime_get(world)->caller, entity, node->id);
    }

    return ecs_has_id(world, entity, node->id);
}

void* flecs_expr_template_ref_value(
    const ecs_script_t *script,
    const ecs_expr_function_t *node,
    const ecs_value_t *ref)
{
    if (!ref->type) {
        flecs_expr_visit_error(script, node,
            "template prop '%s' has no value", node->function_name);
        return NULL;
    }

    void *value = ecs_ptr_new(script->world, ref->type);
    if (ref->ptr) {
        ecs_ptr_copy(script->world, ref->type, value, ref->ptr);
    }

    return value;
}

int flecs_expr_range_eval(
    ecs_world_t *world,
    ecs_entity_t type,
    int32_t from,
    int32_t to,
    void *out)
{
    const EcsVector *vector = ecs_get(world, type, EcsVector);
    const ecs_type_info_t *ti = ecs_get_type_info(world, vector->type);
    if (flecs_hooks_illegal(ti,
        ECS_TYPE_HOOK_CTOR_ILLEGAL|ECS_TYPE_HOOK_DTOR_ILLEGAL))
    {
        return -1;
    }

    int32_t i, count = to > from ? flecs_ito(int32_t, (int64_t)to - from) : 0;
    ecs_vec_init_if(out, ti->size);
    ecs_vec_set_count_w_type_info(NULL, out, ti->size, count, ti);
    ecs_meta_cursor_t cur = ecs_meta_cursor(
        world, vector->type, ecs_vec_first(out));
    for (i = 0; i < count; i ++) {
        if (ecs_meta_set_int(&cur, from + i)) {
            return -1;
        }

        cur.scope[0].ptr = ECS_OFFSET(cur.scope[0].ptr, ti->size);
    }

    return 0;
}

ecs_entity_t flecs_expr_script_new(
    ecs_world_t *world,
    ecs_script_t *script)
{
    ecs_entity_t e = ecs_new(world);
    EcsScript *s = ecs_ensure(world, e, EcsScript);
    s->code = ecs_os_strdup(script->code);
    s->script = script;
    flecs_script_impl(script)->refcount ++;
    ecs_modified(world, e, EcsScript);
    return e;
}

void* flecs_expr_vector_elems(
    ecs_vec_t *vec,
    const ecs_type_info_t *ti,
    int32_t count,
    int32_t size)
{
    if (!vec->count) {
        ecs_vec_fini(NULL, vec, ti->size);
        ecs_vec_init(NULL, vec, ti->size, size);
    }

    ecs_vec_set_min_count_w_type_info(NULL, vec, ti->size, count, ti);
    return ecs_vec_first(vec);
}

int flecs_expr_swizzle_set(
    ecs_meta_cursor_t *cur,
    const ecs_expr_swizzle_t *swizzle,
    const void *src)
{
    int32_t s;
    for (s = 0; s < swizzle->count; s ++) {
        if (s) {
            if (ecs_meta_next(cur)) {
                return -1;
            }
        }

        ecs_value_t value = {
            .ptr = ECS_OFFSET(src, swizzle->src[s]),
            .type = swizzle->node.type
        };
        if (ecs_meta_set_value(cur, &value)) {
            return -1;
        }
    }

    return 0;
}

static void flecs_value_vec_shift(
    const ecs_type_info_t *ti,
    ecs_vec_t *vec,
    int32_t from,
    int32_t count,
    int32_t delta)
{
    ecs_size_t size = ti->size;
    void *src = ECS_ELEM(ecs_vec_first(vec), size, from);
    if (count && !ti->hooks.move) {
        ecs_os_memmove(ECS_ELEM(src, size, delta), src, size * count);
        return;
    }

    int32_t i;
    for (i = 0; i < count; i ++) {
        void *elem = ECS_ELEM(src, size, delta > 0 ? count - i - 1 : i);
        flecs_type_info_move(ECS_ELEM(elem, size, delta), elem, 1, ti);
    }
}

void flecs_value_vec_splice(
    const ecs_type_info_t *elem_ti,
    ecs_vec_t *vec,
    int32_t from,
    int32_t to,
    const void *src,
    int32_t src_count)
{
    ecs_size_t size = elem_ti->size;
    ecs_vec_init_if(vec, size);

    int32_t count = ecs_vec_count(vec), delta = src_count - (to - from);
    ecs_assert(from >= 0 && from <= to && to <= count,
        ECS_INTERNAL_ERROR, NULL);

    const char *array = ecs_vec_first(vec);
    const char *src_ptr = src;
    if (src_count && array && src_ptr < (array + size * vec->size) &&
        (src_ptr + size * src_count) > array)
    {
        ecs_vec_t tmp = {0};
        flecs_value_vec_splice(elem_ti, &tmp, 0, 0, src, src_count);
        flecs_value_vec_splice(elem_ti, vec, from, to,
            ecs_vec_first(&tmp), src_count);
        flecs_value_vec_splice(elem_ti, &tmp, 0, src_count, NULL, 0);
        ecs_vec_fini(NULL, &tmp, size);
        return;
    }

    if (delta > 0) {
        ecs_vec_set_count_w_type_info(NULL, vec, size, count + delta, elem_ti);
        flecs_value_vec_shift(elem_ti, vec, to, count - to, delta);
    }

    if (src_count) {
        flecs_type_info_copy(ECS_ELEM(ecs_vec_first(vec), size, from),
            src, src_count, elem_ti);
    }

    if (delta < 0) {
        flecs_value_vec_shift(elem_ti, vec, to, count - to, delta);
        ecs_vec_set_count_w_type_info(NULL, vec, size, count + delta, elem_ti);
    }
}

/* Maximum size in bytes of a string or vector produced by a concatenation.
 * Kept well below INT32_MAX so that the result can be allocated on 32-bit
 * platforms, where an allocation of a gigabyte or more fails. */
#define FLECS_EXPR_CONCAT_MAX_SIZE (1 << 28)

static int flecs_value_concat_string(
    const ecs_script_t *script,
    const ecs_expr_binary_t *node,
    const ecs_value_t *left,
    const ecs_value_t *right,
    void *out)
{
    const char *l = *(char**)left->ptr, *r = *(char**)right->ptr;
    size_t l_len = l ? strlen(l) : 0;
    size_t r_len = r ? strlen(r) : 0;
    if ((l_len + r_len) >= FLECS_EXPR_CONCAT_MAX_SIZE) {
        flecs_expr_visit_error(script, node,
            "string concatenation result is too large");
        return -1;
    }

    char *result = ecs_os_malloc((ecs_size_t)(l_len + r_len + 1));
    if (l_len) {
        ecs_os_memcpy(result, l, l_len);
    }

    if (r_len) {
        ecs_os_memcpy(&result[l_len], r, r_len);
    }

    result[l_len + r_len] = '\0';
    ecs_os_free(*(char**)out);
    *(char**)out = result;
    return 0;
}

static int flecs_value_concat_map(
    ecs_world_t *world,
    const ecs_expr_binary_t *node,
    const ecs_value_t *left,
    const ecs_value_t *right,
    void *out)
{
    ecs_assert(left->type == node->node.type, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(right->type == node->node.type, ECS_INTERNAL_ERROR, NULL);

    const ecs_type_info_t *ti = node->node.type_info;
    const ecs_type_info_t *elem_ti = node->concat_elem_ti;
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(elem_ti != NULL, ECS_INTERNAL_ERROR, NULL);

    void *result = ecs_ptr_new_w_type_info(world, ti);
    flecs_type_info_copy(result, left->ptr, 1, ti);

    const ecs_map_t *src = right->ptr;
    if (ecs_map_is_init(src)) {
        ecs_map_iter_t it = ecs_map_iter(src);
        while (ecs_map_next(&it)) {
            flecs_type_info_copy(
                flecs_meta_map_ensure(result, ecs_map_key(&it), elem_ti),
                flecs_meta_map_elem_ptr(elem_ti->size, &it.res[1]), 1, elem_ti);
        }
    }

    flecs_type_info_move(out, result, 1, ti);
    ecs_ptr_free_w_type_info(world, ti, result);
    return 0;
}

static int flecs_value_concat_vector(
    const ecs_script_t *script,
    const ecs_expr_binary_t *node,
    const ecs_value_t *left,
    const ecs_value_t *right,
    void *out)
{
    const ecs_type_info_t *ti = node->node.type_info;
    const ecs_type_info_t *elem_ti = node->concat_elem_ti;
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(elem_ti != NULL, ECS_INTERNAL_ERROR, NULL);

    const void *l_elems, *r_elems;
    int32_t l_count, r_count;
    flecs_value_collection_elems_get(node->left_kind, node->left_array_count,
        left->ptr, &l_elems, &l_count);
    flecs_value_collection_elems_get(node->right_kind, node->right_array_count,
        right->ptr, &r_elems, &r_count);

    if (((int64_t)l_count + r_count) * elem_ti->size >=
        FLECS_EXPR_CONCAT_MAX_SIZE)
    {
        flecs_expr_visit_error(script, node,
            "result of concatenation is too large");
        return -1;
    }

    ecs_vec_t result;
    ecs_vec_init(NULL, &result, elem_ti->size, l_count + r_count);
    flecs_value_vec_splice(elem_ti, &result, 0, 0, l_elems, l_count);
    flecs_value_vec_splice(elem_ti, &result, l_count, l_count,
        r_elems, r_count);

    flecs_type_info_dtor(out, 1, ti);
    *(ecs_vec_t*)out = result;
    return 0;
}

int flecs_value_concat(
    const ecs_script_t *script,
    const ecs_expr_binary_t *node,
    const ecs_value_t *left,
    const ecs_value_t *right,
    void *out)
{
    switch(node->concat) {
    case EcsExprConcatString:
        return flecs_value_concat_string(script, node, left, right, out);
    case EcsExprConcatMap:
        return flecs_value_concat_map(script->world, node, left, right, out);
    case EcsExprConcatVector:
        return flecs_value_concat_vector(script, node, left, right, out);
    case EcsExprConcatNone:
        break;
    }

    ecs_abort(ECS_INTERNAL_ERROR, NULL);
}

#endif
