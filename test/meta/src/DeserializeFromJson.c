#include <meta.h>
#include <math.h>

void DeserializeFromJson_struct_bool(void) {
    typedef struct {
        bool v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_bool_t)}
        }
    });

    test_assert(t != 0);

    T value = {false};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": true}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_bool(value.v, true);

    ecs_fini(world);
}

void DeserializeFromJson_struct_byte(void) {
    typedef struct {
        ecs_byte_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_byte_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_char(void) {
    typedef struct {
        ecs_char_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_char_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_char_literal(void) {
    typedef struct {
        ecs_char_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_char_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"a\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 'a');

    ecs_fini(world);
}

void DeserializeFromJson_struct_i8(void) {
    typedef struct {
        ecs_i8_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i8_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_i16(void) {
    typedef struct {
        ecs_i16_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i16_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_i32(void) {
    typedef struct {
        ecs_i32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_i64(void) {
    typedef struct {
        ecs_i64_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i64_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_iptr(void) {
    typedef struct {
        ecs_iptr_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_iptr_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_u8(void) {
    typedef struct {
        ecs_u8_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_u8_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_u16(void) {
    typedef struct {
        ecs_u16_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_u16_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_u32(void) {
    typedef struct {
        ecs_u32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_u32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_u64(void) {
    typedef struct {
        ecs_u64_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_u64_t)}
        }
    });

    test_assert(t != 0);

    {
        T value = {0};
        const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 0}", NULL);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == '\0');
        test_uint(value.v, 0);
    }

    {
        T value = {0};
        const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == '\0');
        test_uint(value.v, 10);
    }

    {
        T value = {0};
        const char *ptr = ecs_ptr_from_json(
            world, t, &value, "{\"v\": 2366700781656087864}", NULL);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == '\0');
        test_uint(value.v, 2366700781656087864);
    }

    {
        T value = {0};
        const char *ptr = ecs_ptr_from_json(
            world, t, &value, "{\"v\": \"2366700781656087864\"}", NULL);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == '\0');
        test_uint(value.v, 2366700781656087864);
    }

    ecs_fini(world);
}

void DeserializeFromJson_struct_uptr(void) {
    typedef struct {
        ecs_uptr_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_uptr_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_float(void) {
    typedef struct {
        ecs_f32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10.5}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_flt(value.v, 10.5);

    ecs_fini(world);
}

void DeserializeFromJson_struct_float_scientific_notation(void) {
    typedef struct {
        ecs_f32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.05e1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 10.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.5e0}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 15.0e-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10e-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.05E1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 10.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.5E0}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 15.0E-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10E-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1);

    ecs_fini(world);
}

void DeserializeFromJson_struct_double(void) {
    typedef struct {
        ecs_f64_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_f64_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10.5}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_flt(value.v, 10.5);

    ecs_fini(world);
}

void DeserializeFromJson_struct_double_scientific_notation(void) {
    typedef struct {
        ecs_f64_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_f64_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.05e1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 10.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.5e0}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 15.0e-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10e-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.05E1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 10.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 1.5E0}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 15.0E-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1.5);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": 10E-1}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    test_flt(value.v, 1);

    ecs_fini(world);
}

void DeserializeFromJson_struct_negative_int(void) {
    typedef struct {
        ecs_i32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": -10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, -10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_negative_float(void) {
    typedef struct {
        ecs_f32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": -10.5}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_flt(value.v, -10.5);

    ecs_fini(world);
}

void DeserializeFromJson_struct_string(void) {
    typedef struct {
        char* v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_string_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Hello World\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_str(value.v, "Hello World");

    ecs_os_free(value.v);

    ecs_fini(world);
}

void DeserializeFromJson_struct_string_w_unicode_escape(void) {
    typedef struct {
        char* v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_string_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"a\\u001bb\\u0041\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_str(value.v, "a\x1b" "bA");

    ecs_os_free(value.v);

    ecs_fini(world);
}

void DeserializeFromJson_struct_string_w_unicode_escape_utf8(void) {
    typedef struct {
        char* v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_string_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"v\": \"\\u00e9\\u20AC\\ud83d\\ude00\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_str(value.v, "\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80");

    ecs_os_free(value.v);

    ecs_fini(world);
}

void DeserializeFromJson_struct_string_w_unicode_escape_large(void) {
    typedef struct {
        char* v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_string_t)}
        }
    });

    test_assert(t != 0);

    char json[600];
    char expect[400];
    char *p = json;
    p += sprintf(p, "{\"v\": \"");
    int i;
    for (i = 0; i < 300; i ++) {
        *(p ++) = 'x';
        expect[i] = 'x';
    }
    sprintf(p, "\\u001b\\u00e9\"}");
    sprintf(&expect[300], "\x1b\xc3\xa9");

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, json, NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_str(value.v, expect);

    ecs_os_free(value.v);

    ecs_fini(world);
}

void DeserializeFromJson_struct_entity(void) {
    typedef struct {
        ecs_entity_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_entity_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"flecs.core\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, EcsFlecsCore);

    ecs_fini(world);
}

void DeserializeFromJson_struct_id(void) {
    typedef struct {
        ecs_id_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_id_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"flecs.core\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v, EcsFlecsCore);

    ecs_fini(world);
}

void DeserializeFromJson_struct_enum(void) {
    typedef enum {
        Red, Blue, Green
    } E;

    typedef struct {
        E v;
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
            {"v", e}
        }
    });

    test_assert(t != 0);

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Red\"}", NULL);
    test_assert(ptr != NULL);
    test_int(value.v, Red);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Blue\"}", NULL);
    test_assert(ptr != NULL);
    test_int(value.v, Blue);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Green\"}", NULL);
    test_assert(ptr != NULL);
    test_int(value.v, Green);
    }

    {
    ecs_log_set_level(-4);
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Black\"}", NULL);
    test_assert(ptr == NULL);
    }

    ecs_fini(world);
}

void DeserializeFromJson_struct_enum_underlying_i8(void) {
    enum E {
        Red, Blue, Green
    };

    typedef struct {
        int8_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_enum_init(world, &(ecs_enum_desc_t){
        .constants = {
            {"Red"}, {"Blue"}, {"Green"}
        },
        .underlying_type = ecs_id(ecs_i8_t)
    });

    test_assert(e != 0);

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", e}
        }
    });

    test_assert(t != 0);

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Red\"}", NULL);
    test_assert(ptr != NULL);
    test_int(value.v, Red);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Blue\"}", NULL);
    test_assert(ptr != NULL);
    test_int(value.v, Blue);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Green\"}", NULL);
    test_assert(ptr != NULL);
    test_int(value.v, Green);
    }

    {
    ecs_log_set_level(-4);
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\": \"Black\"}", NULL);
    test_assert(ptr == NULL);
    }

    ecs_fini(world);
}

void DeserializeFromJson_struct_bitmask(void) {
    uint32_t Lettuce = 0x1;
    uint32_t Bacon =   0x1 << 1;
    uint32_t Tomato =  0x1 << 2;
    uint32_t Cheese =  0x1 << 3;

    typedef struct {
        ecs_u32_t v;
    } T;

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
            {"v", b}
        }
    });

    test_assert(t != 0);

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\":\"Lettuce\"}", NULL);
    test_assert(ptr != NULL);
    test_uint(value.v, Lettuce);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\":\"Lettuce|Bacon\"}", NULL);
    test_assert(ptr != NULL);
    test_uint(value.v, Lettuce|Bacon);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\":\"Lettuce|Bacon|Tomato|Cheese\"}", NULL);
    test_assert(ptr != NULL);
    test_uint(value.v, Lettuce|Bacon|Tomato|Cheese);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\":\"BLT\"}", NULL);
    test_assert(ptr != NULL);
    test_uint(value.v, Lettuce|Bacon|Tomato);
    }

    {
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\":0}", NULL);
    test_assert(ptr != NULL);
    test_uint(value.v, 0);
    }

    {
    ecs_log_set_level(-4);
    T value = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"v\":\"Foo\"}", NULL);
    test_assert(ptr == NULL);
    }

    ecs_fini(world);
}

void DeserializeFromJson_struct_i32_i32(void) {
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

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"x\": 10, \"y\": 20}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.x, 10);
    test_int(value.y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_struct_nested_i32(void) {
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

    T value = {{0}};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"n_1\": {\"x\": 10}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1.x, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_nested_i32_i32(void) {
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

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"n_1\": {\"x\": 10, \"y\": 20}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_struct_2_nested_i32_i32(void) {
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

    T value = {{0}};

    const char *ptr = ecs_ptr_from_json(world, t, &value,
        "{\"n_1\": {\"x\": 10, \"y\": 20}, \"n_2\": {\"x\": 30, \"y\": 40}}", 
        NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1.x, 10);
    test_int(value.n_1.y, 20);
    test_int(value.n_2.x, 30);
    test_int(value.n_2.y, 40);

    ecs_fini(world);
}

void DeserializeFromJson_struct_i32_array_3(void) {
    typedef struct {
        ecs_entity_t x[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_entity_t), 3}
        }
    });

    test_assert(t != 0);

    T value = {0};

    ecs_make_alive(world, 10);
    ecs_make_alive(world, 20);
    ecs_make_alive(world, 30);

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"x\": [10, 20, 30]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.x[0], 10);
    test_int(value.x[1], 20);
    test_int(value.x[2], 30);

    ecs_fini(world);
}

void DeserializeFromJson_struct_struct_i32_array_3(void) {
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

    T value = {{{0}}};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"n_1\": [{\"x\": 10}, {\"x\": 20}, {\"x\": 30}]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1[0].x, 10);
    test_int(value.n_1[1].x, 20);
    test_int(value.n_1[2].x, 30);

    ecs_fini(world);
}

