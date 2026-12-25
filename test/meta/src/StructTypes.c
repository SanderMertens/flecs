#include <meta.h>

void _meta_test_struct(
    ecs_world_t *world, 
    ecs_entity_t t, 
    ecs_size_t size, 
    ecs_size_t alignment) 
{
    const EcsComponent *ct = ecs_get(world, t, EcsComponent);
    test_assert(ct != NULL);
    test_int(ct->size, size);
    test_int(ct->alignment, alignment);

    const EcsType *mt = ecs_get(world, t, EcsType);
    test_assert(mt != NULL);
    test_assert(mt->kind == EcsStructType);
}

void _meta_test_member(
    ecs_world_t *world, 
    ecs_entity_t t, 
    const char *name,
    ecs_entity_t type,
    int32_t elem_count,
    ecs_size_t offset) 
{
    ecs_entity_t m = ecs_lookup_child(world, t, name);
    if (m) {
        test_assert(ecs_has(world, m, EcsMember));

        const EcsMember *mptr = ecs_get(world, m, EcsMember);
        test_assert(mptr != NULL);
        test_assert(mptr->type == type);
    }

    const EcsStruct *sptr = ecs_get(world, t, EcsStruct);
    test_assert(sptr != NULL);

    ecs_member_t *members = ecs_vec_first_t(&sptr->members, ecs_member_t);
    int i, count = ecs_vec_count(&sptr->members);

    for (i = 0; i < count; i ++) {
        if (m && (members[i].member == m)) {
            break;
        } else {
            if (!ecs_os_strcmp(name, members[i].name)) {
                break;
            }
        }
    }

    /* Make sure member was found */
    test_assert(i != count);

    test_str(members[i].name, name);
    test_assert(members[i].type == type);
    test_int(members[i].offset, offset);
    test_int(members[i].count, elem_count);
}

