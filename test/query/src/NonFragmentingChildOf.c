#include <query.h>

static ecs_query_cache_kind_t cache_kind = EcsQueryCacheDefault;

static ecs_query_t *g_query;

static void QueryMixedChildrenWithFilteredChild(ecs_entity_t filter) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent = ecs_new(world);
    ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add_id(world, child, filter);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(parent) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        count += it.count;
    }
    test_int(count, 1);

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_mixed_children_w_disabled_childof_child(void) {
    QueryMixedChildrenWithFilteredChild(EcsDisabled);
}

void NonFragmentingChildOf_mixed_children_w_prefab_childof_child(void) {
    QueryMixedChildrenWithFilteredChild(EcsPrefab);
}

static void OnParentAdd(ecs_iter_t *it) {
    if (!g_query) {
        return;
    }

    ecs_iter_t qit = ecs_query_iter(it->stage, g_query);
    while (ecs_query_next(&qit)) {
    }
}

void NonFragmentingChildOf_setup(void) {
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

void NonFragmentingChildOf_0_src_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(p), .src.id = EcsIsEntity }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);
    
    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_self_up_never_populated_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tint);
    ECS_TAG(world, ActualTint);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tint($this|self|up ChildOf), ?ActualTint($this), ActualTint()",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new_w(world, Tint);

    ecs_table_t *table = ecs_table_add_id(
        world, NULL, ecs_id(EcsParent));
    table = ecs_table_add_id(world, table, Foo);
    test_assert(table != NULL);
    test_int(0, ecs_table_count(table));

    ecs_iter_t it = ecs_query_iter(world, q);
    it.flags |= EcsIterMatchEmptyTables;
    int32_t count = 0;
    while (ecs_query_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_uint(parent, it.entities[i]);
            count ++;
        }
    }
    test_int(1, count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_0_src_childof_0(void) {
    ecs_world_t *world = ecs_mini();

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(0), .src.id = EcsIsEntity }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);
    
    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_0(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(0), .src.id = p }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(p, ecs_field_src(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(0), .src.id = c1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(0), .src.id = c2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_not_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = p, .oper = EcsNot }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(p, ecs_field_src(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c1, .oper = EcsNot }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c2, .oper = EcsNot }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_new(world);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_parent_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_insert(world, ecs_value(EcsParent, {p_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);
    ecs_add(world, c_4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_1 },
                { Foo, .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_5 },
                { Foo, .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_1 },
                { Foo, .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_2 },
                { Foo, .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_3 },
                { Foo, .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_4 },
                { Foo, .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_parent_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_insert(world, ecs_value(EcsParent, {p_1}));

    ecs_set(world, c_1, Position, {1, 2});
    ecs_set(world, c_2, Position, {2, 3});
    ecs_set(world, c_3, Position, {3, 4});
    ecs_set(world, c_4, Position, {4, 5});

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_1 },
                { ecs_id(Position), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_5 },
                { ecs_id(Position), .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_1 },
                { ecs_id(Position), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 1);
            test_int(p->y, 2);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1), .src.id = c_2 },
                { ecs_id(Position), .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 2);
            test_int(p->y, 3);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_3 },
                { ecs_id(Position), .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 3);
            test_int(p->y, 4);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2), .src.id = c_4 },
                { ecs_id(Position), .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 4);
            test_int(p->y, 5);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_new(world);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_wildcard_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_insert(world, ecs_value(EcsParent, {p_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);
    ecs_add(world, c_4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_5 },
                { Foo, .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_1 },
                { Foo, .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_2 },
                { Foo, .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_3 },
                { Foo, .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_4 },
                { Foo, .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_wildcard_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_insert(world, ecs_value(EcsParent, {p_1}));

    ecs_set(world, c_1, Position, {1, 2});
    ecs_set(world, c_2, Position, {2, 3});
    ecs_set(world, c_3, Position, {3, 4});
    ecs_set(world, c_4, Position, {4, 5});

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_5 },
                { ecs_id(Position), .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_1 },
                { ecs_id(Position), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 1);
            test_int(p->y, 2);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_2 },
                { ecs_id(Position), .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 2);
            test_int(p->y, 3);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_3 },
                { ecs_id(Position), .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 3);
            test_int(p->y, 4);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard), .src.id = c_4 },
                { ecs_id(Position), .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 4);
            test_int(p->y, 5);
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_new(world);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny), .src.id = c_5 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny), .src.id = c_1 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny), .src.id = c_2 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny), .src.id = c_3 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny), .src.id = c_4 }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_new(world);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_5 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_1 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(p_1, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_2 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(p_1, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_3 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_3, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(p_2, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_4 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_4, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(p_2, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_childof_set_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_1 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_2);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_1 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_1);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_1), ecs_field_id(&it, 0));
        test_uint(p_1, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_2 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_1);
        test_bool(false, ecs_query_next(&it));
        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { .first.id = EcsChildOf, .second.name = "$x", .src.id = c_2 },
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_2);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(ecs_pair(EcsChildOf, p_2), ecs_field_id(&it, 0));
        test_uint(p_2, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_only_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
       .terms = {{ ecs_childof(parent) }, { Foo }},
       .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t child = ecs_new_w(world, Foo);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_childof(parent), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_childof_parent_only_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
       .terms = {{ Foo }, { ecs_childof(parent) }},
       .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t child = ecs_new_w(world, Foo);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_childof(parent), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_any_src_childof_parent(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf(_, parent)"
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {parent}));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    c = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_any_src_childof_var(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_new(world);
    ecs_set_name(world, parent, "parent");

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf(_, $x)"
    });

    test_assert(q != NULL);
    
    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {parent}));

    bool p_found = false;
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            ecs_entity_t p = ecs_iter_get_var(&it, x_var);
            test_assert(p != 0);

            test_int(0, it.count);
            test_uint(EcsWildcard, ecs_field_src(&it, 0));
            test_uint(ecs_childof(p), ecs_field_id(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 0));

            if (p == parent) {
                p_found = true;
            }
        }
    }

    test_bool(true, p_found);

    ecs_delete(world, c);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            ecs_entity_t p = ecs_iter_get_var(&it, x_var);
            test_assert(p != 0);

            test_int(0, it.count);
            test_uint(EcsWildcard, ecs_field_src(&it, 0));
            test_uint(ecs_childof(p), ecs_field_id(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 0));

            test_assert (p != parent);
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_any_src_childof_var_written(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsOrderedChildren);
    ecs_add(world, parent, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ChildOf(_, $this)"
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {parent}));

    {
        ecs_iter_t it = ecs_query_iter(world, q);

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(EcsWildcard, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    c = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(EcsWildcard, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_any_src_childof_var_set(void) {
    ecs_world_t *world = ecs_mini();
    
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsOrderedChildren);

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf(_, $x)"
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, parent);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {parent}));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, parent);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 0));
        test_uint(parent, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, parent);
        test_bool(false, ecs_query_next(&it));
    }

    c = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, parent);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 0));
        test_uint(parent, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_any_src_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsOrderedChildren);
    ecs_add(world, parent, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf(_, *)"
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsFlecs), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsFlecsCore), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {parent}));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsFlecs), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsFlecsCore), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsFlecs), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(EcsWildcard, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsFlecsCore), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_0(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_id(world, e1, EcsOrderedChildren);
    ecs_insert(world, ecs_value(EcsParent, {e1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(0) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(EcsFlecs, it.entities[0]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p}));
    /* ecs_entity_t c2 = */ ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t c3 = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(EcsWildcard), .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p, it.entities[0]);
    test_uint(c3, it.entities[1]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(EcsFlecs, it.entities[0]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p}));
    /* ecs_entity_t c2 = */ ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t c3 = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(EcsAny), .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p, it.entities[0]);
    test_uint(c3, it.entities[1]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(EcsFlecs, it.entities[0]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_childof(p1), .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_childof_var_w_var_src(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Bar);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c, Foo);
    ecs_entity_t e = ecs_new_w(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !ChildOf($this, $p), Bar($p)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int p_var = ecs_query_find_var(q, "p");
    test_assert(p_var != -1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(p1, ecs_iter_get_var(&it, p_var));
    test_uint(p1, ecs_field_src(&it, 2));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(p2, ecs_iter_get_var(&it, p_var));
    test_uint(p2, ecs_field_src(&it, 2));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t c4 = ecs_new(world);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?(ChildOf, p1)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t c4 = ecs_new(world);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?(ChildOf, *)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p2), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t c4 = ecs_new(world);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?(ChildOf, _)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_childof_var(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t c4 = ecs_new(world);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?ChildOf($this, $p)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int p_var = ecs_query_find_var(q, "p");
    test_assert(p_var != -1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(p1, ecs_iter_get_var(&it, p_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p2), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(p2, ecs_iter_get_var(&it, p_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(p1, ecs_iter_get_var(&it, p_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(EcsWildcard, ecs_iter_get_var(&it, p_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_self_up_parent_wo_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Bar);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?Bar(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_self_up_wildcard_owned_2_targets(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c, Foo);
    ecs_add_pair(world, c, Rel, TgtA);
    ecs_add_pair(world, c, Rel, TgtB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?Rel(self|up, *)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_optional_self_up_dont_fragment(void) {
    test_quarantine("31 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Tag);
    ecs_add_id(world, Tag, EcsDontFragment);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new_w(world, Tag);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c2, Tag);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?Tag(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_or_childof_parent(void) {
    test_quarantine("31 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t p3 = ecs_entity(world, { .name = "p3" });

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p3}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, (ChildOf, p1) || (ChildOf, p2)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_childof(p2), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_or_childof_parent_first_term(void) {
    test_quarantine("31 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t p3 = ecs_entity(world, { .name = "p3" });

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p3}));

    ecs_query_t *q = ecs_query(world, {
        .expr = "(ChildOf, p1) || (ChildOf, p2)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_childof(p2), ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_or_up_parent(void) {
    test_quarantine("31 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_entity_t p1 = ecs_new_w(world, Bar);
    ecs_entity_t p2 = ecs_new_w(world, Hello);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, Bar(up) || Hello(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Hello, ecs_field_id(&it, 1));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_scope_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !{ (ChildOf, p1) }",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_scope_childof_parent_after_nested_scope(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !{ { Foo }, (ChildOf, p1) }",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_not_scope_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity_t p2 = ecs_entity(world, { .name = "p2" });
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo($x), !{ ChildOf($x, p1) }",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(c2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_uint(c4, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c5 = ecs_new_w_pair(world, EcsChildOf, p_1);

    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(5, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(c4, it.entities[3]);
        test_uint(c5, it.entities[4]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(c7, it.entities[1]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_tag_single_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c7, Foo);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_tag_single_child_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_add(world, c4, Bar);

    ecs_set(world, c9, Position, {3, 4});
    ecs_set(world, c10, Position, {4, 5});
    ecs_set(world, c11, Position, {5, 6});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 1);
            test_int(p[0].y, 2);
            test_int(p[1].x, 2);
            test_int(p[1].y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
            test_int(p[1].x, 4); test_int(p[1].y, 5);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 5);
            test_int(p->y, 6);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_component_single_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_add(world, c4, Bar);

    ecs_set(world, c7, Position, {2, 3});

    ecs_set(world, c9, Position, {3, 4});
    ecs_set(world, c10, Position, {4, 5});
    ecs_set(world, c11, Position, {5, 6});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 1);
            test_int(p->y, 2);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 2);
            test_int(p->y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 2); test_int(p[0].y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
            test_int(p[1].x, 4); test_int(p[1].y, 5);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 5);
            test_int(p->y, 6);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_component_single_child_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_add(world, c4, Bar);

    ecs_set(world, c9, Position, {3, 4});
    ecs_set(world, c10, Position, {4, 5});
    ecs_set(world, c11, Position, {5, 6});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_1) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 1);
            test_int(p->y, 2);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 2);
            test_int(p->y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
            test_int(p[1].x, 4); test_int(p[1].y, 5);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 5);
            test_int(p->y, 6);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_single_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c7, Foo);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_single_child_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_0 = ecs_new(world);
    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_0}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c7, Foo);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_single_child_after_range(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_entity(world, { .name = "p_1" });
    ecs_entity_t p_2 = ecs_entity(world, { .name = "p_2" });
    ecs_entity_t p_3 = ecs_entity(world, { .name = "p_3" });

    ecs_entity_t e_1 = ecs_entity(world, { .name = "e_1" });
    ecs_entity_t e_2 = ecs_entity(world, { .name = "e_2" });
    ecs_entity_t e_3 = ecs_entity(world, { .name = "e_3" });

    ecs_set(world, e_1, EcsParent, {p_1});
    ecs_set(world, e_2, EcsParent, {p_2});
    ecs_set(world, e_3, EcsParent, {p_3});

    {
        ecs_query_t *q = ecs_query(world, {
            .expr = "$this == p_1.e_1, (ChildOf, p_1)",
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e_1, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .expr = "$this == p_2.e_2, (ChildOf, p_2)",
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e_2, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .expr = "$this == p_3.e_3, (ChildOf, p_3)",
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e_3, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_n_children_after_toggle_range(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_id(world, Foo, EcsCanToggle);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1, Foo);
    ecs_add(world, e_2, Foo);
    ecs_add(world, e_3, Foo);

    ecs_enable_id(world, e_1, Foo, false);
    ecs_enable_id(world, e_2, Foo, true);
    ecs_enable_id(world, e_3, Foo, true);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e_2, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_3) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e_3, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_1_child_after_set_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1, Foo);
    ecs_add(world, e_2, Foo);
    ecs_add(world, e_3, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1);
    test_assert(table == ecs_get_table(world, e_2));
    test_assert(table == ecs_get_table(world, e_3));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_3) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_n_children_after_set_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 4, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 4, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_3) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 2 });
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 4, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_2, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_n_children_after_set_range_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_3) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_2, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_n_children_after_set_range_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_3) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_2, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_mixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c7, Foo);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(EcsWildcard) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_single_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(EcsWildcard) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_single_child_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t c3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c1_1, Foo);
    ecs_add(world, c2_1, Foo);
    ecs_add(world, c3_1, Foo);
    ecs_add(world, c1_2, Foo);
    ecs_add(world, c2_2, Foo);
    ecs_add(world, c3_2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(EcsWildcard) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1_1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2_1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3_1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1_2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2_2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3_2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_1_child_after_set_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1, Foo);
    ecs_add(world, e_2, Foo);
    ecs_add(world, e_3, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1);
    test_assert(table == ecs_get_table(world, e_2));
    test_assert(table == ecs_get_table(world, e_3));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_n_children_after_set_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 4, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_2, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_n_children_after_set_range_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_2, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_wildcard_n_children_after_set_range_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e_3_2, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_mixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c7, Foo);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(EcsAny) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c7, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_single_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(EcsAny) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_single_child_at_offset(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t c3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c1_1, Foo);
    ecs_add(world, c2_1, Foo);
    ecs_add(world, c3_1, Foo);
    ecs_add(world, c1_2, Foo);
    ecs_add(world, c2_2, Foo);
    ecs_add(world, c3_2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(EcsAny) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(6, it.count);
        test_uint(c1_1, it.entities[0]);
        test_uint(c2_1, it.entities[1]);
        test_uint(c3_1, it.entities[2]);
        test_uint(c1_2, it.entities[3]);
        test_uint(c2_2, it.entities[4]);
        test_uint(c3_2, it.entities[5]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_1_child_after_set_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1, Foo);
    ecs_add(world, e_2, Foo);
    ecs_add(world, e_3, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1);
    test_assert(table == ecs_get_table(world, e_2));
    test_assert(table == ecs_get_table(world, e_3));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_1, it.entities[0]);
            test_uint(e_2, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_2, it.entities[0]);
            test_uint(e_3, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_n_children_after_set_range(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(e_2_1, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(e_3_1, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(e_1_2, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(e_2_2, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 4, .count = 2 });
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(e_2_2, it.entities[0]);
            test_uint(e_3_2, it.entities[1]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_n_children_after_set_range_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(3, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(e_2_1, it.entities[1]);
            test_uint(e_3_1, it.entities[2]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(3, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(e_3_1, it.entities[1]);
            test_uint(e_1_2, it.entities[2]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }
    
        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(3, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(e_1_2, it.entities[1]);
            test_uint(e_2_2, it.entities[2]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 3, .count = 3 });
            test_bool(true, ecs_query_next(&it));
            test_int(3, it.count);
            test_uint(e_1_2, it.entities[0]);
            test_uint(e_2_2, it.entities[1]);
            test_uint(e_3_2, it.entities[2]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_any_n_children_after_set_range_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t e_1_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_1_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e_2_1 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_2_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e_3_1 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    ecs_entity_t e_3_2 = ecs_insert(world, ecs_value(EcsParent, {p_3}));
    
    ecs_add(world, e_1_1, Foo);
    ecs_add(world, e_2_1, Foo);
    ecs_add(world, e_3_1, Foo);
    ecs_add(world, e_1_2, Foo);
    ecs_add(world, e_2_2, Foo);
    ecs_add(world, e_3_2, Foo);

    ecs_table_t *table = ecs_get_table(world, e_1_1);
    test_assert(table == ecs_get_table(world, e_2_1));
    test_assert(table == ecs_get_table(world, e_3_1));
    test_assert(table == ecs_get_table(world, e_1_2));
    test_assert(table == ecs_get_table(world, e_2_2));
    test_assert(table == ecs_get_table(world, e_3_2));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 0, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(4, it.count);
            test_uint(e_1_1, it.entities[0]);
            test_uint(e_2_1, it.entities[1]);
            test_uint(e_3_1, it.entities[2]);
            test_uint(e_1_2, it.entities[3]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 1, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(4, it.count);
            test_uint(e_2_1, it.entities[0]);
            test_uint(e_3_1, it.entities[1]);
            test_uint(e_1_2, it.entities[2]);
            test_uint(e_2_2, it.entities[3]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){ .table = table, .offset = 2, .count = 4 });
            test_bool(true, ecs_query_next(&it));
            test_int(4, it.count);
            test_uint(e_3_1, it.entities[0]);
            test_uint(e_1_2, it.entities[1]);
            test_uint(e_2_2, it.entities[2]);
            test_uint(e_3_2, it.entities[3]);
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));

            test_bool(false, ecs_query_next(&it));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_tag_w_parent_single_child_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { Foo },
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_component_w_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_add(world, c4, Bar);

    ecs_set(world, c9, Position, {3, 4});
    ecs_set(world, c10, Position, {4, 5});
    ecs_set(world, c11, Position, {5, 6});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p[0].x, 1);
            test_int(p[0].y, 2);
            test_int(p[1].x, 2);
            test_int(p[1].y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
            test_int(p[1].x, 4); test_int(p[1].y, 5);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 5);
            test_int(p->y, 6);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_component_w_parent_single_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_add(world, c4, Bar);

    ecs_set(world, c7, Position, {2, 3});

    ecs_set(world, c9, Position, {3, 4});
    ecs_set(world, c10, Position, {4, 5});
    ecs_set(world, c11, Position, {5, 6});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 1);
            test_int(p->y, 2);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 2);
            test_int(p->y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_2) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 2); test_int(p[0].y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(p_3) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
            test_int(p[1].x, 4); test_int(p[1].y, 5);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 5);
            test_int(p->y, 6);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_component_w_parent_single_child_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_add(world, c4, Bar);

    ecs_set(world, c9, Position, {3, 4});
    ecs_set(world, c10, Position, {4, 5});
    ecs_set(world, c11, Position, {5, 6});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_1) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 1);
            test_int(p->y, 2);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 2);
            test_int(p->y, 3);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_2) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_id(Position) },
                { ecs_childof(p_3) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
            test_int(p[1].x, 4); test_int(p[1].y, 5);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 5);
            test_int(p->y, 6);
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c5 = ecs_new_w_pair(world, EcsChildOf, p_1);

    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(c7, it.entities[1]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(5, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(c4, it.entities[3]);
        test_uint(c5, it.entities[4]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        /* Skip builtin entities */
        while (ecs_query_next(&it)) {
            test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_wildcard_count(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_add_id(world, p_2, EcsOrderedChildren);

    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p_2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(EcsWildcard) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);

    while (ecs_query_next(&it)) {
        if (it.table) {
            test_assert(it.count <= ecs_table_count(it.table));
        }
        for (int i = 0; i < it.count; i ++) {
            test_assert(
                ecs_pair_second(world, ecs_field_id(&it, 0)) == 
                ecs_get_parent(world, it.entities[i]));
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_wildcard_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);

        if (cache_kind == EcsQueryCacheAuto) {
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(c3, it.entities[1]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c4, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c9, it.entities[0]);
            test_uint(c10, it.entities[1]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c11, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
        } else {
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c9, it.entities[0]);
            test_uint(c10, it.entities[1]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c11, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(c3, it.entities[1]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c4, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_wildcard_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_set(world, c4, Position, {3, 4});
    ecs_add(world, c4, Bar);

    ecs_set(world, c9, Position, {5, 6});
    ecs_set(world, c10, Position, {6, 7});
    ecs_set(world, c11, Position, {7, 8});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsWildcard) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);

        if (cache_kind == EcsQueryCacheAuto) {
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(c3, it.entities[1]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 1); test_int(p[0].y, 2);
                test_int(p[1].x, 2); test_int(p[1].y, 3);
            }

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c4, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 3); test_int(p[0].y, 4);
            }

            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c9, it.entities[0]);
            test_uint(c10, it.entities[1]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 5); test_int(p[0].y, 6);
                test_int(p[1].x, 6); test_int(p[1].y, 7);
            }

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c11, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 7); test_int(p[0].y, 8);
            }
        } else {
            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c9, it.entities[0]);
            test_uint(c10, it.entities[1]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 5); test_int(p[0].y, 6);
                test_int(p[1].x, 6); test_int(p[1].y, 7);
            }

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c11, it.entities[0]);
            test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 7); test_int(p[0].y, 8);
            }

            test_bool(true, ecs_query_next(&it));
            test_int(2, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(c3, it.entities[1]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 1); test_int(p[0].y, 2);
                test_int(p[1].x, 2); test_int(p[1].y, 3);
            }

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c4, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(ecs_id(Position), ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
            {
                Position *p = ecs_field(&it, Position, 1);
                test_int(p[0].x, 3); test_int(p[0].y, 4);
            }
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

static bool query_skip_builtin(ecs_world_t *world, ecs_iter_t *it) {
    while (ecs_query_next(it)) {
        if (!ecs_table_has_flags(it->table, EcsTableHasBuiltins)) {
            if (!ecs_table_has_id(world, it->table, ecs_childof(EcsFlecs))) {
                return true;
            }
        }
        test_assert(!ecs_table_has_id(world, it->table, EcsNotQueryable));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(it, 0));
    }
    return false;
}

