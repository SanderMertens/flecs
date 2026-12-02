/**
 * @file addons/meta/meta.c
 * @brief Meta addon.
 */

#include "meta.h"
#include "type_support/type_support.h"

#ifdef FLECS_META

ecs_entity_t FlecsMeta = 0;

void flecs_type_serializer_dtor(
    EcsTypeSerializer *ptr) 
{
    int32_t i, count = ecs_vec_count(&ptr->ops);
    ecs_meta_op_t *ops = ecs_vec_first(&ptr->ops);
    
    for (i = 0; i < count; i ++) {
        ecs_meta_op_t *op = &ops[i];
        ecs_os_free(ECS_CONST_CAST(char*, op->name));
        if (op->kind == EcsOpPushStruct) {
            if (op->is.members) {
                flecs_name_index_free(op->is.members);
            }
        }
    }

    ecs_vec_fini_t(NULL, &ptr->ops, ecs_meta_op_t);
}

static ECS_COPY(EcsTypeSerializer, dst, src, {
    flecs_type_serializer_dtor(dst);

    dst->ops = ecs_vec_copy_t(NULL, &src->ops, ecs_meta_op_t);

    int32_t o, count = ecs_vec_count(&dst->ops);
    ecs_meta_op_t *ops = ecs_vec_first_t(&dst->ops, ecs_meta_op_t);
    
    for (o = 0; o < count; o ++) {
        ecs_meta_op_t *op = &ops[o];
        if (op->name) {
            op->name = ecs_os_strdup(op->name);
        }
    }

    for (o = 0; o < count; o ++) {
        ecs_meta_op_t *op = &ops[o];
        if (op->kind == EcsOpPushStruct) {
            if (op->is.members) {
                op->is.members = flecs_name_index_copy(op->is.members);

                /* Repoint the name index keys to the copied name strings, as
                 * the index doesn't own its keys. The index maps member names
                 * to the offset of the member op relative to the op after the
                 * push op. */
                flecs_hashmap_iter_t it = flecs_hashmap_iter(op->is.members);
                ecs_hashed_string_t *key;
                uint64_t *op_index;
                while ((op_index = flecs_hashmap_next_w_key(
                    &it, ecs_hashed_string_t, &key, uint64_t)))
                {
                    ecs_meta_op_t *mbr_op = &ops[o + 1 + flecs_uto(
                        int32_t, *op_index)];
                    key->value = ECS_CONST_CAST(char*, mbr_op->name);
                }
            }
        }
    }
})

static ECS_MOVE(EcsTypeSerializer, dst, src, {
    flecs_type_serializer_dtor(dst);
    dst->ops = src->ops;
    src->ops = (ecs_vec_t){0};
})

static ECS_DTOR(EcsTypeSerializer, ptr, {
    flecs_type_serializer_dtor(ptr);
})

static const char* flecs_type_kind_str(
    ecs_type_kind_t kind)
{
    switch(kind) {
    case EcsPrimitiveType: return "Primitive";
    case EcsBitmaskType: return "Bitmask";
    case EcsEnumType: return "Enum";
    case EcsStructType: return "Struct";
    case EcsArrayType: return "Array";
    case EcsVectorType: return "Vector";
    case EcsMapType: return "Map";
    case EcsValueType: return "Value";
    case EcsOpaqueType: return "Opaque";
    default: return "unknown";
    }
}


#ifdef FLECS_DEBUG
static bool flecs_meta_detect_cycles_w_stack(
    ecs_world_t *world,
    ecs_entity_t type,
    ecs_entity_t target,
    ecs_vec_t *visited)
{
    if (!type) {
        return false;
    }

    if (type == target) {
        return true;
    }

    ecs_entity_t *visited_types = ecs_vec_first_t(visited, ecs_entity_t);
    int32_t i, count = ecs_vec_count(visited);
    for (i = 0; i < count; i ++) {
        if (visited_types[i] == type) {
            return false;
        }
    }

    ecs_vec_append_t(NULL, visited, ecs_entity_t)[0] = type;

    const EcsStruct *struct_info = ecs_get(world, type, EcsStruct);
    if (struct_info) {
        ecs_member_t *members = ecs_vec_first_t(&struct_info->members, ecs_member_t);
        count = ecs_vec_count(&struct_info->members);
        for (i = 0; i < count; i ++) {
            if (flecs_meta_detect_cycles_w_stack(
                world, members[i].type, target, visited))
            {
                return true;
            }
        }
    }

    const EcsArray *array_info = ecs_get(world, type, EcsArray);
    if (array_info) {
        if (flecs_meta_detect_cycles_w_stack(
            world, array_info->type, target, visited))
        {
            return true;
        }
    }

    return false;
}
#endif

