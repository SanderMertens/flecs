#include <cpp.h>

ECS_STRUCT(EcsStructMacroPosition, {
    float x;
    float y;
});

ECS_STRUCT(EcsStructMacroLine, {
    EcsStructMacroPosition start;
    EcsStructMacroPosition stop;
});

ECS_ENUM(EcsEnumMacroColor, {
    EcsEnumMacroRed,
    EcsEnumMacroGreen,
    EcsEnumMacroBlue
});

ECS_BITMASK(EcsBitmaskMacroFlags, {
    EcsBitmaskMacroA = 1,
    EcsBitmaskMacroB = 2,
    EcsBitmaskMacroC = 4
});

flecs::opaque<std::string> std_string_support(flecs::world&) {
    flecs::opaque<std::string> ts;

    // Let reflection framework know what kind of type this is
    ts.as_type(flecs::String);

    // Forward std::string value to (JSON/...) serializer
    ts.serialize([](const flecs::serializer *s, const std::string *data) {
        const char *value = data->c_str();
        return s->value(flecs::String, &value);
    });

    // Serialize string into std::string
    ts.assign_string([](std::string *data, const char *value) {
        *data = value;
    });

    return ts;
}

template <typename T> 
flecs::opaque<std::vector<T>, T> std_vector_support(flecs::world& world) {
    flecs::opaque<std::vector<T>, T> ts;

    // Let reflection framework know what kind of type this is
    ts.as_type(world.vector<T>());

    // Forward elements of std::vector value to (JSON/...) serializer
    ts.serialize([](const flecs::serializer *s, const std::vector<T> *data) {
        for (const auto& el : *data) {
            s->value(el);
        }
        return 0;
    });

    // Enable direct access to vector elements
    ts.serialize_element([](const flecs::serializer *s, const std::vector<T> *data,
        size_t element) -> int {
            if (element >= data->size()) {
                return 1;
            }
            return s->value((*data)[element]);
        });

    // Return vector count
    ts.count([](const std::vector<T> *data) {
        return data->size();
    });

    // Ensure element exists, return
    ts.ensure_element([](std::vector<T> *data, size_t elem) {
        if (data->size() <= elem) {
            data->resize(elem + 1);
        }

        return &data->data()[elem];
    });

    // Resize contents of vector
    ts.resize([](std::vector<T> *data, size_t size) {
        data->resize(size);
    });

    return ts;
}

template <typename T>
flecs::opaque<std::optional<T>, T>
std_optional_support(flecs::world &world) {
  return flecs::opaque<std::optional<T>, T>()
    .as_type(world.vector<T>())
    .serialize(
      [](const flecs::serializer *s, const std::optional<T> *data) {
        if (*data) {
          s->value(**data);
        }
        return 0;
      })
    .count([](const std::optional<T> *data) -> size_t {
      return *data ? 1 : 0;
    })
    .resize([](std::optional<T> *data, size_t size) {
      switch (size) {
      case 0:
        *data = std::nullopt;
        break;
      case 1:
        if(!data->has_value()) {
          *data = T();
        }
        break;
      default:
        assert(false);
      }
    })
    .ensure_element(
      [](std::optional<T> *data, size_t) {
          if(!data->has_value()) {
            *data = T();
          }
          return &data->value();
        });
}

void Meta_struct(void) {
    flecs::world ecs;

    struct Test {
        int32_t a;
        float b;
    };

    auto c = ecs.component<Test>()
        .member<int32_t>("a")
        .member<float>("b");    
    test_assert(c != 0);

    test_assert(ecs_struct_get_member(ecs, c, "a") != NULL);
    test_uint(ecs_struct_get_member(ecs, c, "a")->type, flecs::I32);

    test_assert(ecs_struct_get_member(ecs, c, "b") != NULL);
    test_uint(ecs_struct_get_member(ecs, c, "b")->type, flecs::F32);
}

void Meta_nested_struct(void) {
    flecs::world ecs;

    struct Test {
        int32_t x;
    };

    struct Nested {
        Test a;
    };

    auto t = ecs.component<Test>()
        .member<int32_t>("x");

    auto n = ecs.component<Nested>()
        .member(t, "a");
    test_assert(n != 0);
    
    test_assert(ecs_struct_get_member(ecs, n, "a") != NULL);
    test_uint(ecs_struct_get_member(ecs, n, "a")->type, t);
}

void Meta_struct_w_portable_type(void) {
    flecs::world ecs;

    struct Test {
        uintptr_t a;
        uintptr_t b;
        flecs::entity_t c;
        flecs::entity_t d;
    };

    auto t = ecs.component<Test>()
        .member<uintptr_t>("a")
        .member(flecs::Uptr, "b")
        .member<flecs::entity_t>("c")
        .member(flecs::Entity, "d");
    test_assert(t != 0);

    test_assert(ecs_struct_get_member(ecs, t, "a") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "a")->type, ecs.component<uintptr_t>());

    test_assert(ecs_struct_get_member(ecs, t, "b") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "b")->type, flecs::Uptr);

    test_assert(ecs_struct_get_member(ecs, t, "c") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "c")->type, flecs::U64);

    test_assert(ecs_struct_get_member(ecs, t, "d") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "d")->type, flecs::Entity);
}

void Meta_units(void) {
    struct Test {
        int32_t meters;
        int32_t custom_unit;
    };

    flecs::world ecs;

    ecs.import<flecs::units>();

    auto custom_unit = ecs.entity("some_unit").unit("u");
    test_assert(custom_unit != 0);
    test_str(custom_unit.name(), "some_unit");

    const flecs::Unit *unit = custom_unit.try_get<flecs::Unit>();
    test_assert(unit != nullptr);
    test_str(unit->symbol, "u");

    auto t = ecs.component<Test>()
        .member<int32_t, flecs::units::length::Meters>("meters")
        .member<int32_t>(custom_unit, "custom_unit");
    test_assert(t != 0);

    test_assert(ecs_struct_get_member(ecs, t, "meters") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "meters")->type, flecs::I32);
    test_uint(ecs_struct_get_member(ecs, t, "meters")->unit, ecs.id<flecs::units::length::Meters>());

    test_assert(ecs_struct_get_member(ecs, t, "custom_unit") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "custom_unit")->type, flecs::I32);
    test_uint(ecs_struct_get_member(ecs, t, "custom_unit")->unit, custom_unit);
}