void NonFragmentingChildOf_this_src_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c5 = ecs_new_w_pair(world, EcsChildOf, p_1);

    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c7, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(1, it.count);
        test_uint(c5, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(1, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(false, query_skip_builtin(world, &it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_any_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny) },
                { Foo }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, query_skip_builtin(world, &it));

        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, query_skip_builtin(world, &it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_any_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    /* ecs_entity_t c1 = */ ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    /* ecs_entity_t c5 = */ ecs_new_w_pair(world, EcsChildOf, p_1);

    /* ecs_entity_t c6 = */ ecs_new_w_pair(world, EcsChildOf, p_2);
    /* ecs_entity_t c7 = */ ecs_insert(world, ecs_value(EcsParent, {p_2}));

    /* ecs_entity_t c8 = */ ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_set(world, c2, Position, {1, 2});
    ecs_set(world, c3, Position, {2, 3});
    ecs_set(world, c4, Position, {3, 4});
    ecs_add(world, c4, Bar);

    ecs_set(world, c9, Position, {5, 6});
    ecs_set(world, c10, Position, {6, 7});
    ecs_set(world, c11, Position, {7, 8});
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(EcsAny) },
                { ecs_id(Position) }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(c3, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_int(p[0].x, 1); test_int(p[0].y, 2);
            test_int(p[1].x, 2); test_int(p[1].y, 3);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_int(p[0].x, 3); test_int(p[0].y, 4);
        }

        test_bool(true, query_skip_builtin(world, &it));

        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_int(p[0].x, 5); test_int(p[0].y, 6);
            test_int(p[1].x, 6); test_int(p[1].y, 7);
        }

        test_bool(true, query_skip_builtin(world, &it));

        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_int(p[0].x, 7); test_int(p[0].y, 8);
        }

        test_bool(false, query_skip_builtin(world, &it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_var(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c5 = ecs_new_w_pair(world, EcsChildOf, p_1);

    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Bar);

    {
        ecs_query_t *q = ecs_query(world, {
            .expr = "(ChildOf, $x)",
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(p_3, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(p_3, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(p_3, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(c7, it.entities[1]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(p_2, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(5, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(c4, it.entities[3]);
        test_uint(c5, it.entities[4]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(p_1, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        /* Skip builtin entities */
        while (ecs_query_next(&it)) {
            test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
            test_assert(ecs_childof(ecs_iter_get_var(&it, x_var)) ==
                ecs_field_id(&it, 0));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_set_var(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t p_3 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c5 = ecs_new_w_pair(world, EcsChildOf, p_1);

    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c9 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c10 = ecs_new_w_pair(world, EcsChildOf, p_3);
    ecs_entity_t c11 = ecs_new_w_pair(world, EcsChildOf, p_3);

    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_add(world, c9, Foo);
    ecs_add(world, c10, Foo);
    ecs_add(world, c11, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(ChildOf, $x)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_1);
        test_bool(true, ecs_query_next(&it));
        test_int(5, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(c4, it.entities[3]);
        test_uint(c5, it.entities[4]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(p_1, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_2);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(c7, it.entities[1]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(p_2, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, x_var, p_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(p_3, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c9, it.entities[0]);
        test_uint(c10, it.entities[1]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(p_3, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c11, it.entities[0]);
        test_uint(ecs_childof(p_3), ecs_field_id(&it, 0));
        test_uint(p_3, ecs_iter_get_var(&it, x_var));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child_w_expr(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_set_name(world, p, "p");

    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(ChildOf, p)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_mixed_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_n_children_mixed_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e3, it.entities[1]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(e4, it.entities[1]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_mixed_parents_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_1) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_2) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_n_children_mixed_parents_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_1) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e3, it.entities[0]);
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(p_2) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e4, it.entities[0]);
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_no_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_new_w(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(p) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_new_w(world, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_1_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(p) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(p) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_2_children_mixed_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_n_children_mixed_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_1) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(p_2) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e4, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    /* Skip builtin entities */
    while (ecs_query_next(&it)) {
        test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    /* Skip builtin entities */
    while (ecs_query_next(&it)) {
        test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_mixed_parents_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    /* Skip builtin entities */
    while (ecs_query_next(&it)) {
        test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_n_children_mixed_parents_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(e4, it.entities[1]);
    test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e3, it.entities[1]);
    test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    /* Skip builtin entities */
    while (ecs_query_next(&it)) {
        test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child_w_tag_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_w_tag_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_mixed_parents_w_tag_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);

        if (cache_kind == EcsQueryCacheAuto) {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
        } else {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }
    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_n_children_mixed_parents_w_tag_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        if (cache_kind == EcsQueryCacheAuto) {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e3, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e4, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
        } else {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e2, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e4, it.entities[0]);
            test_uint(ecs_childof(p_2), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e1, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));

            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(e3, it.entities[0]);
            test_uint(ecs_childof(p_1), ecs_field_id(&it, 0));
            test_uint(Foo, ecs_field_id(&it, 1));
            test_bool(true, ecs_field_is_set(&it, 0));
            test_bool(true, ecs_field_is_set(&it, 1));
        }

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_1_child_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_2_children_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_2_children_mixed_parents_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_n_children_mixed_parents_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e4, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_2), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    /* Skip builtin entities */
    while (ecs_query_next(&it)) {
        test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    /* Skip builtin entities */
    while (ecs_query_next(&it)) {
        test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_mixed_parents_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        /* Skip builtin entities */
        while (ecs_query_next(&it)) {
            test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_n_children_mixed_parents_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(4, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(e3, it.entities[2]);
        test_uint(e4, it.entities[3]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));

        /* Skip builtin entities */
        while (ecs_query_next(&it)) {
            test_assert(!ecs_table_has_id(world, it.table, EcsNotQueryable));
            test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        }

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_1_child_w_tag_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_w_tag_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_2_children_mixed_parents_w_tag_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsAny) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }
    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_1_table_n_children_mixed_parents_w_tag_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsAny) }, { Foo }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(4, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(e3, it.entities[2]);
        test_uint(e4, it.entities[3]);
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_2_tables_2_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(p1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_2_tables_n_children_mixed_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t c4 = ecs_new_w_pair(world, EcsChildOf, p1);

    ecs_entity_t c5 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, p2);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Bar);
    ecs_add(world, c5, Foo);
    ecs_add(world, c6, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(p1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(4, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(c3, it.entities[2]);
    test_uint(c4, it.entities[3]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_1_child_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_2_children_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_2_children_mixed_parents_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_1_table_n_children_mixed_parents_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t e4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(EcsAny) }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(4, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(e3, it.entities[2]);
        test_uint(e4, it.entities[3]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_2_tables_childof_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p);
    
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e2, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_2_tables_parent_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e2, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_2_tables_mixed_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);
    ecs_add(world, e2, Bar);
    ecs_add(world, e4, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_2_tables_childof_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p);
    
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e2, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_2_tables_parent_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e2, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_written_2_tables_mixed_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);
    ecs_add(world, e4, Foo);
    ecs_add(world, e2, Bar);
    ecs_add(world, e4, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, Position, {10, 20});

    ecs_entity_t p = ecs_new_w_pair(world, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));    
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_w_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_2, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p[0].x); test_int(20, p[0].y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, Position, {10, 20});
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], parent);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], parent);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], base);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));    
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_w_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_2, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], parent);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_w_component_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, Position, {10, 20});
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);

    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p[0].x); test_int(20, p[0].y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p[0].x); test_int(20, p[0].y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_2 : c_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], cache_kind == EcsQueryCacheAuto ? c_1 : c_2);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c_1, Bar);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(c_1, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_w_component_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_set(world, c_1, Position, {10, 20});
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(c_1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_from_child_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_lvl_children_from_child_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c_1, Bar);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(c_1, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_w_component_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_set(world, c_1, Position, {10, 20});
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(c_1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_from_child_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(b, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_lvl_children_from_child_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_1_table_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(p_1, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(p_2, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(p_3, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_2_tables_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(p_1, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(p_2, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(p_3, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_single_child_w_recycled_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);

    ecs_entity_t e_old = ecs_new(world);
    ecs_delete(world, e_old);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    test_assert((uint32_t)c_1 == e_old);
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_childof(p_1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_single_child_after_two_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_childof(p_1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(it.entities[0], c_1);
        test_uint(it.entities[1], c_2);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c_2);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(it.entities[0], c_1);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_single_child_after_two_children_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_childof(p_1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(it.entities[0], c_1);
        test_uint(it.entities[1], c_2);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(it.entities[0], c_2);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_single_child_after_two_children_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);
    ecs_add(world, c_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_childof(p_1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(it.entities[0], c_1);
        test_uint(it.entities[1], c_2);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c_2);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(it.entities[0], c_1);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_single_child_after_two_children_4(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_insert(world, ecs_value(EcsParent, {p_2}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);
    ecs_add(world, c_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_childof(p_1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(it.entities[0], c_1);
        test_uint(it.entities[1], c_2);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, c_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(it.entities[0], c_2);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(p_1), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_1_table_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(3, it.count);
    test_uint(it.entities[0], p_1);
    test_uint(it.entities[1], p_2);
    test_uint(it.entities[2], p_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(p_1, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(p_2, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(p_3, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_2_tables_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(3, it.count);
    test_uint(it.entities[0], p_1);
    test_uint(it.entities[1], p_2);
    test_uint(it.entities[2], p_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(p_1, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(p_2, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(p_3, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, Position, {10, 20});

    ecs_entity_t p = ecs_new_w_pair(world, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));    
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));    
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_w_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_2, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p[0].x); test_int(20, p[0].y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, Position, {10, 20});
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, b, Foo);
    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0)); 
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0)); 
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Foo);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], parent);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Foo);
    ecs_set(world, parent, Position, {10, 20});
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], parent);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_w_component_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);
    ecs_set(world, base, Position, {10, 20});
    ecs_entity_t parent = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add(world, parent, Foo);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], base);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));    
    test_int(2, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(it.entities[1], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_w_owned(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_2, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_add(world, parent, Foo);
    ecs_add(world, parent, Bar);
    ecs_add_pair(world, p, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], parent);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Foo);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_w_component_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_set(world, b, Position, {10, 20});
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);

    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);
    ECS_TAG(world, Foo);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_add(world, p, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_set(world, p, Position, {10, 20});
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], p);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p[0].x); test_int(20, p[0].y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p[0].x); test_int(20, p[0].y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, b, Foo);
    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t p = ecs_new(world);
    ecs_add_pair(world, p, EcsIsA, b);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, b, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c_1, Bar);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(c_1, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_w_component_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_set(world, c_1, Position, {10, 20});
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(c_1, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_from_child_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_lvl_children_from_child_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c_1, Bar);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(c_1, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_w_component_from_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_set(world, c_1, Position, {10, 20});
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(c_1, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(10, p->x);
        test_int(20, p->y);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_from_child_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, b, Foo);
    ecs_add(world, p, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], gc_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_lvl_children_from_child_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsDontInherit);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add(world, b, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add_pair(world, c_1, EcsIsA, b);
    ecs_add_id(world, c_1, EcsOrderedChildren);
    ecs_entity_t gc_1 = ecs_insert(world, ecs_value(EcsParent, {c_1}));

    ecs_add(world, b, Foo);
    ecs_add(world, c_1, Foo);
    ecs_add(world, gc_1, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], b);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_1_table_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_1, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_2, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_3, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_2_tables_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_1, Hello);

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_1, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_2, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_3, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_1_table_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, p_1, Foo);
    ecs_add(world, p_2, Foo);
    ecs_add(world, p_3, Foo);

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(3, it.count);
    test_uint(it.entities[0], p_1);
    test_uint(it.entities[1], p_2);
    test_uint(it.entities[2], p_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_1, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_2, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_3, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_2_tables_3_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_entity_t p_1 = ecs_new_w(world, Bar);
    ecs_entity_t p_2 = ecs_new_w(world, Bar);
    ecs_entity_t p_3 = ecs_new_w(world, Bar);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_3}));

    ecs_add(world, c_1, Hello);

    ecs_add(world, p_1, Foo);
    ecs_add(world, p_2, Foo);
    ecs_add(world, p_3, Foo);

    ecs_add(world, c_1, Foo);
    ecs_add(world, c_2, Foo);
    ecs_add(world, c_3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { .id = Bar, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(3, it.count);
    test_uint(it.entities[0], p_1);
    test_uint(it.entities[1], p_2);
    test_uint(it.entities[2], p_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_1);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_1, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));
    
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_2);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_2, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(it.entities[0], c_3);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p_3, ecs_field_src(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_w_tag_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e0, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_tag_w_self_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e3 : e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e1 : e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(cache_kind == EcsQueryCacheAuto ? e2 : e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_w_tag_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e0, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10); test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(parent_a) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_3, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_b), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_4, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_b), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_3, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_4, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);
    ecs_add(world, child_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(parent_a) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_wildcard_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);
    ecs_add(world, child_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_3, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_4, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_any_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);
    ecs_add(world, child_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsAny) }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_3, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_4, it.entities[0]);
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);
    ecs_add(world, child_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_a) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);
    ecs_add(world, child_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, parent_a), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, parent_b), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_4, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, parent_b), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_1 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t child_2 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_3 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t child_4 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));

    ecs_add(world, child_1, Foo);
    ecs_add(world, child_2, Foo);
    ecs_add(world, child_3, Foo);
    ecs_add(world, child_4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsAny) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_a);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, parent_b);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_1);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_2);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_3);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, child_4);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child_4, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_pair(EcsChildOf, EcsWildcard), ecs_field_id(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_up_w_tag_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(e0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_tag_w_self_up_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_ccc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_ccp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_cpc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_cpp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_pcc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_pcp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_ppc(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_self_up_w_tag_w_3_levels_ppp(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    test_uint(e0, ecs_get_target_for(world, e1, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e2, EcsChildOf, Position));
    test_uint(e0, ecs_get_target_for(world, e3, EcsChildOf, Position));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e0);
        test_bool(true, ecs_query_next(&it));
        test_uint(e0, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(true, ecs_query_next(&it));
        test_uint(e1, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_uint(e2, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    } {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e3);
        test_bool(true, ecs_query_next(&it));
        test_uint(e3, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_2_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_set(world, parent, Velocity, {1, 2});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_2_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_set(world, parent, Velocity, {1, 2});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsSelf | EcsUp },
            { ecs_id(Velocity), .src.id = EcsSelf | EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_2_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_set(world, parent, Velocity, {1, 2});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_add(world, parent, Bar);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Bar);

    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Bar },
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(parent, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(parent, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_2_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {10, 20});
    ecs_set(world, parent, Velocity, {1, 2});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_add(world, parent, Bar);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Bar);

    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Bar },
            { ecs_id(Position), .src.id = EcsSelf | EcsUp },
            { ecs_id(Velocity), .src.id = EcsSelf | EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(0, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(parent, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(parent, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_2_up_different_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t root = ecs_new(world);
    ecs_set(world, root, Velocity, {1, 2});

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_set(world, parent, Position, {10, 20});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(root, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(root, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_2_self_up_different_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t root = ecs_new(world);
    ecs_set(world, root, Velocity, {1, 2});

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_set(world, parent, Position, {10, 20});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsSelf | EcsUp },
            { ecs_id(Velocity), .src.id = EcsSelf | EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(root, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }
    
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(root, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(root, ecs_field_src(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 1);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_2_up_different_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t root = ecs_new(world);
    ecs_set(world, root, Velocity, {1, 2});

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_set(world, parent, Position, {10, 20});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_add(world, root, Bar);
    ecs_add(world, parent, Bar);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Bar);

    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Bar },
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(root, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(root, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_2_self_up_different_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t root = ecs_new(world);
    ecs_set(world, root, Velocity, {1, 2});

    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
    ecs_set(world, parent, Position, {10, 20});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_add(world, root, Bar);
    ecs_add(world, parent, Bar);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Bar);

    ecs_add(world, c3, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Bar },
            { ecs_id(Position), .src.id = EcsSelf | EcsUp },
            { ecs_id(Velocity), .src.id = EcsSelf | EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(root, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(root, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(root, ecs_field_src(&it, 2));
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root_a = ecs_new(world);
    ecs_entity_t root_b = ecs_new(world);

    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, root_b);
    ecs_entity_t parent_d = ecs_insert(world, ecs_value(EcsParent, {root_b}));

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t c4 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t c5 = ecs_insert(world, ecs_value(EcsParent, {parent_c}));
    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, parent_c);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {parent_d}));
    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, parent_d);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(root_a), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(parent_a, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(parent_a, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(parent_b, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(parent_b, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(root_b), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c5, it.entities[0]);
        test_uint(parent_c, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(parent_c, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(parent_d, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(parent_d, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_d), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root_a = ecs_new(world);
    ecs_entity_t root_b = ecs_new(world);

    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, root_b);
    ecs_entity_t parent_d = ecs_insert(world, ecs_value(EcsParent, {root_b}));

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t c4 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t c5 = ecs_insert(world, ecs_value(EcsParent, {parent_c}));
    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, parent_c);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {parent_d}));
    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, parent_d);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(root_a), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent_a, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(parent_a, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(parent_a, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent_b, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(parent_b, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(parent_b, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(root_b), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent_c, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c5, it.entities[0]);
        test_uint(parent_c, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(parent_c, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent_d, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(parent_d, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(parent_d, ecs_field_src(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c5, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_d), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_d), ecs_field_id(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(ecs_childof(parent_d), ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t root_a = ecs_new(world);
    ecs_entity_t root_b = ecs_new(world);

    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, root_b);
    ecs_entity_t parent_d = ecs_insert(world, ecs_value(EcsParent, {root_b}));

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t c4 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t c5 = ecs_insert(world, ecs_value(EcsParent, {parent_c}));
    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, parent_c);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {parent_d}));
    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, parent_d);

    ecs_add(world, root_a, Foo);
    ecs_add(world, root_b, Foo);

    ecs_add(world, parent_a, Foo);
    ecs_add(world, parent_b, Foo);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c5, Foo);
    ecs_add(world, c6, Foo);
    ecs_add(world, c7, Foo);
    ecs_add(world, c8, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(root_a), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_a, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_b, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_a, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_b, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(root_b), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c5, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_c, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_d, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_c, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_d, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_d), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_self_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t root_a = ecs_new(world);
    ecs_entity_t root_b = ecs_new(world);

    ecs_entity_t parent_a = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t parent_b = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    ecs_entity_t parent_c = ecs_new_w_pair(world, EcsChildOf, root_b);
    ecs_entity_t parent_d = ecs_insert(world, ecs_value(EcsParent, {root_b}));

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t c4 = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_entity_t c5 = ecs_insert(world, ecs_value(EcsParent, {parent_c}));
    ecs_entity_t c6 = ecs_new_w_pair(world, EcsChildOf, parent_c);
    ecs_entity_t c7 = ecs_insert(world, ecs_value(EcsParent, {parent_d}));
    ecs_entity_t c8 = ecs_new_w_pair(world, EcsChildOf, parent_d);

    ecs_add(world, root_a, Foo);
    ecs_add(world, root_b, Foo);

    ecs_add(world, parent_a, Foo);
    ecs_add(world, parent_b, Foo);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c5, Foo);
    ecs_add(world, c6, Foo);
    ecs_add(world, c7, Foo);
    ecs_add(world, c8, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(root_a), .src.id = EcsSelf | EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent_a, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent_b, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_a, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_b, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_a, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_b, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_a), ecs_field_id(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(root_b), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c5, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_c, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c7, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_d, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c6, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_c, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c8, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(parent_d, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(root_b), ecs_field_id(&it, 1));

        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_d), .src.id = EcsUp }},
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_this_childof_w_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_enable(world, c1, false);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_enable(world, c1, true);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_enable(world, c2, false);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_enable(world, c1, false);
        ecs_enable(world, c3, false);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_childof_w_disabled_match_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .flags = EcsQueryMatchDisabled,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_enable(world, c2, false);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_w_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_enable(world, c1, false);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c1);
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c2);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }
        
        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c3);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c3, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_w_disabled_match_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .flags = EcsQueryMatchDisabled,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_enable(world, c1, false);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c1);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c1, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c2);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c3);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c3, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_childof_w_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_add_id(world, c1, EcsPrefab);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c2, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_remove_id(world, c1, EcsPrefab);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_add_id(world, c2, EcsPrefab);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c3, it.entities[0]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_add_id(world, c1, EcsPrefab);
        ecs_add_id(world, c3, EcsPrefab);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_childof_w_prefab_match_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .flags = EcsQueryMatchPrefab,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_add_id(world, c2, EcsPrefab);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c3, it.entities[2]);
        test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_w_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_add_id(world, c1, EcsPrefab);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c1);
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c2);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }
        
        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c3);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c3, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_set_childof_w_prefab_match_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }},
        .flags = EcsQueryMatchPrefab,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_add_id(world, c1, EcsPrefab);

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c1);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c1, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c2);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c2, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }

        {
            ecs_iter_t it = ecs_query_iter(world, q);
            ecs_iter_set_var(&it, 0, c3);
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c3, it.entities[0]);
            test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
            test_uint(0, ecs_field_src(&it, 0));
            test_bool(false, ecs_query_next(&it));
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });
    
    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t c1 = ecs_new(world);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_optional_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });
    
    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_entity_t p3 = ecs_new(world);

    ecs_entity_t c1 = ecs_new(world);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p3, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_optional_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_COMPONENT(world, Position);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_entity_t p3 = ecs_new(world);

    ecs_entity_t c1 = ecs_new(world);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p3, NULL);
    ecs_entity_t c5 = ecs_new(world);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c5, Foo);
    ecs_add(world, c5, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });
    
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c5, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsSelf | EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t c1 = ecs_new(world);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_optional_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsSelf | EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });
    
    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_entity_t p3 = ecs_new(world);

    ecs_entity_t c1 = ecs_new(world);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p3, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_optional_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsSelf | EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });
    
    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_entity_t p3 = ecs_new(world);

    ecs_entity_t c1 = ecs_new(world);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c5 = ecs_new_w_parent(world, p3, NULL);

    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_add(world, c5, Foo);

    ecs_set(world, c4, Position, {50, 60});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c5, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_query_parent_in_on_add_parent_observer(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t parent = ecs_entity(world, { .name = "Parent" });
    ecs_set(world, parent, Position, {1.0f, 2.0f});

    g_query = ecs_query(world, {
        .terms = {
            { .id = ecs_id(EcsParent), .src.id = EcsSelf },
            { .id = ecs_id(Position),  .src.id = EcsUp, .trav = EcsChildOf }
        },
        .cache_kind = cache_kind
    });

    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(EcsParent) }},
        .events = { EcsOnAdd },
        .callback = OnParentAdd
    });

    ecs_entity_t child = ecs_new_w_parent(world, parent, "Child");
    test_assert(child != 0);
    test_assert(ecs_get_parent(world, child) == parent);

    ecs_query_fini(g_query);
    g_query = NULL;

    ecs_fini(world);
}