void DeserializeFromJson_struct_struct_i32_i32_array_3(void) {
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

    T value = {{{0}}};

    const char *ptr = ecs_ptr_from_json(world, t, &value,
        "{\"n_1\": [{\"x\": 10, \"y\": 20}, {\"x\": 30, \"y\": 40}, {\"x\": 50, \"y\": 60}]}"
        , NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1[0].x, 10);
    test_int(value.n_1[0].y, 20);
    test_int(value.n_1[1].x, 30);
    test_int(value.n_1[1].y, 40);
    test_int(value.n_1[2].x, 50);
    test_int(value.n_1[2].y, 60);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_array_type_i32_i32(void) {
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

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"n_1\": [10, 20]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1[0], 10);
    test_int(value.n_1[1], 20);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_2_array_type_i32_i32(void) {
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

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"n_1\": [10, 20], \"n_2\": [30, 40]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.n_1[0], 10);
    test_int(value.n_1[1], 20);
    test_int(value.n_2[0], 30);
    test_int(value.n_2[1], 40);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_array_member_i32(void) {
    typedef struct {
        ecs_i32_t foo[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"foo", ecs_id(ecs_i32_t), 3}
        }
    });

    T value = {{0}};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"foo[0]\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.foo[0], 10);
    test_int(value.foo[1], 0);
    test_int(value.foo[2], 0);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_array_member_struct(void) {
    typedef struct {
        ecs_i32_t x;
        ecs_i32_t y;
    } Elem;

    typedef struct {
        Elem foo[11];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t elem = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Elem"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"foo", elem, 11}
        }
    });

    T value = {{{0}}};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{\"foo[10].x\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.foo[0].x, 0);
    test_int(value.foo[0].y, 0);
    test_int(value.foo[10].x, 10);
    test_int(value.foo[10].y, 0);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_nested_member_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Point) != 0);

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    test_assert(ecs_id(Line) != 0);

    Line value = {0};

    const char *ptr = ecs_ptr_from_json(world, ecs_id(Line), &value,
        "{\"start.x\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.start.x, 10);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_2_nested_members_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Point) != 0);

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    test_assert(ecs_id(Line) != 0);

    Line value = {0};

    const char *ptr = ecs_ptr_from_json(world, ecs_id(Line), &value, 
        "{\"start.x\": 10, \"start.y\": 20, \"stop.x\": 30, \"stop.y\": 40}", 
            NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.start.x, 10);
    test_int(value.start.y, 20);
    test_int(value.stop.x, 30);
    test_int(value.stop.y, 40);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_nested_members_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        Line left;
        Line right;
    } TwoLines;

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Point) != 0);

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    test_assert(ecs_id(Line) != 0);

    ecs_entity_t ecs_id(TwoLines) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "TwoLines"}),
        .members = {
            {"left", ecs_id(Line)},
            {"right", ecs_id(Line)}
        }
    });

    test_assert(ecs_id(TwoLines) != 0);

    TwoLines value = {0};

    const char *ptr = ecs_ptr_from_json(world, ecs_id(TwoLines), &value,
        "{\"left.start\": {\"x\": 10, \"y\": 20}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.left.start.x, 10);
    test_int(value.left.start.y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_2_nested_members_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        Line left;
        Line right;
    } TwoLines;

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Point) != 0);

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    test_assert(ecs_id(Line) != 0);

    ecs_entity_t ecs_id(TwoLines) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "TwoLines"}),
        .members = {
            {"left", ecs_id(Line)},
            {"right", ecs_id(Line)}
        }
    });

    test_assert(ecs_id(TwoLines) != 0);

    TwoLines value = {0};

    const char *ptr = ecs_ptr_from_json(world, ecs_id(TwoLines), &value,
        "{\"left.start\": {\"x\": 10, \"y\": 20}, \"right.start\": {\"x\": 30, \"y\": 40}}", 
        NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.left.start.x, 10);
    test_int(value.left.start.y, 20);

    test_int(value.right.start.x, 30);
    test_int(value.right.start.y, 40);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_entity_named(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    char *json = ecs_entity_to_json(world, e, NULL);

    const char *r = ecs_entity_from_json(world, e, json, NULL);
    test_assert(r != NULL);
    ecs_os_free(json);

    test_str(ecs_get_name(world, e), "e");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_entity_named_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "parent.e" });
    char *json = ecs_entity_to_json(world, e, NULL);

    const char *r = ecs_entity_from_json(world, e, json, NULL);
    test_assert(r != NULL);
    ecs_os_free(json);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);

    test_str(ecs_get_name(world, e), "e");
    test_uint(parent, ecs_get_target(world, e, EcsChildOf, 0));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_entity_namespaced_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "ns.Position" }),
        .members = {
            { "x", .type = ecs_id(ecs_i32_t) },
            { "y", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});
    
    char *json = ecs_entity_to_json(world, e, NULL);
    ecs_set(world, e, Position, {0, 0});
    const char *r = ecs_entity_from_json(world, e, json, NULL);
    test_assert(r != NULL);
    ecs_os_free(json);

    test_str(ecs_get_name(world, e), "e");

    {
        const Position *p = ecs_get(world, e, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_component_1_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"Position\": {\"x\": 10}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Position *pos = ecs_get(world, e, Position);
    test_assert(pos != NULL);
    test_int(pos->x, 10);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_component_1_member_w_spaces(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{ \"components\" : { \"Position\" : { \"x\" : 10 } } }", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Position *pos = ecs_get(world, e, Position);
    test_assert(pos != NULL);
    test_int(pos->x, 10);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_component_2_members(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"Position\": {\"x\": 10, \"y\": 20}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Position *pos = ecs_get(world, e, Position);
    test_assert(pos != NULL);
    test_int(pos->x, 10);
    test_int(pos->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_2_components_missing_object_close(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t ecs_id(Velocity) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Velocity"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Velocity) != 0);

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"Position\": {\"x\": 10, \"y\": 20}, \"Velocity\": {\"x\": 1, \"y\": 2}}", NULL);
    test_assert(ptr == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_2_components(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t ecs_id(Velocity) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Velocity"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Velocity) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"Position\": {\"x\": 10, \"y\": 20}, \"Velocity\": {\"x\": 1, \"y\": 2}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Position *pos = ecs_get(world, e, Position);
    test_assert(pos != NULL);
    test_int(pos->x, 10);
    test_int(pos->y, 20);

    const Velocity *vel = ecs_get(world, e, Velocity);
    test_assert(vel != NULL);
    test_int(vel->x, 1);
    test_int(vel->y, 2);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_component_composite_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Point) != 0);

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    test_assert(ecs_id(Line) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"Line\": {\"start\": {\"x\": 10, \"y\": 20}, \"stop\": {\"x\": 30, \"y\": 40}}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Line *line = ecs_get(world, e, Line);
    test_assert(line != NULL);
    test_int(line->start.x, 10);
    test_int(line->start.y, 20);
    test_int(line->stop.x, 30);
    test_int(line->stop.y, 40);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_component_nested_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Point) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Point"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Point) != 0);

    ecs_entity_t ecs_id(Line) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Line"}),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    test_assert(ecs_id(Line) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"Line\": {\"start.x\": 10, \"start.y\": 20, \"stop.x\": 30, \"stop.y\": 40}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Line *line = ecs_get(world, e, Line);
    test_assert(line != NULL);
    test_int(line->start.x, 10);
    test_int(line->start.y, 20);
    test_int(line->stop.x, 30);
    test_int(line->stop.y, 40);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_pair(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tgt);

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"(Position,Tgt)\": {\"x\": 10, \"y\": 20}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Position *pos = ecs_get_pair(world, e, Position, Tgt);
    test_assert(pos != NULL);
    test_int(pos->x, 10);
    test_int(pos->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_pair_w_long_name(void) {
    ecs_world_t *world = ecs_init();

    char rel[128], tgt[128];
    ecs_os_memset(rel, 'a', 100); rel[100] = '\0';
    ecs_os_memset(tgt, 'b', 100); tgt[100] = '\0';

    ecs_entity_t r = ecs_entity(world, {.name = rel});
    ecs_entity_t t = ecs_entity(world, {.name = tgt});
    test_assert(r != 0);
    test_assert(t != 0);

    char json[512];
    ecs_os_snprintf(json, sizeof(json),
        "{\"components\": {\"(%s,%s)\": null}}", rel, tgt);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, json, NULL);
    test_assert(ptr != NULL);
    test_assert(ecs_has_pair(world, e, r, t));

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_2_pairs(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tgt);

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Position) != 0);

    ecs_entity_t ecs_id(Velocity) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Velocity"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(ecs_id(Velocity) != 0);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e, 
        "{\"components\": {\"(Position,Tgt)\": {\"x\": 10, \"y\": 20}, \"(Velocity,Tgt)\": {\"x\": 1, \"y\": 2}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    const Position *pos = ecs_get_pair(world, e, Position, Tgt);
    test_assert(pos != NULL);
    test_int(pos->x, 10);
    test_int(pos->y, 20);

    const Velocity *vel = ecs_get_pair(world, e, Velocity, Tgt);
    test_assert(vel != NULL);
    test_int(vel->x, 1);
    test_int(vel->y, 2);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_empty(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    const char *r = ecs_entity_from_json(world, e, "{}", NULL);
    test_str(r, "");

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_w_path(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    const char *r = ecs_entity_from_json(world, e, "{\"name\":\"ent\"}", NULL);
    test_str(r, "");
    test_str(ecs_get_name(world, e), "ent");

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_w_path_and_ids(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    const char *r = ecs_entity_from_json(world, e, 
        "{\"name\": \"ent\", \"components\": {\"Position\": null}}", NULL);
    test_str(r, "");
    test_str(ecs_get_name(world, e), "ent");
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_w_path_and_ids_and_values(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", .type = ecs_id(ecs_i32_t) },
            { "y", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_entity_t e = ecs_new(world);
    const char *r = ecs_entity_from_json(world, e, 
        "{\"name\": \"ent\", \"components\": {\"Position\":{\"x\": 10, \"y\": 20}}}", NULL);
    test_str(r, "");
    test_str(ecs_get_name(world, e), "ent");
    test_assert(ecs_has(world, e, Position));

    const Position *p = ecs_get(world, e, Position);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_w_ids(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new(world);
    const char *r = ecs_entity_from_json(world, e, 
        "{\"tags\": [\"Position\"]}", NULL);
    test_str(r, "");
    test_str(ecs_get_name(world, e), NULL);
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void DeserializeFromJson_deser_entity_1_pair_2_targets(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add_pair(world, e, Rel, TgtA);
    ecs_add_pair(world, e, Rel, TgtB);

    char *json = ecs_entity_to_json(world, e, NULL);

    ecs_remove_pair(world, e, Rel, EcsWildcard);
    test_assert(!ecs_has_pair(world, e, Rel, TgtA));
    test_assert(!ecs_has_pair(world, e, Rel, TgtB));

    const char *r = ecs_entity_from_json(world, e, json, NULL);
    test_assert(r != NULL);
    ecs_os_free(json);

    test_assert(ecs_has_pair(world, e, Rel, TgtA));
    test_assert(ecs_has_pair(world, e, Rel, TgtB));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_mini(void) {
    ecs_world_t *world = ecs_mini();

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_init(void) {
    ecs_world_t *world = ecs_init();

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_mini_serialize_builtin(void) {
    ecs_world_t *world = ecs_mini();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_mini_serialize_modules(void) {
    ecs_world_t *world = ecs_mini();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_mini_serialize_builtin_modules(void) {
    ecs_world_t *world = ecs_mini();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_init_serialize_builtin(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_init_serialize_modules(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_init_serialize_builtin_modules(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world(void) {
    ecs_world_t *world = ecs_init();

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    // printf("%s\n", json);

    ecs_fini(world);
    world = ecs_init();

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_entity_w_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);
    test_assert(e != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_TAG_DEFINE(world, Tag); /* pin Tag */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, Tag));
    test_assert(ecs_has(world, e, Tag));
    test_str(ecs_get_name(world, Tag), "Tag");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_entity_w_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_entity_w_component_meta(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });
    ecs_add(world, e, Tag);
    test_assert(e != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_TAG_DEFINE(world, Tag); /* pin Tag */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e = ecs_lookup(world, "foo");
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, Tag));
    test_assert(ecs_has(world, e, Tag));
    test_str(ecs_get_name(world, Tag), "Tag");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });
    ecs_add(world, e, Position);
    test_assert(e != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e = ecs_lookup(world, "foo");
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_meta(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });
    ecs_set(world, e, Position, {10, 20});
    test_assert(e != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e = ecs_lookup(world, "foo");
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_entity_w_tag_serialize_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new_w(world, Tag);
    test_assert(e != 0);

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_TAG_DEFINE(world, Tag); /* pin Tag */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, Tag));
    test_assert(ecs_has(world, e, Tag));
    test_str(ecs_get_name(world, Tag), "Tag");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_entity_w_component_serialize_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_new_w(world, Position);
    test_assert(e != 0);

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_entity_w_component_meta_serialize_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    test_assert(e != 0);

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_tag_serialize_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });
    ecs_add(world, e, Tag);
    test_assert(e != 0);

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_TAG_DEFINE(world, Tag); /* pin Tag */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e = ecs_lookup(world, "foo");
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, Tag));
    test_assert(ecs_has(world, e, Tag));
    test_str(ecs_get_name(world, Tag), "Tag");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_serialize_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });
    ecs_add(world, e, Position);
    test_assert(e != 0);

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e = ecs_lookup(world, "foo");
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_meta_serialize_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "foo" });
    ecs_set(world, e, Position, {10, 20});
    test_assert(e != 0);

    ecs_world_to_json_desc_t desc = {0};
    desc.serialize_builtin = true;
    desc.serialize_modules = true;
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e = ecs_lookup(world, "foo");
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_assert(ecs_is_alive(world, ecs_id(Position)));
    test_assert(ecs_has(world, e, Position));
    test_str(ecs_get_name(world, ecs_id(Position)), "Position");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_3_entities_w_component_meta(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });

    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_3_entities_w_2_components_meta(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_COMPONENT(world, Mass);
    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {
            {"value", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });

    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});

    ecs_set(world, e1, Mass, {100});
    ecs_set(world, e2, Mass, {200});
    ecs_set(world, e3, Mass, {300});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_COMPONENT_DEFINE(world, Mass); /* pin Mass id */
    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {
            {"value", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    test_assert(ecs_has(world, e1, Mass));
    test_assert(ecs_has(world, e2, Mass));
    test_assert(ecs_has(world, e3, Mass));

    {
        const Mass *m = ecs_get(world, e1, Mass);
        test_assert(m != NULL);
        test_int(m->value, 100);
    }
    {
        const Mass *m = ecs_get(world, e2, Mass);
        test_assert(m != NULL);
        test_int(m->value, 200);
    }
    {
        const Mass *m = ecs_get(world, e3, Mass);
        test_assert(m != NULL);
        test_int(m->value, 300);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_4_entities_2_tables_w_component_meta(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, Tag);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });

    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});
    ecs_set(world, e4, Position, {70, 80});

    ecs_add(world, e3, Tag);
    ecs_add(world, e4, Tag);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG_DEFINE(world, Tag); /* pin Tag id */

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");
    e4 = ecs_lookup(world, "e4");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(e4 != 0);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));
    test_assert(ecs_has(world, e4, Position));

    test_assert(!ecs_has(world, e1, Tag));
    test_assert(!ecs_has(world, e2, Tag));
    test_assert(ecs_has(world, e3, Tag));
    test_assert(ecs_has(world, e4, Tag));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }
    {
        const Position *p = ecs_get(world, e4, Position);
        test_assert(p != NULL);
        test_int(p->x, 70);
        test_int(p->y, 80);
    }

    ecs_fini(world);
}

typedef struct EntityType {
    ecs_entity_t a;
    ecs_entity_t b;
} EntityType;