void StructTypes_i32(void) {
    typedef struct {
        ecs_i32_t x;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");
    
    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_i32(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_i32_i32(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
        ecs_i32_t z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_bool_i32(void) {
    typedef struct {
        ecs_bool_t x;
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_bool_bool_i32(void) {
    typedef struct {
        ecs_bool_t x;
        ecs_bool_t y;
        ecs_i32_t z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_bool_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_bool_i32_bool_i32(void) {
    typedef struct {
        ecs_bool_t x;
        ecs_i32_t y;
        ecs_bool_t z;
        ecs_i32_t w;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_bool_t)},
            {"w", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, w, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_bool(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_bool_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_bool_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_bool_bool(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_bool_t y;
        ecs_bool_t z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_bool_t)},
            {"z", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_bool_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_bool_bool_bool(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_bool_t y;
        ecs_bool_t z;
        ecs_bool_t w;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_bool_t)},
            {"z", ecs_id(ecs_bool_t)},
            {"w", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_bool_t), 0);
    meta_test_member(world, t, T, w, ecs_id(ecs_bool_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_i64(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i64_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i64_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i64_t), 0);

    ecs_fini(world);
}

void StructTypes_i32_i64_i32(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i64_t y;
        ecs_i32_t z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i64_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i64_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_incomplete_member(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_new(world);

    ecs_entity_t m_x = ecs_new_w_pair(world, EcsChildOf, t);
    ecs_set_name(world, m_x, "x");
    ecs_set(world, m_x, EcsMember, {.type = ecs_id(ecs_i32_t)});

    ecs_entity_t m_y = ecs_new_w_pair(world, EcsChildOf, t);
    ecs_set_name(world, m_y, "y");
    ecs_set(world, m_y, EcsMember, {.type = ecs_id(ecs_i32_t)});

    ecs_entity_t m_z = ecs_new_w_pair(world, EcsChildOf, t);
    ecs_set_name(world, m_z, "z");

    ecs_log_set_level(-4);
    ecs_set(world, m_z, EcsMember, {.type = 0});

    const EcsStruct *ptr = ecs_get(world, t, EcsStruct);
    test_assert(ptr != NULL);
    test_int(ecs_vec_count(&ptr->members), 2);

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_partial_type(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_id(Position),
        .members = {{ .name = "x", .type = ecs_id(ecs_i32_t) }}
    });

    test_assert(s == ecs_id(Position));

    const EcsComponent *cptr = ecs_get(world, s, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, sizeof(Position));
    test_int(cptr->alignment, ECS_ALIGNOF(Position));

    const EcsType *mptr = ecs_get(world, s, EcsType);
    test_assert(mptr != NULL);
    test_bool(mptr->partial, true);
    test_bool(mptr->existing, true);

    meta_test_struct(world, s, Position);
    meta_test_member(world, s, Position, x, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_partial_type_custom_offset(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Vec3);

    ecs_entity_t s = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_id(Vec3),
        .members = {{ 
            .name = "y",
            .type = ecs_id(ecs_i32_t),
            .offset = offsetof(Vec3, y)
        }}
    });

    test_assert(s == ecs_id(Vec3));

    const EcsComponent *cptr = ecs_get(world, s, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, sizeof(Vec3));
    test_int(cptr->alignment, ECS_ALIGNOF(Vec3));

    const EcsType *mptr = ecs_get(world, s, EcsType);
    test_assert(mptr != NULL);
    test_bool(mptr->partial, true);
    test_bool(mptr->existing, true);

    meta_test_struct(world, s, Vec3);
    meta_test_member(world, s, Vec3, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_struct_w_short_notation(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
        ecs_i32_t z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_value_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .range = {-2, 2}}
        },
        .create_member_entities = true
    });

    test_assert(s == ecs_id(Position));

    ecs_entity_t x = ecs_lookup(world, "Position.x");
    test_assert(x != 0);
    ecs_entity_t y = ecs_lookup(world, "Position.y");
    test_assert(y != 0);

    const EcsMemberRanges *xr = ecs_get(world, x, EcsMemberRanges);
    test_assert(xr != NULL);
    test_int(xr->value.min, -1);
    test_int(xr->value.max, 1);
    test_int(xr->warning.min, 0);
    test_int(xr->warning.max, 0);
    test_int(xr->error.min, 0);
    test_int(xr->error.max, 0);

    const EcsMemberRanges *yr = ecs_get(world, y, EcsMemberRanges);
    test_assert(yr != NULL);
    test_int(yr->value.min, -2);
    test_int(yr->value.max, 2);
    test_int(xr->warning.min, 0);
    test_int(xr->warning.max, 0);
    test_int(xr->error.min, 0);
    test_int(xr->error.max, 0);

    ecs_fini(world);
}

void StructTypes_error_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .error_range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .error_range = {-2, 2}}
        },
        .create_member_entities = true
    });

    test_assert(s == ecs_id(Position));

    ecs_entity_t x = ecs_lookup(world, "Position.x");
    test_assert(x != 0);
    ecs_entity_t y = ecs_lookup(world, "Position.y");
    test_assert(y != 0);

    const EcsMemberRanges *xr = ecs_get(world, x, EcsMemberRanges);
    test_assert(xr != NULL);
    test_int(xr->error.min, -1);
    test_int(xr->error.max, 1);
    test_int(xr->warning.min, 0);
    test_int(xr->warning.max, 0);

    const EcsMemberRanges *yr = ecs_get(world, y, EcsMemberRanges);
    test_assert(yr != NULL);
    test_int(yr->error.min, -2);
    test_int(yr->error.max, 2);
    test_int(yr->warning.min, 0);
    test_int(yr->warning.max, 0);

    ecs_fini(world);
}

void StructTypes_warning_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .warning_range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .warning_range = {-2, 2}}
        },
        .create_member_entities = true
    });

    test_assert(s == ecs_id(Position));

    ecs_entity_t x = ecs_lookup(world, "Position.x");
    test_assert(x != 0);
    ecs_entity_t y = ecs_lookup(world, "Position.y");
    test_assert(y != 0);

    const EcsMemberRanges *xr = ecs_get(world, x, EcsMemberRanges);
    test_assert(xr != NULL);
    test_int(xr->warning.min, -1);
    test_int(xr->warning.max, 1);
    test_int(xr->error.min, 0);
    test_int(xr->error.max, 0);

    const EcsMemberRanges *yr = ecs_get(world, y, EcsMemberRanges);
    test_assert(yr != NULL);
    test_int(yr->warning.min, -2);
    test_int(yr->warning.max, 2);
    test_int(yr->error.min, 0);
    test_int(yr->error.max, 0);

    ecs_fini(world);
}

void StructTypes_value_range_no_member_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .range = {-2, 2}}
        }
    });

    test_assert(s == ecs_id(Position));
    test_assert(ecs_lookup(world, "Position.x") == 0);
    test_assert(ecs_lookup(world, "Position.y") == 0);

    const EcsStruct *sptr = ecs_get(world, s, EcsStruct);
    test_assert(sptr != NULL);

    ecs_member_t *members = ecs_vec_first(&sptr->members);

    test_int(members[0].range.min, -1);
    test_int(members[0].range.max, 1);
    test_int(members[0].warning_range.min, 0);
    test_int(members[0].warning_range.max, 0);
    test_int(members[0].error_range.min, 0);
    test_int(members[0].error_range.max, 0);

    test_int(members[1].range.min, -2);
    test_int(members[1].range.max, 2);
    test_int(members[1].warning_range.min, 0);
    test_int(members[1].warning_range.max, 0);
    test_int(members[1].error_range.min, 0);
    test_int(members[1].error_range.max, 0);

    ecs_fini(world);
}

