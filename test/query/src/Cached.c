#include <query.h>
#include <stdlib.h>

void Cached_simple_query_existing_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_simple_query_2_existing_tables(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add(world, e2, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_simple_query_new_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_simple_query_2_new_tables(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add(world, e2, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_simple_query_existing_and_new_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add(world, e2, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_wildcard_query_existing_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, ObjA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, ObjB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(Rel, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjB), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_wildcard_query_new_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(Rel, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, ObjA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, ObjB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjB), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_wildcard_query_existing_table_2_results_p_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjC = ecs_entity(world, { .name = "ObjC" });
    ecs_add_pair(world, ObjC, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, ObjA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, ObjB);
    ecs_add_pair(world, e1, Rel, ObjC);
    ecs_add_pair(world, e2, Rel, ObjC);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(Rel, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjC), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjC), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_wildcard_query_new_table_2_results_p_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjC = ecs_entity(world, { .name = "ObjC" });
    ecs_add_pair(world, ObjC, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(Rel, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w_pair(world, Rel, ObjA);
    ecs_entity_t e2 = ecs_new_w_pair(world, Rel, ObjB);
    ecs_add_pair(world, e1, Rel, ObjC);
    ecs_add_pair(world, e2, Rel, ObjC);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjA), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjC), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjB), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(ecs_pair(Rel, ObjC), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_wildcard_query_2nd_term(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_add_pair(world, e1, Rel, TgtA);
    ecs_add_pair(world, e1, Rel, TgtB);

    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_add_pair(world, e2, Rel, TgtA);

    ecs_entity_t e3 = ecs_new_w(world, Tag);
    ecs_add_pair(world, e3, Rel, TgtA);
    ecs_add_pair(world, e3, Rel, TgtC);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Tag }, { ecs_pair(Rel, EcsWildcard) }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtA), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtA), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtB), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtA), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtC), it.ids[1]);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_wildcard_query_2nd_term_self(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtA = ecs_entity(world, { .name = "TgtA" });
    ecs_add_pair(world, TgtA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtB = ecs_entity(world, { .name = "TgtB" });
    ecs_add_pair(world, TgtB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TgtC = ecs_entity(world, { .name = "TgtC" });
    ecs_add_pair(world, TgtC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w(world, Tag);
    ecs_add_pair(world, e1, Rel, TgtA);
    ecs_add_pair(world, e1, Rel, TgtB);

    ecs_entity_t e2 = ecs_new_w(world, Tag);
    ecs_add_pair(world, e2, Rel, TgtA);

    ecs_entity_t e3 = ecs_new_w(world, Tag);
    ecs_add_pair(world, e3, Rel, TgtA);
    ecs_add_pair(world, e3, Rel, TgtC);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Tag }, { ecs_pair(Rel, EcsWildcard), .src.id = EcsSelf }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtA), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtA), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtB), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtA), it.ids[1]);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e3, it.entities[0]);
    test_uint(Tag, it.ids[0]);
    test_uint(ecs_pair(Rel, TgtC), it.ids[1]);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_simple_query_existing_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add(world, e1, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_remove(world, e1, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_simple_query_existing_empty_type(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TypeX = ecs_entity(world, { .name = "TypeX" });
    ecs_add_id(world, TypeX, EcsPrefab);
    ecs_add_id(world, TypeX, TagA);
    ecs_add_id(world, TypeX, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add(world, e1, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_simple_query_new_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_add(world, e1, TagB);
    ecs_remove(world, e1, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_component_query_existing_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_assert(ecs_field_size(&it, 0) == sizeof(Position));
    test_assert(ecs_field(&it, Position, 0) != NULL);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_component_query_new_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_field_size(&it, 0), sizeof(Position));
    test_assert(ecs_field(&it, Position, 0) != NULL);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_component_query_existing_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_remove(world, e, TagA);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_field_size(&it, 0), sizeof(Position));
    test_assert(ecs_field(&it, Position, 0) != NULL);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_2_component_query_existing_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);
    ecs_entity_t MyType = ecs_entity(world, { .name = "MyType" });
    ecs_add_id(world, MyType, EcsPrefab);
    ecs_add(world, MyType, Position);
    ecs_add(world, MyType, Velocity);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);
    ecs_add(world, e, Tag);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, Velocity",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_remove(world, e, Tag);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    test_uint(ecs_field_size(&it, 0), sizeof(Position));
    test_assert(ecs_field(&it, Position, 0) != NULL);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_2_component_query_existing_empty_type(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ecs_entity_t MyType = ecs_entity(world, { .name = "MyType" });
    ecs_add_id(world, MyType, EcsPrefab);
    ecs_add(world, MyType, Position);
    ecs_add(world, MyType, Velocity);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, Velocity",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w(world, Position);
    ecs_add(world, e, Velocity);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    test_uint(ecs_field_size(&it, 0), sizeof(Position));
    test_assert(ecs_field(&it, Position, 0) != NULL);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_only_optional(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w(world, TagA);
    int32_t count = 0;

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_field_is_set(&it, 0)) {
            test_assert(count == 0);
            test_int(it.count, 1);
            test_uint(it.entities[0], e);
            count ++;
        }
    }

    test_int(count, 1);

    ecs_fini(world);
}

void Cached_only_optional_new_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0, total_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_field_is_set(&it, 0)) {
            test_assert(count == 0);
            test_int(it.count, 1);
            test_uint(it.entities[0], e);
            count ++;
        }
        total_count ++;
    }

    test_int(count, 1);
    test_assert(total_count >= count);

    int32_t prev_total_count = total_count;
    total_count = 0;

    ecs_remove(world, e, TagA);

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 0));
        test_assert(it.count > 0);
        total_count ++;
    }

    test_assert(total_count == prev_total_count);

    ecs_fini(world);
}

void Cached_only_optional_new_empty_non_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_add(world, e, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0, total_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_field_is_set(&it, 0)) {
            test_assert(count == 0);
            test_int(it.count, 1);
            test_uint(it.entities[0], e);
            count ++;
        }
        total_count ++;
    }

    test_int(count, 1);
    test_assert(total_count >= count);

    int32_t prev_total_count = total_count;
    count = 0; total_count = 0;

    ecs_remove(world, e, TagA);
    ecs_table_t *table = ecs_get_table(world, e);

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 0));
        test_assert(it.count > 0);
        total_count ++;
        if (it.entities[0] == e) {
            test_assert(table == it.table);
            count ++;
        }
    }

    test_int(count, 1);
    test_assert(total_count == prev_total_count);


    ecs_fini(world);
}

void Cached_only_optional_new_unset_tables(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_add(world, e, TagB);
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_query_t *q = ecs_query(world, {
        .expr = "?TagC",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0, total_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 0));
        test_assert(it.count > 0);
        if (it.entities[0] == e) {
            test_assert(table == it.table);
            count ++;
        }
        total_count ++;
    }

    test_int(count, 1);
    test_assert(total_count >= count);

    int32_t prev_total_count = total_count;
    count = 0; total_count = 0;

    ecs_remove(world, e, TagA);
    table = ecs_get_table(world, e);

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 0));
        test_assert(it.count > 0);
        total_count ++;
        if (it.entities[0] == e) {
            test_assert(table == it.table);
            count ++;
        }
    }

    test_int(count, 1);
    test_assert(total_count == prev_total_count);

    ecs_fini(world);
}

void Cached_singleton_w_optional_new_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Singleton = ecs_entity(world, { .name = "Singleton" });
    ecs_entity_t ecs_id(Singleton) = Singleton;
    ecs_add_pair(world, Singleton, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_add_id(world, ecs_id(Singleton), EcsSingleton);

    ecs_singleton_add(world, Singleton);

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_set_name(world, e, "e");

    ecs_query_t *q = ecs_query(world, {
        .expr = "Singleton, ?TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0, total_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_field_is_set(&it, 1)) {
            test_assert(count == 0);
            test_int(it.count, 1);
            test_uint(it.entities[0], e);
            count ++;
        }
        total_count ++;
    }

    test_int(count, 1);
    test_assert(total_count >= count);

    int32_t prev_total_count = total_count;
    total_count = 0;

    ecs_remove(world, e, TagA);

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 1));
        test_assert(it.count > 0);
        total_count ++;
    }

    test_assert(total_count == prev_total_count);

    ecs_set_name(world, e, NULL);
    total_count = 0;

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 1));
        test_assert(it.count > 0);
        total_count ++;
    }

    test_assert(total_count == prev_total_count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_singleton_w_optional_new_empty_non_empty_table(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Singleton = ecs_entity(world, { .name = "Singleton" });
    ecs_entity_t ecs_id(Singleton) = Singleton;
    ecs_add_pair(world, Singleton, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_add_id(world, ecs_id(Singleton), EcsSingleton);

    ecs_singleton_add(world, Singleton);

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_add(world, e, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Singleton, ?TagA",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0, total_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        if (ecs_field_is_set(&it, 1)) {
            test_assert(count == 0);
            test_int(it.count, 1);
            test_uint(it.entities[0], e);
            count ++;
        }
        total_count ++;
    }

    test_int(count, 1);
    test_assert(total_count >= count);

    int32_t prev_total_count = total_count;
    count = 0; total_count = 0;

    ecs_remove(world, e, TagA);
    ecs_table_t *table = ecs_get_table(world, e);

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 1));
        test_assert(it.count > 0);
        total_count ++;
        if (it.entities[0] == e) {
            test_assert(table == it.table);
            count ++;
        }
    }

    test_int(count, 1);
    test_assert(total_count == prev_total_count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_singleton_w_optional_new_unset_tables(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Singleton = ecs_entity(world, { .name = "Singleton" });
    ecs_entity_t ecs_id(Singleton) = Singleton;
    ecs_add_pair(world, Singleton, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);

    ecs_add_id(world, ecs_id(Singleton), EcsSingleton);

    ecs_singleton_add(world, Singleton);

    ecs_entity_t e = ecs_new_w(world, TagA);
    ecs_add(world, e, TagB);
    ecs_table_t *table = ecs_get_table(world, e);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Singleton, ?TagC",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0, total_count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 1));
        test_assert(it.count > 0);
        if (it.entities[0] == e) {
            test_assert(table == it.table);
            count ++;
        }
        total_count ++;
    }

    test_int(count, 1);
    test_assert(total_count >= count);

    int32_t prev_total_count = total_count;
    count = 0; total_count = 0;

    ecs_remove(world, e, TagA);
    table = ecs_get_table(world, e);

    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        test_assert(!ecs_field_is_set(&it, 1));
        test_assert(it.count > 0);
        total_count ++;
        if (it.entities[0] == e) {
            test_assert(table == it.table);
            count ++;
        }
    }

    test_int(count, 1);
    test_assert(total_count == prev_total_count);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_query_w_from_entity_match_after(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e1 = ecs_entity(world, { .name = "e" });
    ecs_entity_t e2 = ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, TagB(e)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_add(world, e1, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(ecs_field_src(&it, 0), 0);
    test_uint(ecs_field_id(&it, 0), TagA);
    test_uint(ecs_field_src(&it, 1), e1);
    test_uint(ecs_field_id(&it, 1), TagB);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_query_w_from_singleton_match_after(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_add_id(world, TagB, EcsSingleton);

    ecs_entity_t e2 = ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, TagB",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_singleton_add(world, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(ecs_field_src(&it, 0), 0);
    test_uint(ecs_field_id(&it, 0), TagA);
    test_uint(ecs_field_src(&it, 1), TagB);
    test_uint(ecs_field_id(&it, 1), TagB);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_rematch_after_add_to_recycled_parent(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag, Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new(world);
    test_assert(parent != 0);

    ecs_delete(world, parent);
    test_assert( !ecs_is_alive(world, parent));

    parent = ecs_new(world);
    test_assert(parent != 0);

    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, parent);
    test_assert(e != 0);
    test_assert( ecs_has_pair(world, e, EcsChildOf, parent));
    ecs_add(world, e, Tag);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(ecs_query_next(&it), false);

    ecs_set(world, parent, Position, {10, 20});

    ecs_run_aperiodic(world, 0);

    it = ecs_query_iter(world, q);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 1);

    const Position *p = ecs_field(&it, Position, 1);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    test_assert(ecs_field_src(&it, 1) == parent);
    test_bool(ecs_query_next(&it), false);

    ecs_fini(world);
}

void Cached_query_rematch_optional_after_add(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new(world);
    
    ecs_entity_t e1 = ecs_new_w(world, Position);
    ecs_add_pair(world, e1, EcsIsA, base);
    ecs_entity_t e2 = ecs_new_w(world, Position);
    ecs_add(world, e2, Velocity);
    ecs_entity_t e3 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, ?Velocity(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    /* First iteration, base doesn't have Velocity but query should match with
     * entity anyway since the component is optional */
    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 0);
        Velocity *v = ecs_field(&it, Velocity, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);
        
        if (it.entities[0] == e1) {
            test_assert(v == NULL);
        } else if (it.entities[0] == e2) {
            test_assert(v == NULL);
        } else if (it.entities[0] == e3) {
            test_assert(v == NULL);
        }

        count ++;
    }

    test_int(count, 3);

    /* Add Velocity to base, should trigger rematch */
    ecs_add(world, base, Velocity);

    /* Trigger a merge, which triggers the rematch */
    ecs_readonly_begin(world, false);
    ecs_readonly_end(world);

    /* Second iteration, base has Velocity and entity should be able to access
     * the shared component. */
    it = ecs_query_iter(world, q);
    count = 0;
    
    while (ecs_query_next(&it)) {
        Position *p = ecs_field(&it, Position, 0);
        Velocity *v = ecs_field(&it, Velocity, 1);
        
        test_int(it.count, 1);
        test_assert(p != NULL);
        
        if (it.entities[0] == e1) {
            test_assert(ecs_field_is_set(&it, 1));
            test_assert(v != NULL);
        } else if (it.entities[0] == e2) {
            test_assert(!ecs_field_is_set(&it, 1));
        } else if (it.entities[0] == e3) {
            test_assert(!ecs_field_is_set(&it, 1));
        }

        count ++;
    }
    test_int(count, 3);


    ecs_fini(world);    
}