void Meta_unit_w_quantity(void) {
    struct Test {
        int32_t m_1;
        int32_t m_2;
    };

    flecs::world ecs;

    ecs.import<flecs::units>();

    auto custom_quantity = ecs.entity().quantity();
    auto unit_1 = ecs.entity().unit("u1").quantity(custom_quantity);
    auto unit_2 = ecs.entity().unit("u2").quantity<flecs::units::Length>();

    test_assert(unit_1.has(flecs::Quantity, custom_quantity));
    test_assert(unit_2.has(flecs::Quantity, ecs.id<flecs::units::Length>()));

    auto t = ecs.component<Test>()
        .member<int32_t>(unit_1, "m_1")
        .member<int32_t>(unit_2, "m_2");
    test_assert(t != 0);

    test_assert(ecs_struct_get_member(ecs, t, "m_1") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "m_1")->type, flecs::I32);
    test_uint(ecs_struct_get_member(ecs, t, "m_1")->unit, unit_1);

    test_assert(ecs_struct_get_member(ecs, t, "m_2") != nullptr);
    test_uint(ecs_struct_get_member(ecs, t, "m_2")->type, flecs::I32);
    test_uint(ecs_struct_get_member(ecs, t, "m_2")->unit, unit_2);
}

void Meta_unit_w_prefix(void) {
    struct Test {
        int32_t m_1;
        int32_t m_2;
    };

    flecs::world ecs;

    ecs.import<flecs::units>();

    auto prefix = ecs.entity().unit_prefix("p", 100, 1);
    
    auto unit_1 = ecs.entity().unit("U1");
    const flecs::Unit *unit = unit_1.try_get<flecs::Unit>();
    test_assert(unit != nullptr);
    test_str(unit->symbol, "U1");

    auto unit_2 = ecs.entity().unit(prefix, unit_1);
    unit = unit_2.try_get<flecs::Unit>();
    test_assert(unit != nullptr);
    test_str(unit->symbol, "pU1");
}

void Meta_unit_w_over(void) {
    struct Test {
        int32_t m_1;
        int32_t m_2;
    };

    flecs::world ecs;

    ecs.import<flecs::units>();

    auto prefix = ecs.entity().unit_prefix("p", 100, 1);
    
    auto unit_0 = ecs.entity().unit("U0");
    const flecs::Unit *unit = unit_0.try_get<flecs::Unit>();
    test_assert(unit != nullptr);
    test_str(unit->symbol, "U0");

    auto unit_1 = ecs.entity().unit("U1");
    unit = unit_1.try_get<flecs::Unit>();
    test_assert(unit != nullptr);
    test_str(unit->symbol, "U1");

    auto unit_2 = ecs.entity().unit(prefix, unit_1, unit_0);
    unit = unit_2.try_get<flecs::Unit>();
    test_assert(unit != nullptr);
    test_str(unit->symbol, "pU1/U0");
}

void Meta_partial_struct(void) {
    flecs::world ecs;

    auto c = ecs.component<Position>()
        .member<float>("x");
    test_assert(c != 0);

    const flecs::Component *ptr = c.try_get<flecs::Component>();
    test_int(ptr->size, 8);
    test_int(ptr->alignment, 4);
    
    test_assert(ecs_struct_get_member(ecs, c, "x") != nullptr);
    test_uint(ecs_struct_get_member(ecs, c, "x")->type, flecs::F32);
    test_uint(ecs_struct_get_member(ecs, c, "x")->offset, 0);
}

void Meta_partial_struct_custom_offset(void) {
    flecs::world ecs;

    auto c = ecs.component<Position>()
        .member<float>("y", 1, offsetof(Position, y));
    test_assert(c != 0);

    const flecs::Component *ptr = c.try_get<flecs::Component>();
    test_int(ptr->size, 8);
    test_int(ptr->alignment, 4);
    
    test_assert(ecs_struct_get_member(ecs, c, "y") != nullptr);
    test_uint(ecs_struct_get_member(ecs, c, "y")->type, flecs::F32);
    test_uint(ecs_struct_get_member(ecs, c, "y")->offset, 4);
}

struct Toppings : flecs::bitmask {
    static constexpr uint32_t Bacon = 0x1;
    static constexpr uint32_t Lettuce = 0x2;
    static constexpr uint32_t Tomato = 0x4;
};

struct Sandwich {
    uint32_t toppings;
};

void Meta_bitmask(void) {
    flecs::world ecs;

    // Register components with reflection data
    ecs.component<Toppings>()
        .bit("Bacon", Toppings::Bacon)
        .bit("Lettuce", Toppings::Lettuce)
        .bit("Tomato", Toppings::Tomato);

    ecs.component<Sandwich>()
        .member<Toppings>("toppings");

    // Create entity with Sandwich as usual
    auto e = ecs.entity()
        .set<Sandwich>({Toppings::Bacon | Toppings::Lettuce});

    // Convert Sandwidth component to flecs expression string
    const Sandwich *ptr = e.try_get<Sandwich>();
    test_str(ecs.to_expr(ptr).c_str(), "{toppings: Lettuce|Bacon}");
}

struct AccessBits : flecs::bitmask {
    static constexpr uint32_t None = 0;
    static constexpr uint32_t Read = 0x1;
    static constexpr uint32_t Write = 0x2;
};

struct AccessLevel {
    uint32_t bits;
};

void Meta_bitmask_w_zero_constant(void) {
    flecs::world ecs;

    ecs.component<AccessBits>()
        .bit("None", AccessBits::None)
        .bit("Read", AccessBits::Read)
        .bit("Write", AccessBits::Write);

    ecs.component<AccessLevel>()
        .member<AccessBits>("bits");

    auto e = ecs.entity()
        .set<AccessLevel>({AccessBits::Read | AccessBits::Write});

    const AccessLevel *ptr = e.try_get<AccessLevel>();
    std::string expr(ecs.to_expr(ptr).c_str());

    // None has value 0 and must not match every value
    test_assert(expr.find("None") == std::string::npos);
    test_assert(expr.find("Read") != std::string::npos);
    test_assert(expr.find("Write") != std::string::npos);

    e.set<AccessLevel>({0});
    test_str(ecs.to_expr(ptr).c_str(), "{bits: 0}");
}

struct Int {
    int32_t v;
};

struct TVector {
    std::vector<int> v;
};

struct TString {
    std::string v;
};

struct TVectorString {
    std::vector<int> v;
    std::string s;
};

struct TStringVector {
    std::string s;
    std::vector<int> v;
};

