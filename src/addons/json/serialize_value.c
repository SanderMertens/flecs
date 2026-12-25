/**
 * @file addons/json/serialize_value.c
 * @brief Serialize value to JSON.
 */

#include "json.h"
#include "../meta/meta.h"

#ifdef FLECS_JSON

static FLECS_NOINLINE int flecs_json_ser_repeated_value(
    const ecs_world_t *world,
    ecs_json_value_ser_ctx_t *ctx,
    const void *ptr,
    ecs_strbuf_t *buf)
{
    if (ctx->ptr == ptr || (ctx->ptr && !ctx->ti->hooks.copy &&
        !ecs_os_memcmp(ctx->ptr, ptr, ctx->ti->size)))
    {
        ctx->misses = 0;
        flecs_strbuf_append_copy(buf, ctx->start, ctx->len);
        return 0;
    }

    ctx->misses += ctx->ptr != NULL;
    ctx->ptr = ptr;
    ctx->start = ecs_strbuf_written(buf);
    int result = flecs_meta_serialize(
        world, &ctx->ser->ops, ptr, buf, EcsMetaJson);
    ctx->len = ecs_strbuf_written(buf) - ctx->start;
    return result;
}

int flecs_json_ser_ctx_value(
    const ecs_world_t *world,
    ecs_json_value_ser_ctx_t *ctx,
    const void *ptr,
    ecs_strbuf_t *buf,
    bool repeat)
{
    return !repeat || ctx->misses > 3
        ? flecs_meta_serialize(world, &ctx->ser->ops, ptr, buf, EcsMetaJson)
        : flecs_json_ser_repeated_value(world, ctx, ptr, buf);
}

int ecs_array_to_json_buf(
    const ecs_world_t *world,
    ecs_entity_t type,
    const void *ptr,
    int32_t count,
    ecs_strbuf_t *buf)
{
    ecs_assert(type != 0, ECS_INVALID_PARAMETER, NULL);
    
    const EcsComponent *comp = ecs_get(world, type, EcsComponent);
    const EcsTypeSerializer *ser = comp ?
        ecs_get(world, type, EcsTypeSerializer) : NULL;
    if (!comp || !ser) {
        char *path = ecs_get_path(world, type);
        ecs_err("cannot serialize to JSON, '%s' %s", path,
            !comp ? "is not a component" : "has no reflection data");
        ecs_os_free(path);
        return -1;
    }

    if (!count) {
        return flecs_meta_serialize(world, &ser->ops, ptr, buf, EcsMetaJson);
    }

    flecs_json_array_push(buf);

    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_strbuf_list_next(buf);
        if (flecs_meta_serialize(world, &ser->ops,
            ECS_ELEM(ptr, comp->size, i), buf, EcsMetaJson))
        {
            return -1;
        }
    }

    flecs_json_array_pop(buf);

    return 0;
}

char* ecs_array_to_json(
    const ecs_world_t *world, 
    ecs_entity_t type, 
    const void* ptr,
    int32_t count)
{
    ecs_strbuf_t mem, *buf = flecs_strbuf_init(&mem);
    return flecs_strbuf_finish(buf,
        ecs_array_to_json_buf(world, type, ptr, count, buf));
}

int ecs_ptr_to_json_buf(
    const ecs_world_t *world,
    ecs_entity_t type,
    const void *ptr,
    ecs_strbuf_t *buf)
{
    return ecs_array_to_json_buf(world, type, ptr, 0, buf);
}

char* ecs_ptr_to_json(
    const ecs_world_t *world, 
    ecs_entity_t type, 
    const void* ptr)
{
    return ecs_array_to_json(world, type, ptr, 0);
}

#endif