void Cached_get_owned_tag(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_new_w(world, Tag);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag",
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));

    test_expect_abort();
    test_assert(ecs_field_w_size(&it, 0, 0) == NULL);
}

void Cached_get_shared_tag(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));

    test_expect_abort();
    test_assert(ecs_field_w_size(&it, 0, 0) == NULL);
}

void Cached_explicit_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    /* Ensure query isn't deleted twice when deleting world */
    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_get_column_size(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    
    ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_assert(ecs_query_next(&it));
    test_int(ecs_field_size(&it, 0), sizeof(Position));
    test_assert(!ecs_query_next(&it));


    ecs_fini(world);    
}

void Cached_stresstest_query_free(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Hello = ecs_entity(world, { .name = "Hello" });
    ecs_entity_t ecs_id(Hello) = Hello;
    ecs_add_pair(world, Hello, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, Foo);
    ecs_add(world, e, Bar);
    ecs_add(world, e, Hello);

    /* Create & delete query to test if query is properly unregistered with
     * the table */

    for (int i = 0; i < 10000; i ++) {
        ecs_query_t *q = ecs_query(world, {
            .expr = "Foo",
            .cache_kind = EcsQueryCacheAuto
        });
        ecs_query_fini(q);
    }

    /* If code did not crash, test passes */
    test_assert(true);

    ecs_fini(world);
}

void Cached_query_optional_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add_id(world, e2, TagB);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, ?TagB",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {    
        test_uint(ecs_field_id(&it, 0), TagA);
        test_assert(ecs_field_id(&it, 1) == TagB);
        test_int(it.count, 1);

        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false); 
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true); 
        }

        count ++;
    }

    test_int(count, 2);


    ecs_fini(world);
}

void Cached_query_optional_shared_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    
    ecs_entity_t e1 = ecs_new_w(world, TagA);
    ecs_entity_t e2 = ecs_new_w(world, TagA);
    ecs_add_id(world, e2, TagB);
    
    ecs_entity_t e3 = ecs_new_w(world, TagA);
    ecs_add_pair(world, e3, EcsIsA, e2);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, ?TagB(self|up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    int32_t count = 0;
    
    while (ecs_query_next(&it)) {    
        test_uint(ecs_field_id(&it, 0), TagA);
        test_assert(ecs_field_id(&it, 1) == TagB);
        test_int(it.count, 1);

        if (it.entities[0] == e1) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), false); 
        } else if (it.entities[0] == e2) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true); 
        } else if (it.entities[0] == e3) {
            test_bool(ecs_field_is_set(&it, 0), true);
            test_bool(ecs_field_is_set(&it, 1), true);
        }

        count ++;
    }

    test_int(count, 3);


    ecs_fini(world);
}

void Cached_query_iter_10_tags(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagC = ecs_entity(world, { .name = "TagC" });
    ecs_add_pair(world, TagC, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagD = ecs_entity(world, { .name = "TagD" });
    ecs_add_pair(world, TagD, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagE = ecs_entity(world, { .name = "TagE" });
    ecs_add_pair(world, TagE, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagF = ecs_entity(world, { .name = "TagF" });
    ecs_add_pair(world, TagF, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagG = ecs_entity(world, { .name = "TagG" });
    ecs_add_pair(world, TagG, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagH = ecs_entity(world, { .name = "TagH" });
    ecs_add_pair(world, TagH, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagI = ecs_entity(world, { .name = "TagI" });
    ecs_add_pair(world, TagI, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagJ = ecs_entity(world, { .name = "TagJ" });
    ecs_add_pair(world, TagJ, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagK = ecs_entity(world, { .name = "TagK" });
    ecs_add_pair(world, TagK, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e_1 = ecs_new_w(world, TagA);
    ecs_add_id(world, e_1, TagB);
    ecs_add_id(world, e_1, TagC);
    ecs_add_id(world, e_1, TagD);
    ecs_add_id(world, e_1, TagE);
    ecs_add_id(world, e_1, TagF);
    ecs_add_id(world, e_1, TagG);
    ecs_add_id(world, e_1, TagH);
    ecs_add_id(world, e_1, TagI);
    ecs_add_id(world, e_1, TagJ);
    
    ecs_entity_t e_2 = ecs_new_w(world, TagA);
    ecs_add_id(world, e_2, TagB);
    ecs_add_id(world, e_2, TagC);
    ecs_add_id(world, e_2, TagD);
    ecs_add_id(world, e_2, TagE);
    ecs_add_id(world, e_2, TagF);
    ecs_add_id(world, e_2, TagG);
    ecs_add_id(world, e_2, TagH);
    ecs_add_id(world, e_2, TagI);
    ecs_add_id(world, e_2, TagJ);
    ecs_add_id(world, e_2, TagK); /* 2nd match in different table */

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            {TagA}, {TagB}, {TagC}, {TagD}, {TagE}, {TagF}, {TagG}, {TagH}, 
            {TagI}, {TagJ}
        },
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_iter_t it = ecs_query_iter(world, q);

    test_assert(ecs_query_next(&it));
    test_int(it.count, 1);
    test_int(it.entities[0], e_1);
    test_int(ecs_field_id(&it, 0), TagA);
    test_int(ecs_field_id(&it, 1), TagB);
    test_int(ecs_field_id(&it, 2), TagC);
    test_int(ecs_field_id(&it, 3), TagD);
    test_int(ecs_field_id(&it, 4), TagE);
    test_int(ecs_field_id(&it, 5), TagF);
    test_int(ecs_field_id(&it, 6), TagG);
    test_int(ecs_field_id(&it, 7), TagH);
    test_int(ecs_field_id(&it, 8), TagI);
    test_int(ecs_field_id(&it, 9), TagJ);

    test_assert(ecs_query_next(&it));
    test_int(it.count, 1);
    test_int(it.entities[0], e_2);
    test_int(ecs_field_id(&it, 0), TagA);
    test_int(ecs_field_id(&it, 1), TagB);
    test_int(ecs_field_id(&it, 2), TagC);
    test_int(ecs_field_id(&it, 3), TagD);
    test_int(ecs_field_id(&it, 4), TagE);
    test_int(ecs_field_id(&it, 5), TagF);
    test_int(ecs_field_id(&it, 6), TagG);
    test_int(ecs_field_id(&it, 7), TagH);
    test_int(ecs_field_id(&it, 8), TagI);
    test_int(ecs_field_id(&it, 9), TagJ);

    test_assert(!ecs_query_next(&it));


    ecs_fini(world);
}

typedef struct {
    float v;
} CompA, CompB, CompC, CompD, CompE, CompF, CompG, CompH, CompI, CompJ, CompK,
  CompL, CompM, CompN, CompO, CompP, CompQ, CompR, CompS, CompT, CompU;

void Cached_query_iter_10_components(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, CompA);
    ecs_add_pair(world, ecs_id(CompA), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompB);
    ecs_add_pair(world, ecs_id(CompB), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompC);
    ecs_add_pair(world, ecs_id(CompC), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompD);
    ecs_add_pair(world, ecs_id(CompD), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompE);
    ecs_add_pair(world, ecs_id(CompE), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompF);
    ecs_add_pair(world, ecs_id(CompF), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompG);
    ecs_add_pair(world, ecs_id(CompG), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompH);
    ecs_add_pair(world, ecs_id(CompH), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompI);
    ecs_add_pair(world, ecs_id(CompI), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompJ);
    ecs_add_pair(world, ecs_id(CompJ), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, CompK);
    ecs_add_pair(world, ecs_id(CompK), EcsOnInstantiate, EcsInherit);

    ecs_entity_t e_1 = ecs_insert(world, ecs_value(CompA, {10}));
    ecs_set(world, e_1, CompB, {10});
    ecs_set(world, e_1, CompC, {10});
    ecs_set(world, e_1, CompD, {10});
    ecs_set(world, e_1, CompE, {10});
    ecs_set(world, e_1, CompF, {10});
    ecs_set(world, e_1, CompG, {10});
    ecs_set(world, e_1, CompH, {10});
    ecs_set(world, e_1, CompI, {10});
    ecs_set(world, e_1, CompJ, {10});
    
    ecs_entity_t e_2 = ecs_insert(world, ecs_value(CompA, {10}));
    ecs_set(world, e_2, CompB, {10});
    ecs_set(world, e_2, CompC, {10});
    ecs_set(world, e_2, CompD, {10});
    ecs_set(world, e_2, CompE, {10});
    ecs_set(world, e_2, CompF, {10});
    ecs_set(world, e_2, CompG, {10});
    ecs_set(world, e_2, CompH, {10});
    ecs_set(world, e_2, CompI, {10});
    ecs_set(world, e_2, CompJ, {10});
    ecs_set(world, e_2, CompK, {10});

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            {ecs_id(CompA)}, {ecs_id(CompB)}, {ecs_id(CompC)}, {ecs_id(CompD)}, 
            {ecs_id(CompE)}, {ecs_id(CompF)}, {ecs_id(CompG)}, {ecs_id(CompH)}, 
            {ecs_id(CompI)}, {ecs_id(CompJ)}
        },
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_iter_t it = ecs_query_iter(world, q);

    test_assert(ecs_query_next(&it));
    test_int(it.count, 1);
    test_int(it.entities[0], e_1);
    test_int(ecs_field_id(&it, 0), ecs_id(CompA));
    test_int(ecs_field_id(&it, 1), ecs_id(CompB));
    test_int(ecs_field_id(&it, 2), ecs_id(CompC));
    test_int(ecs_field_id(&it, 3), ecs_id(CompD));
    test_int(ecs_field_id(&it, 4), ecs_id(CompE));
    test_int(ecs_field_id(&it, 5), ecs_id(CompF));
    test_int(ecs_field_id(&it, 6), ecs_id(CompG));
    test_int(ecs_field_id(&it, 7), ecs_id(CompH));
    test_int(ecs_field_id(&it, 8), ecs_id(CompI));
    test_int(ecs_field_id(&it, 9), ecs_id(CompJ));

    int i;
    for (i = 0; i < 10; i ++) {
        CompA *ptr = ecs_field_w_size(&it, sizeof(CompA), i);
        test_assert(ptr != NULL);
        test_int(ptr[0].v, 10);
    }

    test_assert(ecs_query_next(&it));
    test_int(it.count, 1);
    test_int(it.entities[0], e_2);
    test_int(ecs_field_id(&it, 0), ecs_id(CompA));
    test_int(ecs_field_id(&it, 1), ecs_id(CompB));
    test_int(ecs_field_id(&it, 2), ecs_id(CompC));
    test_int(ecs_field_id(&it, 3), ecs_id(CompD));
    test_int(ecs_field_id(&it, 4), ecs_id(CompE));
    test_int(ecs_field_id(&it, 5), ecs_id(CompF));
    test_int(ecs_field_id(&it, 6), ecs_id(CompG));
    test_int(ecs_field_id(&it, 7), ecs_id(CompH));
    test_int(ecs_field_id(&it, 8), ecs_id(CompI));
    test_int(ecs_field_id(&it, 9), ecs_id(CompJ));

    for (i = 0; i < 10; i ++) {
        CompA *ptr = ecs_field_w_size(&it, sizeof(CompA), i);
        test_assert(ptr != NULL);
        test_int(ptr[0].v, 10);
    }

    test_assert(!ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_iter_type_set(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    
    ecs_entity_t e = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_assert(ecs_query_next(&it));
    test_int(it.count, 1);
    test_int(it.entities[0], e);
    test_assert(it.table != NULL);
    const ecs_type_t *type = ecs_table_get_type(it.table);
    test_int(type->count, 1);
    test_int(type->array[0], ecs_id(Position));

    test_assert(!ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_filter_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ .id = ecs_id(Position), .inout = EcsInOutNone }},
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));

    ecs_iter_t it = ecs_query_iter(world, q);

    test_bool(ecs_query_next(&it), true);
    test_assert(it.ids != NULL);
    test_assert(it.ids[0] == ecs_id(Position));

    test_int(it.count, 1);
    test_assert(it.entities != NULL);
    test_assert(it.entities[0] == e);

    test_assert(it.trs != NULL);

    test_bool(ecs_query_next(&it), false);

    ecs_fini(world);
}

void Cached_2_terms_1_filter(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Velocity) }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, e, Velocity, {1, 1});

    ecs_iter_t it = ecs_query_iter(world, q);

    test_bool(ecs_query_next(&it), true);
    test_assert(it.ids != NULL);
    test_assert(it.ids[0] == ecs_id(Position));
    test_assert(it.ids[1] == ecs_id(Velocity));

    test_int(it.count, 1);
    test_assert(it.entities != NULL);
    test_assert(it.entities[0] == e);

    test_assert(it.sizes != NULL);
    test_assert(it.trs != NULL);

    test_assert(ecs_field_w_size(&it, sizeof(Velocity), 1) != NULL);

    test_bool(ecs_query_next(&it), false);

    ecs_fini(world);
}

void Cached_3_terms_2_filter(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .inout = EcsInOutNone },
            { .id = ecs_id(Velocity), .inout = EcsInOutNone },
            { .id = ecs_id(Mass) }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t e = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, e, Velocity, {1, 1});
    ecs_set(world, e, Mass, {1});

    ecs_iter_t it = ecs_query_iter(world, q);

    test_bool(ecs_query_next(&it), true);
    test_assert(it.ids != NULL);
    test_assert(it.ids[0] == ecs_id(Position));
    test_assert(it.ids[1] == ecs_id(Velocity));
    test_assert(it.ids[2] == ecs_id(Mass));

    test_int(it.count, 1);
    test_assert(it.entities != NULL);
    test_assert(it.entities[0] == e);

    test_assert(it.sizes != NULL);
    test_assert(it.trs != NULL);

    test_assert(ecs_field_w_size(&it, sizeof(Mass), 2) != NULL);

    test_bool(ecs_query_next(&it), false);

    ecs_fini(world);
}