void StructTypes_error_range_no_member_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .error_range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .error_range = {-2, 2}}
        }
    });

    test_assert(s == ecs_id(Position));
    test_assert(ecs_lookup(world, "Position.x") == 0);
    test_assert(ecs_lookup(world, "Position.y") == 0);

    const EcsStruct *sptr = ecs_get(world, s, EcsStruct);
    test_assert(sptr != NULL);

    ecs_member_t *members = ecs_vec_first(&sptr->members);

    test_int(members[0].range.min, 0);
    test_int(members[0].range.max, 0);
    test_int(members[0].warning_range.min, 0);
    test_int(members[0].warning_range.max, 0);
    test_int(members[0].error_range.min, -1);
    test_int(members[0].error_range.max, 1);

    test_int(members[1].range.min, 0);
    test_int(members[1].range.max, 0);
    test_int(members[1].warning_range.min, 0);
    test_int(members[1].warning_range.max, 0);
    test_int(members[1].error_range.min, -2);
    test_int(members[1].error_range.max, 2);

    ecs_fini(world);
}

void StructTypes_warning_range_no_member_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .warning_range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .warning_range = {-2, 2}}
        }
    });

    test_assert(s == ecs_id(Position));
    test_assert(ecs_lookup(world, "Position.x") == 0);
    test_assert(ecs_lookup(world, "Position.y") == 0);

    const EcsStruct *sptr = ecs_get(world, s, EcsStruct);
    test_assert(sptr != NULL);

    ecs_member_t *members = ecs_vec_first(&sptr->members);

    test_int(members[0].range.min, 0);
    test_int(members[0].range.max, 0);
    test_int(members[0].warning_range.min, -1);
    test_int(members[0].warning_range.max, 1);
    test_int(members[0].error_range.min, 0);
    test_int(members[0].error_range.max, 0);

    test_int(members[1].range.min, 0);
    test_int(members[1].range.max, 0);
    test_int(members[1].warning_range.min, -2);
    test_int(members[1].warning_range.max, 2);
    test_int(members[1].error_range.min, 0);
    test_int(members[1].error_range.max, 0);

    ecs_fini(world);
}

void StructTypes_error_and_warning_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_f32_t), .error_range = {-2, 2}, .warning_range = {-1, 1}},
            {"y", ecs_id(ecs_f32_t), .error_range = {-4, 4}, .warning_range = {-2, 2}}
        },
        .create_member_entities = true
    });

    test_assert(s == ecs_id(Position));

    ecs_entity_t x = ecs_lookup(world, "Position.x");
    test_assert(x != 0);
    ecs_entity_t y = ecs_lookup(world, "Position.y");
    test_assert(y != 0);

    const EcsMemberRanges *xr = ecs_get(world, x, EcsMemberRanges);
    test_assert(xr != NULL);
    test_int(xr->error.min, -2);
    test_int(xr->error.max, 2);
    test_int(xr->warning.min, -1);
    test_int(xr->warning.max, 1);

    const EcsMemberRanges *yr = ecs_get(world, y, EcsMemberRanges);
    test_assert(yr != NULL);
    test_int(yr->error.min, -4);
    test_int(yr->error.max, 4);
    test_int(yr->warning.min, -2);
    test_int(yr->warning.max, 2);

    ecs_fini(world);
}

void StructTypes_error_range_invalid_type(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_string_t), .error_range = {-1, 1}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_warning_range_invalid_type(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_string_t), .warning_range = {-1, 1}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_invalid_value_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .range = {1, -1}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_invalid_error_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .error_range = {1, -1}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_invalid_warning_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .warning_range = {1, -1}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_overlapping_error_warning_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .error_range = {-1, 1}, .warning_range = {-2, 2}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_overlapping_value_error_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .range = {-1, 1}, .error_range = {-2, 2}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_overlapping_value_warning_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .range = {-1, 1}, .warning_range = {-2, 2}},
        }
    });

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_struct_w_16_alignment(void) {
#ifndef _MSC_VER
    typedef __attribute((aligned(16)))
#else
    typedef __declspec(align(16))
#endif
    struct T {
        float x;
        float y;
        float z;
        float w;
    } T;

    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, T);

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_id(T),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)},
            {"w", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(t != 0);
    test_str(ecs_get_name(world, t), "T");

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_f32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_f32_t), 0);
    meta_test_member(world, t, T, z, ecs_id(ecs_f32_t), 0);
    meta_test_member(world, t, T, w, ecs_id(ecs_f32_t), 0);

    const EcsComponent *cptr = ecs_get(world, t, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, sizeof(T));
    test_int(cptr->alignment, 16);

    const EcsType *mptr = ecs_get(world, t, EcsType);
    test_assert(mptr != NULL);
    test_bool(mptr->partial, false);
    test_bool(mptr->existing, true);

    ecs_fini(world);
}