void flecs_meta_detect_cycles(
    ecs_world_t *world,
    ecs_entity_t type,
    ecs_entity_t target)
{
    (void)world;
    (void)type;
    (void)target;
#ifdef FLECS_DEBUG
    ecs_vec_t visited;
    ecs_vec_init_t(NULL, &visited, ecs_entity_t, 0);
    bool cycles_detected = flecs_meta_detect_cycles_w_stack(
        world, type, target, &visited);
    ecs_vec_fini_t(NULL, &visited, ecs_entity_t);

    ecs_assert(
        !cycles_detected,
        ECS_CYCLE_DETECTED,
        "cyclic type definition: '%s' depends on '%s'",
        flecs_errstr(ecs_get_path(world, target)),
        flecs_errstr_1(ecs_get_path(world, type)));
#endif
}

int flecs_init_type(
    ecs_world_t *world,
    ecs_entity_t type,
    ecs_type_kind_t kind,
    ecs_size_t size,
    ecs_size_t alignment)
{
    ecs_world_t *stage = world;
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    ecs_assert(world != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(type != 0, ECS_INTERNAL_ERROR, NULL);

#ifdef FLECS_DEBUG
    {
        const ecs_type_info_t *ti = ecs_get_type_info(world, type);
        if (ti && (ti->hooks.flags & ECS_TYPE_HOOK_IN_USE)) {
            const EcsType *t = ecs_get(world, type, EcsType);
            ecs_assert(!t || t->existing,                
                ECS_INVALID_OPERATION,
                "cannot modify runtime type '%s' after it is in use",
                flecs_errstr_1(ecs_get_path(world, type)));
        }
    }
#endif

    EcsType *meta_type = ecs_ensure(stage, type, EcsType);
    if (meta_type->kind == 0) {
        meta_type->kind = kind;

        const EcsComponent *cptr = ecs_get(world, type, EcsComponent);

        /* Determine if this is an existing type or a reflection-defined type 
         * (runtime type) */
        meta_type->existing = (cptr != NULL) && (cptr->size != 0);

        /* For existing types, ensure that component has a default constructor, 
         * to prevent crashing serializers on uninitialized values. For runtime 
         * types (rtt), the default hooks are set by 
         * flecs_meta_rtt_init_default_hooks */
        ecs_type_info_t *ti = flecs_type_info_ensure(world, type);
        if (meta_type->existing) {
            if(!ti->hooks.ctor) {
                ti->hooks.ctor = flecs_default_ctor;
                ti->hooks.flags |= ECS_TYPE_HOOK_CTOR;
            }

            if(kind == EcsEnumType) {
                /* Generate compare/equals hooks for enums, copying
                   the underlying type's hooks, which should be
                   any of the default primitive integral compare hooks,
                   i.e. ecs_compare_i8, _i16, _i32... */
                const EcsEnum* enum_info = ecs_get(world, type, EcsEnum);
                ecs_assert(enum_info != NULL, ECS_INTERNAL_ERROR, NULL);
                const ecs_type_hooks_t *enum_hooks = ecs_get_hooks_id(
                    world, enum_info->underlying_type);
                ecs_assert(!(enum_hooks->flags & 
                    (ECS_TYPE_HOOK_CMP_ILLEGAL|ECS_TYPE_HOOK_EQUALS_ILLEGAL)), 
                        ECS_INTERNAL_ERROR, NULL);
                ti->hooks.cmp = enum_hooks->cmp;
                ti->hooks.equals = enum_hooks->equals;
                ti->hooks.flags &= 
                    ~(ECS_TYPE_HOOK_CMP_ILLEGAL|ECS_TYPE_HOOK_EQUALS_ILLEGAL);
                ti->hooks.flags |= ECS_TYPE_HOOK_CMP|ECS_TYPE_HOOK_EQUALS; 
            }
        } 
    } else {
        if (meta_type->kind != kind) {
            ecs_err("type '%s' reregistered as '%s' (was '%s')", 
                ecs_get_name(world, type), 
                flecs_type_kind_str(kind),
                flecs_type_kind_str(meta_type->kind));
            return -1;
        }
    }

    if (!meta_type->existing) {
        EcsComponent *comp = ecs_ensure(stage, type, EcsComponent);
        comp->size = size;
        comp->alignment = alignment;
        ecs_modified(stage, type, EcsComponent);
    } else {
        const EcsComponent *comp = ecs_get(world, type, EcsComponent);
        if (comp->size) {
            if (comp->size < size) {
                ecs_err(
                    "computed size (%d) for '%s' is larger than actual type (%d)", 
                    size, ecs_get_name(world, type), comp->size);
                return -1;
            }

            if (comp->alignment < alignment) {
                ecs_err(
                    "computed alignment (%d) for '%s' is larger than actual type (%d)", 
                    alignment, ecs_get_name(world, type), comp->alignment);
                return -1;
            }

            if (comp->size == size && comp->alignment != alignment) {
                if (comp->alignment < alignment) {
                    ecs_err("computed size for '%s' matches with actual type but "
                        "alignment is different (%d vs. %d)", 
                            ecs_get_name(world, type), alignment, comp->alignment);
                }
            }
        
            meta_type->partial = comp->size != size;
        }
    }

    ecs_modified(stage, type, EcsType);

    return 0;
}

static void flecs_meta_type_unregister(
    ecs_iter_t *it)
{
    for (int32_t i = 0; !(it->world->flags & EcsWorldFini) && i < it->count; i ++) {
        ecs_remove(it->stage, it->entities[i], EcsType);
        ecs_remove(it->stage, it->entities[i], EcsTypeSerializer);
        ecs_iter_t sit = ecs_each(it->world, EcsTypeSerializer);
        while (ecs_each_next(&sit)) {
            const EcsTypeSerializer *s = ecs_field(&sit, EcsTypeSerializer, 0);
            for (int32_t j = 0; j < sit.count; j ++) {
                const ecs_meta_op_t *ops = ecs_vec_first(&s[j].ops);
                for (int32_t o = 0; o < ecs_vec_count(&s[j].ops); o ++) {
                    if (ops[o].type == it->entities[i]) {
                        ecs_remove(it->stage, sit.entities[j], EcsType);
                    }
                }
            }
        }
    }
}

void FlecsMetaImport(
    ecs_world_t *world)
{
    ECS_MODULE(world, FlecsMeta);

    FlecsMeta = ecs_id(FlecsMeta);

    ecs_set_name_prefix(world, "Ecs");

    flecs_bootstrap_component(world, EcsTypeSerializer);
    ecs_add_pair(world, ecs_id(EcsTypeSerializer), EcsOnInstantiate,
        EcsDontInherit);

    ecs_entity_t type_component = ecs_entity(world, { .id = ecs_id(EcsType),
        .name = "type", .symbol = "EcsType" });
    ecs_add_pair(world, type_component, EcsOnInstantiate, EcsDontInherit);
    ecs_component(world, {
        .entity = type_component,
        .type.size = sizeof(EcsType),
        .type.alignment = ECS_ALIGNOF(EcsType),
    });

    ecs_set_hooks(world, EcsType, { .ctor = flecs_default_ctor });

    ecs_set_hooks(world, EcsTypeSerializer, { 
        .ctor = flecs_default_ctor,
        .move = ecs_move(EcsTypeSerializer),
        .copy = ecs_copy(EcsTypeSerializer),
        .dtor = ecs_dtor(EcsTypeSerializer)
    });

    ecs_observer(world, {
        .query.terms[0] = { .id = ecs_id(EcsType) },
        .events = {EcsOnSet},
        .callback = flecs_meta_type_serializer_init,
        .global_observer = true
    });

    ecs_observer(world, {
        .query.terms[0] = { .id = ecs_id(EcsType) },
        .events = {EcsOnSet},
        .callback = flecs_rtt_init_default_hooks,
        .global_observer = true
    });

    /* Import type support for different type kinds */
    flecs_meta_primitives_init(world);
    flecs_meta_enum_init(world);
    flecs_meta_struct_init(world);
    flecs_meta_array_init(world);
    flecs_meta_map_init(world);
    flecs_meta_value_init(world);
    flecs_meta_opaque_init(world);
    flecs_meta_units_init(world);

    ecs_entity_t defs[] = { ecs_id(EcsType), ecs_id(EcsPrimitive),
        ecs_id(EcsConstants), ecs_id(EcsStruct), ecs_id(EcsArray),
        ecs_id(EcsVector), ecs_id(EcsMap), ecs_id(EcsOpaque) };
    for (int32_t i = 0; i < 8; i ++) {
        ecs_observer(world, {
            .query.terms[0].id = defs[i],
            .events = {EcsOnRemove},
            .callback = flecs_meta_type_unregister,
            .global_observer = true
        });
    }

    /* Import reflection definitions for builtin types */
    flecs_meta_import_definitions(world);
}

#endif
