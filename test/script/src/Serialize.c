#include <script.h>
#include <math.h>


void Serialize_bool(void) {
    ecs_world_t *world = ecs_init();

    {
    bool value = true;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_bool_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "true");
    ecs_os_free(expr);
    }

    {
    bool value = false;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_bool_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "false");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_byte(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_byte_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_byte_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_byte_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_byte_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_byte_t value = 11;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_byte_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "11");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_char(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_char_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_char_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_char_t value = 'a';
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_char_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"a\"");
    ecs_os_free(expr);
    }

    {
    ecs_char_t value = '"';
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_char_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"\\\"\"");
    ecs_os_free(expr);
    }

    {
    ecs_char_t value = '\'';
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_char_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"'\"");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_i8(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_i8_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i8_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_i8_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i8_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_i8_t value = -10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i8_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_i16(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_i16_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i16_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_i16_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i16_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_i16_t value = -10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i16_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_i32(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_i32_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_i32_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_i32_t value = -10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_i64(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_i64_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_i64_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_i64_t value = -10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_i64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_iptr(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_iptr_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_iptr_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_iptr_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_iptr_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_iptr_t value = -10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_iptr_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_u8(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_u8_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u8_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_u8_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u8_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_u16(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_u16_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u16_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_u16_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u16_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_u32(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_u32_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_u32_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_u64(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_u64_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_u64_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    {
    ecs_u64_t value = 2366700781656087864;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_u64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "2366700781656087864");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_uptr(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_uptr_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_uptr_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_uptr_t value = 10;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_uptr_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_float(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f32_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_f32_t value = 10.5;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10.5");
    ecs_os_free(expr);
    }

    {
    ecs_f32_t value = -10.5;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10.5");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_double(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f64_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    ecs_f64_t value = 10.5;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "10.5");
    ecs_os_free(expr);
    }

    {
    ecs_f64_t value = -10.5;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "-10.5");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_float_nan(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f32_t value = NAN;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "NaN");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_float_inf(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f32_t value = INFINITY;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "Inf");
    ecs_os_free(expr);
    }

    {
    ecs_f32_t value = -INFINITY;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "Inf");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_double_nan(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f64_t value = NAN;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "NaN");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_double_inf(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f64_t value = INFINITY;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "Inf");
    ecs_os_free(expr);
    }

    {
    ecs_f64_t value = -INFINITY;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "Inf");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_string(void) {
    ecs_world_t *world = ecs_init();

    {
    const char* value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_string_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "null");
    ecs_os_free(expr);
    }

    {
    const char *value = "Hello World";
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_string_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"Hello World\"");
    ecs_os_free(expr);
    }

    {
    const char *value = "Hello \\World";
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_string_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"Hello \\\\World\"");
    ecs_os_free(expr);
    }

    {
    const char *value = "Hello \"World\"";
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_string_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"Hello \\\"World\\\"\"");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_entity(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_entity_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_entity_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "#0");
    ecs_os_free(expr);
    }

    {
    ecs_entity_t value = EcsFlecsCore;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_entity_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "flecs.core");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_entity_10k(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_entity_t value = 10000;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_entity_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "#10000");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_id(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_id_t value = 0;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_id_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "#0");
    ecs_os_free(expr);
    }

    {
    ecs_id_t value = EcsFlecsCore;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_id_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "flecs.core");
    ecs_os_free(expr);
    }

    {
    ecs_id_t value = ecs_pair(EcsChildOf, EcsFlecsCore);
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_id_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "(ChildOf,flecs.core)");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_enum(void) {
    typedef enum {
        Red, Blue, Green
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_enum_init(world, &(ecs_enum_desc_t){
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        }
    });

    test_assert(t != 0);

    {
    T value = Red;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    T value = Blue;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    T value = Green;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    T value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_i8(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_i8_t)
    });

    test_assert(e != 0);

    {
    int8_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    int8_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    int8_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    int8_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_i16(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_i16_t)
    });

    test_assert(e != 0);

    {
    int16_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    int16_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    int16_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    int16_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_i32(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_i32_t)
    });

    test_assert(e != 0);

    {
    int32_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    int32_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    int32_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    int32_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_i64(void) {
    enum E { Red, Blue, Green };

    uint64_t Large = 1ll << 40;

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}, {"Large", Large}
        },
        .underlying_type = ecs_id(ecs_i64_t)
    });

    test_assert(e != 0);

    {
    int64_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    int64_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    int64_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    int64_t value = Large;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Large");
    ecs_os_free(expr);
    }

    {
    int64_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_iptr(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_iptr_t)
    });

    test_assert(e != 0);

    {
    intptr_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    intptr_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    intptr_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    intptr_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_u8(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_u8_t)
    });

    test_assert(e != 0);

    {
    uint8_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    uint8_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    uint8_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    uint8_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_u16(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_u16_t)
    });

    test_assert(e != 0);

    {
    uint16_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    uint16_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    uint16_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    uint16_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_u32(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_u32_t)
    });

    test_assert(e != 0);

    {
    uint32_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    uint32_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    uint32_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    uint32_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_u64(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_u64_t)
    });

    test_assert(e != 0);

    {
    uint64_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    uint64_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    uint64_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    uint64_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_enum_underlying_uptr(void) {
    enum E { Red, Blue, Green };

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum(world, {
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_uptr_t)
    });

    test_assert(e != 0);

    {
    uintptr_t value = Red;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Red");
    ecs_os_free(expr);
    }

    {
    uintptr_t value = Blue;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Blue");
    ecs_os_free(expr);
    }

    {
    uintptr_t value = Green;
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr != NULL);
    test_str(expr, "Green");
    ecs_os_free(expr);
    }

    {
    uintptr_t value = 10;
    ecs_log_set_level(-4);
    char *expr = ecs_ptr_to_expr(world, e, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_bitmask(void) {
    uint32_t Lettuce = 0x1;
    uint32_t Bacon =   0x1 << 1;
    uint32_t Tomato =  0x1 << 2;
    uint32_t Cheese =  0x1 << 3;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}, {"Cheese"}, {"BLT", Bacon | Lettuce | Tomato}
        }
    });

    test_assert(t != 0);

    {
    uint32_t value = 0;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "0");
    ecs_os_free(expr);
    }

    {
    uint32_t value = Lettuce;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Lettuce");
    ecs_os_free(expr);
    }

    {
    uint32_t value = Bacon;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Bacon");
    ecs_os_free(expr);
    }

    {
    uint32_t value = Lettuce | Bacon;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Bacon|Lettuce");
    ecs_os_free(expr);
    }

    {
    uint32_t value = Lettuce | Bacon | Tomato | Cheese;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "Bacon|Tomato|Lettuce|Cheese");
    ecs_os_free(expr);
    }

    {
    ecs_log_set_level(-4);
    uint32_t value = 16;
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_struct_enum(void) {
    typedef enum {
        Red, Blue, Green
    } E;

    typedef struct {
        E x;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        }
    });

    test_assert(e != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", e}
        }
    });

    test_assert(t != 0);

    {
    T value = {Red};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Red}");
    ecs_os_free(expr);
    }

    {
    T value = {Blue};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Blue}");
    ecs_os_free(expr);
    }

    {
    T value = {Green};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Green}");
    ecs_os_free(expr);
    }

    {
    ecs_log_set_level(-4);
    T value = {10};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_struct_bitmask(void) {
    typedef struct {
        uint32_t x;
    } T;

    uint32_t Lettuce = 0x1;
    uint32_t Bacon =   0x1 << 1;
    uint32_t Tomato =  0x1 << 2;
    uint32_t Cheese =  0x1 << 3;

    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}, {"Cheese"}, {"BLT", Bacon | Lettuce | Tomato}
        }
    });

    test_assert(b != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", b}
        }
    });

    test_assert(t != 0);

    {
    T value = {0};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: 0}");
    ecs_os_free(expr);
    }

    {
    T value = {Lettuce};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Lettuce}");
    ecs_os_free(expr);
    }

    {
    T value = {Bacon};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Bacon}");
    ecs_os_free(expr);
    }

    {
    T value = {Lettuce | Bacon};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Bacon|Lettuce}");
    ecs_os_free(expr);
    }

    {
    T value = {Lettuce | Bacon | Tomato | Cheese};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: Bacon|Tomato|Lettuce|Cheese}");
    ecs_os_free(expr);
    }

    {
    ecs_log_set_level(-4);
    T value = {16};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr == NULL);
    }

    ecs_fini(world);
}

