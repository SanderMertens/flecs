/**
 * @file addons/meta/rtt_lifecycle.c
 * @brief Runtime component lifecycle management.
 */

#include "flecs.h"
#include "type_support/type_support.h"

#ifdef FLECS_META

/* Stores all the information necessary to forward a hook call to a
 * struct member's type */
typedef struct ecs_rtt_call_data_t {
    const ecs_type_info_t *type_info;
    int32_t offset;
    int32_t count;
    int32_t run_size;
} ecs_rtt_call_data_t;

typedef struct ecs_rtt_struct_ctx_t {
    ecs_vec_t members;
    ecs_vec_t dtors;
} ecs_rtt_struct_ctx_t;

/* Generic copy assign hook */
static void flecs_rtt_default_copy(
    void *dst_ptr,
    const void *src_ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    ecs_os_memcpy(dst_ptr, src_ptr, count * type_info->size);
}

/* Generic move assign hook */
static void flecs_rtt_default_move(
    void *dst_ptr,
    void *src_ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    flecs_rtt_default_copy(dst_ptr, src_ptr, count, type_info);
}

typedef enum flecs_rtt_action_t {
    FlecsRttCtor,
    FlecsRttDtor,
    FlecsRttCopy,
    FlecsRttMove,
    FlecsRttCompare,
    FlecsRttEquals
} flecs_rtt_action_t;

static FLECS_ALWAYS_INLINE int flecs_rtt_struct_action(
    void *ptr,
    const void *src,
    int32_t count,
    const ecs_type_info_t *ti,
    flecs_rtt_action_t action)
{
    if (action >= FlecsRttCompare && ptr == src) {
        return 0;
    }

    ecs_rtt_struct_ctx_t *ctx = ti->hooks.lifecycle_ctx;
    ecs_vec_t *vec = action == FlecsRttDtor ? &ctx->dtors : &ctx->members;
    const ecs_rtt_call_data_t *members = ecs_vec_first(vec);
    int32_t i, j, member_count = ecs_vec_count(vec);
    for (j = 0; j < count; j ++) {
        for (i = 0; i < member_count; i ++) {
            const ecs_rtt_call_data_t *m = &members[i];
            const ecs_type_info_t *mt = m->type_info;
            void *dst = ECS_OFFSET(ptr, ti->size * j + m->offset);
            const void *from = src ? ECS_OFFSET(src, ti->size * j + m->offset) : NULL;
            if (action < FlecsRttCompare && m->run_size) {
                if (m->run_size > 0 && action == FlecsRttCtor) {
                    ecs_os_memset(dst, 0, m->run_size);
                } else if (action >= FlecsRttCopy && m->run_size > 0) {
                    ecs_os_memcpy(dst, from, m->run_size);
                }
                continue;
            }

            switch (action) {
            case FlecsRttCtor:
                (mt->hooks.ctor ? mt->hooks.ctor : flecs_default_ctor)(
                    dst, m->count, mt);
                break;
            case FlecsRttDtor:
                mt->hooks.dtor(dst, m->count, mt);
                break;
            case FlecsRttCopy:
                (mt->hooks.copy ? mt->hooks.copy : flecs_rtt_default_copy)(
                    dst, from, m->count, mt);
                break;
            case FlecsRttMove:
                (mt->hooks.move ? mt->hooks.move : flecs_rtt_default_move)(
                    dst, ECS_CONST_CAST(void*, from), m->count, mt);
                break;
            case FlecsRttCompare:
            case FlecsRttEquals:
                for (int32_t e = 0; e < m->count; e ++) {
                    const void *a = ECS_ELEM(dst, mt->size, e);
                    const void *b = ECS_ELEM(from, mt->size, e);
                    int result = action == FlecsRttEquals ?
                        !mt->hooks.equals(a, b, mt) : mt->hooks.cmp(a, b, mt);
                    if (result) {
                        return result;
                    }
                }
                break;
            }
        }
    }

    return 0;
}

static void flecs_rtt_struct_ctor(
    void *ptr,
    int32_t count,
    const ecs_type_info_t *ti)
{
    flecs_rtt_struct_action(ptr, NULL, count, ti, FlecsRttCtor);
}