void NonFragmentingChildOf_up_query_cache_stale_table_after_shrink(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Foo, .src.id = EcsUp, .trav = EcsChildOf },
            { .id = Foo, .src.id = EcsSelf, .oper = EcsNot }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_set(world, child, Position, {1, 2});

    ecs_remove(world, parent, Foo);
    ecs_add(world, parent, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, child);
    ecs_shrink(world);

    int32_t i;
    for (i = 0; i < 8; i ++) {
        ecs_entity_t tag = ecs_new(world);
        ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {parent}));
        ecs_add_id(world, c, tag);
    }

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            count += it.count;
        }
        test_int(count, 8);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_not_up_cached_rematch_after_remove_from_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf },
            { .id = Foo, .src.id = EcsSelf|EcsUp, .trav = EcsChildOf,
              .oper = EcsNot }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_set(world, child, Position, {1, 2});

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            count += it.count;
        }
        test_int(count, 0);
    }

    ecs_remove(world, parent, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_not_up_uncached_mixed_parents(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf },
            { .id = Foo, .src.id = EcsSelf|EcsUp, .trav = EcsChildOf,
              .oper = EcsNot }
        },
        .cache_kind = EcsQueryCacheNone
    });
    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Foo);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_set(world, c1, Position, {1, 2});
    ecs_set(world, c2, Position, {3, 4});

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            count += it.count;
        }
        test_int(count, 0);
    }

    ecs_remove(world, p1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c1, it.entities[0]);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_not_can_toggle_parents_in_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_id(world, Bar, EcsCanToggle);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new_w(world, Bar);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { Bar, .src.id = EcsUp, .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_not_dont_fragment_parents_in_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_id(world, Bar, EcsDontFragment);

    ecs_entity_t p1 = ecs_new_w(world, Bar);
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { Bar, .src.id = EcsUp, .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_optional_up_set_var_2nd_child(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {1, 2});

    ecs_entity_t c1 = ecs_new_w_parent(world, parent, NULL);
    ecs_add_id(world, c1, Tag);
    ecs_entity_t c2 = ecs_new_w_parent(world, parent, NULL);
    ecs_add_id(world, c2, Tag);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag, ?Position(up)",
        .cache_kind = EcsQueryCacheAuto });
    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, c1);
        test_bool(true, ecs_query_next(&it));
        test_uint(c1, it.entities[0]);
        ecs_iter_fini(&it);
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, c2);
        test_bool(true, ecs_query_next(&it));
        test_uint(c2, it.entities[0]);
        ecs_iter_fini(&it);
    }

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_var_filter_parent_multi_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo($p), Bar, ChildOf($this, $p)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int p_var = ecs_query_find_var(q, "p");
    test_assert(p_var != -1);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t p3 = ecs_new(world);
    ecs_add(world, p1, Foo);
    ecs_add(world, p2, Foo);

    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p3, NULL);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Bar);
    ecs_add(world, c4, Bar);

    int32_t count = 0;
    bool found_c1 = false, found_c2 = false, found_c3 = false;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            test_assert(e != c4);
            test_uint(ecs_get_parent(world, e), ecs_iter_get_var(&it, p_var));
            found_c1 |= e == c1;
            found_c2 |= e == c2;
            found_c3 |= e == c3;
            count ++;
        }
    }
    test_int(count, 3);
    test_bool(found_c1, true);
    test_bool(found_c2, true);
    test_bool(found_c3, true);

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_var_doesnt_match_root(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Likes);

    ecs_entity_t p = ecs_entity(world, { .name = "P" });
    ecs_entity_t c = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c, Foo);
    ecs_entity_t root_ent = ecs_entity(world, { .name = "RootEnt" });
    ecs_add(world, root_ent, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .expr = "ChildOf($this, $x), Foo",
            .cache_kind = cache_kind
        });
        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_iter_get_var(&it, x_var));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_entity_t a = ecs_new_w(world, Foo);
        ecs_add_pair(world, a, Likes, a);

        ecs_query_t *q = ecs_query(world, {
            .expr = "Likes($this, $x) || ChildOf($this, $x), Foo",
            .cache_kind = cache_kind
        });
        test_assert(q != NULL);

        int x_var = ecs_query_find_var(q, "x");
        test_assert(x_var != -1);

        ecs_iter_t it = ecs_query_iter(world, q);
        if (cache_kind == EcsQueryCacheDefault) {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(a, it.entities[0]);
            test_uint(a, ecs_iter_get_var(&it, x_var));
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c, it.entities[0]);
            test_uint(p, ecs_iter_get_var(&it, x_var));
        } else {
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(c, it.entities[0]);
            test_uint(p, ecs_iter_get_var(&it, x_var));
            test_bool(true, ecs_query_next(&it));
            test_int(1, it.count);
            test_uint(a, it.entities[0]);
            test_uint(a, ecs_iter_get_var(&it, x_var));
        }
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_var_direct_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo($p), Bar, ChildOf($this, $p)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int p_var = ecs_query_find_var(q, "p");
    test_assert(p_var != -1);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_add(world, p1, Foo);
    ecs_add(world, p2, Foo);

    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p2, NULL);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            test_assert(e == c1 || e == c2);
            test_uint(ecs_get_parent(world, e), ecs_iter_get_var(&it, p_var));
            count ++;
        }
    }
    test_int(count, 2);

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_var_parent_term_last(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, ChildOf($this, $p), Foo($p)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int p_var = ecs_query_find_var(q, "p");
    test_assert(p_var != -1);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Foo);
    ecs_entity_t p3 = ecs_new(world);

    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p3, NULL);
    ecs_add(world, c1, Bar);
    ecs_add(world, c2, Bar);
    ecs_add(world, c3, Bar);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            test_assert(e == c1 || e == c2);
            test_uint(ecs_get_parent(world, e), ecs_iter_get_var(&it, p_var));
            count ++;
        }
    }
    test_int(count, 2);

    ecs_query_fini(q);
    ecs_fini(world);
}

