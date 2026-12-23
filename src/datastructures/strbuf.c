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

    char buf[32], *str, *end = &buf[32];
    double parsed, magnitude = fabs(value), scaled = magnitude, scale = 1;
    double min = single ? (double)FLT_MIN : DBL_MIN;
    double max_scale = single ? 1e10 : 1e22;
    double limit = magnitude * max_scale < 1 ? 0 : single ? 1e6 : 1e15;
    int exp = 0, max = single ? 9 : 17;
    int digits = magnitude < min ? 0 : single ? FLT_DIG - 1 : DBL_DIG - 1;
    int64_t decimal = 0;
    while (scaled < limit && scale <= max_scale) {
        decimal = (int64_t)(scaled + 0.5);
        parsed = (double)decimal / scale;
        parsed = single ? (double)(float)parsed : parsed;
        if (ECS_EQ(parsed, magnitude)) {
            break;
        }
        scale *= 10;
        scaled = magnitude * scale;
        exp --;
    }

    if (scaled < limit && scale <= max_scale) {
        str = flecs_strbuf_itoa(end, decimal);
        digits = flecs_ito(int, end - str);
        exp += digits - 1;
    } else {
        digits += exp && scaled >= limit;
        do {
            ecs_os_snprintf(buf, sizeof(buf), "%.*e", digits ++, magnitude);
            parsed = single ? (double)strtof(buf, NULL) : strtod(buf, NULL);
        } while (digits < max && ECS_NEQ(parsed, magnitude));
        end = strchr(buf, 'e');
        exp = atoi(end + 1);
        str = end - digits;
        str[0] = buf[0];
    }

    while (digits > 1 && str[digits - 1] == '0') {
        digits --;
    }

    bool scientific = exp < -10 || exp >= 18 || exp >= digits + 3;
    if (scientific && delim) ecs_strbuf_appendch(out, delim);
    if (value < 0) ecs_strbuf_appendch(out, '-');
    int point = scientific ? 1 : exp + 1;
    if (point <= 0) ecs_strbuf_appendch(out, '0');
    for (int i = point < 0 ? point : 0; i < digits || i < point; i ++) {
        if (i == point) ecs_strbuf_appendch(out, '.');
        ecs_strbuf_appendch(out, i >= 0 && i < end - str ? str[i] : '0');
    }
    if (scientific) {
        ecs_strbuf_appendch(out, 'e');
        ecs_strbuf_appendint(out, exp);
        if (delim) ecs_strbuf_appendch(out, delim);
    }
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

/* Append a format string to a buffer */
static void flecs_strbuf_vappend(
    ecs_strbuf_t *b,
    const char* str,
    va_list args)
{
    va_list arg_cpy;

    if (!str) {
        return;
    }

    /* Compute the memory required to add the string to the buffer. If the
     * buffer has already been allocated, use space left in buffer, otherwise
     * use zero. */
    int32_t mem_left = b->size - b->length;
    int32_t mem_required;

    va_copy(arg_cpy, args);

    if (b->content) {
        mem_required = ecs_os_vsnprintf(
            flecs_strbuf_ptr(b), 
                flecs_itosize(mem_left), str, args);
    } else {
        mem_required = ecs_os_vsnprintf(NULL, 0, str, args);
        mem_left = 0;
    }

    ecs_assert(mem_required != -1, ECS_INTERNAL_ERROR, NULL);

    if ((mem_required + 1) >= mem_left) {
        while ((mem_required + 1) >= mem_left) {
            flecs_strbuf_grow(b);
            mem_left = b->size - b->length;
        }
        ecs_os_vsnprintf(flecs_strbuf_ptr(b), 
            flecs_itosize(mem_required + 1), str, arg_cpy);
    }

    b->length += mem_required;

    va_end(arg_cpy);
}