void DeserializeFromJson_ser_deser_new_world_component_w_anon_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, EntityType);
    ecs_struct(world, {
        .entity = ecs_id(EntityType),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t a1 = ecs_new(world);
    ecs_entity_t a2 = ecs_new(world);
    ecs_set(world, e1, EntityType, {a1, a2});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_id(world, e2, a1);

    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_add_id(world, e3, a2);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, EntityType); /* pin EntityType id */
    ecs_struct(world, {
        .entity = ecs_id(EntityType),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    test_assert(ecs_has(world, e1, EntityType));

    const EntityType *et = ecs_get(world, e1, EntityType);
    test_assert(et != NULL);
    test_assert(et->a != 0);
    test_assert(et->b != 0);
    test_assert(et->a != et->b);
    test_assert(ecs_get_table(world, et->a) != NULL);
    test_int(ecs_get_type(world, et->a)->count, 0);
    test_assert(ecs_get_table(world, et->b) != NULL);
    test_int(ecs_get_type(world, et->b)->count, 0);

    test_assert(ecs_has_id(world, e2, et->a));
    test_assert(!ecs_has_id(world, e3, et->a));
    test_assert(!ecs_has_id(world, e2, et->b));
    test_assert(ecs_has_id(world, e3, et->b));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_component_w_named_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, EntityType);
    ecs_struct(world, {
        .entity = ecs_id(EntityType),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t n1 = ecs_entity(world, { .name = "n1" });
    ecs_entity_t n2 = ecs_entity(world, { .name = "n2" });
    ecs_set(world, e1, EntityType, {n1, n2});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_id(world, e2, n1);

    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_add_id(world, e3, n2);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, EntityType); /* pin EntityType id */
    ecs_struct(world, {
        .entity = ecs_id(EntityType),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    test_assert(ecs_has(world, e1, EntityType));

    const EntityType *et = ecs_get(world, e1, EntityType);
    test_assert(et != NULL);
    test_assert(et->a != 0);
    test_assert(et->b != 0);
    test_assert(et->a != et->b);
    test_str(ecs_get_name(world, et->a), "n1");
    test_str(ecs_get_name(world, et->b), "n2");

    test_assert(ecs_has_id(world, e2, et->a));
    test_assert(!ecs_has_id(world, e3, et->a));
    test_assert(!ecs_has_id(world, e2, et->b));
    test_assert(ecs_has_id(world, e3, et->b));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_component_w_anon_and_named_entity_member(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, EntityType);
    ecs_struct(world, {
        .entity = ecs_id(EntityType),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t n1 = ecs_entity(world, { .name = "n1" });
    ecs_entity_t a1 = ecs_new(world);
    ecs_set(world, e1, EntityType, {n1, a1});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_id(world, e2, n1);

    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_add_id(world, e3, a1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, EntityType); /* pin EntityType id */
    ecs_struct(world, {
        .entity = ecs_id(EntityType),
        .members = {
            {"a", ecs_id(ecs_entity_t)},
            {"b", ecs_id(ecs_entity_t)}
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);

    test_assert(ecs_has(world, e1, EntityType));

    const EntityType *et = ecs_get(world, e1, EntityType);
    test_assert(et != NULL);
    test_assert(et->a != 0);
    test_assert(et->b != 0);
    test_assert(et->a != et->b);
    test_str(ecs_get_name(world, et->a), "n1");
    test_assert(ecs_get_table(world, et->b) != NULL);
    test_int(ecs_get_type(world, et->b)->count, 0);

    test_assert(ecs_has_id(world, e2, et->a));
    test_assert(!ecs_has_id(world, e3, et->a));
    test_assert(!ecs_has_id(world, e2, et->b));
    test_assert(ecs_has_id(world, e3, et->b));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_component_w_anon_entity_with_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_id(world, e1, e1);

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_id(world, e2, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e2 = ecs_lookup(world, "e2");
    test_assert(e2 != 0);

    const ecs_type_t *type = ecs_get_type(world, e2);
    test_assert(type != NULL);
    test_int(type->count, 2);

    ecs_entity_t e = type->array[0];
    test_assert(e != 0);
    test_assert(ecs_is_valid(world, e));
    test_assert(ecs_has_id(world, e, e));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_component_w_named_entity_with_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_add_id(world, e1, e1);

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_id(world, e2, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);

    e2 = ecs_lookup(world, "e2");
    test_assert(e2 != 0);

    test_assert(ecs_has_id(world, e2, e1));
    test_assert(ecs_has_id(world, e1, e1));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_2_entities_w_anon_parent(void) {
    char *json;
    {
        ecs_world_t *world = ecs_init();

        ECS_TAG(world, TagA);
        ECS_TAG(world, TagB);

        ecs_entity_t parent = ecs_new(world);
        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_add_pair(world, e1, EcsChildOf, parent);
        ecs_add_pair(world, e2, EcsChildOf, parent);
        ecs_add(world, e1, TagA);
        ecs_add(world, e2, TagB);

        ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
        ecs_add_pair(world, foo, TagA, e1);
        ecs_add_pair(world, foo, TagB, e2);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }
    {
        ecs_world_t *world = ecs_init();

        ECS_TAG(world, TagA);
        ECS_TAG(world, TagB);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t foo = ecs_lookup(world, "foo");
        test_assert(foo != 0);

        ecs_entity_t e1 = ecs_get_target(world, foo, TagA, 0);
        test_assert(e1 != 0);
        test_str(ecs_get_name(world, e1), "e1");
        test_assert(ecs_has(world, e1, TagA));

        ecs_entity_t e2 = ecs_get_target(world, foo, TagB, 0);
        test_assert(e2 != 0);
        test_str(ecs_get_name(world, e2), "e2");
        test_assert(ecs_has(world, e2, TagB));

        test_assert(ecs_get_target(world, e1, EcsChildOf, 0) != 0);
        test_assert(ecs_get_target(world, e2, EcsChildOf, 0) != 0);
        test_assert(ecs_get_target(world, e1, EcsChildOf, 0) ==
            ecs_get_target(world, e2, EcsChildOf, 0));

        ecs_fini(world);
    }
}

void DeserializeFromJson_ser_deser_new_world_2_entities_w_named_parent(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_pair(world, e1, EcsChildOf, parent);
    ecs_add_pair(world, e2, EcsChildOf, parent);
    ecs_add(world, e1, TagA);
    ecs_add(world, e2, TagB);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);
    test_str(ecs_get_name(world, parent), "parent");

    e1 = ecs_lookup(world, "parent.e1");
    test_assert(e1 != 0);
    test_str(ecs_get_name(world, e1), "e1");

    e2 = ecs_lookup(world, "parent.e2");
    test_assert(e2 != 0);
    test_str(ecs_get_name(world, e2), "e2");

    test_assert(ecs_get_target(world, e1, EcsChildOf, 0) == parent);
    test_assert(ecs_get_target(world, e2, EcsChildOf, 0) == parent);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_2_entities_w_anon_parent_w_cycle(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_pair(world, e1, EcsChildOf, parent);
    ecs_add_pair(world, e2, EcsChildOf, parent);
    ecs_add(world, e1, TagA);
    ecs_add(world, e2, TagB);

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    ecs_add_pair(world, foo, TagA, e1);
    ecs_add_pair(world, foo, TagB, e2);

    ecs_add_pair(world, parent, TagA, e1);
    ecs_add_pair(world, parent, TagB, e2);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);

    e1 = ecs_get_target(world, foo, TagA, 0);
    test_assert(e1 != 0);
    test_str(ecs_get_name(world, e1), "e1");
    test_assert(ecs_has(world, e1, TagA));

    e2 = ecs_get_target(world, foo, TagB, 0);
    test_assert(e2 != 0);
    test_str(ecs_get_name(world, e2), "e2");
    test_assert(ecs_has(world, e2, TagB));

    test_assert(ecs_get_target(world, e1, EcsChildOf, 0) != 0);
    test_assert(ecs_get_target(world, e2, EcsChildOf, 0) != 0);
    test_assert(ecs_get_target(world, e1, EcsChildOf, 0) ==
        ecs_get_target(world, e2, EcsChildOf, 0));

    parent = ecs_get_target(world, e1, EcsChildOf, 0);
    test_assert(ecs_has_pair(world, parent, TagA, e1));
    test_assert(ecs_has_pair(world, parent, TagB, e2));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_2_entities_w_named_parent_w_cycle(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_add_pair(world, e1, EcsChildOf, parent);
    ecs_add_pair(world, e2, EcsChildOf, parent);
    ecs_add(world, e1, TagA);
    ecs_add(world, e2, TagB);

    ecs_add_pair(world, parent, TagA, e1);
    ecs_add_pair(world, parent, TagB, e2);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);
    test_str(ecs_get_name(world, parent), "parent");

    e1 = ecs_lookup(world, "parent.e1");
    test_assert(e1 != 0);
    test_str(ecs_get_name(world, e1), "e1");

    e2 = ecs_lookup(world, "parent.e2");
    test_assert(e2 != 0);
    test_str(ecs_get_name(world, e2), "e2");

    test_assert(ecs_get_target(world, e1, EcsChildOf, 0) == parent);
    test_assert(ecs_get_target(world, e2, EcsChildOf, 0) == parent);

    test_assert(ecs_has_pair(world, parent, TagA, e1));
    test_assert(ecs_has_pair(world, parent, TagB, e2));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_w_prefab(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t b = ecs_new_w(world, Foo);
    test_assert(b != 0);
    ecs_add_id(world, b, EcsPrefab);
    ecs_entity_t e = ecs_new_w(world, Bar);
    test_assert(e != 0);
    ecs_add_pair(world, e, EcsIsA, b);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_TAG_DEFINE(world, Foo); /* pin tags */
    ECS_TAG_DEFINE(world, Bar);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, Foo));
    test_assert(ecs_is_alive(world, Bar));
    test_assert(ecs_is_alive(world, b));
    test_assert(ecs_is_alive(world, e));

    test_assert(ecs_has(world, b, Foo));
    test_assert(ecs_has_id(world, b, EcsPrefab));
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Bar));
    test_assert(ecs_has_pair(world, e, EcsIsA, b));
    test_str(ecs_get_name(world, Foo), "Foo");
    test_str(ecs_get_name(world, Bar), "Bar");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_new_world_w_disabled(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t b = ecs_new_w(world, Foo);
    test_assert(b != 0);
    ecs_enable(world, b, false);
    test_assert(ecs_has_id(world, b, EcsDisabled));

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();
    ECS_TAG_DEFINE(world, Foo); /* pin tags */
    ECS_TAG_DEFINE(world, Bar);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, Foo));
    test_assert(ecs_is_alive(world, Bar));
    test_assert(ecs_is_alive(world, b));

    test_assert(ecs_has(world, b, Foo));
    test_assert(ecs_has_id(world, b, EcsDisabled));
    test_str(ecs_get_name(world, Foo), "Foo");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_world_w_anon_recycled(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);
    e = ecs_new(world);

    char *json_before = ecs_world_to_json(world, NULL);
    test_assert(json_before != NULL);

    const char *r = ecs_world_from_json(world, json_before, NULL);
    test_str(r, "");

    char *json_after = ecs_world_to_json(world, NULL);
    test_str(json_before, json_after);

    ecs_os_free(json_before);
    ecs_os_free(json_after);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_entity_to_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_COMPONENT(world, Velocity);
    
    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e2, Velocity, {3, 4});
    ecs_set(world, e1, Velocity, {1, 2});

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(e1 == ecs_lookup(world, "e1"));
    test_assert(e2 == ecs_lookup(world, "e2"));

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(!ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Velocity *v = ecs_get(world, e2, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 3);
        test_int(v->y, 4);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_entity_to_non_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_COMPONENT(world, Velocity);
    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e2, Velocity, {3, 4});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_remove(world, e1, Position);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(e1 == ecs_lookup(world, "e1"));
    test_assert(e2 == ecs_lookup(world, "e2"));

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Velocity *v = ecs_get(world, e1, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }
    {
        const Velocity *v = ecs_get(world, e2, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 3);
        test_int(v->y, 4);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_anon_entity_to_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_COMPONENT(world, Velocity);
    
    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e2, Velocity, {3, 4});
    ecs_set(world, e1, Velocity, {1, 2});

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(!ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Velocity *v = ecs_get(world, e2, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 3);
        test_int(v->y, 4);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_anon_entity_to_non_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_COMPONENT(world, Velocity);
    ecs_struct(world, {
        .entity = ecs_id(Velocity),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e1, Velocity, {1, 2});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e2, Velocity, {3, 4});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_remove(world, e1, Position);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e1, Velocity));
    test_assert(ecs_has(world, e2, Velocity));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Velocity *v = ecs_get(world, e1, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }
    {
        const Velocity *v = ecs_get(world, e2, Velocity);
        test_assert(v != NULL);
        test_int(v->x, 3);
        test_int(v->y, 4);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_entity_to_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);
    test_assert(ecs_has(world, e1, Position));

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_entity_to_non_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Position, {30, 40});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);


    e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);
    test_assert(ecs_has(world, e1, Position));

    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_has(world, e2, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_anon_entity_to_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_iter_t it = ecs_each(world, Position);
    e1 = ecs_iter_first(&it);
    test_assert(e1 != 0);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_has(world, e1, Position));

    const Position *p = ecs_get(world, e1, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_anon_entity_to_non_empty_table(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_iter_t it = ecs_each(world, Position);
    test_assert(ecs_each_next(&it) == true);
    test_int(it.count, 2);
    if (it.entities[0] == e2) {
        e1 = it.entities[1];
    } else {
        e1 = it.entities[0];
    }
    test_assert(ecs_each_next(&it) == false);

    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_has(world, e2, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_w_ref(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Position, {30, 40});
    ecs_add_pair(world, e2, TagA, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));
    test_assert(ecs_get_target(world, e2, TagA, 0) == 0);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);
    test_assert(ecs_get_target(world, e2, TagA, 0) == e1);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    test_str(ecs_get_name(world, e1), "e1");
    test_str(ecs_get_name(world, e2), "e2");

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_ref(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});
    ecs_add_pair(world, e2, TagA, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_get_target(world, e2, TagA, 0) != 0);
    e1 = ecs_get_target(world, e2, TagA, 0);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_w_cycle_ref(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Position, {30, 40});
    
    ecs_add_pair(world, e1, TagA, e2);
    ecs_add_pair(world, e2, TagA, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));
    test_assert(ecs_get_target(world, e2, TagA, 0) == 0);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);
    test_assert(ecs_get_target(world, e2, TagA, 0) == e1);
    test_assert(ecs_get_target(world, e1, TagA, 0) == e2);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    test_str(ecs_get_name(world, e1), "e1");
    test_str(ecs_get_name(world, e2), "e2");

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_cycle_ref(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});
    
    ecs_add_pair(world, e1, TagA, e2);
    ecs_add_pair(world, e2, TagA, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));
    test_assert(ecs_get_target(world, e2, TagA, 0) == 0);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    ecs_entity_t tagA = ecs_lookup(world, "TagA");

    test_assert(tagA != 0);
    test_assert(tagA == TagA);

    e1 = ecs_get_target(world, e2, TagA, 0);
    test_assert(e1 != 0);
    test_assert(ecs_get_target(world, e1, TagA, 0) == e2);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_w_recycled(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Position, {30, 40});
    
    ecs_add_pair(world, e1, TagA, e2);
    ecs_add_pair(world, e2, TagA, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));
    test_assert(ecs_get_target(world, e2, TagA, 0) == 0);

    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_set(world, e3, Position, {50, 60});

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    test_assert(e1 != 0);
    test_assert(e1 != e3);
    test_assert(ecs_get_target(world, e2, TagA, 0) == e1);
    test_assert(ecs_get_target(world, e1, TagA, 0) == e2);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    test_str(ecs_get_name(world, e1), "e1");
    test_str(ecs_get_name(world, e2), "e2");
    test_str(ecs_get_name(world, e3), "e3");

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_recycled(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ECS_TAG(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {30, 40});
    
    ecs_add_pair(world, e1, TagA, e2);
    ecs_add_pair(world, e2, TagA, e1);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete(world, e1);
    test_assert(!ecs_is_alive(world, e1));
    test_assert(ecs_get_target(world, e2, TagA, 0) == 0);

    ecs_entity_t e3 = ecs_new(world);
    ecs_set(world, e3, Position, {50, 60});

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_get_target(world, e2, TagA, 0);
    test_assert(e1 != 0);
    test_assert(e1 != e3);
    test_assert(ecs_get_target(world, e1, TagA, 0) == e2);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    ecs_fini(world);
}

void OnSet_count(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    test_assert(count != NULL);
    *count += it->count;
}