static bool find_var_src_result(
    ecs_world_t *world,
    ecs_query_t *q,
    int x_var,
    ecs_entity_t x,
    ecs_entity_t *src_out,
    ecs_id_t *id_out)
{
    bool found = false;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_int(0, it.count);
        test_bool(true, ecs_field_is_set(&it, 0));
        if (ecs_iter_get_var(&it, x_var) == x) {
            test_bool(false, found);
            found = true;
            *src_out = ecs_field_src(&it, 0);
            *id_out = ecs_field_id(&it, 0);
        }
    }
    return found;
}

static void var_src_childof_tgt_no_match(
    const char *expr)
{
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e_1 = ecs_new(world);
    ecs_entity_t e_2 = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = expr,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_entity_t src = 0;
    ecs_id_t id = 0;
    test_bool(false, find_var_src_result(world, q, x_var, e_1, &src, &id));
    test_bool(false, find_var_src_result(world, q, x_var, e_2, &src, &id));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        if (ecs_query_next(&it)) {
            ecs_iter_fini(&it);
        }
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_wildcard_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x, *)");
}

void NonFragmentingChildOf_var_src_childof_any_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x, _)");
}

void NonFragmentingChildOf_var_src_self_childof_wildcard_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x|self, *)");
}

void NonFragmentingChildOf_var_src_self_childof_any_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x|self, _)");
}

