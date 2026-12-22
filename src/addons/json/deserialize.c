/**
 * @file addons/json/deserialize.c
 * @brief Deserialize JSON strings into entities and worlds.
 */

#include "../../private_api.h"
#include "json.h"
#include "../query_dsl/query_dsl.h"

#ifdef FLECS_JSON

typedef struct {
    ecs_allocator_t *a;
    ecs_vec_t ids;
    ecs_map_t anonymous_ids;
    ecs_map_t missing_reflection;
} ecs_from_json_ctx_t;

static void flecs_from_json_ctx_init(
    ecs_allocator_t *a,
    ecs_from_json_ctx_t *ctx)
{
    ctx->a = a;
    ecs_vec_init_t(a, &ctx->ids, ecs_id_t, 0);
    ecs_map_init(&ctx->anonymous_ids, a);
    ecs_map_init(&ctx->missing_reflection, a);
}

static void flecs_from_json_ctx_fini(
    ecs_from_json_ctx_t *ctx)
{
    ecs_vec_fini_t(ctx->a, &ctx->ids, ecs_id_t);
    ecs_map_fini(&ctx->anonymous_ids);
    ecs_map_fini(&ctx->missing_reflection);
}

static ecs_entity_t flecs_json_new_id(
    ecs_world_t *world,
    ecs_entity_t ser_id)
{
    /* Try to honor low id requirements */
    if (ser_id < FLECS_HI_COMPONENT_ID) {
        return ecs_new_low_id(world);
    } else {
        return ecs_new(world);
    }
}

static void flecs_json_missing_reflection(
    ecs_world_t *world,
    ecs_id_t id,
    const char *json,
    ecs_from_json_ctx_t *ctx,
    const ecs_from_json_desc_t *desc)
{
    if (!desc->strict || ecs_map_get(&ctx->missing_reflection, id)) {
        return;
    }

    /* Don't spam log when multiple values of a type can't be deserialized */
    ecs_map_ensure(&ctx->missing_reflection, id);

    char *id_str = ecs_id_str(world, id);
    ecs_parser_error(desc->name, desc->expr, json - desc->expr, 
        "missing reflection for '%s'", id_str);
    ecs_os_free(id_str);
}

static bool flecs_json_invalid(
    const ecs_from_json_desc_t *desc,
    const char *json,
    char *err)
{
    if (!err) {
        return false;
    }

    ecs_parser_error(desc->name, desc->expr, json - desc->expr, "%s", err);
    ecs_os_free(err);
    return true;
}

static ecs_entity_t flecs_json_lookup(
    ecs_world_t *world,
    ecs_entity_t parent,
    const char *name,
    const ecs_from_json_desc_t *desc)
{
    ecs_entity_t scope = 0;
    if (parent) {
        scope = ecs_set_scope(world, parent);
    }

    ecs_entity_t result = desc->lookup_action(world, name, desc->lookup_ctx);
    if (parent) {
        ecs_set_scope(world, scope);
    }

    if (!result) {
        ecs_parser_error(desc->name, desc->expr, 0,
            "failed to resolve entity '%s'", name);
    } else if (ecs_id_is_wildcard(result)) {
        ecs_parser_error(desc->name, desc->expr, 0,
            "cannot use wildcard '%s' as entity", name);
        return 0;
    }

    return result;
}

static ecs_entity_t flecs_json_lookup_id(
    ecs_world_t *world,
    ecs_entity_t id,
    const ecs_from_json_desc_t *desc)
{
    if (ecs_is_alive(world, id) && !ecs_get_name(world, id)) {
        return id;
    }

    char name[32];
    ecs_os_snprintf(name, 32, "#%u", (uint32_t)id);
    return flecs_json_lookup(world, 0, name, desc);
}

static ecs_entity_t flecs_json_ensure_entity(
    ecs_world_t *world,
    const char *name,
    void *ctx)
{
    ecs_entity_t e = 0;
    ecs_map_t *anonymous_ids = ctx;

    ecs_entity_t ser_id;
    if (flecs_name_to_id(name, ecs_os_strlen(name), &ser_id)) {
        if (!(uint32_t)ser_id ||
            (ser_id & ~(ECS_ENTITY_MASK | ECS_GENERATION_MASK)))
        {
            return 0;
        }

        ecs_entity_t *deser_id = ecs_map_get(anonymous_ids, ser_id);
        if (deser_id && deser_id[0]) {
            return deser_id[0];
        }

        if (!deser_id && (!ecs_exists(world, ser_id) ||
           (ecs_is_alive(world, ser_id) && !ecs_get_name(world, ser_id))))
        {
            e = ser_id;
            ecs_make_alive(world, e);
        } else {
            e = flecs_json_new_id(world, ser_id);
        }

        ecs_map_ensure(anonymous_ids, ser_id)[0] = e;
    } else {
        e = ecs_lookup_path_w_sep(world, 0, name, ".", NULL, false);
        if (e) {
            return e;
        }

        e = ecs_entity(world, { .name = name });
    }

    ecs_map_ensure(anonymous_ids, e);
    return e;
}