void DeserializeFromJson_ser_deser_on_set_3_entities(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });
    
    int32_t count = 0;

    ecs_observer(world, {
        .query.terms[0].id = ecs_id(Position),
        .events = { EcsOnSet },
        .callback = OnSet_count,
        .ctx = &count
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});

    test_int(count, 3);
    count = 0;

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_int(count, 3);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_on_set_3_entities_2_restored(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });
    
    int32_t count = 0;

    ecs_observer(world, {
        .query.terms[0].id = ecs_id(Position),
        .events = { EcsOnSet },
        .callback = OnSet_count,
        .ctx = &count
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});

    test_int(count, 2);
    count = 0;

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_set(world, e3, Position, {50, 60});

    test_int(count, 1);
    count = 0;

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_int(count, 2);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_on_set_3_entities_1_restored(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });
    
    int32_t count = 0;

    ecs_observer(world, {
        .query.terms[0].id = ecs_id(Position),
        .events = { EcsOnSet },
        .callback = OnSet_count,
        .ctx = &count
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Position, {10, 20});

    test_int(count, 1);
    count = 0;

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});

    test_int(count, 2);
    count = 0;

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_int(count, 1);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_3_entities_after_remove_all(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_remove_all(world, ecs_id(Position));
    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(!ecs_has(world, e1, Position));
    test_assert(!ecs_has(world, e2, Position));
    test_assert(!ecs_has(world, e3, Position));

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_3_entities_after_delete_with(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
    ecs_set(world, e1, Position, {10, 20});
    ecs_set(world, e2, Position, {30, 40});
    ecs_set(world, e3, Position, {50, 60});

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_delete_with(world, ecs_id(Position));
    test_assert(!ecs_is_alive(world, e1));
    test_assert(!ecs_is_alive(world, e2));
    test_assert(!ecs_is_alive(world, e3));

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    e1 = ecs_lookup(world, "e1");
    e2 = ecs_lookup(world, "e2");
    e3 = ecs_lookup(world, "e3");

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_has(world, e1, Position));
    test_assert(ecs_has(world, e2, Position));
    test_assert(ecs_has(world, e3, Position));

    {
        const Position *p = ecs_get(world, e1, Position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    {
        const Position *p = ecs_get(world, e2, Position);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }
    {
        const Position *p = ecs_get(world, e3, Position);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    ecs_fini(world);
}

typedef struct StringType {
    char *value;
} StringType;

static int StringType_ctor_invoked = 0;

ECS_CTOR(StringType, ptr, {
    ptr->value = NULL;
    StringType_ctor_invoked ++;
})

ECS_DTOR(StringType, ptr, {
    ecs_os_free(ptr->value);
})

ECS_MOVE(StringType, dst, src, {
    if (dst->value) {
        ecs_os_free(dst->value);
    }
    dst->value = src->value;
    src->value = NULL;
})

ECS_COPY(StringType, dst, src, {
    if (dst->value) {
        ecs_os_free(dst->value);
    }
    dst->value = ecs_os_strdup(src->value);
})

void DeserializeFromJson_ser_deser_w_hooks(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, StringType);
    ecs_struct(world, {
        .entity = ecs_id(StringType),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_set_hooks(world, StringType, {
        .ctor = flecs_default_ctor,
        .dtor = ecs_dtor(StringType),
        .move = ecs_move(StringType),
        .copy = ecs_copy(StringType)
    });

    ecs_entity_t e1 = ecs_insert(world, ecs_value(StringType, {"foo"}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(StringType, {"bar"}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(StringType, {"hello"}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(StringType, {"world"}));

    ecs_set_name(world, e1, "e1");
    ecs_set_name(world, e2, "e2");
    ecs_set_name(world, e3, "e3");
    ecs_set_name(world, e4, "e4");

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_remove(world, e1, StringType);
    ecs_set(world, e2, StringType, { NULL });
    ecs_set(world, e3, StringType, { "zoo" });
    ecs_delete(world, e4);

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_lookup(world, "e1") == e1);
    test_assert(ecs_lookup(world, "e2") == e2);
    test_assert(ecs_lookup(world, "e3") == e3);
    e4 = ecs_lookup(world, "e4");
    test_assert(e4 != 0);

    test_assert(ecs_is_alive(world, e1));
    test_assert(ecs_is_alive(world, e2));
    test_assert(ecs_is_alive(world, e3));
    test_assert(ecs_is_alive(world, e4));

    test_assert(ecs_has(world, e1, StringType));
    test_assert(ecs_has(world, e2, StringType));
    test_assert(ecs_has(world, e3, StringType));
    test_assert(ecs_has(world, e4, StringType));

    {
        const StringType *st = ecs_get(world, e1, StringType);
        test_assert(st != NULL);
        test_str(st->value, "foo");
    }
    {
        const StringType *st = ecs_get(world, e2, StringType);
        test_assert(st != NULL);
        test_str(st->value, "bar");
    }
    {
        const StringType *st = ecs_get(world, e3, StringType);
        test_assert(st != NULL);
        test_str(st->value, "hello");
    }
    {
        const StringType *st = ecs_get(world, e4, StringType);
        test_assert(st != NULL);
        test_str(st->value, "world");
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_large_data(void) {
    typedef struct {
        char* v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_string_t)}
        }
    });

    test_assert(t != 0);

    char *long_str = ecs_os_malloc_n(char, 1024);
    ecs_os_memset(long_str, 'a', 1023);
    long_str[1023] = '\0';
    T value = {
        .v = long_str
    };

    char *long_str_ser = flecs_asprintf("{\"v\":\"%s\"}", long_str);
    char *json = ecs_ptr_to_json(world, t, &value);
    test_assert(json != NULL);
    test_str(json, long_str_ser);
    ecs_os_free(long_str_ser);
    value.v = NULL;

    const char *ptr = ecs_ptr_from_json(world, t, &value, json, NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_str(value.v, long_str);
    ecs_os_free(value.v);
    ecs_os_free(long_str);
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_different_component_order(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        test_assert(ecs_is_alive(world, ecs_id(Position)));
        test_assert(ecs_is_alive(world, ecs_id(Velocity)));
        test_assert(ecs_is_alive(world, ecs_id(Mass)));

        test_str(ecs_get_name(world, ecs_id(Position)), "Position");
        test_str(ecs_get_name(world, ecs_id(Velocity)), "Velocity");
        test_str(ecs_get_name(world, ecs_id(Mass)), "Mass");

        ecs_entity_t e1 = ecs_lookup(world, "e1");
        ecs_entity_t e2 = ecs_lookup(world, "e2");
        ecs_entity_t e3 = ecs_lookup(world, "e3");
        ecs_entity_t e4 = ecs_lookup(world, "e4");
        ecs_entity_t e5 = ecs_lookup(world, "e5");
        ecs_entity_t e6 = ecs_lookup(world, "e6");

        test_assert(ecs_is_alive(world, e1));
        test_assert(ecs_is_alive(world, e2));
        test_assert(ecs_is_alive(world, e3));
        test_assert(ecs_is_alive(world, e4));
        test_assert(ecs_is_alive(world, e5));
        test_assert(ecs_is_alive(world, e6));

        test_str(ecs_get_name(world, e1), "e1");
        test_str(ecs_get_name(world, e2), "e2");
        test_str(ecs_get_name(world, e3), "e3");
        test_str(ecs_get_name(world, e4), "e4");
        test_str(ecs_get_name(world, e5), "e5");
        test_str(ecs_get_name(world, e6), "e6");

        test_assert(ecs_has(world, e1, Position));
        test_assert(ecs_has(world, e2, Position));
        test_assert(ecs_has(world, e3, Position));
        test_assert(ecs_has(world, e4, Position));

        test_assert(ecs_has(world, e1, Velocity));
        test_assert(ecs_has(world, e2, Velocity));
        test_assert(ecs_has(world, e5, Velocity));
        test_assert(ecs_has(world, e6, Velocity));

        test_assert(ecs_has(world, e1, Mass));
        test_assert(ecs_has(world, e2, Mass));
        test_assert(ecs_has(world, e3, Mass));
        test_assert(ecs_has(world, e4, Mass));
        test_assert(ecs_has(world, e5, Mass));
        test_assert(ecs_has(world, e6, Mass));

        {
            const Position *p = ecs_get(world, e1, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e2, Position);
            test_assert(p != NULL);
            test_int(p->x, 12);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e3, Position);
            test_assert(p != NULL);
            test_int(p->x, 13);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e4, Position);
            test_assert(p != NULL);
            test_int(p->x, 14);
            test_int(p->y, 20);
        }

        {
            const Velocity *v = ecs_get(world, e1, Velocity);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            const Velocity *v = ecs_get(world, e2, Velocity);
            test_assert(v != NULL);
            test_int(v->x, 2);
            test_int(v->y, 2);
        }
        {
            const Velocity *v = ecs_get(world, e5, Velocity);
            test_assert(v != NULL);
            test_int(v->x, 5);
            test_int(v->y, 2);
        }
        {
            const Velocity *v = ecs_get(world, e6, Velocity);
            test_assert(v != NULL);
            test_int(v->x, 6);
            test_int(v->y, 2);
        }

        {
            const Mass *m = ecs_get(world, e1, Mass);
            test_assert(m != NULL);
            test_int(m->value, 100);
        }
        {
            const Mass *m = ecs_get(world, e2, Mass);
            test_assert(m != NULL);
            test_int(m->value, 200);
        }
        {
            const Mass *m = ecs_get(world, e3, Mass);
            test_assert(m != NULL);
            test_int(m->value, 300);
        }
        {
            const Mass *m = ecs_get(world, e4, Mass);
            test_assert(m != NULL);
            test_int(m->value, 400);
        }
        {
            const Mass *m = ecs_get(world, e5, Mass);
            test_assert(m != NULL);
            test_int(m->value, 500);
        }
        {
            const Mass *m = ecs_get(world, e6, Mass);
            test_assert(m != NULL);
            test_int(m->value, 600);
        }
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_no_reflection_data(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_log_set_level(-4);
        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        test_assert(ecs_is_alive(world, ecs_id(Position)));
        test_assert(ecs_is_alive(world, ecs_id(Velocity)));
        test_assert(ecs_is_alive(world, ecs_id(Mass)));

        test_str(ecs_get_name(world, ecs_id(Position)), "Position");
        test_str(ecs_get_name(world, ecs_id(Velocity)), "Velocity");
        test_str(ecs_get_name(world, ecs_id(Mass)), "Mass");

        ecs_entity_t e1 = ecs_lookup(world, "e1");
        ecs_entity_t e2 = ecs_lookup(world, "e2");
        ecs_entity_t e3 = ecs_lookup(world, "e3");
        ecs_entity_t e4 = ecs_lookup(world, "e4");
        ecs_entity_t e5 = ecs_lookup(world, "e5");
        ecs_entity_t e6 = ecs_lookup(world, "e6");

        test_assert(ecs_is_alive(world, e1));
        test_assert(ecs_is_alive(world, e2));
        test_assert(ecs_is_alive(world, e3));
        test_assert(ecs_is_alive(world, e4));
        test_assert(ecs_is_alive(world, e5));
        test_assert(ecs_is_alive(world, e6));

        test_str(ecs_get_name(world, e1), "e1");
        test_str(ecs_get_name(world, e2), "e2");
        test_str(ecs_get_name(world, e3), "e3");
        test_str(ecs_get_name(world, e4), "e4");
        test_str(ecs_get_name(world, e5), "e5");
        test_str(ecs_get_name(world, e6), "e6");

        test_assert(ecs_has(world, e1, Position));
        test_assert(ecs_has(world, e2, Position));
        test_assert(ecs_has(world, e3, Position));
        test_assert(ecs_has(world, e4, Position));

        test_assert(ecs_has(world, e1, Velocity));
        test_assert(ecs_has(world, e2, Velocity));
        test_assert(ecs_has(world, e5, Velocity));
        test_assert(ecs_has(world, e6, Velocity));

        test_assert(ecs_has(world, e1, Mass));
        test_assert(ecs_has(world, e2, Mass));
        test_assert(ecs_has(world, e3, Mass));
        test_assert(ecs_has(world, e4, Mass));
        test_assert(ecs_has(world, e5, Mass));
        test_assert(ecs_has(world, e6, Mass));

        {
            const Position *p = ecs_get(world, e1, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e2, Position);
            test_assert(p != NULL);
            test_int(p->x, 12);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e3, Position);
            test_assert(p != NULL);
            test_int(p->x, 13);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e4, Position);
            test_assert(p != NULL);
            test_int(p->x, 14);
            test_int(p->y, 20);
        }

        {
            const Mass *m = ecs_get(world, e1, Mass);
            test_assert(m != NULL);
            test_int(m->value, 100);
        }
        {
            const Mass *m = ecs_get(world, e2, Mass);
            test_assert(m != NULL);
            test_int(m->value, 200);
        }
        {
            const Mass *m = ecs_get(world, e3, Mass);
            test_assert(m != NULL);
            test_int(m->value, 300);
        }
        {
            const Mass *m = ecs_get(world, e4, Mass);
            test_assert(m != NULL);
            test_int(m->value, 400);
        }
        {
            const Mass *m = ecs_get(world, e5, Mass);
            test_assert(m != NULL);
            test_int(m->value, 500);
        }
        {
            const Mass *m = ecs_get(world, e6, Mass);
            test_assert(m != NULL);
            test_int(m->value, 600);
        }
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_no_reflection_data_strict(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_log_set_level(-4);
        ecs_from_json_desc_t desc = {
            .strict = true
        };
        const char *r = ecs_world_from_json(world, json, &desc);
        test_assert(r == NULL);
        ecs_os_free(json);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_value_for_tag(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_TAG(world, Velocity);

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_log_set_level(-4);
        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        test_assert(ecs_is_alive(world, ecs_id(Position)));
        test_assert(ecs_is_alive(world, ecs_id(Velocity)));
        test_assert(ecs_is_alive(world, ecs_id(Mass)));

        test_str(ecs_get_name(world, ecs_id(Position)), "Position");
        test_str(ecs_get_name(world, ecs_id(Velocity)), "Velocity");
        test_str(ecs_get_name(world, ecs_id(Mass)), "Mass");

        ecs_entity_t e1 = ecs_lookup(world, "e1");
        ecs_entity_t e2 = ecs_lookup(world, "e2");
        ecs_entity_t e3 = ecs_lookup(world, "e3");
        ecs_entity_t e4 = ecs_lookup(world, "e4");
        ecs_entity_t e5 = ecs_lookup(world, "e5");
        ecs_entity_t e6 = ecs_lookup(world, "e6");

        test_assert(e1 != 0);
        test_assert(e2 != 0);
        test_assert(e3 != 0);
        test_assert(e4 != 0);
        test_assert(e5 != 0);
        test_assert(e6 != 0);

        test_assert(ecs_is_alive(world, e1));
        test_assert(ecs_is_alive(world, e2));
        test_assert(ecs_is_alive(world, e3));
        test_assert(ecs_is_alive(world, e4));
        test_assert(ecs_is_alive(world, e5));
        test_assert(ecs_is_alive(world, e6));

        test_str(ecs_get_name(world, e1), "e1");
        test_str(ecs_get_name(world, e2), "e2");
        test_str(ecs_get_name(world, e3), "e3");
        test_str(ecs_get_name(world, e4), "e4");
        test_str(ecs_get_name(world, e5), "e5");
        test_str(ecs_get_name(world, e6), "e6");

        test_assert(ecs_has(world, e1, Position));
        test_assert(ecs_has(world, e2, Position));
        test_assert(ecs_has(world, e3, Position));
        test_assert(ecs_has(world, e4, Position));

        test_assert(ecs_has(world, e1, Velocity));
        test_assert(ecs_has(world, e2, Velocity));
        test_assert(ecs_has(world, e5, Velocity));
        test_assert(ecs_has(world, e6, Velocity));

        test_assert(ecs_has(world, e1, Mass));
        test_assert(ecs_has(world, e2, Mass));
        test_assert(ecs_has(world, e3, Mass));
        test_assert(ecs_has(world, e4, Mass));
        test_assert(ecs_has(world, e5, Mass));
        test_assert(ecs_has(world, e6, Mass));

        {
            const Position *p = ecs_get(world, e1, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e2, Position);
            test_assert(p != NULL);
            test_int(p->x, 12);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e3, Position);
            test_assert(p != NULL);
            test_int(p->x, 13);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e4, Position);
            test_assert(p != NULL);
            test_int(p->x, 14);
            test_int(p->y, 20);
        }

        {
            const Mass *m = ecs_get(world, e1, Mass);
            test_assert(m != NULL);
            test_int(m->value, 100);
        }
        {
            const Mass *m = ecs_get(world, e2, Mass);
            test_assert(m != NULL);
            test_int(m->value, 200);
        }
        {
            const Mass *m = ecs_get(world, e3, Mass);
            test_assert(m != NULL);
            test_int(m->value, 300);
        }
        {
            const Mass *m = ecs_get(world, e4, Mass);
            test_assert(m != NULL);
            test_int(m->value, 400);
        }
        {
            const Mass *m = ecs_get(world, e5, Mass);
            test_assert(m != NULL);
            test_int(m->value, 500);
        }
        {
            const Mass *m = ecs_get(world, e6, Mass);
            test_assert(m != NULL);
            test_int(m->value, 600);
        }
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_value_for_tag_strict(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_TAG(world, Velocity);

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_log_set_level(-4);
        ecs_from_json_desc_t desc = {
            .strict = true
        };
        const char *r = ecs_world_from_json(world, json, &desc);
        test_assert(r == NULL);
        ecs_os_free(json);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_value_for_non_existing(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_log_set_level(-4);
        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t ecs_id(Velocity) = ecs_lookup(
            world, "module.Velocity");
        test_assert(ecs_id(Velocity) != 0);

        test_assert(ecs_is_alive(world, ecs_id(Position)));
        test_assert(ecs_is_alive(world, ecs_id(Velocity)));
        test_assert(ecs_is_alive(world, ecs_id(Mass)));

        test_str(ecs_get_name(world, ecs_id(Position)), "Position");
        test_str(ecs_get_name(world, ecs_id(Velocity)), "Velocity");
        test_str(ecs_get_name(world, ecs_id(Mass)), "Mass");

        ecs_entity_t e1 = ecs_lookup(world, "e1");
        ecs_entity_t e2 = ecs_lookup(world, "e2");
        ecs_entity_t e3 = ecs_lookup(world, "e3");
        ecs_entity_t e4 = ecs_lookup(world, "e4");
        ecs_entity_t e5 = ecs_lookup(world, "e5");
        ecs_entity_t e6 = ecs_lookup(world, "e6");

        test_assert(ecs_is_alive(world, e1));
        test_assert(ecs_is_alive(world, e2));
        test_assert(ecs_is_alive(world, e3));
        test_assert(ecs_is_alive(world, e4));
        test_assert(ecs_is_alive(world, e5));
        test_assert(ecs_is_alive(world, e6));

        test_str(ecs_get_name(world, e1), "e1");
        test_str(ecs_get_name(world, e2), "e2");
        test_str(ecs_get_name(world, e3), "e3");
        test_str(ecs_get_name(world, e4), "e4");
        test_str(ecs_get_name(world, e5), "e5");
        test_str(ecs_get_name(world, e6), "e6");

        test_assert(ecs_has(world, e1, Position));
        test_assert(ecs_has(world, e2, Position));
        test_assert(ecs_has(world, e3, Position));
        test_assert(ecs_has(world, e4, Position));

        test_assert(ecs_has(world, e1, Velocity));
        test_assert(ecs_has(world, e2, Velocity));
        test_assert(ecs_has(world, e5, Velocity));
        test_assert(ecs_has(world, e6, Velocity));

        test_assert(ecs_has(world, e1, Mass));
        test_assert(ecs_has(world, e2, Mass));
        test_assert(ecs_has(world, e3, Mass));
        test_assert(ecs_has(world, e4, Mass));
        test_assert(ecs_has(world, e5, Mass));
        test_assert(ecs_has(world, e6, Mass));

        {
            const Position *p = ecs_get(world, e1, Position);
            test_assert(p != NULL);
            test_int(p->x, 11);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e2, Position);
            test_assert(p != NULL);
            test_int(p->x, 12);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e3, Position);
            test_assert(p != NULL);
            test_int(p->x, 13);
            test_int(p->y, 20);
        }
        {
            const Position *p = ecs_get(world, e4, Position);
            test_assert(p != NULL);
            test_int(p->x, 14);
            test_int(p->y, 20);
        }

        {
            const Mass *m = ecs_get(world, e1, Mass);
            test_assert(m != NULL);
            test_int(m->value, 100);
        }
        {
            const Mass *m = ecs_get(world, e2, Mass);
            test_assert(m != NULL);
            test_int(m->value, 200);
        }
        {
            const Mass *m = ecs_get(world, e3, Mass);
            test_assert(m != NULL);
            test_int(m->value, 300);
        }
        {
            const Mass *m = ecs_get(world, e4, Mass);
            test_assert(m != NULL);
            test_int(m->value, 400);
        }
        {
            const Mass *m = ecs_get(world, e5, Mass);
            test_assert(m != NULL);
            test_int(m->value, 500);
        }
        {
            const Mass *m = ecs_get(world, e6, Mass);
            test_assert(m != NULL);
            test_int(m->value, 600);
        }
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_value_for_non_existing_strict(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);

        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Velocity);
        ecs_struct(world, {
            .entity = ecs_id(Velocity),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
        ecs_set(world, e1, Position, {11, 20});
        ecs_set(world, e1, Velocity, {1, 2});
        ecs_set(world, e1, Mass, {100});
        ecs_add(world, e1, Foo);

        ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
        ecs_set(world, e2, Position, {12, 20});
        ecs_set(world, e2, Velocity, {2, 2});
        ecs_set(world, e2, Mass, {200});
        ecs_add(world, e2, Foo);

        ecs_entity_t e3 = ecs_entity(world, { .name = "e3" });
        ecs_set(world, e3, Position, {13, 20});
        ecs_set(world, e3, Mass, {300});
        ecs_add(world, e3, Foo);

        ecs_entity_t e4 = ecs_entity(world, { .name = "e4" });
        ecs_set(world, e4, Position, {14, 20});
        ecs_set(world, e4, Mass, {400});
        ecs_add(world, e4, Foo);

        ecs_entity_t e5 = ecs_entity(world, { .name = "e5" });
        ecs_set(world, e5, Velocity, {5, 2});
        ecs_set(world, e5, Mass, {500});
        ecs_add(world, e5, Foo);

        ecs_entity_t e6 = ecs_entity(world, { .name = "e6" });
        ecs_set(world, e6, Velocity, {6, 2});
        ecs_set(world, e6, Mass, {600});
        ecs_add(world, e6, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ecs_entity_t module = ecs_entity(world, { .name = "module" });
        ecs_add_id(world, module, EcsModule);
        ecs_set_scope(world, module);

        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_set_scope(world, 0);

        ecs_log_set_level(-4);
        ecs_from_json_desc_t desc = {
            .strict = true
        };
        const char *r = ecs_world_from_json(world, json, &desc);
        test_assert(r == NULL);
        ecs_os_free(json);
    }

    ecs_fini(world);
}

static void ser_deser_cpp_name_test(
    const char *typename)
{
    ecs_world_t *world = ecs_init();

    {
        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ecs_entity_t t = ecs_new_low_id(world);
        ecs_set_name(world, t, typename);
        test_assert(t != 0);
        test_str(ecs_get_name(world, t), typename);

        ecs_entity_t child = ecs_entity(world, { .name = "c" });
        ecs_add_pair(world, child, EcsChildOf, t);

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_set(world, e, Position, {10, 20});
        ecs_set(world, e, Mass, {100});
        ecs_add_id(world, e, t);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });

        ECS_COMPONENT(world, Mass);
        ecs_struct(world, {
            .entity = ecs_id(Mass),
            .members = {
                {"value", ecs_id(ecs_i32_t)},
            }
        });

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t t = ecs_lookup(world, typename);
        test_assert(t != 0);

        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);

        ecs_entity_t c = ecs_lookup_child(world, t, "c");
        test_assert(c != 0);

        test_assert(ecs_has_id(world, e, t));

        {
            const Position *p = ecs_get(world, e, Position);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            const Mass *m = ecs_get(world, e, Mass);
            test_assert(m != NULL);
            test_int(m->value, 100);
        }
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_cpp_typename(void) {
    ser_deser_cpp_name_test("std::vector");
}

void DeserializeFromJson_ser_deser_cpp_template(void) {
    ser_deser_cpp_name_test("std::vector<>");
}

void DeserializeFromJson_ser_deser_cpp_template_1_param(void) {
    ser_deser_cpp_name_test("std::vector<foo::bar>");
}

void DeserializeFromJson_ser_deser_cpp_template_n_params(void) {
    ser_deser_cpp_name_test("std::vector<foo::bar, hello::world>");
}

void DeserializeFromJson_ser_deser_cpp_template_nested(void) {
    ser_deser_cpp_name_test("std::vector<std::vector<hello::world> >");
}

void DeserializeFromJson_ser_deser_cpp_template_n_params_nested(void) {
    ser_deser_cpp_name_test("std::vector<std::vector<hello::world>, std::vector<foo::bar> >");
}

void DeserializeFromJson_ser_deser_long_name(void) {
    ser_deser_cpp_name_test(
        "std::vector<foo::bar::hello::world::unordered_map<foo::common::namespace::unsigned_int, "
        "foo::common::hello::longkeytype>::anothertype, "
        "std::allocator<foo::bar::hello::world::unordered_map<foo::common::namespace::unsigned_int, "
        "foo::common::hello::longkeytype>::anothertype> >");
}

void DeserializeFromJson_ser_deser_long_name_256_chars(void) {
    ser_deser_cpp_name_test(
        "abcdefghij1234567890abcdefghij1234567890"
        "abcdefghij1234567890abcdefghij1234567890"
        "abcdefghij1234567890abcdefghij1234567890"
        "abcdefghij1234567890abcdefghij1234567890"
        "abcdefghij1234567890abcdefghij1234567890"
        "abcdefghij1234567890abcdefghij1234567890"
        "abcdefghij123456");
}

void DeserializeFromJson_ser_deser_w_alerts(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_IMPORT(world, FlecsAlerts);
        ECS_TAG(world, Foo);
        ECS_TAG(world, Bar);

        ecs_entity_t alert = ecs_alert(world, {
            .entity = ecs_entity(world, { .name = "module.my_alert" }),
            .query.expr = "Foo, !Bar"
        });
        test_assert(alert != 0);

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add(world, e, Foo);

        ecs_progress(world, 2.0);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_IMPORT(world, FlecsAlerts);
        ECS_TAG(world, Foo);
        ECS_TAG(world, Bar);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);

        test_assert(ecs_has(world, e, Foo));
        test_assert(!ecs_has(world, e, Bar));

    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_struct(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            },
            .create_member_entities = true
        });
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t t = ecs_lookup(world, "Position");
        test_assert(t != 0);

        const EcsComponent *c = ecs_get(world, t, EcsComponent);
        test_assert(c != NULL);
        test_int(c->size, 8);
        test_int(c->alignment, 4);

        ecs_entity_t x = ecs_lookup_child(world, t, "x");
        test_assert(x != 0);
        ecs_entity_t y = ecs_lookup_child(world, t, "y");
        test_assert(y != 0);

        test_assert(ecs_has(world, x, EcsMember));
        test_assert(ecs_has(world, y, EcsMember));

        {
            const EcsMember *m = ecs_get(world, x, EcsMember);
            test_assert(m != NULL);
            test_int(m->offset, 0);
            test_uint(m->type, ecs_id(ecs_i32_t));
        }
        {
            const EcsMember *m = ecs_get(world, y, EcsMember);
            test_assert(m != NULL);
            test_int(m->offset, 4);
            test_uint(m->type, ecs_id(ecs_i32_t));
        }
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_struct_no_member_entities(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_COMPONENT(world, Position);
        ecs_struct(world, {
            .entity = ecs_id(Position),
            .members = {
                {"x", ecs_id(ecs_i32_t)},
                {"y", ecs_id(ecs_i32_t)},
            }
        });
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t t = ecs_lookup(world, "Position");
        test_assert(t != 0);

        const EcsComponent *c = ecs_get(world, t, EcsComponent);
        test_assert(c != NULL);
        test_int(c->size, 8);
        test_int(c->alignment, 4);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_w_alerts_w_progress(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_IMPORT(world, FlecsAlerts);
        ECS_TAG(world, Foo);
        ECS_TAG(world, Bar);

        ecs_entity_t alert = ecs_alert(world, {
            .entity = ecs_entity(world, { .name = "module.my_alert" }),
            .query.expr = "Foo, !Bar"
        });
        test_assert(alert != 0);

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add(world, e, Foo);

        ecs_progress(world, 2.0);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_IMPORT(world, FlecsAlerts);
        ECS_TAG(world, Foo);
        ECS_TAG(world, Bar);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);

        test_assert(ecs_has(world, e, Foo));
        test_assert(!ecs_has(world, e, Bar));
    }

    ecs_progress(world, 2.0);

    test_assert(true);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_anon_w_same_id_as_existing_named(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);
        ECS_TAG(world, Bar);

        ecs_entity_t e = 2000;
        ecs_make_alive(world, e);
        ecs_add(world, e, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_IMPORT(world, FlecsAlerts);
        ECS_TAG(world, Foo);
        ECS_TAG(world, Bar);

        ecs_entity_t e = 2000;
        ecs_make_alive(world, e);
        ecs_set_name(world, e, "e");
        ecs_add(world, e, Bar);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        test_assert(!ecs_has(world, e, Foo));
        test_assert(ecs_has(world, e, Bar));

        test_int(ecs_count(world, Foo), 1);
    }

    ecs_fini(world);
}