static void flecs_rtt_struct_dtor(
    void *ptr,
    int32_t count,
    const ecs_type_info_t *ti)
{
    flecs_rtt_struct_action(ptr, NULL, count, ti, FlecsRttDtor);
}

static void flecs_rtt_struct_copy(
    void *ptr,
    const void *src,
    int32_t count,
    const ecs_type_info_t *ti)
{
    flecs_rtt_struct_action(ptr, src, count, ti, FlecsRttCopy);
}

static void flecs_rtt_struct_move(
    void *ptr,
    void *src,
    int32_t count,
    const ecs_type_info_t *ti)
{
    flecs_rtt_struct_action(ptr, src, count, ti, FlecsRttMove);
}

static int flecs_rtt_struct_cmp(
    const void *ptr,
    const void *src,
    const ecs_type_info_t *ti)
{
    return flecs_rtt_struct_action(
        ECS_CONST_CAST(void*, ptr), src, 1, ti, FlecsRttCompare);
}

static bool flecs_rtt_struct_equals(
    const void *ptr,
    const void *src,
    const ecs_type_info_t *ti)
{
    return !flecs_rtt_struct_action(
        ECS_CONST_CAST(void*, ptr), src, 1, ti, FlecsRttEquals);
}

void flecs_meta_lifecycle_ctx_free_nop(
    void *ctx)
{
    (void)ctx;
}

static void flecs_rtt_free_lifecycle_struct_ctx(
    void *ctx)
{
    if (!ctx) {
        return;
    }

    ecs_rtt_struct_ctx_t *data = ctx;
    ecs_vec_fini_t(NULL, &data->members, ecs_rtt_call_data_t);
    ecs_vec_fini_t(NULL, &data->dtors, ecs_rtt_call_data_t);
    ecs_os_free(ctx);
}

static ecs_rtt_struct_ctx_t* flecs_rtt_struct_members(
    ecs_world_t *world,
    const ecs_type_info_t *ti,
    const ecs_member_t *members,
    int32_t member_count,
    ecs_type_hooks_t *hooks)
{
    ecs_rtt_struct_ctx_t *result = ecs_os_malloc_t(ecs_rtt_struct_ctx_t);
    ecs_vec_init_t(NULL, &result->members, ecs_rtt_call_data_t, member_count);
    ecs_vec_init_t(NULL, &result->dtors, ecs_rtt_call_data_t, 0);
    ecs_type_hooks_t available = {
        .cmp = flecs_rtt_struct_cmp,
        .equals = flecs_rtt_struct_equals
    };
    ecs_rtt_call_data_t *data = NULL, *run = NULL;
    for (int32_t i = 0; i < member_count; i ++) {
        const ecs_member_t *member = &members[i];
        const ecs_type_info_t *mt = ecs_get_type_info(world, member->type);
        if (!mt || mt == ti) {
            continue;
        }

        int32_t count = member->count ? member->count : 1;
        bool plain = member->type >= ecs_id(ecs_bool_t) &&
            member->type <= ecs_id(ecs_id_t) && !mt->hooks.dtor &&
            !mt->hooks.copy && !mt->hooks.move &&
            (!mt->hooks.ctor || mt->hooks.ctor == flecs_default_ctor);
        run = plain && run && member->offset == run->offset + run->run_size
            ? run : NULL;
        if (run) run->run_size += count * mt->size;
        if (data && data->type_info == mt && !mt->hooks.dtor &&
            member->offset == data->offset + data->count * mt->size)
        {
            data->count += count;
            continue;
        }

        data = ecs_vec_append_t(NULL, &result->members, ecs_rtt_call_data_t);
        *data = (ecs_rtt_call_data_t){ mt, member->offset, count,
            run ? -1 : plain ? count * mt->size : 0 };
        run = run ? run : plain ? data : NULL;
        if (mt->hooks.dtor) {
            *ecs_vec_append_t(NULL, &result->dtors, ecs_rtt_call_data_t) = *data;
            available.dtor = flecs_rtt_struct_dtor;
        }

        if (mt->hooks.ctor && mt->hooks.ctor != flecs_default_ctor) {
            available.ctor = flecs_rtt_struct_ctor;
        }

        if (mt->hooks.copy) available.copy = flecs_rtt_struct_copy;
        if (mt->hooks.move) available.move = flecs_rtt_struct_move;
        available.flags |= flecs_hooks_illegal(mt, ECS_TYPE_HOOKS_ILLEGAL);
    }

    if (hooks) {
        ecs_flags32_t flags = available.flags;
        hooks->ctor = flags & ECS_TYPE_HOOK_CTOR_ILLEGAL ? NULL : available.ctor;
        hooks->dtor = flags & ECS_TYPE_HOOK_DTOR_ILLEGAL ? NULL : available.dtor;
        hooks->copy = flags & ECS_TYPE_HOOK_COPY_ILLEGAL ? NULL : available.copy;
        hooks->move = flags & ECS_TYPE_HOOK_MOVE_ILLEGAL ? NULL : available.move;
        hooks->cmp = flags & ECS_TYPE_HOOK_CMP_ILLEGAL ? NULL : available.cmp;
        hooks->equals = flags & ECS_TYPE_HOOK_EQUALS_ILLEGAL ? NULL : available.equals;
        hooks->flags = flags;
    }

    return result;
}