void Serialize_struct_i32(void) {
    typedef struct {
        int32_t x;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    T value = {10};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: 10}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_i32_i32(void) {
    typedef struct {
        int32_t x;
        int32_t y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    T value = {10, 20};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: 10, y: 20}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_entity(void) {
    typedef struct {
        ecs_entity_t e;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        }
    });

    T value = {EcsFlecsCore};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{e: flecs.core}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_id(void) {
    typedef struct {
        ecs_id_t e;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"e", ecs_id(ecs_id_t)}
        }
    });

    T value = {EcsFlecsCore};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{e: flecs.core}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_entity_entity_after_float(void) {
    typedef struct {
        int32_t v;
        ecs_entity_t e;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)},
            {"e", ecs_id(ecs_entity_t)}
        }
    });

    T value = {10, EcsFlecsCore};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{v: 10, e: flecs.core}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_nested_i32(void) {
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

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"n_1", n1},
        }
    });

    T value = {{10}};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: {x: 10}}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_nested_i32_i32(void) {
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

    T value = {{10, 20}};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: {x: 10, y: 20}}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_2_nested_i32_i32(void) {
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
            {"n_2", n1}
        }
    });

    T value = {{10, 20}, {30, 40}};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: {x: 10, y: 20}, n_2: {x: 30, y: 40}}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_i32_array_3(void) {
    typedef struct {
        int32_t x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t), 3}
        }
    });

    T value = {{10, 20, 30}};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: [10, 20, 30]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_struct_i32_array_3(void) {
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

    T value = {{ {10}, {20}, {30} }};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: [{x: 10}, {x: 20}, {x: 30}]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_struct_i32_i32_array_3(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } N1;

    typedef struct {
        N1 n_1[3];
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
            {"n_1", n1, 3}
        }
    });

    T value = {{ {10, 20}, {30, 40}, {50, 60} }};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: [{x: 10, y: 20}, {x: 30, y: 40}, {x: 50, y: 60}]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_w_array_type_i32_i32(void) {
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

    T value = { .n_1 = { 10, 20 }};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: [10, 20]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_w_2_array_type_i32_i32(void) {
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

    T value = { .n_1 = { 10, 20 }, { 30, 40 }};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: [10, 20], n_2: [30, 40]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_w_array_type_struct(void) {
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

    T value = { .n_1 = {{ 10, 20 }, { 30, 40 }}};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: [{x: 10, y: 20}, {x: 30, y: 40}]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_w_2_array_type_struct(void) {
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

    T value = { 
        .n_1 = {{ 10, 20 }, { 30, 40 }}, 
        .n_2 = {{ 50, 60 }, { 70, 80 }} 
    };

    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{n_1: [{x: 10, y: 20}, {x: 30, y: 40}], n_2: [{x: 50, y: 60}, {x: 70, y: 80}]}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_struct_partial(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_id(PositionI),
        .members = {
            {"y", ecs_id(ecs_i32_t), .offset = offsetof(PositionI, y)}
        }
    });

    PositionI value = {10, 20};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{y: 20}");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_array_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_array_init(world, &(ecs_array_desc_t){
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    int32_t value[] = {10, 20, 30};
    char *expr = ecs_ptr_to_expr(world, t, value);
    test_assert(expr != NULL);
    test_str(expr, "[10, 20, 30]");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_array_struct_i32_i32(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_id(PositionI),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_array_init(world, &(ecs_array_desc_t){
        .type = ecs_id(PositionI),
        .count = 3
    });

    PositionI value[] = {{10, 20}, {30, 40}, {50, 60}};
    char *expr = ecs_ptr_to_expr(world, t, value);
    test_assert(expr != NULL);
    test_str(expr, "[{x: 10, y: 20}, {x: 30, y: 40}, {x: 50, y: 60}]");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_array_array_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, { .name = "A" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t t = ecs_array_init(world, &(ecs_array_desc_t){
        .entity = ecs_entity(world, { .name = "T" }),
        .type = a,
        .count = 3
    });

    typedef int32_t A[2];
    A value[] = {{10, 20}, {30, 40}, {50, 60}};

    char *expr = ecs_ptr_to_expr(world, t, value);
    test_assert(expr != NULL);
    test_str(expr, "[[10, 20], [30, 40], [50, 60]]");
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_vector_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector_init(world, &(ecs_vector_desc_t){
        .type = ecs_id(ecs_i32_t)
    });

    ecs_vec_t v;
    ecs_vec_init_t(NULL, &v, ecs_i32_t, 3);
    ecs_vec_append_t(NULL, &v, ecs_i32_t)[0] = 10;
    ecs_vec_append_t(NULL, &v, ecs_i32_t)[0] = 20;
    ecs_vec_append_t(NULL, &v, ecs_i32_t)[0] = 30;

    char *expr = ecs_ptr_to_expr(world, t, &v);
    test_assert(expr != NULL);
    test_str(expr, "[10, 20, 30]");
    ecs_os_free(expr);

    ecs_vec_fini_t(NULL, &v, ecs_i32_t);

    ecs_fini(world);
}

void Serialize_vector_struct_i32_i32(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_id(PositionI),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_vector_init(world, &(ecs_vector_desc_t){
        .type = ecs_id(PositionI)
    });

    ecs_vec_t v;
    ecs_vec_init_t(NULL, &v, PositionI, 3);
    ecs_vec_append_t(NULL, &v, PositionI)[0] = (PositionI){10, 20};
    ecs_vec_append_t(NULL, &v, PositionI)[0] = (PositionI){30, 40};
    ecs_vec_append_t(NULL, &v, PositionI)[0] = (PositionI){50, 60};

    char *expr = ecs_ptr_to_expr(world, t, &v);
    test_assert(expr != NULL);
    test_str(expr, "[{x: 10, y: 20}, {x: 30, y: 40}, {x: 50, y: 60}]");
    ecs_os_free(expr);

    ecs_vec_fini_t(NULL, &v, PositionI);

    ecs_fini(world);
}

void Serialize_vector_array_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_array_init(world, &(ecs_array_desc_t){
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t t = ecs_vector_init(world, &(ecs_vector_desc_t){
        .type = a
    });

    typedef int32_t IntArray[2];

    ecs_vec_t v;
    ecs_vec_init_t(NULL, &v, IntArray, 3);
    {
        IntArray *av = ecs_vec_append_t(NULL, &v, IntArray);
        av[0][0] = 10;
        av[0][1] = 20;
    }
    {
        IntArray *av = ecs_vec_append_t(NULL, &v, IntArray);
        av[0][0] = 30;
        av[0][1] = 40;
    }
    {
        IntArray *av = ecs_vec_append_t(NULL, &v, IntArray);
        av[0][0] = 50;
        av[0][1] = 60;
    }

    char *expr = ecs_ptr_to_expr(world, t, &v);
    test_assert(expr != NULL);
    test_str(expr, "[[10, 20], [30, 40], [50, 60]]");
    ecs_os_free(expr);

    ecs_vec_fini_t(NULL, &v, IntArray);

    ecs_fini(world);
}

void Serialize_escape_simple_string(void) {
    ecs_world_t *world = ecs_init();

    char *str = flecs_astresc('"', "Hello World");
    test_str(str, "Hello World");
    ecs_os_free(str);

    ecs_fini(world);
}

void Serialize_escape_newline(void) {
    ecs_world_t *world = ecs_init();

    char *str = flecs_astresc('"', "\n");
    test_str(str, "\\n");
    ecs_os_free(str);

    ecs_fini(world);
}

void Serialize_escape_2_newlines(void) {
    ecs_world_t *world = ecs_init();

    char *str = flecs_astresc('"', "\n\n");
    test_str(str, "\\n\\n");
    ecs_os_free(str);

    ecs_fini(world);
}

void Serialize_escape_string_w_trailing_newline(void) {
    ecs_world_t *world = ecs_init();

    char *str = flecs_astresc('"', "Hello World\n");
    test_str(str, "Hello World\\n");
    ecs_os_free(str);

    ecs_fini(world);
}

void Serialize_escape_string_w_2_trailing_newlines(void) {
    ecs_world_t *world = ecs_init();

    char *str = flecs_astresc('"', "Hello World\n\n");
    test_str(str, "Hello World\\n\\n");
    ecs_os_free(str);

    ecs_fini(world);
}

void Serialize_escape_string_w_delim(void) {
    ecs_world_t *world = ecs_init();

    char *str = flecs_astresc('"', "\"Hello World\"");
    test_str(str, "\\\"Hello World\\\"");
    ecs_os_free(str);

    ecs_fini(world);
}

// Custom serializer functions
static int serialize_invoked = 0;

typedef int32_t Int32;
typedef char* String;

typedef struct IntArray {
    Int32 elems[3];
} IntArray;

typedef struct IntVec {
    int32_t count;
    Int32 *elems;
} IntVec;

typedef struct StringVec {
    int32_t count;
    String *elems;
} StringVec;

static int Int32_serialize(const ecs_serializer_t *ser, const void *ptr) {
    test_assert(ser != NULL);
    test_assert(ptr != NULL);
    int result = ser->value(ser, ecs_id(ecs_i32_t), ptr);
    test_assert(result == 0);
    serialize_invoked ++;
    return result;
}

static int String_serialize(const ecs_serializer_t *ser, const void *ptr) {
    test_assert(ser != NULL);
    test_assert(ptr != NULL);
    int result = ser->value(ser, ecs_id(ecs_string_t), ptr);
    test_assert(result == 0);
    serialize_invoked ++;
    return result;
}

static int IntArray_serialize(const ecs_serializer_t *ser, const void *ptr) {
    test_assert(ser != NULL);
    test_assert(ptr != NULL);

    const IntArray *data = ptr;
    for (int i = 0; i < 3; i ++) {
        int result = ser->value(ser, ecs_id(ecs_i32_t), &data->elems[i]);
        test_assert(result == 0);
    }

    serialize_invoked ++;
    return 0;
}

static int IntVec_serialize(const ecs_serializer_t *ser, const void *ptr) {
    test_assert(ser != NULL);
    test_assert(ptr != NULL);

    const IntVec *data = ptr;
    for (int i = 0; i < data->count; i ++) {
        int result = ser->value(ser, ecs_id(ecs_i32_t), &data->elems[i]);
        test_assert(result == 0);
    }

    serialize_invoked ++;
    return 0;
}

static int StringVec_serialize(const ecs_serializer_t *ser, const void *ptr) {
    test_assert(ser != NULL);
    test_assert(ptr != NULL);

    const StringVec *data = ptr;
    for (int i = 0; i < data->count; i ++) {
        int result = ser->value(ser, ecs_id(ecs_string_t), &data->elems[i]);
        test_assert(result == 0);
    }

    serialize_invoked ++;
    return 0;
}

typedef struct Struct_3_member {
    int32_t x, y, z;
} Struct_3_member;

static int Struct_3_member_serialize(const ecs_serializer_t *ser, const void *ptr) {
    test_assert(ser != NULL);
    test_assert(ptr != NULL);

    const Struct_3_member *data = ptr;
    int result;

    result = ser->member(ser, "x");
    test_assert(result == 0);
    result = ser->value(ser, ecs_id(ecs_i32_t), &data->x);
    test_assert(result == 0);

    result = ser->member(ser, "y");
    test_assert(result == 0);
    result = ser->value(ser, ecs_id(ecs_i32_t), &data->y);
    test_assert(result == 0);

    result = ser->member(ser, "z");
    test_assert(result == 0);
    result = ser->value(ser, ecs_id(ecs_i32_t), &data->z);
    test_assert(result == 0);

    serialize_invoked ++;
    return 0;
}

void Serialize_opaque_i32(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Int32);

    ecs_opaque(world, {
        .entity = ecs_id(Int32),
        .type.as_type = ecs_primitive(world, { .kind = EcsI32 }),
        .type.serialize = Int32_serialize
    });

    Int32 v = 10;

    char *expr = ecs_ptr_to_expr(world, ecs_id(Int32), &v);
    test_assert(expr != NULL);
    test_str(expr, "10");
    ecs_os_free(expr);

    test_int(serialize_invoked, 1);

    ecs_fini(world);
}

void Serialize_opaque_string(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, String);

    ecs_opaque(world, {
        .entity = ecs_id(String),
        .type.as_type = ecs_primitive(world, { .kind = EcsString }),
        .type.serialize = String_serialize
    });

    String v = "Hello World";

    char *expr = ecs_ptr_to_expr(world, ecs_id(String), &v);
    test_assert(expr != NULL);
    test_str(expr, "\"Hello World\"");
    ecs_os_free(expr);

    test_int(serialize_invoked, 1);

    ecs_fini(world);
}

void Serialize_opaque_struct(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Struct_3_member);

    ecs_entity_t s = ecs_struct_init(world, &(ecs_struct_desc_t){
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    ecs_opaque(world, {
        .entity = ecs_id(Struct_3_member),
        .type.as_type = s,
        .type.serialize = Struct_3_member_serialize
    });

    Struct_3_member v = { 1, 2, 3 };

    char *expr = ecs_ptr_to_expr(world, ecs_id(Struct_3_member), &v);
    test_assert(expr != NULL);
    test_str(expr, "{x: 1, y: 2, z: 3}");
    ecs_os_free(expr);

    test_int(serialize_invoked, 1);

    ecs_fini(world);
}

void Serialize_opaque_array(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntArray);

    ecs_opaque(world, {
        .entity = ecs_id(IntArray),
        .type.as_type = ecs_array(world, { .count = 3, .type = ecs_id(ecs_i32_t) }),
        .type.serialize = IntArray_serialize
    });

    IntArray v = {{1, 2, 3}};

    char *expr = ecs_ptr_to_expr(world, ecs_id(IntArray), &v);
    test_assert(expr != NULL);
    test_str(expr, "[1, 2, 3]");
    ecs_os_free(expr);

    test_int(serialize_invoked, 1);

    ecs_fini(world);
}

void Serialize_opaque_vector(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, IntVec);

    ecs_opaque(world, {
        .entity = ecs_id(IntVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) }),
        .type.serialize = IntVec_serialize
    });

    IntVec v = {3, (int[]){1, 2, 3}};

    char *expr = ecs_ptr_to_expr(world, ecs_id(IntVec), &v);
    test_assert(expr != NULL);
    test_str(expr, "[1, 2, 3]");
    ecs_os_free(expr);

    test_int(serialize_invoked, 1);

    ecs_fini(world);
}