void Cached_add_singleton_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { TagA },
            { TagB, .src.id = TagB }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);
    
    ecs_singleton_add(world, TagB);
    test_assert(ecs_has(world, TagB, TagB));

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool (ecs_query_next(&it), true);
    test_int(it.count, 1);
    test_int(it.entities[0], e);
    test_bool (ecs_query_next(&it), false);

    ecs_singleton_remove(world, TagB);
    test_assert(!ecs_has(world, TagB, TagB));

    it = ecs_query_iter(world, q);
    test_bool (ecs_query_next(&it), false);

    ecs_fini(world);
}

void Cached_query_w_component_from_parent_from_non_this(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t parent = ecs_new_w(world, TagB);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { TagA },
            { TagB, .src.id = child|EcsUp, .trav = EcsChildOf }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_add(world, e, TagA);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool (ecs_query_next(&it), true);
    test_int(it.count, 1);
    test_int(it.entities[0], e);
    test_int(it.sources[0], 0);
    test_int(it.sources[1], parent);
    test_bool (ecs_query_next(&it), false);

    ecs_remove_pair(world, child, EcsChildOf, parent);
    it = ecs_query_iter(world, q);
    test_bool (ecs_query_next(&it), false);

    ecs_fini(world);
}

void Cached_create_query_while_pending(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ TagA }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_add(world, e, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_assert( ecs_query_next(&it));
    test_int(it.count, 1);
    test_int(it.entities[0], e);

    test_assert( !ecs_query_next(&it));
    
    ecs_fini(world);
}

void Cached_empty_query(void) {
    ecs_world_t *world = ecs_mini();

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ 0 }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);


    ecs_fini(world);
}

void Cached_implicit_existing_isa_superset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_implicit_new_isa_superset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_superset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_superset_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, e1);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e1);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(it.sources[0], base);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_superset_3_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsIsA, e2);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e1);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e3);
    test_uint(it.sources[0], base);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_superset_2_lvls_owned(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, e1);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e1);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(it.sources[0], e1);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_superset_3_lvls_owned(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsIsA, e2);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e3, Tag);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e1);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(it.sources[0], e1);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e3);
    test_uint(it.sources[0], e2);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_superset_owned_empty_table_after_match(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsIsA, e2);

    ecs_add(world, e1, Tag);
    ecs_add(world, e2, Tag);
    ecs_add(world, e3, Tag);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e1);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(it.sources[0], e1);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e3);
    test_uint(it.sources[0], e2);

    test_bool(false, ecs_query_next(&it));

    ecs_remove_pair(world, e3, EcsIsA, e2);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e1);
    test_uint(it.sources[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(it.sources[0], e1);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_self_superset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(self|up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_childof_superset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsChildOf, base);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_superset_2_targets(void) {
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

    ecs_entity_t t = ecs_new(world);
    ecs_add(world, t, Position);
    ecs_add_pair(world, t, R, e_2);
    ecs_add_pair(world, t, R, e_1);
    ecs_delete(world, t);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up R)",
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_iter_t it = ecs_query_iter(world, q);
    {
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e_1);
        test_uint(it.sources[0], e_0);
        Position *p = ecs_field(&it, Position, 0);
        test_int(p[0].x, 10);
        test_int(p[0].y, 20);
    }

    {
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e_3);
        test_uint(it.sources[0], e_2);
        Position *p = ecs_field(&it, Position, 0);
        test_int(p[0].x, 50);
        test_int(p[0].y, 60);
    }

    {
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(it.entities[0], e_2);
        test_uint(it.sources[0], e_1);
        Position *p = ecs_field(&it, Position, 0);
        test_int(p[0].x, 30);
        test_int(p[0].y, 40);
    }

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_superset_2_relations(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = TagA, .trav = EcsChildOf, .src.id = EcsUp },
            { .id = TagA, .trav = EcsIsA, .src.id = EcsUp },
        },
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t base = ecs_new_w(world, TagA);
    ecs_entity_t parent = ecs_new_w(world, TagA);

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, base);
    ecs_add_pair(world, e1, EcsChildOf, parent);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, base);
    ecs_add_pair(world, e2, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(parent, it.sources[0]);
    test_uint(base, it.sources[1]);
    test_bool(false, ecs_query_next(&it));


    ecs_fini(world);
}

