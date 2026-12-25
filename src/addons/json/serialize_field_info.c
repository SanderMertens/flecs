/**
 * @file addons/json/serialize_field_info.c
 * @brief Serialize query field information to JSON.
 */

#include "json.h"

#ifdef FLECS_JSON

void flecs_json_serialize_field(
    const ecs_world_t *world,
    const ecs_query_t *q,
    int field,
    ecs_strbuf_t *buf,
    ecs_json_ser_ctx_t *ctx)
{
    flecs_json_object_push(buf);
    flecs_json_memberl(buf, "id");

    ecs_json_value_ser_ctx_t *value_ctx = flecs_json_value_ctx(ctx, field);
    if (q->ids[field]) {
        flecs_json_serialize_get_value_ctx(world, q->ids[field], value_ctx);
        flecs_json_id_member(buf, world, q->ids[field], true);

        const ecs_term_t *term = &q->terms[0];
        int t;
        for (t = 0; t < q->term_count; t ++) {
            if (q->terms[t].field_index == field) {
                term = &q->terms[t];
                break;
            }
        }

        if (term->oper != EcsNot) {
            if (term->oper == EcsOptional) {
                flecs_json_memberl(buf, "optional");
                flecs_json_bool(buf, true);
            }

            if (ECS_IS_PAIR(term->id)) {
                if ((term->first.id & EcsIsEntity) && ECS_TERM_REF_ID(&term->first)) {
                    if (ecs_has_id(world, ECS_TERM_REF_ID(&term->first), EcsExclusive)) {
                        flecs_json_memberl(buf, "exclusive");
                        flecs_json_bool(buf, true);
                    }
                }
            }

            if (term->inout != EcsInOutNone) {
                if (value_ctx->ti) {
                    ecs_entity_t type = value_ctx->ti->component;
                    flecs_json_memberl(buf, "type");
                    flecs_json_path_or_label(buf, world, type, false);

                    const char *symbol = ecs_get_symbol(world, type);
                    if (symbol) {
                        flecs_json_memberl(buf, "symbol");
                        flecs_json_string_escape_ctrl(buf, symbol);
                    }

                    if (value_ctx->ser) {
                        flecs_json_memberl(buf, "schema");
                        ecs_type_info_to_json_buf(world, type, buf);
                    }
                }

                flecs_json_accum_type_info(world, value_ctx->ti, ctx);
            }
        } else {
            flecs_json_memberl(buf, "not");
            flecs_json_bool(buf, true);
        }
    } else {
        ecs_strbuf_appendlit(buf, "0");
    }

    flecs_json_object_pop(buf);
}

#endif