void Serialize_opaque_string_vector(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, StringVec);

    ecs_opaque(world, {
        .entity = ecs_id(StringVec),
        .type.as_type = ecs_vector(world, { .type = ecs_id(ecs_string_t) }),
        .type.serialize = StringVec_serialize
    });

    StringVec v = {2, (String[]){"Hello", "World"}};

    char *expr = ecs_ptr_to_expr(world, ecs_id(StringVec), &v);
    test_assert(expr != NULL);
    test_str(expr, "[\"Hello\", \"World\"]");
    ecs_os_free(expr);

    test_int(serialize_invoked, 1);

    ecs_fini(world);
}

void Serialize_map_i64_i32_1(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, 10) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[10: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_i64_i32_3(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, 10) = 100;
    *(int32_t*)ecs_map_ensure(&m, 20) = 200;
    *(int32_t*)ecs_map_ensure(&m, 30) = 300;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[10: 100, 20: 200, 30: 300]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_i64_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(char**)ecs_map_ensure(&m, 10) = ecs_os_strdup("Hello");

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[10: \"Hello\"]");
    ecs_os_free(expr);

    ecs_map_iter_t it = ecs_map_iter(&m);
    while (ecs_map_next(&it)) {
        ecs_os_free(*(char**)&it.res[1]);
    }

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_entity_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_entity_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, e1) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[e1: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_i64_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y, z;
    } N;

    ecs_entity_t n = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i64_t),
        .type = n
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    N *ptr = ecs_map_ensure_alloc_t(&m, N, 10);
    ptr->x = 1;
    ptr->y = 2;
    ptr->z = 3;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[10: {x: 1, y: 2, z: 3}]");
    ecs_os_free(expr);

    ecs_map_iter_t it = ecs_map_iter(&m);
    while (ecs_map_next(&it)) {
        ecs_os_free(ecs_map_ptr(&it));
    }

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_empty(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_bool_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_bool_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, false) = 10;
    *(int32_t*)ecs_map_ensure(&m, true) = 20;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[false: 10, true: 20]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_char_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_char_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, 'a') = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[a: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_i32_i32_negative_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, (uint32_t)-10) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[-10: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_u64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_u64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, UINT64_MAX) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[18446744073709551615: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_enum_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, 1) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[Green: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);

    ecs_fini(world);
}

