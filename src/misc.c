/**
 * @file misc.c
 * @brief Miscellaneous functions.
 */
 
#include <time.h>
#include <errno.h>

#include "private_api.h"

#ifndef FLECS_NDEBUG
static int64_t flecs_s_min[] = { 
    [1] = INT8_MIN, [2] = INT16_MIN, [4] = INT32_MIN, [8] = INT64_MIN };
static int64_t flecs_s_max[] = { 
    [1] = INT8_MAX, [2] = INT16_MAX, [4] = INT32_MAX, [8] = INT64_MAX };
static uint64_t flecs_u_max[] = { 
    [1] = UINT8_MAX, [2] = UINT16_MAX, [4] = UINT32_MAX, [8] = UINT64_MAX };

uint64_t flecs_ito_(
    size_t size,
    bool is_signed,
    bool lt_zero,
    uint64_t u,
    const char *err)
{
    union {
        uint64_t u;
        int64_t s;
    } v;

    v.u = u;

    if (is_signed) {
        ecs_assert(v.s >= flecs_s_min[size], ECS_INVALID_CONVERSION, "%s", err);
        ecs_assert(v.s <= flecs_s_max[size], ECS_INVALID_CONVERSION, "%s", err);
    } else {
        ecs_assert(lt_zero == false, ECS_INVALID_CONVERSION, "%s", err);
        ecs_assert(u <= flecs_u_max[size], ECS_INVALID_CONVERSION, "%s", err);
    }

    return u;
}
#endif

int32_t flecs_next_pow_of_2(
    int32_t n)
{
    n --;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    n ++;

    return n;
}

/** Convert time to double */
double ecs_time_to_double(
    ecs_time_t t)
{
    double result;
    result = t.sec;
    return result + (double)t.nanosec / (double)1000000000;
}

ecs_time_t ecs_time_sub(
    ecs_time_t t1,
    ecs_time_t t2)
{
    ecs_time_t result;

    if (t1.nanosec >= t2.nanosec) {
        result.nanosec = t1.nanosec - t2.nanosec;
        result.sec = t1.sec - t2.sec;
    } else {
        result.nanosec = t1.nanosec - t2.nanosec + 1000000000;
        result.sec = t1.sec - t2.sec - 1;
    }

    return result;
}

void ecs_sleepf(
    double t)
{
    if (t > 0) {
        int sec = (int)t;
        int nsec = (int)((t - sec) * 1000000000);
        ecs_os_sleep(sec, nsec);
    }
}

double ecs_time_measure(
    ecs_time_t *start)
{
    ecs_time_t stop, temp;
    ecs_os_get_time(&stop);
    temp = stop;
    stop = ecs_time_sub(stop, *start);
    *start = temp;
    return ecs_time_to_double(stop);
}

void* ecs_os_memdup(
    const void *src, 
    ecs_size_t size) 
{
    if (!src) {
        return NULL;
    }
        
    void *dst = ecs_os_malloc(size);
    ecs_assert(dst != NULL, ECS_OUT_OF_MEMORY, NULL);
    ecs_os_memcpy(dst, src, size);  
    return dst;  
}

int flecs_entity_compare(
    ecs_entity_t e1, 
    const void *ptr1, 
    ecs_entity_t e2, 
    const void *ptr2) 
{
    (void)ptr1;
    (void)ptr2;
    return (e1 > e2) - (e1 < e2);
}

int flecs_id_qsort_cmp(const void *a, const void *b) {
    ecs_id_t id_a = *(const ecs_id_t*)a;
    ecs_id_t id_b = *(const ecs_id_t*)b;
    return (id_a > id_b) - (id_a < id_b);
}

char* flecs_vasprintf(
    const char *fmt,
    va_list args)
{
    char buf[512];
    va_list tmpa;

    va_copy(tmpa, args);
    ecs_size_t size = vsnprintf(buf, sizeof(buf), fmt, tmpa);
    va_end(tmpa);

    char *result = size < 0 ? NULL : ecs_os_malloc(size + 1);
    if (!result) { 
        return NULL; 
    }

    if (size < ECS_SIZEOF(buf)) {
        ecs_os_memcpy(result, buf, size + 1);
    } else {
        ecs_os_vsnprintf(result, size + 1, fmt, args);
    }

    return result;
}

char* flecs_asprintf(
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    char *result = flecs_vasprintf(fmt, args);
    va_end(args);
    return result;
}

bool flecs_strstr_i(
    const char *str,
    const char *match)
{
    if (!match[0]) {
        return true;
    }

    for (; *str; str ++) {
        int32_t i = 0;
        while (match[i] && !((str[i] ^ match[i]) & ~0x20) &&
            (tolower((unsigned char)str[i]) == tolower((unsigned char)match[i])))
        {
            i ++;
        }
        if (!match[i]) {
            return true;
        }
    }

    return false;
}

