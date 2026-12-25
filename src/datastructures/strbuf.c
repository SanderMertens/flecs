/**
 * @file datastructures/strbuf.c
 * @brief Utility for constructing strings.
 *
 * A buffer builds up a string by appending to a contiguous buffer. For small
 * strings, a stack-allocated buffer is used. When the string outgrows the small
 * buffer, a heap-allocated buffer is used instead, which is grown by doubling
 * its size as needed. When an application calls ecs_strbuf_get, the final
 * string is returned and the buffer is reset.
 *
 * The functionality provided by strbuf is similar to std::stringstream.
 */

#include "../private_api.h"

#include <float.h>
#include <math.h> // isnan, isinf

/**
 *  stm32tpl --  STM32 C++ Template Peripheral Library
 *  Visit https://github.com/antongus/stm32tpl for new versions
 *
 *  Copyright (c) 2011-2020 Anton B. Gusev aka AHTOXA
 */

static char* flecs_strbuf_itoa(
    char *ptr,
    int64_t v)
{
    uint64_t uv = v < 0 ? (uint64_t)0 - (uint64_t)v : (uint64_t)v;

    do {
        *-- ptr = (char)('0' + uv % 10);
        uv /= 10;
    } while (uv);

    if (v < 0) {
        *-- ptr = '-';
    }

    return ptr;
}

static char* flecs_strbuf_reserve(
    ecs_strbuf_t *b,
    int32_t n);

void flecs_strbuf_ftoa(
    ecs_strbuf_t *out,
    double value,
    bool single,
    char delim)
{
    if (ecs_os_isnan(value) || ecs_os_isinf(value)) {
        if (delim) ecs_strbuf_appendch(out, delim);
        ecs_strbuf_appendstrn(out, ecs_os_isnan(value) ? "NaN" : "Inf", 3);
        if (delim) ecs_strbuf_appendch(out, delim);
        return;
    }
    if (ECS_EQZERO(value)) {
        ecs_strbuf_appendch(out, '0');
        return;
    }

    char buf[64], *str, *end = &buf[24];
    double parsed, magnitude = fabs(value), scaled = magnitude;
    double min = single ? (double)FLT_MIN : DBL_MIN;
    int digits, exp = 0, max = single ? 9 : 17, bits = single ? 25 : 54;
    uint64_t rem, one = 0, decimal = 0, half_ulp = 1;
    ecs_os_memcpy_t(&rem, &magnitude, double);
    int shift = bits + 1022 - (int)(rem >> 52);
    rem = (rem << 11 | 1ull << 63) >> (64 - bits);
    bool pow2 = rem == 1ull << (bits - 1), more = false;

    if (shift > 0 && magnitude >= 1e-9) {
        for (; shift > 60; shift --, exp --) {
            half_ulp *= 5;
            scaled *= 10;
        }

        one = 1ull << shift;
        decimal = (uint64_t)scaled;
        rem = rem * half_ulp - (decimal << shift);
        decimal += (uint64_t)((int64_t)rem >> shift);
        rem &= one - 1;
        more = (rem * 2 > one ? one - rem : rem << pow2) >= half_ulp;
        decimal += !more && rem * 2 + (decimal & 1) > one;
    } else if (!single && magnitude >= 1e-22 && magnitude < 1e-9) {
        decimal = (uint64_t)(magnitude * 1e22 + 0.5);
        parsed = (double)decimal / 1e22;
        decimal *= ECS_EQ(parsed, magnitude);
        exp = -22;
    }

    if (decimal || more) {
        str = flecs_strbuf_itoa(end, (int64_t)decimal);
        exp += flecs_ito(int, end - str) - 1;
        while (more) {
            rem *= 5;
            half_ulp *= 5;
            one >>= 1;
            *end ++ = (char)('0' + (rem >> -- shift));
            rem &= one - 1;
            more = (rem * 2 > one ? one - rem : rem << pow2) >= half_ulp;
            if (!more && rem * 2 + (end[-1] & 1) > one) end[-1] ++;
        }
        digits = flecs_ito(int, end - str);
    } else {
        digits = magnitude < min ? 0 : single ? FLT_DIG - 1 : DBL_DIG - 1;
        do {
            ecs_os_snprintf(buf, sizeof(buf), "%.*e", digits ++, magnitude);
            parsed = single ? (double)strtof(buf, NULL) : strtod(buf, NULL);
        } while (digits < max && ECS_NEQ(parsed, magnitude));
        end = strchr(buf, 'e');
        exp = atoi(end + 1);
        str = end - digits;
        str[0] = buf[0];
        ecs_os_memcpy(end, "000", 3);
    }

    for (; digits > 1 && str[digits - 1] == '0'; digits --) { }

    bool scientific = exp < -10 || exp >= 18 || exp >= digits + 3;
    int point = scientific ? 1 : exp + 1;
    char *ptr = flecs_strbuf_reserve(out, 48);
    if (scientific && delim) *ptr ++ = delim;
    if (value < 0) *ptr ++ = '-';
    if (point <= 0) {
        ecs_os_memcpy(ptr, "0.0000000000", 12);
        ptr += 2 - point;
        point = digits;
    }
    ecs_os_memcpy(ptr, str, 24);
    if (point < digits) {
        ptr[point] = '.';
        ecs_os_memcpy(&ptr[point + 1], &str[point], 24);
        point = digits + 1;
    }
    out->length = flecs_ito(int32_t, ptr + point - out->content);
    if (scientific) {
        ecs_strbuf_appendch(out, 'e');
        ecs_strbuf_appendint(out, exp);
        if (delim) ecs_strbuf_appendch(out, delim);
    }
}