struct TStringString {
    std::string s1;
    std::string s2;
};

struct TVectorVector {
    std::vector<int> v1;
    std::vector<int> v2;
};

struct TVectorVectorString {
    std::vector<int> v1;
    std::vector<int> v2;
    std::string s;
};

struct TVectorStringVector {
    std::vector<int> v1;
    std::string s;
    std::vector<int> v2;
};

static int Int_serialize(const flecs::serializer *s, const Int *data) {
    return s->value(data->v);
}

static int String_serialize(const flecs::serializer *s, const std::string *data) {
    const char *str = data->c_str();
    return s->value(flecs::String, &str);
}

template <typename Elem>
int Vector_serialize(const flecs::serializer *ser, const std::vector<Elem> *data) {
    for (const auto& el : *data) {
        if (ser->value(el)) {
            return -1;
        }
    }

    return 0;
}

void Meta_custom_i32_to_json(void) {
    flecs::world ecs;

    ecs.component<Int>().opaque(flecs::I32)
        .serialize(Int_serialize);

    Int v = {10};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "10");
}

void Meta_custom_std_string_to_json(void) {
    flecs::world ecs;

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    std::string v = {"Hello World"};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "\"Hello World\"");
}

void Meta_custom_std_vector_i32_to_json(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    std::vector<int> v = {1, 2, 3};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "[1, 2, 3]");
}

void Meta_custom_std_vector_std_string_to_json(void) {
    flecs::world ecs;

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<std::vector<std::string>>().opaque(ecs.vector(flecs::String))
        .serialize(Vector_serialize<std::string>);

    std::vector<std::string> v = {"hello", "world", "foo"};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "[\"hello\", \"world\", \"foo\"]");
}

void Meta_type_w_std_vector(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<TVector>()
        .member<std::vector<int>>("v");

    TVector v = {{1, 2, 3}};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"v\":[1, 2, 3]}");
}

void Meta_type_w_std_string(void) {
    flecs::world ecs;

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TString>()
        .member<std::string>("v");

    TString v = {"hello world"};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"v\":\"hello world\"}");
}

void Meta_type_w_std_vector_std_string(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TVectorString>()
        .member<std::vector<int>>("v")
        .member<std::string>("s");

    TVectorString v = {{1, 2, 3}, "hello world"};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"v\":[1, 2, 3], \"s\":\"hello world\"}");
}

void Meta_type_w_std_string_std_vector(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TStringVector>()
        .member<std::string>("s")
        .member<std::vector<int>>("v");

    TStringVector v = {"hello world", {1, 2, 3}};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"s\":\"hello world\", \"v\":[1, 2, 3]}");
}

void Meta_type_w_std_string_std_string(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TStringString>()
        .member<std::string>("s1")
        .member<std::string>("s2");

    TStringString v = {"hello world", "foo bar"};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"s1\":\"hello world\", \"s2\":\"foo bar\"}");
}

void Meta_type_w_std_vector_std_vector(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TVectorVector>()
        .member<std::vector<int>>("v1")
        .member<std::vector<int>>("v2");

    TVectorVector v = {{1, 2, 3}, {4, 5, 6}};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"v1\":[1, 2, 3], \"v2\":[4, 5, 6]}");
}

void Meta_type_w_std_vector_std_string_std_vector(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TVectorStringVector>()
        .member<std::vector<int>>("v1")
        .member<std::string>("s")
        .member<std::vector<int>>("v2");

    TVectorStringVector v = {{1, 2, 3}, "hello world", {4, 5, 6}};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"v1\":[1, 2, 3], \"s\":\"hello world\", \"v2\":[4, 5, 6]}");
}

void Meta_type_w_std_vector_std_vector_std_string(void) {
    flecs::world ecs;

    ecs.component<std::vector<int>>().opaque(ecs.vector<int>())
        .serialize(Vector_serialize<int>);

    ecs.component<std::string>().opaque(flecs::String)
        .serialize(String_serialize);

    ecs.component<TVectorVectorString>()
        .member<std::vector<int>>("v1")
        .member<std::vector<int>>("v2")
        .member<std::string>("s");

    TVectorVectorString v = {{1, 2, 3}, {4, 5, 6}, "hello world"};
    flecs::string json = ecs.to_json(&v);
    test_str(json, "{\"v1\":[1, 2, 3], \"v2\":[4, 5, 6], \"s\":\"hello world\"}");
}

void Meta_primitive_type(void) {
    flecs::world ecs;

    flecs::entity t = ecs.primitive(flecs::meta::I32);
    test_assert(t != 0);

    test_assert(t.has<flecs::Component>());
    test_assert(t.has<flecs::Type>());
    test_assert(t.has<flecs::Primitive>());

    const flecs::Component *c = t.try_get<flecs::Component>();
    test_assert(c != nullptr);
    test_int(c->size, 4);
    test_int(c->alignment, 4);

    const flecs::Type *mt = t.try_get<flecs::Type>();
    test_assert(mt != nullptr);
    test_assert(mt->kind == flecs::meta::PrimitiveType);

    const flecs::Primitive *pt = t.try_get<flecs::Primitive>();
    test_assert(pt != nullptr);
    test_assert(pt->kind == flecs::meta::I32);
}

void Meta_array_type(void) {
    flecs::world ecs;

    flecs::entity t = ecs.array(flecs::I32, 3);
    test_assert(t != 0);

    test_assert(t.has<flecs::Component>());
    test_assert(t.has<flecs::Type>());
    test_assert(t.has<flecs::Array>());

    const flecs::Component *c = t.try_get<flecs::Component>();
    test_assert(c != nullptr);
    test_int(c->size, 3 * 4);
    test_int(c->alignment, 4);

    const flecs::Type *mt = t.try_get<flecs::Type>();
    test_assert(mt != nullptr);
    test_assert(mt->kind == flecs::meta::ArrayType);

    const flecs::Array *at = t.try_get<flecs::Array>();
    test_assert(at != nullptr);
    test_assert(at->type == ecs.id<int32_t>());
    test_int(at->count, 3);
}