void Cached_superset_2_relations_w_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .trav = EcsChildOf, .src.id = EcsUp },
            { .id = ecs_id(Position), .trav = EcsIsA, .src.id = EcsUp },
        },
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {30, 40}));

    ecs_entity_t e1 = ecs_new(world);
    ecs_add_pair(world, e1, EcsIsA, base);
    ecs_add_pair(world, e1, EcsChildOf, parent);

    ecs_entity_t e2 = ecs_new(world);
    ecs_add_pair(world, e2, EcsIsA, base);
    ecs_add_pair(world, e2, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    {
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(parent, it.sources[0]);
        test_uint(base, it.sources[1]);
        Position *p1 = ecs_field(&it, Position, 0);
        Position *p2 = ecs_field(&it, Position, 1);
        test_assert(p1 != NULL);
        test_assert(p2 != NULL);
        test_int(p1->x, 30); test_int(p1->y, 40);
        test_int(p2->x, 10); test_int(p2->y, 20);
        test_int(p1->x, 30); test_int(p1->y, 40);
        test_int(p2->x, 10); test_int(p2->y, 20);
    }
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_not_pair_relation_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_pair(world, RelA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_pair(world, RelB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);
    
    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !(*, ObjA)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w(world, Foo);
    ecs_entity_t e3 = ecs_new_w(world, Foo);
    ecs_entity_t e4 = ecs_new_w(world, Foo);

    ecs_add_pair(world, e1, RelA, ObjA);
    ecs_add_pair(world, e2, RelA, ObjB);
    ecs_add_pair(world, e3, RelB, ObjA);
    ecs_add_pair(world, e4, RelB, ObjB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(ecs_field_id(&it, 1), ecs_pair(EcsWildcard, ObjA));

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e4);
    test_uint(ecs_field_id(&it, 1), ecs_pair(EcsWildcard, ObjA));

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_not_pair_object_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_pair(world, RelA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_pair(world, RelB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);
    
    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !(RelA, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w(world, Foo);
    ecs_entity_t e3 = ecs_new_w(world, Foo);
    ecs_entity_t e4 = ecs_new_w(world, Foo);

    ecs_add_pair(world, e1, RelA, ObjA);
    ecs_add_pair(world, e2, RelA, ObjB);
    ecs_add_pair(world, e3, RelB, ObjA);
    ecs_add_pair(world, e4, RelB, ObjB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e3);
    test_uint(ecs_field_id(&it, 1), ecs_pair(RelA, EcsWildcard));

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e4);
    test_uint(ecs_field_id(&it, 1), ecs_pair(RelA, EcsWildcard));

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_two_pair_wildcards_one_not(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_pair(world, RelA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_pair(world, RelB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);
    
    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, (RelA, *), !(RelB, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w(world, Foo);
    ecs_entity_t e3 = ecs_new_w(world, Foo);
    ecs_entity_t e4 = ecs_new_w(world, Foo);

    ecs_add_pair(world, e1, RelA, ObjA);
    ecs_add_pair(world, e1, RelB, ObjA);

    ecs_add_pair(world, e2, RelA, ObjA);

    ecs_add_pair(world, e3, RelA, ObjB);
    ecs_add_pair(world, e3, RelB, ObjB);

    ecs_add_pair(world, e4, RelA, ObjB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(ecs_field_id(&it, 0), Foo);
    test_uint(ecs_field_id(&it, 1), ecs_pair(RelA, ObjA));
    test_uint(ecs_field_id(&it, 2), ecs_pair(RelB, EcsWildcard));

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e4);
    test_uint(ecs_field_id(&it, 0), Foo);
    test_uint(ecs_field_id(&it, 1), ecs_pair(RelA, ObjB));
    test_uint(ecs_field_id(&it, 2), ecs_pair(RelB, EcsWildcard));

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_two_pair_wildcards_one_not_any(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelA = ecs_entity(world, { .name = "RelA" });
    ecs_add_pair(world, RelA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t RelB = ecs_entity(world, { .name = "RelB" });
    ecs_add_pair(world, RelB, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjA = ecs_entity(world, { .name = "ObjA" });
    ecs_add_pair(world, ObjA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t ObjB = ecs_entity(world, { .name = "ObjB" });
    ecs_add_pair(world, ObjB, EcsOnInstantiate, EcsInherit);
    
    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, (RelA, *), !(RelB, _)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w(world, Foo);
    ecs_entity_t e3 = ecs_new_w(world, Foo);
    ecs_entity_t e4 = ecs_new_w(world, Foo);

    ecs_add_pair(world, e1, RelA, ObjA);
    ecs_add_pair(world, e1, RelB, ObjA);

    ecs_add_pair(world, e2, RelA, ObjA);

    ecs_add_pair(world, e3, RelA, ObjB);
    ecs_add_pair(world, e3, RelB, ObjB);

    ecs_add_pair(world, e4, RelA, ObjB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e2);
    test_uint(ecs_field_id(&it, 0), Foo);
    test_uint(ecs_field_id(&it, 1), ecs_pair(RelA, ObjA));

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e4);
    test_uint(ecs_field_id(&it, 0), Foo);
    test_uint(ecs_field_id(&it, 1), ecs_pair(RelA, ObjB));

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_rematch(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t base_2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base_1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 2);
    test_uint(it.entities[0], base_1);
    test_uint(it.entities[1], base_2);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 30);
    test_int(p[1].y, 40);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_uint(it.sources[0], base_1);
    test_bool(false, ecs_query_next(&it));

    ecs_remove_pair(world, inst, EcsIsA, base_1);
    ecs_add_pair(world, inst, EcsIsA, base_2);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 2);
    test_uint(it.entities[0], base_1);
    test_uint(it.entities[1], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 30);
    test_int(p[1].y, 40);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);
    test_uint(it.sources[0], base_2);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_childof_rematch(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t base_2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsChildOf, base_1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_uint(it.sources[0], base_1);
    test_bool(false, ecs_query_next(&it));

    ecs_add_pair(world, inst, EcsChildOf, base_2);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);
    test_uint(it.sources[0], base_2);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_unmatch(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t base_2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base_1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 2);
    test_uint(it.entities[0], base_1);
    test_uint(it.entities[1], base_2);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 30);
    test_int(p[1].y, 40);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_uint(it.sources[0], base_1);
    test_bool(false, ecs_query_next(&it));

    ecs_remove(world, base_1, Position);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);
    test_uint(it.sources[0], 0);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_childof_unmatch(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t inst = ecs_new_w_pair(world, EcsChildOf, base_1);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_uint(it.sources[0], base_1);
    test_bool(false, ecs_query_next(&it));

    ecs_remove(world, base_1, Position);

    it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_isa_rematch_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t base_2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t base = ecs_new_w_pair(world, EcsIsA, base_1);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 2);
    test_uint(it.entities[0], base_1);
    test_uint(it.entities[1], base_2);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 30);
    test_int(p[1].y, 40);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], base_1);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base_1);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_remove_pair(world, base, EcsIsA, base_1);
    ecs_add_pair(world, base, EcsIsA, base_2);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 2);
    test_uint(it.entities[0], base_1);
    test_uint(it.entities[1], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_int(p[1].x, 30);
    test_int(p[1].y, 40);
    test_uint(it.sources[0], 0);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_childof_rematch_2_lvls(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t base_2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t base = ecs_new_w_pair(world, EcsChildOf, base_1);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsChildOf, base);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], base_1);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base_1);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_add_pair(world, base, EcsChildOf, base_2);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);
    test_uint(it.sources[0], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_childof_rematch_from_isa(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_1 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t base_2 = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t base = ecs_new_w_pair(world, EcsIsA, base_1);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsChildOf, base);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base_1);
    Position *p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 10);
    test_int(p[0].y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_remove_pair(world, base, EcsIsA, base_1);
    ecs_add_pair(world, base, EcsIsA, base_2);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_uint(it.sources[0], base_2);
    p = ecs_field(&it, Position, 0);
    test_int(p[0].x, 30);
    test_int(p[0].y, 40);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_rematch_optional_ref(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag, ?Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t child = ecs_new_w(world, Tag);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_uint(0, it.sources[0]);
    test_uint(parent, it.sources[1]);
    Position *p = ecs_field(&it, Position, 1);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_remove(world, parent, Position);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));
    test_uint(0, it.sources[0]);
    test_uint(0, it.sources[1]);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_optional_ref_w_2_refs(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t ecs_id(Tag) = Tag;
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Tag, Velocity(up), ?Position(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_set(world, parent, Velocity, {1, 2});
    ecs_entity_t child = ecs_new_w(world, Tag);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 2));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 2));
    test_uint(0, it.sources[0]);
    test_uint(parent, it.sources[1]);
    Velocity *v = ecs_field(&it, Velocity, 1);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
    Position *p = ecs_field(&it, Position, 2);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_remove(world, parent, Position);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(Tag, ecs_field_id(&it, 0));
    test_uint(ecs_id(Velocity), ecs_field_id(&it, 1));
    test_uint(ecs_id(Position), ecs_field_id(&it, 2));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(false, ecs_field_is_set(&it, 2));
    test_uint(0, it.sources[0]);
    test_uint(parent, it.sources[1]);
    test_uint(0, it.sources[2]);
    v = ecs_field(&it, Velocity, 1);
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_rematch_optional_ref_tag_w_ref_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagA = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t ecs_id(TagA) = TagA;
    ecs_add_pair(world, TagA, EcsOnInstantiate, EcsInherit);
    ecs_entity_t TagB = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t ecs_id(TagB) = TagB;
    ecs_add_pair(world, TagB, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .expr = "TagA, ?Position(up), TagB(up)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_add(world, parent, TagB);

    ecs_entity_t child = ecs_new_w(world, TagA);
    ecs_add_pair(world, child, EcsChildOf, parent);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(true, ecs_field_is_set(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 2));
    test_uint(0, it.sources[0]);
    test_uint(parent, it.sources[1]);
    test_uint(parent, it.sources[2]);
    Position *p = ecs_field(&it, Position, 1);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_remove(world, parent, Position);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(TagA, ecs_field_id(&it, 0));
    test_uint(ecs_id(Position), ecs_field_id(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 0));
    test_bool(false, ecs_field_is_set(&it, 1));
    test_bool(true, ecs_field_is_set(&it, 2));
    test_uint(0, it.sources[0]);
    test_uint(0, it.sources[1]);
    test_uint(parent, it.sources[2]);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_match_query_expr_from_scope(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t foo = ecs_entity_init(world, &(ecs_entity_desc_t){
        .name = "Foo"
    });

    ecs_entity_t bar = ecs_entity_init(world, &(ecs_entity_desc_t){
        .name = "Foo.Bar"
    });

    ecs_set_scope(world, foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Bar",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_set_scope(world, 0);

    ecs_entity_t e = ecs_new_w_id(world, bar);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(bar, ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_query_long_or_w_ref(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t A = ecs_entity(world, { .name = "A" });
    ecs_entity_t ecs_id(A) = A;
    ecs_add_pair(world, A, EcsOnInstantiate, EcsInherit);
    ecs_entity_t B = ecs_entity(world, { .name = "B" });
    ecs_add_pair(world, B, EcsOnInstantiate, EcsInherit);
    ecs_entity_t C = ecs_entity(world, { .name = "C" });
    ecs_add_pair(world, C, EcsOnInstantiate, EcsInherit);
    ecs_entity_t D = ecs_entity(world, { .name = "D" });
    ecs_add_pair(world, D, EcsOnInstantiate, EcsInherit);
    ecs_entity_t E = ecs_entity(world, { .name = "E" });
    ecs_add_pair(world, E, EcsOnInstantiate, EcsInherit);
    ecs_entity_t F = ecs_entity(world, { .name = "F" });
    ecs_add_pair(world, F, EcsOnInstantiate, EcsInherit);
    ecs_entity_t G = ecs_entity(world, { .name = "G" });
    ecs_add_pair(world, G, EcsOnInstantiate, EcsInherit);
    ecs_entity_t H = ecs_entity(world, { .name = "H" });
    ecs_add_pair(world, H, EcsOnInstantiate, EcsInherit);
    ecs_entity_t I = ecs_entity(world, { .name = "I" });
    ecs_add_pair(world, I, EcsOnInstantiate, EcsInherit);
    ecs_entity_t J = ecs_entity(world, { .name = "J" });
    ecs_add_pair(world, J, EcsOnInstantiate, EcsInherit);
    ecs_entity_t K = ecs_entity(world, { .name = "K" });
    ecs_add_pair(world, K, EcsOnInstantiate, EcsInherit);
    ecs_entity_t L = ecs_entity(world, { .name = "L" });
    ecs_add_pair(world, L, EcsOnInstantiate, EcsInherit);
    ecs_entity_t M = ecs_entity(world, { .name = "M" });
    ecs_add_pair(world, M, EcsOnInstantiate, EcsInherit);
    ecs_entity_t N = ecs_entity(world, { .name = "N" });
    ecs_add_pair(world, N, EcsOnInstantiate, EcsInherit);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_entity_t e2 = ecs_new_w(world, A);

    ecs_query_t *q = ecs_query(world, {
       .expr = 
        "Position(e), A || B || C || D || E || F || G || H || I || J || K || L ||"
        "M || N",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(A, ecs_field_id(&it, 1));
    test_uint(e2, it.entities[0]);
    test_uint(e, it.sources[0]);
    test_uint(0, it.sources[1]);

    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_query_w_pair_id_and_subj(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Obj = ecs_entity(world, { .name = "Obj" });
    ecs_add_pair(world, Obj, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Subj = ecs_entity(world, { .name = "Subj" });
    ecs_add_pair(world, Subj, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{
            .id = ecs_pair(Rel, Obj), .src.id = Subj
        }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_add_pair(world, Subj, Rel, Obj);

    it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 0);
    test_uint(it.sources[0], Subj);
    test_uint(it.ids[0], ecs_pair(Rel, Obj));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_delete_overridden_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new(world);
    ecs_entity_t base = ecs_new_w_id(world, tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = tag }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(tag, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_delete_with(world, tag); /* should not rematch */

    it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_assert(info != NULL);
    test_assert(info->rematch_count_total == 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_delete_inherited_tag(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t tag = ecs_new_w_pair(world, EcsOnInstantiate, EcsInherit);
    ecs_entity_t base = ecs_new_w_id(world, tag);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = tag }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(tag, ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(tag, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_delete_with(world, tag);

    it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_delete_rel_of_inherited_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t obj = ecs_new(world);
    ecs_entity_t base = ecs_new_w_pair(world, rel, obj);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_pair(rel, obj) }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(ecs_pair(rel, obj), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(ecs_pair(rel, obj), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_delete_with(world, ecs_pair(rel, EcsWildcard));

    it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_rematch_after_delete_obj_of_inherited_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t obj = ecs_new(world);
    ecs_entity_t base = ecs_new_w_pair(world, rel, obj);
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_pair(rel, obj) }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(base, it.entities[0]);
    test_uint(ecs_pair(rel, obj), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(inst, it.entities[0]);
    test_uint(ecs_pair(rel, obj), ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_delete_with(world, ecs_pair(EcsWildcard, obj));

    it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_rematch_empty(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t base = ecs_new(world);
    ecs_table_t *table = ecs_table_add_id(world, NULL, ecs_pair(EcsIsA, base));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, base, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(base, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }
    
    ecs_entity_t e = ecs_new_w_table(world, table);

    {
        ecs_iter_t it = ecs_query_iter(world, q);

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(base, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(base, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_empty_table_w_superset(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { Bar, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t base = ecs_new(world);
    ecs_add(world, base, Foo);
    test_assert( ecs_is_alive(world, base));

    ecs_delete_with(world, Foo);
    test_assert( !ecs_is_alive(world, base));

    base = ecs_new(world);
    ecs_add(world, base, Foo);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);
    ecs_add(world, inst, Bar);

    ecs_run_aperiodic(world, 0); // force table (IsA, base) to empty list

    ecs_remove(world, inst, Bar);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], base);

    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], inst);
    test_bool(false, ecs_query_next(&it));

    ecs_fini(world);
}

void Cached_2_self_up_terms_new_tables(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tag = ecs_entity(world, { .name = "Tag" });
    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Tag, Foo(self|up IsA)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_entity_t parent_a = ecs_entity(world, {0});
    ecs_add_id(world, parent_a, Tag);
    ecs_entity_t parent_b = ecs_entity(world, {0});
    ecs_add_id(world, parent_b, Tag);
    ecs_add_id(world, parent_b, Foo);
    ecs_entity_t e_1 = ecs_entity(world, {0});
    ecs_add_id(world, e_1, Tag);
    ecs_add_pair(world, e_1, EcsIsA, parent_a);
    ecs_entity_t e_2 = ecs_entity(world, {0});
    ecs_add_id(world, e_2, Tag);
    ecs_add_pair(world, e_2, EcsIsA, parent_b);
    ecs_entity_t e_3 = ecs_entity(world, {0});
    ecs_add_id(world, e_3, Tag);
    ecs_add_pair(world, e_3, EcsIsA, e_2);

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

void Cached_this_self_up_childof_pair_new_tables(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_pair(world, Rel, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_add_pair(world, Tgt, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Rel(self|up, Tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_entity_t p0 = ecs_new(world);
    ecs_entity_t p1 = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t p2 = ecs_new_w_pair(world, Rel, Tgt);
    ecs_entity_t p3 = ecs_new_w_pair(world, Rel, Tgt);
    ecs_add(world, p3, Bar);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p1);
    ecs_add(world, e2, Bar);

    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_entity_t e4 = ecs_new_w_pair(world, EcsChildOf, p2);
    ecs_add(world, e4, Bar);

    ecs_entity_t e5 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_entity_t e6 = ecs_new_w_pair(world, EcsChildOf, e2);
    ecs_add(world, e6, Bar);

    ecs_entity_t e7 = ecs_new_w_pair(world, EcsChildOf, p3);

    ecs_new_w_pair(world, EcsChildOf, p0);

    ecs_iter_t it = ecs_query_iter(world, r);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(p1, it.entities[0]);
    test_uint(p2, it.entities[1]);
    test_uint(0, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(p3, it.entities[0]);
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
    test_uint(e7, it.entities[0]);
    test_uint(p3, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Rel, Tgt), ecs_field_id(&it, 0));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(r);

    ecs_fini(world);
}

void Cached_up_w_delete_table_and_move_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    ecs_remove(world, p, Position);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_add(world, p, Position);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_add(world, p, Foo);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 10);
        test_int(p->y, 20);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_fini(world);
}

void Cached_cascade_default_group_reinsert_after_empty_table_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position, ?Position(cascade)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t p = ecs_new(world);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_set(world, c, Position, {10, 20});

    ecs_entity_t e1 = ecs_new(world);
    ecs_set(world, e1, Position, {1, 2});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_bool(true, ecs_query_next(&it));
    test_bool(false, ecs_query_next(&it));

    ecs_delete(world, e1);

    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_entity_t e2 = ecs_new(world);
    ecs_set(world, e2, Position, {3, 4});

    ecs_delete(world, e2);

    /* Reproduces assert in flecs_query_cache_remove_group:
     * ecs_assert(cur != NULL, ECS_INTERNAL_ERROR, NULL);
     */
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });
    ecs_delete_empty_tables(world, &(ecs_delete_empty_tables_desc_t) {
        .delete_generation = 1
    });

    ecs_fini(world);
}

void Cached_match_count_after_rematch(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t p = ecs_new_w(world, Position);
    ecs_entity_t c = ecs_new_w_pair(world, EcsChildOf, p);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(c, it.entities[0]);
        test_uint(p, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    int32_t match_count = ecs_query_match_count(q);
    ecs_remove(world, p, Position);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    test_assert(match_count != ecs_query_match_count(q));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_parent_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p1 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p1);

    ecs_entity_t p2 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    const ecs_world_info_t *info = ecs_get_world_info(world);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);
    
    ecs_delete(world, p1);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);

    ecs_delete(world, p2);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_parent_create(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t p1 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p1);

    ecs_entity_t p2 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    const ecs_world_info_t *info = ecs_get_world_info(world);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);
    
    ecs_entity_t p3 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p3);

    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_batched_parent_create(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t p1 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p1);

    ecs_entity_t p2 = ecs_new_w(world, Position);
    ecs_new_w_pair(world, EcsChildOf, p2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    const ecs_world_info_t *info = ecs_get_world_info(world);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);
    
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t p3 = ecs_new_w(stage_1, Position);
    ecs_add(stage_1, p3, Velocity);
    ecs_new_w_pair(stage_1, EcsChildOf, p3);
    ecs_merge(stage_1);

    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_instantiate(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_add(world, base, Position);
    ecs_new_w_pair(world, EcsChildOf, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    const ecs_world_info_t *info = ecs_get_world_info(world);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);
    
    ecs_new_w_pair(world, EcsIsA, base);

    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_batched_instantiate(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_add(world, base, Position);
    ecs_new_w_pair(world, EcsChildOf, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    const ecs_world_info_t *info = ecs_get_world_info(world);
    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);
    
    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_entity_t i = ecs_new_w_pair(stage_1, EcsIsA, base);
    ecs_add(stage_1, i, Velocity);
    ecs_merge(stage_1);

    { ecs_iter_t it = ecs_query_iter(world, q); ecs_iter_fini(&it); }
    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_delete_base_of_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_base_1 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base_base_1, Position, {10, 20});

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base, EcsIsA, base_base_1);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(base_base_1, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, base_base_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_delete_first_base_of_base(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base_base_1 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base_base_1, Position, {10, 20});

    ecs_entity_t base_base_2 = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base_base_2, Position, {20, 30});

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_add_pair(world, base, EcsIsA, base_base_1);
    ecs_add_pair(world, base, EcsIsA, base_base_2);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(base_base_1, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10);
            test_int(p->y, 20);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, base_base_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(base_base_2, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 20);
            test_int(p->y, 30);
        }
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_remove_all(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_bool(true, ecs_field_is_set(&it, 0));
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove_all(world, ecs_id(Foo));
    test_assert(ecs_is_alive(world, Foo));
    test_assert(!ecs_has(world, child, Foo));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_delete_with(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    const ecs_world_info_t *info = ecs_get_world_info(world);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_bool(true, ecs_field_is_set(&it, 0));
        test_uint(parent, ecs_field_src(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete_with(world, ecs_id(Foo));
    test_assert(ecs_is_alive(world, Foo));
    test_assert(!ecs_is_alive(world, child));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    test_int(info->rematch_count_total, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_delete_with_isa_target_w_up_match(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsDontInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .flags = EcsQueryDetectChanges,
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Foo);
    ecs_set(world, base, Position, {10, 20});
    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, base);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(base, ecs_field_src(&it, 0));
        test_bool(true, ecs_iter_changed(&it));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete_with(world, Foo);
    test_assert(!ecs_is_alive(world, base));
    test_assert(ecs_is_alive(world, inst));
    test_assert(!ecs_has_pair(world, inst, EcsIsA, EcsWildcard));

    ecs_entity_t recycled = ecs_new(world);
    test_assert((uint32_t)recycled == (uint32_t)base);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_match_parent_component_before_query(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);
    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Cached_match_parent_component_after_query(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);

    ecs_query_t *q_a = ecs_query(world, {
        .terms = {{ ecs_childof(parent_a) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_a != NULL);

    ecs_query_t *q_b = ecs_query(world, {
        .terms = {{ ecs_childof(parent_b) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_b != NULL);

    ecs_query_t *q_c = ecs_query(world, {
        .terms = {{ ecs_childof(parent_c) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_c != NULL);

    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    {
        ecs_iter_t it = ecs_query_iter(world, q_a);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_b);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_c);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q_a);
    ecs_query_fini(q_b);
    ecs_query_fini(q_c);

    ecs_fini(world);
}

void Cached_match_parent_component_before_query_w_tag(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);
    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_add(world, child_a, Foo);
    ecs_add(world, child_b, Foo);
    ecs_add(world, child_c, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a) }, { Foo }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b) }, { Foo }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c) }, { Foo }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Cached_match_parent_component_after_query_w_tag(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);

    ecs_query_t *q_a = ecs_query(world, {
        .terms = {{ ecs_childof(parent_a) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_a != NULL);

    ecs_query_t *q_b = ecs_query(world, {
        .terms = {{ ecs_childof(parent_b) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_b != NULL);

    ecs_query_t *q_c = ecs_query(world, {
        .terms = {{ ecs_childof(parent_c) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_c != NULL);

    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_add(world, child_a, Foo);
    ecs_add(world, child_b, Foo);
    ecs_add(world, child_c, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q_a);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_b);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_c);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q_a);
    ecs_query_fini(q_b);
    ecs_query_fini(q_c);

    ecs_fini(world);
}

void Cached_this_written_match_parent_component_before_query(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);
    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_add(world, child_a, Foo);
    ecs_add(world, child_b, Foo);
    ecs_add(world, child_c, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(parent_a) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(parent_b) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(parent_c) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Cached_this_written_match_parent_component_after_query(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);

    ecs_query_t *q_a = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_a) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_a != NULL);

    ecs_query_t *q_b = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_b) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_b != NULL);

    ecs_query_t *q_c = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_c) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_c != NULL);

    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_add(world, child_a, Foo);
    ecs_add(world, child_b, Foo);
    ecs_add(world, child_c, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q_a);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_b);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_c);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q_a);
    ecs_query_fini(q_b);
    ecs_query_fini(q_c);

    ecs_fini(world);
}

void Cached_match_parent_component_before_query_w_tag_add_tag_first(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w(world, Foo);
    ecs_entity_t child_b = ecs_new_w(world, Foo);
    ecs_entity_t child_c = ecs_new_w(world, Foo);

    ecs_set(world, child_a, EcsParent, {parent_a});
    ecs_set(world, child_b, EcsParent, {parent_b});
    ecs_set(world, child_c, EcsParent, {parent_c});

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a) }, { Foo }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b) }, { Foo }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c) }, { Foo }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Cached_match_parent_component_after_query_w_tag_add_tag_first(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);

    ecs_query_t *q_a = ecs_query(world, {
        .terms = {{ ecs_childof(parent_a) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_a != NULL);

    ecs_query_t *q_b = ecs_query(world, {
        .terms = {{ ecs_childof(parent_b) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_b != NULL);

    ecs_query_t *q_c = ecs_query(world, {
        .terms = {{ ecs_childof(parent_c) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_c != NULL);

    ecs_entity_t child_a = ecs_new_w(world, Foo);
    ecs_entity_t child_b = ecs_new_w(world, Foo);
    ecs_entity_t child_c = ecs_new_w(world, Foo);

    ecs_set(world, child_a, EcsParent, {parent_a});
    ecs_set(world, child_b, EcsParent, {parent_b});
    ecs_set(world, child_c, EcsParent, {parent_c});

    {
        ecs_iter_t it = ecs_query_iter(world, q_a);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_b);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_c);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q_a);
    ecs_query_fini(q_b);
    ecs_query_fini(q_c);

    ecs_fini(world);
}

void Cached_this_written_match_parent_component_before_query_add_tag_first(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w(world, Foo);
    ecs_entity_t child_b = ecs_new_w(world, Foo);
    ecs_entity_t child_c = ecs_new_w(world, Foo);

    ecs_set(world, child_a, EcsParent, {parent_a});
    ecs_set(world, child_b, EcsParent, {parent_b});
    ecs_set(world, child_c, EcsParent, {parent_c});

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(parent_a) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(parent_b) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ Foo }, { ecs_childof(parent_c) }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Cached_this_written_match_parent_component_after_query_add_tag_first(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);

    ecs_query_t *q_a = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_a) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_a != NULL);

    ecs_query_t *q_b = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_b) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_b != NULL);

    ecs_query_t *q_c = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(parent_c) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_c != NULL);

    ecs_entity_t child_a = ecs_new_w(world, Foo);
    ecs_entity_t child_b = ecs_new_w(world, Foo);
    ecs_entity_t child_c = ecs_new_w(world, Foo);

    ecs_set(world, child_a, EcsParent, {parent_a});
    ecs_set(world, child_b, EcsParent, {parent_b});
    ecs_set(world, child_c, EcsParent, {parent_c});

    {
        ecs_iter_t it = ecs_query_iter(world, q_a);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_b);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_c);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(Foo, ecs_field_id(&it, 0));
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q_a);
    ecs_query_fini(q_b);
    ecs_query_fini(q_c);

    ecs_fini(world);
}

void Cached_match_parent_component_before_query_w_not_tag(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);
    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t child_a_ = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b_ = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c_ = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_add(world, child_a_, Foo);
    ecs_add(world, child_b_, Foo);
    ecs_add(world, child_c_, Foo);

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_a) }, { Foo, .oper = EcsNot }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_b) }, { Foo, .oper = EcsNot }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    {
        ecs_query_t *q = ecs_query(world, {
            .terms = {{ ecs_childof(parent_c) }, { Foo, .oper = EcsNot }},
            .cache_kind = EcsQueryCacheAuto
        });

        test_assert(q != NULL);

        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));

        ecs_query_fini(q);
    }

    ecs_fini(world);
}

