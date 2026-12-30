#include <meta.h>
#include <math.h>

typedef struct {
    int32_t x;
} CurBaseA;

typedef struct {
    CurBaseA base;
    int32_t y;
} CurDerivedB;

typedef struct {
    CurDerivedB base;
    int32_t z;
} CurDerivedC;

typedef struct {
    char *name;
    int32_t v;
} CurStrBase;

typedef struct {
    CurStrBase base;
    int32_t w;
} CurStrDerived;

static ecs_entity_t cur_create_base(ecs_world_t *world) {
    return ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurBaseA" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });
}

static ecs_entity_t cur_create_derived(
    ecs_world_t *world,
    ecs_entity_t base,
    const char *name,
    const char *member)
{
    ecs_entity_t e = ecs_entity(world, { .name = name });
    ecs_add_pair(world, e, EcsIsA, base);
    return ecs_struct(world, {
        .entity = e,
        .members = {
            {member, ecs_id(ecs_i32_t)}
        }
    });
}

void Cursor_set_value_derived_to_base(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t derived = cur_create_derived(world, base, "CurDerivedB", "y");

    CurDerivedB src = {{10}, 20};
    CurBaseA dst = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, base, &dst);
    test_int(0, ecs_meta_set_value(&cur, &(ecs_value_t){derived, &src}));

    test_int(dst.x, 10);

    ecs_fini(world);
}

void Cursor_set_value_base_to_derived_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t derived = cur_create_derived(world, base, "CurDerivedB", "y");

    CurBaseA src = {10};
    CurDerivedB dst = {{1}, 2};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, derived, &dst);
    ecs_log_set_level(-4);
    test_assert(ecs_meta_set_value(&cur, &(ecs_value_t){base, &src}) != 0);
    ecs_log_set_level(-1);

    test_int(dst.base.x, 1);
    test_int(dst.y, 2);

    ecs_fini(world);
}

void Cursor_set_value_grandparent_to_derived_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t derived = cur_create_derived(world, base, "CurDerivedB", "y");
    ecs_entity_t derived2 = cur_create_derived(
        world, derived, "CurDerivedC", "z");

    CurBaseA src = {10};
    CurDerivedC dst = {{{1}, 2}, 3};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, derived2, &dst);
    ecs_log_set_level(-4);
    test_assert(ecs_meta_set_value(&cur, &(ecs_value_t){base, &src}) != 0);
    ecs_log_set_level(-1);

    test_int(dst.base.base.x, 1);
    test_int(dst.base.y, 2);
    test_int(dst.z, 3);

    ecs_fini(world);
}

void Cursor_set_value_derived_to_grandparent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t derived = cur_create_derived(world, base, "CurDerivedB", "y");
    ecs_entity_t derived2 = cur_create_derived(
        world, derived, "CurDerivedC", "z");

    CurDerivedC src = {{{10}, 20}, 30};
    CurBaseA dst = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, base, &dst);
    test_int(0, ecs_meta_set_value(&cur, &(ecs_value_t){derived2, &src}));

    test_int(dst.x, 10);

    ecs_fini(world);
}

void Cursor_set_value_base_to_derived_w_string_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurStrBase" }),
        .members = {
            {"name", ecs_id(ecs_string_t)},
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t derived = cur_create_derived(
        world, base, "CurStrDerived", "w");

    CurStrBase src = {(char*)"hello", 10};
    CurStrDerived dst = {{NULL, 0}, 2};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, derived, &dst);
    ecs_log_set_level(-4);
    test_assert(ecs_meta_set_value(&cur, &(ecs_value_t){base, &src}) != 0);
    ecs_log_set_level(-1);

    test_assert(dst.base.name == NULL);
    test_int(dst.base.v, 0);
    test_int(dst.w, 2);

    ecs_fini(world);
}

void Cursor_set_value_derived_to_base_w_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurStrBase" }),
        .members = {
            {"name", ecs_id(ecs_string_t)},
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t derived = cur_create_derived(
        world, base, "CurStrDerived", "w");

    CurStrDerived src = {{(char*)"world", 10}, 20};
    CurStrBase dst = {NULL, 0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, base, &dst);
    test_int(0, ecs_meta_set_value(&cur, &(ecs_value_t){derived, &src}));

    test_str(dst.name, "world");
    test_assert(dst.name != src.base.name);
    test_int(dst.v, 10);

    ecs_os_free(dst.name);

    ecs_fini(world);
}

void Cursor_set_value_unrelated_struct_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t other = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurOther" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    CurBaseA src = {10};
    CurBaseA dst = {1};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, base, &dst);
    ecs_log_set_level(-4);
    test_assert(ecs_meta_set_value(&cur, &(ecs_value_t){other, &src}) != 0);
    ecs_log_set_level(-1);

    test_int(dst.x, 1);

    ecs_fini(world);
}

void Cursor_set_value_base_to_derived_member_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t derived = cur_create_derived(world, base, "CurDerivedB", "y");

    typedef struct {
        int32_t pad;
        CurDerivedB d;
    } CurOuter;

    ecs_entity_t outer = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurOuter" }),
        .members = {
            {"pad", ecs_id(ecs_i32_t)},
            {"d", derived}
        }
    });

    CurBaseA src = {10};
    CurOuter dst = {1, {{2}, 3}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, outer, &dst);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "d"));
    ecs_log_set_level(-4);
    test_assert(ecs_meta_set_value(&cur, &(ecs_value_t){base, &src}) != 0);
    ecs_log_set_level(-1);

    test_int(dst.pad, 1);
    test_int(dst.d.base.x, 2);
    test_int(dst.d.y, 3);

    ecs_fini(world);
}

void Cursor_set_value_derived_to_base_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t base = cur_create_base(world);
    ecs_entity_t derived = cur_create_derived(world, base, "CurDerivedB", "y");

    typedef struct {
        int32_t pad;
        CurBaseA b;
    } CurOuterBase;

    ecs_entity_t outer = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurOuterBase" }),
        .members = {
            {"pad", ecs_id(ecs_i32_t)},
            {"b", base}
        }
    });

    CurDerivedB src = {{10}, 20};
    CurOuterBase dst = {1, {2}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, outer, &dst);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "b"));
    test_int(0, ecs_meta_set_value(&cur, &(ecs_value_t){derived, &src}));
    test_int(0, ecs_meta_pop(&cur));

    test_int(dst.pad, 1);
    test_int(dst.b.x, 10);

    ecs_fini(world);
}

void Cursor_set_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_bool_t value = false;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_bool_t), &value);
    test_ok( ecs_meta_set_bool(&cur, true) );

    test_bool(value, true);

    ecs_fini(world);
}

void Cursor_set_byte(void) {
    ecs_world_t *world = ecs_init();

    ecs_byte_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_byte_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 20) );

    test_uint(value, 20);

    ecs_fini(world);
}

void Cursor_set_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_char_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_char_t), &value);
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_i8_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_i16_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i16_t), &value);
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_i32_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_i64_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_iptr(void) {
    ecs_world_t *world = ecs_init();

    ecs_iptr_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_iptr_t), &value);
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_u8(void) {
    ecs_world_t *world = ecs_init();

    ecs_u8_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u8_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 20) );

    test_uint(value, 20);

    ecs_fini(world);
}

void Cursor_set_u16(void) {
    ecs_world_t *world = ecs_init();

    ecs_u16_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u8_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 20) );

    test_uint(value, 20);

    ecs_fini(world);
}

void Cursor_set_u32(void) {
    ecs_world_t *world = ecs_init();

    ecs_u32_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u32_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 20) );

    test_uint(value, 20);

    ecs_fini(world);
}

void Cursor_set_u64(void) {
    ecs_world_t *world = ecs_init();

    {
        ecs_u64_t value = 10;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_ok( ecs_meta_set_uint(&cur, 20) );
        test_uint(value, 20);
    }

    {
        ecs_u64_t value = 10;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_ok( ecs_meta_set_uint(&cur, 2366700781656087864) );
        test_uint(value, 2366700781656087864);
    }

    ecs_fini(world);
}

void Cursor_set_uptr(void) {
    ecs_world_t *world = ecs_init();

    ecs_uptr_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_uptr_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 20) );

    test_uint(value, 20);

    ecs_fini(world);
}

void Cursor_set_float(void) {
    ecs_world_t *world = ecs_init();

    ecs_f32_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_f32_t), &value);
    test_ok( ecs_meta_set_float(&cur, 20.5) );

    test_flt(value, 20.5);

    ecs_fini(world);
}

void Cursor_set_double(void) {
    ecs_world_t *world = ecs_init();

    ecs_f64_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_f64_t), &value);
    test_ok( ecs_meta_set_float(&cur, 20.5) );

    test_flt(value, 20.5);

    ecs_fini(world);
}

void Cursor_set_string(void) {
    ecs_world_t *world = ecs_init();

    char *value = NULL;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);
    test_ok( ecs_meta_set_string(&cur, "HelloWorld") );

    test_str(value, "HelloWorld");
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_literal(void) {
    ecs_world_t *world = ecs_init();

    char *value = NULL;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);
    test_ok( ecs_meta_set_string_literal(&cur, "\"HelloWorld\"") );

    test_str(value, "HelloWorld");
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_null(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("HelloWorld");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);
    test_ok( ecs_meta_set_null(&cur) );

    test_str(value, NULL);
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_ok( ecs_meta_set_entity(&cur, EcsFlecs) );

    test_uint(value, EcsFlecs);

    ecs_fini(world);
}

void Cursor_set_entity_to_number(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 500) );

    test_uint(value, 500);

    ecs_fini(world);
}

void Cursor_set_entity_to_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 0) );

    test_uint(value, 0);

    ecs_fini(world);
}

void Cursor_set_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t tgt = ecs_new(world);

    ecs_id_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_ok( ecs_meta_set_id(&cur, ecs_pair(rel, tgt)) );

    test_uint(value, ecs_pair(rel, tgt));

    ecs_fini(world);
}

void Cursor_set_id_to_number(void) {
    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 500) );

    test_uint(value, 500);

    ecs_fini(world);
}

void Cursor_set_id_to_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 0) );

    test_uint(value, 0);

    ecs_fini(world);
}

void Cursor_set_enum(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t t = ecs_enum(world, {
        .constants = {
            { "Red" },
            { "Green" },
            { "Blue"}
        }
    });
    test_assert(t != 0);

    Color value = 0;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_set_int(&cur, Green) );

    test_int(value, Green);

    ecs_fini(world);
}

void Cursor_set_bitmask(void) {
    ecs_world_t *world = ecs_init();

    uint32_t Bacon = 1;
    uint32_t Lettuce = 2;

    ecs_entity_t t = ecs_bitmask(world, {
        .constants = {
            { "Bacon" },
            { "Lettuce" }
        }
    });
    test_assert(t != 0);

    uint32_t value = 0;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_set_uint(&cur, Bacon | Lettuce) );

    test_uint(value, Bacon | Lettuce);

    ecs_fini(world);
}

void Cursor_set_signed_as_unsigned(void) {
    ecs_world_t *world = ecs_init();

    int32_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 10) );

    test_int(value, 10);

    ecs_fini(world);
}

void Cursor_set_unsigned_as_signed(void) {
    ecs_world_t *world = ecs_init();

    uint32_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u32_t), &value);
    test_ok( ecs_meta_set_int(&cur, 10) );

    test_int(value, 10);

    ecs_fini(world);
}

void Cursor_set_signed_as_unsigned_out_of_range(void) {
    ecs_log_set_level(-4);
    ecs_world_t *world = ecs_init();

    int8_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
    test_fail( ecs_meta_set_uint(&cur, 128) );

    test_int(value, 0);

    ecs_fini(world);
}

void Cursor_set_unsigned_as_signed_out_of_range(void) {
    ecs_log_set_level(-4);
    ecs_world_t *world = ecs_init();

    uint32_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u32_t), &value);
    test_fail( ecs_meta_set_int(&cur, -10) );

    test_int(value, 0);

    ecs_fini(world);
}

void Cursor_set_string_to_null_as_signed(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);
    test_ok( ecs_meta_set_int(&cur, 0) );

    test_str(value, "0");
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_null_as_unsigned(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);
    test_ok( ecs_meta_set_uint(&cur, 0) );

    test_str(value, "0");
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_bool(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_bool(&cur, true) );
    test_str(value, "true");

    test_ok( ecs_meta_set_bool(&cur, false) );
    test_str(value, "false");
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_char(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_char(&cur, 'a') );
    test_str(value, "a");

    test_ok( ecs_meta_set_char(&cur, '-') );
    test_str(value, "-");
    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_signed(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_int(&cur, 0) );
    test_str(value, "0");

    test_ok( ecs_meta_set_int(&cur, 10) );
    test_str(value, "10");

    test_ok( ecs_meta_set_int(&cur, -10) );
    test_str(value, "-10");

    test_ok( ecs_meta_set_int(&cur, INT64_MAX) );
    test_str(value, "9223372036854775807");

    test_ok( ecs_meta_set_int(&cur, INT64_MIN) );
    test_str(value, "-9223372036854775808");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_unsigned(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_uint(&cur, 0) );
    test_str(value, "0");

    test_ok( ecs_meta_set_uint(&cur, 10) );
    test_str(value, "10");

    test_ok( ecs_meta_set_uint(&cur, UINT64_MAX) );
    test_str(value, "18446744073709551615");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_float(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_float(&cur, 0) );
    test_str(value, "0");

    test_ok( ecs_meta_set_float(&cur, 10) );
    test_str(value, "10");

    test_ok( ecs_meta_set_float(&cur, 10.5) );
    test_str(value, "10.5");

    test_ok( ecs_meta_set_float(&cur, 100000) );
    test_str(value, "1e5");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_string(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_string(&cur, 0) );
    test_str(value, NULL);

    test_ok( ecs_meta_set_string(&cur, "Hello World") );
    test_str(value, "Hello World");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_string_literal(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_fail( ecs_meta_set_string_literal(&cur, 0) );

    test_ok( ecs_meta_set_string_literal(&cur, "\"Hello World\"") );
    test_str(value, "Hello World");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_entity(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_entity(&cur, 0) );
    test_str(value, "#0");

    test_ok( ecs_meta_set_entity(&cur, EcsFlecsCore) );
    test_str(value, "flecs.core");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_string_to_id(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("Hello");

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    test_ok( ecs_meta_set_id(&cur, 0) );
    test_str(value, "#0");

    test_ok( ecs_meta_set_id(&cur, EcsFlecsCore) );
    test_str(value, "flecs.core");

    test_ok( ecs_meta_set_id(&cur, ecs_childof(EcsFlecsCore)) );
    test_str(value, "(ChildOf,flecs.core)");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_set_entity_as_signed(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;
    ecs_entity_t e = ecs_new(world);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_ok( ecs_meta_set_int(&cur, (int64_t)e) );

    test_uint(value, e);

    ecs_fini(world);
}

void Cursor_set_entity_as_unsigned(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;
    ecs_entity_t e = ecs_new(world);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_ok( ecs_meta_set_uint(&cur, e) );

    test_uint(value, e);

    ecs_fini(world);
}

void Cursor_set_entity_as_signed_out_of_range(void) {
    ecs_log_set_level(-4);
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_fail( ecs_meta_set_int(&cur, -10) );

    test_uint(value, 0);

    ecs_fini(world);
}

void Cursor_set_id_as_signed(void) {
    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;
    ecs_id_t e = ecs_new(world);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_ok( ecs_meta_set_int(&cur, (int64_t)e) );

    test_uint(value, e);

    ecs_fini(world);
}

void Cursor_set_id_as_unsigned(void) {
    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;
    ecs_id_t e = ecs_new(world);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_ok( ecs_meta_set_uint(&cur, e) );

    test_uint(value, e);

    ecs_fini(world);
}

void Cursor_set_id_as_signed_out_of_range(void) {
    ecs_log_set_level(-4);
    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_fail( ecs_meta_set_int(&cur, -10) );

    test_uint(value, 0);

    ecs_fini(world);
}

void Cursor_set_str_to_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_bool_t value = false;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_bool_t), &value);
    test_ok( ecs_meta_set_string(&cur, "true") );

    test_bool(value, true);

    cur = ecs_meta_cursor(world, ecs_id(ecs_bool_t), &value);
    test_ok( ecs_meta_set_string(&cur, "false") );

    test_bool(value, false);

    ecs_fini(world);
}