ecs_strbuf_t* flecs_strbuf_init(
    ecs_strbuf_t *b)
{
    b->content = NULL;
    b->length = 0;
    b->size = 0;
    b->list_stack[0] = (ecs_strbuf_list_elem){0};
    b->list_sp = 0;
    return b;
}

/* Grow the buffer */
static void flecs_strbuf_grow(
    ecs_strbuf_t *b)
{
    if (!b->content) {
        b->content = b->small_string;
        b->size = ECS_STRBUF_SMALL_STRING_SIZE;
    } else {
        /* Double the size, but don't let the int32_t wrap past 1GB, and don't
         * store a NULL buffer when the allocation fails: both would surface
         * later as an unrelated assert in flecs_strbuf_ptr. */
        int64_t size = (int64_t)b->size * 2;
        if (size < 16) {
            size = 16;
        }
        if (size > INT32_MAX) {
            size = INT32_MAX;
        }
        if (size <= b->size) {
            ecs_abort(ECS_OUT_OF_MEMORY,
                "string buffer cannot grow past %d bytes", b->size);
        }

        char *content;
        if (b->content == b->small_string) {
            content = ecs_os_malloc_n(char, (ecs_size_t)size);
            if (content) {
                ecs_os_memcpy(content, b->small_string, b->length);
            }
        } else {
            content = ecs_os_realloc_n(b->content, char, (ecs_size_t)size);
        }

        if (!content) {
            ecs_abort(ECS_OUT_OF_MEMORY,
                "string buffer: failed to allocate %d bytes", (ecs_size_t)size);
        }

        b->content = content;
        b->size = (ecs_size_t)size;
    }
}

static char* flecs_strbuf_ptr(
    ecs_strbuf_t *b)
{
    ecs_assert(b->content != NULL, ECS_INTERNAL_ERROR, NULL);
    return &b->content[b->length];
}

static char* flecs_strbuf_reserve(
    ecs_strbuf_t *b,
    int32_t n)
{
    while (n >= b->size - b->length) {
        flecs_strbuf_grow(b);
    }

    return flecs_strbuf_ptr(b);
}

/* Append a format string to a buffer */
void ecs_strbuf_vappend(
    ecs_strbuf_t *b,
    const char* str,
    va_list args)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);
    va_list arg_cpy;

    if (!str) {
        return;
    }

    char *ptr = flecs_strbuf_reserve(b, 0);
    int32_t mem_left = b->size - b->length;

    va_copy(arg_cpy, args);

    int32_t mem_required = ecs_os_vsnprintf(
        ptr, flecs_itosize(mem_left), str, args);

    ecs_assert(mem_required != -1, ECS_INTERNAL_ERROR, NULL);

    if ((mem_required + 1) >= mem_left) {
        ecs_os_vsnprintf(flecs_strbuf_reserve(b, mem_required + 1),
            flecs_itosize(mem_required + 1), str, arg_cpy);
    }

    b->length += mem_required;

    va_end(arg_cpy);
}

void ecs_strbuf_appendstrn(
    ecs_strbuf_t *b,
    const char* str,
    int32_t len)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_os_memcpy(flecs_strbuf_reserve(b, len), str, len);
    b->length += len;
}

void flecs_strbuf_append_copy(
    ecs_strbuf_t *b,
    int32_t start,
    int32_t len)
{
    char *dst = flecs_strbuf_reserve(b, len);
    ecs_os_memcpy(dst, &b->content[start], len);
    b->length += len;
}

static void flecs_strbuf_appendch(
    ecs_strbuf_t *b,
    char ch)
{
    if (b->size == b->length) {
        flecs_strbuf_grow(b);
    }

    flecs_strbuf_ptr(b)[0] = ch;
    b->length ++;
}

static void flecs_strbuf_append_delim(
    ecs_strbuf_t *b,
    const char *str)
{
    if (str && str[0] && !str[1]) {
        flecs_strbuf_appendch(b, str[0]);
    } else if (str) {
        ecs_strbuf_appendstr(b, str);
    }
}

void ecs_strbuf_append(
    ecs_strbuf_t *b,
    const char* fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    ecs_strbuf_vappend(b, fmt, args);
    va_end(args);
}

void ecs_strbuf_appendch(
    ecs_strbuf_t *b,
    char ch)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL); 
    flecs_strbuf_appendch(b, ch);
}