void Cached_match_parent_component_after_query_w_not_tag(void) {
    ecs_world_t *world = ecs_mini();
    
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t parent_c = ecs_new(world);

    ecs_query_t *q_a = ecs_query(world, {
        .terms = {{ ecs_childof(parent_a) }, { Foo, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_a != NULL);

    ecs_query_t *q_b = ecs_query(world, {
        .terms = {{ ecs_childof(parent_b) }, { Foo, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_b != NULL);

    ecs_query_t *q_c = ecs_query(world, {
        .terms = {{ ecs_childof(parent_c) }, { Foo, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q_c != NULL);

    ecs_entity_t child_a = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_entity_t child_a_ = ecs_insert(world, ecs_value(EcsParent, {parent_a}));
    ecs_entity_t child_b_ = ecs_insert(world, ecs_value(EcsParent, {parent_b}));
    ecs_entity_t child_c_ = ecs_insert(world, ecs_value(EcsParent, {parent_c}));

    ecs_add(world, child_a_, Foo);
    ecs_add(world, child_b_, Foo);
    ecs_add(world, child_c_, Foo);

    {
        ecs_iter_t it = ecs_query_iter(world, q_a);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_a, it.entities[0]);
        test_uint(ecs_childof(parent_a), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_b);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_b, it.entities[0]);
        test_uint(ecs_childof(parent_b), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q_c);
        test_bool(true, ecs_query_next(&it));
        test_int(it.count, 1);
        test_uint(child_c, it.entities[0]);
        test_uint(ecs_childof(parent_c), ecs_field_id(&it, 0));
        test_uint(Foo, ecs_field_id(&it, 1));
        test_uint(0, ecs_field_src(&it, 0));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(true, ecs_field_is_set(&it, 0));
        test_bool(false, ecs_field_is_set(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q_a);
    ecs_query_fini(q_b);
    ecs_query_fini(q_c);

    ecs_fini(world);
}

void Cached_up_w_parent_component_create_before_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_up_w_parent_component_create_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_up_w_parent_component_create_after_query_reverse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t child = ecs_insert(world, ecs_value(EcsParent, {parent}));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_up_w_parent_component_create_after_query_add_comp_after_hierarchy(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_new(world);
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_set(world, root_a, Position, {10, 20});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_self_up_w_parent_component_create_before_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf|EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(root_a, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_self_up_w_parent_component_create_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf|EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(root_a, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(0, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_this_up_w_3_levels_ccc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_up_w_3_levels_ccp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_up_w_3_levels_cpc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_up_w_3_levels_cpp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_up_w_3_levels_pcc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_up_w_3_levels_pcp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_up_w_3_levels_ppc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);
    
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

void Cached_this_up_w_3_levels_ppp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_tag_w_up_w_3_levels_ccc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_ccp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_cpc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_cpp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_pcc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_pcp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_ppc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_tag_w_up_w_3_levels_ppp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_ccc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_ccp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_cpc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_cpp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_pcc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_pcp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_ppc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_up_w_tag_w_3_levels_ppp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

    ecs_add(world, e0, Foo);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);
    ecs_add(world, e3, Foo);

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

void Cached_this_self_up_w_3_levels_ccc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_self_up_w_3_levels_ccp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_self_up_w_3_levels_cpc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_self_up_w_3_levels_cpp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, e0);
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_self_up_w_3_levels_pcc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_self_up_w_3_levels_pcp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, e1);
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_this_self_up_w_3_levels_ppc_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsChildOf, e2);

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

void Cached_this_self_up_w_3_levels_ppp_after_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsSelf | EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t e0 = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e1 = ecs_insert(world, ecs_value(EcsParent, {e0}));
    ecs_entity_t e2 = ecs_insert(world, ecs_value(EcsParent, {e1}));
    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {e2}));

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

void Cached_rematch_after_reparent_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }

        test_bool(false, ecs_query_next(&it));
    }

    ecs_set(world, parent, EcsParent, {root_b});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_b, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 30); test_int(p->y, 40);
        }

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_b, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 30); test_int(p->y, 40);
        }

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_after_reparent_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));

    const ecs_world_info_t *info = ecs_get_world_info(world);
    test_assert(info != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_a, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
        }

        test_bool(false, ecs_query_next(&it));
    }

    ecs_set(world, parent, EcsParent, {root_b});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(ecs_id(Position), ecs_field_id(&it, 0));
        test_uint(root_b, ecs_field_src(&it, 0));
        {
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 30); test_int(p->y, 40);
        }

        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    test_int(info->rematch_count_total, 0);

    ecs_fini(world);
}