void Cursor_set_str_to_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_char_t value = false;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_char_t), &value);
    test_ok( ecs_meta_set_string(&cur, "10") );

    test_int(value, '1');

    ecs_fini(world);
}

void Cursor_set_str_literal_to_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_char_t value = false;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_char_t), &value);
    test_ok( ecs_meta_set_string_literal(&cur, "\"a\"") );

    test_int(value, 'a');

    ecs_fini(world);
}

void Cursor_set_str_to_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_i8_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
    test_ok( ecs_meta_set_string(&cur, "20") );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_str_to_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_i16_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i16_t), &value);
    test_ok( ecs_meta_set_string(&cur, "20") );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_str_to_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_i32_t value = 10;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
    test_ok( ecs_meta_set_string(&cur, "20") );

    test_int(value, 20);

    ecs_fini(world);
}

void Cursor_set_str_to_i64(void) {
    ecs_world_t *world = ecs_init();

    {
        ecs_i64_t value = 10;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "20") );
        test_int(value, 20);
    }

    {
        ecs_i64_t value = 10;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "2366700781656087864") );
        test_int(value, 2366700781656087864);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_u64(void) {
    ecs_world_t *world = ecs_init();

    {
        ecs_u64_t value = 10;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "20") );
        test_uint(value, 20);
    }

    {
        ecs_u64_t value = 10;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "2366700781656087864") );
        test_uint(value, 2366700781656087864);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_f32_t value = 10.5;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_f32_t), &value);
    test_ok( ecs_meta_set_string(&cur, "20.5") );

    test_flt(value, 20.5);

    ecs_fini(world);
}

void Cursor_set_str_to_f64(void) {
    ecs_world_t *world = ecs_init();

    ecs_f64_t value = 10.5;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_f64_t), &value);
    test_ok( ecs_meta_set_string(&cur, "20.5") );

    test_flt(value, 20.5);

    ecs_fini(world);
}

void Cursor_set_str_to_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_ok( ecs_meta_set_string(&cur, "flecs.core") );

    test_uint(value, EcsFlecsCore);

    ecs_fini(world);
}

void Cursor_set_str_to_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_ok( ecs_meta_set_string(&cur, "flecs.core") );

    test_uint(value, EcsFlecsCore);

    ecs_fini(world);
}

void Cursor_set_str_to_invalid_bool(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_bool_t value = false;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_bool_t), &value);
    test_fail( ecs_meta_set_string(&cur, "foo") );

    test_bool(value, false);

    ecs_fini(world);
}

void Cursor_set_str_to_invalid_entity(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_entity_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_entity_t), &value);
    test_fail( ecs_meta_set_string(&cur, "flops.core") );

    test_uint(value, 0);

    ecs_fini(world);
}

void Cursor_set_str_to_invalid_id(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_id_t value = 0;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_id_t), &value);
    test_fail( ecs_meta_set_string(&cur, "flops.core") );

    test_uint(value, 0);

    ecs_fini(world);
}

void Cursor_set_str_to_u8_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_u8_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u8_t), &value);
        test_fail( ecs_meta_set_string(&cur, "256") );
        test_uint(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u8_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-1") );
        test_uint(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_i8_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_i8_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
        test_fail( ecs_meta_set_string(&cur, "128") );
        test_int(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-129") );
        test_int(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_byte_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_byte_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_byte_t), &value);
        test_fail( ecs_meta_set_string(&cur, "256") );
        test_uint(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_byte_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-1") );
        test_uint(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_u16_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_u16_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u16_t), &value);
        test_fail( ecs_meta_set_string(&cur, "65536") );
        test_uint(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u16_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-1") );
        test_uint(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_i16_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_i16_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i16_t), &value);
        test_fail( ecs_meta_set_string(&cur, "32768") );
        test_int(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i16_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-32769") );
        test_int(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_u32_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_u32_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u32_t), &value);
        test_fail( ecs_meta_set_string(&cur, "4294967296") );
        test_uint(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u32_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-1") );
        test_uint(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_i32_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_i32_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
        test_fail( ecs_meta_set_string(&cur, "2147483648") );
        test_int(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-2147483649") );
        test_int(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_u64_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_u64_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_fail( ecs_meta_set_string(&cur, "18446744073709551616") );
        test_uint(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-1") );
        test_uint(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_i64_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_i64_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
        test_fail( ecs_meta_set_string(&cur, "9223372036854775808") );
        test_int(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-9223372036854775809") );
        test_int(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_uptr_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_uptr_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_uptr_t), &value);
        test_fail( ecs_meta_set_string(&cur, "18446744073709551616") );
        test_uint(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_uptr_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-1") );
        test_uint(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_iptr_out_of_range(void) {
    ecs_log_set_level(-4);

    ecs_world_t *world = ecs_init();

    ecs_iptr_t value = 10;

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_iptr_t), &value);
        test_fail( ecs_meta_set_string(&cur, "9223372036854775808") );
        test_int(value, 10);
    }

    {
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_iptr_t), &value);
        test_fail( ecs_meta_set_string(&cur, "-9223372036854775809") );
        test_int(value, 10);
    }

    ecs_fini(world);
}

void Cursor_set_str_to_int_bounds(void) {
    ecs_world_t *world = ecs_init();

    {
        ecs_u8_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u8_t), &value);
        test_ok( ecs_meta_set_string(&cur, "255") );
        test_uint(value, 255);
    }

    {
        ecs_i8_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
        test_ok( ecs_meta_set_string(&cur, "-128") );
        test_int(value, -128);
    }

    {
        ecs_i8_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i8_t), &value);
        test_ok( ecs_meta_set_string(&cur, "127") );
        test_int(value, 127);
    }

    {
        ecs_byte_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_byte_t), &value);
        test_ok( ecs_meta_set_string(&cur, "255") );
        test_uint(value, 255);
    }

    {
        ecs_u16_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u16_t), &value);
        test_ok( ecs_meta_set_string(&cur, "65535") );
        test_uint(value, 65535);
    }

    {
        ecs_i16_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i16_t), &value);
        test_ok( ecs_meta_set_string(&cur, "-32768") );
        test_int(value, -32768);
    }

    {
        ecs_i16_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i16_t), &value);
        test_ok( ecs_meta_set_string(&cur, "32767") );
        test_int(value, 32767);
    }

    {
        ecs_u32_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u32_t), &value);
        test_ok( ecs_meta_set_string(&cur, "4294967295") );
        test_uint(value, 4294967295u);
    }

    {
        ecs_i32_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
        test_ok( ecs_meta_set_string(&cur, "-2147483648") );
        test_int(value, INT32_MIN);
    }

    {
        ecs_i32_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &value);
        test_ok( ecs_meta_set_string(&cur, "2147483647") );
        test_int(value, INT32_MAX);
    }

    {
        ecs_u64_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "18446744073709551615") );
        test_uint(value, UINT64_MAX);
    }

    {
        ecs_i64_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "-9223372036854775808") );
        test_int(value, INT64_MIN);
    }

    {
        ecs_i64_t value = 0;
        ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &value);
        test_ok( ecs_meta_set_string(&cur, "9223372036854775807") );
        test_int(value, INT64_MAX);
    }

    ecs_fini(world);
}

void Cursor_struct_set_i32(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );

    test_int(value.x, 10);

    ecs_fini(world);
}

void Cursor_struct_set_i32_i32(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.x, 10);
    test_int(value.y, 20);

    ecs_fini(world);
}

void Cursor_struct_set_i32_i32_i32(void) {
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
            {"z", ecs_id(ecs_i32_t)},
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 30) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.x, 10);
    test_int(value.y, 20);
    test_int(value.z, 30);

    ecs_fini(world);
}

void Cursor_struct_set_bool(void) {
    typedef struct {
        ecs_bool_t x;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );

    test_bool(value.x, true);

    ecs_fini(world);
}

void Cursor_struct_set_bool_bool(void) {
    typedef struct {
        ecs_bool_t x;
        ecs_bool_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, false) );
    test_ok( ecs_meta_pop(&cur) );

    test_bool(value.x, true);
    test_bool(value.y, false);

    cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_bool(&cur, false) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_pop(&cur) );

    test_bool(value.x, false);
    test_bool(value.y, true);

    ecs_fini(world);
}

void Cursor_struct_set_bool_bool_bool(void) {
    typedef struct {
        ecs_bool_t x;
        ecs_bool_t y;
        ecs_bool_t z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_bool_t)},
            {"z", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, false) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_pop(&cur) );

    test_bool(value.x, true);
    test_bool(value.y, false);
    test_bool(value.z, true);

    ecs_fini(world);
}

void Cursor_struct_set_bool_bool_i32_bool(void) {
    typedef struct {
        ecs_bool_t x;
        ecs_bool_t y;
        ecs_i32_t z;
        ecs_bool_t w;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_bool_t)},
            {"z", ecs_id(ecs_i32_t)},
            {"w", ecs_id(ecs_bool_t)},
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, false) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_pop(&cur) );

    test_bool(value.x, true);
    test_bool(value.y, false);
    test_int(value.z, 10);
    test_bool(value.w, true);

    ecs_fini(world);
}

void Cursor_struct_nested_i32(void) {
    typedef struct {
        ecs_i32_t x;
    } N1;

    typedef struct {
        N1 n_1;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(n1 != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);

    ecs_fini(world);
}

void Cursor_struct_2_nested_1_i32_2_i32(void) {
    typedef struct {
        ecs_i32_t x;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(n1 != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_2.x, 20);

    ecs_fini(world);
}

void Cursor_struct_2_nested_1_i32_i32_2_i32_i32(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(n1 != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 30) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 40) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_2_nested_1_i32_i32_2_i32_i32_w_padding_members(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        bool p1;
        N1 n_1;
        bool p2;
        N1 n_2;
        bool p3;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(n1 != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"p1", ecs_id(ecs_bool_t)},
            {"n_1", n1},
            {"p2", ecs_id(ecs_bool_t)},
            {"n_2", n1},
            {"p3", ecs_id(ecs_bool_t)},
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_set_int(&cur, 30) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_int(&cur, 40) );
    test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_pop(&cur) );

    test_bool(value.p1, true);
    test_bool(value.p2, true);
    test_bool(value.p3, true);

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_set_array_i32_3(void) {
    typedef struct {
        ecs_i32_t x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 30) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.x[0], 10);
    test_int(value.x[1], 20);
    test_int(value.x[2], 30);

    ecs_fini(world);
}

void Cursor_struct_set_2_array_i32_3(void) {
    typedef struct {
        ecs_i32_t x[3];
        ecs_i32_t y[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3},
            {"y", ecs_id(ecs_i32_t), 3}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 30) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 50) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 60) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.x[0], 10);
    test_int(value.x[1], 20);
    test_int(value.x[2], 30);

    test_int(value.y[0], 40);
    test_int(value.y[1], 50);
    test_int(value.y[2], 60);

    ecs_fini(world);
}

void Cursor_struct_set_2_array_i32_3_w_padding_members(void) {
    typedef struct {
        ecs_bool_t p1;
        ecs_i32_t x[3];
        ecs_bool_t p2;
        ecs_i32_t y[3];
        ecs_bool_t p3;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"p1", ecs_id(ecs_bool_t)},
            {"x", ecs_id(ecs_i32_t), 3},
            {"p2", ecs_id(ecs_bool_t)},
            {"y", ecs_id(ecs_i32_t), 3},
            {"p3", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_set_bool(&cur, true) );
        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 30) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );
        test_ok( ecs_meta_set_bool(&cur, true) );
        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 50) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 60) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );
        test_ok( ecs_meta_set_bool(&cur, true) );
    test_ok( ecs_meta_pop(&cur) );

    test_bool(value.p1, true);
    test_bool(value.p2, true);
    test_bool(value.p3, true);

    test_int(value.x[0], 10);
    test_int(value.x[1], 20);
    test_int(value.x[2], 30);

    test_int(value.y[0], 40);
    test_int(value.y[1], 50);
    test_int(value.y[2], 60);

    ecs_fini(world);
}

void Cursor_struct_set_array_w_struct_i32(void) {
    typedef struct {
        ecs_i32_t x;
    } N1;

    typedef struct {
        N1 n_1[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1, 3}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 30) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0].x, 10);
    test_int(value.n_1[1].x, 20);
    test_int(value.n_1[2].x, 30);

    ecs_fini(world);
}

void Cursor_struct_set_2_array_w_struct_i32(void) {
    typedef struct {
        ecs_i32_t x;
    } N1;

    typedef struct {
        N1 n_1[3];
        N1 n_2[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1, 3},
            {"n_2", n1, 3}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 30) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 50) );
            test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 60) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0].x, 10);
    test_int(value.n_1[1].x, 20);
    test_int(value.n_1[2].x, 30);

    test_int(value.n_2[0].x, 40);
    test_int(value.n_2[1].x, 50);
    test_int(value.n_2[2].x, 60);

    ecs_fini(world);
}

void Cursor_struct_set_array_w_struct_w_array_i32(void) {
    typedef struct {
        ecs_i32_t x[3];
    } N1;

    typedef struct {
        N1 n_1[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1, 3}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 10) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 11) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 12) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 20) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 21) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 22) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 30) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 31) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 32) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0].x[0], 10);
    test_int(value.n_1[0].x[1], 11);
    test_int(value.n_1[0].x[2], 12);

    test_int(value.n_1[1].x[0], 20);
    test_int(value.n_1[1].x[1], 21);
    test_int(value.n_1[1].x[2], 22);

    test_int(value.n_1[2].x[0], 30);
    test_int(value.n_1[2].x[1], 31);
    test_int(value.n_1[2].x[2], 32);

    ecs_fini(world);
}

void Cursor_struct_set_2_array_w_struct_w_array_i32(void) {
    typedef struct {
        ecs_i32_t x[3];
    } N1;

    typedef struct {
        N1 n_1[3];
        N1 n_2[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1, 3},
            {"n_2", n1, 3}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 10) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 11) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 12) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 20) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 21) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 22) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 30) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 31) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 32) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 40) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 41) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 42) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 50) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 51) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 52) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_push(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 60) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 61) );
                    test_ok( ecs_meta_next(&cur) );
                    test_ok( ecs_meta_set_int(&cur, 62) );
                test_ok( ecs_meta_pop(&cur) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0].x[0], 10);
    test_int(value.n_1[0].x[1], 11);
    test_int(value.n_1[0].x[2], 12);

    test_int(value.n_1[1].x[0], 20);
    test_int(value.n_1[1].x[1], 21);
    test_int(value.n_1[1].x[2], 22);

    test_int(value.n_1[2].x[0], 30);
    test_int(value.n_1[2].x[1], 31);
    test_int(value.n_1[2].x[2], 32);

    test_int(value.n_2[0].x[0], 40);
    test_int(value.n_2[0].x[1], 41);
    test_int(value.n_2[0].x[2], 42);

    test_int(value.n_2[1].x[0], 50);
    test_int(value.n_2[1].x[1], 51);
    test_int(value.n_2[1].x[2], 52);

    test_int(value.n_2[2].x[0], 60);
    test_int(value.n_2[2].x[1], 61);
    test_int(value.n_2[2].x[2], 62);

    ecs_fini(world);
}