static void flecs_strbuf_appendstr(
    ecs_strbuf_t *b,
    const char* str,
    int n)
{
    int32_t mem_left = b->size - b->length;
    while (n >= mem_left) {
        flecs_strbuf_grow(b);
        mem_left = b->size - b->length;
    }

    ecs_os_memcpy(flecs_strbuf_ptr(b), str, n);
    b->length += n;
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

void ecs_strbuf_vappend(
    ecs_strbuf_t *b,
    const char* fmt,
    va_list args)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(fmt != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_strbuf_vappend(b, fmt, args);
}

void ecs_strbuf_append(
    ecs_strbuf_t *b,
    const char* fmt,
    ...)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(fmt != NULL, ECS_INVALID_PARAMETER, NULL);

    va_list args;
    va_start(args, fmt);
    flecs_strbuf_vappend(b, fmt, args);
    va_end(args);
}

void ecs_strbuf_appendstrn(
    ecs_strbuf_t *b,
    const char* str,
    int32_t len)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_strbuf_appendstr(b, str, len);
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
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL); 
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
    if (v) {
        ecs_strbuf_appendlit(buffer, "true");
    } else {
        ecs_strbuf_appendlit(buffer, "false");
    }
}

void ecs_strbuf_appendstr(
    ecs_strbuf_t *b,
    const char* str)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_strbuf_appendstr(b, str, ecs_os_strlen(str));
}

void ecs_strbuf_mergebuff(
    ecs_strbuf_t *b,
    ecs_strbuf_t *src)
{
    if (src->content && src->length) {
        flecs_strbuf_appendstr(b, src->content, src->length);
    }

    ecs_strbuf_reset(src);
}

char* ecs_strbuf_get(
    ecs_strbuf_t *b) 
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    char *result = b->content;
    if (!result) {
        return NULL;
    }

    ecs_strbuf_appendch(b, '\0');
    result = b->content;

#ifdef FLECS_SANITIZE
    ecs_assert(ecs_os_strlen(result) <= (b->length - 1), 
        ECS_INTERNAL_ERROR, NULL);
#endif

    if (result == b->small_string) {
        result = ecs_os_memdup_n(result, char, b->length);
    }

    b->length = 0;
    b->content = NULL;
    b->size = 0;
    b->list_sp = 0;
    return result;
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

    *b = ECS_STRBUF_INIT;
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

    if (list_open) {
        char ch = list_open[0];
        if (ch && !list_open[1]) {
            ecs_strbuf_appendch(b, ch);
        } else {
            ecs_strbuf_appendstr(b, list_open);
        }
    }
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
    
    if (list_close) {
        char ch = list_close[0];
        if (ch && !list_close[1]) {
            ecs_strbuf_appendch(b, list_close[0]);
        } else {
            ecs_strbuf_appendstr(b, list_close);
        }
    }
}

void ecs_strbuf_list_next(
    ecs_strbuf_t *b)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);

    int32_t list_sp = ECS_MIN(b->list_sp, ECS_STRBUF_MAX_LIST_DEPTH - 1);
    if (b->list_stack[list_sp].count != 0) {
        const char *sep = b->list_stack[list_sp].separator;
        if (sep && !sep[1]) {
            ecs_strbuf_appendch(b, sep[0]);
        } else {
            ecs_strbuf_appendstr(b, sep);
        }
    }

    b->list_stack[list_sp].count ++;
}

void ecs_strbuf_list_appendch(
    ecs_strbuf_t *b,
    char ch)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_strbuf_list_next(b);
    flecs_strbuf_appendch(b, ch);
}

void ecs_strbuf_list_append(
    ecs_strbuf_t *b,
    const char *fmt,
    ...)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(fmt != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_strbuf_list_next(b);

    va_list args;
    va_start(args, fmt);
    flecs_strbuf_vappend(b, fmt, args);
    va_end(args);
}

void ecs_strbuf_list_appendstr(
    ecs_strbuf_t *b,
    const char *str)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_strbuf_list_next(b);
    ecs_strbuf_appendstr(b, str);
}

void ecs_strbuf_list_appendstrn(
    ecs_strbuf_t *b,
    const char *str,
    int32_t n)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(str != NULL, ECS_INVALID_PARAMETER, NULL);

    ecs_strbuf_list_next(b);
    ecs_strbuf_appendstrn(b, str, n);
}

int32_t ecs_strbuf_written(
    const ecs_strbuf_t *b)
{
    ecs_assert(b != NULL, ECS_INVALID_PARAMETER, NULL);
    return b->length;
}
