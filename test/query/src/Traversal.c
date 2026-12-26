#include <query.h>

static ecs_query_cache_kind_t cache_kind = EcsQueryCacheDefault;

void Traversal_setup(void) {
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

void Traversal_this_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(p2, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(p3, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_written_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Foo($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(p1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(p2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(p3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e2, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e3, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e4, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e4, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e5, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e5, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e6, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e6, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e7, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e7, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_written_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Foo($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e2, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e3, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e4, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e4, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e5, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e5, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e6, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e6, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e7, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(e7, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_set_var_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity(world, { .parent = p3 });

    ecs_entity_t e8 = ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, p2);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p2, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(p2, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e1);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p1, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(e1, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e3);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p2, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(e3, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e5);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p1, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(e5, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e8);

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_set_var_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity(world, { .parent = p3 });

    ecs_entity_t e8 = ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, p2);

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e1);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p1, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(e1, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e3);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p2, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(e3, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e5);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p1, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(e5, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e8);

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_set_var_written_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_add_id(world, ecs_entity(world, { .parent = p3 }), Tag);

    ecs_entity_t e8 = ecs_entity(world, { .parent = p0 });
    ecs_add_id(world, e8, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Foo($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, p2);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(p2, ecs_field_src(&it, 0));
        test_uint(p2, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(p2, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e1);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e1, ecs_field_src(&it, 0));
        test_uint(p1, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e1, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e3);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e3, ecs_field_src(&it, 0));
        test_uint(p2, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e3, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e5);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e5, ecs_field_src(&it, 0));
        test_uint(p1, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e5, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e8);

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_set_var_written_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Foo($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_add_id(world, ecs_entity(world, { .parent = p3 }), Tag);

    ecs_entity_t e8 = ecs_entity(world, { .parent = p0 });
    ecs_add_id(world, e8, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, p2);

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e1);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e1, ecs_field_src(&it, 0));
        test_uint(p1, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e1, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e3);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e3, ecs_field_src(&it, 0));
        test_uint(p2, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e3, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e5);

        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e5, ecs_field_src(&it, 0));
        test_uint(p1, ecs_field_src(&it, 1));
        test_uint(Tag, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(e5, ecs_iter_get_var(&it, x_var));

        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        ecs_iter_set_var(&it, x_var, e8);

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_ent_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e = ecs_entity(world, { .name = "ent" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(ent|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, e, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove_id(world, e, Foo);
    ecs_add_pair(world, e, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, parent, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_ent_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e = ecs_entity(world, { .name = "ent" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(ent|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, e, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_pair(world, e, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, parent, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_implicit_this_self_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_entity_t e4 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_entity_t e6 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_new_w_id(world, ecs_isa(p3));

    ecs_new_w_id(world, ecs_isa(p0));

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_implicit_this_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_entity_t e4 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_entity_t e6 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_new_w_id(world, ecs_isa(p3));

    ecs_new_w_id(world, ecs_isa(p0));

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_implicit_var_self_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_entity_t e4 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_entity_t e6 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_new_w_id(world, ecs_isa(p3));

    ecs_new_w_id(world, ecs_isa(p0));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_implicit_var_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_isa(p1));
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_entity_t e4 = ecs_new_w_id(world, ecs_isa(p2));
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_entity_t e6 = ecs_new_w_id(world, ecs_isa(e2));
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_new_w_id(world, ecs_isa(p3));

    ecs_new_w_id(world, ecs_isa(p0));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_implicit_ent_self_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e = ecs_entity(world, { .name = "ent" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(ent|self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, e, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(e, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove_id(world, e, Foo);
    ecs_add_pair(world, e, EcsIsA, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, parent, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_implicit_ent_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e = ecs_entity(world, { .name = "ent" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(ent|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, e, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_pair(world, e, EcsIsA, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, parent, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_self_up_2_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new_w_id(world, Foo);
    ecs_entity_t parent_c = ecs_new_w_id(world, Foo);
    ecs_entity_t e_1 = ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_add_pair(world, e_1, EcsIsA, parent_b);
    ecs_entity_t e_2 = ecs_new_w_id(world, ecs_isa(parent_b));
    ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_entity_t e_4 = ecs_new_w_id(world, ecs_isa(parent_b));
    ecs_add_pair(world, e_4, EcsIsA, parent_c);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_b, it.entities[0]);
    test_uint(parent_c, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_4, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_up_2_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new_w_id(world, Foo);
    ecs_entity_t parent_c = ecs_new_w_id(world, Foo);
    ecs_entity_t e_1 = ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_add_pair(world, e_1, EcsIsA, parent_b);
    ecs_entity_t e_2 = ecs_new_w_id(world, ecs_isa(parent_b));
    ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_entity_t e_4 = ecs_new_w_id(world, ecs_isa(parent_b));
    ecs_add_pair(world, e_4, EcsIsA, parent_c);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_4, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_self_up_2_targets_diamond(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent_root = ecs_new_w_id(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_id(world, ecs_isa(parent_root));
    ecs_entity_t parent_b = ecs_new_w_id(world, ecs_isa(parent_root));
    ecs_entity_t parent_c = ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_add_pair(world, parent_c, EcsIsA, parent_b);

    ecs_entity_t e_1 = ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_new_w_id(world, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_new_w_id(world, ecs_isa(parent_c));

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_root, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_a, it.entities[0]);
    test_uint(parent_b, it.entities[1]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_c, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_up_2_targets_diamond(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent_root = ecs_new_w_id(world, Foo);
    ecs_entity_t parent_a = ecs_new_w_id(world, ecs_isa(parent_root));
    ecs_entity_t parent_b = ecs_new_w_id(world, ecs_isa(parent_root));
    ecs_entity_t parent_c = ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_add_pair(world, parent_c, EcsIsA, parent_b);

    ecs_entity_t e_1 = ecs_new_w_id(world, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_new_w_id(world, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_new_w_id(world, ecs_isa(parent_c));

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_a, it.entities[0]);
    test_uint(parent_b, it.entities[1]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_c, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_written_self_up_2_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, Foo);
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, Foo);
    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_add_pair(world, e_1, EcsIsA, parent_b);
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_w1 = ecs_entity(world, {0});
    ecs_add_id(world, e_w1, Tag);
    ecs_add_id(world, e_w1, ecs_isa(parent_a));
    ecs_entity_t e_4 = ecs_entity(world, {0});
    ecs_add_id(world, e_4, Tag);
    ecs_add_id(world, e_4, ecs_isa(parent_b));
    ecs_add_pair(world, e_4, EcsIsA, parent_c);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_b, it.entities[0]);
    test_uint(parent_c, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_written_up_2_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, Foo);
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, Foo);
    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_add_pair(world, e_1, EcsIsA, parent_b);
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_w2 = ecs_entity(world, {0});
    ecs_add_id(world, e_w2, Tag);
    ecs_add_id(world, e_w2, ecs_isa(parent_a));
    ecs_entity_t e_4 = ecs_entity(world, {0});
    ecs_add_id(world, e_4, Tag);
    ecs_add_id(world, e_4, ecs_isa(parent_b));
    ecs_add_pair(world, e_4, EcsIsA, parent_c);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_written_self_up_2_targets_diamond(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t parent_root = ecs_entity(world, {0});
    ecs_add_id(world, parent_root, Tag);
    ecs_add_id(world, parent_root, Foo);
    ecs_entity_t parent_a = ecs_entity(world, {0});
    ecs_add_id(world, parent_a, Tag);
    ecs_add_id(world, parent_a, ecs_isa(parent_root));
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, ecs_isa(parent_root));
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, ecs_isa(parent_a));
    ecs_add_pair(world, parent_c, EcsIsA, parent_b);

    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_entity(world, {0});
    ecs_add_id(world, e_3, Tag);
    ecs_add_id(world, e_3, ecs_isa(parent_c));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_root, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_a, it.entities[0]);
    test_uint(parent_b, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_c, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_written_up_2_targets_diamond(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t parent_root = ecs_entity(world, {0});
    ecs_add_id(world, parent_root, Tag);
    ecs_add_id(world, parent_root, Foo);
    ecs_entity_t parent_a = ecs_entity(world, {0});
    ecs_add_id(world, parent_a, Tag);
    ecs_add_id(world, parent_a, ecs_isa(parent_root));
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, ecs_isa(parent_root));
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, ecs_isa(parent_a));
    ecs_add_pair(world, parent_c, EcsIsA, parent_b);

    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_entity(world, {0});
    ecs_add_id(world, e_3, Tag);
    ecs_add_id(world, e_3, ecs_isa(parent_c));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_a, it.entities[0]);
    test_uint(parent_b, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_c, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_root, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_2_self_up_terms(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, Foo);
    ecs_entity_t e_w3 = ecs_entity(world, {0});
    ecs_add_id(world, e_w3, Tag);
    ecs_add_id(world, e_w3, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_entity(world, {0});
    ecs_add_id(world, e_3, Tag);
    ecs_add_id(world, e_3, ecs_isa(e_2));

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag, Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_b, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_2_self_up_terms_2_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, Foo);
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, Foo);
    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_add_pair(world, e_1, EcsIsA, parent_b);
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_w4 = ecs_entity(world, {0});
    ecs_add_id(world, e_w4, Tag);
    ecs_add_id(world, e_w4, ecs_isa(parent_a));
    ecs_entity_t e_4 = ecs_entity(world, {0});
    ecs_add_id(world, e_4, Tag);
    ecs_add_id(world, e_4, ecs_isa(parent_b));
    ecs_add_pair(world, e_4, EcsIsA, parent_c);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag, Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_b, it.entities[0]);
    test_uint(parent_c, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent_b, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_self_up_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_isa(e1));
    ecs_delete(world, e2);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_up_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    ecs_entity_t e1 = ecs_new_w_id(world, Foo);
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_isa(e1));
    ecs_delete(world, e2);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_self_up_match_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }},
        .cache_kind = cache_kind,
        .flags = EcsQueryMatchEmptyTables
    });

    ecs_entity_t base = ecs_new(world);
    ecs_table_t *table = ecs_table_add_id(world, NULL, ecs_pair(EcsIsA, base));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, base, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(base, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_assert(table == it.table);
        test_int(0, it.count);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(base, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_match_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp, .trav = EcsIsA }},
        .cache_kind = cache_kind,
        .flags = EcsQueryMatchEmptyTables
    });

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_table_t *table = ecs_table_add_id(world, NULL, ecs_pair(EcsIsA, base));

    {
        ecs_iter_t it = ecs_query_iter(world, q);

        test_bool(true, ecs_query_next(&it));
        test_assert(table == it.table);
        test_int(0, it.count);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(base, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_self_up_all_owned(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self|up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t parent_root = ecs_entity(world, {0});
    ecs_add_id(world, parent_root, Tag);
    ecs_entity_t parent_a = ecs_entity(world, {0});
    ecs_add_id(world, parent_a, Tag);
    ecs_add_id(world, parent_a, ecs_isa(parent_root));
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, ecs_isa(parent_root));
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, ecs_isa(parent_a));
    ecs_add_pair(world, parent_c, EcsIsA, parent_b);

    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_entity(world, {0});
    ecs_add_id(world, e_3, Tag);
    ecs_add_id(world, e_3, ecs_isa(parent_c));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_root, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_a, it.entities[0]);
    test_uint(parent_b, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_c, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_up_all_owned(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t parent_root = ecs_entity(world, {0});
    ecs_add_id(world, parent_root, Tag);
    ecs_entity_t parent_a = ecs_entity(world, {0});
    ecs_add_id(world, parent_a, Tag);
    ecs_add_id(world, parent_a, ecs_isa(parent_root));
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, ecs_isa(parent_root));
    ecs_entity_t parent_c = ecs_entity(world, {0});
    ecs_add_id(world, parent_c, Tag);
    ecs_add_id(world, parent_c, ecs_isa(parent_a));
    ecs_add_pair(world, parent_c, EcsIsA, parent_b);

    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_id(world, e_1, ecs_isa(parent_a));
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_id(world, e_2, ecs_isa(parent_b));
    ecs_entity_t e_3 = ecs_entity(world, {0});
    ecs_add_id(world, e_3, Tag);
    ecs_add_id(world, e_3, ecs_isa(parent_c));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(parent_a, it.entities[0]);
    test_uint(parent_b, it.entities[1]);
    test_uint(parent_root, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_1, it.entities[0]);
    test_uint(parent_a, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent_c, it.entities[0]);
    test_uint(parent_a, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_2, it.entities[0]);
    test_uint(parent_b, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e_3, it.entities[0]);
    test_uint(parent_c, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    
    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    
    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_inherited_override(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_add_id(world, parent, Foo);
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    
    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_inherited_override(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_add_id(world, parent, Foo);
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    
    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_inherited_override(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_add_id(world, parent, Foo);
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(parent, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_inherited_override(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_add_id(world, parent, Foo);
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_self_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(base, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(child, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(child, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_written_self_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Foo($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(base, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(child, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(child, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_written_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Foo($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    
    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(child, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(child, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_ent_self_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_set_name(world, parent, "parent");
    ecs_set_name(world, child, "child");

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(parent.child|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, child, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(child, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_ent_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, Foo);
    ecs_entity_t parent = ecs_new_w_id(world, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_set_name(world, parent, "parent");
    ecs_set_name(world, child, "child");

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(parent.child|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, child, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_ent_written_self_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    ecs_set_name(world, parent, "parent");
    ecs_set_name(world, child, "child");

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(parent.child|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, child, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(child, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_ent_written_up_childof_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_entity(world, {0});
    ecs_add_id(world, base, Tag);
    ecs_add_id(world, base, Foo);
    ecs_entity_t parent = ecs_entity(world, {0});
    ecs_add_id(world, parent, Tag);
    ecs_add_id(world, parent, ecs_isa(base));
    ecs_entity_t child = ecs_entity(world, { .parent = parent });
    ecs_add_id(world, child, Tag);
    ecs_set_name(world, parent, "parent");
    ecs_set_name(world, child, "child");

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(parent.child|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);
    
    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_id(world, child, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(true, ecs_query_next(&it));
        test_int(0, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
        test_int(p[1].x, 20);
        test_int(p[1].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Position(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_insert(world, {Tag}, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, {Tag}, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, {Tag}, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
        test_int(p[1].x, 20);
        test_int(p[1].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Position(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_insert(world, {Tag}, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, {Tag}, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, {Tag}, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_self_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(p3, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_written_self_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Position($x|self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_insert(world, {Tag}, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, {Tag}, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, {Tag}, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(p1, ecs_iter_get_var(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(p2, ecs_iter_get_var(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(p3, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e2, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e3, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e4, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e5, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e6, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e7, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_var_written_up_childof_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag($x|self), Position($x|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_insert(world, {Tag}, ecs_value(Position, {10, 20}));
    ecs_entity_t p2 = ecs_insert(world, {Tag}, ecs_value(Position, {20, 30}));
    ecs_entity_t p3 = ecs_insert(world, {Tag}, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e1, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e1, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e2, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e2, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e3, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e3, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e4, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e4, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e5, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e5, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e6, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e6, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_uint(e7, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(e7, ecs_iter_get_var(&it, x_var));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_recycled_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_recycled_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_new_w_id(world, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_new_w_id(world, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_new_w_id(world, Foo);
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_recycled_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_recycled_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, Foo);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, Foo);
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_recycled_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
        test_int(p[1].x, 20);
        test_int(p[1].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_recycled_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_insert(world, ecs_value(Position, {20, 30}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_recycled_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Position(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_insert(world, {Tag}, ecs_value(Position, {10, 20}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_insert(world, {Tag}, ecs_value(Position, {20, 30}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_insert(world, {Tag}, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);

    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
        test_int(p[1].x, 20);
        test_int(p[1].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_recycled_parent_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Position(up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_delete(world, ecs_new(world));
    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p1 = ecs_insert(world, {Tag}, ecs_value(Position, {10, 20}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p2 = ecs_insert(world, {Tag}, ecs_value(Position, {20, 30}));
    ecs_delete(world, ecs_new(world));
    ecs_entity_t p3 = ecs_insert(world, {Tag}, ecs_value(Position, {30, 40}));
    ecs_add_id(world, p3, Bar);

    test_assert((uint32_t)p0 != p0);
    test_assert((uint32_t)p1 != p1);
    test_assert((uint32_t)p2 != p2);
    test_assert((uint32_t)p3 != p3);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 20);
        test_int(p[0].y, 30);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, ecs_pair(Rel, Tgt));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_pair(Rel, Tgt));
    ecs_entity_t p3 = ecs_new_w_id(world, ecs_pair(Rel, Tgt));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(self|up, Tgt)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, ecs_pair(Rel, Tgt));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_pair(Rel, Tgt));
    ecs_entity_t p3 = ecs_new_w_id(world, ecs_pair(Rel, Tgt));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(up, Tgt)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Rel(self|up, Tgt)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, ecs_pair(Rel, Tgt));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, ecs_pair(Rel, Tgt));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, ecs_pair(Rel, Tgt));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Rel(up, Tgt)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, ecs_pair(Rel, Tgt));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, ecs_pair(Rel, Tgt));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, ecs_pair(Rel, Tgt));
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, ecs_pair(Rel, TgtA));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_pair(Rel, TgtB));
    ecs_entity_t p3 = ecs_new_w_id(world, ecs_pair(Rel, TgtC));
    ecs_add_pair(world, p3, EcsChildOf, p2);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(self|up, *)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, ecs_pair(Rel, TgtA));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_pair(Rel, TgtB));
    ecs_entity_t p3 = ecs_new_w_id(world, ecs_pair(Rel, TgtC));
    ecs_add_pair(world, p3, EcsChildOf, p2);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(up, *)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Rel(self|up, *)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, ecs_pair(Rel, TgtA));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, ecs_pair(Rel, TgtB));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, ecs_pair(Rel, TgtC));
    ecs_add_id(world, p3, Bar);
    ecs_add_pair(world, p3, EcsChildOf, p2);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Rel(up, *)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, ecs_pair(Rel, TgtA));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, ecs_pair(Rel, TgtB));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, ecs_pair(Rel, TgtC));
    ecs_add_id(world, p3, Bar);
    ecs_add_pair(world, p3, EcsChildOf, p2);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_pair_tgt_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(self|up, $x)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, ecs_pair(Rel, TgtA));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_pair(Rel, TgtB));
    ecs_entity_t p3 = ecs_new_w_id(world, ecs_pair(Rel, TgtC));
    ecs_add_pair(world, p3, EcsChildOf, p2);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 0));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));
    test_uint(TgtB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));
    test_uint(TgtB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 0));
    test_uint(TgtB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 0));
    test_uint(TgtC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 0));
    test_uint(TgtC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_pair_tgt_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), Rel(self|up, $x)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, ecs_pair(Rel, TgtA));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, ecs_pair(Rel, TgtB));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, ecs_pair(Rel, TgtC));
    ecs_add_id(world, p3, Bar);
    ecs_add_pair(world, p3, EcsChildOf, p2);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));
    test_uint(TgtB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 1));
    test_uint(TgtC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));
    test_uint(TgtB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtB), ecs_field_id(&it, 1));
    test_uint(TgtB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtA), ecs_field_id(&it, 1));
    test_uint(TgtA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, TgtC), ecs_field_id(&it, 1));
    test_uint(TgtC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_pair_rel_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_pair(world, RelA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_pair(world, RelB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelC = ecs_entity(world, { .name = "RelC" });
    ecs_add_pair(world, RelC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "$x(self|up, Tgt)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, ecs_pair(RelA, Tgt));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_pair(RelB, Tgt));
    ecs_entity_t p3 = ecs_new_w_id(world, ecs_pair(RelC, Tgt));
    ecs_add_pair(world, p3, EcsChildOf, p2);
    ecs_add_id(world, p3, Bar);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });

    ecs_entity(world, { .parent = p0 });

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 0));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 0));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 0));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 0));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 0));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelB, Tgt), ecs_field_id(&it, 0));
    test_uint(RelB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelB, Tgt), ecs_field_id(&it, 0));
    test_uint(RelB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelB, Tgt), ecs_field_id(&it, 0));
    test_uint(RelB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelC, Tgt), ecs_field_id(&it, 0));
    test_uint(RelC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(RelC, Tgt), ecs_field_id(&it, 0));
    test_uint(RelC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_pair_rel_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_pair(world, RelA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_pair(world, RelB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelC = ecs_entity(world, { .name = "RelC" });
    ecs_add_pair(world, RelC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag(self), $x(self|up, Tgt)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_add_id(world, p0, Tag);
    ecs_entity_t p1 = ecs_entity(world, {0});
    ecs_add_id(world, p1, Tag);
    ecs_add_id(world, p1, ecs_pair(RelA, Tgt));
    ecs_entity_t p2 = ecs_entity(world, {0});
    ecs_add_id(world, p2, Tag);
    ecs_add_id(world, p2, ecs_pair(RelB, Tgt));
    ecs_entity_t p3 = ecs_entity(world, {0});
    ecs_add_id(world, p3, Tag);
    ecs_add_id(world, p3, ecs_pair(RelC, Tgt));
    ecs_add_id(world, p3, Bar);
    ecs_add_pair(world, p3, EcsChildOf, p2);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e1, Tag);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p1 });
    ecs_add_id(world, e2, Tag);
    ecs_add_id(world, e2, Bar);

    ecs_entity_t e3 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e3, Tag);
    ecs_entity_t e4 = ecs_entity(world, { .parent = p2 });
    ecs_add_id(world, e4, Tag);
    ecs_add_id(world, e4, Bar);

    ecs_entity_t e5 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e5, Tag);
    ecs_entity_t e6 = ecs_entity(world, { .parent = e2 });
    ecs_add_id(world, e6, Tag);
    ecs_add_id(world, e6, Bar);

    ecs_entity_t e7 = ecs_entity(world, { .parent = p3 });
    ecs_add_id(world, e7, Tag);

    ecs_add_id(world, ecs_entity(world, { .parent = p0 }), Tag);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 1));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelB, Tgt), ecs_field_id(&it, 1));
    test_uint(RelB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelC, Tgt), ecs_field_id(&it, 1));
    test_uint(RelC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 1));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 1));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelB, Tgt), ecs_field_id(&it, 1));
    test_uint(RelB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelB, Tgt), ecs_field_id(&it, 1));
    test_uint(RelB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e5, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 1));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e6, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelA, Tgt), ecs_field_id(&it, 1));
    test_uint(RelA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e7, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_pair(RelC, Tgt), ecs_field_id(&it, 1));
    test_uint(RelC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_pair_for_var_written(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    ecs_entity_t ent = ecs_entity(world, { .name = "ent" });
    ecs_add_pair(world, ent, Rel, TagA);
    ecs_add_pair(world, ent, Rel, TagB);
    ecs_add_pair(world, ent, Rel, TagC);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(ent, $x), $x(self|up ChildOf)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p1 = ecs_new_w(world, TagA);
    ecs_entity_t p2 = ecs_new_w(world, TagB);
    ecs_entity_t p3 = ecs_new_w(world, TagC);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e3 = ecs_entity(world, { .parent = p3 });

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_up_childof_pair_for_var_written(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    ecs_entity_t ent = ecs_entity(world, { .name = "ent" });
    ecs_add_pair(world, ent, Rel, TagA);
    ecs_add_pair(world, ent, Rel, TagB);
    ecs_add_pair(world, ent, Rel, TagC);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(ent, $x), $x(up ChildOf)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p1 = ecs_new_w(world, TagA);
    ecs_entity_t p2 = ecs_new_w(world, TagB);
    ecs_entity_t p3 = ecs_new_w(world, TagC);

    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_entity_t e2 = ecs_entity(world, { .parent = p2 });
    ecs_entity_t e3 = ecs_entity(world, { .parent = p3 });

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_pair_for_var_written(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(self, $x), $x(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, TagA);
    ecs_entity_t p2 = ecs_new_w_id(world, TagB);
    ecs_entity_t p3 = ecs_new_w_id(world, TagC);

    ecs_entity_t e0 = ecs_entity(world, { .parent = p0 });
    ecs_add_pair(world, e0, Rel, TagA);
    ecs_entity_t e1 = ecs_entity(world, { .parent = p1 });
    ecs_add_pair(world, e1, Rel, TagA);
    ecs_entity_t e2 = ecs_entity(world, { .parent = p2 });
    ecs_add_pair(world, e2, Rel, TagB);
    ecs_entity_t e3 = ecs_entity(world, { .parent = p3 });
    ecs_add_pair(world, e3, Rel, TagC);

    ecs_entity_t e4 = ecs_new_w_id(world, ecs_pair(Rel, TagA));
    ecs_add_id(world, e4, TagA);
    ecs_new_w_id(world, ecs_pair(Rel, TagB));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_pair_for_var_written_n_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Contains = ecs_entity(world, { .name = "Contains" }); // Non-exclusive relationship
    ecs_add_id(world, Contains, EcsTraversable);

    ecs_entity_t ent = ecs_entity(world, { .name = "ent" });
    ecs_add_pair(world, ent, Rel, TagA);
    ecs_add_pair(world, ent, Rel, TagB);
    ecs_add_pair(world, ent, Rel, TagC);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(ent, $x), $x(self|up Contains)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p0_a = ecs_new_w_id(world, TagA);
    ecs_entity_t p0_b = ecs_new_w_id(world, TagB);
    ecs_add_id(world, p0_b, Foo);
    ecs_entity_t p0_c = ecs_new_w_id(world, TagC);
    ecs_add_id(world, p0_c, Foo);
    ecs_add_id(world, p0_c, Bar);
    ecs_entity_t p1 = ecs_new(world);
    ecs_add_pair(world, p1, Contains, p0_a);
    ecs_add_pair(world, p1, Contains, p0_b);
    ecs_add_pair(world, p1, Contains, p0_c);

    ecs_new_w_id(world, ecs_pair(Contains, p0));
    ecs_entity_t e1 = ecs_new_w_id(world, ecs_pair(Contains, p1));
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_pair(Rel, TagA));
    ecs_add_id(world, e2, TagA);
    ecs_new_w_id(world, ecs_pair(Rel, TagB));

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p0_a, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p0_a, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p0_a, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p0_b, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p0_b, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p0_b, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p0_c, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p0_c, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ent, ecs_field_src(&it, 0));
    test_uint(p0_c, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_pair_for_var_written_n_targets(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Contains = ecs_entity(world, { .name = "Contains" }); // Non-exclusive relationship
    ecs_add_id(world, Contains, EcsTraversable);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(self, $x), $x(self|up Contains)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_entity(world, {0});
    ecs_entity_t p1 = ecs_new_w_id(world, TagA);
    ecs_entity_t p2 = ecs_new_w_id(world, TagB);
    ecs_entity_t p3 = ecs_new_w_id(world, TagC);

    ecs_entity_t e0 = ecs_new_w_id(world, ecs_pair(Contains, p0));
    ecs_add_pair(world, e0, Rel, TagA);
    ecs_entity_t e1 = ecs_new_w_id(world, ecs_pair(Contains, p1));
    ecs_add_pair(world, e1, Contains, p2);
    ecs_add_pair(world, e1, Contains, p3);
    ecs_add_pair(world, e1, Rel, TagA);
    ecs_entity_t e2 = ecs_new_w_id(world, ecs_pair(Contains, p1));
    ecs_add_pair(world, e2, Contains, p2);
    ecs_add_pair(world, e2, Contains, p3);
    ecs_add_pair(world, e2, Rel, TagB);
    ecs_entity_t e3 = ecs_new_w_id(world, ecs_pair(Contains, p1));
    ecs_add_pair(world, e3, Contains, p2);
    ecs_add_pair(world, e3, Contains, p3);
    ecs_add_pair(world, e3, Rel, TagC);

    ecs_entity_t e4 = ecs_new_w_id(world, ecs_pair(Rel, TagA));
    ecs_add_id(world, e4, TagA);
    ecs_new_w_id(world, ecs_pair(Rel, TagB));

    int x_var = ecs_query_find_var(r, "x");
    test_assert(x_var != -1);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagB), ecs_field_id(&it, 0));
    test_uint(TagB, ecs_field_id(&it, 1));
    test_uint(TagB, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p3, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagC), ecs_field_id(&it, 0));
    test_uint(TagC, ecs_field_id(&it, 1));
    test_uint(TagC, ecs_iter_get_var(&it, x_var));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_uint(ecs_pair(Rel, TagA), ecs_field_id(&it, 0));
    test_uint(TagA, ecs_field_id(&it, 1));
    test_uint(TagA, ecs_iter_get_var(&it, x_var));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_self_up_2_levels_w_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_entity_t inst = ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position) },
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(base, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    Position *p = ecs_field(&it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_self_up_2_levels_other_trav_rel_w_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp },
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_up_2_levels_w_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_entity_t inst = ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA },
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(base, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    Position *p = ecs_field(&it, Position, 0);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_up_2_levels_other_trav_rel_w_prefab(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position), .src.id = EcsUp },
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_self_up_2_levels(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new(world);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_entity_t inst = ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position) },
        .cache_kind = cache_kind
    });
    
    test_assert(f->terms[0].trav == EcsIsA);

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(0, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base_2, it.entities[0]);
    test_uint(base, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(base, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_self_up_2_levels_other_trav_rel(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new(world);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position), .src.id = EcsSelf|EcsUp },
        .cache_kind = cache_kind
    });

    test_assert(f->terms[0].trav == EcsChildOf);

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(0, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_up_2_levels(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new(world);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_entity_t inst = ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA },
        .cache_kind = cache_kind
    });

    test_assert(f->terms[0].trav == EcsIsA);

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base_2, it.entities[0]);
    test_uint(base, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(base, it.sources[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    test_bool(false, ecs_query_next(&it)); 

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_up_2_levels_other_trav_rel(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    ecs_set(world, base, Position, {10, 20});

    ecs_entity_t base_2 = ecs_new(world);
    ecs_add_pair(world, base_2, EcsIsA, base);

    ecs_new_w_id(world, ecs_isa(base_2));

    ecs_query_t *f = ecs_query(world, {
        .terms[0] = { .id = ecs_id(Position), .src.id = EcsUp },
        .cache_kind = cache_kind
    });

    test_assert(f->terms[0].trav == EcsChildOf);

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_self_up_mixed_traversable(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p2);

    ecs_add_id(world, p1, TagA);
    ecs_add_id(world, p2, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA(self|up ChildOf)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_not_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p1 = ecs_new_w_id(world, TagB);
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_entity_t e4 = ecs_new_w(world, TagA);
    
    ecs_add_pair(world, e1, EcsChildOf, p1);
    ecs_add_pair(world, e2, EcsChildOf, p2);
    ecs_add_id(world, e4, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, !TagB(up)",
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_not_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t p1 = ecs_new_w_id(world, TagB);
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_entity_t e4 = ecs_new_w(world, TagA);
    
    ecs_add_pair(world, e1, EcsChildOf, p1);
    ecs_add_pair(world, e2, EcsChildOf, p2);
    ecs_add_id(world, e4, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, !TagB(self|up)",
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_not_up_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, TgtA);

    ecs_entity_t p1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_entity_t e4 = ecs_new_w(world, TagA);
    
    ecs_add_pair(world, e1, EcsChildOf, p1);
    ecs_add_pair(world, e2, EcsChildOf, p2);
    ecs_add_pair(world, e4, Rel, TgtA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, !Rel(up, *)",
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e4, it.entities[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_not_self_up_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, TgtA);

    ecs_entity_t p1 = ecs_new_w_pair(world, Rel, TgtA);
    ecs_entity_t p2 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_entity_t e4 = ecs_new_w(world, TagA);
    
    ecs_add_pair(world, e1, EcsChildOf, p1);
    ecs_add_pair(world, e2, EcsChildOf, p2);
    ecs_add_pair(world, e4, Rel, TgtA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, !Rel(self|up, *)",
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_not_up_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *f = ecs_query(world, {
        .terms = {
            { TagA },
            { .id = EcsDisabled, .src.id = EcsUp, .oper = EcsNot }
        },
        .cache_kind = cache_kind
    });
    test_assert(f != NULL);

    ecs_entity_t parent = ecs_new_w_id(world, EcsDisabled);

    ecs_entity_t e1 = ecs_new_w_id(world, TagA);
    ecs_entity_t e2 = ecs_new_w_id(world, TagA);
    ecs_add_id(world, e2, EcsDisabled);
    ecs_entity_t e3 = ecs_new_w_id(world, TagA);
    ecs_add_pair(world, e3, EcsChildOf, parent);
    
    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, it.ids[0]);
    test_uint(0, it.sources[0]);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);
    
    ecs_fini(world);
}

void Traversal_up_2_rel_instances(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_add_id(world, Rel, EcsTraversable);

    ecs_entity_t b1 = ecs_new_w_id(world, TagA);
    ecs_entity_t b2 = ecs_new_w_id(world, TagA);
    ecs_add_id(world, b1, TagB);
    ecs_add_id(world, b2, TagB);
    ecs_add_id(world, b1, TagC);
    ecs_add_id(world, b2, TagC);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, b1);
    ecs_add_pair(world, e, Rel, b2);

    ecs_query_t *f = ecs_query(world, {
        .terms = {
            {TagC, .src.id = EcsUp, .trav = Rel }
        },
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e);
    test_uint(it.sources[0], b1);
    test_uint(it.ids[0], TagC);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_up_2_rel_instances_match_2nd(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_add_id(world, Rel, EcsTraversable);

    ecs_entity_t b1 = ecs_new_w_id(world, TagA);
    ecs_entity_t b2 = ecs_new_w_id(world, TagA);
    ecs_add_id(world, b1, TagB);
    ecs_add_id(world, b2, TagB);
    ecs_add_id(world, b2, TagC);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, b1);
    ecs_add_pair(world, e, Rel, b2);

    ecs_query_t *f = ecs_query(world, {
        .terms = {
            { TagC, .src.id = EcsUp, .trav = Rel }
        },
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e);
    test_uint(it.sources[0], b2);
    test_uint(it.ids[0], TagC);

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_up_only_w_owned(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t R = ecs_entity(world, { .name = "R" });
    ecs_add_id(world, R, EcsTraversable);
    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t e_0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e_1 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t e_2 = ecs_insert(world, ecs_value(Position, {50, 60}));
    ecs_entity_t e_3 = ecs_insert(world, ecs_value(Position, {70, 80}));

    ecs_add_pair(world, e_3, R, e_2);
    ecs_add_pair(world, e_2, R, e_1);
    ecs_add_pair(world, e_1, R, e_0);

    ecs_query_t *f = ecs_query(world, {
        .expr = "Position(up R)",
        .cache_kind = cache_kind
    });

    ecs_iter_t it = ecs_query_iter(world, f);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e_1);
    test_uint(it.sources[0], e_0);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e_3);
    test_uint(it.sources[0], e_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 50);
    test_int(p[0].y, 60);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e_2);
    test_uint(it.sources[0], e_1);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(f);

    ecs_fini(world);
}

void Traversal_this_up_trav_unused_rel(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(up Rel)",
        .cache_kind = cache_kind
    });

    test_assert(r != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_new_w_id(world, Foo);
    
    {
        ecs_iter_t it = ecs_query_iter(world, r);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(r);

    ecs_fini(world);
}

void Traversal_this_optional_self(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Velocity);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);

    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?Velocity(self), Position",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;

    while (ecs_query_next(&it)) {
        Velocity *v = ecs_field(&it, Velocity, 0);
        Position *p = ecs_field(&it, Position, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);

        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), false); 
            test_bool(ecs_field_is_set(&it, 1), true);
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true); 
            test_bool(ecs_field_is_set(&it, 1), true);
            test_assert(v != NULL);
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), false);
            test_bool(ecs_field_is_set(&it, 1), true);
        }

        count ++;
    }

    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_optional_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Velocity);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);

    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?Velocity(up IsA), Position",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {
        Velocity *v = ecs_field(&it, Velocity, 0);
        Position *p = ecs_field(&it, Position, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);
        
        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);
            test_assert(v != NULL);
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), false);            
            test_bool(ecs_field_is_set(&it, 1), true);
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), false); 
            test_bool(ecs_field_is_set(&it, 1), true);
        }

        count ++;
    }

    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_optional_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Velocity);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);

    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?Velocity(self|up IsA), Position",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {
        Velocity *v = ecs_field(&it, Velocity, 0);
        Position *p = ecs_field(&it, Position, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);
        
        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);
            test_assert(v != NULL);
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);            
            test_assert(v != NULL);
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), false); 
            test_bool(ecs_field_is_set(&it, 1), true);
        }

        count ++;
    }

    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_optional_self(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Velocity);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);

    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, ?Velocity(self)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;

    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 0);
        Velocity *v = ecs_field(&it, Velocity, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);

        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false); 
            test_assert(v == NULL);
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true); 
            test_assert(v != NULL);
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false);
            test_assert(v == NULL);
        }

        count ++;
    }

    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_optional_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Velocity);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);

    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, ?Velocity(up IsA)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 0);
        Velocity *v = ecs_field(&it, Velocity, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);
        
        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);
            test_assert(v != NULL);
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false);            
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false); 
        }

        count ++;
    }

    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_optional_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Velocity);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);

    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);

    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, ?Velocity(self|up IsA)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 0);
        Velocity *v = ecs_field(&it, Velocity, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);
        
        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);
            test_assert(v != NULL);
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);            
            test_assert(v != NULL);
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false); 
        }

        count ++;
    }

    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_fixed_src_w_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity_t Game = ecs_entity(world, { .name = "Game" });
    ecs_set(world, Game, Position, {10, 20});
    ecs_set(world, Game, Velocity, {1, 2});

    ecs_entity_t p = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, p, Mass, {30});
    ecs_entity_t e = ecs_new_w_id(world, ecs_isa(p));

    ecs_query_t *q = ecs_query(world, {
        .expr = "Velocity(Game), Mass(up IsA)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 0));
    test_uint(ecs_id(Mass), ecs_field_id(&it, 1));
    test_uint(Game, ecs_field_src(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_match_empty_table_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = cache_kind,
        .flags =  EcsQueryMatchEmptyTables
    });

    test_assert(q != NULL);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_entity(world, { .parent = p });
    ecs_table_t *t1 = ecs_get_table(world, e1);

    ecs_add_id(world, e1, TagA); // (ChildOf, p) is empty
    ecs_table_t *t2 = ecs_get_table(world, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_assert(it.table == t1);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_assert(it.table == t2);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_match_empty_table_up_written(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagB, Position(up)",
        .cache_kind = cache_kind,
        .flags =  EcsQueryMatchEmptyTables
    });

    test_assert(q != NULL);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_entity(world, { .parent = p });
    ecs_add_id(world, e1, TagB);
    ecs_table_t *t1 = ecs_get_table(world, e1);

    ecs_add_id(world, e1, TagA); // TagB, (ChildOf, p) is empty
    ecs_table_t *t2 = ecs_get_table(world, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_assert(it.table == t1);
    test_uint(TagB, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_assert(it.table == t2);
    test_uint(e1, it.entities[0]);
    test_uint(TagB, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_match_empty_table_up_implicit_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = cache_kind,
        .flags =  EcsQueryMatchEmptyTables
    });

    test_assert(q != NULL);

    ecs_entity_t b = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t p = ecs_new_w_id(world, ecs_isa(b));
    ecs_entity_t e1 = ecs_entity(world, { .parent = p });
    ecs_table_t *t1 = ecs_get_table(world, e1);

    ecs_add_id(world, e1, TagA); // (ChildOf, p) is empty
    ecs_table_t *t2 = ecs_get_table(world, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_assert(it.table == t1);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_assert(it.table == t2);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(b, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_match_empty_table_up_written_implicit_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagB, Position(up)",
        .cache_kind = cache_kind,
        .flags =  EcsQueryMatchEmptyTables
    });

    test_assert(q != NULL);

    ecs_entity_t b = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t p = ecs_new_w_id(world, ecs_isa(b));
    ecs_entity_t e1 = ecs_entity(world, { .parent = p });
    ecs_add_id(world, e1, TagB);
    ecs_table_t *t1 = ecs_get_table(world, e1);

    ecs_add_id(world, e1, TagA); // TagB, (ChildOf, p) is empty
    ecs_table_t *t2 = ecs_get_table(world, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_assert(it.table == t1);
    test_uint(TagB, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_assert(it.table == t2);
    test_uint(e1, it.entities[0]);
    test_uint(TagB, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(b, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_match_empty_table_up_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up IsA)",
        .cache_kind = cache_kind,
        .flags =  EcsQueryMatchEmptyTables
    });

    test_assert(q != NULL);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_id(world, ecs_isa(p));
    ecs_table_t *t1 = ecs_get_table(world, e1);

    ecs_add_id(world, e1, TagA); // (ChildOf, p) is empty
    ecs_table_t *t2 = ecs_get_table(world, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_assert(it.table == t1);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_assert(it.table == t2);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 0));
    {
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_match_empty_table_up_written_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagB, Position(up IsA)",
        .cache_kind = cache_kind,
        .flags =  EcsQueryMatchEmptyTables
    });

    test_assert(q != NULL);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_id(world, ecs_isa(p));
    ecs_add_id(world, e1, TagB);
    ecs_table_t *t1 = ecs_get_table(world, e1);

    ecs_add_id(world, e1, TagA); // TagB, (ChildOf, p) is empty
    ecs_table_t *t2 = ecs_get_table(world, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(0, it.count);
    test_assert(it.table == t1);
    test_uint(TagB, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_assert(it.table == t2);
    test_uint(e1, it.entities[0]);
    test_uint(TagB, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p, ecs_field_src(&it, 1));
    {
        Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_after_add_batched_to_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Foo, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_add(stage_1, e1, Foo);
    ecs_add(stage_1, e1, Bar);
    ecs_merge(stage_1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(e1, ecs_field_src(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_component_after_parent_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
        }
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
        }
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_component_w_singleton_after_parent_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Position), .src.id = EcsUp },
            { .id = ecs_id(Velocity) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 1); test_int(v->y, 2);
        }
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 1); test_int(v->y, 2);
        }
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_component_w_var_after_parent_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, Position(up), (Velocity, $this)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});
    ecs_set_pair(world, e2, Velocity, e2, {1, 2});

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsChildOf, e1);
    ecs_set(world, e3, Position, {50, 60});
    ecs_set_pair(world, e3, Velocity, e3, {3, 4});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e2), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 1); test_int(v->y, 2);
        }
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e2));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e3);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e3), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 50); test_int(p1->y, 60);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 3); test_int(v->y, 4);
        }

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e3));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e3));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e2), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 1); test_int(v->y, 2);
        }
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e2));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e3);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e3), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 50); test_int(p1->y, 60);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 3); test_int(v->y, 4);
        }

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e3));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e3));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_test_up_component_after_parent_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
        }

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
        }

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_test_up_component_w_singleton_after_parent_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Position), .src.id = EcsUp },
            { .id = ecs_id(Velocity) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 1); test_int(v->y, 2);
        }

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        {
            Position *p1 = ecs_field(&it, Position, 0);
            Position *p2 = ecs_field(&it, Position, 1);
            Velocity *v = ecs_field(&it, Velocity, 2);
            test_assert(p1 != NULL);
            test_assert(p2 != NULL);
            test_assert(v != NULL);
            test_int(p1->x, 30); test_int(p1->y, 40);
            test_int(p2->x, 10); test_int(p2->y, 20);
            test_int(v->x, 1); test_int(v->y, 2);
        }

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_component_after_parent_table_change_no_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Position), .src.id = EcsUp, .inout = EcsInOutNone }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_component_w_singleton_after_parent_table_change_no_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Position), .src.id = EcsUp, .inout = EcsInOutNone },
            { .id = ecs_id(Velocity), .inout = EcsInOutNone }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_component_w_var_after_parent_table_change_no_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "[none] Position, [none] Position(up), [none] (Velocity, $this)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});
    ecs_set_pair(world, e2, Velocity, e2, {1, 2});

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsChildOf, e1);
    ecs_set(world, e3, Position, {50, 60});
    ecs_set_pair(world, e3, Velocity, e3, {3, 4});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e2), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e2));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e3);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e3), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e3));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e3));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e2), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e2));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e3);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_pair_t(Velocity, e3), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(0, ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));

        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e3));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, e3));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_test_up_component_after_parent_table_change_no_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Position), .src.id = EcsUp, .inout = EcsInOutNone }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_test_up_component_w_singleton_after_parent_table_change_no_data(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Position), .src.id = EcsUp, .inout = EcsInOutNone },
            { .id = ecs_id(Velocity), .inout = EcsInOutNone }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});
    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, e1, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e2);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 2));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e1, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 2));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(true, ecs_field_is_set(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 2));
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, e2));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, e1));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        test_bool(false, ecs_query_next(&it));
    }
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        ecs_iter_set_var(&it, 0, e1);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsChildOf, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    /* ecs_entity_t e = */ ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e1, it.entities[0]);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    /* ecs_entity_t e = */ ecs_new_w_pair(world, EcsIsA, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsIsA, e2);

    /* ecs_entity_t e = */ ecs_new_w_pair(world, EcsChildOf, e3);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsChildOf, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    /* ecs_entity_t e = */ ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e0, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e1, it.entities[0]);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e0, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_isa_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e0, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_isa_childof_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    /* ecs_entity_t e = */ ecs_new_w_pair(world, EcsIsA, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e0, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_isa_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsIsA, e2);

    /* ecs_entity_t e = */ ecs_new_w_pair(world, EcsChildOf, e3);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(e0, it.entities[0]);
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e2);
        test_uint(e0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsChildOf, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, e2);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsIsA, e2);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e3);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsChildOf, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_isa_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e);
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(e0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_isa_childof_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, e2);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_isa_childof_isa_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e0 = ecs_new(world);
    ecs_add(world, e0, Foo);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, e0);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsChildOf, e1);

    ecs_entity_t e3 = ecs_new(world);
    ecs_add_pair(world, e3, EcsIsA, e2);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, e3);
    ecs_add(world, e, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar, Foo(self|up)",
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof_2_lvl(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp}, { Bar }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_child, it.entities[0]);
    test_uint(inst, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_gchild, it.entities[0]);
    test_uint(inst, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof_2_lvl_w_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add_id(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp}, { Bar }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_child, it.entities[0]);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_gchild, it.entities[0]);
    test_uint(base, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof_2_lvl_w_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsDontInherit);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add_id(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp}, { Bar }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_childof_2_lvl_after_remove_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_remove(world, inst, Foo);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp}, { Bar }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof_2_lvl(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Bar }, { Foo, .src.id = EcsUp}},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(inst, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_gchild, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(inst, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));
    
    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof_2_lvl_w_on_instantiate_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add_id(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Bar }, { Foo, .src.id = EcsUp}},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst_gchild, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof_2_lvl_w_on_instantiate_dont_inherit(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsDontInherit);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add_id(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Bar }, { Foo, .src.id = EcsUp}},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_isa_childof_2_lvl_after_remove_override(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);
    ecs_entity_t base_child = ecs_new_w_pair(world, EcsChildOf, base);
    ecs_entity_t base_gchild = ecs_new_w_pair(world, EcsChildOf, base_child);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_remove(world, inst, Foo);
    
    ecs_entity_t inst_child = ecs_new_w_pair(world, EcsChildOf, inst);
    ecs_add_pair(world, inst_child, EcsIsA, base_child);
    ecs_add(world, inst_child, Bar);

    ecs_entity_t inst_gchild = ecs_new_w_pair(world, EcsChildOf, inst_child);
    ecs_add_pair(world, inst_gchild, EcsIsA, base_gchild);
    ecs_add(world, inst_gchild, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Bar }, { Foo, .src.id = EcsUp}},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_singleton_w_this_up_w_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_id(world, Foo, EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { Bar, .src.id = EcsUp }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_add(world, Foo);

    ecs_entity_t p = ecs_new_w(world, Bar);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(Foo, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, Foo));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(Foo, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, Foo));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(Foo, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, Foo));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_w_singleton_w_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_add_id(world, Foo, EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Bar, .src.id = EcsUp }, { Foo }},
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_add(world, Foo);

    ecs_entity_t p = ecs_new_w(world, Bar);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_src(&it, 1));
        test_uint(Bar, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, Foo));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_src(&it, 1));
        test_uint(Bar, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, Foo));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_src(&it, 1));
        test_uint(Bar, ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, Foo));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_2_this_up_w_singleton_w_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Singleton);

    ecs_add_id(world, Singleton, EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp },
            { Bar, .src.id = EcsUp },
            { Singleton }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_add(world, Singleton);

    ecs_entity_t p = ecs_new_w(world, Foo);
    ecs_add(world, p, Bar);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Singleton, ecs_field_src(&it, 2));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        test_uint(Singleton, ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[2] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[2]->hdr.table == ecs_get_table(world, Singleton));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Singleton, ecs_field_src(&it, 2));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        test_uint(Singleton, ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[2] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[2]->hdr.table == ecs_get_table(world, Singleton));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Singleton, ecs_field_src(&it, 2));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        test_uint(Singleton, ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[2] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[2]->hdr.table == ecs_get_table(world, Singleton));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_2_this_up_w_singleton_w_tag_w_table_change(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);
    ECS_TAG(world, Singleton);

    ecs_add_id(world, Singleton, EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp },
            { Bar, .src.id = EcsUp },
            { Singleton },
            { Hello },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_add(world, Singleton);

    ecs_entity_t p = ecs_new_w(world, Foo);
    ecs_add(world, p, Bar);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add(world, c, Hello);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Singleton, ecs_field_src(&it, 2));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        test_uint(Singleton, ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[2] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[2]->hdr.table == ecs_get_table(world, Singleton));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Singleton, ecs_field_src(&it, 2));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        test_uint(Singleton, ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[2] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[2]->hdr.table == ecs_get_table(world, Singleton));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(Singleton, ecs_field_src(&it, 2));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(Bar, ecs_field_id(&it, 1));
        test_uint(Singleton, ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[2] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[2]->hdr.table == ecs_get_table(world, Singleton));
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_singleton_w_this_up_w_table_change_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Velocity) }, 
            { ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 0);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }


    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 0);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 0));
        test_uint(ecs_id(Position), ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        test_assert(it.trs[0]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 0);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_w_singleton_w_table_change_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Velocity), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Velocity, {1, 2});

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 1));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[1]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 1));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[1]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_src(&it, 1));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[1]->hdr.table == ecs_get_table(world, ecs_id(Velocity)));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_2_this_up_w_singleton_w_table_change_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_add_id(world, ecs_id(Mass), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp },
            { ecs_id(Mass) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Mass, {100});

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, p, Velocity, {1, 2});
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_src(&it, 2));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Mass)));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Mass *m = ecs_field(&it, Mass, 2);
            test_assert(m != NULL);
            test_int(*m, 100);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_src(&it, 2));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Mass)));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Mass *m = ecs_field(&it, Mass, 2);
            test_assert(m != NULL);
            test_int(*m, 100);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_src(&it, 2));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_id(&it, 2));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Mass)));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Mass *m = ecs_field(&it, Mass, 2);
            test_assert(m != NULL);
            test_int(*m, 100);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_2_this_up_w_singleton_w_component_w_table_change_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tag);
    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);
    ECS_COMPONENT(world, Rotation);

    ecs_add_id(world, ecs_id(Mass), EcsSingleton);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsUp },
            { ecs_id(Velocity), .src.id = EcsUp },
            { ecs_id(Mass) },
            { ecs_id(Rotation) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_singleton_set(world, Mass, {100});

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, p, Velocity, {1, 2});
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set(world, c, Rotation, {180});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_src(&it, 2));
        test_uint(0, ecs_field_src(&it, 3));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_id(&it, 2));
        test_uint(ecs_id(Rotation), ecs_field_id(&it, 3));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        test_assert(it.trs[3] != NULL);
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Mass)));
        test_assert(it.trs[3]->hdr.table == ecs_get_table(world, c));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Mass *m = ecs_field(&it, Mass, 2);
            test_assert(m != NULL);
            test_int(*m, 100);
        }
        {
            Rotation *r = ecs_field(&it, Rotation, 3);
            test_assert(r != NULL);
            test_int(*r, 180);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_src(&it, 2));
        test_uint(0, ecs_field_src(&it, 3));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_id(&it, 2));
        test_uint(ecs_id(Rotation), ecs_field_id(&it, 3));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        test_assert(it.trs[3] != NULL);
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Mass)));
        test_assert(it.trs[3]->hdr.table == ecs_get_table(world, c));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Mass *m = ecs_field(&it, Mass, 2);
            test_assert(m != NULL);
            test_int(*m, 100);
        }
        {
            Rotation *r = ecs_field(&it, Rotation, 3);
            test_assert(r != NULL);
            test_int(*r, 180);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, p, Tag);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_uint(p, ecs_field_src(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_src(&it, 2));
        test_uint(0, ecs_field_src(&it, 3));
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
        test_uint(ecs_id(Mass), ecs_field_id(&it, 2));
        test_uint(ecs_id(Rotation), ecs_field_id(&it, 3));
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        /* trs may be NULL for cached non-$this fields */
        test_assert(it.trs[3] != NULL);
        if (it.trs[0] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[0]->hdr.table == ecs_get_table(world, p));
        }
        if (it.trs[1] == NULL) {
            test_assert(q->cache_kind != EcsQueryCacheNone);
        } else {
            test_assert(it.trs[1]->hdr.table == ecs_get_table(world, p));
        }
        test_assert(it.trs[2]->hdr.table == ecs_get_table(world, ecs_id(Mass)));
        test_assert(it.trs[3]->hdr.table == ecs_get_table(world, c));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        {
            Velocity *v = ecs_field(&it, Velocity, 1);
            test_assert(v != NULL);
            test_int(v->x, 1);
            test_int(v->y, 2);
        }
        {
            Mass *m = ecs_field(&it, Mass, 2);
            test_assert(m != NULL);
            test_int(*m, 100);
        }
        {
            Rotation *r = ecs_field(&it, Rotation, 3);
            test_assert(r != NULL);
            test_int(*r, 180);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(EcsAny), .src.id = EcsUp },
            { ecs_id(Position) },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    // printf("%s\n", ecs_query_plans(q));

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_set(world, e3, Position, {50, 60});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(e2, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        const Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_childof(EcsAny), .src.id = EcsSelf | EcsUp },
            { ecs_id(Position) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_set(world, e3, Position, {50, 60});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        const Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        const Position *p = ecs_field(&it, Position, 1);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position) }, 
            { ecs_childof(EcsAny), .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_set(world, e3, Position, {50, 60});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(e2, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        const Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_childof_any(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position) }, 
            { ecs_childof(EcsAny), .src.id = EcsSelf | EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {10, 20});

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_set(world, e2, Position, {30, 40});

    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_set(world, e3, Position, {50, 60});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(e2, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        const Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 30);
        test_int(p->y, 40);
    }

    test_bool(true, ecs_query_next(&it));
    test_uint(e3, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_childof(EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    {
        const Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 50);
        test_int(p->y, 60);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_up(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsUp, .trav = Rel },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, Rel, p4);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_up_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p3 = ecs_new_w(world, Foo);
    ecs_add(world, p3, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    ecs_entity_t e3 = ecs_new_w_pair(world, Rel, p3);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, Rel, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsUp, .trav = Rel },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p3, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_up_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, Rel, p4);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsUp, .trav = Rel },
            { Tag }
        },
        .cache_kind = cache_kind
    });
    
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_or_w_up(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, Rel, p4);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Tag },
            { Foo, .src.id = EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsUp, .trav = Rel }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, Rel, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsSelf | EcsUp, .trav = Rel },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_self_up_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p3 = ecs_new_w(world, Foo);
    ecs_add(world, p3, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    ecs_entity_t e3 = ecs_new_w_pair(world, Rel, p3);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, Rel, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsSelf | EcsUp, .trav = Rel },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p3, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_self_up_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, Rel, p4);

    ecs_add(world, p1, Tag);
    ecs_add(world, p2, Tag);
    ecs_add(world, p4, Tag);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsSelf | EcsUp, .trav = Rel },
            { Tag }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_or_w_self_up(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, Rel, p4);

    ecs_add(world, p1, Tag);
    ecs_add(world, p2, Tag);
    ecs_add(world, p4, Tag);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Tag },
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr, .trav = Rel },
            { Bar, .src.id = EcsSelf | EcsUp, .trav = Rel }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsUp },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_up_childof_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p3 = ecs_new_w(world, Foo);
    ecs_add(world, p3, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, p3);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsUp },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p3, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_up_childof_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsUp },
            { Tag }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_or_w_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Tag },
            { Foo, .src.id = EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsSelf | EcsUp },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_self_up_childof_2(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p3 = ecs_new_w(world, Foo);
    ecs_add(world, p3, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, p3);
    /* ecs_entity_t e4 = */ ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsSelf | EcsUp },
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p3, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_or_w_self_up_childof_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_add(world, p1, Tag);
    ecs_add(world, p2, Tag);
    ecs_add(world, p4, Tag);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsSelf | EcsUp },
            { Tag }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(p1, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p2, ecs_field_src(&it, 0));
    test_uint(Tag, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_or_w_self_up_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tag);

    ecs_entity_t p1 = ecs_new_w(world, Foo);
    ecs_entity_t p2 = ecs_new_w(world, Bar);
    ecs_entity_t p4 = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p4);

    ecs_add(world, p1, Tag);
    ecs_add(world, p2, Tag);
    ecs_add(world, p4, Tag);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e4, Tag);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Tag },
            { Foo, .src.id = EcsSelf | EcsUp, .oper = EcsOr },
            { Bar, .src.id = EcsSelf | EcsUp }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p2, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(p1, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(Bar, ecs_field_id(&it, 1));
    test_uint(p2, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_w_isa_component_recycled(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    /* Need another component with IsA, even if not directly used */
    ecs_entity_t derived = ecs_new(world);
    ecs_add_pair(world, derived, EcsIsA, ecs_id(Velocity));

    /* 3 level prefab hierarchy */
    ecs_entity_t player_prefab = ecs_entity(world,
        { .name = "PlayerPrefab" });
    ecs_add_id(world, player_prefab, EcsPrefab);
    ecs_entity_t spaceship_prefab = ecs_entity(world, {
        .name = "Spaceship",
        .parent = player_prefab
    });
    ecs_add_id(world, spaceship_prefab, EcsPrefab);
    ecs_set(world, spaceship_prefab, Position, {10, 20});
    ecs_entity_t spaceship_child = ecs_entity(world, {
        .name = "SpaceshipChild",
        .parent = spaceship_prefab
    });
    ecs_add_id(world, spaceship_child, EcsPrefab);
    ecs_set(world, spaceship_child, Velocity, {1, 2});

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp },
            { .id = ecs_id(Velocity) }
        },
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_entity_t my_player = ecs_entity(world, { .name = "myPlayer" });
    ecs_add_pair(world, my_player, EcsIsA, player_prefab);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, my_player);

    my_player = ecs_entity(world, { .name = "myPlayer" });
    ecs_add_pair(world, my_player, EcsIsA, player_prefab);

    /* Asserts here in unfixed code */
    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_after_pair_target_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Sees);
    ECS_TAG(world, Eyes);

    ecs_entity_t host = ecs_new(world);
    ecs_set(world, host, Position, {10, 20});

    ecs_entity_t child = ecs_new(world);
    ecs_add_pair(world, child, EcsChildOf, host);
    ecs_add(world, child, Eyes);

    ecs_entity_t targets[25];
    for (int i = 0; i < 25; i ++) {
        targets[i] = ecs_new(world);
        ecs_add_pair(world, host, Sees, targets[i]);
    }

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp },
            { .id = Eyes }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(host, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    for (int i = 0; i < 10; i ++) {
        ecs_delete(stage_1, targets[i]);
    }
    ecs_merge(stage_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(host, ecs_field_src(&it, 0));
        Position *p = ecs_field(&it, Position, 0);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_up_isa_inherited_value_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t rel = ecs_new_w_pair(world, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = tag },
            { .id = ecs_value_pair(rel, 1) }
        },
        .cache_kind = cache_kind
    });

    test_assert(q != NULL);

    ecs_entity_t prefab = ecs_new_w_id(world, ecs_value_pair(rel, 1));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, prefab);
    ecs_add_id(world, e1, tag);

    test_assert(ecs_has_id(world, e1, ecs_value_pair(rel, 1)));

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(prefab, ecs_field_src(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

static int64_t fini_alloc_bytes = 0;
static bool fini_alloc_count = false;

static void* fini_malloc(ecs_size_t size) {
    if (fini_alloc_count) fini_alloc_bytes += size;
    return malloc(size);
}

static void* fini_realloc(void *ptr, ecs_size_t size) {
    if (fini_alloc_count) fini_alloc_bytes += size;
    return realloc(ptr, size);
}

static void* fini_calloc(ecs_size_t size) {
    if (fini_alloc_count) fini_alloc_bytes += size;
    return calloc(1, size);
}

void Traversal_fini_no_revalidate_alloc(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t default_api = ecs_os_api;
    ecs_os_api_t os_api = ecs_os_api;
    os_api.malloc_ = fini_malloc;
    os_api.realloc_ = fini_realloc;
    os_api.calloc_ = fini_calloc;
    ecs_os_set_api(&os_api);

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_entity_t tags[200];
    int i, j;
    for (i = 0; i < 200; i ++) {
        tags[i] = ecs_new(world);
    }

    for (i = 0; i < 10; i ++) {
        ecs_query(world, {
            .terms = {{ ecs_id(Position), .src.id = EcsSelf|EcsUp, .trav = EcsChildOf }},
            .cache_kind = EcsQueryCacheAuto
        });
    }

    for (i = 0; i < 200; i ++) {
        ecs_entity_t root = ecs_new(world);
        ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root);
        ecs_add(world, parent, Position);
        ecs_add_id(world, parent, tags[i]);
        for (j = 0; j < 200; j ++) {
            ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
            ecs_add_id(world, child, tags[j]);
        }
    }

    fini_alloc_bytes = 0;
    fini_alloc_count = true;
    ecs_fini(world);
    fini_alloc_count = false;

    ecs_os_set_api(&default_api);

    test_assert(fini_alloc_bytes < 1024 * 1024);
}

void Traversal_this_written_up_cycle(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_new_w_id(world, Foo);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_add_pair(world, a, Rel, b);
    ecs_add_pair(world, b, Rel, a);

    ecs_entity_t e = ecs_new_w_id(world, Tag);
    ecs_add_pair(world, e, Rel, a);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Tag },
            { Foo, .src.id = EcsUp, .trav = Rel }
        },
        /* Cached queries abort on a cycle in a traversable relationship */
        .cache_kind = EcsQueryCacheNone
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_cycle_w_match(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_entity_t a = ecs_new(world);
    ecs_entity_t b = ecs_new(world);
    ecs_entity_t c = ecs_new_w_id(world, Foo);
    ecs_add_pair(world, a, Rel, b);
    ecs_add_pair(world, b, Rel, a);
    ecs_add_pair(world, b, Rel, c);

    ecs_entity_t e = ecs_new_w_id(world, Tag);
    ecs_add_pair(world, e, Rel, a);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Tag },
            { Foo, .src.id = EcsUp, .trav = Rel }
        },
        /* Cached queries abort on a cycle in a traversable relationship */
        .cache_kind = EcsQueryCacheNone
    });

    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e);
    test_uint(it.sources[0], 0);
    test_uint(it.sources[1], c);
    test_uint(it.ids[1], Foo);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_up_trav_and_isa_same_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Inheritable);
    ECS_TAG(world, Tv);
    ecs_add_pair(world, Inheritable, EcsOnInstantiate, EcsInherit);
    ecs_add_id(world, Tv, EcsTraversable);

    ecs_entity_t p = ecs_new_w(world, Inheritable);
    ecs_entity_t c = ecs_new_w_pair(world, Tv, p);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, p);
    ecs_add_pair(world, e1, Tv, c);
    ecs_entity_t e2 = ecs_new_w_pair(world, Tv, e1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Inheritable(up Tv)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    int32_t c_count = 0, e1_count = 0, e2_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_uint(p, ecs_field_src(&it, 0));
        for (int32_t i = 0; i < it.count; i ++) {
            c_count += it.entities[i] == c;
            e1_count += it.entities[i] == e1;
            e2_count += it.entities[i] == e2;
        }
    }

    test_int(c_count, 1);
    test_int(e1_count, 1);
    test_int(e2_count, 1);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Traversal_up_pair_tgt_var_skip_value_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tgt);

    ecs_entity_t p1 = ecs_new_w_id(world, ecs_value_pair(Rel, 100000));
    ecs_entity_t p2 = ecs_new_w_id(world, ecs_value_pair(Rel, 100000));
    ecs_add_pair(world, p2, Rel, Tgt);

    ecs_entity_t c1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_add(world, c1, Foo);
    ecs_entity_t c2 = ecs_new_w_pair(world, EcsChildOf, p2);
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