void DeserializeFromJson_deser_invalid_entity_name(void) {
    char *json = "{\"results\":["
        "{\"ids\":[[\"flecs.core.Identifier\",\"flecs.core.Name\"]], \"entities\":[\"Foo\"], \"values\":[0]}, "
        "{\"ids\":[[\"Foo\"]], \"entities\":[\"1e4\", 20000]}]}";

    ecs_world_t *world = ecs_init();

    {
        ecs_log_set_level(-4);
        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, NULL);
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_named_to_different_table(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);
        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add(world, e, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_TAG(world, Foo);
        ecs_entity_t e = ecs_entity(world, { .name = "e" });

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        test_assert(ecs_has(world, e, Foo));
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_named_child_to_different_table(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Foo);
        ecs_entity_t p = ecs_entity(world, { .name = "p" });
        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_pair(world, e, EcsChildOf, p);
        ecs_add(world, e, Foo);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_TAG(world, Foo);
        ecs_entity_t p = ecs_entity(world, { .name = "p" });
        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_pair(world, e, EcsChildOf, p);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        test_assert(ecs_has(world, e, Foo));
        test_assert(ecs_has_pair(world, e, EcsChildOf, p));
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_with_child_tgt(void) {
    ecs_world_t *world = ecs_init();

    {
        ECS_TAG(world, Rel);
        ECS_TAG(world, Foo);
        ecs_entity_t p = ecs_entity(world, { .name = "p" });

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_pair(world, e, EcsChildOf, p);
        ecs_add(world, e, Foo);

        ecs_entity_t c = ecs_entity(world, { .name = "c" });
        ecs_add_pair(world, c, EcsChildOf, e);
        ecs_add_pair(world, e, Rel, c);
    }

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_TAG(world, Rel);
        ECS_TAG(world, Foo);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");
        ecs_os_free(json);

        ecs_entity_t p = ecs_lookup(world, "p");
        test_assert(p != 0);
        ecs_entity_t e = ecs_lookup(world, "p.e");
        test_assert(e != 0);
        ecs_entity_t c = ecs_lookup(world, "p.e.c");
        test_assert(c != 0);

        test_assert(ecs_has(world, e, Foo));
        test_assert(ecs_has_pair(world, e, EcsChildOf, p));
        test_assert(ecs_has_pair(world, e, Rel, c));

        test_assert(ecs_has_pair(world, c, EcsChildOf, e));
    }

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_with_child_tgt_no_child(void) {
    ecs_world_t *world = ecs_init();

    char *json = "{\"results\": [{\"parent\": \"p\", \"name\": \"e\", \"id\": 1000, \"tags\": [\"Foo\"], \"pairs\": {\"flecs.core.ChildOf\": \"p\", \"Rel\": \"p.e.c\"}, \"components\": {\"(flecs.core.Identifier,flecs.core.Name)\": null } } ] }";

    ecs_fini(world);
    world = ecs_init();

    {
        ECS_TAG(world, Rel);
        ECS_TAG(world, Foo);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t p = ecs_lookup(world, "p");
        test_assert(p != 0);
        ecs_entity_t e = ecs_lookup(world, "p.e");
        test_assert(e != 0);
        ecs_entity_t c = ecs_lookup(world, "p.e.c");
        test_assert(c != 0);

        test_assert(ecs_has(world, e, Foo));
        test_assert(ecs_has_pair(world, e, EcsChildOf, p));
        test_assert(ecs_has_pair(world, e, Rel, c));

        test_assert(ecs_has_pair(world, c, EcsChildOf, e));
    }

    ecs_fini(world);
}

void DeserializeFromJson_deser_unknown_component_w_spaces(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, 
        "{\"results\":[{\"name\":\"e\", \"components\":{\"Position\": {\"x\": 10, \"y\": 20}, \"DoesntExist\": {\"pos\":{\"x\":20, \"y\":30}}}}]}", NULL);
    test_assert(r != NULL);
    test_assert(r[0] == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_deser_unknown_component_no_spaces(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, 
        "{\"results\":[{\"name\":\"e\", \"components\":{\"Position\":{\"x\": 10, \"y\": 20}, \"DoesntExist\":{\"pos\":{\"x\":20, \"y\":30}}}}]}", NULL);
    test_assert(r != NULL);
    test_assert(r[0] == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_deser_unknown_component_w_spaces_strict(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_from_json_desc_t desc = {
        .strict = true
    };

    ecs_log_set_level(-4);

    const char *r = ecs_world_from_json(world, 
        "{\"results\":[{\"name\":\"e\", \"components\":{\"Position\": {\"x\": 10, \"y\": 20}, \"DoesntExist\": {\"pos\":{\"x\":20, \"y\":30}}}}]}", &desc);
    test_assert(r == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_deser_unknown_component_no_spaces_strict(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_from_json_desc_t desc = {
        .strict = true
    };

    ecs_log_set_level(-4);

    const char *r = ecs_world_from_json(world, 
        "{\"results\":[{\"name\":\"e\", \"components\":{\"Position\":{\"x\": 10, \"y\": 20}, \"DoesntExist\":{\"pos\":{\"x\":20, \"y\":30}}}}]}", &desc);
    test_assert(r == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_deser_unknown_member(void) {
    typedef struct {
        ecs_i32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"v\": 10, \"y\": 20}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_deser_valid_after_unknown_member(void) {
    typedef struct {
        ecs_i32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"y\": 20, \"v\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_deser_unknown_member_w_strict(void) {
    typedef struct {
        ecs_i32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    T value = {0};
    
    ecs_log_set_level(-4);

    ecs_from_json_desc_t desc = { .strict = true };
    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"v\": 10, \"y\": 20}", &desc);
    test_assert(ptr == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_deser_pretty_printed_identifier_pair(void) {
    ecs_world_t *world = ecs_init();

    const char *expr = 
    HEAD ""
    LINE "{"
    LINE "    \"results\":"
    LINE "    ["
    LINE "        {"
    LINE "            \"name\": \"e\","
    LINE "            \"components\":"
    LINE "            {"
    LINE "                \"(flecs.core.Identifier,flecs.core.Symbol)\":"
    LINE "                {"
    LINE "                    \"value\": \"E\""
    LINE "                }"
    LINE "            }"
    LINE "        }"
    LINE "    ]"
    LINE "}"
    LINE "";

    test_assert(ecs_world_from_json(world, expr, NULL) != NULL);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_str(ecs_get_name(world, e), "e");

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_alias(void) {
    const char *name = "child";
    ecs_world_t *world = ecs_init();
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, EcsChildOf, parent);
    ecs_set_alias(world, child, name);
    test_assert(ecs_lookup(world, name));

    char *json = ecs_world_to_json(world, NULL);
    ecs_world_t *new_world = ecs_init();
    ecs_world_from_json(new_world, json, NULL);
    test_assert(ecs_lookup(new_world, name));
    ecs_os_free(json);

    ecs_fini(new_world);
    ecs_fini(world);
}

static ecs_entity_t register_prefab(ecs_world_t *world) {
    ECS_TAG(world, Foo);

    ecs_entity_t turret = ecs_entity(world, { .name = "Turret" });
    ecs_add_id(world, turret, EcsPrefab);
    ecs_add(world, turret, Foo);

    ecs_entity(world, { .name = "Head", .parent = turret });
    ecs_entity(world, { .name = "Base", .parent = turret });
    return turret;
}

void DeserializeFromJson_ser_deser_prefab_instance_w_named_children(void) {
    char *json;

    {
        ecs_world_t *world = ecs_init();
        ECS_TAG(world, Bar);
        ecs_entity_t turret = register_prefab(world);

        ecs_entity_t instance = ecs_entity(world, { .name = "instance" });
        ecs_add_pair(world, instance, EcsIsA, turret);
        ecs_add_id(world, instance, Bar);

        json = ecs_world_to_json(world, NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();
        ECS_TAG(world, Bar);
        register_prefab(world);

        ecs_world_from_json(world, json, NULL);

        ecs_entity_t instance = ecs_lookup(world, "instance");
        test_assert(ecs_lookup_child(world, instance, "Head") != 0);
        test_assert(ecs_lookup_child(world, instance, "Base") != 0);
        test_assert(ecs_has_id(world, instance, ecs_lookup(world, "Foo")));
        test_assert(ecs_has_id(world, instance, Bar));

        ecs_fini(world);
    }

    ecs_os_free(json);
}

static ecs_entity_t register_parent_prefab(ecs_world_t *world) {
    ECS_TAG(world, Foo);

    ecs_entity_t turret = ecs_entity(world, { .name = "Turret" });
    ecs_add_id(world, turret, EcsPrefab);
    ecs_add(world, turret, Foo);

    ecs_new_w_parent(world, turret, "Head");
    ecs_new_w_parent(world, turret, "Base");

    return turret;
}


void DeserializeFromJson_ser_deser_prefab_instance_w_named_children_parent_component(void) {
    test_quarantine("26 Jan 2026");

    char *json;

    {
        ecs_world_t *world = ecs_init();
        ECS_TAG(world, Bar);
        ecs_entity_t turret = register_parent_prefab(world);

        ecs_entity_t instance = ecs_entity(world, { .name = "instance" });
        ecs_add_pair(world, instance, EcsIsA, turret);
        ecs_add_id(world, instance, Bar);

        json = ecs_world_to_json(world, NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();
        ECS_TAG(world, Bar);
        register_parent_prefab(world);

        ecs_world_from_json(world, json, NULL);

        ecs_entity_t instance = ecs_lookup(world, "instance");
        test_assert(ecs_lookup_child(world, instance, "Head") != 0);
        test_assert(ecs_lookup_child(world, instance, "Base") != 0);
        test_assert(ecs_has_id(world, instance, ecs_lookup(world, "Foo")));
        test_assert(ecs_has_id(world, instance, Bar));

        ecs_fini(world);
    }

    ecs_os_free(json);
}

static void register_color_prefab(
    ecs_world_t *world,
    bool low_id,
    ecs_entity_t *color_out,
    ecs_entity_t *blue_out,
    ecs_entity_t *prefab_out)
{
    ecs_entity_t color = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color", .use_low_id = low_id }),
        .constants = {
            {"Red", 10}, {"Blue", 20}, {"Green", 30}
        }
    });
    test_assert(color != 0);

    ecs_entity_t prefab = ecs_entity(world, {
        .name = "ColoredEntity"
    });
    ecs_add_id(world, prefab, EcsPrefab);

    color_out[0] = color;
    blue_out[0] = ecs_lookup(world, "Color.Blue");
    if (prefab_out) {
        prefab_out[0] = prefab;
    }

    ecs_add_pair(world, prefab, color, ecs_lookup(world, "Color.Red"));
}

void DeserializeFromJson_ser_deser_prefab_w_enum_constant_override(void) {
    char *json;

    {
        ecs_world_t *world = ecs_init();
        ecs_entity_t color, blue, prefab;
        register_color_prefab(world, true, &color, &blue, &prefab);

        ecs_entity_t blue_entity = ecs_entity(world, { .name = "BlueEntity" });
        ecs_add_pair(world, blue_entity, EcsIsA, prefab);
        ecs_add_pair(world, blue_entity, color, blue);

        test_assert(ecs_get_target(world, blue_entity, color, 0) == blue);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();
        ecs_entity_t color, blue;
        register_color_prefab(world, true, &color, &blue, NULL);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t blue_entity = ecs_lookup(world, "BlueEntity");
        test_assert(blue_entity != 0);
        test_assert(ecs_get_target(world, blue_entity, color, 0) == blue);

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_prefab_w_enum_constant_override_2(void) {
    char *json;

    {
        ecs_world_t *world = ecs_init();
        ecs_entity_t color, blue, prefab;
        register_color_prefab(world, false, &color, &blue, &prefab);

        ecs_entity_t blue_entity = ecs_entity(world, { .name = "BlueEntity" });
        ecs_add_pair(world, blue_entity, EcsIsA, prefab);
        ecs_add_pair(world, blue_entity, color, blue);

        test_assert(ecs_get_target(world, blue_entity, color, 0) == blue);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();
        ecs_entity_t color, blue;
        register_color_prefab(world, false, &color, &blue, NULL);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t blue_entity = ecs_lookup(world, "BlueEntity");
        test_assert(blue_entity != 0);
        test_assert(ecs_get_target(world, blue_entity, color, 0) == blue);

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_dont_fragment_pair_w_component(void) {
    typedef struct {
        bool value;
    } ComponentStruct;

    char *json;

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t component = ecs_component(world, {
            .entity = ecs_entity(world, { .name = "ComponentStruct" }),
            .type.size = sizeof(ComponentStruct),
            .type.alignment = ECS_ALIGNOF(ComponentStruct)
        });
        ecs_struct(world, {
            .entity = component,
            .members = {
                { "value", ecs_id(ecs_bool_t) }
            }
        });

        ecs_entity_t relationship = ecs_entity(world, {
            .name = "RelationshipStruct"
        });
        ecs_add_id(world, relationship, EcsRelationship);
        ecs_add_id(world, relationship, EcsDontFragment);

        ecs_entity_t entity = ecs_entity(world, { .name = "Entity" });
        ecs_entity_t session = ecs_entity(world, { .name = "Session" });

        ecs_add_pair(world, entity, relationship, session);

        ComponentStruct value = { .value = true };
        ecs_set_id(world, entity, component, sizeof(ComponentStruct), &value);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t component = ecs_component(world, {
            .entity = ecs_entity(world, { .name = "ComponentStruct" }),
            .type.size = sizeof(ComponentStruct),
            .type.alignment = ECS_ALIGNOF(ComponentStruct)
        });
        ecs_struct(world, {
            .entity = component,
            .members = {
                { "value", ecs_id(ecs_bool_t) }
            }
        });

        ecs_entity_t relationship = ecs_entity(world, {
            .name = "RelationshipStruct"
        });
        ecs_add_id(world, relationship, EcsRelationship);
        ecs_add_id(world, relationship, EcsDontFragment);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t entity = ecs_lookup(world, "Entity");
        ecs_entity_t session = ecs_lookup(world, "Session");
        test_assert(entity != 0);
        test_assert(session != 0);
        test_assert(ecs_has_id(world, entity, component));
        test_assert(ecs_has_pair(world, entity, relationship, session));

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_dont_fragment_tag(void) {
    char *json;

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
        ecs_add_id(world, Tag, EcsDontFragment);

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_id(world, e, Tag);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
        ecs_add_id(world, Tag, EcsDontFragment);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, Tag));

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_dont_fragment_component(void) {
    typedef struct { int32_t x, y; } Position;

    char *json;

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t pos = ecs_component(world, {
            .entity = ecs_entity(world, { .name = "Position" }),
            .type.size = sizeof(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
        ecs_struct(world, {
            .entity = pos,
            .members = {
                { "x", ecs_id(ecs_i32_t) },
                { "y", ecs_id(ecs_i32_t) }
            }
        });
        ecs_add_id(world, pos, EcsDontFragment);

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        Position p = { 10, 20 };
        ecs_set_id(world, e, pos, sizeof(Position), &p);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t pos = ecs_component(world, {
            .entity = ecs_entity(world, { .name = "Position" }),
            .type.size = sizeof(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
        ecs_struct(world, {
            .entity = pos,
            .members = {
                { "x", ecs_id(ecs_i32_t) },
                { "y", ecs_id(ecs_i32_t) }
            }
        });
        ecs_add_id(world, pos, EcsDontFragment);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, pos));

        const Position *p = ecs_get_id(world, e, pos);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_dont_fragment_pair_multi_target(void) {
    char *json;

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
        ecs_add_id(world, Rel, EcsDontFragment);

        ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
        ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_pair(world, e, Rel, TgtA);
        ecs_add_pair(world, e, Rel, TgtB);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
        ecs_add_id(world, Rel, EcsDontFragment);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t e = ecs_lookup(world, "e");
        ecs_entity_t TgtA = ecs_lookup(world, "TgtA");
        ecs_entity_t TgtB = ecs_lookup(world, "TgtB");
        test_assert(e != 0);
        test_assert(TgtA != 0);
        test_assert(TgtB != 0);
        test_assert(ecs_has_pair(world, e, Rel, TgtA));
        test_assert(ecs_has_pair(world, e, Rel, TgtB));

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_dont_fragment_component_pair(void) {
    typedef struct { int32_t x, y; } Position;

    char *json;

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t pos = ecs_component(world, {
            .entity = ecs_entity(world, { .name = "Position" }),
            .type.size = sizeof(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
        ecs_struct(world, {
            .entity = pos,
            .members = {
                { "x", ecs_id(ecs_i32_t) },
                { "y", ecs_id(ecs_i32_t) }
            }
        });
        ecs_add_id(world, pos, EcsDontFragment);

        ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        Position p = { 10, 20 };
        ecs_set_id(world, e, ecs_pair(pos, TgtA), sizeof(Position), &p);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t pos = ecs_component(world, {
            .entity = ecs_entity(world, { .name = "Position" }),
            .type.size = sizeof(Position),
            .type.alignment = ECS_ALIGNOF(Position)
        });
        ecs_struct(world, {
            .entity = pos,
            .members = {
                { "x", ecs_id(ecs_i32_t) },
                { "y", ecs_id(ecs_i32_t) }
            }
        });
        ecs_add_id(world, pos, EcsDontFragment);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        ecs_entity_t e = ecs_lookup(world, "e");
        ecs_entity_t TgtA = ecs_lookup(world, "TgtA");
        test_assert(e != 0);
        test_assert(TgtA != 0);
        test_assert(ecs_has_pair(world, e, pos, TgtA));

        const Position *p = ecs_get_id(world, e, ecs_pair(pos, TgtA));
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_ser_deser_dont_fragment_tag_removes_stale(void) {
    char *json;

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
        ecs_add_id(world, TagA, EcsDontFragment);

        ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
        ecs_add_id(world, TagB, EcsDontFragment);

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_id(world, e, TagA);

        json = ecs_world_to_json(world, NULL);
        test_assert(json != NULL);

        ecs_fini(world);
    }

    {
        ecs_world_t *world = ecs_init();

        ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
        ecs_add_id(world, TagA, EcsDontFragment);

        ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
        ecs_add_id(world, TagB, EcsDontFragment);

        ecs_entity_t e = ecs_entity(world, { .name = "e" });
        ecs_add_id(world, e, TagB);

        const char *r = ecs_world_from_json(world, json, NULL);
        test_str(r, "");

        e = ecs_lookup(world, "e");
        test_assert(e != 0);
        test_assert(ecs_has_id(world, e, TagA));
        test_assert(!ecs_has_id(world, e, TagB));

        ecs_fini(world);
    }

    ecs_os_free(json);
}

void DeserializeFromJson_struct_i32_long_number_literal(void) {
    typedef struct {
        int32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    char json[600];
    int i;
    json[0] = '{';
    json[1] = '"';
    json[2] = 'v';
    json[3] = '"';
    json[4] = ':';
    json[5] = ' ';
    for (i = 0; i < 500; i ++) {
        json[6 + i] = '1';
    }
    json[506] = '}';
    json[507] = '\0';

    T value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, json, NULL);
    test_assert(ptr == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_string_w_unknown_escape_large(void) {
    typedef struct {
        char *s;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"s", ecs_id(ecs_string_t)}
        }
    });

    char json[600];
    char *p = json;
    p += sprintf(p, "{\"s\": \"");
    int i;
    for (i = 0; i < 300; i ++) {
        *(p ++) = 'x';
    }
    sprintf(p, "\\q\"}");

    T value = {0};
    const char *r = ecs_ptr_from_json(world, t, &value, json, NULL);
    test_assert(r == NULL);

    ecs_os_free(value.s);
    ecs_fini(world);
}

void DeserializeFromJson_u64_max_roundtrip(void) {
    typedef struct {
        uint64_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_u64_t)}
        }
    });

    T in = { 18446744073709551615ull };
    char *json = ecs_ptr_to_json(world, t, &in);
    test_assert(json != NULL);

    T out = {0};
    const char *r = ecs_ptr_from_json(world, t, &out, json, NULL);
    test_assert(r != NULL);
    test_uint(out.v, in.v);

    ecs_os_free(json);
    ecs_fini(world);
}

void DeserializeFromJson_f64_nan_roundtrip(void) {
    typedef struct {
        double d;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"d", ecs_id(ecs_f64_t)}
        }
    });

    T in = { (double)NAN };
    char *json = ecs_ptr_to_json(world, t, &in);
    test_assert(json != NULL);

    T out = { 0 };
    const char *r = ecs_ptr_from_json(world, t, &out, json, NULL);
    test_assert(r != NULL);
    test_assert(isnan(out.d));

    ecs_os_free(json);
    ecs_fini(world);
}

void DeserializeFromJson_map_i64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": 100, \"20\": 200}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_i64_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_string_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": \"Hello\", \"20\": \"World\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_entity_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_entity_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"e1\": 100, \"e2\": 200}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_i64_struct(void) {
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

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = n
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": {\"x\": 1, \"y\": 2, \"z\": 3}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 1);
    N *nptr = ecs_map_get_deref(&value, N, 10);
    test_assert(nptr != NULL);
    test_int(nptr->x, 1);
    test_int(nptr->y, 2);
    test_int(nptr->z, 3);

    ecs_map_iter_t it = ecs_map_iter(&value);
    while (ecs_map_next(&it)) {
        ecs_os_free(ecs_map_ptr(&it));
    }

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_empty(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, "{}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 0);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_into_populated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": 100, \"20\": 200}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 2);

    ptr = ecs_ptr_from_json(world, t, &value, "{\"30\": 300}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 1);
    test_assert(ecs_map_get(&value, 10) == NULL);
    test_assert(ecs_map_get(&value, 20) == NULL);
    ecs_map_val_t *v = ecs_map_get(&value, 30);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 300);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_map_i64_i32(void) {
    typedef struct {
        ecs_map_t m;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t mt = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"m", mt}
        }
    });

    test_assert(t != 0);

    T value = {{0}};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"m\": {\"10\": 100}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value.m), 1);
    ecs_map_val_t *v = ecs_map_get(&value.m, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 100);

    ecs_map_fini(&value.m);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_map_member_path(void) {
    typedef struct {
        ecs_map_t m;
        int32_t x;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t mt = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"m", mt},
            {"x", ecs_id(ecs_i32_t)}
        }
    });

    test_assert(t != 0);

    T value = {{0}};

    const char *ptr = ecs_ptr_from_json(world, t, &value,
        "{\"m.5\": 10, \"m.7\": 20}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value.m), 2);
    test_int(*(int32_t*)ecs_map_get(&value.m, 5), 10);
    test_int(*(int32_t*)ecs_map_get(&value.m, 7), 20);

    ptr = ecs_ptr_from_json(world, t, &value,
        "{\"m.7\": 30, \"m.8\": 40, \"x\": 50}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value.m), 3);
    test_int(*(int32_t*)ecs_map_get(&value.m, 5), 10);
    test_int(*(int32_t*)ecs_map_get(&value.m, 7), 30);
    test_int(*(int32_t*)ecs_map_get(&value.m, 8), 40);
    test_int(value.x, 50);

    ptr = ecs_ptr_from_json(world, t, &value,
        "{\"m\": {\"1\": 60}, \"m.2\": 70}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value.m), 2);
    test_int(*(int32_t*)ecs_map_get(&value.m, 1), 60);
    test_int(*(int32_t*)ecs_map_get(&value.m, 2), 70);

    ecs_map_fini(&value.m);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_map_struct_member_path(void) {
    typedef struct {
        int32_t x, y, z;
    } N;

    typedef struct {
        ecs_map_t m;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t n = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t mt = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i32_t),
        .type = n
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"m", mt}
        }
    });

    test_assert(t != 0);

    T *value = ecs_ptr_new(world, t);

    const char *ptr = ecs_ptr_from_json(world, t, value,
        "{\"m\": {\"1\": {\"x\": 1, \"y\": 2, \"z\": 3}, "
        "\"2\": {\"x\": 4, \"y\": 5, \"z\": 6}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    ptr = ecs_ptr_from_json(world, t, value, "{\"m.1.y\": 20}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value->m), 2);
    N *nptr = ecs_map_get_deref(&value->m, N, 1);
    test_assert(nptr != NULL);
    test_int(nptr->x, 1);
    test_int(nptr->y, 20);
    test_int(nptr->z, 3);
    nptr = ecs_map_get_deref(&value->m, N, 2);
    test_assert(nptr != NULL);
    test_int(nptr->x, 4);
    test_int(nptr->y, 5);
    test_int(nptr->z, 6);

    ecs_ptr_free(world, t, value);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_nested_map_member_path(void) {
    typedef struct {
        ecs_map_t m;
        ecs_vec_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t mt = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t mmt = ecs_map_type_init(world, &(ecs_map_desc_t){
        .key_type = ecs_id(ecs_i32_t),
        .type = mt
    });

    ecs_entity_t vt = ecs_vector_init(world, &(ecs_vector_desc_t){
        .type = mt
    });

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"m", mmt},
            {"v", vt}
        }
    });

    test_assert(t != 0);

    T *value = ecs_ptr_new(world, t);

    const char *ptr = ecs_ptr_from_json(world, t, value,
        "{\"m\": {\"1\": {\"1\": 1, \"2\": 2}, \"2\": {\"3\": 3}}, "
        "\"v\": [{\"1\": 1}, {\"1\": 1, \"2\": 2}]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    ptr = ecs_ptr_from_json(world, t, value,
        "{\"m.1.2\": 20, \"v[1].2\": 30}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value->m), 2);
    ecs_map_t *m = ecs_map_get_deref(&value->m, ecs_map_t, 1);
    test_assert(m != NULL);
    test_int(ecs_map_count(m), 2);
    test_int(*(int32_t*)ecs_map_get(m, 1), 1);
    test_int(*(int32_t*)ecs_map_get(m, 2), 20);
    m = ecs_map_get_deref(&value->m, ecs_map_t, 2);
    test_assert(m != NULL);
    test_int(ecs_map_count(m), 1);
    test_int(*(int32_t*)ecs_map_get(m, 3), 3);

    test_int(ecs_vec_count(&value->v), 2);
    m = ecs_vec_get_t(&value->v, ecs_map_t, 1);
    test_int(ecs_map_count(m), 2);
    test_int(*(int32_t*)ecs_map_get(m, 1), 1);
    test_int(*(int32_t*)ecs_map_get(m, 2), 30);

    ecs_ptr_free(world, t, value);

    ecs_fini(world);
}

void DeserializeFromJson_map_bool_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_bool_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"true\": 10, \"false\": 20}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_char_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_char_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"a\": 10, \"b\": 20}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_u64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_u64_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"18446744073709551615\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 1);
    ecs_map_val_t *v = ecs_map_get(&value, UINT64_MAX);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_i32_i32_negative_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"-10\": 1, \"10\": 2}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, (uint32_t)-10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 1);
    v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 2);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_i64_i32_negative_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value,
        "{\"-10\": 1, \"10\": 2}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 2);
    ecs_map_val_t *v = ecs_map_get(&value, (ecs_map_key_t)-10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 1);
    v = ecs_map_get(&value, 10);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 2);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_enum_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"Red\": 10, \"Green\": 20, \"Blue\": 30}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_bitmask_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"Lettuce|Bacon\": 10, \"Tomato\": 20, \"0\": 30}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 3);
    ecs_map_val_t *v = ecs_map_get(&value, 3);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);
    v = ecs_map_get(&value, 4);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 20);
    v = ecs_map_get(&value, 0);
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 30);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_id_pair_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_id_t),
        .type = ecs_id(ecs_i32_t)
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"(Rel,Tgt)\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_int(ecs_map_count(&value), 1);
    ecs_map_val_t *v = ecs_map_get(&value, ecs_pair(rel, tgt));
    test_assert(v != NULL);
    test_int(*(int32_t*)v, 10);

    ecs_map_fini(&value);

    ecs_fini(world);
}

void DeserializeFromJson_map_i64_enum_underlying_i8(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .underlying_type = ecs_id(ecs_i8_t),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = c
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": \"Red\", \"20\": \"Green\", \"30\": \"Blue\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_i64_enum_underlying_i16(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .underlying_type = ecs_id(ecs_i16_t),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = c
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": \"Red\", \"20\": \"Green\", \"30\": \"Blue\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_map_i64_enum_underlying_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .underlying_type = ecs_id(ecs_i32_t),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t t = ecs_map_type_init(world, &(ecs_map_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .key_type = ecs_id(ecs_i64_t),
        .type = c
    });

    test_assert(t != 0);

    ecs_map_t value = {0};

    const char *ptr = ecs_ptr_from_json(world, t, &value, 
        "{\"10\": \"Red\", \"20\": \"Green\", \"30\": \"Blue\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_value_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"bool\": true}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_u16(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"u16\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, ecs_id(ecs_u16_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint16_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"i64\": 10}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 10);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_f64(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"f64\": 10.5}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 10.5);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"string\": \"Hello World\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "Hello World");

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"entity\": \"flecs.core\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, EcsFlecsCore);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_enum(void) {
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
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"T\": \"Green\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, Green);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_bitmask(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_bitmask(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .constants = {
            { "Bacon" }, { "Lettuce" }
        }
    });

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"T\": \"Bacon|Lettuce\"}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    test_uint(*(uint32_t*)v.ptr, 3);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_struct(void) {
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
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"T\": {\"x\": 10, \"y\": 20}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    T *value = v.ptr;
    test_int(value->x, 10);
    test_int(value->y, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_array(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"T\": [1, 2, 3]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(v.type, t);
    test_assert(v.ptr != NULL);
    int32_t *value = v.ptr;
    test_int(value[0], 1);
    test_int(value[1], 2);
    test_int(value[2], 3);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"T\": [1, 2, 3]}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_value_map(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"T\": {\"10\": 100}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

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

void DeserializeFromJson_value_assign_same_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"i32\": 10}", NULL);
    test_assert(ptr != NULL);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 10);
    void *value_ptr = v.ptr;

    ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"i32\": 20}", NULL);
    test_assert(ptr != NULL);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_assert(v.ptr == value_ptr);
    test_int(*(int32_t*)v.ptr, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_value_assign_different_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"string\": \"Hello\"}", NULL);
    test_assert(ptr != NULL);
    test_uint(v.type, ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "Hello");

    ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"i32\": 20}", NULL);
    test_assert(ptr != NULL);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 20);

    ecs_value_fini(world, &v);

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_value(void) {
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
    const char *ptr = ecs_ptr_from_json(world, ecs_id(S), &value,
        "{\"v\": {\"i32\": 10}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_uint(value.v.type, ecs_id(ecs_i32_t));
    test_assert(value.v.ptr != NULL);
    test_int(*(int32_t*)value.v.ptr, 10);

    ecs_value_fini(world, &value.v);

    ecs_fini(world);
}

void DeserializeFromJson_value_unknown_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"DoesNotExist\": 10}", NULL);
    test_assert(ptr != NULL);

    test_assert(v.type == 0);
    test_assert(v.ptr == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_value_unknown_type_strict(void) {
    ecs_world_t *world = ecs_init();

    ecs_from_json_desc_t desc = { .strict = true };
    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    const char *ptr = ecs_ptr_from_json(world, ecs_id(ecs_value_t), &v,
        "{\"DoesNotExist\": 10}", &desc);
    test_assert(ptr == NULL);

    test_assert(v.type == 0);
    test_assert(v.ptr == NULL);

    ecs_fini(world);
}

static void DeserializeFromJson_count_removed(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    *count += it->count;
}

void DeserializeFromJson_restore_removes_trailing_tag_with_observer(void) {
    ecs_world_t *world = ecs_init();
    ECS_TAG(world, A);
    ECS_TAG(world, B);
    int32_t removed = 0;
    ecs_observer(world, {
        .query.terms = {{B}},
        .events = {EcsOnRemove},
        .callback = DeserializeFromJson_count_removed,
        .ctx = &removed
    });
    ecs_entity_t e = ecs_new_w_id(world, A);
    ecs_add_id(world, e, B);
    const char *result = ecs_entity_from_json(world, e,
        "{\"tags\":[\"A\"], \"components\":{}}", NULL);
    test_str(result, "");
    test_assert(ecs_has_id(world, e, A));
    test_assert(!ecs_has_id(world, e, B));
    test_int(removed, 1);
    ecs_fini(world);
}

void DeserializeFromJson_entity_unknown_component_truncated_nested_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"components\":{\"Unknown\":{\"a\":{\"b\":", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_pair_target_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Rel" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"pairs\":{\"Rel\":\"#0\"}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_tag_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"tags\":[\"#0\"]}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_parent_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"parent\":\"#0\"}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_component_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"components\":{\"#0\":null}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_pair_rel_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Tgt" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"pairs\":{\"#0\":\"Tgt\"}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_component_pair_id_zero(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Rel" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"components\":{\"(Rel,#0)\":null}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_large_pair_relationship_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"pairs\":{\"xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\":\"Tgt\"}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_struct_unknown_member_nested_large_string(void) {
    typedef struct {
        int32_t v;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    T value = {0};

    ecs_log_set_level(-4);
    const char *result = ecs_ptr_from_json(world, t, &value,
        "{\"unknown\":{\"a\":\"xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\"}, \"v\": 10}", NULL);
    test_assert(result != NULL);
    test_int(value.v, 10);

    ecs_fini(world);
}

void DeserializeFromJson_entity_tag_id_generation_only(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"tags\":[\"#4294967296\"]}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_tag_id_w_flags(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"tags\":[\"#18446744073709551615\"]}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_world_negative_entity_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    const char *result = ecs_world_from_json(world,
        "{\"results\":[{\"id\":-1}]}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_parent_is_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "Foo" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"parent\":\"Foo\"}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_childof_pair_is_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "Foo" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"pairs\":{\"flecs.core.ChildOf\":\"Foo\"}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_parent_is_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "Foo" });
    ecs_entity(world, { .name = "Foo.Bar" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"parent\":\"Foo.Bar\"}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_wildcard_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Tag" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"parent\":\"*\"}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_wildcard_tag(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Tag" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"tags\":[\"_\"]}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_wildcard_pair_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Tag" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"pairs\":{\"Tag\":\"*\"}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_wildcard_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    ecs_entity(world, { .name = "Tag" });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, e,
        "{\"components\":{\"*\":null}}", NULL);
    test_assert(result == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_pretty_value(void) {
    typedef struct {
        int32_t x;
        int32_t y;
        char *name;
        int32_t values[3];
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t vt = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) },
            { "name", ecs_id(ecs_string_t) },
            { "values", vt }
        }
    });

    T value = {10, 20, "{\"Hello\", World}", {1, 2, 3}};
    char *json = ecs_ptr_to_json(world, t, &value);
    test_assert(json != NULL);
    char *pretty = ecs_json_pretty(json);
    test_assert(pretty != NULL);
    test_assert(strchr(pretty, '\n') != NULL);
    ecs_os_free(json);

    T result = {0};
    const char *ptr = ecs_ptr_from_json(world, t, &result, pretty, NULL);
    test_assert(ptr != NULL);
    test_str(ptr, "");
    test_int(result.x, 10);
    test_int(result.y, 20);
    test_str(result.name, "{\"Hello\", World}");
    test_int(result.values[0], 1);
    test_int(result.values[1], 2);
    test_int(result.values[2], 3);
    ecs_os_free(result.name);
    ecs_os_free(pretty);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_pretty_entity(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "Foo" });
    ecs_add(world, e, Tag);
    ecs_set(world, e, Position, {10, 20});

    ecs_entity_to_json_desc_t desc = ECS_ENTITY_TO_JSON_INIT;
    desc.pretty = true;

    char *json = ecs_entity_to_json(world, e, &desc);
    test_assert(json != NULL);
    test_assert(strchr(json, '\n') != NULL);

    ecs_entity_t e2 = ecs_new(world);
    const char *r = ecs_entity_from_json(world, e2, json, NULL);
    test_assert(r != NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_has(world, e2, Tag));
    const Position *p = ecs_get(world, e2, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_pretty_world(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t child = ecs_entity(world, { .name = "child", .parent = parent });
    ecs_set(world, child, Position, {10, 20});

    ecs_world_to_json_desc_t desc = { .pretty = true };
    char *json = ecs_world_to_json(world, &desc);
    test_assert(json != NULL);
    test_assert(strchr(json, '\n') != NULL);

    char *compact = ecs_world_to_json(world, NULL);
    test_assert(compact != NULL);
    char *expect = ecs_json_pretty(compact);
    test_str(json, expect);
    ecs_os_free(expect);
    ecs_os_free(compact);

    ecs_fini(world);
    world = ecs_init();

    ECS_COMPONENT_DEFINE(world, Position); /* pin Position id */
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
        }
    });

    const char *r = ecs_world_from_json(world, json, NULL);
    test_str(r, "");
    ecs_os_free(json);

    test_assert(ecs_is_alive(world, parent));
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_has_pair(world, child, EcsChildOf, parent));
    test_str(ecs_get_name(world, child), "child");

    const Position *p = ecs_get(world, child, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_large_string_w_unknown_escape_no_leak(void) {
    typedef struct {
        char *s;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"s", ecs_id(ecs_string_t)}
        }
    });

    char json[1024];
    char *p = json;
    p += sprintf(p, "{\"s\": \"");
    int i;
    for (i = 0; i < 600; i ++) {
        *(p ++) = 'x';
    }
    sprintf(p, "\\q\"}");

    ecs_log_set_level(-4);

    T value = {0};
    test_assert(ecs_ptr_from_json(world, t, &value, json, NULL) == NULL);
    ecs_os_free(value.s);
    value.s = NULL;

    int64_t balance_before = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    test_assert(ecs_ptr_from_json(world, t, &value, json, NULL) == NULL);
    ecs_os_free(value.s);

    int64_t balance_after = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void DeserializeFromJson_large_string_unterminated_no_leak(void) {
    typedef struct {
        char *s;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"s", ecs_id(ecs_string_t)}
        }
    });

    char json[1024];
    char *p = json;
    p += sprintf(p, "{\"s\": \"");
    int i;
    for (i = 0; i < 600; i ++) {
        *(p ++) = 'x';
    }
    *p = '\0';

    ecs_log_set_level(-4);

    T value = {0};
    test_assert(ecs_ptr_from_json(world, t, &value, json, NULL) == NULL);
    ecs_os_free(value.s);
    value.s = NULL;

    int64_t balance_before = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    test_assert(ecs_ptr_from_json(world, t, &value, json, NULL) == NULL);
    ecs_os_free(value.s);

    int64_t balance_after = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void DeserializeFromJson_large_string_to_int_no_leak(void) {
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

    char json[1024];
    char *p = json;
    p += sprintf(p, "{\"x\": \"");
    int i;
    for (i = 0; i < 300; i ++) {
        *(p ++) = 'a';
    }
    sprintf(p, "\"}");

    ecs_log_set_level(-4);

    T value = {0};
    test_assert(ecs_ptr_from_json(world, t, &value, json, NULL) == NULL);

    int64_t balance_before = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    test_assert(ecs_ptr_from_json(world, t, &value, json, NULL) == NULL);

    int64_t balance_after = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void DeserializeFromJson_large_member_name_strict_no_leak(void) {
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

    char json[1024];
    char *p = json;
    p += sprintf(p, "{\"");
    int i;
    for (i = 0; i < 300; i ++) {
        *(p ++) = 'a';
    }
    sprintf(p, "\": 1}");

    ecs_log_set_level(-4);

    ecs_from_json_desc_t desc = { .strict = true };

    T value = {0};
    test_assert(ecs_ptr_from_json(world, t, &value, json, &desc) == NULL);

    int64_t balance_before = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    test_assert(ecs_ptr_from_json(world, t, &value, json, &desc) == NULL);

    int64_t balance_after = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void DeserializeFromJson_entity_large_name_w_unknown_escape_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    char json[1024];
    char *p = json;
    p += sprintf(p, "{\"name\": \"");
    int i;
    for (i = 0; i < 600; i ++) {
        *(p ++) = 'x';
    }
    sprintf(p, "\\q\"}");

    ecs_log_set_level(-4);

    test_assert(ecs_entity_from_json(world, e, json, NULL) == NULL);

    int64_t balance_before = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    test_assert(ecs_entity_from_json(world, e, json, NULL) == NULL);

    int64_t balance_after = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_fini(world);
}

void DeserializeFromJson_entity_pair_key_w_value_target(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"(Foo,@*)\":null}}", NULL) == NULL);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"(Foo,@Bar)\":null}}", NULL) == NULL);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"(Foo,@4294967296)\":null}}", NULL) == NULL);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"(Foo,Bar), Baz\":null}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_value_pair_component(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e,
        "{\"components\":{\"(Position,@5)\":{\"x\":10, \"y\":20}}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_assert(ecs_has_id(world, e, ecs_value_pair(ecs_id(Position), 5)));
    const Position *p = ecs_get_id(
        world, e, ecs_value_pair(ecs_id(Position), 5));
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_entity_value_pair_tag(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Rel);

    ecs_entity_t e = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e,
        "{\"components\":{\"(Rel,@0)\":null, \"(Rel,@4294967295)\":null}}", NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');

    test_assert(ecs_has_id(world, e, ecs_value_pair(Rel, 0)));
    test_assert(ecs_has_id(world, e, ecs_value_pair(Rel, 4294967295u)));

    ecs_fini(world);
}