static void flecs_rtt_struct_hooks(
    ecs_world_t *world,
    const ecs_type_info_t *ti,
    const ecs_member_t *members,
    int32_t member_count,
    ecs_type_hooks_t *hooks)
{
    if (hooks->lifecycle_ctx_free) {
        hooks->lifecycle_ctx_free(hooks->lifecycle_ctx);
    }

    hooks->lifecycle_ctx = flecs_rtt_struct_members(
        world, ti, members, member_count, hooks);
    hooks->lifecycle_ctx_free = flecs_rtt_free_lifecycle_struct_ctx;
}

/*
 *
 * RTT vector support
 *
 */

/* Generic vector constructor. Makes sure the vector structure is initialized to
 * 0 elements */
static void flecs_rtt_vector_ctor(
    void *ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    const ecs_type_info_t *element_ti = type_info->hooks.lifecycle_ctx;
    int i;
    for (i = 0; i < count; i++) {
        ecs_vec_t *vec = ECS_ELEM(ptr, type_info->size, i);
        ecs_vec_init(NULL, vec, element_ti->size, 0);
    }
}

static FLECS_ALWAYS_INLINE void flecs_rtt_vector_clear(
    void *ptr,
    int32_t count,
    const ecs_type_info_t *type_info,
    bool release)
{
    const ecs_type_info_t *element_ti = type_info->hooks.lifecycle_ctx;
    int i;
    for (i = 0; i < count; i++) {
        ecs_vec_t *vec = ECS_ELEM(ptr, type_info->size, i);
        int32_t num_elements = ecs_vec_count(vec);
        if (element_ti->hooks.dtor && num_elements) {
            flecs_type_info_dtor(
                ecs_vec_first(vec), num_elements, element_ti);
        }

        if (release) {
            ecs_vec_fini(NULL, vec, element_ti->size);
        } else {
            ecs_vec_clear(vec);
        }
    }
}

static void flecs_rtt_vector_dtor(
    void *ptr,
    int32_t count,
    const ecs_type_info_t *ti)
{
    flecs_rtt_vector_clear(ptr, count, ti, true);
}

/* Generic vector move hook. */
static void flecs_rtt_vector_move(
    void *dst_ptr,
    void *src_ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    flecs_rtt_vector_dtor(dst_ptr, count, type_info);
    int i;
    for (i = 0; i < count; i++) {
        ecs_vec_t *src_vec = ECS_ELEM(src_ptr, type_info->size, i);
        ecs_vec_t *dst_vec = ECS_ELEM(dst_ptr, type_info->size, i);
        *dst_vec = *src_vec;
        src_vec->array = NULL;
        src_vec->count = 0;
        src_vec->size = 0;
    }
}