void Cursor_struct_member_i32(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_member(&cur, "x"));
    test_ok( ecs_meta_set_int(&cur, 10) );

    test_int(value.x, 10);

    ecs_fini(world);
}

void Cursor_struct_member_i32_i32(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_member(&cur, "x"));
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_member(&cur, "y"));
    test_ok( ecs_meta_set_int(&cur, 20) );

    test_int(value.x, 10);
    test_int(value.y, 20);

    ecs_fini(world);
}

void Cursor_struct_member_i32_i32_reverse(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_member(&cur, "y"));
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_member(&cur, "x"));
    test_ok( ecs_meta_set_int(&cur, 10) );

    test_int(value.x, 10);
    test_int(value.y, 20);

    ecs_fini(world);
}

void Cursor_struct_member_nested_i32_i32(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_member(&cur, "n_1"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_member(&cur, "y"));
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_member(&cur, "x"));
            test_ok( ecs_meta_set_int(&cur, 10) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);

    ecs_fini(world);
}

void Cursor_struct_member_2_nested_i32_i32(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_member(&cur, "n_1"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_member(&cur, "y"));
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_member(&cur, "x"));
            test_ok( ecs_meta_set_int(&cur, 10) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_member(&cur, "n_2"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_member(&cur, "y"));
            test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_member(&cur, "x"));
            test_ok( ecs_meta_set_int(&cur, 30) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_member_2_nested_i32_i32_reverse(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_member(&cur, "n_2"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_member(&cur, "y"));
            test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_member(&cur, "x"));
            test_ok( ecs_meta_set_int(&cur, 30) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_member(&cur, "n_1"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_member(&cur, "y"));
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_member(&cur, "x"));
            test_ok( ecs_meta_set_int(&cur, 10) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_dotmember(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_dotmember(&cur, "n_1.y"));
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_dotmember(&cur, "n_1.x"));
    test_ok( ecs_meta_set_int(&cur, 10) );

    test_ok( ecs_meta_dotmember(&cur, "n_2.y"));
    test_ok( ecs_meta_set_int(&cur, 40) );
    test_ok( ecs_meta_dotmember(&cur, "n_2.x"));
    test_ok( ecs_meta_set_int(&cur, 30) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_dotmember_assign_twice(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_dotmember(&cur, "n_1.y"));
    test_ok( ecs_meta_set_int(&cur, 20) );
    test_ok( ecs_meta_set_int(&cur, 25) );
    test_ok( ecs_meta_dotmember(&cur, "n_1.x"));
    test_ok( ecs_meta_set_int(&cur, 10) );
    test_ok( ecs_meta_set_int(&cur, 15) );

    test_ok( ecs_meta_dotmember(&cur, "n_2.y"));
    test_ok( ecs_meta_set_int(&cur, 40) );
    test_ok( ecs_meta_set_int(&cur, 45) );
    test_ok( ecs_meta_dotmember(&cur, "n_2.x"));
    test_ok( ecs_meta_set_int(&cur, 30) );
    test_ok( ecs_meta_set_int(&cur, 35) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 15);
    test_int(value.n_1.y, 25);
    test_int(value.n_2.x, 35);
    test_int(value.n_2.y, 45);

    ecs_fini(world);
}

void Cursor_struct_member_after_dotmember(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_dotmember(&cur, "n_2.y"));
        test_ok( ecs_meta_set_int(&cur, 40) );
        test_ok( ecs_meta_dotmember(&cur, "n_2.x"));
        test_ok( ecs_meta_set_int(&cur, 30) );

        test_ok( ecs_meta_member(&cur, "n_1"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_member(&cur, "y"));
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_member(&cur, "x"));
            test_ok( ecs_meta_set_int(&cur, 10) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_next_after_dotmember(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_dotmember(&cur, "n_1.x"));
        test_str(ecs_meta_get_member(&cur), "x");
        test_ok( ecs_meta_set_int(&cur, 10) );
        test_ok( ecs_meta_dotmember(&cur, "n_1.y"));
        test_str(ecs_meta_get_member(&cur), "y");
        test_ok( ecs_meta_set_int(&cur, 20) );

        test_ok( ecs_meta_next(&cur) );
        test_str(ecs_meta_get_member(&cur), "n_2");
        test_ok( ecs_meta_push(&cur) );
            test_str(ecs_meta_get_member(&cur), "x");
            test_ok( ecs_meta_set_int(&cur, 30) );
            test_ok( ecs_meta_next(&cur) );
            test_str(ecs_meta_get_member(&cur), "y");
            test_ok( ecs_meta_set_int(&cur, 40) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void Cursor_struct_pop_after_dotmember(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N2;

    typedef struct {
        N2 n_1;
        N2 n_2;
    } N1;

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n2 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N2"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"n_1", n2},
            {"n_2", n2}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1},
        }
    });

    T value = {{{0, 0},{0, 0}}, {{0, 0},{0, 0}}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_member(&cur, "n_2"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_dotmember(&cur, "n_2.y"));
            test_ok( ecs_meta_set_int(&cur, 80) );
            test_ok( ecs_meta_dotmember(&cur, "n_2.x"));
            test_ok( ecs_meta_set_int(&cur, 70) );
            test_ok( ecs_meta_dotmember(&cur, "n_1.y"));
            test_ok( ecs_meta_set_int(&cur, 60) );
            test_ok( ecs_meta_dotmember(&cur, "n_1.x"));
            test_ok( ecs_meta_set_int(&cur, 50) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_member(&cur, "n_1"));
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_dotmember(&cur, "n_2.y"));
            test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_dotmember(&cur, "n_2.x"));
            test_ok( ecs_meta_set_int(&cur, 30) );
            test_ok( ecs_meta_dotmember(&cur, "n_1.y"));
            test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_dotmember(&cur, "n_1.x"));
            test_ok( ecs_meta_set_int(&cur, 10) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1.n_1.x, 10);
    test_int(value.n_1.n_1.y, 20);
    test_int(value.n_1.n_2.x, 30);
    test_int(value.n_1.n_2.y, 40);

    test_int(value.n_2.n_1.x, 50);
    test_int(value.n_2.n_1.y, 60);
    test_int(value.n_2.n_2.x, 70);
    test_int(value.n_2.n_2.y, 80);

    ecs_fini(world);
}

void Cursor_struct_w_array_type_i32_i32(void) {
    typedef int32_t N1[2];

    typedef struct {
        N1 n_1;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "vec2"}),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1}
        }
    });

    T value = {{ 0 }};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 20) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0], 10);
    test_int(value.n_1[1], 20);

    ecs_fini(world);
}

void Cursor_struct_w_array_type_struct(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef N1 A1[2];

    typedef struct {
        A1 n_1;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(n1 != 0);

    ecs_entity_t a1 = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A1"}),
        .type = n1,
        .count = 2
    });

    test_assert(a1 != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", a1}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 10) );
                test_ok( ecs_meta_next(&cur) );
                test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 30) );
                test_ok( ecs_meta_next(&cur) );
                test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0].x, 10);
    test_int(value.n_1[0].y, 20);
    test_int(value.n_1[1].x, 30);
    test_int(value.n_1[1].y, 40);

    ecs_fini(world);
}

void Cursor_struct_w_2_array_type_i32_i32(void) {
    typedef int32_t N1[2];

    typedef struct {
        N1 n_1;
        N1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "vec2"}),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
            {"n_2", n1}
        }
    });

    T value = {{ 0 }};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 10) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 20) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_set_int(&cur, 30) );
            test_ok( ecs_meta_next(&cur) );
            test_ok( ecs_meta_set_int(&cur, 40) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0], 10);
    test_int(value.n_1[1], 20);
    test_int(value.n_2[0], 30);
    test_int(value.n_2[1], 40);

    ecs_fini(world);
}

void Cursor_struct_w_2_array_type_struct(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef N1 A1[2];

    typedef struct {
        A1 n_1;
        A1 n_2;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n1 = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N1"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(n1 != 0);

    ecs_entity_t a1 = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "A1"}),
        .type = n1,
        .count = 2
    });

    test_assert(a1 != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", a1},
            {"n_2", a1}
        }
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 10) );
                test_ok( ecs_meta_next(&cur) );
                test_ok( ecs_meta_set_int(&cur, 20) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 30) );
                test_ok( ecs_meta_next(&cur) );
                test_ok( ecs_meta_set_int(&cur, 40) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );

        test_ok( ecs_meta_next(&cur) );

        test_ok( ecs_meta_push(&cur) );
            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 50) );
                test_ok( ecs_meta_next(&cur) );
                test_ok( ecs_meta_set_int(&cur, 60) );
            test_ok( ecs_meta_pop(&cur) );

            test_ok( ecs_meta_next(&cur) );

            test_ok( ecs_meta_push(&cur) );
                test_ok( ecs_meta_set_int(&cur, 70) );
                test_ok( ecs_meta_next(&cur) );
                test_ok( ecs_meta_set_int(&cur, 80) );
            test_ok( ecs_meta_pop(&cur) );
        test_ok( ecs_meta_pop(&cur) );
    test_ok( ecs_meta_pop(&cur) );

    test_int(value.n_1[0].x, 10);
    test_int(value.n_1[0].y, 20);
    test_int(value.n_1[1].x, 30);
    test_int(value.n_1[1].y, 40);

    test_int(value.n_2[0].x, 50);
    test_int(value.n_2[0].y, 60);
    test_int(value.n_2[1].x, 70);
    test_int(value.n_2[1].y, 80);

    ecs_fini(world);
}

void Cursor_array_i32_3(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a[3];
    } T;

    ecs_entity_t t = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    T value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));

    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));

    test_int(value.a[0], 10);
    test_int(value.a[1], 20);
    test_int(value.a[2], 30);

    test_int(0, ecs_meta_pop(&cur));

    ecs_fini(world);
}

void Cursor_array_struct_3(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y;
    } N;

    typedef struct {
        N a[2];
    } T;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .type = n,
        .count = 2
    });

    T value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));

        test_int(0, ecs_meta_next(&cur));

        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.a[0].x, 10);
    test_int(value.a[0].y, 20);
    test_int(value.a[1].x, 30);
    test_int(value.a[1].y, 40);

    ecs_fini(world);
}

void Cursor_array_move_primitive(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a[3];
    } T;

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"a", ecs_id(ecs_i32_t), 3}
        }
    });


    T value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_push(&cur));

    test_int(0, ecs_meta_elem(&cur, 2));
    test_int(0, ecs_meta_set_int(&cur, 10));

    test_int(value.a[0], 0);
    test_int(value.a[1], 0);
    test_int(value.a[2], 10);

    test_int(0, ecs_meta_elem(&cur, 0));
    test_int(0, ecs_meta_set_int(&cur, 20));

    test_int(value.a[0], 20);
    test_int(value.a[1], 0);
    test_int(value.a[2], 10);

    test_int(0, ecs_meta_elem(&cur, 1));
    test_int(0, ecs_meta_set_int(&cur, 30));

    test_int(value.a[0], 20);
    test_int(value.a[1], 30);
    test_int(value.a[2], 10);
    
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    ecs_fini(world);
}

void Cursor_array_move_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N;

    typedef struct {
        N a[3];
    } T;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"a", n, 3}
        }
    });


    T value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_push(&cur));

            test_int(0, ecs_meta_elem(&cur, 2));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 10));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_pop(&cur));

            test_int(value.a[0].x, 0);
            test_int(value.a[0].y, 0);
            test_int(value.a[1].x, 0);
            test_int(value.a[1].y, 0);
            test_int(value.a[2].x, 10);
            test_int(value.a[2].y, 20);

            test_int(0, ecs_meta_elem(&cur, 0));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 30));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_pop(&cur));

            test_int(value.a[0].x, 30);
            test_int(value.a[0].y, 40);
            test_int(value.a[1].x, 0);
            test_int(value.a[1].y, 0);
            test_int(value.a[2].x, 10);
            test_int(value.a[2].y, 20);

            test_int(0, ecs_meta_elem(&cur, 1));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 50));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 60));
            test_int(0, ecs_meta_pop(&cur));

            test_int(value.a[0].x, 30);
            test_int(value.a[0].y, 40);
            test_int(value.a[1].x, 50);
            test_int(value.a[1].y, 60);
            test_int(value.a[2].x, 10);
            test_int(value.a[2].y, 20);
        
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    ecs_fini(world);
}

void Cursor_array_move_out_of_range(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t a[3];
    } T;

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"a", ecs_id(ecs_i32_t), 3}
        }
    });

    T value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_push(&cur));
    
    test_assert(0 == ecs_meta_elem(&cur, 0)); /* Sanity check */
    test_assert(0 == ecs_meta_elem(&cur, 2)); /* Sanity check */

    ecs_log_set_level(-4);

    test_assert(0 != ecs_meta_elem(&cur, -1));
    test_assert(0 != ecs_meta_elem(&cur, 3));
    
    ecs_log_set_level(-1);
    
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    ecs_fini(world);
}

void Cursor_vector_i32_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 0);
    test_assert(value.array == NULL);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_i32_1(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 1);
    test_assert(value.array != NULL);
    test_int(((int32_t*)value.array)[0], 10);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_i32_1_next(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 2);
    test_assert(value.array != NULL);
    test_int(((int32_t*)value.array)[0], 10);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 3);
    test_assert(value.array != NULL);
    test_int(((int32_t*)value.array)[0], 10);
    test_int(((int32_t*)value.array)[1], 20);
    test_int(((int32_t*)value.array)[2], 30);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_i32_empty_after_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 3);
    test_assert(value.array != NULL);
    test_int(((int32_t*)value.array)[0], 10);
    test_int(((int32_t*)value.array)[1], 20);
    test_int(((int32_t*)value.array)[2], 30);

    cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 0);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_struct_3(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y;
    } N;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, {.name = "T"}),
        .type = n,
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));

        test_int(0, ecs_meta_next(&cur));

        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 2);
    test_assert(value.array != NULL);

    test_int(((N*)value.array)[0].x, 10);
    test_int(((N*)value.array)[0].y, 20);
    test_int(((N*)value.array)[1].x, 30);
    test_int(((N*)value.array)[1].y, 40);
    
    ecs_os_free(value.array);

    ecs_fini(world);
}

typedef struct {
    char *name;
    int32_t value;
} StringElem;

static int string_elem_ctor_count = 0;
static int string_elem_dtor_count = 0;

static void StringElem_ctor(
    void *ptr, int32_t count, const ecs_type_info_t *ti)
{
    (void)ti;
    ecs_os_memset(ptr, 0, ECS_SIZEOF(StringElem) * count);
    string_elem_ctor_count += count;
}

static void StringElem_dtor(
    void *ptr, int32_t count, const ecs_type_info_t *ti)
{
    (void)ti;
    StringElem *elems = ptr;
    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_os_free(elems[i].name);
        elems[i].name = NULL;
        string_elem_dtor_count ++;
    }
}