void StructTypes_struct_w_use_offset(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{ 
            .name = "y",
            .type = ecs_id(ecs_i32_t),
            .offset = offsetof(Position, y),
            .use_offset = true
        }, { 
            .name = "x",
            .type = ecs_id(ecs_i32_t),
            .offset = offsetof(Position, x),
            .use_offset = true
        }}
    });

    test_assert(s == ecs_id(Position));

    const EcsComponent *cptr = ecs_get(world, s, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, sizeof(Position));
    test_int(cptr->alignment, ECS_ALIGNOF(Position));

    const EcsType *mptr = ecs_get(world, s, EcsType);
    test_assert(mptr != NULL);
    // test_bool(mptr->partial, false); TODO
    test_bool(mptr->existing, true);

    meta_test_struct(world, s, Position);
    meta_test_member(world, s, Position, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, s, Position, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_direct_cycle(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_component(world, {
        .entity = ecs_entity(world, {.name = "A"}),
        .type.size = ECS_SIZEOF(ecs_i32_t),
        .type.alignment = ECS_ALIGNOF(ecs_i32_t)
    });

    test_expect_abort();

    ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = a,
        .members = {
            {"value", a}
        }
    });
}

void StructTypes_indirect_cycle(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_component(world, {
        .entity = ecs_entity(world, {.name = "A"}),
        .type.size = ECS_SIZEOF(ecs_i32_t),
        .type.alignment = ECS_ALIGNOF(ecs_i32_t)
    });

    ecs_entity_t b = ecs_component(world, {
        .entity = ecs_entity(world, {.name = "B"}),
        .type.size = ECS_SIZEOF(ecs_i32_t),
        .type.alignment = ECS_ALIGNOF(ecs_i32_t)
    });

    ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = a,
        .members = {
            {"value", b}
        }
    });

    test_expect_abort();

    ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = b,
        .members = {
            {"value", a}
        }
    });
}

void StructTypes_use_before_registering_reflection(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", .type = ecs_id(ecs_i32_t) },
            { "y", .type = ecs_id(ecs_i32_t) }
        }
    });

    test_assert(s != 0);

    test_assert(ecs_has(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}


void StructTypes_use_before_registering_reflection_w_hooks(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_set_hooks(world, Position, {
        .ctor = flecs_default_ctor
    });

    ecs_entity_t e = ecs_new(world);
    ecs_set(world, e, Position, {10, 20});

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", .type = ecs_id(ecs_i32_t) },
            { "y", .type = ecs_id(ecs_i32_t) }
        }
    });

    test_assert(s != 0);

    test_assert(ecs_has(world, e, Position));

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}


void StructTypes_struct_w_use_offset_w_member_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{ 
            .name = "y",
            .type = ecs_id(ecs_i32_t),
            .offset = offsetof(Position, y),
            .use_offset = true
        }, { 
            .name = "x",
            .type = ecs_id(ecs_i32_t),
            .offset = offsetof(Position, x),
            .use_offset = true
        }},
        .create_member_entities = true
    });

    test_assert(s == ecs_id(Position));

    const EcsComponent *cptr = ecs_get(world, s, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, sizeof(Position));
    test_int(cptr->alignment, ECS_ALIGNOF(Position));

    meta_test_struct(world, s, Position);
    meta_test_member(world, s, Position, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, s, Position, y, ecs_id(ecs_i32_t), 0);

    ecs_member_t *mx = ecs_struct_get_member(world, s, "x");
    test_assert(mx != NULL);
    test_bool(mx->use_offset, true);
    test_int(mx->offset, offsetof(Position, x));

    ecs_member_t *my = ecs_struct_get_member(world, s, "y");
    test_assert(my != NULL);
    test_bool(my->use_offset, true);
    test_int(my->offset, offsetof(Position, y));

    ecs_entity_t mex = ecs_lookup_child(world, s, "x");
    test_assert(mex != 0);
    const EcsMember *memx = ecs_get(world, mex, EcsMember);
    test_assert(memx != NULL);
    test_bool(memx->use_offset, true);
    test_int(memx->offset, offsetof(Position, x));

    ecs_fini(world);
}