/* Generic vector copy hook. It makes a deep copy of vector contents */
static void flecs_rtt_vector_copy(
    void *dst_ptr,
    const void *src_ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    const ecs_type_info_t *ti = type_info->hooks.lifecycle_ctx;
    flecs_rtt_vector_clear(dst_ptr, count, type_info, false);
    for (int32_t i = 0; i < count; i ++) {
        const ecs_vec_t *src = ECS_ELEM(src_ptr, type_info->size, i);
        ecs_vec_t *dst = ECS_ELEM(dst_ptr, type_info->size, i);
        ecs_vec_init_if(dst, ti->size);
        int32_t src_count = ecs_vec_count(src);
        ecs_vec_set_count(NULL, dst, ti->size, src_count);
        if (!src_count) {
            continue;
        }

        flecs_type_info_copy_ctor(
            ecs_vec_first(dst), ecs_vec_first(src), src_count, ti);
    }
}

static FLECS_ALWAYS_INLINE int flecs_rtt_vector_compare(
    const void *a_ptr,
    const void *b_ptr,
    const ecs_type_info_t *type_info,
    bool equals)
{
    const ecs_type_info_t *ti = type_info->hooks.lifecycle_ctx;
    const void *a = ecs_vec_first(a_ptr), *b = ecs_vec_first(b_ptr);
    int32_t i, size = ti->size, count = ecs_vec_count(a_ptr);
    if (a_ptr == b_ptr || count != ecs_vec_count(b_ptr)) {
        return count - ecs_vec_count(b_ptr);
    }

    for (i = 0; i < count; i ++) {
        const void *x = ECS_ELEM(a, size, i), *y = ECS_ELEM(b, size, i);
        int result = equals ? !flecs_type_info_equals(x, y, ti)
            : flecs_type_info_cmp(x, y, ti);
        if (result) {
            return result;
        }
    }

    return 0;
}

/* Generic vector compare hook. */
static int flecs_rtt_vector_cmp(
    const void *a,
    const void *b,
    const ecs_type_info_t *ti)
{
    return flecs_rtt_vector_compare(a, b, ti, false);
}

/* Generic vector equals hook. */
static FLECS_NOINLINE bool flecs_rtt_vector_equals(
    const void *a,
    const void *b,
    const ecs_type_info_t *ti)
{
    return !flecs_rtt_vector_compare(a, b, ti, true);
}

#define FLECS_PRIMITIVE_EQUALS(T, SIZE) \
static bool flecs_equals_##SIZE( \
    const void *a_ptr, \
    const void *b_ptr, \
    const ecs_type_info_t *ti) \
{ \
    (void)ti; \
    return *(const T*)a_ptr == *(const T*)b_ptr; \
} \
static bool flecs_vector_equals_##SIZE( \
    const void *a_ptr, \
    const void *b_ptr, \
    const ecs_type_info_t *type_info) \
{ \
    int32_t i, count = ecs_vec_count(a_ptr); \
    if (!count || count != ecs_vec_count(b_ptr)) { \
        return count == ecs_vec_count(b_ptr); \
    } \
    ecs_type_info_t *ti = type_info->hooks.lifecycle_ctx; \
    if (a_ptr == b_ptr || ti->hooks.equals != flecs_equals_##SIZE) { \
        return flecs_rtt_vector_equals(a_ptr, b_ptr, type_info); \
    } \
    const T *a = ecs_vec_first(a_ptr), *b = ecs_vec_first(b_ptr); \
    ti->hooks.flags |= ECS_TYPE_HOOK_IN_USE; \
    for (i = 0; i < count && i < 8; i ++) { \
        if (a[i] != b[i]) return false; \
    } \
    return i == count || !ecs_os_memcmp(&a[i], &b[i], (count - i) * SIZE); \
}

FLECS_PRIMITIVE_EQUALS(uint8_t, 1)
FLECS_PRIMITIVE_EQUALS(uint16_t, 2)
FLECS_PRIMITIVE_EQUALS(uint32_t, 4)
FLECS_PRIMITIVE_EQUALS(uint64_t, 8)

#undef FLECS_PRIMITIVE_EQUALS

