/**
 * @file addons/json/serialize_iter_result_table.c
 * @brief Serialize all components of matched entity.
 */

#include "json.h"

#ifdef FLECS_JSON

typedef struct flecs_json_type_iter_t {
    const ecs_world_t *world;
    const ecs_table_t *table;
    const ecs_iter_to_json_desc_t *desc;
    ecs_entity_t entity;
    bool inherited;
    int32_t index;
    int32_t column;
    ecs_dont_fragment_iter_t dont_fragment;
} flecs_json_type_iter_t;

static ecs_component_record_t* flecs_json_type_next(
    flecs_json_type_iter_t *it,
    int kind)
{
    const ecs_table_t *table = it->table;
    for (;;) {
        ecs_component_record_t *cr;
        if (it->index < table->type.count) {
            int32_t index = it->index ++;
            cr = table->_->records[index].hdr.cr;
            it->column = table->column_map ? table->column_map[index] : -1;
        } else {
            if (it->index == table->type.count) {
                it->index ++;
                ecs_record_t *r = it->entity ?
                    flecs_entities_get(it->world, it->entity) : NULL;
                if (r && (r->row & EcsEntityHasDontFragment)) {
                    it->dont_fragment = (ecs_dont_fragment_iter_t)
                        ECS_DONT_FRAGMENT_ITER(it->world);
                }
            }

            it->column = -1;
            cr = flecs_dont_fragment_next(
                it->world, it->entity, &it->dont_fragment);
            if (!cr) {
                return NULL;
            }
        }

        ecs_id_t id = cr->id;
        bool data = it->column != -1 ||
            ((cr->flags & EcsIdSparse) && cr->type_info);
        if ((data ? 2 : ECS_IS_PAIR(id) ? 1 : 0) != kind ||
            (it->inherited && !(cr->flags & EcsIdOnInstantiateInherit)))
        {
            continue;
        }

        if ((!it->desc || !it->desc->serialize_builtin) && ECS_IS_PAIR(id) &&
            (ECS_PAIR_FIRST(id) == EcsChildOf ||
             id == ecs_pair_t(EcsIdentifier, EcsName)))
        {
            continue;
        }

        if (kind == 2 && it->desc && it->desc->component_filter &&
            !it->desc->component_filter(it->world, id))
        {
            continue;
        }

        return cr;
    }
}

static void flecs_json_serialize_table_tags(
    const ecs_world_t *world,
    const ecs_table_t *table,
    const ecs_table_t *src_table,
    ecs_entity_t entity,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx)
{
    flecs_json_type_iter_t it = {
        .world = world,
        .table = table,
        .desc = desc,
        .entity = entity,
        .inherited = src_table != NULL
    };
    ecs_component_record_t *cr = flecs_json_type_next(&it, 0);
    if (!cr) {
        return;
    }

    flecs_json_memberl(buf, "tags");
    flecs_json_array_push(buf);
    do {
        flecs_json_next(buf);
        flecs_json_label(buf, world, cr->id, desc, ser_ctx, NULL);
    } while ((cr = flecs_json_type_next(&it, 0)));
    flecs_json_array_pop(buf);
}