void Cached_filter_term_not_term_table_recycle(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Body);
    ECS_TAG(world, Rotation);
    ECS_TAG(world, Position);

    ecs_entity_t prefab_root = ecs_entity(world, { .name = "prefab_root" });
    ecs_add_id(world, prefab_root, EcsPrefab);

    ecs_entity_t child = ecs_entity(world, { .name = "child" });
    ecs_add_pair(world, child, EcsChildOf, prefab_root);
    ecs_add_id(world, child, Position);

    ecs_entity_t prefab = ecs_entity(world, { .name = "prefab" });
    ecs_add_id(world, prefab, EcsPrefab);
    ecs_add_pair(world, prefab, EcsIsA, prefab_root);
    ecs_add_id(world, prefab, Body);

    ecs_entity_t dummy_prefab_root = ecs_entity(world,
        { .name = "dummy_prefab_root" });
    ecs_entity_t dummy = ecs_entity(world, { .name = "dummy" });
    ecs_add_pair(world, dummy, EcsChildOf, dummy_prefab_root);
    ecs_add_pair(world, dummy, EcsIsA, prefab);

    ecs_query_t *position_q = ecs_query(world, {
        .terms = {{ Position }},
    });
    {
        ecs_iter_t it = ecs_query_iter(world, position_q);
        while (ecs_query_next(&it)) {
            for (int i = 0; i < it.count; i ++) {
                ecs_add_id(world, it.entities[i], Rotation);
            }
        }
    }

    ecs_query_t *body_q = ecs_query(world, {
        .terms = {
            { Body, .inout = EcsInOutFilter },
            { Rotation, .oper = EcsNot },
        },
        .cache_kind = EcsQueryCacheAuto
    });

    {
        ecs_iter_t it = ecs_query_iter(world, body_q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(dummy, it.entities[0]);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, dummy_prefab_root);

    ecs_entity_t scene = ecs_entity(world, { .name = "scene" });
    ecs_entity_t entity = ecs_entity(world, { .name = "entity" });
    ecs_add_pair(world, entity, EcsChildOf, scene);
    ecs_add_pair(world, entity, EcsIsA, prefab);

    {
        ecs_iter_t it = ecs_query_iter(world, body_q);
        while (ecs_query_next(&it)) {
            for (int i = 0; i < it.count; i ++) {
                ecs_entity_t e = it.entities[i];
                test_assert(ecs_has_id(world, e, Body));
                test_assert(!ecs_owns_id(world, e, Rotation));
            }
        }
    }

    ecs_query_fini(position_q);
    ecs_query_fini(body_q);

    ecs_fini(world);
}