void Serialize_map_bitmask_i32(void) {
    ecs_world_t *world = ecs_init();

    uint32_t Lettuce = 0x1;
    uint32_t Bacon =   0x1 << 1;

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    {
    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, Lettuce | Bacon) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[Bacon|Lettuce: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);
    }

    {
    ecs_map_t m;
    ecs_map_init(&m, NULL);
    *(int32_t*)ecs_map_ensure(&m, 0) = 100;

    char *expr = ecs_ptr_to_expr(world, t, &m);
    test_assert(expr != NULL);
    test_str(expr, "[0: 100]");
    ecs_os_free(expr);

    ecs_map_fini(&m);
    }

    ecs_fini(world);
}

void Serialize_value_i64(void) {
    ecs_world_t *world = ecs_init();

    int64_t value = 10;
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_i64_t), &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);
    test_str(expr, "{i64: 10}");
    ecs_os_free(expr);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Serialize_value_u16(void) {
    ecs_world_t *world = ecs_init();

    uint16_t value = 10;
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_u16_t), &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);
    test_str(expr, "{u16: 10}");
    ecs_os_free(expr);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Serialize_value_f64(void) {
    ecs_world_t *world = ecs_init();

    double value = 10.5;
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_f64_t), &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);
    test_str(expr, "{f64: 10.5}");
    ecs_os_free(expr);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Serialize_value_string(void) {
    ecs_world_t *world = ecs_init();

    char *value = "Hello World";
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_string_t), &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);
    test_str(expr, "{string: \"Hello World\"}");
    ecs_os_free(expr);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Serialize_value_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = EcsFlecsCore;
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_entity_t), &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);
    test_str(expr, "{entity: flecs.core}");
    ecs_os_free(expr);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Serialize_value_struct(void) {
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

    T value = {10, 20};
    ecs_value_t v = ecs_value_init(world, t, &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);
    test_str(expr, "{T: {x: 10, y: 20}}");
    ecs_os_free(expr);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void Serialize_struct_w_value(void) {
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

    int32_t i = 10;
    S value = { .v = ecs_value_init(world, ecs_id(ecs_i32_t), &i) };

    char *expr = ecs_ptr_to_expr(world, ecs_id(S), &value);
    test_assert(expr != NULL);
    test_str(expr, "{v: {i32: 10}}");
    ecs_os_free(expr);

    ecs_value_fini(world, &value.v);

    ecs_fini(world);
}

void Serialize_value_roundtrip(void) {
    ecs_world_t *world = ecs_init();

    uint16_t value = 10;
    ecs_value_t v = ecs_value_init(world, ecs_id(ecs_u16_t), &value);

    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_value_t), &v);
    test_assert(expr != NULL);

    ecs_value_t v2 = {0};
    const char *ptr = ecs_expr_run(world, expr,
        &ecs_value_ptr(ecs_value_t, &v2), NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    ecs_os_free(expr);

    test_uint(v2.type, ecs_id(ecs_u16_t));
    test_assert(v2.ptr != NULL);
    test_uint(*(uint16_t*)v2.ptr, 10);

    ecs_value_fini(world, &v);
    ecs_value_fini(world, &v2);

    ecs_fini(world);
}