static ecs_entity_t define_StringElem(ecs_world_t *world) {
    ECS_COMPONENT(world, StringElem);

    ecs_struct(world, {
        .entity = ecs_id(StringElem),
        .members = {
            {"name", ecs_id(ecs_string_t)},
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    return ecs_id(StringElem);
}

static ecs_entity_t define_StringElem_vector(ecs_world_t *world, ecs_entity_t elem) {
    return ecs_vector(world, {
        .entity = ecs_entity(world, {.name = "T"}),
        .type = elem
    });
}

static void fill_string_vector(
    ecs_world_t *world,
    ecs_entity_t t,
    ecs_vec_t *value,
    int32_t count,
    bool set_value)
{
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, value);
    test_int(0, ecs_meta_push(&cur));

    int32_t i;
    for (i = 0; i < count; i ++) {
        char name[32];
        ecs_os_snprintf(name, sizeof(name), "elem_%d", i);

        if (i) {
            test_int(0, ecs_meta_next(&cur));
        }

        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_string(&cur, name));
        if (set_value) {
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, i));
        }
        test_int(0, ecs_meta_pop(&cur));
    }

    test_int(0, ecs_meta_pop(&cur));
}

static void verify_string_vector(
    ecs_vec_t *value, int32_t count, bool set_value)
{
    test_int(value->count, count);
    test_assert(value->array != NULL);

    StringElem *elems = value->array;
    int32_t i;
    for (i = 0; i < count; i ++) {
        char name[32];
        ecs_os_snprintf(name, sizeof(name), "elem_%d", i);
        test_str(elems[i].name, name);
        test_int(elems[i].value, set_value ? i : 0);
    }
}

static void free_string_vector(ecs_vec_t *value) {
    StringElem *elems = value->array;
    int32_t i;
    for (i = 0; i < value->count; i ++) {
        ecs_os_free(elems[i].name);
        elems[i].name = NULL;
    }
}

void Cursor_vector_struct_w_string_grow(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t elem = define_StringElem(world);
    ecs_entity_t t = define_StringElem_vector(world, elem);

    ecs_vec_t value = {0};

    fill_string_vector(world, t, &value, 200, false);
    verify_string_vector(&value, 200, false);

    free_string_vector(&value);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_struct_w_string_grow_after_shrink(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t elem = define_StringElem(world);
    ecs_entity_t t = define_StringElem_vector(world, elem);

    ecs_vec_t value = {0};

    fill_string_vector(world, t, &value, 200, true);
    verify_string_vector(&value, 200, true);
    free_string_vector(&value);

    fill_string_vector(world, t, &value, 50, true);
    verify_string_vector(&value, 50, true);
    free_string_vector(&value);

    fill_string_vector(world, t, &value, 300, true);
    verify_string_vector(&value, 300, true);
    free_string_vector(&value);

    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_struct_w_ctor_grow(void) {
    ecs_world_t *world = ecs_init();

    string_elem_ctor_count = 0;

    ecs_entity_t elem = define_StringElem(world);

    ecs_set_hooks_id(world, elem, &(ecs_type_hooks_t){
        .ctor = StringElem_ctor
    });

    ecs_entity_t t = define_StringElem_vector(world, elem);

    ecs_vec_t value = {0};

    fill_string_vector(world, t, &value, 200, true);
    verify_string_vector(&value, 200, true);
    test_int(string_elem_ctor_count, 200);

    free_string_vector(&value);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_struct_w_dtor_grow_shrink(void) {
    ecs_world_t *world = ecs_init();

    string_elem_ctor_count = 0;
    string_elem_dtor_count = 0;

    ecs_entity_t elem = define_StringElem(world);

    ecs_set_hooks_id(world, elem, &(ecs_type_hooks_t){
        .ctor = StringElem_ctor,
        .dtor = StringElem_dtor
    });

    ecs_entity_t t = define_StringElem_vector(world, elem);

    ecs_vec_t value = {0};

    fill_string_vector(world, t, &value, 200, true);
    verify_string_vector(&value, 200, true);
    test_int(string_elem_ctor_count, 200);
    test_int(string_elem_dtor_count, 0);

    fill_string_vector(world, t, &value, 50, true);
    verify_string_vector(&value, 50, true);
    test_int(string_elem_dtor_count, 150);

    const ecs_type_info_t *ti = ecs_get_type_info(world, elem);
    ti->hooks.dtor(value.array, value.count, ti);
    test_int(string_elem_dtor_count, 200);

    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_move_primitive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));

    test_int(0, ecs_meta_elem(&cur, 2));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_elem(&cur, 0));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_elem(&cur, 1));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 3);
    test_assert(value.array != NULL);
    test_int(((int32_t*)value.array)[0], 20);
    test_int(((int32_t*)value.array)[1], 30);
    test_int(((int32_t*)value.array)[2], 10);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_vector_move_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t v = ecs_vector(world, {
        .type = n
    });

    ecs_vec_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, v, &value);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_elem(&cur, 2));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));

        test_int(0, ecs_meta_elem(&cur, 0));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));

        test_int(0, ecs_meta_elem(&cur, 1));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.count, 3);
    test_int(((N*)value.array)[0].x, 30);
    test_int(((N*)value.array)[0].y, 40);
    test_int(((N*)value.array)[1].x, 50);
    test_int(((N*)value.array)[1].y, 60);
    test_int(((N*)value.array)[2].x, 10);
    test_int(((N*)value.array)[2].y, 20);
    ecs_os_free(value.array);

    ecs_fini(world);
}

void Cursor_struct_w_vector_i32_3(void) {
    typedef struct {
        ecs_vec_t x;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "x", t }
        }
    });

    S value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), &value);
    
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.x.count, 3);
    test_assert(value.x.array != NULL);
    test_int(((int32_t*)value.x.array)[0], 10);
    test_int(((int32_t*)value.x.array)[1], 20);
    test_int(((int32_t*)value.x.array)[2], 30);
    ecs_os_free(value.x.array);

    ecs_fini(world);
}

void Cursor_struct_w_vector_struct_3(void) {
    typedef struct {
        ecs_vec_t x;
    } S;

    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y;
    } N;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, {.name = "T"}),
        .type = n,
    });

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "x", t }
        }
    });

    S value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), &value);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 10));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_pop(&cur));

            test_int(0, ecs_meta_next(&cur));

            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 30));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.x.count, 2);
    test_assert(value.x.array != NULL);

    test_int(((N*)value.x.array)[0].x, 10);
    test_int(((N*)value.x.array)[0].y, 20);
    test_int(((N*)value.x.array)[1].x, 30);
    test_int(((N*)value.x.array)[1].y, 40);
    
    ecs_os_free(value.x.array);

    ecs_fini(world);
}

void Cursor_struct_w_vector_move_primitive(void) {
    typedef struct {
        ecs_vec_t x;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
    });


    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "x", t }
        }
    });

    S value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), &value);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_push(&cur));

    test_int(0, ecs_meta_elem(&cur, 2));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_elem(&cur, 0));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_elem(&cur, 1));
    test_int(0, ecs_meta_set_int(&cur, 30));

    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.x.count, 3);
    test_assert(value.x.array != NULL);
    test_int(((int32_t*)value.x.array)[0], 20);
    test_int(((int32_t*)value.x.array)[1], 30);
    test_int(((int32_t*)value.x.array)[2], 10);
    ecs_os_free(value.x.array);

    ecs_fini(world);
}

void Cursor_struct_w_vector_move_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N;

    typedef struct {
        ecs_vec_t v;
    } T;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t v = ecs_vector(world, {
        .type = n
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", v}
        }
    });


    T value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_push(&cur));

            test_int(0, ecs_meta_elem(&cur, 2));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 10));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_pop(&cur));

            test_int(0, ecs_meta_elem(&cur, 0));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 30));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_pop(&cur));

            test_int(0, ecs_meta_elem(&cur, 1));
            test_int(0, ecs_meta_push(&cur));
                test_int(0, ecs_meta_set_int(&cur, 50));
                test_int(0, ecs_meta_next(&cur));
                test_int(0, ecs_meta_set_int(&cur, 60));
            test_int(0, ecs_meta_pop(&cur));
        
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(value.v.count, 3);
    test_int(((N*)value.v.array)[0].x, 30);
    test_int(((N*)value.v.array)[0].y, 40);
    test_int(((N*)value.v.array)[1].x, 50);
    test_int(((N*)value.v.array)[1].y, 60);
    test_int(((N*)value.v.array)[2].x, 10);
    test_int(((N*)value.v.array)[2].y, 20);
    ecs_os_free(value.v.array);

    ecs_fini(world);
}

typedef const char* const_string_t;

#define OpaqueType(t)\
    typedef struct { \
        t value; \
    } Opaque_##t; \
    \
    static void t##_set(void *ptr, t value) { \
        ((Opaque_##t*)ptr)->value = value; \
    }

OpaqueType(bool)
OpaqueType(char)
OpaqueType(int64_t)
OpaqueType(uint64_t)
OpaqueType(double)
OpaqueType(const_string_t)

typedef struct {
    ecs_entity_t value;
} Opaque_entity;

typedef struct {
    ecs_id_t value;
} Opaque_id;

static void Opaque_entity_set(void *ptr, ecs_world_t *world, ecs_entity_t value) {
    ((Opaque_entity*)ptr)->value = value;
}

static void Opaque_id_set(void *ptr, ecs_world_t *world, ecs_id_t value) {
    ((Opaque_id*)ptr)->value = value;
}

void Cursor_opaque_set_bool(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_bool);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_bool),
        .type.as_type = ecs_id(ecs_bool_t),
        .type.assign_bool = bool_set
    });

    Opaque_bool v = { false };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_bool), &v);
    test_int(0, ecs_meta_set_bool(&cur, true));
    test_bool(v.value, true);
    test_int(0, ecs_meta_set_bool(&cur, false));
    test_bool(v.value, false);

    ecs_fini(world);
}

void Cursor_opaque_set_char(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_char);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_char),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = char_set
    });

    Opaque_char v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_char), &v);
    test_int(0, ecs_meta_set_char(&cur, 'a'));
    test_int(v.value, 'a');
    test_int(0, ecs_meta_set_char(&cur, 'A'));
    test_int(v.value, 'A');

    ecs_fini(world);
}

void Cursor_opaque_set_int(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_int64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_int64_t),
        .type.as_type = ecs_id(ecs_i64_t),
        .type.assign_int = int64_t_set
    });

    Opaque_int64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_int64_t), &v);
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_int(&cur, -10));
    test_int(v.value, -10);

    ecs_fini(world);
}

void Cursor_opaque_set_uint(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_uint64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_uint64_t),
        .type.as_type = ecs_id(ecs_i64_t),
        .type.assign_uint = uint64_t_set
    });

    Opaque_uint64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_uint64_t), &v);
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_uint(&cur, 20));
    test_int(v.value, 20);

    ecs_fini(world);
}

void Cursor_opaque_set_float(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_double);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_double),
        .type.as_type = ecs_id(ecs_f64_t),
        .type.assign_float = double_set
    });

    Opaque_double v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_double), &v);
    test_int(0, ecs_meta_set_float(&cur, 10.5));
    test_flt(v.value, 10.5);
    test_int(0, ecs_meta_set_float(&cur, 20.5));
    test_flt(v.value, 20.5);

    ecs_fini(world);
}

static int const_string_t_serialize(const ecs_serializer_t *ser, const void *ptr) {
    char **data = ECS_CONST_CAST(char**, ptr);
    ser->value(ser, ecs_id(ecs_string_t), data);
    return 0;
}

void Cursor_opaque_get_set_string(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_const_string_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_const_string_t),
        .type.as_type = ecs_id(ecs_string_t),
        .type.assign_string = const_string_t_set,
        .type.serialize = const_string_t_serialize
    });

    Opaque_const_string_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_const_string_t), &v);
    test_int(0, ecs_meta_set_string(&cur, "Hello World"));
    test_str(v.value, "Hello World");

    const char* str = ecs_meta_get_string(&cur);
    test_str(str, "Hello World");

    ecs_fini(world);
}

void Cursor_opaque_set_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_entity);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_entity),
        .type.as_type = ecs_id(ecs_entity_t),
        .type.assign_entity = Opaque_entity_set
    });

    Opaque_entity v = { 0 };
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_entity), &v);
    test_int(0, ecs_meta_set_entity(&cur, e1));
    test_uint(v.value, e1);
    test_int(0, ecs_meta_set_entity(&cur, e2));
    test_uint(v.value, e2);

    ecs_fini(world);
}

void Cursor_opaque_set_id(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_id);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_id),
        .type.as_type = ecs_id(ecs_id_t),
        .type.assign_id = Opaque_id_set
    });

    Opaque_id v = { 0 };
    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_id), &v);
    test_int(0, ecs_meta_set_id(&cur, e1));
    test_uint(v.value, e1);
    test_int(0, ecs_meta_set_id(&cur, e2));
    test_uint(v.value, e2);

    ecs_fini(world);
}

typedef struct {
    size_t count;
    int32_t *array;
} IntVec;

static size_t IntVec_count(const void *ptr) {
    const IntVec *data = ptr;
    return data->count;
}

static void* IntVec_ensure(void *ptr, size_t index) {
    IntVec *data = ptr;
    if (data->count <= index) {
        data->count = index + 1;
        data->array = ecs_os_realloc_n(data->array, int32_t, data->count);
    }
    return &data->array[index];
}

static void IntVec_resize(void *ptr, size_t size) {
    IntVec *data = ptr;
    if (data->count != size) {
        data->count = size;
        if (!data->count) {
            ecs_os_free(data->array);
            data->array = NULL;
        } else {
            data->array = ecs_os_realloc_n(data->array, int32_t, size);
        }
    }
}

void Cursor_opaque_set_int_vec(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_entity_t vectype = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = vectype,
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 3);
    test_int(v.array[0], 10);
    test_int(v.array[1], 20);
    test_int(v.array[2], 30);

    ecs_os_free(v.array);

    ecs_fini(world);
}

void Cursor_opaque_set_int_vec_empty(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t)} ),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 0);
    test_assert(v.array == NULL);

    ecs_fini(world);
}

void Cursor_opaque_set_int_vec_wo_ensure_element(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_log_set_level(-4);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_fail(ecs_meta_set_int(&cur, 10));
    test_fail(ecs_meta_set_uint(&cur, 10));
    test_fail(ecs_meta_set_float(&cur, 10));
    test_fail(ecs_meta_set_bool(&cur, true));
    test_fail(ecs_meta_set_char(&cur, 'a'));
    test_fail(ecs_meta_set_entity(&cur, ecs_id(IntVec)));

    test_int(v.count, 0);
    test_assert(v.array == NULL);

    ecs_fini(world);
}

void Cursor_opaque_set_char_vec_wo_ensure_element(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_char_t) }),
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_log_set_level(-4);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_fail(ecs_meta_set_string_literal(&cur, "\"a\""));

    test_int(v.count, 0);
    test_assert(v.array == NULL);

    ecs_fini(world);
}

void Cursor_opaque_set_struct_value_vec_wo_ensure_element(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_entity_t s = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "CurBaseA" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = s }),
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };
    CurBaseA src = {10};

    ecs_log_set_level(-4);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_fail(ecs_meta_set_value(&cur, &(ecs_value_t){s, &src}));

    test_int(v.count, 0);
    test_assert(v.array == NULL);

    ecs_fini(world);
}

void Cursor_opaque_set_int_vec_resize_smaller(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t)} ),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 3);
    test_int(v.array[0], 10);
    test_int(v.array[1], 20);
    test_int(v.array[2], 30);

    cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 40));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 50));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 2);
    test_int(v.array[0], 40);
    test_int(v.array[1], 50);

    ecs_os_free(v.array);

    ecs_fini(world);
}

void Cursor_opaque_set_int_vec_resize_larger(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t)} ),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 3);
    test_int(v.array[0], 10);
    test_int(v.array[1], 20);
    test_int(v.array[2], 30);

    cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 40));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 50));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 60));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 70));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 4);
    test_int(v.array[0], 40);
    test_int(v.array[1], 50);
    test_int(v.array[2], 60);
    test_int(v.array[3], 70);

    ecs_os_free(v.array);

    ecs_fini(world);
}