void DeserializeFromJson_ser_deser_value_pair_component(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    Position *p = ecs_ensure_id(world, e,
        ecs_value_pair(ecs_id(Position), 5), sizeof(Position));
    p->x = 10;
    p->y = 20;

    char *json = ecs_entity_to_json(world, e, NULL);
    test_assert(json != NULL);

    ecs_entity_t e2 = ecs_new(world);
    const char *ptr = ecs_entity_from_json(world, e2, json, NULL);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == '\0');
    ecs_os_free(json);

    const Position *p2 = ecs_get_id(
        world, e2, ecs_value_pair(ecs_id(Position), 5));
    test_assert(p2 != NULL);
    test_int(p2->x, 10);
    test_int(p2->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_entity_replace_components_of_component_in_use(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_log_set_level(-4);
    ecs_entity_from_json(world, ecs_id(Position),
        "{\"name\":\"Position\",\"components\":{}}", NULL);
    ecs_log_set_level(-1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_add_id(world, e, ecs_new(world));
    p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_entity_remove_components_from_builtin_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_id(EcsComponent);

    ecs_log_set_level(-4);
    const char *r = ecs_entity_from_json(world, e, "{\"components\":{}}", NULL);
    ecs_log_set_level(-1);
    test_assert(r == NULL);

    test_assert(ecs_has_pair(world, e, EcsChildOf, EcsFlecsCore));
    test_str(ecs_get_name(world, e), "Component");

    const EcsComponent *c = ecs_get(world, e, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, ECS_SIZEOF(EcsComponent));
    test_int(c->alignment, ECS_ALIGNOF(EcsComponent));

    ecs_entity_t ent = ecs_new(world);
    ecs_set(world, ent, EcsComponent, {.size = 4, .alignment = 4});
    c = ecs_get(world, ent, EcsComponent);
    test_assert(c != NULL);
    test_int(c->size, 4);
    test_int(c->alignment, 4);

    ecs_fini(world);
}

void DeserializeFromJson_entity_skip_identifier_name_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    const char *r = ecs_entity_from_json(world, e,
        "{\"components\":{\"(flecs.core.Identifier,flecs.core.Name)\":"
        "{\"value\":\"x\"}}}", NULL);
    test_assert(r != NULL);
    test_str(r, "");
    test_assert(ecs_get_name(world, e) == NULL);
    test_assert(!ecs_has_pair(world, e, ecs_id(EcsIdentifier), EcsName));

    ecs_fini(world);
}

void DeserializeFromJson_entity_tag_w_id_of_next_recycled_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t dst = ecs_new(world);
    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);

    char json[128];
    ecs_os_snprintf(json, 128, "{\"tags\":[\"#%llu\"]}",
        (unsigned long long)(e + (1ull << 32)));

    const char *r = ecs_entity_from_json(world, dst, json, NULL);
    test_assert(r != NULL);
    test_str(r, "");

    ecs_entity_t tag = e + (1ull << 32);
    test_assert(ecs_is_alive(world, tag));
    test_assert(ecs_has_id(world, dst, tag));

    ecs_fini(world);
}