void StructTypes_struct_w_use_offset_zero_w_member_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{ 
            .name = "x",
            .type = ecs_id(ecs_i32_t),
            .offset = offsetof(Position, x),
            .use_offset = true
        }},
        .create_member_entities = true
    });

    test_assert(s == ecs_id(Position));

    ecs_member_t *mx = ecs_struct_get_member(world, s, "x");
    test_assert(mx != NULL);
    test_bool(mx->use_offset, true);
    test_int(mx->offset, 0);

    const EcsType *mptr = ecs_get(world, s, EcsType);
    test_assert(mptr != NULL);
    test_bool(mptr->partial, true);

    ecs_fini(world);
}

void StructTypes_redefine_same_members_in_use(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });
    test_assert(t != 0);

    ecs_entity_t e = ecs_new(world);
    T *ptr = ecs_ensure_id(world, e, t, sizeof(T));
    ptr->x = 10;
    ptr->y = 20;
    ecs_modified_id(world, e, t);

    test_int(ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "x", .type = ecs_id(ecs_i32_t)
    }), 0);
    test_int(ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "y", .type = ecs_id(ecs_i32_t)
    }), 0);

    meta_test_struct(world, t, T);
    meta_test_member(world, t, T, x, ecs_id(ecs_i32_t), 0);
    meta_test_member(world, t, T, y, ecs_id(ecs_i32_t), 0);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_int(ecs_vec_count(&st->members), 2);

    const T *cptr = ecs_get_id(world, e, t);
    test_int(cptr->x, 10);
    test_int(cptr->y, 20);

    ecs_fini(world);
}

void StructTypes_redefine_member_after_nested_type_changed(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t z;
    } Inner;

    typedef struct {
        Inner inner;
        ecs_i32_t y;
    } Outer;

    ecs_world_t *world = ecs_init();

    ecs_entity_t inner = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Inner"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });
    test_assert(inner != 0);

    ecs_entity_t outer = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Outer"}),
        .members = {
            {"inner", inner},
            {"y", ecs_id(ecs_i32_t)}
        }
    });
    test_assert(outer != 0);

    const EcsComponent *c = ecs_get(world, outer, EcsComponent);
    test_int(c->size, 8);

    test_int(ecs_struct_add_member(world, inner, &(ecs_member_t){
        .name = "z", .type = ecs_id(ecs_i32_t)
    }), 0);

    test_int(ecs_struct_add_member(world, outer, &(ecs_member_t){
        .name = "inner", .type = inner
    }), 0);

    meta_test_struct(world, outer, Outer);
    meta_test_member(world, outer, Outer, inner, inner, 0);
    meta_test_member(world, outer, Outer, y, ecs_id(ecs_i32_t), 0);

    ecs_fini(world);
}

void StructTypes_struct_wo_members(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "T"})
    });
    test_assert(t != 0);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 0);

    _meta_test_struct(world, t, 1, 1);
    test_assert(ecs_get_type_info(world, t) != NULL);

    const EcsTypeSerializer *ser = ecs_get(world, t, EcsTypeSerializer);
    test_assert(ser != NULL);
    test_int(ecs_vec_count(&ser->ops), 2);
    test_int(ecs_vec_get_t(&ser->ops, ecs_meta_op_t, 0)->kind, EcsOpPushStruct);
    test_int(ecs_vec_get_t(&ser->ops, ecs_meta_op_t, 1)->kind, EcsOpPop);

    ecs_entity_t e = ecs_new(world);
    ecs_add_id(world, e, t);
    test_assert(ecs_has_id(world, e, t));
    test_assert(ecs_get_id(world, e, t) != NULL);

    ecs_fini(world);
}

void StructTypes_struct_wo_members_add_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "T"})
    });
    test_assert(t != 0);
    _meta_test_struct(world, t, 1, 1);

    test_int(ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "x", .type = ecs_id(ecs_i32_t)
    }), 0);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 1);
    _meta_test_struct(world, t, 4, 4);
    _meta_test_member(world, t, "x", ecs_id(ecs_i32_t), 0, 0);
    test_assert(ecs_get_type_info(world, t) != NULL);

    ecs_entity_t e = ecs_new(world);
    int32_t *ptr = ecs_ensure_id(world, e, t, 4);
    test_assert(ptr != NULL);
    *ptr = 10;
    test_int(*(const int32_t*)ecs_get_id(world, e, t), 10);

    ecs_fini(world);
}

static void* (*struct_test_os_malloc)(ecs_size_t size);
static void* (*struct_test_os_realloc)(void *ptr, ecs_size_t size);

static void* struct_test_poison_malloc(ecs_size_t size) {
    void *result = struct_test_os_malloc(size);
    if (result) {
        ecs_os_memset(result, 0xAA, size);
    }
    return result;
}