const ecs_equals_t flecs_primitive_equals[9][2] = {
    [1] = { flecs_equals_1, flecs_vector_equals_1 },
    [2] = { flecs_equals_2, flecs_vector_equals_2 },
    [4] = { flecs_equals_4, flecs_vector_equals_4 },
    [8] = { flecs_equals_8, flecs_vector_equals_8 }
};

static ecs_equals_t flecs_vector_equals_hook(
    const ecs_type_info_t *ti)
{
    const ecs_equals_t *eq = flecs_primitive_equals[
        ti->size <= 8 ? ti->size : 0];
    return eq[0] && eq[0] == ti->hooks.equals ? eq[1] : flecs_rtt_vector_equals;
}

static void flecs_rtt_map_dtor(
    void *ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    const ecs_type_info_t *element_ti = type_info->hooks.lifecycle_ctx;
    for (int i = 0; i < count; i++) {
        ecs_map_t *map = ECS_ELEM(ptr, type_info->size, i);
        flecs_meta_map_clear(map, element_ti, true);
        ecs_map_fini(map);
    }
}

static void flecs_rtt_map_move(
    void *dst_ptr,
    void *src_ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    flecs_rtt_map_dtor(dst_ptr, count, type_info);
    int i;
    for (i = 0; i < count; i++) {
        ecs_map_t *src_map = ECS_ELEM(src_ptr, type_info->size, i);
        ecs_map_t *dst_map = ECS_ELEM(dst_ptr, type_info->size, i);
        *dst_map = *src_map;
        ecs_os_zeromem(src_map);
    }
}

static void flecs_rtt_map_copy(
    void *dst_ptr,
    const void *src_ptr,
    int32_t count,
    const ecs_type_info_t *type_info)
{
    const ecs_type_info_t *value_ti = type_info->hooks.lifecycle_ctx;
    for (int i = 0; i < count; i++) {
        const ecs_map_t *src_map = ECS_ELEM(src_ptr, type_info->size, i);
        ecs_map_t *dst_map = ECS_ELEM(dst_ptr, type_info->size, i);
        flecs_meta_map_clear(dst_map, value_ti, false);
        ecs_map_init_if(dst_map, NULL);

        ecs_map_iter_t it = ecs_map_iter(src_map);
        while (ecs_map_next(&it)) {
            ecs_map_val_t *val = ecs_map_ensure(dst_map, ecs_map_key(&it));
            if (value_ti->size > ECS_SIZEOF(ecs_map_val_t)) {
                val[0] = (ecs_map_val_t)(uintptr_t)
                    ecs_os_calloc(value_ti->size);
            }

            void *dst_value = flecs_meta_map_elem_ptr(value_ti->size, val);
            const void *src_value = flecs_meta_map_elem_ptr(
                value_ti->size, &it.res[1]);
            flecs_type_info_copy_ctor(dst_value, src_value, 1, value_ti);
        }
    }
}

static int flecs_rtt_map_cmp(
    const void *a_ptr,
    const void *b_ptr,
    const ecs_type_info_t *type_info)
{
    if (a_ptr == b_ptr) {
        return 0;
    }

    const ecs_map_t *a = a_ptr, *b = b_ptr;
    int32_t count_diff = ecs_map_count(a) - ecs_map_count(b);
    if (count_diff) {
        return count_diff;
    }

    bool different_keys = false;
    ecs_map_key_t first_key = UINT64_MAX;
    ecs_map_iter_t it = ecs_map_iter(a);
    while (ecs_map_next(&it)) {
        ecs_map_key_t key = ecs_map_key(&it);
        if (key <= first_key && !ecs_map_get(b, key)) {
            first_key = key;
            different_keys = true;
        }
    }
    if (different_keys) {
        it = ecs_map_iter(b);
        while (ecs_map_next(&it)) {
            ecs_map_key_t key = ecs_map_key(&it);
            if (key < first_key && !ecs_map_get(a, key)) {
                return 1;
            }
        }
        return -1;
    }

    const ecs_type_info_t *ti = type_info->hooks.lifecycle_ctx;
    int result = 0;
    it = ecs_map_iter(a);
    while (ecs_map_next(&it)) {
        ecs_map_key_t key = ecs_map_key(&it);
        if (key <= first_key) {
            int cmp = flecs_type_info_cmp(
                flecs_meta_map_elem_ptr(ti->size, &it.res[1]),
                flecs_meta_map_elem_ptr(ti->size, ecs_map_get(b, key)), ti);
            if (cmp) {
                first_key = key;
                result = cmp;
            }
        }
    }
    return result;
}