void NonFragmentingChildOf_var_src_up_childof_wildcard_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x|up, *)");
}

void NonFragmentingChildOf_var_src_up_childof_any_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x|up, _)");
}

void NonFragmentingChildOf_var_src_self_up_childof_wildcard_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x|self|up, *)");
}

void NonFragmentingChildOf_var_src_self_up_childof_any_no_match(void) {
    var_src_childof_tgt_no_match("ChildOf($x|self|up, _)");
}

static void var_src_self_childof_tgt(
    const char *expr,
    bool any)
{
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_1}));
    ecs_entity_t c_3 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t c_4 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t c_5 = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = expr,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_entity_t src = 0;
    ecs_id_t id = 0;

    test_bool(true, find_var_src_result(world, q, x_var, c_1, &src, &id));
    test_uint(c_1, src);
    test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_1), id);

    test_bool(true, find_var_src_result(world, q, x_var, c_2, &src, &id));
    test_uint(c_2, src);
    test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_1), id);

    test_bool(true, find_var_src_result(world, q, x_var, c_3, &src, &id));
    test_uint(c_3, src);
    test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_2), id);

    test_bool(true, find_var_src_result(world, q, x_var, c_4, &src, &id));
    test_uint(c_4, src);
    test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_2), id);

    test_bool(false, find_var_src_result(world, q, x_var, c_5, &src, &id));
    test_bool(false, find_var_src_result(world, q, x_var, p_1, &src, &id));
    test_bool(false, find_var_src_result(world, q, x_var, p_2, &src, &id));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_wildcard(void) {
    var_src_self_childof_tgt("ChildOf($x, *)", false);
}