void ecs_strbuf_appendint(
    ecs_strbuf_t *b,
    int64_t v)
{
    char numbuf[32], *end = &numbuf[32];
    char *ptr = flecs_strbuf_itoa(end, v);
    ecs_strbuf_appendstrn(b, ptr, flecs_ito(int32_t, end - ptr));
}

void ecs_strbuf_appendflt(
    ecs_strbuf_t *b,
    double flt,
    char nan_delim)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL); 
    flecs_strbuf_ftoa(b, flt, false, nan_delim);
}

void ecs_strbuf_appendbool(
    ecs_strbuf_t *buffer,
    bool v)
{
    ecs_assert(buffer != NULL, ECS_INVALID_PARAMETER, NULL); 
    ecs_strbuf_appendstrn(buffer, v ? "true" : "false", v ? 4 : 5);
}

void ecs_strbuf_appendstr(
    ecs_strbuf_t *b,
    const char* str)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_strbuf_appendstrn(b, str, ecs_os_strlen(str));
}

void ecs_strbuf_mergebuff(
    ecs_strbuf_t *b,
    ecs_strbuf_t *src)
{
    if (src->content && src->length) {
        ecs_strbuf_appendstrn(b, src->content, src->length);
    }

    ecs_strbuf_reset(src);
}

char* ecs_strbuf_get(
    ecs_strbuf_t *b) 
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    if (!b->content) {
        return NULL;
    }

    ecs_strbuf_appendch(b, '\0');
    char *result = b->content;

#ifdef FLECS_SANITIZE
    ecs_assert(ecs_os_strlen(result) <= (b->length - 1), 
        ECS_INTERNAL_ERROR, NULL);
#endif

    if (result == b->small_string) {
        result = ecs_os_memdup_n(result, char, b->length);
    }

    flecs_strbuf_init(b);
    return result;
}

char* flecs_strbuf_finish(
    ecs_strbuf_t *b,
    int error)
{
    if (error) {
        ecs_strbuf_reset(b);
        return NULL;
    }

    return ecs_strbuf_get(b);
}

char* ecs_strbuf_get_small(
    ecs_strbuf_t *b)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    char *result = b->content;
    result[b->length] = '\0';
    b->length = 0;
    b->content = NULL;
    b->size = 0;
    return result;
}

void ecs_strbuf_reset(
    ecs_strbuf_t *b) 
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    if (b->content && b->content != b->small_string) {
        ecs_os_free(b->content);
    }

    flecs_strbuf_init(b);
}

void ecs_strbuf_list_push(
    ecs_strbuf_t *b,
    const char *list_open,
    const char *separator)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(list_open != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(separator != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(b->list_sp >= 0, ECS_INVALID_OPERATION, 
        "strbuf list is corrupt");
    b->list_sp ++;
    int32_t sp = ECS_MIN(b->list_sp, ECS_STRBUF_MAX_LIST_DEPTH - 1);
    b->list_stack[sp].count = 0;
    b->list_stack[sp].separator = separator;
    flecs_strbuf_append_delim(b, list_open);
}

void ecs_strbuf_list_pop(
    ecs_strbuf_t *b,
    const char *list_close)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(list_close != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(b->list_sp > 0, ECS_INVALID_OPERATION, 
        "pop called more often than push for strbuf list");

    b->list_sp --;
    flecs_strbuf_append_delim(b, list_close);
}

void ecs_strbuf_list_next(
    ecs_strbuf_t *b)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);

    int32_t list_sp = ECS_MIN(b->list_sp, ECS_STRBUF_MAX_LIST_DEPTH - 1);
    if (b->list_stack[list_sp].count != 0) {
        const char *sep = b->list_stack[list_sp].separator;
        ecs_assert(sep != NULL, ECS_INTERNAL_ERROR, NULL);
        for (; sep[0]; sep ++) {
            flecs_strbuf_appendch(b, sep[0]);
        }
    }

    b->list_stack[list_sp].count ++;
}

void ecs_strbuf_list_appendch(
    ecs_strbuf_t *b,
    char ch)
{
    ecs_strbuf_list_next(b);
    flecs_strbuf_appendch(b, ch);
}

void ecs_strbuf_list_append(
    ecs_strbuf_t *b,
    const char *fmt,
    ...)
{
    ecs_strbuf_list_next(b);

    va_list args;
    va_start(args, fmt);
    ecs_strbuf_vappend(b, fmt, args);
    va_end(args);
}

void ecs_strbuf_list_appendstr(
    ecs_strbuf_t *b,
    const char *str)
{
    ecs_strbuf_list_next(b);
    ecs_strbuf_appendstr(b, str);
}

void ecs_strbuf_list_appendstrn(
    ecs_strbuf_t *b,
    const char *str,
    int32_t n)
{
    ecs_strbuf_list_next(b);
    ecs_strbuf_appendstrn(b, str, n);
}

int32_t ecs_strbuf_written(
    const ecs_strbuf_t *b)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    return b->length;
}