static void flecs_json_serialize_table_pairs(
    const ecs_world_t *world,
    const ecs_table_t *table,
    const ecs_table_t *src_table,
    ecs_entity_t entity,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx)
{
    flecs_json_type_iter_t it = {
        .world = world,
        .table = table,
        .desc = desc,
        .entity = entity,
        .inherited = src_table != NULL
    };
    ecs_component_record_t *cr = flecs_json_type_next(&it, 1);
    int32_t count = 0;
    ecs_id_t prev = 0;
    bool same_first = false;
    while (cr) {
        ecs_id_t id = cr->id;
        int32_t index = it.index - 1;
        cr = flecs_json_type_next(&it, 1);
        ecs_id_t next = cr ? cr->id : 0;
        if (index < table->type.count) {
            prev = index ? table->type.array[index - 1] : 0;
            next = index + 1 < table->type.count ?
                table->type.array[index + 1] : 0;
        }

        if (!count ++) {
            flecs_json_memberl(buf, "pairs");
            flecs_json_object_push(buf);
        }

        if (same_first && ECS_PAIR_FIRST(prev) != ECS_PAIR_FIRST(id)) {
            flecs_json_array_pop(buf);
            same_first = false;
        }

        if (!same_first) {
            ecs_entity_t first = flecs_entities_get_alive(
                world, ECS_PAIR_FIRST(id));
            flecs_json_next(buf);
            flecs_json_label(buf, world, first, desc, ser_ctx, NULL);
            ecs_strbuf_appendch(buf, ':');
            if (ECS_PAIR_FIRST(next) == ECS_PAIR_FIRST(id)) {
                flecs_json_array_push(buf);
                same_first = true;
            }
        }

        if (same_first) {
            flecs_json_next(buf);
        }

        if (ECS_IS_VALUE_PAIR(id)) {
            ecs_strbuf_appendlit(buf, "\"@");
            ecs_strbuf_appendint(buf, ECS_PAIR_SECOND(id));
            ecs_strbuf_appendch(buf, '"');
        } else {
            ecs_entity_t second = flecs_entities_get_alive(
                world, ECS_PAIR_SECOND(id));
            flecs_json_label(buf, world, second, desc, ser_ctx, NULL);
        }

        if (index < table->type.count && it.index > table->type.count &&
            same_first)
        {
            flecs_json_array_pop(buf);
            same_first = false;
        }

        prev = id;
    }
    if (same_first) {
        flecs_json_array_pop(buf);
    }

    if (count) {
        flecs_json_object_pop(buf);
    }
}

static int flecs_json_serialize_component_value(
    const ecs_world_t *world,
    ecs_id_t id,
    void *ptr,
    const ecs_type_info_t *ti,
    ecs_strbuf_t *buf,
    ecs_json_ser_ctx_t *ser_ctx,
    const ecs_iter_to_json_desc_t *desc,
    int32_t index)
{
    flecs_json_accum_type_info(world, ti->component, ser_ctx);
    if (!index) {
        flecs_json_memberl(buf, "components");
        flecs_json_object_push(buf);
    }

    ecs_json_value_ser_ctx_t *value_ctx = flecs_json_value_ctx(
        ser_ctx, ser_ctx->cached ? index % FLECS_TERM_COUNT_MAX : 0);
    if (value_ctx->type != ti->component) {
        *value_ctx = (ecs_json_value_ser_ctx_t){ .type = ti->component,
            .ser = ecs_get(world, ti->component, EcsTypeSerializer) };
    }

    ecs_strbuf_list_next(buf);
    flecs_json_label(buf, world, id, desc, ser_ctx, &value_ctx->label);
    ecs_strbuf_appendch(buf, ':');

    if (value_ctx->ser && (!desc || desc->serialize_values)) {
        if (flecs_json_ser_type(world, &value_ctx->ser->ops, ptr, buf) != 0) {
            return -1;
        }
    } else {
        ecs_strbuf_appendlit(buf, "null");
    }

    return 0;
}

static int flecs_json_serialize_table_components(
    const ecs_world_t *world,
    ecs_table_t *table,
    const ecs_table_t *src_table,
    ecs_entity_t entity,
    ecs_strbuf_t *buf,
    ecs_json_ser_ctx_t *ser_ctx,
    const ecs_iter_to_json_desc_t *desc,
    int32_t row)
{
    int32_t component_count = 0;
    flecs_json_type_iter_t it = {
        .world = world,
        .table = table,
        .desc = desc,
        .entity = entity,
        .inherited = src_table != NULL
    };
    ecs_component_record_t *cr;
    while ((cr = flecs_json_type_next(&it, 2))) {
        const ecs_type_info_t *ti = cr->type_info;
        void *ptr;
        if (it.column != -1) {
            ptr = ECS_ELEM(table->data.columns[it.column].data, ti->size, row);
        } else {
            ecs_entity_t e = it.index <= table->type.count ?
                ecs_table_entities(table)[row] : entity;
            ptr = flecs_sparse_get(cr->sparse, ti->size, e);
        }

        if (!ptr) {
            continue;
        }

        if (flecs_json_serialize_component_value(world, cr->id, ptr, ti, buf,
            ser_ctx, desc, component_count ++))
        {
            return -1;
        }
    }
    if (component_count) {
        flecs_json_object_pop(buf);
    }

    return 0;
}