void Cursor_opaque_set_int_vec_resize_empty(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t)} ),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 3);
    test_int(v.array[0], 10);
    test_int(v.array[1], 20);
    test_int(v.array[2], 30);

    cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 0);
    test_assert(v.array == NULL);

    ecs_fini(world);
}

typedef struct {
    int32_t value;
} Int;

typedef struct {
    size_t count;
    Int *array;
} BoxedIntVec;

static void Int_assign_int(void *ptr, int64_t value) {
    Int *data = ptr;
    data->value = value;
}

static size_t BoxedIntVec_count(const void *ptr) {
    const BoxedIntVec *data = ptr;
    return data->count;
}

static void* BoxedIntVec_ensure(void *ptr, size_t index) {
    BoxedIntVec *data = ptr;
    if (data->count <= index) {
        data->count = index + 1;
        data->array = ecs_os_realloc_n(data->array, Int, data->count);
    }
    return &data->array[index];
}

static void BoxedIntVec_resize(void *ptr, size_t size) {
    BoxedIntVec *data = ptr;
    if (data->count != size) {
        data->count = size;
        if (!data->count) {
            ecs_os_free(data->array);
            data->array = NULL;
        } else {
            data->array = ecs_os_realloc_n(data->array, Int, size);
        }
    }
}

void Cursor_opaque_set_opaque_int_vec(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, BoxedIntVec);
    ECS_COMPONENT(world, Int);

    ecs_opaque(world, {
        .entity = ecs_id(Int),
        .type.as_type = ecs_id(ecs_i32_t),
        .type.assign_int = Int_assign_int
    });

    ecs_opaque(world, {
        .entity = ecs_id(BoxedIntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(Int)} ),
        .type.ensure_element = BoxedIntVec_ensure,
        .type.count = BoxedIntVec_count,
        .type.resize = BoxedIntVec_resize
    });

    BoxedIntVec v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(BoxedIntVec), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 3);
    test_int(v.array[0].value, 10);
    test_int(v.array[1].value, 20);
    test_int(v.array[2].value, 30);
    
    ecs_os_free(v.array);

    ecs_fini(world);
}

typedef struct {
    int32_t _dummy_1;
    int32_t x;
    int32_t _dummy_2;
    int32_t y;
} OpaqueStruct;

static void* OpaqueStruct_member(void *ptr, const char *member) {
    OpaqueStruct *data = ptr;
    if (!strcmp(member, "x")) {
        return &data->x;
    } else if (!strcmp(member, "y")) {
        return &data->y;
    } else {
        return NULL;
    }
}

void Cursor_opaque_set_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueStruct);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueStruct),
        .type.as_type = ecs_struct(world, {
            .members = {
                {"x", .type = ecs_id(ecs_i32_t)},
                {"y", .type = ecs_id(ecs_i32_t)}
            }
        }),
        .type.ensure_member = OpaqueStruct_member
    });

    OpaqueStruct v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueStruct), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "x"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_member(&cur, "y"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));
    test_int(v.x, 10);
    test_int(v.y, 20);

    cur = ecs_meta_cursor(world, ecs_id(OpaqueStruct), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "y"));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_member(&cur, "x"));
    test_int(0, ecs_meta_set_int(&cur, 40));
    test_int(0, ecs_meta_pop(&cur));
    test_int(v.x, 40);
    test_int(v.y, 30);

    ecs_fini(world);
}

typedef struct {
    int32_t _dummy_1;
    Position start;
    int32_t _dummy_2;
    Position stop;
} OpaqueNested;

static void* OpaqueNested_member(void *ptr, const char *member) {
    OpaqueNested *data = ptr;
    if (!strcmp(member, "start")) {
        return &data->start;
    } else if (!strcmp(member, "stop")) {
        return &data->stop;
    } else {
        return NULL;
    }
}

void Cursor_opaque_set_nested_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, OpaqueNested);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", .type = ecs_id(ecs_i32_t)},
            {"y", .type = ecs_id(ecs_i32_t)}
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueNested),
        .type.as_type = ecs_struct(world, {
            .members = {
                {"start", .type = ecs_id(Position)},
                {"stop", .type = ecs_id(Position)}
            }
        }),
        .type.ensure_member = OpaqueNested_member
    });

    OpaqueNested v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueNested), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "start"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "stop"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.start.x, 10);
    test_int(v.start.y, 20);
    test_int(v.stop.x, 30);
    test_int(v.stop.y, 40);

    cur = ecs_meta_cursor(world, ecs_id(OpaqueNested), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "stop"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "start"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 70));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 80));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.start.x, 80);
    test_int(v.start.y, 70);
    test_int(v.stop.x, 60);
    test_int(v.stop.y, 50);

    ecs_fini(world);
}

typedef struct {
    int32_t _dummy_1;
    OpaqueStruct start;
    int32_t _dummy_2;
    OpaqueStruct stop;
} OpaqueNestedOpaque;

static void* OpaqueNestedOpaque_member(void *ptr, const char *member) {
    OpaqueNestedOpaque *data = ptr;
    if (!strcmp(member, "start")) {
        return &data->start;
    } else if (!strcmp(member, "stop")) {
        return &data->stop;
    } else {
        return NULL;
    }
}

void Cursor_opaque_set_nested_opaque_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueStruct);
    ECS_COMPONENT(world, OpaqueNestedOpaque);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueStruct),
        .type.as_type = ecs_struct(world, {
            .members = {
                {"x", .type = ecs_id(ecs_i32_t)},
                {"y", .type = ecs_id(ecs_i32_t)}
            }
        }),
        .type.ensure_member = OpaqueStruct_member
    });

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueNestedOpaque),
        .type.as_type = ecs_struct(world, {
            .members = {
                {"start", .type = ecs_id(OpaqueStruct)},
                {"stop", .type = ecs_id(OpaqueStruct)}
            }
        }),
        .type.ensure_member = OpaqueNestedOpaque_member
    });

    OpaqueNestedOpaque v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueNestedOpaque), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "start"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "stop"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.start.x, 10);
    test_int(v.start.y, 20);
    test_int(v.stop.x, 30);
    test_int(v.stop.y, 40);

    cur = ecs_meta_cursor(world, ecs_id(OpaqueNestedOpaque), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "stop"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "start"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 70));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 80));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.start.x, 80);
    test_int(v.start.y, 70);
    test_int(v.stop.x, 60);
    test_int(v.stop.y, 50);

    ecs_fini(world);
}

typedef struct {
    int32_t el_1;
    int32_t _dummy_1;
    int32_t el_2;
    int32_t _dummy_2;
    int32_t el_3;
    int32_t _dummy_3;
} OpaqueArray;

static void* OpaqueArray_ensure(void *ptr, size_t index) {
    OpaqueArray *data = ptr;
    switch(index) {
    case 0: return &data->el_1;
    case 1: return &data->el_2;
    case 2: return &data->el_3;
    default:
        break;
    }
    return NULL;
}

void Cursor_opaque_set_array(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = OpaqueArray_ensure
    });

    OpaqueArray v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueArray), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.el_1, 10);
    test_int(v.el_2, 20);
    test_int(v.el_3, 30);

    ecs_fini(world);
}

void Cursor_opaque_set_array_2_of_3_elems(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = OpaqueArray_ensure
    });

    OpaqueArray v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueArray), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.el_1, 10);
    test_int(v.el_2, 20);
    test_int(v.el_3, 0);

    ecs_fini(world);
}

void Cursor_opaque_set_array_empty(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = OpaqueArray_ensure
    });

    OpaqueArray v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueArray), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.el_1, 0);
    test_int(v.el_2, 0);
    test_int(v.el_3, 0);

    ecs_fini(world);
}

void Cursor_opaque_set_array_out_of_bounds(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = OpaqueArray_ensure
    });

    OpaqueArray v = { 0 };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(OpaqueArray), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 30));
    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_next(&cur));

    test_int(v.el_1, 10);
    test_int(v.el_2, 20);
    test_int(v.el_3, 30);

    ecs_fini(world);
}

void Cursor_opaque_set_uint_to_int(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_int64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_int64_t),
        .type.as_type = ecs_id(ecs_i64_t),
        .type.assign_int = int64_t_set
    });

    Opaque_int64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_int64_t), &v);
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_uint(&cur, 100));
    test_int(v.value, 100);

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_uint(&cur, (uint64_t)INT64_MAX + 1));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_float_to_int(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_int64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_int64_t),
        .type.as_type = ecs_id(ecs_i64_t),
        .type.assign_int = int64_t_set
    });

    Opaque_int64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_int64_t), &v);
    test_int(0, ecs_meta_set_float(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_float(&cur, 100));
    test_int(v.value, 100);

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_float(&cur, (double)INT64_MAX + 10000));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_int_to_uint(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_uint64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_uint64_t),
        .type.as_type = ecs_id(ecs_u64_t),
        .type.assign_uint = uint64_t_set
    });

    Opaque_uint64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_uint64_t), &v);
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(v.value, 100);

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_int(&cur, -1));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_float_to_uint(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_uint64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_uint64_t),
        .type.as_type = ecs_id(ecs_u64_t),
        .type.assign_uint = uint64_t_set
    });

    Opaque_uint64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_uint64_t), &v);
    test_int(0, ecs_meta_set_float(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_float(&cur, 100));
    test_int(v.value, 100);

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_float(&cur, -1));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_int_to_float(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_double);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_double),
        .type.as_type = ecs_id(ecs_f64_t),
        .type.assign_float = double_set
    });

    Opaque_double v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_double), &v);
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_uint_to_float(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_double);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_double),
        .type.as_type = ecs_id(ecs_f64_t),
        .type.assign_float = double_set
    });

    Opaque_double v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_double), &v);
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_uint(&cur, 100));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_string_to_char(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_char);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_char),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = char_set
    });

    Opaque_char v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_char), &v);
    test_int(0, ecs_meta_set_string(&cur, "a"));
    test_int(v.value, 'a');
    test_int(0, ecs_meta_set_string(&cur, "b"));
    test_int(v.value, 'b');

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_string(&cur, "ab"));
    test_int(v.value, 'b');

    ecs_fini(world);
}

void Cursor_opaque_set_int_to_char(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_char);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_char),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = char_set
    });

    Opaque_char v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_char), &v);
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(v.value, 100);

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_int(&cur, 1000));
    test_int(v.value, 100);
    test_int(-1, ecs_meta_set_int(&cur, -10));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_uint_to_char(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_char);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_char),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = char_set
    });

    Opaque_char v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_char), &v);
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(v.value, 10);
    test_int(0, ecs_meta_set_uint(&cur, 100));
    test_int(v.value, 100);

    ecs_log_set_level(-4);
    test_int(-1, ecs_meta_set_uint(&cur, 1000));
    test_int(v.value, 100);

    ecs_fini(world);
}

void Cursor_opaque_set_char_to_int(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_int64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_int64_t),
        .type.as_type = ecs_id(ecs_i64_t),
        .type.assign_int = int64_t_set
    });

    Opaque_int64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_int64_t), &v);
    test_int(0, ecs_meta_set_char(&cur, 'a'));
    test_int(v.value, 'a');
    test_int(0, ecs_meta_set_char(&cur, 'b'));
    test_int(v.value, 'b');

    ecs_fini(world);
}

void Cursor_opaque_set_char_to_uint(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_uint64_t);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_uint64_t),
        .type.as_type = ecs_id(ecs_u64_t),
        .type.assign_uint = uint64_t_set
    });

    Opaque_uint64_t v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_uint64_t), &v);
    test_int(0, ecs_meta_set_char(&cur, 'a'));
    test_int(v.value, 'a');
    test_int(0, ecs_meta_set_char(&cur, 'b'));
    test_int(v.value, 'b');

    ecs_fini(world);
}

typedef struct {
    OpaqueStruct foo;
    OpaqueStruct bar;
} Struct_w_OpaqueStruct;

void Cursor_struct_w_2_opaque_structs(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueStruct);
    ECS_COMPONENT(world, Struct_w_OpaqueStruct);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueStruct),
        .type.as_type = ecs_struct(world, {
            .members = {
                {"x", .type = ecs_id(ecs_i32_t)},
                {"y", .type = ecs_id(ecs_i32_t)}
            }
        }),
        .type.ensure_member = OpaqueStruct_member
    });

    ecs_struct(world, {
        .entity = ecs_id(Struct_w_OpaqueStruct),
        .members = {
            {"foo", ecs_id(OpaqueStruct)},
            {"bar", ecs_id(OpaqueStruct)},
        }
    });

    Struct_w_OpaqueStruct v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_OpaqueStruct), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.x, 10);
    test_int(v.foo.y, 20);
    test_int(v.bar.x, 30);
    test_int(v.bar.y, 40);

    ecs_fini(world);
}

typedef struct {
    IntVec foo;
    IntVec bar;
} Struct_w_IntVec;

void Cursor_struct_w_2_opaque_vectors(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);
    ECS_COMPONENT(world, Struct_w_IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    ecs_struct(world, {
        .entity = ecs_id(Struct_w_IntVec),
        .members = {
            {"foo", ecs_id(IntVec)},
            {"bar", ecs_id(IntVec)},
        }
    });

    Struct_w_IntVec v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_IntVec), &v);

    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.count, 3);
    test_int(v.foo.array[0], 10);
    test_int(v.foo.array[1], 20);
    test_int(v.foo.array[2], 30);

    test_int(v.bar.count, 3);
    test_int(v.bar.array[0], 40);
    test_int(v.bar.array[1], 50);
    test_int(v.bar.array[2], 60);

    ecs_os_free(v.foo.array);
    ecs_os_free(v.bar.array);

    ecs_fini(world);
}

typedef struct {
    OpaqueArray foo;
    OpaqueArray bar;
} Struct_w_OpaqueArray;

void Cursor_struct_w_2_opaque_arrays(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);
    ECS_COMPONENT(world, Struct_w_OpaqueArray);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = OpaqueArray_ensure
    });

    ecs_struct(world, {
        .entity = ecs_id(Struct_w_OpaqueArray),
        .members = {
            {"foo", ecs_id(OpaqueArray)},
            {"bar", ecs_id(OpaqueArray)},
        }
    });

    Struct_w_OpaqueArray v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_OpaqueArray), &v);

    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.el_1, 10);
    test_int(v.foo.el_2, 20);
    test_int(v.foo.el_3, 30);

    test_int(v.bar.el_1, 40);
    test_int(v.bar.el_2, 50);
    test_int(v.bar.el_3, 60);

    ecs_fini(world);
}

typedef struct {
    OpaqueStruct foo;
    OpaqueStruct bar;
    OpaqueStruct zoo;
} Struct_w_3_OpaqueStructs;

void Cursor_struct_w_3_opaque_structs(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueStruct);
    ECS_COMPONENT(world, Struct_w_3_OpaqueStructs);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueStruct),
        .type.as_type = ecs_struct(world, {
            .members = {
                {"x", .type = ecs_id(ecs_i32_t)},
                {"y", .type = ecs_id(ecs_i32_t)}
            }
        }),
        .type.ensure_member = OpaqueStruct_member
    });

    ecs_struct(world, {
        .entity = ecs_id(Struct_w_3_OpaqueStructs),
        .members = {
            {"foo", ecs_id(OpaqueStruct)},
            {"bar", ecs_id(OpaqueStruct)},
            {"zoo", ecs_id(OpaqueStruct)},
        }
    });

    Struct_w_3_OpaqueStructs v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_3_OpaqueStructs), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 30));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "zoo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "x"));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_member(&cur, "y"));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.x, 10);
    test_int(v.foo.y, 20);
    test_int(v.bar.x, 30);
    test_int(v.bar.y, 40);
    test_int(v.zoo.x, 50);
    test_int(v.zoo.y, 60);

    ecs_fini(world);
}