void flecs_json_append_escaped_ch(
    ecs_strbuf_t *buf,
    char ch)
{
    switch(ch) {
    case '"':  ecs_strbuf_appendlit(buf, "\\\""); break;
    case '\\': ecs_strbuf_appendlit(buf, "\\\\"); break;
    case '\b': ecs_strbuf_appendlit(buf, "\\b"); break;
    case '\f': ecs_strbuf_appendlit(buf, "\\f"); break;
    case '\n': ecs_strbuf_appendlit(buf, "\\n"); break;
    case '\r': ecs_strbuf_appendlit(buf, "\\r"); break;
    case '\t': ecs_strbuf_appendlit(buf, "\\t"); break;
    default:
        if ((unsigned char)ch < 0x20) {
            ecs_strbuf_append(buf, "\\u%04x", (unsigned char)ch);
        } else {
            ecs_strbuf_appendch(buf, ch);
        }

        break;
    }
}

char* flecs_to_snake_case(const char *str) {
    int32_t upper_count = 0, len = 1;
    const char *ptr = str;
    char ch, *out, *out_ptr;

    for (ptr = &str[1]; (ch = *ptr); ptr ++) {
        if (isupper(ch)) {
            upper_count ++;
        }

        len ++;
    }

    out = out_ptr = ecs_os_malloc_n(char, len + upper_count + 1);
    for (ptr = str; (ch = *ptr); ptr ++) {
        if (isupper(ch)) {
            if ((ptr != str) && (out_ptr[-1] != '_')) {
                out_ptr[0] = '_';
                out_ptr ++;
            }

            out_ptr[0] = (char)tolower(ch);
            out_ptr ++;
        } else {
            out_ptr[0] = ch;
            out_ptr ++;
        }
    }

    out_ptr[0] = '\0';

    return out;
}

char* flecs_load_from_file(
    const char *filename,
    ecs_size_t *size_out)
{
    FILE* file = ecs_os_fopen(filename, "rb");
    if (!file) {
        ecs_err("%s (%s)", ecs_os_strerror(errno), filename);
        return NULL;
    }

    int32_t size = 0;
    int32_t cap = 4096;
    char *content = ecs_os_malloc(cap + 1);
    size_t read;

    while ((read = ecs_os_fread(
        &content[size], 1, flecs_itosize(cap - size), file)))
    {
        size += flecs_uto(int32_t, read);
        if (size == cap) {
            cap *= 2;
            content = ecs_os_realloc(content, cap + 1);
        }
    }

    content[size] = '\0';
    ecs_os_fclose(file);
    if (size_out) {
        *size_out = size;
    }

    return content;
}

int flecs_save_to_file(
    const char *filename,
    const void *data,
    ecs_size_t size)
{
    FILE *file = ecs_os_fopen(filename, "wb");
    if (!file) {
        ecs_err("cannot open file '%s' for writing", filename);
        return -1;
    }

    bool written = !size || ecs_os_fwrite(data, (size_t)size, 1, file) == 1;
    ecs_os_fclose(file);
    if (!written) {
        ecs_err("failed to write file '%s'", filename);
        return -1;
    }

    return 0;
}

#define FLECS_ERRSTR_MAX (256)
static char flecs_errstr_bufs[6][FLECS_ERRSTR_MAX];

static const char* flecs_errstr_intern(
    int32_t buf,
    char *str)
{
    ecs_os_strncpy(flecs_errstr_bufs[buf], str, FLECS_ERRSTR_MAX - 1);
    ecs_os_free(str);
    return flecs_errstr_bufs[buf];
}

const char* flecs_errstr(
    char *str)
{
    return flecs_errstr_intern(0, str);
}

const char* flecs_errstr_1(
    char *str)
{
    return flecs_errstr_intern(1, str);
}

const char* flecs_errstr_2(
    char *str)
{
    return flecs_errstr_intern(2, str);
}

const char* flecs_errstr_3(
    char *str)
{
    return flecs_errstr_intern(3, str);
}

const char* flecs_errstr_4(
    char *str)
{
    return flecs_errstr_intern(4, str);
}

const char* flecs_errstr_5(
    char *str)
{
    return flecs_errstr_intern(5, str);
}

int32_t flecs_ctz64(
    uint64_t v)
{
#if defined(__clang__) || defined(__GNUC__)
    return (int32_t)__builtin_ctzll(v);
#elif defined(_MSC_VER) && (defined(_M_X64) || defined(_M_ARM64))
    unsigned long idx;
    _BitScanForward64(&idx, v);
    return (int32_t)idx;
#else
    int32_t count = 0;
    while ((v & 1u) == 0u) {
        v >>= 1;
        count ++;
    }
    return count;
#endif
}