static bool flecs_rtt_map_equals(
    const void *a_ptr,
    const void *b_ptr,
    const ecs_type_info_t *type_info)
{
    if (a_ptr == b_ptr) {
        return true;
    }

    const ecs_type_info_t *ti = type_info->hooks.lifecycle_ctx;
    const ecs_map_t *a = a_ptr, *b = b_ptr;
    bool result = ecs_map_count(a) == ecs_map_count(b);
    ecs_map_iter_t it = ecs_map_iter(a);
    while (result && ecs_map_next(&it)) {
        ecs_map_val_t *val = ecs_map_get(b, ecs_map_key(&it));
        result = val && flecs_type_info_equals(
            flecs_meta_map_elem_ptr(ti->size, &it.res[1]),
            flecs_meta_map_elem_ptr(ti->size, val), ti);
    }

    return result;
}

static void flecs_rtt_collection_hooks(
    ecs_world_t *world,
    ecs_entity_t component,
    ecs_entity_t element,
    bool map,
    ecs_type_hooks_t *hooks)
{
    const ecs_type_info_t *ti = ecs_is_valid(world, element)
        ? ecs_get_type_info(world, element) : NULL;
    if (!ti) {
        ecs_err("collection '%s' has invalid element type",
            ecs_get_name(world, component));
        return;
    }

    if (hooks->lifecycle_ctx_free) {
        hooks->lifecycle_ctx_free(hooks->lifecycle_ctx);
    }

    hooks->lifecycle_ctx = ECS_CONST_CAST(ecs_type_info_t*, ti);
    hooks->lifecycle_ctx_free = flecs_meta_lifecycle_ctx_free_nop;
    hooks->ctor = map ? flecs_default_ctor : flecs_rtt_vector_ctor;
    hooks->dtor = map ? flecs_rtt_map_dtor : flecs_rtt_vector_dtor;
    hooks->move = map ? flecs_rtt_map_move : flecs_rtt_vector_move;
    hooks->copy = map ? flecs_rtt_map_copy : flecs_rtt_vector_copy;
    hooks->cmp = !flecs_hooks_illegal(ti, ECS_TYPE_HOOK_CMP_ILLEGAL)
        ? (map ? flecs_rtt_map_cmp : flecs_rtt_vector_cmp) : NULL;
    hooks->equals = !flecs_hooks_illegal(ti, ECS_TYPE_HOOK_EQUALS_ILLEGAL)
        ? (map ? flecs_rtt_map_equals : flecs_vector_equals_hook(ti)) : NULL;
    hooks->flags = flecs_hooks_illegal(ti,
        ECS_TYPE_HOOK_CMP_ILLEGAL | ECS_TYPE_HOOK_EQUALS_ILLEGAL);
}

static int flecs_rtt_ensure_hook(
    ecs_world_t *world,
    ecs_entity_t type,
    bool equals);

static void flecs_rtt_set_hook(
    ecs_type_hooks_t *hooks,
    bool equals,
    ecs_cmp_t cmp,
    ecs_equals_t eq)
{
    hooks->equals = equals ? eq : hooks->equals;
    hooks->cmp = equals ? hooks->cmp : cmp;
    hooks->flags &= ECS_TYPE_HOOKS_ILLEGAL & ~(equals
        ? ECS_TYPE_HOOK_EQUALS_ILLEGAL : ECS_TYPE_HOOK_CMP_ILLEGAL);
}