typedef struct {
    IntVec foo;
    IntVec bar;
    IntVec zoo;
} Struct_w_3_IntVecs;

void Cursor_struct_w_3_opaque_vectors(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);
    ECS_COMPONENT(world, Struct_w_3_IntVecs);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    ecs_struct(world, {
        .entity = ecs_id(Struct_w_3_IntVecs),
        .members = {
            {"foo", ecs_id(IntVec)},
            {"bar", ecs_id(IntVec)},
            {"zoo", ecs_id(IntVec)},
        }
    });

    Struct_w_3_IntVecs v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_3_IntVecs), &v);

    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "zoo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 70));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 80));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 90));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.count, 3);
    test_int(v.foo.array[0], 10);
    test_int(v.foo.array[1], 20);
    test_int(v.foo.array[2], 30);

    test_int(v.bar.count, 3);
    test_int(v.bar.array[0], 40);
    test_int(v.bar.array[1], 50);
    test_int(v.bar.array[2], 60);

    test_int(v.zoo.count, 3);
    test_int(v.zoo.array[0], 70);
    test_int(v.zoo.array[1], 80);
    test_int(v.zoo.array[2], 90);
    
    ecs_os_free(v.foo.array);
    ecs_os_free(v.bar.array);
    ecs_os_free(v.zoo.array);

    ecs_fini(world);
}

typedef struct {
    OpaqueArray foo;
    OpaqueArray bar;
    OpaqueArray zoo;
} Struct_w_3_OpaqueArrays;

void Cursor_struct_w_3_opaque_arrays(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, OpaqueArray);
    ECS_COMPONENT(world, Struct_w_3_OpaqueArrays);

    ecs_opaque(world, {
        .entity = ecs_id(OpaqueArray),
        .type.as_type = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 3 }),
        .type.ensure_element = OpaqueArray_ensure
    });

    ecs_struct(world, {
        .entity = ecs_id(Struct_w_3_OpaqueArrays),
        .members = {
            {"foo", ecs_id(OpaqueArray)},
            {"bar", ecs_id(OpaqueArray)},
            {"zoo", ecs_id(OpaqueArray)},
        }
    });

    Struct_w_3_OpaqueArrays v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_3_OpaqueArrays), &v);

    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "zoo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 70));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 80));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 90));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.el_1, 10);
    test_int(v.foo.el_2, 20);
    test_int(v.foo.el_3, 30);

    test_int(v.bar.el_1, 40);
    test_int(v.bar.el_2, 50);
    test_int(v.bar.el_3, 60);

    test_int(v.zoo.el_1, 70);
    test_int(v.zoo.el_2, 80);
    test_int(v.zoo.el_3, 90);

    ecs_fini(world);
}

static void* OpaqueStructIntVec_member(void *ptr, const char *member) {
    Struct_w_IntVec *data = ptr;
    if (!strcmp(member, "foo")) {
        return &data->foo;
    } else if (!strcmp(member, "bar")) {
        return &data->bar;
    } else {
        return NULL;
    }
}

void Cursor_opaque_struct_w_opaque_vec(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);
    ECS_COMPONENT(world, Struct_w_IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    ecs_entity_t os = ecs_struct(world, {
        .members = {
            {"foo", ecs_id(IntVec)},
            {"bar", ecs_id(IntVec)},
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(Struct_w_IntVec),
        .type.as_type = os,
        .type.ensure_member = OpaqueStructIntVec_member,
    });

    Struct_w_IntVec v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Struct_w_IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "foo"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 10));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 20));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "bar"));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 40));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 50));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 60));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.foo.count, 3);
    test_int(v.foo.array[0], 10);
    test_int(v.foo.array[1], 20);
    test_int(v.foo.array[2], 30);
    test_int(v.bar.array[0], 40);
    test_int(v.bar.array[1], 50);
    test_int(v.bar.array[2], 60);

    ecs_os_free(v.foo.array);
    ecs_os_free(v.bar.array);

    ecs_fini(world);
}

static void* OpaqueStructElem_member(void *ptr, const char *member) {
    if (!strcmp(member, "i")) {
        return ptr;
    } else {
        return NULL;
    }
}

void Cursor_opaque_vec_w_opaque_elem(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);
    ECS_COMPONENT(world, Struct_w_IntVec);

    ecs_entity_t os = ecs_struct(world, {
        .members = {
            {"i", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t oelem = ecs_opaque(world, {
        .entity = ecs_component(world, {
            .type.size = ECS_SIZEOF(ecs_i32_t),
            .type.alignment = ECS_ALIGNOF(ecs_i32_t)
        }),
        .type.as_type = os,
        .type.ensure_member = OpaqueStructElem_member,
    });

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = oelem }),
        .type.ensure_element = IntVec_ensure,
        .type.count = IntVec_count,
        .type.resize = IntVec_resize
    });

    IntVec v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(IntVec), &v);
    test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "i"));
            test_int(0, ecs_meta_set_int(&cur, 10));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "i"));
            test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_member(&cur, "i"));
            test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(v.count, 3);
    test_int(v.array[0], 10);
    test_int(v.array[1], 20);
    test_int(v.array[2], 30);
    
    ecs_os_free(v.array);

    ecs_fini(world);
}

void Cursor_next_out_of_bounds(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_next(&cur) );

    ecs_log_set_level(-4);
    test_fail( ecs_meta_next(&cur) );

    ecs_fini(world);
}

void Cursor_set_out_of_bounds(void) {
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

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_ok( ecs_meta_next(&cur) );
    test_ok( ecs_meta_next(&cur) );
    ecs_log_set_level(-4);
    test_fail(ecs_meta_set_int(&cur, 10));

    ecs_fini(world);
}

void Cursor_get_member_id(void) {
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
        },
        .create_member_entities = true
    });

    test_assert(t != 0);

    T value;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok( ecs_meta_push(&cur) );
    test_assert(ecs_meta_get_member_id(&cur) != 0);
    test_assert(ecs_meta_get_member_id(&cur) == ecs_lookup(world, "T.x"));
    test_ok( ecs_meta_next(&cur) );
    test_assert(ecs_meta_get_member_id(&cur) != 0);
    test_assert(ecs_meta_get_member_id(&cur) == ecs_lookup(world, "T.y"));
    test_ok( ecs_meta_pop(&cur) );

    ecs_fini(world);
}

void Cursor_get_array_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, NULL);
    test_assert(ecs_meta_get_type(&cur) == t);
    
    test_int(0, ecs_meta_push(&cur));
    test_assert(ecs_meta_get_type(&cur) == ecs_id(ecs_i32_t));
    test_int(0, ecs_meta_pop(&cur));

    test_assert(ecs_meta_get_type(&cur) == t);

    ecs_fini(world);
}

void Cursor_get_vector_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "foo" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, NULL);
    test_assert(ecs_meta_get_type(&cur) == t);
    
    test_int(0, ecs_meta_push(&cur));
    test_assert(ecs_meta_get_type(&cur) == ecs_id(ecs_i32_t));
    test_int(0, ecs_meta_pop(&cur));

    test_assert(ecs_meta_get_type(&cur) == t);

    ecs_fini(world);
}

void Cursor_set_string_literal_single_quote(void) {
    ecs_world_t *world = ecs_init();

    char *value = NULL;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);
    test_fail( ecs_meta_set_string_literal(&cur, "\"") );

    test_assert(value == NULL);

    ecs_fini(world);
}

void Cursor_get_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"c", ecs_id(ecs_char_t)}
        }
    });

    typedef struct { ecs_char_t c; } T;
    T value = { 'x' };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "c"));
    test_int('x', ecs_meta_get_char(&cur));

    ecs_fini(world);
}

void Cursor_set_value_enum_u8_underlying(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "E"}),
        .underlying_type = ecs_id(ecs_u8_t),
        .constants = {
            {"Red", .value_unsigned = 1},
            {"Green", .value_unsigned = 2}
        }
    });
    test_assert(e != 0);

    struct { uint8_t v; uint8_t pad[3]; } src = { 2, {0xFF, 0xFF, 0xFF} };
    uint8_t dst = 0;

    ecs_value_t v = { .type = e, .ptr = &src };
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &dst);
    test_int(0, ecs_meta_set_value(&cur, &v));
    test_int(2, dst);

    ecs_fini(world);
}

void Cursor_get_enum_u8_underlying(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "E"}),
        .underlying_type = ecs_id(ecs_u8_t),
        .constants = {
            {"Red", .value_unsigned = 1},
            {"Green", .value_unsigned = 2}
        }
    });
    test_assert(e != 0);

    struct { uint8_t v; uint8_t pad[7]; } value = { 2, {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &value);
    test_int(ecs_meta_get_int(&cur), 2);
    test_uint(ecs_meta_get_uint(&cur), 2);
    test_flt(ecs_meta_get_float(&cur), 2);

    ecs_fini(world);
}

void Cursor_get_enum_i8_underlying(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "E"}),
        .underlying_type = ecs_id(ecs_i8_t),
        .constants = {
            {"Red", .value = -2},
            {"Green", .value = 2}
        }
    });
    test_assert(e != 0);

    struct { int8_t v; uint8_t pad[7]; } value = { -2, {0} };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &value);
    test_int(ecs_meta_get_int(&cur), -2);
    test_flt(ecs_meta_get_float(&cur), -2);

    ecs_fini(world);
}

void Cursor_get_enum_i64_underlying(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "E"}),
        .underlying_type = ecs_id(ecs_i64_t),
        .constants = {
            {"Red", .value = 1},
            {"Green", .value = 4294967298}
        }
    });
    test_assert(e != 0);

    int64_t value = 4294967298;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &value);
    test_int(ecs_meta_get_int(&cur), 4294967298);
    test_uint(ecs_meta_get_uint(&cur), 4294967298);
    test_flt(ecs_meta_get_float(&cur), 4294967298.0);

    ecs_fini(world);
}

void Cursor_get_enum_u64_underlying(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "E"}),
        .underlying_type = ecs_id(ecs_u64_t),
        .constants = {
            {"Red", .value_unsigned = 1},
            {"Green", .value_unsigned = 18446744073709551614u}
        }
    });
    test_assert(e != 0);

    uint64_t value = 18446744073709551614u;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &value);
    test_uint(ecs_meta_get_uint(&cur), 18446744073709551614u);

    ecs_fini(world);
}

void Cursor_map_i64_i32_1(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 1);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "30"));
    test_int(0, ecs_meta_set_int(&cur, 300));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 200);
    v = ecs_map_get(&value, 30);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 300);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_string_2(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_string(&cur, "World"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_str(*(char**)v, "Hello");
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_str(*(char**)v, "World");

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        ecs_os_free(*(char**)&it.res[1]);
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_entity_i32_2(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_entity_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "e1"));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "e2"));
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, e1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);
    v = ecs_map_get(&value, e2);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 200);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_struct_2(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y, z;
    } N;

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = n
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 1));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 2));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 3));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 4));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 5));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 6));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    N *ptr = ecs_map_get_deref(&value, N, 10);
    test_assert(ptr != NULL);
    test_int(ptr->x, 1);
    test_int(ptr->y, 2);
    test_int(ptr->z, 3);
    ptr = ecs_map_get_deref(&value, N, 20);
    test_assert(ptr != NULL);
    test_int(ptr->x, 4);
    test_int(ptr->y, 5);
    test_int(ptr->z, 6);

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        ecs_os_free(ecs_map_ptr(&it));
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_i32_replace(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);

    cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "30"));
    test_int(0, ecs_meta_set_int(&cur, 300));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 1);
    test_assert(ecs_map_get(&value, 10) == NULL);
    test_assert(ecs_map_get(&value, 20) == NULL);
    ecs_map_val_t *v = ecs_map_get(&value, 30);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 300);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_struct_w_map_i64_i32(void) {
    typedef struct {
        ecs_map_t m;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "m", t }
        }
    });

    S value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "m"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value.m), 1);
    ecs_map_val_t *v = ecs_map_get(&value.m, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);

    ecs_map_fini(&value.m);

    ecs_fini(world);
}

void Cursor_struct_w_map_dotmember(void) {
    typedef struct {
        ecs_map_t m;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t)
    });

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "m", t }
        }
    });

    S *value = ecs_ptr_new(world, ecs_id(S));

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_dotmember(&cur, "m.10"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_dotmember(&cur, "m.20"));
    test_int(0, ecs_meta_set_string(&cur, "World"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value->m), 2);
    ecs_map_val_t *v = ecs_map_get(&value->m, 10);
    test_assert(v != NULL);
    test_str(*(char**)v, "Hello");
    v = ecs_map_get(&value->m, 20);
    test_assert(v != NULL);
    test_str(*(char**)v, "World");

    ecs_ptr_free(world, ecs_id(S), value);

    ecs_fini(world);
}