static void flecs_json_track_id(
    ecs_from_json_ctx_t *ctx,
    ecs_id_t id)
{
    if (id != ecs_pair_t(EcsIdentifier, EcsName) &&
        !(ECS_IS_PAIR(id) && ECS_PAIR_FIRST(id) == EcsChildOf))
    {
        ecs_vec_append_t(ctx->a, &ctx->ids, ecs_id_t)[0] = id;
    }
}

static bool flecs_json_has_id(
    const ecs_from_json_ctx_t *ctx,
    ecs_id_t id)
{
    if (!ecs_vec_count(&ctx->ids)) {
        return false;
    }

    return bsearch(&id, ecs_vec_first(&ctx->ids),
        flecs_itosize(ecs_vec_count(&ctx->ids)), sizeof(ecs_id_t),
        flecs_id_qsort_cmp) != NULL;
}

static const char* flecs_json_deser_ids(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t rel,
    const char *json,
    const ecs_from_json_desc_t *desc,
    ecs_from_json_ctx_t *ctx)
{
    char token[ECS_MAX_TOKEN_SIZE];
    ecs_json_token_t kind;
    const char *next = flecs_json_parse(json, &kind, token);
    bool array = kind == JsonArrayOpen;
    if (array) {
        json = next;
        next = flecs_json_parse(json, &kind, token);
        if (kind == JsonArrayClose) {
            return next;
        }
    } else if (!rel) {
        return flecs_json_expect(json, JsonArrayOpen, token, desc);
    }

    do {
        char *str = NULL;
        json = flecs_json_expect_string(json, token, &str, desc);
        if (!json) {
            return NULL;
        }

        ecs_entity_t target = flecs_json_lookup(world, 0, str, desc);
        if (str != token) ecs_os_free(str);
        if (!target) {
            return NULL;
        }

        ecs_id_t id = rel ? ecs_pair(rel, target) : target;
        if (flecs_json_invalid(desc, json,
            flecs_validate_add(world, e, id)))
        {
            return NULL;
        }

        ecs_add_id(world, e, id);
        flecs_json_track_id(ctx, id);
        if (!array) {
            return json;
        }

        next = flecs_json_parse(json, &kind, token);
        if (kind != JsonComma) {
            return flecs_json_expect(json, JsonArrayClose, token, desc);
        }

        json = next;
    } while (json);
    return NULL;
}

static const char* flecs_json_deser_pairs(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *json,
    const ecs_from_json_desc_t *desc,
    ecs_from_json_ctx_t *ctx)
{
    char token[ECS_MAX_TOKEN_SIZE];
    ecs_json_token_t kind;
    json = flecs_json_expect(json, JsonObjectOpen, token, desc);
    if (!json) {
        return NULL;
    }

    const char *next = flecs_json_parse(json, &kind, token);
    if (kind == JsonObjectClose) {
        return next;
    }

    json = flecs_json_expect_member(json, token, desc);
    while (json) {
        ecs_entity_t rel = flecs_json_lookup(world, 0, token, desc);
        if (!rel) {
            return NULL;
        }

        json = flecs_json_deser_ids(world, e, rel, json, desc, ctx);
        if (!json) {
            return NULL;
        }

        json = flecs_json_parse_next_member(json, token, &kind, desc);
        if (kind == JsonObjectClose) {
            return json;
        }
    }
    return NULL;
}