static void* struct_test_poison_realloc(void *ptr, ecs_size_t size) {
    void *result = struct_test_os_realloc(ptr, size);
    if (result && !ptr) {
        ecs_os_memset(result, 0xAA, size);
    }
    return result;
}

void StructTypes_member_size_initialized_on_layout_error(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    struct_test_os_malloc = os_api.malloc_;
    struct_test_os_realloc = os_api.realloc_;
    os_api.malloc_ = struct_test_poison_malloc;
    os_api.realloc_ = struct_test_poison_realloc;
    os_api.log_level_ = -4;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_entity(world, { .name = "T" });

    ecs_log_set_level(-4);
    test_int(ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "x", .type = ecs_id(ecs_i32_t), .count = INT32_MAX
    }), -1);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 1);

    const ecs_member_t *m = ecs_vec_first_t(&st->members, ecs_member_t);
    test_int(m->size, 0);

    ecs_fini(world);
}

void StructTypes_struct_w_explicit_offsets_out_of_order(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .members = {{ 
            .name = "a",
            .type = ecs_id(ecs_i32_t),
            .offset = 4096,
            .use_offset = true
        }, { 
            .name = "b",
            .type = ecs_id(ecs_i32_t),
            .offset = 0,
            .use_offset = true
        }}
    });

    test_assert(s != 0);

    const EcsComponent *cptr = ecs_get(world, s, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, 4100);
    test_int(cptr->alignment, 4);

    ecs_fini(world);
}

void StructTypes_struct_w_negative_member_count(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {{ 
            .name = "a",
            .type = ecs_id(ecs_i32_t),
            .count = -2
        }, { 
            .name = "b",
            .type = ecs_id(ecs_i32_t)
        }}
    });
    ecs_log_set_level(-1);

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_struct_w_negative_member_offset(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t s = ecs_struct(world, {
        .members = {{ 
            .name = "a",
            .type = ecs_id(ecs_i32_t),
            .offset = -8,
            .use_offset = true
        }}
    });
    ecs_log_set_level(-1);

    test_assert(s == 0);

    ecs_fini(world);
}

void StructTypes_struct_w_out_of_bounds_offset_written_directly(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .members = {{ 
            .name = "x",
            .type = ecs_id(ecs_i32_t)
        }}
    });

    test_assert(s != 0);

    const EcsComponent *cptr = ecs_get(world, s, EcsComponent);
    test_assert(cptr != NULL);
    test_int(cptr->size, 4);

    EcsStruct *st = ecs_get_mut(world, s, EcsStruct);
    test_assert(st != NULL);
    ecs_vec_first_t(&st->members, ecs_member_t)->offset = 65536;

    ecs_log_set_level(-4);
    ecs_modified(world, s, EcsType);
    ecs_log_set_level(-1);

    const EcsTypeSerializer *ser = ecs_get(world, s, EcsTypeSerializer);
    test_assert(ser != NULL);
    int32_t i, count = ecs_vec_count(&ser->ops);
    ecs_meta_op_t *ops = ecs_vec_first(&ser->ops);
    for (i = 0; i < count; i ++) {
        test_assert(ops[i].offset < cptr->size);
    }

    ecs_fini(world);
}

void StructTypes_retype_existing_struct_member(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    typedef struct {
        uint64_t x;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type.size = ECS_SIZEOF(T),
        .type.alignment = ECS_ALIGNOF(T)
    });

    test_assert(t == ecs_struct(world, {
        .entity = t,
        .members = {
            { .name = "x", .type = ecs_id(ecs_u64_t) }
        },
        .create_member_entities = true
    }));

    ecs_entity_t x = ecs_lookup_child(world, t, "x");
    test_assert(x != 0);

    test_expect_abort();
    ecs_set(world, x, EcsMember, { .type = ecs_id(ecs_string_t) });
}

void StructTypes_remove_struct_unregisters_type(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    test_assert(ecs_has(world, t, EcsType));
    test_assert(ecs_has(world, t, EcsTypeSerializer));

    ecs_remove(world, t, EcsStruct);
    test_assert(!ecs_has(world, t, EcsStruct));
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    int32_t v = 0;
    ecs_log_set_level(-4);
    test_assert(ecs_ptr_to_json(world, t, &v) == NULL);

    ecs_fini(world);
}

void StructTypes_remove_type_unregisters_struct(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    test_assert(ecs_has(world, t, EcsType));
    test_assert(ecs_has(world, t, EcsTypeSerializer));

    ecs_remove(world, t, EcsType);
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    int32_t v = 0;
    ecs_log_set_level(-4);
    test_assert(ecs_ptr_to_json(world, t, &v) == NULL);

    ecs_fini(world);
}