void Meta_vector_type(void) {
    flecs::world ecs;

    flecs::entity t = ecs.vector(flecs::I32);
    test_assert(t != 0);

    test_assert(t.has<flecs::Component>());
    test_assert(t.has<flecs::Type>());
    test_assert(t.has<flecs::Vector>());

    const flecs::Component *c = t.try_get<flecs::Component>();
    test_assert(c != nullptr);
    test_int(c->size, ECS_SIZEOF(ecs_vec_t));
    test_int(c->alignment, ECS_SIZEOF(void*));

    const flecs::Type *mt = t.try_get<flecs::Type>();
    test_assert(mt != nullptr);
    test_assert(mt->kind == flecs::meta::VectorType);

    const flecs::Vector *vt = t.try_get<flecs::Vector>();
    test_assert(vt != nullptr);
    test_assert(vt->type == ecs.id<int32_t>());
}

void Meta_i32_from_json(void) {
    flecs::world ecs;

    int32_t v = 0;
    const char *r = ecs.from_json(&v, "10");
    test_str(r, "");
    test_int(v, 10);
}

void Meta_struct_from_json(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    Position v = {};
    const char *r = ecs.from_json(&v, "{\"x\":10, \"y\":20}");
    test_str(r, "");
    test_int(v.x, 10);
    test_int(v.y, 20);
}

void Meta_void_from_json(void) {
    flecs::world ecs;

    flecs::entity pos = ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    Position v = {};
    void *ptr = &v;
    const char *r = ecs.from_json(pos, ptr, "{\"x\":10, \"y\":20}");
    test_str(r, "");
    test_int(v.x, 10);
    test_int(v.y, 20);
}

void Meta_entity_from_json_empty(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity();

    const char *r = e.from_json("{}");
    test_str(r, "");
}

void Meta_entity_from_json_w_path(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity();

    const char *r = e.from_json("{\"name\":\"ent\"}");
    test_str(r, "");

    test_assert(e != 0);
    test_str(e.name(), "ent");
}

void Meta_entity_from_json_w_ids(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity();

    const char *r = e.from_json("{\"name\":\"ent\", \"tags\":[\"Position\"]}");
    test_str(r, "");

    test_assert(e != 0);
    test_str(e.name(), "ent");
    test_assert(e.has<Position>());
}