void NonFragmentingChildOf_var_src_childof_any(void) {
    var_src_self_childof_tgt("ChildOf($x, _)", true);
}

void NonFragmentingChildOf_var_src_self_childof_wildcard(void) {
    var_src_self_childof_tgt("ChildOf($x|self, *)", false);
}

void NonFragmentingChildOf_var_src_self_childof_any(void) {
    var_src_self_childof_tgt("ChildOf($x|self, _)", true);
}

static void var_src_up_childof_tgt(
    const char *expr,
    bool self,
    bool any)
{
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c_2 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t gc_1 = ecs_new_w_pair(world, EcsChildOf, c_1);
    ecs_entity_t gc_2 = ecs_new_w_pair(world, EcsChildOf, c_2);
    ecs_entity_t e = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = expr,
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_entity_t src = 0;
    ecs_id_t id = 0;

    test_bool(self, find_var_src_result(world, q, x_var, c_1, &src, &id));
    if (self) {
        test_uint(c_1, src);
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_1), id);
    }

    test_bool(self, find_var_src_result(world, q, x_var, c_2, &src, &id));
    if (self) {
        test_uint(c_2, src);
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_2), id);
    }

    test_bool(true, find_var_src_result(world, q, x_var, gc_1, &src, &id));
    if (self) {
        test_uint(gc_1, src);
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(c_1), id);
    } else {
        test_uint(c_1, src);
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_1), id);
    }

    test_bool(true, find_var_src_result(world, q, x_var, gc_2, &src, &id));
    if (self) {
        test_uint(gc_2, src);
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(c_2), id);
    } else {
        test_uint(c_2, src);
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_2), id);
    }

    test_bool(false, find_var_src_result(world, q, x_var, e, &src, &id));
    test_bool(false, find_var_src_result(world, q, x_var, p_1, &src, &id));
    test_bool(false, find_var_src_result(world, q, x_var, p_2, &src, &id));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_up_childof_wildcard(void) {
    var_src_up_childof_tgt("ChildOf($x|up, *)", false, false);
}

void NonFragmentingChildOf_var_src_up_childof_any(void) {
    var_src_up_childof_tgt("ChildOf($x|up, _)", false, true);
}

void NonFragmentingChildOf_var_src_self_up_childof_wildcard(void) {
    var_src_up_childof_tgt("ChildOf($x|self|up, *)", true, false);
}

void NonFragmentingChildOf_var_src_self_up_childof_any(void) {
    var_src_up_childof_tgt("ChildOf($x|self|up, _)", true, true);
}