static const char* flecs_json_deser_components(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *json,
    const ecs_from_json_desc_t *desc,
    ecs_from_json_ctx_t *ctx)
{
    ecs_json_token_t token_kind;
    char token[ECS_MAX_TOKEN_SIZE];

    const char *expr = desc->expr, *lah;

    json = flecs_json_expect(json, JsonObjectOpen, token, desc);
    if (!json) {
        goto error;
    }

    lah = flecs_json_parse(json, &token_kind, token);
    if (token_kind == JsonObjectClose) {
        json = lah;
        goto end;
    }

    do {
        json = flecs_json_expect_member(json, token, desc);
        if (!json) {
            goto error;
        }

        ecs_id_t id = 0;

        if (token[0] != '(') {
            id = flecs_json_lookup(world, 0, token, desc);
            if (!id) {
                goto error;
            }
        } else {
            char token_buffer[ECS_MAX_TOKEN_SIZE * 2];
            ecs_term_t term = {0};
            if (!flecs_term_parse(world, NULL, token, token_buffer,
                ECS_SIZEOF(token_buffer), &term))
            {
                goto error;
            }

            ecs_assert(term.first.name != NULL, ECS_INTERNAL_ERROR, NULL);
            if (!term.second.name) {
                ecs_parser_error(desc->name, desc->expr, 0,
                    "expected name for pair target in '%s'", token);
                goto error;
            }

            ecs_entity_t rel = flecs_json_lookup(
                world, 0, term.first.name, desc);
            ecs_entity_t tgt = flecs_json_lookup(
                world, 0, term.second.name, desc);
            if (!rel || !tgt) {
                goto error;
            }

            id = ecs_pair(rel, tgt);
        }

        if (flecs_json_invalid(desc, json,
            flecs_validate_add(world, e, id)))
        {
            goto error;
        }

        lah = flecs_json_parse(json, &token_kind, token);
        if (token_kind == JsonNull) {
            ecs_add_id(world, e, id);
            json = lah;
        } else {
            const ecs_type_info_t *ti = ecs_get_type_info(world, id);
            bool skip = ECS_IS_PAIR(id) &&
                ECS_PAIR_FIRST(id) == ecs_id(EcsIdentifier) &&
                ECS_PAIR_SECOND(id) != EcsAlias;
            const char *next = NULL;
            if (ti && !skip && ti->hooks.on_replace) {
                /* Component can't be modified in place */
                const void *ptr = ecs_get_id(world, e, id);
                ecs_value_t v = ptr
                    ? ecs_value_init(world, ti->component, ptr)
                    : ecs_value_new(world, ti->component);
                next = ecs_ptr_from_json(world, v.type, v.ptr, json, desc);
                if (next) {
                    ecs_set_id(world, e, id, flecs_ito(size_t, ti->size),
                        v.ptr);
                }
                ecs_value_fini(world, &v);
            } else if (ti && !skip) {
                void *ptr = ecs_ensure_id(world, e, id, flecs_ito(size_t, ti->size));
                if (flecs_validate_set_value_checked(id)) {
                    ecs_value_t v = ecs_value_init(world, ti->component, ptr);
                    ecs_ptr_from_json(world, v.type, v.ptr, json, desc);
                    char *err = flecs_validate_set(world, e, id, v.ptr);
                    ecs_value_fini(world, &v);
                    if (flecs_json_invalid(desc, json, err)) {
                        goto error;
                    }
                }
                next = ecs_ptr_from_json(world, ti->component, ptr, json, desc);
                ecs_modified_id(world, e, id);
            }

            if (!next) {
                if (!skip) {
                    flecs_json_missing_reflection(world, id, json, ctx, desc);
                    if (desc->strict) {
                        goto error;
                    }
                }

                next = flecs_json_skip_value(json, token);
                if (!next) {
                    ecs_parser_error(desc->name, expr, json - expr,
                        "invalid json");
                    goto error;
                }

                if (!ti) {
                    ecs_add_id(world, e, id);
                }
            }

            json = next;
        }

        /* Don't add ids that have their own fields in serialized data. */
        flecs_json_track_id(ctx, id);

        json = flecs_json_parse(json, &token_kind, token);
        if (token_kind != JsonComma) {
            break;
        }
    } while (true);

    if (token_kind != JsonObjectClose) {
        ecs_parser_error(NULL, expr, json - expr, "expected }");
        goto error;
    }

end:
    return json;
error:
    return NULL;
}