void Serialize_string_w_interpolation_escaped(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("$(x) costs $5 $");
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_string_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"\\$(x) costs \\$5 \\$\"");

    char *result = NULL;
    test_assert(ecs_expr_run(world, expr,
        &ecs_value_ptr(ecs_string_t, &result), NULL) != NULL);
    test_str(result, value);

    ecs_os_free(result);
    ecs_os_free(expr);
    ecs_os_free(value);

    ecs_fini(world);
}

void Serialize_string_w_curly_brace_escaped(void) {
    ecs_world_t *world = ecs_init();

    char *value = ecs_os_strdup("{x} {} } {");
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_string_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"\\{x} \\{} } \\{\"");

    char *result = NULL;
    test_assert(ecs_expr_run(world, expr,
        &ecs_value_ptr(ecs_string_t, &result), NULL) != NULL);
    test_str(result, value);

    ecs_os_free(result);
    ecs_os_free(expr);
    ecs_os_free(value);

    ecs_fini(world);
}

void Serialize_string_w_braces_script_roundtrip(void) {
    typedef struct {
        char *text;
    } Label;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    Label value = { .text = "a {b} \\{c\\} \"d\" $e }\n{" };
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);

    char *code = flecs_asprintf("e { Label: %s }\n", expr);
    test_assert(ecs_script_run(world, "test", code, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Label *ptr = ecs_get_id(world, e, t);
    test_assert(ptr != NULL);
    test_str(ptr->text, value.text);

    char *expr_2 = ecs_ptr_to_expr(world, t, ptr);
    test_str(expr_2, expr);

    ecs_os_free(expr_2);
    ecs_os_free(code);
    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_char_w_curly_brace_escaped(void) {
    ecs_world_t *world = ecs_init();

    ecs_char_t value = '{';
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_char_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "\"\\{\"");

    ecs_char_t result = 0;
    test_assert(ecs_expr_run(world, expr,
        &ecs_value_ptr(ecs_char_t, &result), NULL) != NULL);
    test_int(result, '{');

    ecs_os_free(expr);

    ecs_fini(world);
}

void Serialize_float_shortest(void) {
    typedef struct {
        ecs_f32_t x, y, z;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)},
            {"z", ecs_id(ecs_f32_t)}
        }
    });

    {
    T value = {60, 0.2f, 60};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: 60, y: 0.2, z: 60}");
    ecs_os_free(expr);
    }

    {
    T value = {6.8f, 2.4f, 5.6f};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: 6.8, y: 2.4, z: 5.6}");
    ecs_os_free(expr);
    }

    {
    T value = {-0.1f, 1e-7f, 3.4028235e38f};
    char *expr = ecs_ptr_to_expr(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: -0.1, y: 0.0000001, z: 3.4028235e38}");
    ecs_os_free(expr);
    }

    {
    T value = {0.2f, 6.8f, 1e-45f};
    char *expr = ecs_ptr_to_str(world, t, &value);
    test_assert(expr != NULL);
    test_str(expr, "{x: 0.2, y: 6.8, z: 1e-45}");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_double_shortest(void) {
    ecs_world_t *world = ecs_init();

    {
    ecs_f64_t value = 0.1;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0.1");
    ecs_os_free(expr);
    }

    {
    volatile ecs_f64_t a = 0.1, b = 0.2;
    ecs_f64_t value = a + b;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0.30000000000000004");
    ecs_os_free(expr);
    }

    {
    ecs_f64_t value = (ecs_f64_t)0.2f;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "0.20000000298023224");
    ecs_os_free(expr);
    }

    {
    ecs_f64_t value = 1e-20;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "1e-20");
    ecs_os_free(expr);
    }

    {
    ecs_f64_t value = 1e21;
    char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
    test_assert(expr != NULL);
    test_str(expr, "1e21");
    ecs_os_free(expr);
    }

    ecs_fini(world);
}