static int flecs_json_serialize_table_inherited_type(
    const ecs_world_t *world,
    ecs_table_t *table,
    ecs_strbuf_t *buf,
    ecs_json_ser_ctx_t *ser_ctx,
    const ecs_iter_to_json_desc_t *desc)
{
    if (!(table->flags & EcsTableHasIsA)) {
        return 0;
    }

    const ecs_table_record_t *tr = flecs_component_get_table(
        world->cr_isa_wildcard, table);
    ecs_assert(tr != NULL, ECS_INTERNAL_ERROR, NULL); /* Table has IsA flag */

    int32_t i, start = tr->index, end = start + tr->count;
    for (i = start; i < end; i ++) {
        ecs_entity_t base = ecs_pair_second(world, table->type.array[i]);
        ecs_record_t *base_record = flecs_entities_get(world, base);
        if (!base_record || !base_record->table) {
            continue;
        }

        ecs_table_t *base_table = base_record->table;
        if (flecs_json_serialize_table_inherited_type(
            world, base_table, buf, ser_ctx, desc))
        {
            return -1;
        }

        flecs_json_next(buf);
        flecs_json_id_str(buf, world, base);
        ecs_strbuf_appendch(buf, ':');
        flecs_json_object_push(buf);

        flecs_json_serialize_table_tags(
            world, base_table, table, base, buf, desc, ser_ctx);

        flecs_json_serialize_table_pairs(
            world, base_table, table, base, buf, desc, ser_ctx);

        if (flecs_json_serialize_table_components(
            world, base_table, table, base, buf, ser_ctx, desc,
                ECS_RECORD_TO_ROW(base_record->row)))
        {
            return -1;
        }

        flecs_json_object_pop(buf);
    }

    return 0;
}

int flecs_json_serialize_iter_result_table(
    const ecs_world_t *world,
    const ecs_iter_t *it,
    ecs_strbuf_t *buf,
    const ecs_iter_to_json_desc_t *desc,
    ecs_json_ser_ctx_t *ser_ctx,
    int32_t count,
    bool has_this,
    const ecs_json_this_data_t *this_data)
{
    ecs_table_t *table = it->table;
    if (!table || !count) {
        return 0;
    }

    const ecs_entity_t *entities = ecs_table_entities(table);
    int32_t i, shared = 0, shared_len = 0, end = it->offset + count;
    for (i = it->offset; i < end; i ++) {
        ecs_entity_t e = entities[i];

        if (has_this) {
            if (!flecs_json_serialize_iter_this(it,
                this_data, i - it->offset, buf, desc, ser_ctx))
            {
                continue;
            }
        } else {
            flecs_json_next(buf);
            flecs_json_object_push(buf);
        }

        bool is_shared = !(flecs_entities_get(world, e)->row &
            EcsEntityHasDontFragment);
        if (is_shared && shared_len) {
            flecs_strbuf_append_copy(buf, shared, shared_len);
            buf->list_stack[buf->list_sp].count += shared_len;
        } else {
            int32_t start = buf->length;
            flecs_json_serialize_table_tags(
                world, table, NULL, e, buf, desc, ser_ctx);
            flecs_json_serialize_table_pairs(
                world, table, NULL, e, buf, desc, ser_ctx);
            flecs_json_serialize_vars(world, it, buf, desc);
            if (desc->serialize_inherited && (table->flags & EcsTableHasIsA)) {
                flecs_json_memberl(buf, "inherited");
                flecs_json_object_push(buf);
                if (flecs_json_serialize_table_inherited_type(
                    world, table, buf, ser_ctx, desc))
                {
                    return -1;
                }

                flecs_json_object_pop(buf);
            }

            if (is_shared) {
                shared = start;
                shared_len = buf->length - start;
            }
        }

        if (flecs_json_serialize_table_components(
            world, table, NULL, e, buf, ser_ctx, desc, i))
        {
            return -1;
        }

        if (desc->serialize_matches) {
            flecs_json_serialize_matches(
                world, buf, it->entities[i - it->offset]);
        }

        if (desc->serialize_refs) {
            flecs_json_serialize_refs(world, buf, it->entities[i - it->offset],
                desc->serialize_refs);
        }

        if (desc->serialize_alerts) {
            flecs_json_serialize_alerts(world, buf,
                it->entities[i - it->offset]);
        }

        flecs_json_object_pop(buf);
    }

    return 0;
}

#endif