static const char* flecs_entity_from_json(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *json,
    const ecs_from_json_desc_t *desc,
    ecs_from_json_ctx_t *ctx)
{
    ecs_json_token_t token_kind;
    char token[ECS_MAX_TOKEN_SIZE];
    const char *expr = desc->expr;
    static const char *fields[] = {
        "parent", "name", "id", "version", "has_alerts", "tags", "pairs", "components"
    };
    enum { Parent, Name, Id, Version, Alerts, Tags, Pairs, Components };
    ecs_entity_t parent = 0, serialized_id = 0;
    bool has_id = false, replace_table = false;
    int32_t previous = -1;
    ecs_vec_clear(&ctx->ids);
    json = flecs_json_expect(json, JsonObjectOpen, token, desc);
    if (!json) {
        goto error;
    }

    const char *next = flecs_json_parse(json, &token_kind, token);
    if (token_kind == JsonObjectClose) {
        json = next;
        goto end;
    }

    json = flecs_json_expect_member(json, token, desc);
    while (json) {
        int32_t field;
        for (field = previous + 1; field < 8; field ++) {
            if (!ecs_os_strcmp(token, fields[field])) {
                break;
            }
        }

        if (field == 8 ||
            (field == Version && previous != Id))
        {
            ecs_parser_error(desc->name, expr, json - expr,
                "unexpected entity member '%s'", token);
            goto error;
        }

        if (!e && has_id && field > Version) {
            e = flecs_json_lookup_id(world, serialized_id, desc);
        }

        if (!e && field > Version) {
            ecs_parser_error(desc->name, expr, json - expr, "failed to create entity");
            goto error;
        }

        switch (field) {
        case Parent:
        case Name: {
            char *str = NULL;
            json = flecs_json_expect_string(json, token, &str, desc);
            if (!json) goto error;
            if (field == Parent) {
                parent = flecs_json_lookup(world, 0, str, desc);
                if (!parent || (e && flecs_json_invalid(desc, json,
                    flecs_validate_add(world, e, ecs_childof(parent)))))
                {
                    if (str != token) ecs_os_free(str);
                    goto error;
                }

                if (e) ecs_add_pair(world, e, EcsChildOf, parent);
                ecs_vec_append_t(ctx->a, &ctx->ids, ecs_id_t)[0] = ecs_pair(EcsChildOf, parent);
            } else if (str[0] != '#') {
                if (!e) {
                    if (strchr(str, '.')) {
                        ecs_strbuf_t esc = ECS_STRBUF_INIT;
                        const char *ptr;
                        for (ptr = str; *ptr; ptr ++) {
                            if (*ptr == '.') {
                                ecs_strbuf_appendch(&esc, '\\');
                            }
                            ecs_strbuf_appendch(&esc, *ptr);
                        }
                        char *esc_str = ecs_strbuf_get(&esc);
                        e = flecs_json_lookup(world, parent, esc_str, desc);
                        ecs_os_free(esc_str);
                    } else {
                        e = flecs_json_lookup(world, parent, str, desc);
                    }
                } else {
                    if (flecs_json_invalid(desc, json,
                        flecs_validate_rename(world, e)))
                    {
                        if (str != token) ecs_os_free(str);
                        goto error;
                    }

                    ecs_set_name(world, e, str);
                }
                ecs_vec_append_t(ctx->a, &ctx->ids, ecs_id_t)[0] = ecs_pair_t(EcsIdentifier, EcsName);
            }

            if (str != token) ecs_os_free(str);
            break;
        }
        case Id:
        case Version:
            json = flecs_json_parse(json, &token_kind, token);
            if (!json) goto error;
            if (token_kind != JsonNumber && token_kind != JsonLargeInt) {
                ecs_parser_error(desc->name, expr, json - expr, "expected %s", fields[field]);
                goto error;
            }

            uint64_t id_value = strtoull(token, NULL, 10);
            if (token[0] == '-' ||
                id_value > (field == Version ? (ECS_GENERATION_MASK >> 32) : UINT32_MAX))
            {
                ecs_parser_error(desc->name, expr, json - expr,
                    "invalid value for %s", fields[field]);
                goto error;
            }

            serialized_id |= id_value << (field == Version ? 32 : 0);
            has_id = true;
            break;
        case Alerts:
            json = flecs_json_expect(json, JsonBoolean, token, desc);
            break;
        case Tags:
            json = flecs_json_deser_ids(world, e, 0, json, desc, ctx);
            break;
        case Pairs:
            json = flecs_json_deser_pairs(world, e, json, desc, ctx);
            break;
        case Components:
            json = flecs_json_deser_components(world, e, json, desc, ctx);
            replace_table = true;
            break;
        }
        if (!json) goto error;
        previous = field;
        json = flecs_json_parse_next_member(json, token, &token_kind, desc);
        if (!json) goto error;
        if (token_kind == JsonObjectClose) {
            break;
        }
    }
    if (!e && has_id) {
        e = flecs_json_lookup_id(world, serialized_id, desc);
    }

end:
    if (e) {
        int32_t count = ecs_vec_count(&ctx->ids);
        if (count > 1) {
            qsort(ecs_vec_first(&ctx->ids), flecs_itosize(count),
                sizeof(ecs_id_t), flecs_id_qsort_cmp);
        }

        ecs_record_t *r = flecs_entities_get(world, e);
        ecs_world_t *stage = ecs_get_stage(world, 0);
        flecs_commands_begin(world, world->stages[0]);
        if (replace_table && r && r->table) {
            const ecs_type_t *type = &r->table->type;
            for (int32_t i = 0; i < type->count; i ++) {
                ecs_id_t id = type->array[i];
                if (!flecs_json_has_id(ctx, id)) {
                    if (flecs_json_invalid(desc, expr,
                        flecs_validate_remove(world, e, id)))
                    {
                        json = NULL;
                        break;
                    }
                    ecs_remove_id(stage, e, id);
                }
            }
        }

        if (r && (r->row & EcsEntityHasDontFragment)) {
            ecs_component_record_t *cr = world->cr_non_fragmenting_head;
            for (; cr; cr = cr->non_fragmenting.next) {
                if (cr->sparse && !ecs_id_is_wildcard(cr->id) &&
                    flecs_sparse_has(cr->sparse, e) &&
                    !flecs_json_has_id(ctx, cr->id))
                {
                    ecs_remove_id(stage, e, cr->id);
                }
            }
        }

        flecs_commands_end(world, world->stages[0]);
    }

    return json;
error:
    return NULL;
}