void DeserializeFromJson_entity_skip_component_wo_reflection(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    const char *r = ecs_entity_from_json(world, e,
        "{\"components\":{\"Position\":5, \"Velocity\":[1, {\"a\":\"b\"}]}}",
        NULL);
    test_assert(r != NULL);
    test_str(r, "");
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_has(world, e, Velocity));

    int32_t i, depth = 200000;
    char *json = ecs_os_malloc(depth * 2 + 64);
    char *p = json + sprintf(json, "{\"components\":{\"Position\":");
    for (i = 0; i < depth; i ++) *(p ++) = '[';
    for (i = 0; i < depth; i ++) *(p ++) = ']';
    sprintf(p, "}}");

    test_assert(ecs_entity_from_json(world, e, json, NULL) == NULL);
    ecs_os_free(json);

    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"Position\":[[1]}}}", NULL) == NULL);
    ecs_fini(world);
}

void DeserializeFromJson_entity_tag_w_invalid_id_bits(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"tags\":[\"#72057594037932936\"]}", NULL) == NULL);
    test_assert(ecs_entity_from_json(world, e,
        "{\"tags\":[\"#99999999999999999999999\"]}", NULL) == NULL);
    test_assert(ecs_entity_from_json(world, 0,
        "{\"id\":1000, \"version\":16777216, \"tags\":[]}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_w_24_bit_version(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t e = ecs_new(world) | (70000ull << 32);
    ecs_set_version(world, e);

    char json[128];
    ecs_os_snprintf(json, 128,
        "{\"id\":%u, \"version\":70000, \"tags\":[\"Tag\"]}", (uint32_t)e);

    test_assert(ecs_entity_from_json(world, 0, json, NULL) != NULL);
    test_assert(ecs_has(world, e, Tag));

    ecs_fini(world);
}

void DeserializeFromJson_struct_malformed_json(void) {
    typedef struct {
        int32_t x;
        int32_t y;
        uint64_t big;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct_init(world, &(ecs_struct_desc_t){
        .entity = ecs_entity(world, {.name = "T"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"big", ecs_id(ecs_u64_t)}
        }
    });

    T value = {0};
    const char *r = ecs_ptr_from_json(world, t, &value,
        "{\"big\":18446744073709551615}", NULL);
    test_assert(r != NULL);
    test_assert(value.big == UINT64_MAX);

    ecs_log_set_level(-4);
    test_assert(ecs_ptr_from_json(world, t, &value,
        "{\"x\":1 \"y\":2}", NULL) == NULL);
    test_assert(ecs_ptr_from_json(world, t, &value,
        "{\"x\":1, \"y\":2,}", NULL) == NULL);
    test_assert(ecs_ptr_from_json(world, t, &value,
        "{\"x\":-}", NULL) == NULL);
    test_assert(ecs_ptr_from_json(world, t, &value,
        "{\"big\":99999999999999999999}", NULL) == NULL);

    ecs_fini(world);
}

static char *deser_last_error;

static void deser_log_capture(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)file;
    (void)line;
    if (level == -3 && !deser_last_error) {
        deser_last_error = ecs_os_strdup(msg);
    }
}

void DeserializeFromJson_error_position_in_desc_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    const char *doc = "{}\n{\"tags\": 5}";
    ecs_from_json_desc_t desc = { .name = "doc", .expr = doc };

    ecs_os_api_log_t prev_log = ecs_os_api.log_;
    ecs_os_api.log_ = deser_log_capture;
    const char *r = ecs_entity_from_json(world, e, &doc[3], &desc);
    ecs_os_api.log_ = prev_log;

    test_assert(r == NULL);
    test_assert(deser_last_error != NULL);
    test_assert(!ecs_os_strncmp(deser_last_error, "2: ", 3));
    ecs_os_free(deser_last_error);

    ecs_fini(world);
}