void StructTypes_remove_struct_used_in_struct(void) {
    test_quarantine("8 Dec 2026");

    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t s = ecs_struct(world, { .members = {{"t", t}} });
    test_assert(ecs_has(world, s, EcsTypeSerializer));

    test_expect_abort();
    ecs_remove(world, t, EcsStruct);
}

void StructTypes_remove_type_from_struct_used_in_struct(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t s = ecs_struct(world, { .members = {{"t", t}} });
    ecs_entity_t u = ecs_struct(world, { .members = {{"s", s}} });
    test_assert(ecs_has(world, s, EcsTypeSerializer));
    test_assert(ecs_has(world, u, EcsTypeSerializer));

    ecs_remove(world, t, EcsType);
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));
    test_assert(!ecs_has(world, s, EcsType));
    test_assert(!ecs_has(world, s, EcsTypeSerializer));
    test_assert(!ecs_has(world, u, EcsType));
    test_assert(!ecs_has(world, u, EcsTypeSerializer));

    ecs_fini(world);
}

void StructTypes_remove_struct_type_to_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_remove(world, t, EcsStruct);
    test_assert(!ecs_has(world, t, EcsType));
    test_assert(!ecs_has(world, t, EcsTypeSerializer));

    ecs_log_set_level(-4);
    test_assert(ecs_type_to_script(world, t) == NULL);

    ecs_fini(world);
}

void StructTypes_struct_member_type_not_a_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            { "x", ecs_id(ecs_i32_t) }
        }
    });

    EcsStruct *s = ecs_get_mut(world, t, EcsStruct);
    ecs_vec_first_t(&s->members, ecs_member_t)[0].type = ecs_new(world);

    ecs_log_set_level(-4);
    ecs_set(world, t, EcsType, { .kind = EcsStructType });
    test_assert(ecs_has(world, t, EcsTypeSerializer));

    int32_t v = 0;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &v);
    test_assert(ecs_meta_push(&cur) == 0);
    test_assert(ecs_meta_member(&cur, "x") != 0);

    ecs_fini(world);
}

void StructTypes_remove_member_component_from_member_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .members = {{ "x", ecs_id(ecs_f32_t) }}
    });

    ecs_entity_t y = ecs_entity(world, { .name = "y", .parent = t });
    ecs_set(world, y, EcsMember, { .type = ecs_id(ecs_f32_t) });
    ecs_remove(world, y, EcsMember);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 1);
    test_str(ecs_vec_first_t(&st->members, ecs_member_t)[0].name, "x");

    ecs_fini(world);
}

void StructTypes_add_member_after_member_entity_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .members = {{ "x", ecs_id(ecs_f32_t) }}
    });

    ecs_entity_t y = ecs_entity(world, { .name = "y", .parent = t });
    ecs_set(world, y, EcsMember, { .type = ecs_id(ecs_f32_t) });
    ecs_delete(world, y);

    test_int(ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "z", .type = ecs_id(ecs_f32_t)
    }), 0);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st != NULL);
    test_int(ecs_vec_count(&st->members), 2);
    const ecs_member_t *members = ecs_vec_first_t(&st->members, ecs_member_t);
    test_str(members[0].name, "x");
    test_str(members[1].name, "z");
    test_int(members[1].offset, 4);

    ecs_fini(world);
}

void StructTypes_struct_member_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_entity(world, { .name = "T" });
    ecs_entity_t m = ecs_entity(world, { .name = "m", .parent = t });

    ecs_log_set_level(-4);
    ecs_set(world, m, EcsMember, { .type = 232 });
    ecs_log_set_level(-1);

    const EcsStruct *st = ecs_get(world, t, EcsStruct);
    test_assert(st == NULL || ecs_vec_count(&st->members) == 0);

    ecs_fini(world);
}

static void set_struct_w_member(
    ecs_world_t *world,
    ecs_entity_t type,
    ecs_entity_t member_type)
{
    EcsStruct *s = ecs_ensure(world, type, EcsStruct);
    ecs_vec_init_t(NULL, &s->members, ecs_member_t, 1);
    ecs_vec_append_t(NULL, &s->members, ecs_member_t)[0] = (ecs_member_t){
        .name = ecs_os_strdup("x"), .type = member_type };
    ecs_modified(world, type, EcsStruct);
}

void StructTypes_set_struct_w_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .type = { .size = 4, .alignment = 4 }
    });

    ecs_log_set_level(-4);
    set_struct_w_member(world, s, s);
    test_assert(!ecs_has(world, s, EcsStruct));

    ecs_fini(world);
}