const char* ecs_entity_from_json(
    ecs_world_t *world,
    ecs_entity_t e,
    const char *json,
    const ecs_from_json_desc_t *desc_arg)
{
    ecs_assert(!ecs_is_stage(world), ECS_INVALID_OPERATION, 
        "cannot deserialize while world is deferred");

    ecs_from_json_desc_t desc = {0};
    if (desc_arg) {
        desc = *desc_arg;
    }

    if (!desc.expr) {
        desc.expr = json;
    }

    ecs_allocator_t *a = &world->allocator;
    ecs_from_json_ctx_t ctx;
    flecs_from_json_ctx_init(a, &ctx);

    if (!desc.lookup_action) {
        desc.lookup_action = flecs_json_ensure_entity;
        desc.lookup_ctx = &ctx.anonymous_ids;
    }

    json = flecs_entity_from_json(world, e, json, &desc, &ctx);

    flecs_from_json_ctx_fini(&ctx);
    return json;
}

const char* ecs_world_from_json(
    ecs_world_t *world,
    const char *json,
    const ecs_from_json_desc_t *desc_arg)
{
    ecs_json_token_t token_kind;
    char token[ECS_MAX_TOKEN_SIZE];

    ecs_from_json_desc_t desc = {0};
    if (desc_arg) {
        desc = *desc_arg;
    }

    if (!desc.expr) {
        desc.expr = json;
    }

    ecs_allocator_t *a = &world->allocator;
    ecs_from_json_ctx_t ctx;
    flecs_from_json_ctx_init(a, &ctx);

    const char *expr = desc.expr, *lah;

    if (!desc.lookup_action) {
        desc.lookup_action = flecs_json_ensure_entity;
        desc.lookup_ctx = &ctx.anonymous_ids;
    }

    json = flecs_json_expect(json, JsonObjectOpen, token, &desc);
    if (!json) {
        goto error;
    }

    json = flecs_json_expect_member_name(json, token, "results", &desc);
    if (!json) {
        goto error;
    }

    json = flecs_json_expect(json, JsonArrayOpen, token, &desc);
    if (!json) {
        goto error;
    }

    lah = flecs_json_parse(json, &token_kind, token);
    if (token_kind == JsonArrayClose) {
        json = lah;
        goto end;
    }

    do {
        json = flecs_entity_from_json(world, 0, json, &desc, &ctx);
        if (!json) {
            goto error;
        }

        json = flecs_json_parse(json, &token_kind, token);
        if (token_kind != JsonComma) {
            if (token_kind != JsonArrayClose) {
                ecs_parser_error(NULL, expr, json - expr, "expected ']'");
                goto error;
            }

            break;
        }
    } while (true);

end:
    json = flecs_json_expect(json, JsonObjectClose, token, &desc);

    flecs_from_json_ctx_fini(&ctx);
    return json;
error:
    flecs_from_json_ctx_fini(&ctx);
    return NULL;
}

const char* ecs_world_from_json_file(
    ecs_world_t *world,
    const char *filename,
    const ecs_from_json_desc_t *desc)
{
    char *json = flecs_load_from_file(filename, NULL);
    if (!json) {
        ecs_err("file not found: %s", filename);
        return NULL;
    }

    const char *result = ecs_world_from_json(world, json, desc);
    ecs_os_free(json);
    return result;
}

#endif