void Cursor_map_get_map_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_uint(ecs_meta_get_type(&cur), t);
    test_bool(ecs_meta_is_map(&cur), false);

    test_int(0, ecs_meta_push(&cur));
    test_bool(ecs_meta_is_map(&cur), true);
    test_bool(ecs_meta_is_collection(&cur), false);
    test_int(0, ecs_meta_member(&cur, "10"));
    test_uint(ecs_meta_get_type(&cur), ecs_id(ecs_i32_t));
    test_int(0, ecs_meta_pop(&cur));

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_bool_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_bool_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "true"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "false"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, true);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, false);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_char_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_char_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "a"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "b"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 'a');
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 'b');
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_byte_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_byte_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "255"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 255);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_u8_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u8_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "255"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 255);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_u16_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u16_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "65535"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 65535);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_u32_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "4294967295"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 4294967295);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_u64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "18446744073709551615"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, UINT64_MAX);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i8_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i8_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "-10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, (uint8_t)-10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i16_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i16_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "-10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, (uint16_t)-10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i32_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "-10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, (uint32_t)-10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_uptr_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_uptr_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_iptr_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_iptr_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "-10"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, (uintptr_t)-10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_id_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_id_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "e1"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "(Rel,Tgt)"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, e1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, ecs_pair(rel, tgt));
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_enum_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "Red"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "Green"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "Blue"));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 0);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);
    v = ecs_map_get(&value, 2);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 30);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_enum_i32_invalid_constant(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    ecs_log_set_level(-4);
    test_assert(0 != ecs_meta_member(&cur, "Yellow"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 0);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_bitmask_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "Lettuce"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "Lettuce|Bacon"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "0"));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 3);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);
    v = ecs_map_get(&value, 0);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 30);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_enum_underlying_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .underlying_type = ecs_id(ecs_i8_t),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = c
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_string(&cur, "Red"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_string(&cur, "Green"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "30"));
    test_int(0, ecs_meta_set_string(&cur, "Blue"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int8_t*)v, 0);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int8_t*)v, 1);
    v = ecs_map_get(&value, 30);
    test_assert(v != NULL);
    test_int(*(int8_t*)v, 2);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_enum_underlying_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .underlying_type = ecs_id(ecs_i16_t),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = c
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_string(&cur, "Red"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_string(&cur, "Green"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "30"));
    test_int(0, ecs_meta_set_string(&cur, "Blue"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int16_t*)v, 0);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int16_t*)v, 1);
    v = ecs_map_get(&value, 30);
    test_assert(v != NULL);
    test_int(*(int16_t*)v, 2);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_i64_enum_underlying_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .underlying_type = ecs_id(ecs_i32_t),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = c
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_string(&cur, "Red"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "20"));
    test_int(0, ecs_meta_set_string(&cur, "Green"));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_member(&cur, "30"));
    test_int(0, ecs_meta_set_string(&cur, "Blue"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 0);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 1);
    v = ecs_map_get(&value, 30);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 2);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_bool_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_bool_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    bool key = false;
    ecs_value_t key_value = { .type = ecs_id(ecs_bool_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = true;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = false;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, true);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, false);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i8_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i8_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int8_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i8_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i16_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i16_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int16_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i16_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i32_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int32_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i32_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_u8_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u8_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    uint8_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_u8_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 255;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 255);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_u16_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u16_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    uint16_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_u16_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 65535;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 65535);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_u32_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    uint32_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_u32_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 4294967295u;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 4294967295u);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_u64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_u64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    uint64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_u64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 18446744073709551615llu;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 18446744073709551615llu);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_entity_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_entity_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    ecs_entity_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_entity_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = e1;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = e2;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, e1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, e2);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_id_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_id_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    ecs_id_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_id_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = e1;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = ecs_pair(rel, tgt);
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, e1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, ecs_pair(rel, tgt));
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_enum_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int32_t key = 0;
    ecs_value_t key_value = { .type = c, .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 0;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 1;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    key = 2;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 0);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);
    v = ecs_map_get(&value, 2);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 30);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_bitmask_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    uint32_t key = 0;
    ecs_value_t key_value = { .type = b, .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 1;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_next(&cur));
    key = 3;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_next(&cur));
    key = 0;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 30));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 1);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 3);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);
    v = ecs_map_get(&value, 0);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 30);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i8_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 120));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int8_t*)v, 100);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int8_t*)v, 120);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i16_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int16_t*)v, 100);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int16_t*)v, 200);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 200);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i64_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int64_t*)v, 100);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_int(*(int64_t*)v, 200);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_string(&cur, "World"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_str(*(char**)v, "Hello");
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_str(*(char**)v, "World");

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        ecs_os_free(*(char**)&it.res[1]);
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_entity_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_entity(&cur, e1));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
    test_int(0, ecs_meta_set_entity(&cur, e2));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_uint(*(ecs_entity_t*)v, e1);
    v = ecs_map_get(&value, 20);
    test_assert(v != NULL);
    test_uint(*(ecs_entity_t*)v, e2);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(Position)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 10));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 20));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 30));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 40));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    Position *p = (Position*)ecs_map_get(&value, 10);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    p = (Position*)ecs_map_get(&value, 20);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_nested_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(Line)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "start"));
            test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 1));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 2));
            test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "stop"));
            test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 3));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 4));
            test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_member(&cur, "start"));
            test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 5));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 6));
            test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_member(&cur, "stop"));
            test_int(0, ecs_meta_push(&cur));
            test_int(0, ecs_meta_set_int(&cur, 7));
            test_int(0, ecs_meta_next(&cur));
            test_int(0, ecs_meta_set_int(&cur, 8));
            test_int(0, ecs_meta_pop(&cur));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    Line *l = ecs_map_get_deref(&value, Line, 10);
    test_assert(l != NULL);
    test_int(l->start.x, 1);
    test_int(l->start.y, 2);
    test_int(l->stop.x, 3);
    test_int(l->stop.y, 4);
    l = ecs_map_get_deref(&value, Line, 20);
    test_assert(l != NULL);
    test_int(l->start.x, 5);
    test_int(l->start.y, 6);
    test_int(l->stop.x, 7);
    test_int(l->stop.y, 8);

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        ecs_os_free(ecs_map_ptr(&it));
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_array_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "A" }),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = a
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 100));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 200));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 300));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 400));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 500));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 600));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    int32_t *arr = ecs_map_get_deref(&value, int32_t, 10);
    test_assert(arr != NULL);
    test_int(arr[0], 100);
    test_int(arr[1], 200);
    test_int(arr[2], 300);
    arr = ecs_map_get_deref(&value, int32_t, 20);
    test_assert(arr != NULL);
    test_int(arr[0], 400);
    test_int(arr[1], 500);
    test_int(arr[2], 600);

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        ecs_os_free(ecs_map_ptr(&it));
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_vector_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "V" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = v
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 100));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 200));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        test_int(0, ecs_meta_set_int(&cur, 300));
        test_int(0, ecs_meta_next(&cur));
        test_int(0, ecs_meta_set_int(&cur, 400));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_vec_t *vec = ecs_map_get_deref(&value, ecs_vec_t, 10);
    test_assert(vec != NULL);
    test_int(vec->count, 2);
    test_int(((int32_t*)vec->array)[0], 100);
    test_int(((int32_t*)vec->array)[1], 200);
    vec = ecs_map_get_deref(&value, ecs_vec_t, 20);
    test_assert(vec != NULL);
    test_int(vec->count, 2);
    test_int(((int32_t*)vec->array)[0], 300);
    test_int(((int32_t*)vec->array)[1], 400);

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        vec = ecs_map_ptr(&it);
        ecs_os_free(vec->array);
        ecs_os_free(vec);
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_map_key_i64_map_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "M" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = m
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    int64_t key = 0;
    ecs_value_t key_value = { .type = ecs_id(ecs_i64_t), .ptr = &key };

    test_int(0, ecs_meta_push(&cur));
    key = 10;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        key = 1;
        test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_set_int(&cur, 100));
        test_int(0, ecs_meta_next(&cur));
        key = 2;
        test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_set_int(&cur, 200));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_next(&cur));
    key = 20;
    test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_push(&cur));
        key = 3;
        test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_set_int(&cur, 300));
        test_int(0, ecs_meta_next(&cur));
        key = 4;
        test_int(0, ecs_meta_key(&cur, &key_value));
        test_int(0, ecs_meta_set_int(&cur, 400));
        test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 2);
    ecs_map_t *mv = ecs_map_get_deref(&value, ecs_map_t, 10);
    test_assert(mv != NULL);
    test_int(ecs_map_count(mv), 2);
    ecs_map_val_t *elem = ecs_map_get(mv, 1);
    test_assert(elem != NULL);
    test_int(*(int32_t*)elem, 100);
    elem = ecs_map_get(mv, 2);
    test_assert(elem != NULL);
    test_int(*(int32_t*)elem, 200);
    mv = ecs_map_get_deref(&value, ecs_map_t, 20);
    test_assert(mv != NULL);
    test_int(ecs_map_count(mv), 2);
    elem = ecs_map_get(mv, 3);
    test_assert(elem != NULL);
    test_int(*(int32_t*)elem, 300);
    elem = ecs_map_get(mv, 4);
    test_assert(elem != NULL);
    test_int(*(int32_t*)elem, 400);

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        mv = ecs_map_ptr(&it);
        ecs_map_fini(mv);
        ecs_os_free(mv);
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_value_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "bool"));
    test_int(0, ecs_meta_set_bool(&cur, true));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "char"));
    test_int(0, ecs_meta_set_char(&cur, 'a'));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_char_t));
    test_assert(v.ptr != NULL);
    test_int(*(char*)v.ptr, 'a');

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_u8(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "u8"));
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_u8_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint8_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_u16(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "u16"));
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_u16_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint16_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_u32(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "u32"));
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_u32_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint32_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_u64(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "u64"));
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_u64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i8"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i8_t));
    test_assert(v.ptr != NULL);
    test_int(*(int8_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i16"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i16_t));
    test_assert(v.ptr != NULL);
    test_int(*(int16_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i64"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "f32"));
    test_int(0, ecs_meta_set_float(&cur, 10.5));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_f32_t));
    test_assert(v.ptr != NULL);
    test_flt(*(float*)v.ptr, 10.5f);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_f64(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "f64"));
    test_int(0, ecs_meta_set_float(&cur, 10.5));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 10.5);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "Hello World"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "Hello World");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "entity"));
    test_int(0, ecs_meta_set_entity(&cur, EcsFlecsCore));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, EcsFlecsCore);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "id"));
    test_int(0, ecs_meta_set_id(&cur, EcsFlecsCore));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_id_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_id_t*)v.ptr, EcsFlecsCore);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_bool(&cur, true));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_char(&cur, 'a'));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_char_t));
    test_assert(v.ptr != NULL);
    test_int(*(char*)v.ptr, 'a');

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_uint(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_u64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_float(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_float(&cur, 10.5));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 10.5);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_string(&cur, "Hello World"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "Hello World");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_entity(&cur, EcsFlecsCore));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, EcsFlecsCore);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_id(&cur, EcsFlecsCore));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_id_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_id_t*)v.ptr, EcsFlecsCore);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_default_int_no_push(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_set_int(&cur, 10));

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_enum(void) {
    typedef enum {
        Red, Green, Blue
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .constants = {
            { "Red" }, { "Green" }, { "Blue" }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_set_string(&cur, "Green"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, Green);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_bitmask(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_bitmask(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .constants = {
            { "Bacon" }, { "Lettuce" }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_set_string(&cur, "Bacon|Lettuce"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    test_uint(*(uint32_t*)v.ptr, 3);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_struct(void) {
    typedef struct {
        int32_t x;
        int32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "x"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_member(&cur, "y"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    T *value = v.ptr;
    test_int(value->x, 10);
    test_int(value->y, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_array_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 1));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 2));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 3));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    int32_t *value = v.ptr;
    test_int(value[0], 1);
    test_int(value[1], 2);
    test_int(value[2], 3);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_vector_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_set_int(&cur, 1));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 2));
    test_int(0, ecs_meta_next(&cur));
    test_int(0, ecs_meta_set_int(&cur, 3));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    ecs_vec_t *vec = v.ptr;
    test_int(vec->count, 3);
    int32_t *value = vec->array;
    test_int(value[0], 1);
    test_int(value[1], 2);
    test_int(value[2], 3);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_map_i64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "10"));
    test_int(0, ecs_meta_set_int(&cur, 100));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    ecs_map_t *map = v.ptr;
    test_int(ecs_map_count(map), 1);
    ecs_map_val_t *value = ecs_map_get(map, 10);
    test_assert(value != NULL);
    test_int(*(int32_t*)value, 100);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_same_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 10);
    void *ptr = v.ptr;

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr == ptr);
    test_int(*(int32_t*)v.ptr, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_same_type_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "Hello");

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "World"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "World");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_different_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 10);

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "f64"));
    test_int(0, ecs_meta_set_float(&cur, 10.5));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_f64_t));
    test_flt(*(double*)v.ptr, 10.5);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_string_to_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "Hello");

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i64"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_int_to_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i64"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)v.ptr, 10);

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "Hello");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_struct_to_int(void) {
    typedef struct {
        int32_t x;
        int32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "x"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    T *value = v.ptr;
    test_int(value->x, 10);

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_int_to_struct(void) {
    typedef struct {
        int32_t x;
        int32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 20);

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "x"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_member(&cur, "y"));
    test_int(0, ecs_meta_set_int(&cur, 20));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    T *value = v.ptr;
    test_int(value->x, 10);
    test_int(value->y, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_assign_string_to_struct_w_string(void) {
    typedef struct {
        char *str;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {
            { "str", ecs_id(ecs_string_t) }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));

    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "T"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "str"));
    test_int(0, ecs_meta_set_string(&cur, "World"));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, t);
    T *value = v.ptr;
    test_str(value->str, "World");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_set_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};

    int64_t value = 10;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_set_value(&cur,
        &ecs_value_ptr(ecs_i64_t, &value)));

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_assert(v.ptr != &value);
    test_int(*(int64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_set_value_overwrite(void) {
    typedef struct {
        int32_t x;
        int32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "string"));
    test_int(0, ecs_meta_set_string(&cur, "Hello"));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_string_t));

    T value = {10, 20};
    cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_set_value(&cur, &(ecs_value_t){t, &value}));

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    T *ptr = v.ptr;
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_set_value_w_value_value(void) {
    ecs_world_t *world = ecs_init();

    int32_t value = 10;
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_i32_t), &value);

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_set_value(&cur,
        &ecs_value_ptr(ecs_value_t, &src)));

    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_assert(v.ptr != src.ptr);
    test_int(*(int32_t*)v.ptr, 10);

    ecs_value_fini(world, &v);
    ecs_value_fini(world, &src);

    ecs_fini(world);
}

void Cursor_value_unwrap_to_i32(void) {
    ecs_world_t *world = ecs_init();

    int64_t value = 10;
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_i64_t), &value);

    int32_t dst = 0;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_i32_t), &dst);
    test_int(0, ecs_meta_set_value(&cur,
        &ecs_value_ptr(ecs_value_t, &src)));

    test_int(dst, 10);

    ecs_value_fini(world, &src);

    ecs_fini(world);
}

void Cursor_struct_w_value(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    S value = {{0}};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), &value);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "v"));
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "i32"));
    test_int(0, ecs_meta_set_int(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(value.v.type, ecs_id(ecs_i32_t));
    test_assert(value.v.ptr != NULL);
    test_int(*(int32_t*)value.v.ptr, 10);

    ecs_value_fini(world, &value.v);

    ecs_fini(world);
}

void Cursor_struct_w_value_set_value(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    S value = {{0}};

    int32_t i = 10;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(S), &value);
    test_int(0, ecs_meta_push(&cur));
    test_int(0, ecs_meta_member(&cur, "v"));
    test_int(0, ecs_meta_set_value(&cur,
        &ecs_value_ptr(ecs_i32_t, &i)));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(value.v.type, ecs_id(ecs_i32_t));
    test_assert(value.v.ptr != NULL);
    test_int(*(int32_t*)value.v.ptr, 10);

    ecs_value_fini(world, &value.v);

    ecs_fini(world);
}

void Cursor_value_get_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_uint(ecs_meta_get_type(&cur), ecs_id(ecs_value_t));

    test_int(0, ecs_meta_push(&cur));
    test_uint(ecs_meta_get_type(&cur), ecs_id(ecs_value_t));
    test_bool(ecs_meta_is_collection(&cur), false);
    test_bool(ecs_meta_is_map(&cur), false);

    test_int(0, ecs_meta_member(&cur, "u16"));
    test_uint(ecs_meta_get_type(&cur), ecs_id(ecs_u16_t));
    test_int(0, ecs_meta_set_uint(&cur, 10));
    test_int(0, ecs_meta_pop(&cur));

    test_uint(v.type, ecs_id(ecs_u16_t));

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_invalid_type_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));

    ecs_log_set_level(-4);
    test_assert(0 != ecs_meta_member(&cur, "DoesNotExist"));

    test_assert(v.type == 0);
    test_assert(v.ptr == NULL);

    ecs_fini(world);
}

void Cursor_value_w_value_type_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));

    ecs_log_set_level(-4);
    test_assert(0 != ecs_meta_member(&cur, "ecs_value_t"));

    test_assert(v.type == 0);
    test_assert(v.ptr == NULL);

    ecs_fini(world);
}

void Cursor_value_set_null(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_push(&cur));

    ecs_log_set_level(-4);
    test_assert(0 != ecs_meta_set_null(&cur));

    test_assert(v.type == 0);
    test_assert(v.ptr == NULL);

    ecs_fini(world);
}

void Cursor_value_set_not_alive_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_set_entity(&cur, 5000));

    test_uint(v.type, ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, 5000);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_set_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_id_t pair = ecs_pair(EcsChildOf, EcsFlecs);

    ecs_value_t v = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_value_t), &v);
    test_int(0, ecs_meta_set_entity(&cur, pair));

    test_uint(v.type, ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, pair);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_new(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = ecs_value_new(world, ecs_id(ecs_i32_t));
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 0);

    ecs_value_fini(world, &v);
    test_assert(v.type == 0);
    test_assert(v.ptr == NULL);

    ecs_fini(world);
}