void DeserializeFromJson_entity_pair_isa_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_log_set_level(-4);
    const char *ptr = ecs_entity_from_json(world, e,
        "{\"pairs\": {\"flecs.core.IsA\": \"e\"}}", NULL);
    test_assert(ptr == NULL);

    test_assert(!ecs_has_pair(world, e, EcsIsA, e));

    ecs_fini(world);
}

void DeserializeFromJson_entity_pair_isa_indirect_cycle(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_pair(world, b, EcsIsA, a);

    ecs_log_set_level(-4);
    const char *ptr = ecs_entity_from_json(world, a,
        "{\"pairs\": {\"flecs.core.IsA\": \"b\"}}", NULL);
    test_assert(ptr == NULL);

    test_assert(!ecs_has_pair(world, a, EcsIsA, b));

    ecs_fini(world);
}

void DeserializeFromJson_entity_component_isa_self(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_log_set_level(-4);
    const char *ptr = ecs_entity_from_json(world, e,
        "{\"components\": {\"(flecs.core.IsA,e)\": null}}", NULL);
    test_assert(ptr == NULL);

    test_assert(!ecs_has_pair(world, e, EcsIsA, e));

    ecs_fini(world);
}

void DeserializeFromJson_entity_rename_builtin(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, EcsPrefab,
        "{\"name\":\"Foo\"}", NULL);
    test_assert(result == NULL);
    test_str(ecs_get_name(world, EcsPrefab), "Prefab");

    ecs_fini(world);
}

void DeserializeFromJson_entity_remove_ordered_children_w_parent_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_new_w_id(world, EcsOrderedChildren);
    ecs_entity_t child = ecs_new(world);
    ecs_set(world, child, EcsParent, { parent });

    ecs_log_set_level(-4);
    const char *result = ecs_entity_from_json(world, parent,
        "{\"components\":{}}", NULL);
    test_assert(result == NULL);
    test_assert(ecs_has_id(world, parent, EcsOrderedChildren));
    test_assert(ecs_get_parent(world, child) == parent);

    ecs_fini(world);
}

void DeserializeFromJson_world_map_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "Lookup" }),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_f32_t)
    });
    test_assert(t != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_world_t *world2 = ecs_init();
    test_assert(ecs_world_from_json(world2, json, NULL) != NULL);
    test_assert(ecs_lookup(world2, "Lookup") != 0);

    ecs_os_free(json);
    ecs_fini(world2);
    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_struct_member_type_not_a_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t seg = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Seg" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });
    test_assert(seg != 0);

    ecs_entity_t seg_vec = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "SegVec" }),
        .type = seg
    });
    test_assert(seg_vec != 0);

    ecs_entity_t path = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Path" }),
        .members = {
            { "segments", seg_vec }
        }
    });
    test_assert(path != 0);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    ecs_world_t *world2 = ecs_init();
    test_assert(ecs_world_from_json(world2, json, NULL) != NULL);
    test_assert(ecs_lookup(world2, "Path") != 0);

    ecs_os_free(json);
    ecs_fini(world2);
    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_enum_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t room = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Room" }),
        .constants = {
            { .name = "Bridge" }, { .name = "Reactor" }
        }
    });
    test_assert(room != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    int32_t v = 1;
    ecs_set_id(world, e, room, sizeof(int32_t), &v);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);

    test_assert(ecs_world_from_json(world, json, NULL) != NULL);

    const int32_t *ptr = ecs_get_id(world, e, room);
    test_assert(ptr != NULL);
    test_assert(*ptr == 1);

    ecs_os_free(json);
    ecs_fini(world);
}

void DeserializeFromJson_entity_tag_path_many_empty_elems(void) {
    ecs_world_t *world = ecs_init();

    char json[512];
    char *ptr = json;
    ptr += sprintf(ptr, "{\"name\":\"e\", \"tags\":[\"a");
    for (int i = 0; i < 200; i ++) *ptr++ = '.';
    sprintf(ptr, "b\"]}");

    ecs_entity_t e = ecs_new(world);
    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e, json, NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_component_change_layout_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "NoMeta" }),
        .type = { .size = 4, .alignment = 4 }
    });
    test_assert(c != 0);
    ecs_add_id(world, ecs_new(world), c);

    ecs_log_set_level(-4);
    test_assert(ecs_world_from_json(world,
        "{\"results\":[{\"name\":\"NoMeta\",\"components\":{"
        "\"flecs.core.Component\":{\"size\":4, \"alignment\":2}}}]}", NULL) == NULL);

    const EcsComponent *ptr = ecs_get(world, c, EcsComponent);
    test_assert(ptr != NULL);
    test_int(ptr->size, 4);
    test_int(ptr->alignment, 4);

    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_type_kind_wo_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "NoMeta" }),
        .type = { .size = 4, .alignment = 4 }
    });
    test_assert(c != 0);

    ecs_log_set_level(-4);
    test_assert(ecs_world_from_json(world,
        "{\"results\":[{\"name\":\"NoMeta\",\"components\":{"
        "\"flecs.meta.type\":{\"kind\":\"StructType\"}}}]}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_component_invalid_size_alignment(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":4}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_pair_target_unparsable(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"(F,@*)\":{}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_vector_type_kind_w_rejected_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":16, \"alignment\":8}, "
        "\"flecs.meta.vector\":{\"foo\":\"flecs.meta.i32\"}, "
        "\"flecs.meta.type\":{\"kind\":\"VectorType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_ondelete_invalid_target_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_id(world, ecs_new(world), tag);
    ecs_entity(world, { .name = "Foo" });

    ecs_log_set_level(-4);
    test_assert(ecs_world_from_json(world,
        "{\"results\":[{\"name\":\"Tag\",\"pairs\":{\"flecs.core.OnDelete\":\"Foo\"}}]}", NULL) == NULL);
    test_assert(!ecs_has_pair(world, tag, EcsOnDelete, EcsWildcard));

    ecs_fini(world);
}

void DeserializeFromJson_entity_struct_type_kind_w_rejected_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "S" });

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":8, \"alignment\":4}, "
        "\"flecs.meta.struct\":{\"members\":[{\"name\":\"x\", \"type\":\"S\"}]}, "
        "\"flecs.meta.type\":{\"kind\":\"StructType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_vector_type_kind_w_unparsable_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":16, \"alignment\":8}, "
        "\"flecs.meta.vector\":{\"foo\":}, "
        "\"flecs.meta.type\":{\"kind\":\"VectorType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_vector_type_kind_w_partially_parsed_kind_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":16, \"alignment\":8}, "
        "\"flecs.meta.vector\":{\"y\"\"e.i2\"}, "
        "\"flecs.meta.type\":{\"kind\":\"VectorType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_enum_on_tag_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_id(world, ecs_new(world), tag);

    ecs_log_set_level(-4);
    test_assert(ecs_world_from_json(world,
        "{\"results\":[{\"name\":\"Tag\",\"components\":{\"flecs.meta.enum\":{}}}]}", NULL) == NULL);
    test_assert(!ecs_has_id(world, tag, EcsExclusive));

    ecs_fini(world);
}

void DeserializeFromJson_entity_struct_type_kind_w_member_wo_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":8, \"alignment\":8}, "
        "\"flecs.meta.struct\":{\"members\":[{\"name\":\"x\"}]}, "
        "\"flecs.meta.type\":{\"kind\":\"StructType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_enum_underlying_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.meta.enum\":{222}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_restore_keeps_component_of_vector_element_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    test_assert(ecs_id(Position) != 0);

    ecs_entity_t v = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "PositionVec" }),
        .type = ecs_id(Position)
    });
    test_assert(v != 0);

    ecs_log_set_level(-4);
    ecs_world_from_json(world,
        "{\"results\":[{\"name\":\"Position\", \"components\":{"
            "\"flecs.meta.struct\":{\"members\":["
                "{\"name\":\"x\", \"type\":\"flecs.meta.f32\"}, "
                "{\"name\":\"y\", \"type\":\"flecs.meta.f32\"}]}, "
            "\"flecs.meta.TypeSerializer\":null}}]}", NULL);

    char *json = ecs_world_to_json(world, NULL);
    test_assert(json != NULL);
    test_assert(ecs_world_from_json(world, json, NULL) != NULL);
    ecs_os_free(json);

    test_assert(ecs_has(world, ecs_id(Position), EcsComponent));

    ecs_fini(world);
}

void DeserializeFromJson_world_from_json_struct_on_component_in_use(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "NoMeta" }),
        .type = { .size = 4, .alignment = 4 }
    });

    ecs_entity_t e = ecs_new(world);
    int32_t v = 10;
    ecs_set_id(world, e, c, sizeof(int32_t), &v);

    test_assert(ecs_world_from_json(world,
        "{\"results\":[{\"name\":\"NoMeta\", \"components\":{"
            "\"flecs.core.Component\":{\"size\":4, \"alignment\":4}, "
            "\"flecs.meta.struct\":{\"members\":["
                "{\"name\":\"value\", \"type\":\"flecs.meta.i32\"}]}, "
            "\"flecs.meta.TypeSerializer\":null, "
            "\"flecs.meta.type\":{\"kind\":\"StructType\"}}}]}", NULL) != NULL);

    char *json = ecs_ptr_to_json(world, c, ecs_get_id(world, e, c));
    test_str(json, "{\"value\":10}");
    ecs_os_free(json);

    ecs_fini(world);
}

void DeserializeFromJson_entity_struct_type_kind_w_nested_struct_w_member_of_own_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t s = ecs_component(world, {
        .entity = ecs_entity(world, { .name = "S" }),
        .type = { .size = 8, .alignment = 4 }
    });
    ecs_entity_t t = ecs_entity(world, { .name = "T" });

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, t,
        "{\"name\":\"T\", \"components\":{\"flecs.core.Component\":{\"size\":8, \"alignment\":4}, "
        "\"flecs.meta.struct\":{\"members\":[{\"name\":\"x\", \"type\":\"S\"}]}, "
        "\"flecs.meta.type\":{\"kind\":\"StructType\"}}}", NULL) != NULL);
    test_assert(ecs_lookup(world, "T") == t);

    test_assert(ecs_entity_from_json(world, s,
        "{\"components\":{\"flecs.core.Component\":{\"size\":8, \"alignment\":4}, "
        "\"flecs.meta.struct\":{\"members\":[{\"name\":\"x\", \"type\":\"T\"}]}, "
        "\"flecs.meta.type\":{\"kind\":\"StructType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_struct_member_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    test_assert(!ecs_is_alive(world, 8400));

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.meta.struct\":{\"members\":["
            "{\"name\":\"x\", \"type\":8400}]}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_opaque_as_type_not_alive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);
    test_assert(!ecs_is_alive(world, 8400));

    ecs_log_set_level(-4);
    ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.meta.opaque\":{\"as_type\":8400}}}", NULL);
    ecs_log_set_level(-1);

    test_assert(!ecs_has(world, e, EcsType));

    ecs_fini(world);
}

static void DeserializeFromJson_Position_on_replace(ecs_iter_t *it) {
    (void)it;
}

void DeserializeFromJson_entity_component_w_on_replace_hook(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_i32_t) },
            { "y", ecs_id(ecs_i32_t) }
        }
    });

    ecs_set_hooks(world, Position, {
        .on_replace = DeserializeFromJson_Position_on_replace
    });

    ecs_entity_t e = ecs_new(world);

    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"Position\":{\"x\":10, \"y\":20}}}", NULL) != NULL);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void DeserializeFromJson_entity_vector_type_kind_w_invalid_element_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_new(world);

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Component\":{\"size\":16, \"alignment\":8}, "
        "\"flecs.meta.vector\":{\"type\":\"flecs.nope\"}, "
        "\"flecs.meta.type\":{\"kind\":\"VectorType\"}}}", NULL) == NULL);

    ecs_fini(world);
}

void DeserializeFromJson_entity_parent_component_self(void) {
    test_quarantine("22 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Parent\":{\"value\":\"e\"}}}", NULL) == NULL);
    test_assert(!ecs_has(world, e, EcsParent));

    ecs_fini(world);
}

void DeserializeFromJson_entity_parent_component_child(void) {
    test_quarantine("22 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {e}));
    ecs_set_name(world, child, "child");

    ecs_log_set_level(-4);
    test_assert(ecs_entity_from_json(world, e,
        "{\"components\":{\"flecs.core.Parent\":{\"value\":\"e.child\"}}}", NULL) == NULL);
    test_assert(!ecs_has(world, e, EcsParent));

    ecs_fini(world);
}

void DeserializeFromJson_struct_w_shorter_vector(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_vec_t v;
    } T;

    ecs_entity_t ints = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "T" }),
        .members = {{ .name = "v", .type = ints }}
    });

    T value = {0};
    test_assert(ecs_ptr_from_json(
        world, t, &value, "{\"v\":[1, 2, 3]}", NULL) != NULL);
    test_int(ecs_vec_count(&value.v), 3);

    test_assert(ecs_ptr_from_json(
        world, t, &value, "{\"v\":[7]}", NULL) != NULL);
    test_int(ecs_vec_count(&value.v), 1);
    test_int(ecs_vec_get_t(&value.v, ecs_i32_t, 0)[0], 7);

    test_assert(ecs_ptr_from_json(
        world, t, &value, "{\"v\":[]}", NULL) != NULL);
    test_int(ecs_vec_count(&value.v), 0);

    ecs_vec_fini_t(NULL, &value.v, ecs_i32_t);
    ecs_fini(world);
}