static void fixed_src_self_up_childof_tgt(
    ecs_entity_t tgt)
{
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_entity_t c_1 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c_2 = ecs_insert(world, ecs_value(EcsParent, {p_2}));
    ecs_entity_t gc_1 = ecs_new_w_pair(world, EcsChildOf, c_1);
    bool any = tgt == EcsAny;

    int32_t i;
    for (i = 0; i < 128; i ++) {
        ecs_entity_t e = ecs_new(world);

        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(tgt), .src.id = e|EcsSelf|EcsUp }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(tgt), .src.id = p_1|EcsSelf|EcsUp }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(tgt), .src.id = c_1|EcsSelf|EcsUp }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_1, ecs_field_src(&it, 0));
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_1), 
            ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(tgt), .src.id = c_2|EcsSelf|EcsUp }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(c_2, ecs_field_src(&it, 0));
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(p_2), 
            ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {
                { ecs_childof(tgt), .src.id = gc_1|EcsSelf|EcsUp }
            },
            .cache_kind = cache_kind
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(gc_1, ecs_field_src(&it, 0));
        test_uint(any ? ecs_childof(EcsWildcard) : ecs_childof(c_1), 
            ecs_field_id(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_self_up_childof_wildcard(void) {
    fixed_src_self_up_childof_tgt(EcsWildcard);
}

void NonFragmentingChildOf_fixed_src_self_up_childof_any(void) {
    fixed_src_self_up_childof_tgt(EcsAny);
}

void NonFragmentingChildOf_fixed_src_self_up_childof_wildcard_expr(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e_1 = ecs_entity(world, { .name = "e_1" });
    ecs_entity_t e_2 = ecs_entity(world, { .name = "e_2" });

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf(e_1|self|up, *)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_pair(world, e_1, EcsChildOf, e_2);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e_1, ecs_field_src(&it, 0));
        test_uint(ecs_childof(e_2), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_fixed_src_self_up_childof_any_expr(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t e_1 = ecs_entity(world, { .name = "e_1" });
    ecs_entity_t e_2 = ecs_entity(world, { .name = "e_2" });

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf(e_1|self|up, _)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_pair(world, e_1, EcsChildOf, e_2);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e_1, ecs_field_src(&it, 0));
        test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_parent_ordered_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_entity(world, { .name = "p_1" });
    ecs_entity_t p_2 = ecs_entity(world, { .name = "p_2" });
    ecs_add_id(world, p_1, EcsOrderedChildren);
    ecs_add_id(world, p_2, EcsOrderedChildren);
    ecs_entity_t c_1 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c_2 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c_3 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t e = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf($x, p_1)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_entity_t src = 0;
    ecs_id_t id = 0;

    test_bool(true, find_var_src_result(world, q, x_var, c_1, &src, &id));
    test_uint(c_1, src);
    test_uint(ecs_childof(p_1), id);

    test_bool(true, find_var_src_result(world, q, x_var, c_2, &src, &id));
    test_uint(c_2, src);
    test_uint(ecs_childof(p_1), id);

    test_bool(false, find_var_src_result(world, q, x_var, c_3, &src, &id));
    test_bool(false, find_var_src_result(world, q, x_var, e, &src, &id));

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            count ++;
        }
        test_int(2, count);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_var_src_childof_wildcard_ordered_children(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p_1 = ecs_new(world);
    ecs_entity_t p_2 = ecs_new(world);
    ecs_add_id(world, p_1, EcsOrderedChildren);
    ecs_entity_t c_1 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c_2 = ecs_new_w_pair(world, EcsChildOf, p_1);
    ecs_entity_t c_3 = ecs_new_w_pair(world, EcsChildOf, p_2);
    ecs_entity_t e = ecs_new(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = "ChildOf($x, *)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int x_var = ecs_query_find_var(q, "x");
    test_assert(x_var != -1);

    ecs_entity_t src = 0;
    ecs_id_t id = 0;

    test_bool(true, find_var_src_result(world, q, x_var, c_1, &src, &id));
    test_uint(c_1, src);
    test_uint(ecs_childof(p_1), id);

    test_bool(true, find_var_src_result(world, q, x_var, c_2, &src, &id));
    test_uint(c_2, src);
    test_uint(ecs_childof(p_1), id);

    test_bool(true, find_var_src_result(world, q, x_var, c_3, &src, &id));
    test_uint(c_3, src);
    test_uint(ecs_childof(p_2), id);

    test_bool(false, find_var_src_result(world, q, x_var, e, &src, &id));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_not_childof_self_up_w_not_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_entity_t c3 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_entity_t c4 = ecs_insert(world, ecs_value(EcsParent, {p2}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(EcsFlecs), .oper = EcsNot, .src.id = EcsSelf|EcsUp },
            { EcsModule, .oper = EcsNot, .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    int32_t p1_count = 0, p2_count = 0;
    int32_t c1_count = 0, c2_count = 0, c3_count = 0, c4_count = 0;

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            ecs_entity_t e = it.entities[i];
            test_uint(ecs_childof(EcsFlecs), ecs_field_id(&it, 0));
            test_uint(EcsModule, ecs_field_id(&it, 1));
            test_uint(0, ecs_field_src(&it, 0));
            test_uint(0, ecs_field_src(&it, 1));
            if (e == p1) p1_count ++;
            if (e == p2) p2_count ++;
            if (e == c1) c1_count ++;
            if (e == c2) c2_count ++;
            if (e == c3) c3_count ++;
            if (e == c4) c4_count ++;
        }
    }

    test_int(1, p1_count);
    test_int(1, p2_count);
    test_int(1, c1_count);
    test_int(1, c2_count);
    test_int(1, c3_count);
    test_int(1, c4_count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_2_up_parents_in_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_set(world, p1, Velocity, {1, 2});

    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_set(world, p2, Velocity, {3, 4});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(p1, ecs_field_src(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(p2, ecs_field_src(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 30); test_int(p->y, 40);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 3); test_int(v->y, 4);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_2_self_up_parents_in_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_set(world, p1, Velocity, {1, 2});

    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_set(world, p2, Velocity, {3, 4});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsSelf|EcsUp },
            { ecs_id(Velocity), .src.id = EcsSelf|EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(p1, ecs_field_src(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(p2, ecs_field_src(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 30); test_int(p->y, 40);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 3); test_int(v->y, 4);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_optional_up_parents_in_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_set(world, p1, Velocity, {1, 2});

    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});
    ecs_set(world, p2, Velocity, {3, 4});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(p1, ecs_field_src(&it, 2));
    test_bool(true, ecs_field_is_set(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 10); test_int(p->y, 20);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 1); test_int(v->y, 2);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(p2, ecs_field_src(&it, 2));
    test_bool(true, ecs_field_is_set(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 30); test_int(p->y, 40);
        Velocity *v = ecs_field(&it, Velocity, 2);
        test_int(v->x, 3); test_int(v->y, 4);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_not_up_parents_in_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_set(world, p1, Position, {10, 20});
    ecs_set(world, p1, Velocity, {1, 2});

    ecs_entity_t p2 = ecs_new(world);
    ecs_set(world, p2, Position, {30, 40});

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp, .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 1));
    test_bool(false, ecs_field_is_set(&it, 2));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_int(p->x, 30); test_int(p->y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_or_up_terms_no_match(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Mesh);
    ECS_TAG(world, DynA);
    ECS_TAG(world, DynB);

    ecs_entity_t other = ecs_new_w(world, DynA);
    ecs_entity_t root = ecs_new(world);
    ecs_entity_t mid = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_add(world, mid, Mesh);
    ecs_entity_t leaf = ecs_insert(world, ecs_value(EcsParent, {mid}));
    ecs_add(world, leaf, Mesh);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Mesh, DynA(self|up) || DynB(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    test_assert(ecs_is_alive(world, other));

    ecs_fini(world);
}

void NonFragmentingChildOf_or_up_terms_match_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Mesh);
    ECS_TAG(world, DynA);
    ECS_TAG(world, DynB);

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t mid = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_add(world, mid, Mesh);
    ecs_entity_t leaf = ecs_insert(world, ecs_value(EcsParent, {mid}));
    ecs_add(world, leaf, Mesh);
    ecs_entity_t loose = ecs_new_w(world, Mesh);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Mesh, DynA(self|up) || DynB(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, root, DynB);

    {
        int32_t count = 0;
        bool mid_found = false, leaf_found = false;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                test_assert(it.entities[i] != loose);
                mid_found |= it.entities[i] == mid;
                leaf_found |= it.entities[i] == leaf;
                count ++;
            }
        }
        test_int(2, count);
        test_bool(true, mid_found);
        test_bool(true, leaf_found);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_sparse_parent_across_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t parent = ecs_new(world);
    ecs_delete(world, parent);
    parent = ecs_new(world);
    test_assert(parent >> 32);
    ecs_entity_t other = ecs_new(world);
    ecs_entity_t children[4];
    children[0] = ecs_new_w_parent(world, parent, NULL);
    children[1] = ecs_new_w_parent(world, parent, NULL);
    children[2] = ecs_new_w_parent(world, parent, NULL);
    children[3] = ecs_new_w_pair(world, EcsChildOf, parent);

    int32_t i;
    for (i = 0; i < 4; i ++) {
        ecs_add(world, children[i], Foo);
    }
    ecs_add(world, children[2], Bar);

    for (i = 0; i < 12; i ++) {
        ecs_entity_t child = ecs_new_w_parent(world, other, NULL);
        ecs_add(world, child, Foo);
        if (i >= 6) {
            ecs_add(world, child, Bar);
        }
    }

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    uint32_t seen = 0;
    while (ecs_query_next(&it)) {
        test_uint(ecs_field_id(&it, 1), ecs_childof(parent));
        int32_t j;
        for (j = 0; j < it.count; j ++) {
            for (i = 0; i < 4; i ++) {
                if (it.entities[j] == children[i]) {
                    test_assert(!(seen & (1u << i)));
                    seen |= 1u << i;
                    break;
                }
            }
            test_assert(i < 4);
        }
    }
    test_uint(seen, 15);

    ecs_table_t *table = ecs_get_table(world, children[0]);
    it = ecs_query_iter(world, q);
    ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){
        .table = table, .offset = 1, .count = 5
    });
    seen = 0;
    while (ecs_query_next(&it)) {
        test_int(it.count, 1);
        test_assert(it.offset >= 1);
        test_assert(it.offset < 6);
        test_uint(it.entities[0], children[1]);
        seen ++;
    }
    test_uint(seen, 1);

    it = ecs_query_iter(world, q);
    ecs_iter_set_var_as_range(&it, 0, &(ecs_table_range_t){
        .table = table, .offset = 0, .count = 2
    });
    seen = 0;
    while (ecs_query_next(&it)) {
        test_int(it.count, 2);
        test_uint(it.entities[0], children[0]);
        test_uint(it.entities[1], children[1]);
        seen ++;
    }
    test_uint(seen, 1);

    ecs_query_fini(q);
    ecs_fini(world);
}

static int compare_parent_child_position(
    ecs_entity_t e1,
    const void *p1,
    ecs_entity_t e2,
    const void *p2)
{
    (void)e1;
    (void)e2;
    const Position *a = p1;
    const Position *b = p2;
    return (a->x > b->x) - (a->x < b->x);
}

void NonFragmentingChildOf_sparse_parent_order_by(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t other = ecs_new(world);
    ecs_entity_t children[3];
    int32_t i;
    for (i = 0; i < 3; i ++) {
        children[i] = ecs_new_w_parent(world, parent, NULL);
        ecs_set(world, children[i], Position, {3 - i, 0});
    }
    for (i = 0; i < 8; i ++) {
        ecs_entity_t child = ecs_new_w_parent(world, other, NULL);
        ecs_set(world, child, Position, {0, 0});
    }

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }, { ecs_childof(parent) }},
        .order_by = ecs_id(Position),
        .order_by_callback = compare_parent_child_position,
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    i = 0;
    while (ecs_query_next(&it)) {
        test_int(it.count, 3);
        const Position *p = ecs_field(&it, Position, 0);
        for (int32_t j = 0; j < it.count; j ++) {
            test_assert(i < 3);
            test_uint(it.entities[j], children[2 - i]);
            test_int(p[j].x, i + 1);
            i ++;
        }
    }
    test_int(i, 3);

    ecs_query_fini(q);
    ecs_fini(world);
}

static void WildcardChildrenWithFilter(ecs_entity_t filter, int32_t storage) {
    ecs_world_t *world = ecs_mini();
    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t a = storage == 2 ? ecs_new_w_pair(world, EcsChildOf, parent) :
        ecs_new_w_parent(world, parent, NULL);
    ecs_entity_t b = storage == 0 ? ecs_new_w_parent(world, parent, NULL) :
        ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add_id(world, b, filter);

    for (int32_t match = 0; match < 2; match ++) {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(EcsWildcard) }},
            .flags = match ? (filter == EcsDisabled ? EcsQueryMatchDisabled :
                EcsQueryMatchPrefab) : 0,
            .cache_kind = cache_kind
        });
        test_assert(q != NULL);
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            for (int32_t i = 0; i < it.count; i ++) {
                if (it.entities[i] == a || it.entities[i] == b) {
                    test_assert(match || it.entities[i] == a);
                    count ++;
                }
            }
        }
        test_int(count, match ? 2 : 1);
        ecs_query_fini(q);
    }
    ecs_fini(world);
}