typedef struct {
    ecs_world_t *stage;
    ecs_query_t *q;
    int32_t count;
} up_from_stage_ctx_t;

static
void* up_from_stage_thread(
    void *arg)
{
    up_from_stage_ctx_t *ctx = arg;
    for (int r = 0; r < 100; r ++) {
        ecs_iter_t it = ecs_query_iter(ctx->stage, ctx->q);
        while (ecs_query_next(&it)) {
            ctx->count += it.count;
        }
    }
    return NULL;
}

void Traversal_up_childof_from_multiple_stages(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    for (int p = 0; p < 64; p ++) {
        ecs_entity_t gp = ecs_new(world);
        ecs_set(world, gp, Mass, {(float)p});
        ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, gp);
        for (int c = 0; c < 8; c ++) {
            ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
            ecs_set(world, child, Position, {(float)c, 0});
        }
    }

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = ecs_id(Mass), .src.id = EcsUp, .trav = EcsChildOf }
        },
        .cache_kind = EcsQueryCacheNone
    });
    test_assert(q != NULL);

    up_from_stage_ctx_t ctx[4] = {{0}};
    ecs_os_thread_t threads[4];

    ecs_set_stage_count(world, 4);
    ecs_readonly_begin(world, true);
    for (int i = 0; i < 4; i ++) {
        ctx[i].stage = ecs_get_stage(world, i);
        ctx[i].q = q;
        threads[i] = ecs_os_thread_new(up_from_stage_thread, &ctx[i]);
    }
    for (int i = 0; i < 4; i ++) {
        ecs_os_thread_join(threads[i]);
    }
    ecs_readonly_end(world);

    for (int i = 0; i < 4; i ++) {
        test_int(ctx[i].count, 100 * 64 * 8);
    }

    ecs_query_fini(q);
    ecs_fini(world);
}

