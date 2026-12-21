#include <query.h>

static ecs_query_cache_kind_t cache_kind = EcsQueryCacheDefault;

void Fuzzing_setup(void) {
    const char *cache_param = test_param("cache_kind");
    if (cache_param) {
        if (!strcmp(cache_param, "default")) {
            // already set to default
        } else if (!strcmp(cache_param, "auto")) {
            cache_kind = EcsQueryCacheAuto;
        } else {
            printf("unexpected value for cache_param '%s'\n", cache_param);
        }
    }
}

static void fuzz(const char *expr) {
    ecs_world_t *world = ecs_mini();

    ecs_log_set_level(-4);

    ecs_query_t *q = ecs_query(world, { 
        .expr = expr,
        .flags = EcsQueryAllowUnresolvedByName,
        .cache_kind = cache_kind
    });

    if (q) {
        ecs_query_fini(q);
    }

    test_assert(true);

    ecs_fini(world);
}

void Fuzzing_1(void) {
    fuzz("$is , *== $pe ||ee ||ethis  ");
}

void Fuzzing_2(void) {
    fuzz("$is$, *==sKike}�}}}}(Docked}}________y__LikeXe $this  ");
}

void Fuzzing_3(void) {
    fuzz("$$$m(), !_}, !{ ");
}

void Fuzzing_4(void) {
    fuzz("$$}}#9}$i}}#9}$is , *== $this\\...........C..");
}

void Fuzzing_5(void) {
    fuzz("$is == this,*");
}

void Fuzzing_6(void) {
    fuzz("\x24\x6e\x23\x36\x2c\x23\x32\x2e\x2e\x2e\x2e\x2e\x2e\x24\x74\x6b\x6b\x69\x6b\x2e\x7d\x7d\x24\x6e\x24\x69\x2a\x2c\x20\x2a\x2c\x20\x2a\x2c\x2a\x2c\x2a\x2c\x2a\x2c\x24\x69\x2a\x2c\x20\x2a\x2c\x20\x2a\x7d\x7b\x7b\x2a\x2c\x20\x2a\x2c\x2a\x2c\x2a\x2c\x2a\x2c\x24\x69\x2a\x2c\x20\x2a\x2c\x20\x2a\x7d\x7b\x7b\x2a\x2c\x20\x2a\x2c\x2a\x2c\x2a\x2c");
}

static int fuzz_compare_entity(ecs_entity_t e1, const void *p1, ecs_entity_t e2, const void *p2) {
    (void)p1; (void)p2;
    return (e1 > e2) - (e1 < e2);
}

void Fuzzing_order_by_up_non_fragmenting_parent(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {1, 2});
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .order_by = ecs_id(Position),
        .order_by_callback = fuzz_compare_entity,
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], child);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void Fuzzing_or_flag_cache_init_error(void) {
    ecs_world_t *world = ecs_mini();
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_log_set_level(-4);
    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, or|Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q == NULL);

    ecs_entity_t e = ecs_new_w(world, Foo);
    ecs_add(world, e, Position);
    test_assert(ecs_has(world, e, Foo));
    test_assert(ecs_has(world, e, Position));

    ecs_fini(world);
}

void Fuzzing_query_entity_as_own_term(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e = ecs_entity(world, { .name = "q" });

    ecs_query_t *q = ecs_query(world, {
        .entity = e,
        .expr = "q"
    });
    test_assert(q != NULL);

    ecs_query_fini(q);
    test_assert(!ecs_is_alive(world, e));

    ecs_fini(world);
}

void Fuzzing_target_trait_as_component_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ecs_add_id(world, Tgt, EcsTarget);

    ecs_log_set_level(-4);
    ecs_query_t *q = ecs_query(world, {
        .expr = "Tgt",
        .flags = EcsQueryDetectChanges
    });
    test_assert(q == NULL);

    ecs_fini(world);
}

void Fuzzing_cache_query_init_error_fini(void) {
    ecs_world_t *world = ecs_mini();

    ecs_log_set_level(-4);
    ecs_query_t *q = ecs_query(world, {
        .expr = "auto_override|$s.F",
        .cache_kind = EcsQueryCacheAuto,
        .flags = EcsQueryMatchPrefab | EcsQueryMatchDisabled |
            EcsQueryMatchEmptyTables
    });
    test_assert(q == NULL);

    ecs_fini(world);
}

void Fuzzing_self_ref_src_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_entity_t e = ecs_entity(world, { .name = "q" });

    ecs_log_set_level(-4);
    ecs_query_t *q = ecs_query(world, {
        .entity = e,
        .expr = "Rel(q, $t)"
    });
    test_assert(q != NULL);

    ecs_query_fini(q);

    ecs_fini(world);
}


void Fuzzing_or_chain_multiple_match_predicates(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t e1 = ecs_entity(world, { .name = "ent_1" });
    ecs_add(world, e1, Foo);
    ecs_entity(world, { .name = "ent_3" });
    ecs_entity(world, { .name = "ent_6" });

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo || $this ~= \"_3\" || $this ~= \"nt_6\"",
        .cache_kind = EcsQueryCacheNone
    });
    test_assert(q != NULL);

    bool found_e1 = false;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            if (it.entities[i] == e1) found_e1 = true;
        }
    }
    test_assert(found_e1);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Fuzzing_or_inherited_component_dont_fragment_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, RelX);
    ECS_TAG(world, Tgt);
    ecs_add_id(world, RelX, EcsDontFragment);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_add_id(world, p, EcsPrefab);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, p);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, RelX, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position || (RelX, _)",
        .cache_kind = EcsQueryCacheNone
    });
    test_assert(q != NULL);

    bool f1 = false, f2 = false;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            if (it.entities[i] == e1) f1 = true;
            if (it.entities[i] == e2) f2 = true;
        }
    }
    test_assert(f1);
    test_assert(f2);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Fuzzing_or_chain_this_as_id_then_this_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_query_t *q = ecs_query(world, {
        .expr = "$h || $this, Position"
    });
    test_assert(q != NULL);

    bool found = false;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            found |= it.entities[i] == e;
        }
    }
    test_assert(found);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Fuzzing_cache_wildcard_up_then_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "*(up), (Foo, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Fuzzing_or_chain_var_then_not_up_field(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t y = ecs_entity(world, { .name = "y" });
    ecs_new_w_pair(world, Foo, y);
    ecs_new_w(world, Foo);
    ecs_insert(world, ecs_value(Position, {1, 2}));

    ecs_query_t *q = ecs_query(world, {
        .expr = "($t, y) || Foo, !Position(up)"
    });
    test_assert(q != NULL);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_field_is_set(&it, 1)) {
            ecs_field(&it, Position, 1);
        }
        test_bool(false, ecs_field_is_set(&it, 1));
        count += it.count;
    }
    test_assert(count > 0);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Fuzzing_cache_or_chain_id_flag_vars(void) {
    ecs_world_t *world = ecs_mini();

    ecs_query_t *q = ecs_query(world, {
        .expr = "auto_override|$x || auto_override|$y",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) { }

    ecs_query_fini(q);

    ecs_fini(world);
}