void NonFragmentingChildOf_wildcard_children_w_disabled_parent_child(void) {
    WildcardChildrenWithFilter(EcsDisabled, 0);
}

void NonFragmentingChildOf_wildcard_children_w_prefab_parent_child(void) {
    WildcardChildrenWithFilter(EcsPrefab, 0);
}

void NonFragmentingChildOf_wildcard_children_w_disabled_mixed_child(void) {
    WildcardChildrenWithFilter(EcsDisabled, 1);
}

void NonFragmentingChildOf_wildcard_children_w_prefab_mixed_child(void) {
    WildcardChildrenWithFilter(EcsPrefab, 1);
}

void NonFragmentingChildOf_wildcard_children_w_disabled_pair_child(void) {
    WildcardChildrenWithFilter(EcsDisabled, 2);
}

void NonFragmentingChildOf_wildcard_children_w_prefab_pair_child(void) {
    WildcardChildrenWithFilter(EcsPrefab, 2);
}

void NonFragmentingChildOf_wildcard_pair_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_pair(world, c1, Rel, Tgt);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_add_pair(world, c2, Rel, Tgt);
    ecs_new_w_pair(world, Rel, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(Rel, *), (ChildOf, *)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_not_childof_self_up_parent_wo_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, Tgt);
    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, EcsParent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(Tgt), .src.id = EcsSelf|EcsUp, .oper = EcsNot }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    bool found_c = false, found_e = false;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            found_c |= it.entities[i] == c;
            found_e |= it.entities[i] == e;
        }
    }
    test_bool(found_c, false);
    test_bool(found_e, true);

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_up_parent_wo_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new_w(world, Tgt);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Foo);
    ecs_entity_t e = ecs_new_w(world, Foo);
    ecs_add(world, e, EcsParent);
    test_uint(0, ecs_get_parent(world, e));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { Tgt, .src.id = EcsUp }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_childof_up_grandparent_wo_value(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, Tgt);
    ecs_entity_t gc = ecs_new_w_pair(world, EcsChildOf, c);
    ecs_add(world, gc, Foo);
    ecs_entity_t e = ecs_new_w_pair(world, Foo, Tgt);
    ecs_add(world, e, EcsParent);
    ecs_entity_t ec = ecs_new_w_pair(world, EcsChildOf, e);
    ecs_add(world, ec, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(Tgt), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(gc, it.entities[0]);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_up_pair_tgt_var_skip_value_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tgt);

    ecs_entity_t p1 = ecs_new_w_id(world, ecs_value_pair(Rel, 100000));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_value_pair(Rel, 100000));
    ecs_add_pair(world, p2, Rel, Tgt);

    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_new_w_parent(world, p2, NULL);
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, Rel(up ChildOf, $x), !Bar($x)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t x = ecs_query_find_var(q, "x");
    test_assert(x != -1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tgt, ecs_iter_get_var(&it, x));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_optional_up_pair_tgt_var_skip_value_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_entity_t p = ecs_new_w_id(world, ecs_value_pair(Rel, 100000));
    ecs_entity_t c = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, c, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?Rel(up ChildOf, $x)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_optional_this_childof_wildcard_pair_child_field_id(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?Foo, (ChildOf, *), Bar",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 0));
    test_uint(ecs_childof(p), ecs_field_id(&it, 1));
    test_uint(Bar, ecs_field_id(&it, 2));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_add_children_while_iterating_parent_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t other = ecs_new(world);
    ecs_entity_t c[4];
    for (int i = 0; i < 4; i ++) {
        c[i] = ecs_new_w_parent(world, p, NULL);
        ecs_new_w_parent(world, other, NULL);
    }

    ecs_query_t *q = ecs_query(world, {
        .expr = "(ChildOf, $t), ?Foo",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t t = ecs_query_find_var(q, "t");
    test_assert(t != -1);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_iter_get_var(&it, t) == p) {
            test_int(1, it.count);
            test_uint(c[count], it.entities[0]);
            if (!count) {
                /* Reallocate children of p, then let another parent's
                 * children reuse the freed storage. */
                ecs_new_w_parent(world, p, NULL);
                ecs_entity_t p2 = ecs_new(world);
                for (int i = 0; i < 4; i ++) {
                    ecs_new_w_parent(world, p2, NULL);
                }
            }
            count ++;
        }
    }
    test_int(4, count);

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_add_children_while_iterating_parent_filtered(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c[4];
    for (int i = 0; i < 4; i ++) {
        c[i] = ecs_new_w_parent(world, p, NULL);
    }

    /* Disabled child forces the query to return children one by one */
    ecs_enable(world, c[3], false);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_int(1, it.count);
        test_uint(c[count], it.entities[0]);
        if (!count) {
            /* Reallocate children of p, then let another parent's
             * children reuse the freed storage. */
            ecs_new_w_parent(world, p, NULL);
            ecs_entity_t p2 = ecs_new(world);
            for (int i = 0; i < 4; i ++) {
                ecs_new_w_parent(world, p2, NULL);
            }
        }
        count ++;
    }
    test_int(3, count);

    ecs_query_fini(q);
    ecs_fini(world);
}

void NonFragmentingChildOf_childof_pair_and_childof_wildcard_other_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t e = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo }, { ecs_childof(p1) }, { ecs_childof(EcsWildcard) }
        },
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_up_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));
    ecs_add(world, child, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard), .src.id = EcsUp }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(ecs_childof(root), ecs_field_id(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_self_up_childof_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t root = ecs_new(world);
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root}));
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard), .src.id = EcsSelf|EcsUp }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t child_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            child_count += it.entities[i] == child;
        }
    }

    test_int(1, child_count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_childof_wildcard_after_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_new_w(world, Foo);
    ecs_set(world, c2, EcsParent, {p2});

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));
    test_int(ecs_table_get_type_index(world, it.table, ecs_childof(p1)),
        ecs_field_column(&it, 1));
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_childof(p2), ecs_field_id(&it, 1));
    test_int(-1, ecs_field_column(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_childof_wildcard_after_delete_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Rotation);
    ECS_COMPONENT(world, Mass);
    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_new_w(world, Foo);
    ecs_set(world, c2, EcsParent, {p2});

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_delete(world, p1);
    test_assert(!ecs_is_alive(world, c1));

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Position);
    ecs_add(world, e, Velocity);
    ecs_add(world, e, Rotation);
    ecs_add(world, e, Mass);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_childof(p2), ecs_field_id(&it, 1));
    test_int(-1, ecs_field_column(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_childof_wildcard_3_parents_2nd_w_disabled_child(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t p3 = ecs_new(world);

    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c2_disabled = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p3, NULL);
    ecs_enable(world, c2_disabled, false);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t c1_count = 0, c2_count = 0, c3_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            test_assert(it.entities[i] != EcsWildcard);
            test_assert(it.entities[i] != c2_disabled);
            c1_count += it.entities[i] == c1;
            c2_count += it.entities[i] == c2;
            c3_count += it.entities[i] == c3;
        }
    }

    test_int(1, c1_count);
    test_int(1, c2_count);
    test_int(1, c3_count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_up_optional_first_parent_wo_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new_w(world, Bar);

    ecs_entity_t c1 = ecs_insert(world, ecs_value(EcsParent, {p1}));
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p2}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { Bar, .src.id = EcsUp, .oper = EcsOptional }
        },
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_children_w_other_parent_between(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p1, NULL);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(p1) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_written_childof_wildcard_w_other_parent_between(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p1, NULL);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(EcsWildcard) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p2), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_childof(p1), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_tag_other_parent_between(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p1, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p2, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p1, NULL);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p1) }, { Foo }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(ecs_childof(p1), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_tag_child_wo_tag_between(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c4, Foo);

    test_assert(ecs_get_table(world, c3) != ecs_get_table(world, c4));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }, { Foo }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    if (cache_kind == EcsQueryCacheAuto) {
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(c4, it.entities[2]);
        test_uint(ecs_childof(p), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
    } else {
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(c1, it.entities[0]);
        test_uint(c2, it.entities[1]);
        test_uint(ecs_childof(p), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c4, it.entities[0]);
        test_uint(ecs_childof(p), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_toggle_disabled_between(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_add_id(world, Foo, EcsCanToggle);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c4 = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, c1, Foo);
    ecs_add(world, c2, Foo);
    ecs_add(world, c3, Foo);
    ecs_add(world, c4, Foo);
    ecs_enable_id(world, c1, Foo, true);
    ecs_enable_id(world, c2, Foo, true);
    ecs_enable_id(world, c3, Foo, false);
    ecs_enable_id(world, c4, Foo, true);

    test_assert(ecs_get_table(world, c3) == ecs_get_table(world, c4));

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }, { Foo }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(c2, it.entities[1]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c4, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_optional_dont_fragment(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_add_id(world, Foo, EcsDontFragment);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c2 = ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }, { Foo, .oper = EcsOptional }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_parent_w_or_dont_fragment(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ecs_add_id(world, Foo, EcsDontFragment);
    ecs_add_id(world, Bar, EcsDontFragment);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c1 = ecs_new_w_parent(world, p, NULL);
    ecs_new_w_parent(world, p, NULL);
    ecs_entity_t c3 = ecs_new_w_parent(world, p, NULL);
    ecs_add(world, c1, Foo);
    ecs_add(world, c3, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(p) }, { Foo, .oper = EcsOr }, { Bar }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c1, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c3, it.entities[0]);
    test_uint(ecs_childof(p), ecs_field_id(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void NonFragmentingChildOf_this_src_childof_0_w_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_id(world, Foo, EcsSparse);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t e = ecs_new_w(world, Foo);
    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_insert(world, ecs_value(EcsParent, {p}));
    ecs_add(world, c2, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(0) },
            { Foo }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_childof(0), ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}