static int flecs_rtt_gen_struct_hook(
    ecs_world_t *world,
    ecs_entity_t component,
    bool equals,
    const ecs_member_t *members,
    int32_t member_count)
{
    int i;

    for (i = 0; i < member_count; i++) {
        const ecs_member_t *m = &members[i];
        if (m->type == component) {
            continue;
        }

        if (flecs_rtt_ensure_hook(world, m->type, equals)) {
            return -1;
        }
    }

    const ecs_type_info_t *ti = ecs_get_type_info(world, component);
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);

    ecs_type_hooks_t hooks = ti->hooks;
    if (hooks.lifecycle_ctx_free != flecs_rtt_free_lifecycle_struct_ctx) {
        if (hooks.lifecycle_ctx) {
            return -1;
        }

        hooks.lifecycle_ctx = flecs_rtt_struct_members(
            world, ti, members, member_count, NULL);
        hooks.lifecycle_ctx_free = flecs_rtt_free_lifecycle_struct_ctx;
    }

    flecs_rtt_set_hook(&hooks, equals,
        flecs_rtt_struct_cmp, flecs_rtt_struct_equals);
    ecs_set_hooks_id(world, component, &hooks);
    return 0;
}

static int flecs_rtt_gen_collection_hook(
    ecs_world_t *world,
    ecs_entity_t component,
    ecs_entity_t element,
    bool equals,
    ecs_cmp_t cmp,
    ecs_equals_t eq)
{
    if (!element || element == component ||
        flecs_rtt_ensure_hook(world, element, equals))
    {
        return -1;
    }

    const ecs_type_info_t *element_ti = ecs_get_type_info(world, element);
    const ecs_type_info_t *ti = ecs_get_type_info(world, component);
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_type_hooks_t hooks = ti->hooks;
    if (hooks.lifecycle_ctx && hooks.lifecycle_ctx != element_ti) {
        return -1;
    }

    hooks.lifecycle_ctx = ECS_CONST_CAST(ecs_type_info_t*, element_ti);
    hooks.lifecycle_ctx_free = flecs_meta_lifecycle_ctx_free_nop;
    flecs_rtt_set_hook(&hooks, equals, cmp, eq);
    ecs_set_hooks_id(world, component, &hooks);
    return 0;
}