void Serialize_float_roundtrip(void) {
    ecs_world_t *world = ecs_init();

    uint32_t i;
    for (i = 1; i < 0x7F800000; i += 104729) {
        uint32_t bits[2] = { i, i | 0x80000000 };
        int j;
        for (j = 0; j < 2; j ++) {
            ecs_f32_t value, out = 0;
            memcpy(&value, &bits[j], sizeof(float));
            char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f32_t), &value);
            test_assert(expr != NULL);
            const char *ptr = ecs_expr_run(
                world, expr, &ecs_value_ptr(ecs_f32_t, &out), NULL);
            test_assert(ptr != NULL);
            test_assert(!memcmp(&value, &out, sizeof(float)));
            ecs_os_free(expr);
        }
    }

    ecs_fini(world);
}

void Serialize_double_roundtrip(void) {
    ecs_world_t *world = ecs_init();

    uint64_t i;
    for (i = 1; i < 0x7FF0000000000000; i += 0x0000DEADBEEF1234) {
        uint64_t bits[2] = { i, i | 0x8000000000000000 };
        int j;
        for (j = 0; j < 2; j ++) {
            ecs_f64_t value, out = 0;
            memcpy(&value, &bits[j], sizeof(double));
            char *expr = ecs_ptr_to_expr(world, ecs_id(ecs_f64_t), &value);
            test_assert(expr != NULL);
            const char *ptr = ecs_expr_run(
                world, expr, &ecs_value_ptr(ecs_f64_t, &out), NULL);
            test_assert(ptr != NULL);
            test_assert(!memcmp(&value, &out, sizeof(double)));
            ecs_os_free(expr);
        }
    }

    ecs_fini(world);
}