void Meta_entity_from_json_w_values(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity();

    const char *r = e.from_json("{\"name\":\"ent\", \"components\":{\"Position\": {\"x\":10, \"y\":20}}}");
    test_str(r, "");

    test_assert(e != 0);
    test_str(e.name(), "ent");
    test_assert(e.has<Position>());

    const Position *p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_set_type_json(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity()
        .set_json<Position>("{\"x\":10, \"y\":20}");

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_set_pair_R_T_json(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity()
        .set_json<Position, Tag>("{\"x\":10, \"y\":20}");

    const Position *p = e.try_get<Position, Tag>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_set_pair_R_t_json(void) {
    flecs::world ecs;

    ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity tgt = ecs.entity();

    flecs::entity e = ecs.entity()
        .set_json<Position>(tgt, "{\"x\":10, \"y\":20}");

    const Position *p = e.try_get<Position>(tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_set_pair_r_T_json(void) {
    flecs::world ecs;

    flecs::entity pos = ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity()
        .set_json_second<Tag>(pos, "{\"x\":10, \"y\":20}");

    const Position *p = e.try_get<Position, Tag>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_set_pair_r_t_json(void) {
    flecs::world ecs;

    flecs::entity pos = ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity tgt = ecs.entity();

    flecs::entity e = ecs.entity()
        .set_json(pos, tgt, "{\"x\":10, \"y\":20}");

    const Position *p = e.try_get<Position>(tgt);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_set_id_json(void) {
    flecs::world ecs;

    flecs::entity pos = ecs.component<Position>()
        .member<float>("x")
        .member<float>("y");

    flecs::entity e = ecs.entity()
        .set_json(pos, "{\"x\":10, \"y\":20}");

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Meta_ser_deser_std_string(void) {
    flecs::world world;

    world.component<std::string>()
        .opaque(std_string_support);

    std::string v = "hello world";
    test_str(world.to_json(&v).c_str(), "\"hello world\"");

    world.from_json(&v, "\"foo bar\"");
    test_str(world.to_json(&v).c_str(), "\"foo bar\"");
}

void Meta_ser_deser_std_vector_int(void) {
    flecs::world world;

    world.component<std::vector<int>>()
        .opaque(std_vector_support<int>);

    std::vector<int> v = {1, 2, 3};
    test_str(world.to_json(&v).c_str(), "[1, 2, 3]");

    world.from_json(&v, "[4, 5, 6]");
    test_str(world.to_json(&v).c_str(), "[4, 5, 6]");
}

void Meta_ser_deser_std_vector_std_string(void) {
    flecs::world world;

    world.component<std::string>()
        .opaque(std_string_support);

    world.component<std::vector<std::string>>()
        .opaque(std_vector_support<std::string>);

    std::vector<std::string> v = {"foo", "bar"};
    test_str(world.to_json(&v).c_str(), "[\"foo\", \"bar\"]");

    world.from_json(&v, "[\"hello\", \"world\"]");
    test_str(world.to_json(&v).c_str(), "[\"hello\", \"world\"]");
}

struct CppTypes {
    std::string s;
    std::vector<std::string> v;
};

void Meta_ser_deser_type_w_std_string_std_vector_std_string(void) {
    flecs::world world;

    world.component<std::string>()
        .opaque(std_string_support);

    world.component<std::vector<std::string>>()
        .opaque(std_vector_support<std::string>);

    world.component<CppTypes>()
        .member<std::string>("s")
        .member<std::vector<std::string>>("v");

    CppTypes v = {"hello", {"world"}};

    test_str(world.to_json(&v).c_str(), "{\"s\":\"hello\", \"v\":[\"world\"]}");

    world.from_json(&v, "{\"s\":\"foo\", \"v\":[\"bar\"]}");

    test_str(world.to_json(&v).c_str(), "{\"s\":\"foo\", \"v\":[\"bar\"]}");
}

void Meta_std_vector_random_access(void) {
    flecs::world world;

    auto vector_type = world.component<std::vector<int>>()
        .opaque(std_vector_support<int>);

    std::vector<int> v = {1, 2};

    const EcsOpaque *opaque_info = vector_type.try_get<EcsOpaque>();
    test_assert(opaque_info != nullptr);
    test_assert(opaque_info->serialize_element != nullptr);

    auto read_element = [&](const void* v, int element) -> int {
        int out;
        flecs::serializer ser;
        ser.value_ = [](
                const struct ecs_serializer_t *ser,
                ecs_entity_t type,
                const void *value) -> int {
                    int *out = (int*)ser->ctx;
                    *out = *(int*)value;
                    return 0;
                },
        ser.world = world;
        ser.ctx = &out;
        
        if(opaque_info->serialize_element(&ser, v, element)) {
            return -1;
        }
        return out;
    };

    test_assert(read_element(&v, 0) == 1);
    test_assert(read_element(&v, 1) == 2);
    test_assert(read_element(&v, 2) == -1);
}

void Meta_struct_random_access(void) {
    flecs::world world;

    world.component<Position>()
        .opaque(world.component()
            .member(flecs::F32, "x")
            .member(flecs::F32, "y"))
        .serialize_member([](
            const flecs::serializer * ser,
            const Position* data,
            const char* member) {
                const Position *p = (const Position*) data;
                if(!strcmp(member, "x")) {
                    return ser->value(p->x);
                } else if(!strcmp(member, "y")) {
                    return ser->value(p->y);
                }
                return 1;
            });

    const EcsOpaque *opaque_info = world.component<Position>().try_get<EcsOpaque>();
    test_assert(opaque_info != nullptr);
    test_assert(opaque_info->serialize_member != nullptr);

    auto read_member = [&](const void* v, const char* member) -> float {
        float out = -1;
        flecs::serializer ser;
        ser.value_ = [](
                const struct ecs_serializer_t *ser,
                ecs_entity_t type,
                const void *value) -> int {
                    float *out = (float*)ser->ctx;
                    *out = *(const float*)value;
                    return 0;
                },
        ser.world = world;
        ser.ctx = &out;
        
        if(opaque_info->serialize_member(&ser, v, member)) {
            return -1;
        }
        return out;
    };
    
    Position p = {10, 20};

    test_assert(read_member(&p, "x") == 10);
    test_assert(read_member(&p, "y") == 20);
    test_assert(read_member(&p, "doesnotexist") == -1);
}

void Meta_ser_deser_flecs_entity(void) {
    flecs::world world;

    flecs::entity e1 = world.entity("ent1");
    flecs::entity e2 = world.entity("ent2");

    flecs::entity v = e1;
    test_str(world.to_json(&v).c_str(), "\"ent1\"");

    world.from_json(&v, "\"ent2\"");
    test_str(world.to_json(&v).c_str(), "\"ent2\"");
    test_assert(v == e2);
}

struct CppEntity {
    flecs::entity entity;
};

void Meta_world_ser_deser_flecs_entity(void) {
    flecs::world world;

    world.component<CppEntity>()
        .member<flecs::entity>("entity");

    flecs::entity e1 = world.entity("ent1");
    flecs::entity e2 = world.entity("ent2").set<CppEntity>({e1});

    {
        const CppEntity *ptr = e2.try_get<CppEntity>();
        test_assert(ptr != nullptr);
        test_str(world.to_json(ptr).c_str(), "{\"entity\":\"ent1\"}");
    }

    auto json = world.to_json();
    world.from_json(json);

    test_assert(e1.is_alive());
    test_assert(e2.is_alive());

    {
        const CppEntity *ptr = e2.try_get<CppEntity>();
        test_assert(ptr != nullptr);
        test_str(world.to_json(ptr).c_str(), "{\"entity\":\"ent1\"}");
    }
}

void Meta_new_world_ser_deser_flecs_entity(void) {
    flecs::world world;

    world.component<CppEntity>()
        .member<flecs::entity>("entity");

    flecs::entity e1 = world.entity("ent1");
    flecs::entity e2 = world.entity("ent2").set<CppEntity>({e1});

    {
        const CppEntity *ptr = e2.try_get<CppEntity>();
        test_assert(ptr != nullptr);
        test_str(world.to_json(ptr).c_str(), "{\"entity\":\"ent1\"}");
    }

    auto json = world.to_json();

    flecs::world world2;

    world2.component<CppEntity>()
        .member<flecs::entity>("entity");

    world2.from_json(json);
    
    e1 = world2.lookup("ent1");
    test_assert(e1 != 0);
    e2 = world2.lookup("ent2");
    test_assert(e2 != 0);

    test_assert(e1.is_alive());
    test_assert(e2.is_alive());

    {
        const CppEntity *ptr = e2.try_get<CppEntity>();
        test_assert(ptr != nullptr);
        test_str(world2.to_json(ptr).c_str(), "{\"entity\":\"ent1\"}");
    }
}

void Meta_new_world_ser_deser_empty_flecs_entity(void) {
    flecs::world world;

    world.component<CppEntity>()
        .member<flecs::entity>("entity");

    flecs::entity e1 = world.entity("ent1").set<CppEntity>({});

    {
        const CppEntity *ptr = e1.try_get<CppEntity>();
        test_assert(ptr != nullptr);
        test_str(world.to_json(ptr).c_str(), "{\"entity\":\"#0\"}");
    }

    auto json = world.to_json();

    flecs::world world2;

    world2.component<CppEntity>()
        .member<flecs::entity>("entity");

    world2.from_json(json);
    
    e1 = world2.lookup("ent1");
    test_assert(e1 != 0);

    test_assert(e1.is_alive());

    {
        const CppEntity *ptr = e1.try_get<CppEntity>();
        test_assert(ptr != nullptr);
        test_str(world2.to_json(ptr).c_str(), "{\"entity\":\"#0\"}");
    }
}

void Meta_opaque_vector_w_builder(void) {
    flecs::world world;

    world.component<std::vector<int>>().opaque<int>(world.vector<int>())
        .serialize([](const flecs::serializer *s, const std::vector<int> *data) {
            for (const auto& el : *data) {
                s->value(el);
            }
            return 0;
        })
        .count([](const std::vector<int> *data) {
            return data->size();
        })
        .ensure_element([](std::vector<int> *data, size_t elem) {
            if (data->size() <= elem) {
                data->resize(elem + 1);
            }

            return &data->data()[elem];
        })
        .resize([](std::vector<int> *data, size_t size) {
            data->resize(size);
        });

    std::vector<int> v = {};

    world.from_json(&v, "[10, 20, 30]");
    test_uint(v.size(), 3);
    test_int(v[0], 10);
    test_int(v[1], 20);
    test_int(v[2], 30);

    test_str(world.to_json(&v).c_str(), "[10, 20, 30]");
}

void Meta_deser_entity_w_path(void) {
    flecs::world world;

    flecs::entity ent = world.entity("ent");

    flecs::entity e;
    world.from_json(&e, "\"ent\"");

    test_assert(e == ent);
    test_str(e.path().c_str(), "::ent");
}

enum class EnumWithBits : uint32_t {
	BitA = 0,
	BitB = 1 << 0,
	BitAll = 0xffffffff
};

struct EnumWithBitsStruct {
	EnumWithBits bits = EnumWithBits::BitAll;
};

void Meta_enum_w_bits(void) {
    flecs::world ecs;

    flecs::log::set_level(-4);

    /* It is illegal to register an enumeration as bitset, this test makes sure
     * the code doesn't crash. */
	ecs.component<EnumWithBits>()
		.bit("BitA", (uint32_t)EnumWithBits::BitA)
		.bit("BitB", (uint32_t)EnumWithBits::BitB)
        .bit("BitAll", (uint32_t)EnumWithBits::BitAll);

	ecs.component<EnumWithBitsStruct>()
		.member<EnumWithBits>("bits");

	for (int i = 0; i < 1; i++)
	{
		ecs.entity("e")
			.child_of(ecs.entity("p"))
			.add<EnumWithBitsStruct>();
	}

    auto q = ecs.query<EnumWithBitsStruct>();
    auto s = q.iter().to_json();
    test_str(s.c_str(), "{\"results\":[{\"parent\":\"p\", \"name\":\"e\", \"fields\":{\"values\":[{\"bits\":\"BitAll\"}]}}]}");
}

void Meta_value_range(void) {
    flecs::world ecs;

    flecs::entity s = ecs.component<Position>()
        .member<float>("x").range(-1, 1)
        .member<float>("y").range(-2, 2);

    test_assert(ecs_struct_get_member(ecs, s, "x") != nullptr);
    test_int(ecs_struct_get_member(ecs, s, "x")->range.min, -1);
    test_int(ecs_struct_get_member(ecs, s, "x")->range.max, 1);

    test_assert(ecs_struct_get_member(ecs, s, "y") != nullptr);
    test_int(ecs_struct_get_member(ecs, s, "y")->range.min, -2);
    test_int(ecs_struct_get_member(ecs, s, "y")->range.max, 2);
}

void Meta_warning_range(void) {
    flecs::world ecs;

    flecs::entity s = ecs.component<Position>()
        .member<float>("x").warning_range(-1, 1)
        .member<float>("y").warning_range(-2, 2);

    test_assert(ecs_struct_get_member(ecs, s, "x") != nullptr);
    test_int(ecs_struct_get_member(ecs, s, "x")->warning_range.min, -1);
    test_int(ecs_struct_get_member(ecs, s, "x")->warning_range.max, 1);

    test_assert(ecs_struct_get_member(ecs, s, "y") != nullptr);
    test_int(ecs_struct_get_member(ecs, s, "y")->warning_range.min, -2);
    test_int(ecs_struct_get_member(ecs, s, "y")->warning_range.max, 2);
}

void Meta_error_range(void) {
    flecs::world ecs;

    flecs::entity s = ecs.component<Position>()
        .member<float>("x").error_range(-1, 1)
        .member<float>("y").error_range(-2, 2);

    test_assert(ecs_struct_get_member(ecs, s, "x") != nullptr);
    test_int(ecs_struct_get_member(ecs, s, "x")->error_range.min, -1);
    test_int(ecs_struct_get_member(ecs, s, "x")->error_range.max, 1);

    test_assert(ecs_struct_get_member(ecs, s, "y") != nullptr);
    test_int(ecs_struct_get_member(ecs, s, "y")->error_range.min, -2);
    test_int(ecs_struct_get_member(ecs, s, "y")->error_range.max, 2);
}

void Meta_struct_member_ptr(void) {
    flecs::world ecs;

    struct Test {
        int32_t x;
    };
    struct Test2 {
        double y;
    };
    struct Nested {
        Test a;
        int pad; // This will be ignored
        Test2 b[2];
    };

    auto t = ecs.component<Test>()
        .member(&Test::x, "x");
    test_assert(t != 0);

    auto t2 = ecs.component<Test2>()
        .member(&Test2::y, "y");
    test_assert(t2 != 0);

    auto n = ecs.component<Nested>()
        .member(&Nested::a, "a")
        .member(&Nested::b, "b");
    test_assert(n != 0);

    { // Validate Test
        test_assert(ecs_struct_get_member(ecs, t, "x") != nullptr);
        test_int(ecs_struct_get_member(ecs, t, "x")->type, flecs::I32);
        test_int(ecs_struct_get_member(ecs, t, "x")->offset, offsetof(Test, x));
    }
    { // Validate Test2
        test_assert(ecs_struct_get_member(ecs, t2, "y") != nullptr);
        test_int(ecs_struct_get_member(ecs, t2, "y")->type, flecs::F64);
        test_int(ecs_struct_get_member(ecs, t2, "y")->offset, offsetof(Test2, y));
    }

    // Validate Nested
    {
        test_assert(ecs_struct_get_member(ecs, n, "a") != nullptr);
        test_int(ecs_struct_get_member(ecs, n, "a")->type, t);
        test_int(ecs_struct_get_member(ecs, n, "a")->offset, offsetof(Nested, a));
    }
    {
        test_assert(ecs_struct_get_member(ecs, n, "b") != nullptr);
        test_int(ecs_struct_get_member(ecs, n, "b")->type, t2);
        test_int(ecs_struct_get_member(ecs, n, "b")->offset, offsetof(Nested, b));
        test_int(ecs_struct_get_member(ecs, n, "b")->count, 2);
    }
}

void Meta_struct_member_ptr_packed_struct(void) {
    flecs::world ecs;

#if defined(__GNUC__) || defined(__clang__)
    struct PackedStruct {
        char a;
        int b;
        char pad[2];
        double c;
    } __attribute__((__packed__));
#endif

#if defined(_MSC_VER)
#pragma pack(push, 1)
    struct PackedStruct {
        char a;
        int b;
        char pad[2];
        double c;
    };
#pragma pack(pop)
#endif

    auto s = ecs.component<PackedStruct>()
        .member(&PackedStruct::a, "a")
        .member(&PackedStruct::b, "b")
        .member(&PackedStruct::c, "c");

    test_assert(s != 0);

    {
        test_assert(ecs_struct_get_member(ecs, s, "a") != nullptr);
        test_int(ecs_struct_get_member(ecs, s, "a")->type, flecs::Char);
        test_int(ecs_struct_get_member(ecs, s, "a")->offset, offsetof(PackedStruct, a));
    }
    {
        test_assert(ecs_struct_get_member(ecs, s, "b") != nullptr);
        test_int(ecs_struct_get_member(ecs, s, "b")->type, flecs::I32);
        test_int(ecs_struct_get_member(ecs, s, "b")->offset, offsetof(PackedStruct, b));
    }
    {
        test_assert(ecs_struct_get_member(ecs, s, "c") != nullptr);
        test_int(ecs_struct_get_member(ecs, s, "c")->type, flecs::F64);
        test_int(ecs_struct_get_member(ecs, s, "c")->offset, offsetof(PackedStruct, c));
    }
}

void Meta_component_as_array(void) {
    flecs::world ecs;

    flecs::entity c = ecs.component<Position>()
        .array<float>(2);

    test_assert(c.has<flecs::Array>());

    const flecs::Array *ptr = c.try_get<flecs::Array>();
    test_assert(ptr != nullptr);
    test_assert(ptr->type == ecs.id<float>());
    test_int(ptr->count, 2);
}

void Meta_out_of_order_member_declaration(void) {
    flecs::world ecs;

    auto c = ecs.component<Position>()
        .member<float>("y", 0, offsetof(Position, y))
        .member<float>("x", 0, offsetof(Position, x));
    test_assert(c != 0);

    const flecs::Component *ptr = c.try_get<flecs::Component>();
    test_int(ptr->size, 8);
    test_int(ptr->alignment, 4);

    test_assert(ecs_struct_get_member(ecs, c, "x") != nullptr);
    test_int(ecs_struct_get_member(ecs, c, "x")->type, flecs::F32);
    test_int(ecs_struct_get_member(ecs, c, "x")->offset, 0);

    test_assert(ecs_struct_get_member(ecs, c, "y") != nullptr);
    test_int(ecs_struct_get_member(ecs, c, "y")->type, flecs::F32);
    test_int(ecs_struct_get_member(ecs, c, "y")->offset, 4);

    flecs::entity e2 = ecs.entity("ent2").set<Position>({10, 20});
    const Position *p = e2.try_get<Position>();

    auto json = ecs.to_json(p);
    test_str(json.c_str(), "{\"y\":20, \"x\":10}");

    Position p2 = {};
    ecs.from_json(&p2, json.c_str());
    test_int(p2.x, 10);
    test_int(p2.y, 20);
}

void Meta_entity_to_json(void) {
    flecs::world ecs;

    flecs::entity e = ecs.entity("foo").set<Position>({10, 20});

    test_str(e.to_json().c_str(), "{\"name\":\"foo\", \"components\":{\"Position\":null}}");
}

void Meta_iter_to_json(void) {
    flecs::world ecs;

    ecs.entity("foo").set<Position>({10, 20});

    auto q = ecs.query<Position>();

    test_str(q.iter().to_json().c_str(), "{\"results\":[{\"name\":\"foo\", \"fields\":{\"values\":[0]}}]}");
}

void Meta_query_to_json(void) {
    flecs::world ecs;

    ecs.entity("foo").set<Position>({10, 20});

    auto q = ecs.query<Position>();

    test_str(q.to_json().c_str(), "{\"results\":[{\"name\":\"foo\", \"fields\":{\"values\":[0]}}]}");
}

void Meta_entity_to_json_w_default_desc(void) {
    flecs::world ecs;

    flecs::entity e = ecs.entity("foo").set<Position>({10, 20});

    flecs::entity_to_json_desc_t desc = ECS_ENTITY_TO_JSON_INIT;

    test_str(e.to_json(&desc).c_str(), "{\"name\":\"foo\", \"components\":{\"Position\":null}}");
}

void Meta_query_to_json_w_default_desc(void) {
    flecs::world ecs;

    ecs.entity("foo").set<Position>({10, 20});

    auto q = ecs.query<Position>();

    flecs::iter_to_json_desc_t desc = ECS_ITER_TO_JSON_INIT;

    test_str(q.to_json(&desc).c_str(), "{\"results\":[{\"name\":\"foo\", \"fields\":{\"values\":[0]}}]}");
}

void Meta_entity_to_json_w_pretty(void) {
    flecs::world ecs;

    flecs::entity e = ecs.entity("foo").set<Position>({10, 20});

    flecs::entity_to_json_desc_t desc = ECS_ENTITY_TO_JSON_INIT;
    desc.pretty = true;

    test_str(e.to_json(&desc).c_str(),
        "{\n"
        "  \"name\": \"foo\",\n"
        "  \"components\": {\n"
        "    \"Position\": null\n"
        "  }\n"
        "}");
}

void Meta_query_to_json_w_pretty(void) {
    flecs::world ecs;

    ecs.entity("foo").set<Position>({10, 20});

    auto q = ecs.query<Position>();

    flecs::iter_to_json_desc_t desc = ECS_ITER_TO_JSON_INIT;
    desc.pretty = true;

    test_str(q.to_json(&desc).c_str(),
        "{\n"
        "  \"results\": [\n"
        "    {\n"
        "      \"name\": \"foo\",\n"
        "      \"fields\": {\n"
        "        \"values\": [\n"
        "          0\n"
        "        ]\n"
        "      }\n"
        "    }\n"
        "  ]\n"
        "}");
}

void Meta_script_to_std_vector_int(void) {
    flecs::world world;

    world.component<std::vector<int>>("IntVec")
        .opaque(std_vector_support<int>);

    flecs::entity s = world.script()
        .code("e { IntVec: [10, 20, 30] }")
        .run();

    const flecs::Script& sptr = s.get<flecs::Script>();
    test_assert(sptr.error == nullptr);

    flecs::entity e = world.lookup("e");
    test_assert(e != 0);

    const std::vector<int>& v = e.get<std::vector<int>>();
    test_int(v.size(), 3);
    test_int(v.at(0), 10);
    test_int(v.at(1), 20);
    test_int(v.at(2), 30);
}

void Meta_script_to_std_vector_std_string(void) {
    flecs::world world;

    world.component<std::string>()
        .opaque(std_string_support);

    world.component<std::vector<std::string>>("StringVec")
        .opaque(std_vector_support<std::string>);

    flecs::entity s = world.script()
        .code("e { StringVec: [\"Hello\", \"World\"] }")
        .run();

    const flecs::Script& sptr = s.get<flecs::Script>();
    test_assert(sptr.error == nullptr);

    flecs::entity e = world.lookup("e");
    test_assert(e != 0);

    const std::vector<std::string>& v = e.get<std::vector<std::string>>();
    test_int(v.size(), 2);
    test_str(v.at(0).c_str(), "Hello");
    test_str(v.at(1).c_str(), "World");
}

void Meta_ser_deser_std_optional_int(void) {
    flecs::world world;

    world.component<std::optional<int>>()
        .opaque(std_optional_support<int>);

    std::optional<int> o = std::nullopt;
    test_str(world.to_json(&o).c_str(), "[]");

    o = 1;
    test_str(world.to_json(&o).c_str(), "[1]");

    world.from_json(&o, "[]");
    test_str(world.to_json(&o).c_str(), "[]");

    world.from_json(&o, "[2]");
    test_str(world.to_json(&o).c_str(), "[2]");
}

void Meta_ser_deser_std_optional_std_vector_int(void) {
    flecs::world world;

    world.component<std::vector<int>>()
        .opaque(std_vector_support<int>);

    world.component<std::optional<std::vector<int>>>()
        .opaque(std_optional_support<std::vector<int>>);

    std::optional<std::vector<int>> o = std::nullopt;
    test_str(world.to_json(&o).c_str(), "[]");

    o = {1, 2, 3};
    test_str(world.to_json(&o).c_str(), "[[1, 2, 3]]");

    world.from_json(&o, "[]");
    test_str(world.to_json(&o).c_str(), "[]");

    world.from_json(&o, "[[4, 5, 6]]");
    test_str(world.to_json(&o).c_str(), "[[4, 5, 6]]");
}

void Meta_ser_deser_std_optional_std_string(void) {
    flecs::world world;

    world.component<std::string>()
        .opaque(std_string_support);

    world.component<std::optional<std::string>>()
        .opaque(std_optional_support<std::string>);

    std::optional<std::string> o = std::nullopt;
    test_str(world.to_json(&o).c_str(), "[]");

    o = "hello world";
    test_str(world.to_json(&o).c_str(), "[\"hello world\"]");

    world.from_json(&o, "[]");
    test_str(world.to_json(&o).c_str(), "[]");

    world.from_json(&o, "[\"foo bar\"]");
    test_str(world.to_json(&o).c_str(), "[\"foo bar\"]");
}

void Meta_ser_deser_alias(void) {
    flecs::world world;
    auto parent = world.entity();
    world.entity().child_of(parent).set_alias("child");
    auto str = world.to_json();
    test_assert(world.lookup("child"));

    flecs::world world2;
    world2.from_json(str);
    test_assert(world2.lookup("child"));
}

void Meta_ecs_struct_macro(void) {
    flecs::world ecs;

    auto c = ecs.component<EcsStructMacroPosition>();
    test_assert(c != 0);

    test_assert(ecs_struct_get_member(ecs, c, "x") != NULL);
    test_uint(ecs_struct_get_member(ecs, c, "x")->type, flecs::F32);

    test_assert(ecs_struct_get_member(ecs, c, "y") != NULL);
    test_uint(ecs_struct_get_member(ecs, c, "y")->type, flecs::F32);
}

void Meta_ecs_struct_macro_nested(void) {
    flecs::world ecs;

    auto p = ecs.component<EcsStructMacroPosition>();
    auto l = ecs.component<EcsStructMacroLine>();
    test_assert(l != 0);

    test_assert(ecs_struct_get_member(ecs, l, "start") != NULL);
    test_uint(ecs_struct_get_member(ecs, l, "start")->type, p);

    test_assert(ecs_struct_get_member(ecs, l, "stop") != NULL);
    test_uint(ecs_struct_get_member(ecs, l, "stop")->type, p);
}

void Meta_ecs_struct_macro_idempotent(void) {
    flecs::world ecs;

    auto c1 = ecs.component<EcsStructMacroPosition>();
    auto c2 = ecs.component<EcsStructMacroPosition>();
    test_assert(c1 == c2);

    test_assert(ecs_struct_get_member(ecs, c1, "x") != NULL);
    test_assert(ecs_struct_get_member(ecs, c1, "y") != NULL);

    const EcsStruct *s = ecs.entity(c1).try_get<flecs::Struct>();
    test_assert(s != NULL);
    test_int(s->members.count, 2);
}

void Meta_ecs_enum_macro(void) {
    flecs::world ecs;

    auto c = ecs.component<EcsEnumMacroColor>();
    test_assert(c != 0);
    test_assert(ecs.entity(c).has<flecs::Enum>());
}

void Meta_ecs_bitmask_macro(void) {
    flecs::world ecs;

    auto c = ecs.component<EcsBitmaskMacroFlags>();
    test_assert(c != 0);
    test_assert(ecs.entity(c).has<flecs::Bitmask>());
}

void Meta_ecs_struct_macro_no_reflection_for_plain_struct(void) {
    flecs::world ecs;

    struct Plain { int32_t a; int32_t b; };

    auto c = ecs.component<Plain>();
    test_assert(c != 0);
    test_assert(!ecs.entity(c).has<flecs::Struct>());
}

void Meta_untyped_constant_w_invalid_id_name(void) {
    install_test_abort();

    flecs::world ecs;

    flecs::untyped_component c = ecs.component("MyEnum");

    test_expect_abort_code(ECS_INVALID_OPERATION);
    c.constant("#0", 1);
}

void Meta_string_null_neq_empty(void) {
    flecs::world ecs;

    flecs::string null_str;
    null_str.clear();
    flecs::string empty_str;
    flecs::string_view empty_view("");
    flecs::string_view a_view("a");
    const char *null_ptr = nullptr;
    const char *empty_ptr = "";

    test_assert(null_str != empty_str);
    test_assert(empty_str != null_str);
    test_assert(null_str != empty_view);
    test_assert(null_str != empty_ptr);
    test_assert(empty_str != null_ptr);
    test_assert(empty_view != null_ptr);
    test_assert(!(null_str == empty_str));
    test_assert(!(empty_str == null_ptr));
    test_assert(null_str == null_ptr);

    test_assert(null_str != a_view);
    test_assert(a_view != null_str);
    test_assert(a_view != null_ptr);
    test_assert(!(a_view == null_ptr));

    const ecs_type_info_t *ti = ecs_get_type_info(
        ecs.c_ptr(), ecs_id(ecs_string_t));
    test_assert(ti != nullptr);
    test_bool(ti->hooks.equals(&null_ptr, &empty_ptr, ti), null_str == empty_ptr);
    test_bool(ti->hooks.equals(&empty_ptr, &null_ptr, ti), empty_str == null_ptr);
}