void StructTypes_set_struct_w_nested_struct_w_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .type = { .size = 4, .alignment = 4 }
    });
    ecs_entity_t t = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = { .size = 4, .alignment = 4 }
    });

    set_struct_w_member(world, t, s);
    test_assert(ecs_has(world, t, EcsStruct));

    ecs_log_set_level(-4);
    set_struct_w_member(world, s, t);
    test_assert(!ecs_has(world, s, EcsStruct));
    test_assert(ecs_has(world, t, EcsStruct));

    ecs_fini(world);
}

void StructTypes_set_struct_w_member_of_own_type_deferred(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .type = { .size = 4, .alignment = 4 }
    });

    ecs_log_set_level(-4);
    ecs_readonly_begin(world, false);
    set_struct_w_member(ecs_get_stage(world, 0), s, s);
    ecs_readonly_end(world);
    test_assert(!ecs_has(world, s, EcsStruct));

    ecs_fini(world);
}

void StructTypes_set_member_w_type_of_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", ecs_id(ecs_i32_t) }}
    });
    ecs_entity_t m = ecs_entity(world, { .name = "x", .parent = s });

    ecs_log_set_level(-4);
    ecs_set(world, m, EcsMember, { .type = s });
    test_assert(!ecs_has(world, m, EcsMember));
    test_int(ecs_vec_count(&ecs_get(world, s, EcsStruct)->members), 1);

    ecs_fini(world);
}

void StructTypes_set_member_w_type_that_contains_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", ecs_id(ecs_i32_t) }}
    });
    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ "s", s }}
    });
    ecs_entity_t m = ecs_entity(world, { .name = "x", .parent = s });

    ecs_log_set_level(-4);
    ecs_set(world, m, EcsMember, { .type = t });
    test_assert(!ecs_has(world, m, EcsMember));
    test_int(ecs_vec_count(&ecs_get(world, s, EcsStruct)->members), 1);

    ecs_fini(world);
}

void StructTypes_set_member_w_type_of_parent_deferred(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", ecs_id(ecs_i32_t) }}
    });
    ecs_entity_t m = ecs_entity(world, { .name = "x", .parent = s });

    ecs_log_set_level(-4);
    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_set(stage, m, EcsMember, { .type = s });
    ecs_readonly_end(world);
    test_assert(!ecs_has(world, m, EcsMember));
    test_int(ecs_vec_count(&ecs_get(world, s, EcsStruct)->members), 1);

    ecs_fini(world);
}

void StructTypes_set_member_ranges_w_type_of_parent_deferred(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {{ "v", ecs_id(ecs_i32_t) }}
    });
    ecs_entity_t m = ecs_entity(world, { .name = "x", .parent = s });

    ecs_log_set_level(-4);
    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_set(stage, m, EcsMember, { .type = s });
    ecs_set(stage, m, EcsMemberRanges, { .value = { 0, 1 } });
    ecs_readonly_end(world);
    test_assert(!ecs_has(world, m, EcsMember));
    test_int(ecs_vec_count(&ecs_get(world, s, EcsStruct)->members), 1);

    ecs_fini(world);
}

void StructTypes_remove_member_updates_layout(void) {
    test_quarantine("22 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_entity(world, { .name = "T" });
    ecs_entity_t x = ecs_entity(world, { .name = "x", .parent = t });
    ecs_entity_t y = ecs_entity(world, { .name = "y", .parent = t });
    ecs_entity_t z = ecs_entity(world, { .name = "z", .parent = t });
    ecs_set(world, x, EcsMember, { .type = ecs_id(ecs_i32_t) });
    ecs_set(world, y, EcsMember, { .type = ecs_id(ecs_i32_t) });
    ecs_set(world, z, EcsMember, { .type = ecs_id(ecs_i32_t) });

    ecs_remove(world, y, EcsMember);

    const EcsComponent *c = ecs_get(world, t, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 8);

    int32_t value[] = {1, 2};
    char *json = ecs_ptr_to_json(world, t, value);
    test_str(json, "{\"x\":1, \"z\":2}");
    ecs_os_free(json);

    ecs_fini(world);
}

void StructTypes_change_struct_used_in_struct(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, { .members = {{"x", ecs_id(ecs_i32_t)}} });
    ecs_entity_t s = ecs_struct(world, { .members = {{"t", t}} });
    test_assert(t != 0);
    test_assert(s != 0);

    ecs_struct_add_member(world, t, &(ecs_member_t){
        .name = "y", .type = ecs_id(ecs_i32_t)
    });

    const ecs_member_t *member = ecs_struct_get_member(world, s, "t");
    test_assert(member != NULL);
    test_int(member->size, ecs_get_type_info(world, t)->size);

    ecs_fini(world);
}