void Cached_rematch_inherited_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Likes = ecs_new(world);
    ecs_add_pair(world, Likes, EcsOnInstantiate, EcsInherit);

    ecs_entity_t A = ecs_entity(world, { .name = "A" });
    ecs_entity_t B = ecs_entity(world, { .name = "B" });
    ecs_entity_t C = ecs_entity(world, { .name = "C" });

    ecs_entity_t prefab = ecs_entity(world, {0});
    ecs_add_id(world, prefab, EcsPrefab);
    ecs_add_pair(world, prefab, Likes, A);
    ecs_add_pair(world, prefab, Likes, B);
    ecs_add_pair(world, prefab, Likes, C);

    ecs_entity_t inst = ecs_new_w_pair(world, EcsIsA, prefab);
    test_assert(inst != 0);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ .id = ecs_pair(Likes, EcsWildcard) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_uint(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(ecs_pair(Likes, A), ecs_field_id(&it, 0));
        test_uint(prefab, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove_pair(world, prefab, Likes, A);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_uint(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(ecs_pair(Likes, B), ecs_field_id(&it, 0));
        test_uint(prefab, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove_pair(world, prefab, Likes, B);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_uint(1, it.count);
        test_uint(inst, it.entities[0]);
        test_uint(ecs_pair(Likes, C), ecs_field_id(&it, 0));
        test_uint(prefab, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove_pair(world, prefab, Likes, C);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_fixed_src_wildcard_before_cache(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_entity_t Likes = ecs_new(world);
    ecs_entity_t A = ecs_new(world), B = ecs_new(world), C = ecs_new(world);

    ecs_entity_t src = ecs_new(world);
    ecs_add_pair(world, src, Likes, A);
    ecs_add_pair(world, src, Likes, B);
    ecs_add_pair(world, src, Likes, C);

    ecs_entity_t parent = ecs_new(world);
    ecs_set(world, parent, Position, {1, 2});
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsChildOf },
            { .id = ecs_pair(Likes, EcsWildcard), .src.id = src | EcsIsEntity }},
        .cache_kind = EcsQueryCacheAuto });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);

    test_bool(true, ecs_query_next(&it));
    test_uint(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(ecs_pair(Likes, A), ecs_field_id(&it, 1));
    test_uint(src, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_uint(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(ecs_pair(Likes, B), ecs_field_id(&it, 1));
    test_uint(src, ecs_field_src(&it, 1));

    test_bool(true, ecs_query_next(&it));
    test_uint(1, it.count);
    test_uint(child, it.entities[0]);
    test_uint(ecs_pair(Likes, C), ecs_field_id(&it, 1));
    test_uint(src, ecs_field_src(&it, 1));

    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_unmatch_after_reparent_to_empty_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_new(world);
    ecs_entity_t parent = ecs_new_w_pair(world, EcsChildOf, root_a);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_add_pair(world, parent, EcsChildOf, root_b);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_unmatch_after_set_parent_to_empty_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_new(world);
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(parent, it.entities[0]);
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(root_a, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_set(world, parent, EcsParent, {root_b});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_match_after_defer_add_to_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_set(stage_1, parent, Position, {10, 20});
    ecs_merge(stage_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(parent, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_unmatch_after_defer_remove_from_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(child, it.entities[0]);
        test_uint(parent, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_remove(stage_1, parent, Position);
    ecs_merge(stage_1);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_unmatch_after_delete_traversable_target(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t R = ecs_entity(world, { .name = "R" });
    ecs_add_id(world, R, EcsTraversable);

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = R }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t m = ecs_new_w_pair(world, R, root);
    ecs_entity_t e = ecs_new_w_pair(world, R, m);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(m, it.entities[0]);
        test_uint(root, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e, it.entities[0]);
        test_uint(root, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, m);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_unmatch_after_delete_traversable_target_parent(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t R = ecs_entity(world, { .name = "R" });
    ecs_add_id(world, R, EcsTraversable);

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = R }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t m = ecs_new_w_pair(world, R, root);
    ecs_entity_t e = ecs_new_w_pair(world, R, m);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(m, it.entities[0]);
        test_uint(root, ecs_field_src(&it, 0));

        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e, it.entities[0]);
        test_uint(root, ecs_field_src(&it, 0));

        test_bool(false, ecs_query_next(&it));
    }

    ecs_delete(world, root);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_on_instantiate(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_add_id(world, base, EcsPrefab);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    int32_t match_count = ecs_query_match_count(q);

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entity_t e3 = ecs_new_w_pair(world, EcsIsA, base);
    test_int(match_count, ecs_query_match_count(q));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(e3, it.entities[2]);
        test_uint(base, ecs_field_src(&it, 0));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, base, Position);
    test_assert(match_count != ecs_query_match_count(q));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_set(world, base, Position, {30, 40});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(3, it.count);
        test_uint(base, ecs_field_src(&it, 0));
        Position *p = ecs_field(&it, Position, 0);
        test_int(p->x, 30);
        test_int(p->y, 40);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_on_instantiate_multi_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_insert(world,
        ecs_value(Position, {10, 20}),
        ecs_value(Velocity, {1, 2}));
    ecs_add_id(world, base, EcsPrefab);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA },
            { ecs_id(Velocity), .src.id = EcsUp, .trav = EcsIsA }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    int32_t match_count = ecs_query_match_count(q);

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, base);
    test_int(match_count, ecs_query_match_count(q));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(2, it.count);
        test_uint(e1, it.entities[0]);
        test_uint(e2, it.entities[1]);
        test_uint(base, ecs_field_src(&it, 0));
        test_uint(base, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_remove(world, base, Velocity);
    test_assert(match_count != ecs_query_match_count(q));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_no_rematch_on_instantiate_child(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_entity_t base_child = ecs_insert(world, ecs_value(EcsParent, { base }));
    ecs_set(world, base_child, Position, {10, 20});

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp, .trav = EcsIsA }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entities_t e1_children = ecs_get_ordered_children(world, e1);
    test_int(e1_children.count, 1);
    ecs_entity_t e1_child = e1_children.ids[0];
    test_assert(ecs_has_pair(world, e1_child, EcsIsA, base_child));
    int32_t match_count = ecs_query_match_count(q);

    ecs_entity_t e2 = ecs_new_w_pair(world, EcsIsA, base);
    ecs_entities_t e2_children = ecs_get_ordered_children(world, e2);
    test_int(e2_children.count, 1);
    ecs_entity_t e2_child = e2_children.ids[0];
    test_int(match_count, ecs_query_match_count(q));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        int32_t count = 0;
        while (ecs_query_next(&it)) {
            for (int32_t i = 0; i < it.count; i ++) {
                test_assert(it.entities[i] == e1_child ||
                    it.entities[i] == e2_child);
                test_uint(base_child, ecs_field_src(&it, 0));
                count ++;
            }
        }
        test_int(2, count);
    }

    ecs_remove(world, base_child, Position);
    test_assert(match_count != ecs_query_match_count(q));

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_self_term_w_inheritable_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Mass);

    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity_t cfg = ecs_new(world);
    ecs_set(world, cfg, Mass, {1.0});

    ecs_entity_t base = ecs_new_w_id(world, EcsPrefab);
    ecs_set(world, base, Velocity, {1, 2});

    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, e, Position, {10, 20});

    /* The fixed source term is not cacheable, which makes the query partially
     * cached. The cache is then created from terms that were already
     * finalized, which must not lose the explicit self modifier. */
    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position), .src.id = EcsSelf },
            { .id = ecs_id(Velocity), .src.id = EcsSelf },
            { .id = ecs_id(Mass), .src.id = cfg, .inout = EcsIn }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_set(world, e, Velocity, {3, 4});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(true, ecs_query_next(&it));
        test_int(1, it.count);
        test_uint(e, it.entities[0]);
        test_bool(true, ecs_field_is_self(&it, 0));
        test_bool(true, ecs_field_is_self(&it, 1));
        test_uint(0, ecs_field_src(&it, 1));
        test_bool(false, ecs_query_next(&it));
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_rematch_after_reparent_parent_component_w_grandchild(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_insert(world, ecs_value(Position, {30, 40}));
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t grandchild = ecs_new_w_pair(world, EcsChildOf, child);

    {
        int32_t parent_count = 0, child_count = 0, grandchild_count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root_a, ecs_field_src(&it, 0));
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                if (it.entities[i] == parent) parent_count ++;
                if (it.entities[i] == child) child_count ++;
                if (it.entities[i] == grandchild) grandchild_count ++;
            }
        }
        test_int(parent_count, 1);
        test_int(child_count, 1);
        test_int(grandchild_count, 1);
    }

    ecs_set(world, parent, EcsParent, {root_b});

    {
        int32_t parent_count = 0, child_count = 0, grandchild_count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root_b, ecs_field_src(&it, 0));
            Position *p = ecs_field(&it, Position, 0);
            test_assert(p != NULL);
            test_int(p->x, 30); test_int(p->y, 40);
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                if (it.entities[i] == parent) parent_count ++;
                if (it.entities[i] == child) child_count ++;
                if (it.entities[i] == grandchild) grandchild_count ++;
            }
        }
        test_int(parent_count, 1);
        test_int(child_count, 1);
        test_int(grandchild_count, 1);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_unmatch_after_reparent_parent_component_to_empty_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root_a = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_new(world);
    ecs_entity_t parent = ecs_insert(world, ecs_value(EcsParent, {root_a}));
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t grandchild = ecs_new_w_pair(world, EcsChildOf, child);

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root_a, ecs_field_src(&it, 0));
            count += it.count;
        }
        test_int(count, 3);
    }

    ecs_set(world, parent, EcsParent, {root_b});

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    ecs_set(world, parent, EcsParent, {root_a});

    {
        int32_t parent_count = 0, child_count = 0, grandchild_count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root_a, ecs_field_src(&it, 0));
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                if (it.entities[i] == parent) parent_count ++;
                if (it.entities[i] == child) child_count ++;
                if (it.entities[i] == grandchild) grandchild_count ++;
            }
        }
        test_int(parent_count, 1);
        test_int(child_count, 1);
        test_int(grandchild_count, 1);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_spawn_despawn_parent_component_children_w_up_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position) },
            { ecs_id(Position), .src.id = EcsUp }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t other = ecs_new(world);

    ecs_entity_t children[8];
    int32_t i;
    for (i = 0; i < 8; i ++) {
        children[i] = ecs_new_w_parent(world, root, NULL);
        ecs_set(world, children[i], Position, {i, i});
    }

    ecs_entity_t unmatched = ecs_new_w_parent(world, other, NULL);
    ecs_set(world, unmatched, Position, {100, 100});

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root, ecs_field_src(&it, 1));
            Position *p = ecs_field(&it, Position, 1);
            test_assert(p != NULL);
            test_int(p->x, 10); test_int(p->y, 20);
            int32_t j;
            for (j = 0; j < it.count; j ++) {
                test_assert(it.entities[j] != unmatched);
                test_uint(root, ecs_get_parent(world, it.entities[j]));
            }
            count += it.count;
        }
        test_int(count, 8);
    }

    for (i = 0; i < 4; i ++) {
        ecs_delete(world, children[i]);
    }

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root, ecs_field_src(&it, 1));
            int32_t j;
            for (j = 0; j < it.count; j ++) {
                test_assert(it.entities[j] != unmatched);
                test_assert(ecs_is_alive(world, it.entities[j]));
            }
            count += it.count;
        }
        test_int(count, 4);
    }

    for (i = 4; i < 8; i ++) {
        ecs_delete(world, children[i]);
    }

    {
        ecs_iter_t it = ecs_query_iter(world, q);
        test_bool(false, ecs_query_next(&it));
    }

    for (i = 0; i < 8; i ++) {
        children[i] = ecs_new_w_parent(world, root, NULL);
        ecs_set(world, children[i], Position, {i, i});
    }

    {
        int32_t count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            test_uint(root, ecs_field_src(&it, 1));
            int32_t j;
            for (j = 0; j < it.count; j ++) {
                test_assert(it.entities[j] != unmatched);
            }
            count += it.count;
        }
        test_int(count, 8);
    }

    ecs_delete(world, unmatched);
    ecs_delete(world, other);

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

static int cached_on_add_childof_invoked = 0;
static ecs_entity_t cached_on_add_childof_entity = 0;
static ecs_entity_t cached_on_add_childof_parent = 0;

static void Cached_on_add_childof(ecs_iter_t *it) {
    test_int(it->count, 1);
    cached_on_add_childof_invoked ++;
    cached_on_add_childof_entity = it->entities[0];
    cached_on_add_childof_parent = ecs_pair_second(it->world, it->ids[0]);
}

void Cached_on_add_childof_observer_w_parent_component_and_up_query(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position), .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t root = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t root_b = ecs_insert(world, ecs_value(Position, {30, 40}));

    ecs_entity_t e1 = ecs_new_w_parent(world, root, NULL);
    test_int(cached_on_add_childof_invoked, 0);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_pair(EcsChildOf, EcsWildcard) }},
        .events = { EcsOnAdd },
        .callback = Cached_on_add_childof
    });
    test_assert(o != 0);

    ecs_entity_t e2 = ecs_new_w_parent(world, root, NULL);
    test_int(cached_on_add_childof_invoked, 1);
    test_uint(cached_on_add_childof_entity, e2);
    test_uint(cached_on_add_childof_parent, root);

    ecs_set(world, e1, EcsParent, {root_b});
    test_int(cached_on_add_childof_invoked, 2);
    test_uint(cached_on_add_childof_entity, e1);
    test_uint(cached_on_add_childof_parent, root_b);

    ecs_entity_t e3 = ecs_insert(world, ecs_value(EcsParent, {root}));
    test_int(cached_on_add_childof_invoked, 3);
    test_uint(cached_on_add_childof_entity, e3);
    test_uint(cached_on_add_childof_parent, root);

    {
        int32_t a_count = 0, b_count = 0;
        ecs_iter_t it = ecs_query_iter(world, q);
        while (ecs_query_next(&it)) {
            int32_t i;
            for (i = 0; i < it.count; i ++) {
                if (ecs_field_src(&it, 0) == root) a_count ++;
                if (ecs_field_src(&it, 0) == root_b) b_count ++;
            }
        }
        test_int(a_count, 2);
        test_int(b_count, 1);
    }

    ecs_query_fini(q);

    ecs_entity_t e4 = ecs_new_w_parent(world, root, NULL);
    test_int(cached_on_add_childof_invoked, 4);
    test_uint(cached_on_add_childof_entity, e4);
    test_uint(cached_on_add_childof_parent, root);

    ecs_delete(world, o);

    ecs_entity_t e5 = ecs_new_w_parent(world, root, NULL);
    test_assert(e5 != 0);
    test_int(cached_on_add_childof_invoked, 4);

    ecs_fini(world);
}

void Cached_fini_w_optional_cascade_query_and_nested_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position) },
            { ecs_id(Velocity), .src.id = EcsUp|EcsCascade,
              .trav = EcsChildOf, .oper = EcsOptional }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t rel = ecs_new(world);
    ecs_entity_t root = ecs_new(world);
    ecs_set(world, root, Velocity, {1, 2});
    ecs_add_pair(world, ecs_new(world), rel, root);
    ecs_entity_t parent = ecs_new_w_parent(world, root, "parent");
    ecs_set(world, parent, Velocity, {1, 2});
    ecs_entity_t child = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_set(world, child, Position, {10, 20});
    ecs_set(world, child, Velocity, {3, 4});

    test_int(ecs_query_count(q).entities, 1);

    ecs_fini(world);
}