static int flecs_rtt_gen_underlying_hook(
    ecs_world_t *world,
    ecs_entity_t component,
    ecs_entity_t underlying,
    bool equals)
{
    if (!underlying || underlying == component ||
        flecs_rtt_ensure_hook(world, underlying, equals))
    {
        return -1;
    }

    const ecs_type_info_t *underlying_ti = ecs_get_type_info(
        world, underlying);
    const ecs_type_info_t *ti = ecs_get_type_info(world, component);
    ecs_assert(ti != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_type_hooks_t hooks = ti->hooks;
    flecs_rtt_set_hook(&hooks, equals,
        underlying_ti->hooks.cmp, underlying_ti->hooks.equals);
    ecs_set_hooks_id(world, component, &hooks);
    return 0;
}

static int flecs_rtt_ensure_hook(
    ecs_world_t *world,
    ecs_entity_t type,
    bool equals)
{
    const ecs_type_info_t *ti = ecs_get_type_info(world, type);
    if (!ti) {
        return -1;
    }

    if (!flecs_hooks_illegal(ti, equals
        ? ECS_TYPE_HOOK_EQUALS_ILLEGAL : ECS_TYPE_HOOK_CMP_ILLEGAL))
    {
        return 0;
    }

    const EcsType *type_ptr = ecs_get(world, type, EcsType);
    if (!type_ptr) {
        return -1;
    }

    switch (type_ptr->kind) {
    case EcsStructType: {
        const EcsStruct *st = ecs_get(world, type, EcsStruct);
        return st ? flecs_rtt_gen_struct_hook(world, type, equals,
            st->members.array, st->members.count) : -1;
    }
    case EcsArrayType: {
        const EcsArray *arr = ecs_get(world, type, EcsArray);
        if (!arr || arr->type == type) {
            return -1;
        }

        ecs_member_t member = { .type = arr->type, .count = arr->count };
        return flecs_rtt_gen_struct_hook(world, type, equals, &member, 1);
    }
    case EcsVectorType: {
        const EcsVector *v = ecs_get(world, type, EcsVector);
        return flecs_rtt_gen_collection_hook(world, type,
            v ? v->type : 0, equals, flecs_rtt_vector_cmp, flecs_rtt_vector_equals);
    }
    case EcsMapType: {
        const EcsMap *m = ecs_get(world, type, EcsMap);
        return flecs_rtt_gen_collection_hook(world, type,
            m ? m->type : 0, equals, flecs_rtt_map_cmp, flecs_rtt_map_equals);
    }
    case EcsEnumType: {
        const EcsEnum *e = ecs_get(world, type, EcsEnum);
        return flecs_rtt_gen_underlying_hook(world, type,
            e ? e->underlying_type : 0, equals);
    }
    case EcsBitmaskType:
        return flecs_rtt_gen_underlying_hook(world, type,
            ecs_id(ecs_u32_t), equals);
    case EcsPrimitiveType:
    case EcsOpaqueType:
    case EcsValueType:
        break;
    }

    return -1;
}

int ecs_set_rtt_compare(
    ecs_world_t *world,
    ecs_entity_t type)
{
    ecs_assert(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(type != 0, ECS_INVALID_PARAMETER, NULL);
    return flecs_rtt_ensure_hook(world, type, false);
}

int ecs_set_rtt_equals(
    ecs_world_t *world,
    ecs_entity_t type)
{
    ecs_assert(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_assert(type != 0, ECS_INVALID_PARAMETER, NULL);
    return flecs_rtt_ensure_hook(world, type, true);
}

void flecs_rtt_init_default_hooks(
    ecs_iter_t *it)
{
    ecs_world_t *world = it->world;
    EcsType *type_field = ecs_field(it, EcsType, 0);

    int i;
    for (i = 0; i < it->count; i++) {
        EcsType *type = &type_field[i];
        ecs_entity_t component = it->entities[i];
        ecs_type_info_t *ti = flecs_type_info_ensure(world, component);

        /* For existing types and types in use, only ensure that there is a 
         * constructor, to prevent crashing serializers on uninitialized 
         * values. */
        if (type->existing || flecs_component_in_use(world, component, ti)) {
            if (!ti->hooks.ctor) {
                ti->hooks.ctor = flecs_default_ctor;
                ti->hooks.flags |= ECS_TYPE_HOOK_CTOR;
            }
            continue;
        }

        /* If a component is defined from reflection data, configure appropriate
         * default hooks.
         * - For trivial types, at least set a default constructor so memory is
         *   zero-initialized.
         * - For struct types, configure a hook that in turn calls hooks of
         *   member types, if those member types have hooks defined themselves.
         * - For array types, configure a hook that in turn calls hooks for the
         *   underlying type, for each element in the array.
         * - For vector types, configure hooks to manage the vector structure
         *   itself, move the vector and deep-copy vector elements.
         */

        ecs_type_hooks_t hooks = ti->hooks;

        if (type->kind == EcsStructType) {
            const EcsStruct *st = ecs_get(world, component, EcsStruct);
            flecs_rtt_struct_hooks(
                world, ti, st->members.array, st->members.count, &hooks);
        } else if (type->kind == EcsArrayType) {
            const EcsArray *arr = ecs_get(world, component, EcsArray);
            ecs_member_t member = { .type = arr->type, .count = arr->count };
            flecs_rtt_struct_hooks(world, ti, &member, 1, &hooks);
        } else if (type->kind == EcsVectorType) {
            const EcsVector *vector = ecs_get(world, component, EcsVector);
            flecs_rtt_collection_hooks(world, component, vector->type, false, &hooks);
        } else if (type->kind == EcsMapType) {
            const EcsMap *map = ecs_get(world, component, EcsMap);
            flecs_rtt_collection_hooks(world, component, map->type, true, &hooks);
        } else if (type->kind == EcsValueType) {
            flecs_value_hooks(world, &hooks);
        }

        /* Make sure there is at least a default constructor. This ensures that
         * a new component value does not contain uninitialized memory, which
         * could cause serializers to crash when for example inspecting string
         * fields. */
        if(!hooks.ctor && !(hooks.flags & ECS_TYPE_HOOK_CTOR_ILLEGAL)) {
            hooks.ctor = flecs_default_ctor;
        }

        hooks.flags &= ECS_TYPE_HOOKS_ILLEGAL;
        ecs_set_hooks_id(world, component, &hooks);
    }
}

#endif