void Traversal_cached_wildcard_self_up_multiple_targets_w_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, Rel, TgtA);
    ecs_add_pair(world, e, Rel, TgtB);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, e);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Rel(self|up,*)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t e_count = 0, child_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            if (it.entities[i] == e) e_count ++;
            if (it.entities[i] == child) child_count ++;
        }
    }
    test_int(e_count, 2);
    test_int(child_count, 1);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Traversal_this_written_up_inherited_from_2nd_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Tag);

    ecs_add_id(world, Rel, EcsTraversable);
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_new(world);
    ecs_entity_t base_2 = ecs_new_w(world, Foo);
    ecs_entity_t tgt = ecs_new_w_pair(world, EcsIsA, base_1);
    ecs_add_pair(world, tgt, EcsIsA, base_2);
    test_assert(ecs_has(world, tgt, Foo));

    ecs_entity_t e = ecs_new_w_pair(world, Rel, tgt);
    ecs_add(world, e, Tag);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag, Foo(up Rel)",
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(Foo, ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(base_2, ecs_field_src(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_self_up_isa_any_tgt_inherited(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add(world, e, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_pair(Rel, EcsAny) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(Foo, ecs_field_id(&it, 0));
    test_uint(ecs_pair(Rel, EcsWildcard), ecs_field_id(&it, 1));
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(base, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_self_up_isa_any_tgt_w_2_tgts(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ECS_TAG(world, TgtA);
    ECS_TAG(world, TgtB);

    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w_pair(world, Rel, TgtA);
    ecs_add_pair(world, e, Rel, TgtB);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair(Rel, EcsAny) }},
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Traversal_this_written_up_childof_root(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_add(world, child, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_pair(EcsChildOf, 0), .src.id = EcsUp, .trav = EcsChildOf }
        },
        .cache_kind = cache_kind
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(parent, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}