void Cached_delete_disabled_child_table_after_rematch(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = Foo },
            { .id = Bar, .src.id = EcsUp, .trav = EcsChildOf, 
              .oper = EcsOptional }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_add(world, child_a, Foo);

    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_b = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_add(world, child_b, Foo);
    ecs_add_id(world, child_b, EcsDisabled);

    ecs_add(world, parent_b, Bar);
    test_int(ecs_query_count(q).entities, 1);

    ecs_delete(world, parent_b);
    test_assert(!ecs_is_alive(world, child_b));
    test_int(ecs_query_count(q).entities, 1);

    ecs_delete(world, parent_a);
    test_assert(!ecs_is_alive(world, child_a));
    test_int(ecs_query_count(q).entities, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

static void Cached_on_table_delete_new_child(ecs_iter_t *it) {
    ecs_entity_t *ctx = it->ctx;
    ecs_entity_t e = ecs_new_w_pair(it->world, EcsChildOf, ctx[0]);
    ecs_add_id(it->world, e, ctx[1]);
    ecs_add_id(it->world, e, ctx[2]);
}

void Cached_delete_table_w_on_table_delete_observer_creating_tables(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = ecs_id(Position) },
            { .id = Foo, .oper = EcsNot }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent_a = ecs_new(world);
    ecs_entity_t child_a = ecs_new_w_pair(world, EcsChildOf, parent_a);
    ecs_set(world, child_a, Position, {10, 20});

    ecs_entity_t parent_b = ecs_new(world);
    ecs_entity_t child_b = ecs_new_w_pair(world, EcsChildOf, parent_b);
    ecs_set(world, child_b, Position, {10, 20});
    ecs_set(world, child_b, Velocity, {1, 2});

    ecs_entity_t parent_c = ecs_new(world);

    ecs_entity_t ctx[] = { parent_c, ecs_id(Position), Bar };
    ecs_observer(world, {
        .query.terms = {{ .id = ecs_id(Velocity) }},
        .events = { EcsOnTableDelete },
        .callback = Cached_on_table_delete_new_child,
        .ctx = ctx
    });

    test_int(ecs_query_count(q).entities, 2);

    ecs_delete(world, parent_b);
    test_assert(!ecs_is_alive(world, child_b));
    test_int(ecs_query_count(q).entities, 2);

    ecs_delete(world, parent_c);
    test_int(ecs_query_count(q).entities, 1);

    ecs_delete(world, parent_a);
    test_assert(!ecs_is_alive(world, child_a));
    test_int(ecs_query_count(q).entities, 0);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_create_cached_query_while_readonly(void) {
    install_test_abort();
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_readonly_begin(world, false);

    test_expect_abort();
    ecs_query(world, {
        .terms = {{ Foo }},
        .cache_kind = EcsQueryCacheAuto
    });
}

void Cached_create_uncached_query_while_readonly(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t e = ecs_new_w(world, Foo);

    ecs_readonly_begin(world, false);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }},
        .cache_kind = EcsQueryCacheNone
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_readonly_end(world);

    ecs_fini(world);
}

void Cached_up_fields_w_this_constrained(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ecs_id(Position), .src.id = EcsSelf|EcsUp, .trav = Rel },
            { Foo }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t p = ecs_insert(world, ecs_value(Position, {10, 20}));
    ecs_entity_t e = ecs_new_w_pair(world, Rel, p);
    ecs_add(world, e, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    ecs_iter_set_var(&it, 0, e);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], e);
    test_uint(p, ecs_field_src(&it, 0));
    test_bool(false, ecs_field_is_self(&it, 0));
    test_assert(it.up_fields & (1llu << 0));
    test_assert(!(it.up_fields & (1llu << 1)));
    Position *pos = ecs_field(&it, Position, 0);
    test_assert(pos != NULL);
    test_int(pos->x, 10);
    test_int(pos->y, 20);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_value_pair_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_log_set_level(-4);
    test_assert(NULL == ecs_query(world, {
        .expr = "(Rel, @*)",
        .cache_kind = EcsQueryCacheAuto,
        .flags = EcsQueryDetectChanges
    }));
    test_assert(NULL == ecs_query(world, { .expr = "(Rel, @_)" }));

    ecs_fini(world);
}

void Cached_value_pair_wildcard_no_detect_changes(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_log_set_level(-4);
    test_assert(NULL == ecs_query(world, {
        .expr = "(Rel, @*)",
        .cache_kind = EcsQueryCacheAuto
    }));

    ecs_fini(world);
}

void Cached_value_pair_any_no_detect_changes(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_log_set_level(-4);
    test_assert(NULL == ecs_query(world, {
        .expr = "(Rel, @_)",
        .cache_kind = EcsQueryCacheAuto
    }));

    ecs_fini(world);
}

void Cached_value_pair_wildcard_cache_all_no_detect_changes(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_log_set_level(-4);
    test_assert(NULL == ecs_query(world, {
        .expr = "(Rel, @*)",
        .cache_kind = EcsQueryCacheAll
    }));

    ecs_fini(world);
}

void Cached_or_w_uncacheable_term(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);
    ecs_entity_t p = ecs_new(world);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_entity_t e3 = ecs_new_w_pair(world, Rel, p);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .oper = EcsOr }, { ecs_childof(p) }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            test_assert(it.entities[i] == e1 || it.entities[i] == e2);
            count ++;
        }
    }
    test_int(count, 2);
    ecs_query_fini(q);

    q = ecs_query(world, {
        .expr = "Foo || (Rel, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    count = 0;
    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int i = 0; i < it.count; i ++) {
            test_assert(it.entities[i] == e1 || it.entities[i] == e3);
            count ++;
        }
    }
    test_int(count, 2);
    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_not_only_match_new_table(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tog);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Tog, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w(world, Foo);

    int32_t found = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            found += it.entities[i] == e;
        }
    }
    test_int(found, 1);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_not_only_unmatch_deleted_table(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tog);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Rel);

    ecs_new_w(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Tog, .oper = EcsNot }},
        .group_by = Rel
    });
    test_assert(q != NULL);

    ecs_delete(world, Foo);
    ecs_new_w(world, Tog);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            test_assert(!ecs_has(world, it.entities[i], Tog));
        }
    }

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_auto_override_term_table_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);

    ecs_entity_t b = ecs_new_w(world, TagB);
    ecs_add(world, b, Foo);
    ecs_add_id(world, b, ECS_AUTO_OVERRIDE | Foo);
    ecs_entity_t a = ecs_new_w(world, TagA);
    ecs_add(world, a, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ECS_AUTO_OVERRIDE | Foo },
            { Bar, .src.id = EcsCascade, .oper = EcsOptional }
        }
    });
    test_assert(q != NULL);

    ecs_delete(world, a);
    ecs_delete(world, TagA);
    ecs_new_w(world, TagC);
    ecs_delete(world, b);
    ecs_delete(world, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_toggle_term_table_delete(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);
    ECS_TAG(world, TagC);
    ecs_add_id(world, Foo, EcsCanToggle);

    ecs_entity_t b = ecs_new_w(world, TagB);
    ecs_add(world, b, Foo);
    ecs_enable_id(world, b, Foo, false);
    ecs_entity_t a = ecs_new_w(world, TagA);
    ecs_add(world, a, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { ECS_TOGGLE | Foo },
            { Bar, .src.id = EcsCascade, .oper = EcsOptional }
        }
    });
    test_assert(q != NULL);

    ecs_delete(world, a);
    ecs_delete(world, TagA);
    ecs_new_w(world, TagC);
    ecs_delete(world, b);
    ecs_delete(world, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_many_up_traversals(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new_w(world, Foo);
    ecs_entity_t child = ecs_new(world);

    ecs_query_desc_t desc = { .cache_kind = EcsQueryCacheAuto };
    for (int i = 0; i < 17; i ++) {
        ecs_entity_t r = ecs_new_w_id(world, EcsTraversable);
        ecs_add_pair(world, child, r, parent);
        desc.terms[i].id = Foo;
        desc.terms[i].src.id = EcsUp;
        desc.terms[i].trav = r;
    }

    ecs_query_t *q = ecs_query_init(world, &desc);
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(it.count, 1);
    test_uint(it.entities[0], child);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_up_w_this_entity_src(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_entity_t e = ecs_new_w(world, TagB);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = TagA, .src.id = EcsThis|EcsIsEntity|EcsUp },
            { .id = TagB }
        },
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);
    test_assert(!(q->terms[0].flags_ & EcsTermIsCacheable));
    test_assert(q->terms[1].flags_ & EcsTermIsCacheable);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_add(world, e, TagA);
    it = ecs_query_iter(world, q);
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_not_only_cached_match_new_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ TagB, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAll
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w(world, TagA);

    int32_t found = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            found += it.entities[i] == e;
        }
    }
    test_int(found, 1);

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_not_only_cached_unmatch_deleted_table(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, TagA);
    ECS_TAG(world, TagB);

    ecs_new_w(world, TagA);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ TagB, .oper = EcsNot }},
        .cache_kind = EcsQueryCacheAll
    });
    test_assert(q != NULL);

    ecs_delete(world, TagA);
    ecs_entity_t e = ecs_new_w(world, TagB);

    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        for (int32_t i = 0; i < it.count; i ++) {
            test_assert(it.entities[i] != e);
        }
    }

    ecs_query_fini(q);
    ecs_fini(world);
}

void Cached_wildcard_up_w_wildcard_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "*(up), (Foo, *)",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t p = ecs_new_w(world, Bar);
    ecs_entity_t e = ecs_new_w_pair(world, EcsChildOf, p);
    ecs_add_pair(world, e, Foo, Tgt);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(Bar, ecs_field_id(&it, 0));
    test_uint(p, ecs_field_src(&it, 0));
    test_uint(ecs_pair(Foo, Tgt), ecs_field_id(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_or_flag_cache_init_error(void) {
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

void Cached_cache_query_init_error_fini(void) {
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

void Cached_cache_wildcard_up_then_wildcard_pair(void) {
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

void Cached_cache_or_chain_id_flag_vars(void) {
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

void Cached_auto_override_term_match_new_table(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "auto_override|Foo",
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t e = ecs_new_w_id(world, ECS_AUTO_OVERRIDE | Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(ECS_AUTO_OVERRIDE | Foo, ecs_field_id(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_up_w_child_order_different_from_table(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_entity_t parent = ecs_new_w_id(world, EcsOrderedChildren);
    ecs_add(world, parent, Foo);

    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, parent);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_entity_t order[] = {e2, e1};
    ecs_set_child_order(world, parent, order, 2);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(2, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(e2, it.entities[1]);
    test_uint(parent, ecs_field_src(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_remove_inherited_component_while_iterating(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Velocity);
    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Tag);

    ecs_add_pair(world, Tag, EcsOnInstantiate, EcsInherit);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_id(Position) }, { Tag }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t base = ecs_new_w(world, Tag);
    ecs_entity_t e = ecs_new_w_pair(world, EcsIsA, base);
    ecs_set(world, e, Velocity, {1, 2});
    ecs_set(world, e, Position, {10, 20});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e, it.entities[0]);
    test_uint(base, ecs_field_src(&it, 1));

    ecs_remove(world, base, Tag);

    Position *p = ecs_field(&it, Position, 0);
    test_assert(p == ecs_get(world, e, Position));
    test_uint(ecs_id(Position), ecs_field_id(&it, 0));
    test_uint(0, ecs_field_src(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

void Cached_remove_parent_component_while_iterating(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { Bar, .src.id = EcsUp, .trav = EcsChildOf }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t parent_1 = ecs_new_w(world, Bar);
    ecs_entity_t parent_2 = ecs_new_w(world, Bar);
    ecs_entity_t e1 = ecs_new_w_pair(world, EcsChildOf, parent_1);
    ecs_entity_t e2 = ecs_new_w_pair(world, EcsChildOf, parent_2);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e1, it.entities[0]);
    test_uint(parent_1, ecs_field_src(&it, 1));

    ecs_remove(world, parent_1, Bar);

    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(e2, it.entities[0]);
    test_uint(parent_2, ecs_field_src(&it, 1));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}

static void Cached_on_wildcard_event(ecs_iter_t *it) {
    (void)it;
}

void Cached_up_childof_new_table_after_delete_wildcard_event_observer(void) {
    test_quarantine("25 Dec 2026");

    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_TAG(world, Foo);

    ecs_entity_t p1 = ecs_new(world);
    ecs_entity_t p2 = ecs_new_w(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{
            .id = ecs_id(Position), .src.id = EcsUp, .trav = EcsChildOf
        }},
        .cache_kind = EcsQueryCacheAuto
    });
    test_assert(q != NULL);

    ecs_entity_t o = ecs_observer(world, {
        .query.terms = {{ ecs_id(EcsParent) }},
        .events = { EcsWildcard },
        .callback = Cached_on_wildcard_event
    });

    ecs_entity_t c1 = ecs_new_w_parent(world, p1, NULL);
    test_assert(c1 != 0);

    ecs_delete(world, o);

    ecs_entity_t c2 = ecs_new_w(world, Foo);
    ecs_set(world, c2, EcsParent, {p2});

    ecs_iter_t it = ecs_query_iter(world, q);
    test_bool(true, ecs_query_next(&it));
    test_int(1, it.count);
    test_uint(c2, it.entities[0]);
    test_uint(p2, ecs_field_src(&it, 0));
    test_bool(false, ecs_query_next(&it));

    ecs_query_fini(q);

    ecs_fini(world);
}