void Cursor_value_api_init(void) {
    ecs_world_t *world = ecs_init();

    int32_t value = 10;
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_i32_t), &value);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_assert(v.ptr != &value);
    test_int(*(int32_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_init_string(void) {
    ecs_world_t *world = ecs_init();

    char *value = "Hello";
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_string_t), &value);
    test_uint(v.type, ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "Hello");
    test_assert(*(char**)v.ptr != value);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_set(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    int32_t value = 10;
    ecs_value_set(world, &v, ecs_id(ecs_i32_t), &value);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_set_same_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    int32_t value = 10;
    ecs_value_set(world, &v, ecs_id(ecs_i32_t), &value);
    void *ptr = v.ptr;

    value = 20;
    ecs_value_set(world, &v, ecs_id(ecs_i32_t), &value);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr == ptr);
    test_int(*(int32_t*)v.ptr, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_set_different_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    int32_t value = 10;
    ecs_value_set(world, &v, ecs_id(ecs_i32_t), &value);
    test_uint(v.type, ecs_id(ecs_i32_t));

    char *str = "Hello";
    ecs_value_set(world, &v, ecs_id(ecs_string_t), &str);
    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "Hello");

    double f = 10.5;
    ecs_value_set(world, &v, ecs_id(ecs_f64_t), &f);
    test_uint(v.type, ecs_id(ecs_f64_t));
    test_flt(*(double*)v.ptr, 10.5);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_set_string_same_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    char *str = "Hello";
    ecs_value_set(world, &v, ecs_id(ecs_string_t), &str);
    test_str(*(char**)v.ptr, "Hello");

    str = "World";
    ecs_value_set(world, &v, ecs_id(ecs_string_t), &str);
    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "World");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Cursor_value_api_copy(void) {
    ecs_world_t *world = ecs_init();

    char *str = "Hello";
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_string_t), &str);

    ecs_value_t dst = {0};
    ecs_value_copy(world, &dst, &src);

    test_uint(dst.type, ecs_id(ecs_string_t));
    test_assert(dst.ptr != NULL);
    test_assert(dst.ptr != src.ptr);
    test_str(*(char**)dst.ptr, "Hello");
    test_str(*(char**)src.ptr, "Hello");

    ecs_value_fini(world, &src);
    ecs_value_fini(world, &dst);

    ecs_fini(world);
}

void Cursor_value_api_copy_different_type(void) {
    ecs_world_t *world = ecs_init();

    char *str = "Hello";
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_string_t), &str);

    int32_t value = 10;
    ecs_value_t dst = ecs_value_init(world, ecs_id(ecs_i32_t), &value);
    ecs_value_copy(world, &dst, &src);

    test_uint(dst.type, ecs_id(ecs_string_t));
    test_assert(dst.ptr != NULL);
    test_assert(dst.ptr != src.ptr);
    test_str(*(char**)dst.ptr, "Hello");

    ecs_value_fini(world, &src);
    ecs_value_fini(world, &dst);

    ecs_fini(world);
}

void Cursor_value_api_copy_ctor(void) {
    ecs_world_t *world = ecs_init();

    char *str = "Hello";
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_string_t), &str);

    ecs_value_t dst;
    ecs_value_copy_ctor(world, &dst, &src);

    test_uint(dst.type, ecs_id(ecs_string_t));
    test_assert(dst.ptr != NULL);
    test_assert(dst.ptr != src.ptr);
    test_str(*(char**)dst.ptr, "Hello");

    ecs_value_fini(world, &src);
    ecs_value_fini(world, &dst);

    ecs_fini(world);
}

void Cursor_value_api_move(void) {
    ecs_world_t *world = ecs_init();

    char *str = "Hello";
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_string_t), &str);
    void *src_ptr = src.ptr;

    int32_t value = 10;
    ecs_value_t dst = ecs_value_init(world, ecs_id(ecs_i32_t), &value);
    ecs_value_move(world, &dst, &src);

    test_uint(dst.type, ecs_id(ecs_string_t));
    test_assert(dst.ptr == src_ptr);
    test_str(*(char**)dst.ptr, "Hello");
    test_assert(src.type == 0);
    test_assert(src.ptr == NULL);

    ecs_value_fini(world, &dst);

    ecs_fini(world);
}

void Cursor_value_api_move_ctor(void) {
    ecs_world_t *world = ecs_init();

    char *str = "Hello";
    ecs_value_t src = ecs_value_init(world, ecs_id(ecs_string_t), &str);
    void *src_ptr = src.ptr;

    ecs_value_t dst;
    ecs_value_move_ctor(world, &dst, &src);

    test_uint(dst.type, ecs_id(ecs_string_t));
    test_assert(dst.ptr == src_ptr);
    test_str(*(char**)dst.ptr, "Hello");
    test_assert(src.type == 0);
    test_assert(src.ptr == NULL);

    ecs_value_fini(world, &dst);

    ecs_fini(world);
}

void Cursor_value_component_lifecycle(void) {
    typedef struct {
        ecs_value_t v;
    } S;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(S) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .members = {
            { "v", ecs_id(ecs_value_t) }
        }
    });

    ecs_entity_t e1 = ecs_new(world);
    S *s = ecs_ensure_id(world, e1, ecs_id(S), sizeof(S));
    test_assert(s != NULL);
    test_assert(s->v.type == 0);
    test_assert(s->v.ptr == NULL);

    char *str = "Hello";
    ecs_value_set(world, &s->v, ecs_id(ecs_string_t), &str);
    ecs_modified_id(world, e1, ecs_id(S));

    ecs_entity_t e2 = ecs_new(world);
    S *s2 = ecs_ensure_id(world, e2, ecs_id(S), sizeof(S));
    const S *s1 = ecs_get_id(world, e1, ecs_id(S));
    ecs_value_copy(world, &s2->v, &s1->v);

    test_uint(s2->v.type, ecs_id(ecs_string_t));
    test_str(*(char**)s2->v.ptr, "Hello");
    test_assert(s2->v.ptr != s1->v.ptr);

    ecs_delete(world, e1);
    ecs_delete(world, e2);

    ecs_fini(world);
}

void Cursor_map_bitmask_i32_invalid_constant(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t value = {0};

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);

    test_int(0, ecs_meta_push(&cur));
    ecs_log_set_level(-4);
    test_assert(0 != ecs_meta_member(&cur, "Yellow"));
    test_assert(0 != ecs_meta_member(&cur, "Lettuce|Yellow"));
    test_int(0, ecs_meta_pop(&cur));

    test_int(ecs_map_count(&value), 0);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void Cursor_set_bitmask_long_token(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_bitmask(world, {
        .constants = {
            { "Bacon" },
            { "Lettuce" }
        }
    });
    test_assert(t != 0);

    char str[2048 + 16];
    ecs_os_memset(str, 'X', 2048);
    ecs_os_strcpy(&str[2048], "|Lettuce");

    uint32_t value = 0;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    ecs_log_set_level(-4);
    test_assert(0 != ecs_meta_set_string(&cur, str));
    ecs_log_set_level(-1);

    cur = ecs_meta_cursor(world, t, &value);
    test_int(0, ecs_meta_set_string(&cur, "Bacon|Lettuce"));
    test_uint(value, 3);

    ecs_fini(world);
}

void Cursor_set_enum_bitmask_invalid_value(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {{ "Red" }, { "Green" }, { "Blue" }}
    });

    ecs_entity_t b = ecs_bitmask(world, {
        .constants = {{ "Bacon" }, { "Lettuce" }}
    });

    int32_t enum_value = 1;
    uint32_t bitmask_value = 1;

    ecs_log_set_level(-4);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &enum_value);
    test_fail( ecs_meta_set_int(&cur, 7) );
    test_int(enum_value, 1);

    cur = ecs_meta_cursor(world, b, &bitmask_value);
    test_fail( ecs_meta_set_uint(&cur, 7) );
    test_uint(bitmask_value, 1);
    test_ok( ecs_meta_set_uint(&cur, 3) );
    test_uint(bitmask_value, 3);

    ecs_fini(world);
}

void Cursor_push_exceeds_max_depth(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_id(ecs_i32_t);
    for (int i = 0; i < ECS_META_MAX_SCOPE_DEPTH + 2; i ++) {
        t = ecs_struct_init(world, &(ecs_struct_desc_t){
            .members = {{"a", t}}
        });
        test_assert(t != 0);
    }

    ecs_value_t v = ecs_value_new(world, t);
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, v.ptr);
    for (int i = 0; i < ECS_META_MAX_SCOPE_DEPTH - 1; i ++) {
        test_ok(ecs_meta_push(&cur));
    }

    ecs_log_set_level(-4);
    test_fail(ecs_meta_push(&cur));
    test_int(cur.depth, ECS_META_MAX_SCOPE_DEPTH - 1);

    ecs_value_fini(world, &v);
    ecs_fini(world);
}

void Cursor_pop_after_failed_push(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    int32_t v = 0;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &v);
    test_ok(ecs_meta_push(&cur));
    ecs_log_set_level(-4);
    test_fail(ecs_meta_push(&cur));
    test_ok(ecs_meta_pop(&cur));
    test_int(cur.depth, 0);

    ecs_fini(world);
}

void Cursor_vector_elem_out_of_range(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t v = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    ecs_entity_t t = ecs_struct(world, { .members = {{"v", v}} });

    ecs_vec_t value = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, &value);
    test_ok(ecs_meta_push(&cur));
    ecs_log_set_level(-4);
    test_fail(ecs_meta_dotmember(&cur, "v[4294967295]"));
    test_fail(ecs_meta_dotmember(&cur, "v[1073741824]"));
    test_ok(ecs_meta_member(&cur, "v"));
    test_ok(ecs_meta_push(&cur));
    test_fail(ecs_meta_elem(&cur, -1));
    test_int(value.count, 0);

    ecs_fini(world);
}

void Cursor_set_float_out_of_range_64bit(void) {
    ecs_world_t *world = ecs_init();

    int64_t i = 0;
    uint64_t u = 0;
    ecs_meta_cursor_t ci = ecs_meta_cursor(world, ecs_id(ecs_i64_t), &i);
    ecs_meta_cursor_t cu = ecs_meta_cursor(world, ecs_id(ecs_u64_t), &u);

    ecs_log_set_level(-4);
    test_fail(ecs_meta_set_float(&ci, 9223372036854775808.0));
    test_fail(ecs_meta_set_float(&cu, 18446744073709551616.0));
    test_fail(ecs_meta_set_float(&ci, (double)NAN));
    test_ok(ecs_meta_set_float(&ci, -9223372036854775808.0));
    test_assert(i == INT64_MIN);
    test_ok(ecs_meta_set_float(&cu, 18446744073709549568.0));
    test_assert(u == 18446744073709549568u);

    ecs_fini(world);
}

void Cursor_set_string_enum_constant_w_string_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {{ "Red" }, { "Green" }}
    });
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t blue = ecs_entity(world, { .name = "Blue", .parent = e });
    const char *str = "Blue";
    ecs_set_id(world, blue, ecs_pair(EcsConstant, ecs_id(ecs_string_t)),
        sizeof(ecs_string_t), &str);

    int32_t value = 1;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &value);
    test_fail(ecs_meta_set_string(&cur, "Blue"));
    test_int(value, 1);

    test_ok(ecs_meta_set_string(&cur, "Red"));
    test_int(value, 0);

    ecs_fini(world);
}

void Cursor_set_string_enum_constant_w_invalid_value_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {{ "Red" }, { "Green" }}
    });
    test_assert(e != 0);

    ecs_log_set_level(-4);
    ecs_entity_t blue = ecs_entity(world, { .name = "Blue", .parent = e });
    ecs_set_pair_second(world, blue, EcsConstant, ecs_i64_t, {5});

    int32_t value = 1;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, e, &value);
    test_fail(ecs_meta_set_string(&cur, "Blue"));
    test_int(value, 1);

    ecs_fini(world);
}

void Cursor_opaque_set_int_to_char_out_of_signed_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_char);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_char),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = char_set
    });

    Opaque_char v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_char), &v);
    test_int(0, ecs_meta_set_int(&cur, 200));
    test_int((unsigned char)v.value, 200);

    ecs_fini(world);
}

void Cursor_opaque_set_uint_to_char_out_of_signed_range(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Opaque_char);

    ecs_opaque(world, {
        .entity = ecs_id(Opaque_char),
        .type.as_type = ecs_id(ecs_char_t),
        .type.assign_char = char_set
    });

    Opaque_char v = { 0 };

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(Opaque_char), &v);
    test_int(0, ecs_meta_set_uint(&cur, 200));
    test_int((unsigned char)v.value, 200);

    ecs_fini(world);
}

void Cursor_vector_elem_dtor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_DTOR_ILLEGAL
    });

    ecs_entity_t v = ecs_vector(world, { .type = t });

    ecs_vec_t value = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, v, &value);
    test_ok(ecs_meta_push(&cur));

    ecs_log_set_level(-4);
    test_fail(ecs_meta_push(&cur));
    test_int(value.count, 0);

    ecs_vec_fini(NULL, &value, 4);

    ecs_fini(world);
}

void Cursor_vector_elem_ctor_illegal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ "x", ecs_id(ecs_i32_t) }}
    });
    ecs_set_hooks_id(world, t, &(ecs_type_hooks_t){
        .flags = ECS_TYPE_HOOK_CTOR_ILLEGAL
    });

    ecs_entity_t v = ecs_vector(world, { .type = t });

    ecs_vec_t value = {0};
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, v, &value);
    test_ok(ecs_meta_push(&cur));

    ecs_log_set_level(-4);
    test_fail(ecs_meta_push(&cur));
    test_int(value.count, 0);

    ecs_vec_fini(NULL, &value, 4);

    ecs_fini(world);
}

void Cursor_set_string_to_f32_value(void) {
    ecs_world_t *world = ecs_init();

    char *value = NULL;

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_string_t), &value);

    ecs_f32_t f = 0.2f;
    test_ok( ecs_meta_set_value(&cur, &ecs_value_ptr(ecs_f32_t, &f)) );
    test_str(value, "0.2");

    ecs_f64_t d = 0.1;
    test_ok( ecs_meta_set_value(&cur, &ecs_value_ptr(ecs_f64_t, &d)) );
    test_str(value, "0.1");

    ecs_os_free(value);

    ecs_fini(world);
}

void Cursor_array_next_out_of_bounds_no_ptr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_array(world, { .type = ecs_id(ecs_i32_t), .count = 2 });

    ecs_meta_cursor_t cur = ecs_meta_cursor(world, t, NULL);
    test_ok(ecs_meta_push(&cur));
    test_ok(ecs_meta_next(&cur));

    ecs_log_set_level(-4);
    test_fail(ecs_meta_next(&cur));

    ecs_fini(world);
}

void Cursor_set_negative_zero_to_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_bool_t value = true;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_bool_t), &value);
    test_ok( ecs_meta_set_float(&cur, -0.0) );
    test_bool(value, false);

    value = true;
    ecs_f32_t f = -0.0f;
    test_ok( ecs_meta_set_value(&cur, &ecs_value_ptr(ecs_f32_t, &f)) );
    test_bool(value, false);

    value = true;
    ecs_f64_t d = -0.0;
    test_ok( ecs_meta_set_value(&cur, &ecs_value_ptr(ecs_f64_t, &d)) );
    test_bool(value, false);

    ecs_fini(world);
}

void Cursor_get_negative_zero_as_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_f32_t f = -0.0f;
    ecs_meta_cursor_t cur = ecs_meta_cursor(world, ecs_id(ecs_f32_t), &f);
    test_bool(ecs_meta_get_bool(&cur), false);

    ecs_f64_t d = -0.0;
    cur = ecs_meta_cursor(world, ecs_id(ecs_f64_t), &d);
    test_bool(ecs_meta_get_bool(&cur), false);

    ecs_fini(world);
}
