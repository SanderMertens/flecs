#include <script.h>

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Reactivity_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

static void reactivity_reentrant_set(ecs_iter_t *it) {
    ecs_entity_t *ctx = it->ctx;
    ecs_set_id(it->stage, ctx[0], ctx[1],
        sizeof(Mass), &(Mass){40});
}

void Reactivity_external_inputs_are_isolated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source_a = ecs_entity(world, { .name = "source_a" });
    ecs_entity_t source_b = ecs_entity(world, { .name = "source_b" });
    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){10});
    ecs_set_id(world, source_b, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "a { Position: {source_a[Mass].value, 0} }"
            LINE "b { Position: {source_b[Mass].value, 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    ecs_set_id(world, b, position, sizeof(Position), &(Position){99, 100});

    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){30});

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    const Position *pa = ecs_get_id(world, a, position);
    const Position *pb = ecs_get_id(world, b, position);
    test_assert(pa != NULL);
    test_assert(pb != NULL);
    test_int(pa->x, 30);
    test_int(pb->x, 99);
    test_int(pb->y, 100);

    ecs_fini(world);
}

void Reactivity_script_update_recreates_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source_a = ecs_entity(world, { .name = "source_a" });
    ecs_entity_t source_b = ecs_entity(world, { .name = "source_b" });
    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){10});
    ecs_set_id(world, source_b, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "a { Position: {source_a[Mass].value, 0} }"
            LINE "b { Position: {source_b[Mass].value, 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t old_observers[2] = {0};
    int32_t old_observer_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                test_assert(old_observer_count < 2);
                old_observers[old_observer_count ++] = it.entities[i];
            }
        }
    }
    test_int(old_observer_count, 2);

    test_int(ecs_script_update(world, script, 0,
        HEAD "b { Position: {source_b[Mass].value, 0} }"
        LINE "a { Position: {source_a[Mass].value, 0} }"), 0);

    test_assert(!ecs_is_alive(world, old_observers[0]));
    test_assert(!ecs_is_alive(world, old_observers[1]));

    ecs_entity_t new_observers[2] = {0};
    int32_t new_observer_count = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                test_assert(new_observer_count < 2);
                new_observers[new_observer_count ++] = it.entities[i];
            }
        }
    }
    test_int(new_observer_count, 2);
    test_assert(new_observers[0] != old_observers[0]);
    test_assert(new_observers[0] != old_observers[1]);
    test_assert(new_observers[1] != old_observers[0]);
    test_assert(new_observers[1] != old_observers[1]);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    ecs_set_id(world, b, position, sizeof(Position), &(Position){99, 100});

    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){30});

    const Position *pa = ecs_get_id(world, a, position);
    const Position *pb = ecs_get_id(world, b, position);
    test_assert(pa != NULL);
    test_assert(pb != NULL);
    test_int(pa->x, 30);
    test_int(pb->x, 99);
    test_int(pb->y, 100);

    ecs_fini(world);
}

void Reactivity_annotation_follows_dependent_statement(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source_a = ecs_entity(world, { .name = "source_a" });
    ecs_entity_t source_b = ecs_entity(world, { .name = "source_b" });
    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){10});
    ecs_set_id(world, source_b, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "@brief Only A"
            LINE "a { Position: {source_a[Mass].value, 0} }"
            LINE "b { Position: {source_b[Mass].value, 0} }"
    });
    test_assert(script != 0);
    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    test_str(ecs_doc_get_brief(world, a), "Only A");
    test_str(ecs_doc_get_brief(world, b), NULL);

    ecs_set_id(world, source_b, mass, sizeof(Mass), &(Mass){30});

    test_str(ecs_doc_get_brief(world, a), "Only A");
    test_str(ecs_doc_get_brief(world, b), NULL);

    ecs_fini(world);
}

void Reactivity_reentrant_input_change_is_reevaluated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source_a = ecs_entity(world, { .name = "source_a" });
    ecs_entity_t source_b = ecs_entity(world, { .name = "source_b" });
    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){10});
    ecs_set_id(world, source_b, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "a { Position: {source_a[Mass].value, 0} }"
            LINE "b { Position: {source_b[Mass].value, 0} }"
    });
    test_assert(script != 0);
    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);

    ecs_entity_t ctx[2] = {source_b, mass};
    ecs_observer(world, {
        .query.terms = {{
            .id = position,
            .src.id = a
        }},
        .events = { EcsOnSet },
        .callback = reactivity_reentrant_set,
        .ctx = &ctx
    });

    ecs_set_id(world, source_a, mass, sizeof(Mass), &(Mass){30});

    const Mass *m = ecs_get_id(world, source_b, mass);
    test_assert(m != NULL);
    test_int(m->value, 40);
    const Position *p = ecs_get_id(world, b, position);
    test_assert(p != NULL);
    test_int(p->x, 40);

    ecs_fini(world);
}

void Reactivity_failed_update_is_atomic(void) {
    test_quarantine("18 Aug 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "first { PositionI: {source[PositionI].x, 0} }"
            LINE "second { PositionI: {10 / (source[PositionI].x - 2), 0} }"
    });
    test_assert(script != 0);
    ecs_entity_t first = ecs_lookup(world, "first");
    ecs_entity_t second = ecs_lookup(world, "second");
    test_assert(first != 0);
    test_assert(second != 0);

    const PositionI *p = ecs_get_id(world, first, position_i);
    test_assert(p != NULL);
    test_int(p->x, 1);

    p = ecs_get_id(world, second, position_i);
    test_assert(p != NULL);
    test_int(p->x, -10);

    ecs_log_set_level(-4);
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){2, 0});

    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);

    p = ecs_get_id(world, first, position_i);
    test_assert(p != NULL);
    test_int(p->x, 1);

    p = ecs_get_id(world, second, position_i);
    test_assert(p != NULL);
    test_int(p->x, -10);

    ecs_fini(world);
}

void Reactivity_extern_variables_are_isolated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t first = ecs_mut_var(world, {
        .name = "first",
        .type = ecs_id(ecs_f32_t),
        .value = &(ecs_f32_t){10}
    });
    ecs_entity_t second = ecs_mut_var(world, {
        .name = "second",
        .type = ecs_id(ecs_f32_t),
        .value = &(ecs_f32_t){20}
    });
    test_assert(first != 0);
    test_assert(second != 0);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "first_output { Position: {first, 0} }"
            LINE "second_output { Position: {second, 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t first_output = ecs_lookup(world, "first_output");
    ecs_entity_t second_output = ecs_lookup(world, "second_output");
    test_assert(first_output != 0);
    test_assert(second_output != 0);
    ecs_set_id(world, second_output, position,
        sizeof(Position), &(Position){99, 0});

    EcsScriptMutVar *first_value = ecs_ensure(
        world, first, EcsScriptMutVar);
    *(ecs_f32_t*)first_value->value.ptr = 30;
    ecs_modified(world, first, EcsScriptMutVar);

    const Position *p = ecs_get_id(world, first_output, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    p = ecs_get_id(world, second_output, position);
    test_assert(p != NULL);
    test_int(p->x, 99);

    ecs_set_id(world, first_output, position,
        sizeof(Position), &(Position){77, 0});
    EcsScriptMutVar *second_value = ecs_ensure(
        world, second, EcsScriptMutVar);
    *(ecs_f32_t*)second_value->value.ptr = 40;
    ecs_modified(world, second, EcsScriptMutVar);

    p = ecs_get_id(world, first_output, position);
    test_assert(p != NULL);
    test_int(p->x, 77);
    p = ecs_get_id(world, second_output, position);
    test_assert(p != NULL);
    test_int(p->x, 40);
    test_uint(ecs_lookup(world, "first_output"), first_output);
    test_uint(ecs_lookup(world, "second_output"), second_output);

    ecs_fini(world);
}

void Reactivity_const_dependency_is_transitive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const value = source[Mass].value"
            LINE "item { Position: {value * 2, 0} }"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){15});

    test_uint(ecs_lookup(world, "item"), item);
    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reactivity_if_inherits_branch_dependencies(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_entity_t payload = ecs_entity(world, { .name = "payload" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, payload, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if condition[Mass].value > 0 {"
            LINE "  item { Position: {payload[Mass].value, 0} }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);

    ecs_set_id(world, payload, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "item"), item);
    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    ecs_fini(world);
}

void Reactivity_cross_referencing_templates_resolve(void) {
    test_quarantine("1 Sep 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t s1 = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "s1" }),
        .code =
            HEAD "ATag {}"
            LINE "template A_t { ATag }"
            LINE "pa { B_t xa() }"
    });
    test_assert(s1 != 0);

    ecs_entity_t s2 = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "s2" }),
        .code =
            HEAD "BTag {}"
            LINE "template B_t { BTag }"
            LINE "pb { A_t xb() }"
    });
    test_assert(s2 != 0);

    ecs_entity_t a_tag = ecs_lookup(world, "ATag");
    ecs_entity_t b_tag = ecs_lookup(world, "BTag");
    test_assert(a_tag != 0);
    test_assert(b_tag != 0);

    ecs_entity_t xa = ecs_lookup(world, "pa.xa");
    ecs_entity_t xb = ecs_lookup(world, "pb.xb");
    test_assert(xa != 0);
    test_assert(xb != 0);
    test_assert(ecs_has_id(world, xa, b_tag));
    test_assert(ecs_has_id(world, xb, a_tag));

    ecs_fini(world);
}

void Reactivity_mutual_component_refs_converge(void) {
    test_quarantine("1 Sep 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t pa = ecs_entity(world, { .name = "pa" });
    ecs_entity_t pb = ecs_entity(world, { .name = "pb" });
    ecs_set_id(world, pa, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, pb, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t s1 = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "ping" }),
        .code = "pa { Mass: {pb[Mass].value} }"
    });
    test_assert(s1 != 0);

    ecs_entity_t s2 = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "pong" }),
        .code = "pb { Mass: {pa[Mass].value} }"
    });
    test_assert(s2 != 0);

    ecs_set_id(world, pa, mass, sizeof(Mass), &(Mass){100});

    const Mass *ma = ecs_get_id(world, pa, mass);
    const Mass *mb = ecs_get_id(world, pb, mass);
    test_assert(ma != NULL);
    test_assert(mb != NULL);
    test_flt(ma->value, 100);
    test_flt(mb->value, 100);

    ecs_fini(world);
}

void Reactivity_if_branch_flip_same_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if condition[Mass].value > 0 {"
            LINE "  e { Mass: {2} }"
            LINE "} else {"
            LINE "  e { Mass: {1} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const Mass *m = ecs_get_id(world, e, mass);
    test_assert(m != NULL);
    test_flt(m->value, 1);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    e = ecs_lookup(world, "e");
    test_assert(e != 0);
    m = ecs_get_id(world, e, mass);
    test_assert(m != NULL);
    test_flt(m->value, 2);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    e = ecs_lookup(world, "e");
    test_assert(e != 0);
    m = ecs_get_id(world, e, mass);
    test_assert(m != NULL);
    test_flt(m->value, 1);

    ecs_fini(world);
}

void Reactivity_if_cleans_up_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if condition[Mass].value > 0 {"
            LINE "  branch_true {}"
            LINE "} else {"
            LINE "  branch_false {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t branch_true = ecs_lookup(world, "branch_true");
    test_assert(branch_true != 0);
    test_assert(ecs_lookup(world, "branch_false") == 0);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    ecs_entity_t branch_false = ecs_lookup(world, "branch_false");
    test_assert(branch_false != 0);
    test_assert(!ecs_is_alive(world, branch_true));
    test_assert(ecs_lookup(world, "branch_true") == 0);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    test_assert(!ecs_is_alive(world, branch_false));
    test_assert(ecs_lookup(world, "branch_true") != 0);
    test_assert(ecs_lookup(world, "branch_false") == 0);

    ecs_fini(world);
}

void Reactivity_if_cleans_up_components(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "item {"
            LINE "  if condition[Mass].value > 0 {"
            LINE "    Position: {10, 20}"
            LINE "  } else {"
            LINE "    Velocity: {30, 40}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    test_assert(ecs_has_id(world, item, position));
    test_assert(!ecs_has_id(world, item, velocity));

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    test_uint(ecs_lookup(world, "item"), item);
    test_assert(!ecs_has_id(world, item, position));
    test_assert(ecs_has_id(world, item, velocity));

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    test_uint(ecs_lookup(world, "item"), item);
    test_assert(ecs_has_id(world, item, position));
    test_assert(!ecs_has_id(world, item, velocity));

    ecs_fini(world);
}

void Reactivity_if_cleans_up_singleton_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if condition[Mass].value > 0 {"
            LINE "  $ { Position: {10, 20} }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_has_id(world, position, position));

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    test_assert(ecs_is_alive(world, position));
    test_assert(!ecs_has_id(world, position, position));

    ecs_fini(world);
}

void Reactivity_mutually_exclusive_component_owner(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "item {"
            LINE "  if condition[Mass].value > 0 {"
            LINE "    Position: {10, 20}"
            LINE "  } else {"
            LINE "    Position: {30, 40}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reactivity_mutually_exclusive_component_owner_three_branches(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t selector = ecs_entity(world, { .name = "selector" });
    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){0, 0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "item {"
            LINE "  if selector[PositionI].x == 0 {"
            LINE "    Position: {10, 20}"
            LINE "  } else if selector[PositionI].x == 1 {"
            LINE "    Position: {30, 40}"
            LINE "  } else {"
            LINE "    Velocity: {50, 60}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);

    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has_id(world, item, velocity));

    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);
    test_assert(!ecs_has_id(world, item, velocity));

    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){2, 0});

    test_assert(!ecs_has_id(world, item, position));
    const Velocity *v = ecs_get_id(world, item, velocity);
    test_assert(v != NULL);
    test_int(v->x, 50);
    test_int(v->y, 60);

    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);
    test_assert(!ecs_has_id(world, item, velocity));

    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){0, 0});

    p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_assert(!ecs_has_id(world, item, velocity));

    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){2, 0});

    test_assert(!ecs_has_id(world, item, position));
    v = ecs_get_id(world, item, velocity);
    test_assert(v != NULL);
    test_int(v->x, 50);
    test_int(v->y, 60);

    ecs_fini(world);
}

void Reactivity_non_exclusive_component_owner_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t selector = ecs_entity(world, { .name = "selector" });
    ecs_set_id(world, selector, position_i,
        sizeof(PositionI), &(PositionI){0, 0});

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if selector[PositionI].x == 0 {"
            LINE "  item { Position: {10, 20} }"
            LINE "}"
            LINE "if selector[PositionI].x == 1 {"
            LINE "  item { Position: {30, 40} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_non_exclusive_component_owner_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop first: bool = true"
            LINE "  prop second: bool = false"
            LINE "  if first {"
            LINE "    Position: {10, 20}"
            LINE "  }"
            LINE "  if second {"
            LINE "    Position: {30, 40}"
            LINE "  }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_static_and_interpolated_named_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  pad {"
            LINE "    Position: {10, 20}"
            LINE "  }"
            LINE "  for k in 0..2 {"
            LINE "    \"shelf_{k}\" {"
            LINE "      Position: {30, 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    test_assert(ecs_lookup(world, "instance.pad") != 0);
    test_assert(ecs_lookup(world, "instance.shelf_0") != 0);
    test_assert(ecs_lookup(world, "instance.shelf_1") != 0);

    ecs_fini(world);
}

void Reactivity_component_in_two_interpolated_named_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  for k in 0..2 {"
            LINE "    \"shelf_{k}\" {"
            LINE "      Position: {10, 20}"
            LINE "    }"
            LINE "  }"
            LINE "  for i in 0..2 {"
            LINE "    \"chunk_{i}\" {"
            LINE "      Position: {30, 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    test_assert(ecs_lookup(world, "instance.shelf_0") != 0);
    test_assert(ecs_lookup(world, "instance.chunk_0") != 0);

    ecs_fini(world);
}

void Reactivity_component_in_matching_interpolated_named_children_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  for k in 0..2 {"
            LINE "    \"slot_{k}\" {"
            LINE "      Position: {10, 20}"
            LINE "    }"
            LINE "  }"
            LINE "  for i in 0..2 {"
            LINE "    \"slot_{i}\" {"
            LINE "      Position: {30, 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_named_children_w_different_suffix(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"x_{i}_a\" { Position: {1, 2} }"
            LINE "  \"x_{i}_b\" { Position: {3, 4} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t x_0_a = ecs_lookup(world, "x_0_a");
    ecs_entity_t x_0_b = ecs_lookup(world, "x_0_b");
    ecs_entity_t x_1_a = ecs_lookup(world, "x_1_a");
    ecs_entity_t x_1_b = ecs_lookup(world, "x_1_b");
    test_assert(x_0_a != 0);
    test_assert(x_0_b != 0);
    test_assert(x_1_a != 0);
    test_assert(x_1_b != 0);

    const Position *p = ecs_get_id(world, x_0_a, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, x_0_b, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);
    p = ecs_get_id(world, x_1_a, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, x_1_b, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_named_children_w_leading_interpolation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"{i}_a\" { Position: {1, 2} }"
            LINE "  \"{i}_b\" { Position: {3, 4} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t e_0_a = ecs_lookup(world, "0_a");
    ecs_entity_t e_1_b = ecs_lookup(world, "1_b");
    test_assert(e_0_a != 0);
    test_assert(e_1_b != 0);

    const Position *p = ecs_get_id(world, e_0_a, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, e_1_b, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);

    ecs_fini(world);
}

void Reactivity_component_in_template_interpolated_named_children_w_different_suffix(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  for i in 0..2 {"
            LINE "    \"x_{i}_a\" { Position: {1, 2} }"
            LINE "    \"x_{i}_b\" { Position: {3, 4} }"
            LINE "  }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t x_0_a = ecs_lookup(world, "instance.x_0_a");
    ecs_entity_t x_1_b = ecs_lookup(world, "instance.x_1_b");
    test_assert(x_0_a != 0);
    test_assert(x_1_b != 0);

    const Position *p = ecs_get_id(world, x_0_a, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, x_1_b, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_named_children_w_longer_prefix(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for side in 0..2 {"
            LINE "  \"post_{side}\" { Position: {1, 2} }"
            LINE "  \"post_top_{side}\" { Position: {3, 4} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t post_0 = ecs_lookup(world, "post_0");
    ecs_entity_t post_top_0 = ecs_lookup(world, "post_top_0");
    ecs_entity_t post_1 = ecs_lookup(world, "post_1");
    ecs_entity_t post_top_1 = ecs_lookup(world, "post_top_1");
    test_assert(post_0 != 0);
    test_assert(post_top_0 != 0);
    test_assert(post_1 != 0);
    test_assert(post_top_1 != 0);

    const Position *p = ecs_get_id(world, post_0, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, post_top_0, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);
    p = ecs_get_id(world, post_1, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, post_top_1, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);

    ecs_fini(world);
}

void Reactivity_component_in_template_interpolated_named_children_w_longer_prefix(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Facade {"
            LINE "  for b in 0..2 {"
            LINE "    \"up_{b}\" { Position: {1, 2} }"
            LINE "  }"
            LINE "  for b in 0..2 {"
            LINE "    \"up_back_{b}\" { Position: {3, 4} }"
            LINE "  }"
            LINE "}"
            LINE "Facade instance()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t up_0 = ecs_lookup(world, "instance.up_0");
    ecs_entity_t up_back_1 = ecs_lookup(world, "instance.up_back_1");
    test_assert(up_0 != 0);
    test_assert(up_back_1 != 0);

    const Position *p = ecs_get_id(world, up_0, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, up_back_1, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_named_children_w_different_middle(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"a_{i}_m_{i}\" { Position: {1, 2} }"
            LINE "  \"a_{i}_n_{i}\" { Position: {3, 4} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t a_0_m_0 = ecs_lookup(world, "a_0_m_0");
    ecs_entity_t a_1_n_1 = ecs_lookup(world, "a_1_n_1");
    test_assert(a_0_m_0 != 0);
    test_assert(a_1_n_1 != 0);

    const Position *p = ecs_get_id(world, a_0_m_0, position);
    test_assert(p != NULL);
    test_flt(p->x, 1); test_flt(p->y, 2);
    p = ecs_get_id(world, a_1_n_1, position);
    test_assert(p != NULL);
    test_flt(p->x, 3); test_flt(p->y, 4);

    ecs_fini(world);
}

void Reactivity_partial_assignment_does_not_own_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t owner = ecs_entity(world, { .name = "owner" });
    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, owner, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "item {"
            LINE "  Position: {owner[Mass].value, 2}"
            LINE "  if condition[Mass].value > 0 {"
            LINE "    Position = {x: 10}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 2);

    ecs_set_id(world, owner, mass, sizeof(Mass), &(Mass){5});

    p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reactivity_for_preserves_named_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){2, 0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[PositionI].x {"
            LINE "  \"item_$i\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t old_0 = ecs_lookup(world, "item_0");
    ecs_entity_t old_1 = ecs_lookup(world, "item_1");
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){3, 0});

    test_assert(ecs_is_alive(world, old_0));
    test_assert(ecs_is_alive(world, old_1));
    test_uint(ecs_lookup(world, "item_0"), old_0);
    test_uint(ecs_lookup(world, "item_1"), old_1);

    ecs_entity_t new_2 = ecs_lookup(world, "item_2");
    test_assert(new_2 != 0);
    test_assert(new_2 != old_0);
    test_assert(new_2 != old_1);

    ecs_fini(world);
}

void Reactivity_nested_for_clears_previous_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){2, 0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[PositionI].x {"
            LINE "  for j in 0..2 {"
            LINE "    \"item_{i}_{j}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t old_00 = ecs_lookup(world, "item_0_0");
    ecs_entity_t old_01 = ecs_lookup(world, "item_0_1");
    ecs_entity_t old_10 = ecs_lookup(world, "item_1_0");
    ecs_entity_t old_11 = ecs_lookup(world, "item_1_1");
    test_assert(old_00 != 0);
    test_assert(old_01 != 0);
    test_assert(old_10 != 0);
    test_assert(old_11 != 0);

    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){0, 0});

    test_assert(!ecs_is_alive(world, old_00));
    test_assert(!ecs_is_alive(world, old_01));
    test_assert(!ecs_is_alive(world, old_10));
    test_assert(!ecs_is_alive(world, old_11));
    test_assert(ecs_lookup(world, "item_0_0") == 0);
    test_assert(ecs_lookup(world, "item_0_1") == 0);
    test_assert(ecs_lookup(world, "item_1_0") == 0);
    test_assert(ecs_lookup(world, "item_1_1") == 0);

    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    test_assert(ecs_lookup(world, "item_0_0") != 0);
    test_assert(ecs_lookup(world, "item_0_1") != 0);
    test_assert(ecs_lookup(world, "item_1_0") == 0);
    test_assert(ecs_lookup(world, "item_1_1") == 0);

    ecs_fini(world);
}

void Reactivity_inactive_for_cleans_up_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if source[PositionI].x > 0 {"
            LINE "  for i in 0..2 {"
            LINE "    \"item_$i\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t old_0 = ecs_lookup(world, "item_0");
    ecs_entity_t old_1 = ecs_lookup(world, "item_1");
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){0, 0});

    test_assert(!ecs_is_alive(world, old_0));
    test_assert(!ecs_is_alive(world, old_1));
    test_assert(ecs_lookup(world, "item_0") == 0);
    test_assert(ecs_lookup(world, "item_1") == 0);

    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    test_assert(ecs_lookup(world, "item_0") != 0);
    test_assert(ecs_lookup(world, "item_1") != 0);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_reevaluation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "holder {"
            LINE "  entity: {new { Position: {source[Mass].value, 0} }}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t holder = ecs_lookup(world, "holder");
    test_assert(holder != 0);
    const ecs_entity_t *value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    ecs_entity_t created = *value;
    test_assert(created != 0);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    test_uint(*value, created);
    test_assert(ecs_is_alive(world, created));
    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    ecs_fini(world);
}

void Reactivity_new_entity_not_duplicated_on_reevaluation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "holder {"
            LINE "  entity: {new { Position: {source[Mass].value, 4}; Marker }}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    int32_t count = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            count += it.count;
            created = it.entities[0];
        }
    }
    test_int(count, 1);
    test_assert(created != 0);

    ecs_entity_t holder = ecs_lookup(world, "holder");
    test_assert(holder != 0);
    const ecs_entity_t *value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    test_uint(*value, created);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    count = 0;
    ecs_entity_t recreated = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            count += it.count;
            recreated = it.entities[0];
        }
    }
    test_int(count, 1);
    test_uint(recreated, created);

    value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    test_uint(*value, created);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_child_reclaimed_on_reevaluation(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "holder {"
            LINE "  entity: {new {"
            LINE "    Position: {source[Mass].value, 4}"
            LINE "    Marker"
            LINE "    if source[Mass].value < 15 {"
            LINE "      child {}"
            LINE "    }"
            LINE "  }}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    ecs_entity_t child = ecs_lookup_child(world, created, "child");
    test_assert(child != 0);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_assert(ecs_is_alive(world, created));
    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_lookup_child(world, created, "child") == 0);

    ecs_fini(world);
}

void Reactivity_template_props_are_isolated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop width: f32 = 10"
            LINE "  prop height: f32 = 20"
            LINE "  width_child { Position: {width, 0} }"
            LINE "  height_child { Position: {height, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t width_child = ecs_lookup(world, "instance.width_child");
    ecs_entity_t height_child = ecs_lookup(world, "instance.height_child");
    test_assert(panel != 0);
    test_assert(instance != 0);
    test_assert(width_child != 0);
    test_assert(height_child != 0);
    ecs_set_id(world, height_child, position,
        sizeof(Position), &(Position){99, 100});

    struct {
        ecs_f32_t width;
        ecs_f32_t height;
    } props = {30, 20};
    ecs_set_id(world, instance, panel, sizeof(props), &props);

    test_uint(ecs_lookup(world, "instance.width_child"), width_child);
    test_uint(ecs_lookup(world, "instance.height_child"), height_child);
    const Position *p = ecs_get_id(world, width_child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    p = ecs_get_id(world, height_child, position);
    test_assert(p != NULL);
    test_int(p->x, 99);
    test_int(p->y, 100);

    ecs_fini(world);
}

void Reactivity_template_same_prop_value_skips(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop width: f32 = 10"
            LINE "  child { Position: {width, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(panel != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    ecs_set_id(world, child, position,
        sizeof(Position), &(Position){99, 100});

    ecs_f32_t width = 10;
    ecs_set_id(world, instance, panel, sizeof(width), &width);

    test_uint(ecs_lookup(world, "instance.child"), child);
    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 99);
    test_int(p->y, 100);

    ecs_fini(world);
}

void Reactivity_template_muts_are_isolated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  mut width: f32 = 10"
            LINE "  mut height: f32 = 20"
            LINE "  width_child { Position: {width, 0} }"
            LINE "  height_child { Position: {height, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t mut = ecs_lookup_child(world, panel, "mut");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t width_child = ecs_lookup(world, "instance.width_child");
    ecs_entity_t height_child = ecs_lookup(world, "instance.height_child");
    test_assert(panel != 0);
    test_assert(mut != 0);
    test_assert(instance != 0);
    test_assert(width_child != 0);
    test_assert(height_child != 0);
    ecs_set_id(world, height_child, position,
        sizeof(Position), &(Position){99, 100});

    struct {
        ecs_f32_t width;
        ecs_f32_t height;
    } state = {30, 20};
    ecs_set_id(world, instance, mut, sizeof(state), &state);

    test_uint(ecs_lookup(world, "instance.width_child"), width_child);
    test_uint(ecs_lookup(world, "instance.height_child"), height_child);
    const Position *p = ecs_get_id(world, width_child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    p = ecs_get_id(world, height_child, position);
    test_assert(p != NULL);
    test_int(p->x, 99);
    test_int(p->y, 100);

    ecs_fini(world);
}

void Reactivity_template_const_dependency_is_transitive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop value: f32 = 10"
            LINE "  const doubled = value * 2"
            LINE "  child { Position: {doubled, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(panel != 0);
    test_assert(instance != 0);
    test_assert(child != 0);

    ecs_f32_t value = 15;
    ecs_set_id(world, instance, panel, sizeof(value), &value);

    test_uint(ecs_lookup(world, "instance.child"), child);
    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reactivity_template_if_cleans_up_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Switch {"
            LINE "  prop enabled: bool = true"
            LINE "  if enabled {"
            LINE "    branch_true {}"
            LINE "  } else {"
            LINE "    branch_false {}"
            LINE "  }"
            LINE "}"
            LINE "Switch instance()"
    });
    test_assert(script != 0);
    ecs_entity_t switch_type = ecs_lookup(world, "Switch");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t branch_true = ecs_lookup(world, "instance.branch_true");
    test_assert(switch_type != 0);
    test_assert(instance != 0);
    test_assert(branch_true != 0);
    test_assert(ecs_lookup(world, "instance.branch_false") == 0);

    bool enabled = false;
    ecs_set_id(world, instance, switch_type, sizeof(enabled), &enabled);

    ecs_entity_t branch_false = ecs_lookup(world, "instance.branch_false");
    test_assert(branch_false != 0);
    test_assert(!ecs_is_alive(world, branch_true));
    test_assert(ecs_lookup(world, "instance.branch_true") == 0);

    enabled = true;
    ecs_set_id(world, instance, switch_type, sizeof(enabled), &enabled);

    test_assert(!ecs_is_alive(world, branch_false));
    test_assert(ecs_lookup(world, "instance.branch_true") != 0);
    test_assert(ecs_lookup(world, "instance.branch_false") == 0);

    ecs_fini(world);
}

void Reactivity_template_if_cleans_up_components(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Switch {"
            LINE "  prop enabled: bool = true"
            LINE "  if enabled {"
            LINE "    Position: {10, 20}"
            LINE "  } else {"
            LINE "    Velocity: {30, 40}"
            LINE "  }"
            LINE "}"
            LINE "Switch instance()"
    });
    test_assert(script != 0);
    ecs_entity_t switch_type = ecs_lookup(world, "Switch");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(switch_type != 0);
    test_assert(instance != 0);
    test_assert(ecs_has_id(world, instance, position));
    test_assert(!ecs_has_id(world, instance, velocity));

    bool enabled = false;
    ecs_set_id(world, instance, switch_type, sizeof(enabled), &enabled);

    test_assert(!ecs_has_id(world, instance, position));
    test_assert(ecs_has_id(world, instance, velocity));

    enabled = true;
    ecs_set_id(world, instance, switch_type, sizeof(enabled), &enabled);

    test_assert(ecs_has_id(world, instance, position));
    test_assert(!ecs_has_id(world, instance, velocity));

    ecs_fini(world);
}

void Reactivity_template_owner_cleans_up_instance_state(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Content {"
            LINE "  Position: {10, 20}"
            LINE "  child {}"
            LINE "}"
            LINE "instance {"
            LINE "  if condition[Mass].value > 0 {"
            LINE "    Content: {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t content = ecs_lookup(world, "Content");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(content != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(ecs_has_id(world, instance, content));
    test_assert(ecs_has_id(world, instance, position));

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    test_uint(ecs_lookup(world, "instance"), instance);
    test_assert(!ecs_has_id(world, instance, content));
    test_assert(!ecs_has_id(world, instance, position));
    test_assert(!ecs_is_alive(world, child));
    test_assert(ecs_lookup(world, "instance.child") == 0);

    ecs_fini(world);
}

void Reactivity_template_entity_delete_cleans_up_instance_state(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Content {"
            LINE "  prop v: f32 = 1"
            LINE "  Position: {v, 20}"
            LINE "  child {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t content = ecs_lookup(world, "Content");
    test_assert(content != 0);

    ecs_entity_t instance = ecs_entity(world, { .name = "instance" });
    ecs_set_id(world, instance, content,
        sizeof(ecs_f32_t), &(ecs_f32_t){10});

    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, instance, position));

    ecs_delete(world, content);

    test_assert(ecs_is_alive(world, instance));
    test_assert(!ecs_has_id(world, instance, position));
    test_assert(!ecs_is_alive(world, child));
    test_uint(ecs_lookup(world, "instance.child"), 0);

    ecs_fini(world);
}

void Reactivity_template_for_preserves_named_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  prop count: i32 = 2"
            LINE "  for i in 0..count {"
            LINE "    \"child_$i\" {}"
            LINE "  }"
            LINE "}"
            LINE "List instance()"
    });
    test_assert(script != 0);
    ecs_entity_t list = ecs_lookup(world, "List");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t old_0 = ecs_lookup(world, "instance.child_0");
    ecs_entity_t old_1 = ecs_lookup(world, "instance.child_1");
    test_assert(list != 0);
    test_assert(instance != 0);
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    int32_t count = 3;
    ecs_set_id(world, instance, list, sizeof(count), &count);

    test_assert(ecs_is_alive(world, old_0));
    test_assert(ecs_is_alive(world, old_1));
    test_uint(ecs_lookup(world, "instance.child_0"), old_0);
    test_uint(ecs_lookup(world, "instance.child_1"), old_1);

    ecs_entity_t new_2 = ecs_lookup(world, "instance.child_2");
    test_assert(new_2 != 0);
    test_assert(new_2 != old_0);
    test_assert(new_2 != old_1);

    ecs_fini(world);
}

void Reactivity_template_inactive_for_cleans_up_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  prop enabled: bool = true"
            LINE "  if enabled {"
            LINE "    for i in 0..2 {"
            LINE "      \"child_$i\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "List instance()"
    });
    test_assert(script != 0);
    ecs_entity_t list = ecs_lookup(world, "List");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t old_0 = ecs_lookup(world, "instance.child_0");
    ecs_entity_t old_1 = ecs_lookup(world, "instance.child_1");
    test_assert(list != 0);
    test_assert(instance != 0);
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    bool enabled = false;
    ecs_set_id(world, instance, list, sizeof(enabled), &enabled);

    test_assert(!ecs_is_alive(world, old_0));
    test_assert(!ecs_is_alive(world, old_1));
    test_assert(ecs_lookup(world, "instance.child_0") == 0);
    test_assert(ecs_lookup(world, "instance.child_1") == 0);

    enabled = true;
    ecs_set_id(world, instance, list, sizeof(enabled), &enabled);

    test_assert(ecs_lookup(world, "instance.child_0") != 0);
    test_assert(ecs_lookup(world, "instance.child_1") != 0);

    ecs_fini(world);
}

void Reactivity_template_instances_have_private_slots(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Switch {"
            LINE "  prop enabled: bool = true"
            LINE "  if enabled {"
            LINE "    child { Position: {10, 20} }"
            LINE "  } else {"
            LINE "    other { Velocity: {30, 40} }"
            LINE "  }"
            LINE "}"
            LINE "Switch first()"
            LINE "Switch second()"
    });
    test_assert(script != 0);
    ecs_entity_t switch_type = ecs_lookup(world, "Switch");
    ecs_entity_t first = ecs_lookup(world, "first");
    ecs_entity_t second_child = ecs_lookup(world, "second.child");
    test_assert(switch_type != 0);
    test_assert(first != 0);
    test_assert(second_child != 0);
    test_assert(ecs_has_id(world, second_child, position));
    test_assert(!ecs_has_id(world, second_child, velocity));

    bool enabled = false;
    ecs_set_id(world, first, switch_type, sizeof(enabled), &enabled);

    test_assert(ecs_lookup(world, "first.child") == 0);
    test_assert(ecs_lookup(world, "first.other") != 0);
    test_uint(ecs_lookup(world, "second.child"), second_child);
    test_assert(ecs_is_alive(world, second_child));
    test_assert(ecs_has_id(world, second_child, position));
    test_assert(!ecs_has_id(world, second_child, velocity));

    ecs_fini(world);
}

void Reactivity_template_capture_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const captured = source[Mass].value"
            LINE "template Panel {"
            LINE "  child { Position: {captured, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);
    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(child != 0);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "instance.child"), child);
    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    ecs_fini(world);
}

void Reactivity_sixty_four_inputs(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t sources[64];
    ecs_strbuf_t code = ECS_STRBUF_INIT;
    int32_t i;
    for (i = 0; i < 64; i ++) {
        char name[32];
        ecs_os_snprintf(name, sizeof(name), "source_%d", i);
        sources[i] = ecs_entity(world, { .name = name });
        ecs_set_id(world, sources[i], mass, sizeof(Mass), &(Mass){i});
        ecs_strbuf_append(&code,
            "output_%d { Position: {source_%d[Mass].value, 0} }\n", i, i);
    }
    char *expr = ecs_strbuf_get(&code);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_set_id(world, sources[63], mass, sizeof(Mass), &(Mass){100});

    ecs_entity_t output = ecs_lookup(world, "output_63");
    test_assert(output != 0);
    const Position *p = ecs_get_id(world, output, position);
    test_assert(p != NULL);
    test_int(p->x, 100);

    ecs_os_free(expr);
    ecs_fini(world);
}

void Reactivity_sixty_five_inputs_fail(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_strbuf_t code = ECS_STRBUF_INIT;
    int32_t i;
    for (i = 0; i < 65; i ++) {
        char name[32];
        ecs_os_snprintf(name, sizeof(name), "source_%d", i);
        ecs_entity_t source = ecs_entity(world, { .name = name });
        ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){i});
        ecs_strbuf_append(&code,
            "output_%d { i32: {source_%d[Mass].value} }\n", i, i);
    }
    char *expr = ecs_strbuf_get(&code);

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = expr
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "script cannot have more than 64 reactive inputs") != NULL);

    ecs_os_free(expr);
    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "holder {"
            LINE "  entity: {new { Position: {3, 4} }}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t holder = ecs_lookup(world, "holder");
    test_assert(holder != 0);
    const ecs_entity_t *value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    ecs_entity_t created = *value;
    test_assert(created != 0);
    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    test_uint(*value, created);
    test_assert(ecs_is_alive(world, created));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_with_scope_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "with Tag {"
            LINE "  a { Position: {source[Mass].value, 0} }"
            LINE "  b { Position: {5, 0} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    test_assert(ecs_has_id(world, a, tag));
    test_assert(ecs_has_id(world, b, tag));

    ecs_set_id(world, b, position, sizeof(Position), &(Position){99, 100});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_assert(ecs_has_id(world, a, tag));
    test_assert(ecs_has_id(world, b, tag));

    const Position *pa = ecs_get_id(world, a, position);
    const Position *pb = ecs_get_id(world, b, position);
    test_assert(pa != NULL);
    test_assert(pb != NULL);
    test_int(pa->x, 20);
    test_int(pb->x, 99);

    ecs_fini(world);
}

void Reactivity_with_expression_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "with Position(source[Mass].value, 0) {"
            LINE "  a {}"
            LINE "  b {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    {
        const Position *pa = ecs_get_id(world, a, position);
        const Position *pb = ecs_get_id(world, b, position);
        test_assert(pa != NULL);
        test_assert(pb != NULL);
        test_int(pa->x, 10);
        test_int(pb->x, 10);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    {
        const Position *pa = ecs_get_id(world, a, position);
        const Position *pb = ecs_get_id(world, b, position);
        test_assert(pa != NULL);
        test_assert(pb != NULL);
        test_int(pa->x, 20);
        test_int(pb->x, 20);
    }

    ecs_fini(world);
}

void Reactivity_pair_scope_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "(Rel, Tgt) {"
            LINE "  a { Position: {source[Mass].value, 0} }"
            LINE "  b { Position: {5, 0} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    test_assert(ecs_has_pair(world, a, rel, tgt));
    test_assert(ecs_has_pair(world, b, rel, tgt));

    ecs_set_id(world, b, position, sizeof(Position), &(Position){99, 100});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "a"), a);
    test_uint(ecs_lookup(world, "b"), b);
    test_assert(ecs_has_pair(world, a, rel, tgt));
    test_assert(ecs_has_pair(world, b, rel, tgt));

    const Position *pa = ecs_get_id(world, a, position);
    const Position *pb = ecs_get_id(world, b, position);
    test_assert(pa != NULL);
    test_assert(pb != NULL);
    test_int(pa->x, 20);
    test_int(pb->x, 99);

    ecs_fini(world);
}

void Reactivity_nested_template_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Inner {"
            LINE "  prop v: f32 = 0"
            LINE "  Position: {v, 1}"
            LINE "}"
            LINE "template Outer {"
            LINE "  prop w: f32 = 0"
            LINE "  child { Inner: {w} }"
            LINE "}"
            LINE "o { Outer: {source[Mass].value} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "o.child");
    test_assert(child != 0);
    {
        const Position *p = ecs_get_id(world, child, position);
        test_assert(p != NULL);
        test_int(p->x, 10);
        test_int(p->y, 1);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "o.child"), child);
    {
        const Position *p = ecs_get_id(world, child, position);
        test_assert(p != NULL);
        test_int(p->x, 20);
        test_int(p->y, 1);
    }

    ecs_fini(world);
}

void Reactivity_template_with_scope_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop v: f32 = 0"
            LINE "  with Tag {"
            LINE "    child { Position: {v, 1} }"
            LINE "  }"
            LINE "}"
            LINE "t { T: {source[Mass].value} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, tag));
    {
        const Position *p = ecs_get_id(world, child, position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "t.child"), child);
    test_assert(ecs_has_id(world, child, tag));
    {
        const Position *p = ecs_get_id(world, child, position);
        test_assert(p != NULL);
        test_int(p->x, 20);
    }

    ecs_fini(world);
}

static ecs_script_future_t *reactivity_futures[8];
static int32_t reactivity_future_count;

static void reactivity_store_future(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    reactivity_futures[reactivity_future_count ++] = future;
}

static void reactivity_cancel_future(
    const ecs_function_ctx_t *ctx,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)future;
}

void Reactivity_try_in_managed_script_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "try {"
            LINE "  a {}"
            LINE "} catch {"
            LINE "  b {}"
            LINE "}"
    });

    test_assert(script != 0);
    test_assert(ecs_lookup(world, "a") == 0);
    test_assert(ecs_lookup(world, "b") == 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);

    ecs_fini(world);
}

void Reactivity_try_catch_scope_dependencies(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    reactivity_future_count = 0;
    ecs_os_zeromem(reactivity_futures);

    ecs_async_function(world, {
        .name = "fail",
        .return_type = ecs_id(ecs_i32_t),
        .callback = reactivity_store_future,
        .cancel = reactivity_cancel_future
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "try {"
        LINE "  in_try { Position: {source[Mass].value, 0} }"
        LINE "  await fail()"
        LINE "  not_reached { Position: {1, 0} }"
        LINE "} catch {"
        LINE "  in_catch { Position: {source[Mass].value * 2, 0} }"
        LINE "}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(reactivity_future_count, 1);

    test_int(ecs_script_future_reject(reactivity_futures[0], "nope"), 0);
    ecs_script_future_release(reactivity_futures[0]);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);

    ecs_entity_t in_try = ecs_lookup(world, "in_try");
    ecs_entity_t in_catch = ecs_lookup(world, "in_catch");
    test_assert(in_try != 0);
    test_assert(in_catch != 0);
    test_assert(ecs_lookup(world, "not_reached") == 0);

    const Position *pt = ecs_get_id(world, in_try, position);
    const Position *pc = ecs_get_id(world, in_catch, position);
    test_assert(pt != NULL);
    test_assert(pc != NULL);
    test_int(pt->x, 10);
    test_int(pc->x, 20);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Reactivity_await_expression_dependencies(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    reactivity_future_count = 0;
    ecs_os_zeromem(reactivity_futures);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "amount", ecs_id(ecs_i32_t) }
        },
        .callback = reactivity_store_future,
        .cancel = reactivity_cancel_future
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "const value = await fetch(source[Mass].value)"
        LINE "item { Position: {value, 0} }", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(reactivity_future_count, 1);
    test_assert(ecs_lookup(world, "item") == 0);

    ecs_value_t value = ecs_value(ecs_i32_t, {42});
    test_int(ecs_script_future_resolve(reactivity_futures[0], &value), 0);
    ecs_script_future_release(reactivity_futures[0]);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 42);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

static void reactivity_doubled_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    *(ecs_f32_t*)result->ptr = *(ecs_f32_t*)argv[0].ptr * 2;
}

void Reactivity_element_expr_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t index = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Index" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Arr" }),
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a: Arr = [10, 20, 30]"
            LINE "const i = source[Index].value"
            LINE "item { Position: {a[i], 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    {
        const Position *p = ecs_get_id(world, item, position);
        test_assert(p != NULL);
        test_int(p->x, 10);
    }

    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){2});

    test_uint(ecs_lookup(world, "item"), item);
    {
        const Position *p = ecs_get_id(world, item, position);
        test_assert(p != NULL);
        test_int(p->x, 30);
    }

    ecs_fini(world);
}

void Reactivity_range_expr_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t index = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Index" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const n = source[Index].value"
            LINE "for i in [0..n] {"
            LINE "  \"e_{i}\" { Position: {i, 0} }"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    test_assert(ecs_lookup(world, "e_2") == 0);

    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){3});

    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    ecs_entity_t e2 = ecs_lookup(world, "e_2");
    test_assert(e2 != 0);
    const Position *p = ecs_get_id(world, e2, position);
    test_assert(p != NULL);
    test_int(p->x, 2);

    ecs_fini(world);
}

void Reactivity_swizzle_expr_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const p: Position = {source[Mass].value, 7}"
            LINE "item { Position: p.yx }"
    });
    test_assert(script != 0);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    {
        const Position *p = ecs_get_id(world, item, position);
        test_assert(p != NULL);
        test_int(p->x, 7);
        test_int(p->y, 10);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "item"), item);
    {
        const Position *p = ecs_get_id(world, item, position);
        test_assert(p != NULL);
        test_int(p->x, 7);
        test_int(p->y, 20);
    }

    ecs_fini(world);
}

void Reactivity_has_expr_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t flag = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Flag" }),
        .members = {
            {"value", ecs_id(ecs_bool_t)}
        }
    });

    ecs_entity_t without = ecs_entity(world, { .name = "without" });
    ecs_entity_t with = ecs_entity(world, { .name = "with_pos" });
    ecs_set_id(world, with, position, sizeof(Position), &(Position){1, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop other: entity = 0"
            LINE "  child { Flag: {other?[Position]} }"
            LINE "}"
            LINE "t { T: {without} }"
    });
    test_assert(script != 0);

    ecs_entity_t t = ecs_lookup(world, "t");
    ecs_entity_t tmpl = ecs_lookup(world, "T");
    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(t != 0);
    test_assert(tmpl != 0);
    test_assert(child != 0);
    {
        const bool *f = ecs_get_id(world, child, flag);
        test_assert(f != NULL);
        test_bool(*f, false);
    }

    ecs_set_id(world, t, tmpl, sizeof(ecs_entity_t), &with);

    test_uint(ecs_lookup(world, "t.child"), child);
    {
        const bool *f = ecs_get_id(world, child, flag);
        test_assert(f != NULL);
        test_bool(*f, true);
    }

    ecs_fini(world);
}

void Reactivity_method_expr_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_method(world, {
        .name = "doubled",
        .parent = ecs_id(ecs_f32_t),
        .return_type = ecs_id(ecs_f32_t),
        .callback = reactivity_doubled_callback
    }) != 0);

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const v = source[Mass].value"
            LINE "item { Position: {v.doubled(), 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    {
        const Position *p = ecs_get_id(world, item, position);
        test_assert(p != NULL);
        test_int(p->x, 20);
    }

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){15});

    test_uint(ecs_lookup(world, "item"), item);
    {
        const Position *p = ecs_get_id(world, item, position);
        test_assert(p != NULL);
        test_int(p->x, 30);
    }

    ecs_fini(world);
}

void Reactivity_interpolated_string_width_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t index = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Index" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t label = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){12});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const w = source[Index].value"
            LINE "const v = 7.5"
            LINE "item { Label: {\"[{v:w}]\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    {
        char *const *l = ecs_get_id(world, item, label);
        test_assert(l != NULL);
        test_str(*l, "[    7.500000]");
    }

    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){14});

    test_uint(ecs_lookup(world, "item"), item);
    {
        char *const *l = ecs_get_id(world, item, label);
        test_assert(l != NULL);
        test_str(*l, "[      7.500000]");
    }

    ecs_fini(world);
}

void Reactivity_interpolated_string_precision_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t index = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Index" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t label = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const p = source[Index].value"
            LINE "const v = 1.5"
            LINE "item { Label: {\"[{v:.p}]\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    {
        char *const *l = ecs_get_id(world, item, label);
        test_assert(l != NULL);
        test_str(*l, "[1.5]");
    }

    ecs_set_id(world, source, index, sizeof(int32_t), &(int32_t){3});

    test_uint(ecs_lookup(world, "item"), item);
    {
        char *const *l = ecs_get_id(world, item, label);
        test_assert(l != NULL);
        test_str(*l, "[1.500]");
    }

    ecs_fini(world);
}

static ecs_entity_t reactivity_delete_script_target = 0;

static void reactivity_delete_script(ecs_iter_t *it) {
    ecs_entity_t script = reactivity_delete_script_target;
    if (!script) {
        return;
    }
    reactivity_delete_script_target = 0;
    ecs_delete(it->stage, script);
}

void Reactivity_script_deleted_while_evaluating(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    reactivity_delete_script_target = 0;
    ecs_set_hooks_id(world, position, &(ecs_type_hooks_t){
        .on_set = reactivity_delete_script
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "a { Position: {1, 0} }"
    });
    test_assert(script != 0);

    reactivity_delete_script_target = script;

    ecs_log_set_level(-4);
    ecs_script_update(world, script, 0,
        HEAD "a { Position: {2, 0} }"
        LINE "b { Position: {3, 0} }"
        LINE "c { Position: {4, 0} }");
    ecs_log_set_level(-1);

    test_assert(!ecs_is_alive(world, script));

    ecs_fini(world);
}

void Reactivity_parse_failure_keeps_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "item { Position: {source[Mass].value, 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t observers[8] = {0};
    int32_t observer_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                test_assert(observer_count < 8);
                observers[observer_count ++] = it.entities[i];
            }
        }
    }
    test_int(observer_count, 1);

    ecs_log_set_level(-4);
    test_int(ecs_script_update(world, script, 0,
        HEAD "item { Position: {"), -1);
    ecs_log_set_level(-1);

    int32_t i;
    for (i = 0; i < observer_count; i ++) {
        test_assert(ecs_is_alive(world, observers[i]));
    }

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "item"), item);
    p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);
    test_assert(s->script != NULL);

    ecs_fini(world);
}

void Reactivity_for_preserves_unchanged_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){2, 0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[PositionI].x {"
            LINE "  \"item_$i\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t old_0 = ecs_lookup(world, "item_0");
    ecs_entity_t old_1 = ecs_lookup(world, "item_1");
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    ecs_set_id(world, old_0, mass, sizeof(Mass), &(Mass){42});

    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){3, 0});

    test_assert(ecs_is_alive(world, old_0));
    test_assert(ecs_is_alive(world, old_1));
    test_uint(ecs_lookup(world, "item_0"), old_0);
    test_uint(ecs_lookup(world, "item_1"), old_1);
    test_assert(ecs_lookup(world, "item_2") != 0);

    const Mass *m = ecs_get_id(world, old_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_nested_initializer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t inner = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Inner" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Outer" }),
        .members = {
            {"inner", inner}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "holder {"
            LINE "  Outer: {inner: {e: new {"
            LINE "    Position: {3, 4}"
            LINE "    Marker"
            LINE "  }}}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_function_arg(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "fn ident(e: entity) -> entity { e }"
            LINE "reactive { Position: {source[Mass].value, 0} }"
            LINE "holder {"
            LINE "  entity: {ident(new {"
            LINE "    Position: {3, 4}"
            LINE "    Marker"
            LINE "  })}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    ecs_entity_t holder = ecs_lookup(world, "holder");
    test_assert(holder != 0);
    const ecs_entity_t *value = ecs_get(world, holder, ecs_entity_t);
    test_assert(value != NULL);
    test_uint(*value, created);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_interpolated_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "holder {"
            LINE "  Label: {\"{new { Position: {3, 4}; Marker }}\"}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_component_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "holder {"
            LINE "  Position: {(new { Position: {3, 4}; Marker })[Position].x, 0}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    ecs_entity_t holder = ecs_lookup(world, "holder");
    test_assert(holder != 0);
    const Position *p = ecs_get_id(world, holder, position);
    test_assert(p != NULL);
    test_int(p->x, 3);

    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_template_prop(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "template T {"
            LINE "  prop e: entity = 0"
            LINE "}"
            LINE "T inst(new { Position: {3, 4}; Marker })"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_entity_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "\"holder_{new { Position: {3, 4}; Marker }}\" {}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_new_entity_survives_skipped_statement_in_if_condition(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t marker = ecs_entity(world, { .name = "Marker" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "reactive { Position: {source[Mass].value, 0} }"
            LINE "if (new { Position: {3, 4}; Marker }) != 0 {"
            LINE "  holder {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t created = 0;
    {
        ecs_iter_t it = ecs_each_id(world, marker);
        while (ecs_each_next(&it)) {
            test_int(it.count, 1);
            created = it.entities[0];
        }
    }
    test_assert(created != 0);

    test_assert(ecs_lookup(world, "holder") != 0);

    const Position *p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){20});

    ecs_entity_t reactive = ecs_lookup(world, "reactive");
    test_assert(reactive != 0);
    p = ecs_get_id(world, reactive, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    test_assert(ecs_is_alive(world, created));
    test_assert(ecs_has_id(world, created, marker));
    p = ecs_get_id(world, created, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    ecs_fini(world);
}

void Reactivity_for_keyed_entity_survives_collection_change(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_assert(ecs_is_alive(world, row_10));
    test_assert(ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);

    ecs_entity_t row_5 = ecs_lookup(world, "row_5");
    test_assert(row_5 != 0);
    test_assert(row_5 != row_10);
    test_assert(row_5 != row_20);

    ecs_fini(world);
}

void Reactivity_for_keyed_external_component_survives(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    test_assert(row_10 != 0);
    ecs_set_id(world, row_10, mass, sizeof(Mass), &(Mass){42});

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    const Mass *m = ecs_get_id(world, row_10, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    ecs_fini(world);
}

void Reactivity_for_keyed_removed_key_is_deleted(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "row_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 30}, 2});

    test_assert(!ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "row_20"), 0);
    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_30"), row_30);

    ecs_fini(world);
}

void Reactivity_for_keyed_new_key_is_added(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);

    ecs_entity_t row_30 = ecs_lookup(world, "row_30");
    test_assert(row_30 != 0);
    test_assert(row_30 != row_10);
    test_assert(row_30 != row_20);

    ecs_fini(world);
}

void Reactivity_for_keyed_reorder_preserves_identity(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "row_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{30, 20, 10}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_uint(ecs_lookup(world, "row_30"), row_30);

    ecs_fini(world);
}

void Reactivity_for_keyed_unkeyed_entity_is_kept(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "  _ { Velocity: {1, 0} }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_entity_t unkeyed[2] = {0};
    int32_t unkeyed_count = 0;
    ecs_iter_t it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(unkeyed_count < 2);
            unkeyed[unkeyed_count ++] = it.entities[i];
        }
    }
    test_int(unkeyed_count, 2);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);

    test_assert(ecs_is_alive(world, unkeyed[0]));
    test_assert(ecs_is_alive(world, unkeyed[1]));

    ecs_fini(world);
}

void Reactivity_for_keyed_mixed_external_components(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "  _ { Velocity: {1, 0} }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    ecs_set_id(world, row_10, mass, sizeof(Mass), &(Mass){42});

    ecs_entity_t unkeyed[2] = {0};
    int32_t unkeyed_count = 0;
    ecs_iter_t it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(unkeyed_count < 2);
            unkeyed[unkeyed_count ++] = it.entities[i];
        }
    }
    test_int(unkeyed_count, 2);
    ecs_set_id(world, unkeyed[0], mass, sizeof(Mass), &(Mass){7});

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    const Mass *m = ecs_get_id(world, row_10, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    test_assert(ecs_is_alive(world, unkeyed[0]));
    test_assert(ecs_is_alive(world, unkeyed[1]));
    m = ecs_get_id(world, unkeyed[0], mass);
    test_assert(m != NULL);
    test_int(m->value, 7);

    ecs_fini(world);
}

void Reactivity_for_keyed_multiple_keys_per_iteration(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "  \"label_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    ecs_entity_t label_10 = ecs_lookup(world, "label_10");
    ecs_entity_t label_20 = ecs_lookup(world, "label_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(label_10 != 0);
    test_assert(label_20 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_uint(ecs_lookup(world, "label_10"), label_10);
    test_uint(ecs_lookup(world, "label_20"), label_20);
    test_assert(ecs_lookup(world, "row_5") != 0);
    test_assert(ecs_lookup(world, "label_5") != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{20, 10, 5}, 3});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_uint(ecs_lookup(world, "label_10"), label_10);
    test_uint(ecs_lookup(world, "label_20"), label_20);

    ecs_fini(world);
}

void Reactivity_for_keyed_multiple_keys_removed_together(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {}"
            LINE "  \"label_{id}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "row_30");
    ecs_entity_t label_20 = ecs_lookup(world, "label_20");
    ecs_entity_t label_30 = ecs_lookup(world, "label_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);
    test_assert(label_20 != 0);
    test_assert(label_30 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 30}, 2});

    test_assert(!ecs_is_alive(world, row_20));
    test_assert(!ecs_is_alive(world, label_20));
    test_uint(ecs_lookup(world, "row_20"), 0);
    test_uint(ecs_lookup(world, "label_20"), 0);
    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_30"), row_30);
    test_uint(ecs_lookup(world, "label_30"), label_30);

    ecs_fini(world);
}

void Reactivity_for_unkeyed_only_entities_are_kept(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  _ { Velocity: {id, 0} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t old[2] = {0};
    int32_t old_count = 0;
    ecs_iter_t it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(old_count < 2);
            old[old_count ++] = it.entities[i];
        }
    }
    test_int(old_count, 2);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_assert(ecs_is_alive(world, old[0]));
    test_assert(ecs_is_alive(world, old[1]));

    int32_t kept_count = 0, new_count = 0;
    it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (it.entities[i] == old[0] || it.entities[i] == old[1]) {
                kept_count ++;
            } else {
                new_count ++;
            }
        }
    }
    test_int(kept_count, 2);
    test_int(new_count, 1);

    ecs_fini(world);
}

void Reactivity_for_keyed_outer_condition_toggles_rows(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
        ecs_i32_t show;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)},
            {"show", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2, 1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if source[Ids].show > 0 {"
            LINE "  for i in 0..source[Ids].count {"
            LINE "    const id = source[Ids].values[i]"
            LINE "    \"row_{id}\" { Position: {id, 0} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3, 1});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3, 0});

    test_assert(!ecs_is_alive(world, row_10));
    test_assert(!ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "row_10"), 0);
    test_uint(ecs_lookup(world, "row_20"), 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3, 1});

    ecs_entity_t new_10 = ecs_lookup(world, "row_10");
    test_assert(new_10 != 0);
    const Position *p = ecs_get_id(world, new_10, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_assert(ecs_lookup(world, "row_5") != 0);
    test_assert(ecs_lookup(world, "row_20") != 0);

    ecs_fini(world);
}

void Reactivity_for_keyed_per_item_condition_toggles_row(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t visible[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"visible", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids),
        &(Ids){{10, 20, 30}, {1, 1, 1}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  if source[Ids].visible[i] > 0 {"
            LINE "    \"row_{id}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "row_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);
    ecs_set_id(world, row_20, mass, sizeof(Mass), &(Mass){42});

    ecs_set_id(world, source, ids, sizeof(Ids),
        &(Ids){{10, 20, 30}, {0, 1, 1}, 3});

    test_assert(!ecs_is_alive(world, row_10));
    test_uint(ecs_lookup(world, "row_10"), 0);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_uint(ecs_lookup(world, "row_30"), row_30);

    const Mass *m = ecs_get_id(world, row_20, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    ecs_set_id(world, source, ids, sizeof(Ids),
        &(Ids){{10, 20, 30}, {1, 1, 1}, 3});

    test_assert(ecs_lookup(world, "row_10") != 0);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_uint(ecs_lookup(world, "row_30"), row_30);

    ecs_fini(world);
}

void Reactivity_conditional_component_on_named_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "foo {"
            LINE "  Position: {1, 2}"
            LINE "  if condition[Mass].value > 0 {"
            LINE "    Velocity: {3, 4}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, velocity));
    ecs_set_id(world, foo, position_i,
        sizeof(PositionI), &(PositionI){7, 8});

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    test_uint(ecs_lookup(world, "foo"), foo);
    test_assert(ecs_is_alive(world, foo));
    test_assert(!ecs_has_id(world, foo, velocity));

    const Position *p = ecs_get_id(world, foo, position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    const PositionI *pi = ecs_get_id(world, foo, position_i);
    test_assert(pi != NULL);
    test_int(pi->x, 7);
    test_int(pi->y, 8);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    test_uint(ecs_lookup(world, "foo"), foo);
    const Velocity *v = ecs_get_id(world, foo, velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);

    p = ecs_get_id(world, foo, position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reactivity_conditional_component_on_keyed_for_entity(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t active[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"active", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids),
        &(Ids){{10, 20}, {1, 1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  \"row_{id}\" {"
            LINE "    Position: {id, 0}"
            LINE "    if source[Ids].active[i] > 0 {"
            LINE "      Velocity: {3, 4}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(ecs_has_id(world, row_10, velocity));
    test_assert(ecs_has_id(world, row_20, velocity));

    ecs_set_id(world, source, ids, sizeof(Ids),
        &(Ids){{10, 20}, {0, 1}, 2});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_assert(!ecs_has_id(world, row_10, velocity));
    test_assert(ecs_has_id(world, row_20, velocity));

    const Position *p = ecs_get_id(world, row_10, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    ecs_set_id(world, source, ids, sizeof(Ids),
        &(Ids){{10, 20}, {1, 1}, 2});

    test_uint(ecs_lookup(world, "row_10"), row_10);
    const Velocity *v = ecs_get_id(world, row_10, velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);

    ecs_fini(world);
}

void Reactivity_conditional_component_on_template_instance(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop hover: bool = false"
            LINE "  Position: {1, 2}"
            LINE "  if hover {"
            LINE "    Velocity: {3, 4}"
            LINE "  }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);

    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(panel != 0);
    test_assert(instance != 0);
    test_assert(!ecs_has_id(world, instance, velocity));
    ecs_set_id(world, instance, position_i,
        sizeof(PositionI), &(PositionI){7, 8});

    struct {
        ecs_bool_t hover;
    } props = { true };
    ecs_set_id(world, instance, panel, sizeof(props), &props);

    test_uint(ecs_lookup(world, "instance"), instance);
    const Velocity *v = ecs_get_id(world, instance, velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);

    const PositionI *pi = ecs_get_id(world, instance, position_i);
    test_assert(pi != NULL);
    test_int(pi->x, 7);
    test_int(pi->y, 8);

    props.hover = false;
    ecs_set_id(world, instance, panel, sizeof(props), &props);

    test_uint(ecs_lookup(world, "instance"), instance);
    test_assert(!ecs_has_id(world, instance, velocity));

    const Position *p = ecs_get_id(world, instance, position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reactivity_two_conditional_components_toggle_independently(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t cond_a = ecs_entity(world, { .name = "cond_a" });
    ecs_entity_t cond_b = ecs_entity(world, { .name = "cond_b" });
    ecs_set_id(world, cond_a, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, cond_b, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "foo {"
            LINE "  Position: {1, 2}"
            LINE "  if cond_a[Mass].value > 0 {"
            LINE "    Velocity: {3, 4}"
            LINE "  }"
            LINE "  if cond_b[Mass].value > 0 {"
            LINE "    PositionI: {5, 6}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, velocity));
    test_assert(ecs_has_id(world, foo, position_i));

    ecs_set_id(world, cond_a, mass, sizeof(Mass), &(Mass){-1});

    test_uint(ecs_lookup(world, "foo"), foo);
    test_assert(!ecs_has_id(world, foo, velocity));
    const PositionI *pi = ecs_get_id(world, foo, position_i);
    test_assert(pi != NULL);
    test_int(pi->x, 5);
    test_int(pi->y, 6);

    ecs_set_id(world, cond_b, mass, sizeof(Mass), &(Mass){-1});

    test_uint(ecs_lookup(world, "foo"), foo);
    test_assert(!ecs_has_id(world, foo, velocity));
    test_assert(!ecs_has_id(world, foo, position_i));

    ecs_set_id(world, cond_a, mass, sizeof(Mass), &(Mass){1});

    test_uint(ecs_lookup(world, "foo"), foo);
    const Velocity *v = ecs_get_id(world, foo, velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);
    test_assert(!ecs_has_id(world, foo, position_i));

    ecs_fini(world);
}

void Reactivity_conditional_component_on_child_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "parent {"
            LINE "  Position: {1, 2}"
            LINE "  child {"
            LINE "    Position: {3, 4}"
            LINE "    if condition[Mass].value > 0 {"
            LINE "      Velocity: {5, 6}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    ecs_entity_t child = ecs_lookup(world, "parent.child");
    test_assert(parent != 0);
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, velocity));
    ecs_set_id(world, child, position_i,
        sizeof(PositionI), &(PositionI){7, 8});

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){-1});

    test_uint(ecs_lookup(world, "parent"), parent);
    test_uint(ecs_lookup(world, "parent.child"), child);
    test_assert(!ecs_has_id(world, child, velocity));

    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    test_int(p->y, 4);

    const PositionI *pi = ecs_get_id(world, child, position_i);
    test_assert(pi != NULL);
    test_int(pi->x, 7);
    test_int(pi->y, 8);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    test_uint(ecs_lookup(world, "parent"), parent);
    test_uint(ecs_lookup(world, "parent.child"), child);
    const Velocity *v = ecs_get_id(world, child, velocity);
    test_assert(v != NULL);
    test_int(v->x, 5);
    test_int(v->y, 6);

    p = ecs_get_id(world, parent, position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

void Reactivity_interpolated_name_w_indexed_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[3];
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 3}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "\"row_{source[Ids].values[1]}\" {}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    test_assert(ecs_lookup(world, "row_20") != 0);

    ecs_fini(world);
}

void Reactivity_interpolated_name_w_indexed_expr_in_for(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[3];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 3},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20, 30}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Ids].count {"
            LINE "  \"row_{source[Ids].values[i]}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    test_assert(ecs_lookup(world, "row_10") != 0);
    test_assert(ecs_lookup(world, "row_20") != 0);
    test_uint(ecs_lookup(world, "row_30"), 0);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_entity_survives_collection_change(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_assert(ecs_is_alive(world, row_10));
    test_assert(ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);

    ecs_entity_t row_5 = ecs_lookup(world, "instance.row_5");
    test_assert(row_5 != 0);
    test_assert(row_5 != row_10);
    test_assert(row_5 != row_20);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_external_component_survives(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    test_assert(row_10 != 0);
    ecs_set_id(world, row_10, mass, sizeof(Mass), &(Mass){42});

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    const Mass *m = ecs_get_id(world, row_10, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_removed_key_is_deleted(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, 3});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "instance.row_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 30}, 2});

    test_assert(!ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "instance.row_20"), 0);
    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_30"), row_30);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_new_key_is_added(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);

    ecs_entity_t row_30 = ecs_lookup(world, "instance.row_30");
    test_assert(row_30 != 0);
    test_assert(row_30 != row_10);
    test_assert(row_30 != row_20);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_reorder_preserves_identity(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, 3});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "instance.row_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{30, 20, 10}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    test_uint(ecs_lookup(world, "instance.row_30"), row_30);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_unkeyed_entity_is_kept(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "    _ { Velocity: {1, 0} }"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_entity_t unkeyed[2] = {0};
    int32_t unkeyed_count = 0;
    ecs_iter_t it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(unkeyed_count < 2);
            unkeyed[unkeyed_count ++] = it.entities[i];
        }
    }
    test_int(unkeyed_count, 2);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);

    test_assert(ecs_is_alive(world, unkeyed[0]));
    test_assert(ecs_is_alive(world, unkeyed[1]));

    ecs_fini(world);
}

void Reactivity_template_for_keyed_mixed_external_components(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "    _ { Velocity: {1, 0} }"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    ecs_set_id(world, row_10, mass, sizeof(Mass), &(Mass){42});

    ecs_entity_t unkeyed[2] = {0};
    int32_t unkeyed_count = 0;
    ecs_iter_t it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(unkeyed_count < 2);
            unkeyed[unkeyed_count ++] = it.entities[i];
        }
    }
    test_int(unkeyed_count, 2);
    ecs_set_id(world, unkeyed[0], mass, sizeof(Mass), &(Mass){7});

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    const Mass *m = ecs_get_id(world, row_10, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    test_assert(ecs_is_alive(world, unkeyed[0]));
    test_assert(ecs_is_alive(world, unkeyed[1]));
    m = ecs_get_id(world, unkeyed[0], mass);
    test_assert(m != NULL);
    test_int(m->value, 7);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_multiple_keys_per_iteration(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "    \"label_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    ecs_entity_t label_10 = ecs_lookup(world, "instance.label_10");
    ecs_entity_t label_20 = ecs_lookup(world, "instance.label_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(label_10 != 0);
    test_assert(label_20 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    test_uint(ecs_lookup(world, "instance.label_10"), label_10);
    test_uint(ecs_lookup(world, "instance.label_20"), label_20);
    test_assert(ecs_lookup(world, "instance.row_5") != 0);
    test_assert(ecs_lookup(world, "instance.label_5") != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{20, 10, 5}, 3});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    test_uint(ecs_lookup(world, "instance.label_10"), label_10);
    test_uint(ecs_lookup(world, "instance.label_20"), label_20);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_multiple_keys_removed_together(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {}"
            LINE "    \"label_{id}\" {}"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, 3});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "instance.row_30");
    ecs_entity_t label_20 = ecs_lookup(world, "instance.label_20");
    ecs_entity_t label_30 = ecs_lookup(world, "instance.label_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);
    test_assert(label_20 != 0);
    test_assert(label_30 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 30}, 2});

    test_assert(!ecs_is_alive(world, row_20));
    test_assert(!ecs_is_alive(world, label_20));
    test_uint(ecs_lookup(world, "instance.row_20"), 0);
    test_uint(ecs_lookup(world, "instance.label_20"), 0);
    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_30"), row_30);
    test_uint(ecs_lookup(world, "instance.label_30"), label_30);

    ecs_fini(world);
}

void Reactivity_template_for_unkeyed_only_entities_are_kept(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    _ { Velocity: {id, 0} }"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t old[2] = {0};
    int32_t old_count = 0;
    ecs_iter_t it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            test_assert(old_count < 2);
            old[old_count ++] = it.entities[i];
        }
    }
    test_int(old_count, 2);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_assert(ecs_is_alive(world, old[0]));
    test_assert(ecs_is_alive(world, old[1]));

    int32_t kept_count = 0, new_count = 0;
    it = ecs_each_id(world, velocity);
    while (ecs_each_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (it.entities[i] == old[0] || it.entities[i] == old[1]) {
                kept_count ++;
            } else {
                new_count ++;
            }
        }
    }
    test_int(kept_count, 2);
    test_int(new_count, 1);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_outer_condition_toggles_rows(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
        ecs_i32_t show;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)},
            {"show", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  if ids.show > 0 {"
            LINE "    for i in 0..ids.count {"
            LINE "      const id = ids.values[i]"
            LINE "      \"row_{id}\" { Position: {id, 0} }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, 2, 1});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3, 1});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3, 0});

    test_assert(!ecs_is_alive(world, row_10));
    test_assert(!ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "instance.row_10"), 0);
    test_uint(ecs_lookup(world, "instance.row_20"), 0);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{5, 10, 20}, 3, 1});

    ecs_entity_t new_10 = ecs_lookup(world, "instance.row_10");
    test_assert(new_10 != 0);
    const Position *p = ecs_get_id(world, new_10, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_assert(ecs_lookup(world, "instance.row_5") != 0);
    test_assert(ecs_lookup(world, "instance.row_20") != 0);

    ecs_fini(world);
}

void Reactivity_template_for_keyed_per_item_condition_toggles_row(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t visible[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"visible", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    if ids.visible[i] > 0 {"
            LINE "      \"row_{id}\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, {1, 1, 1}, 3});
    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    ecs_entity_t row_30 = ecs_lookup(world, "instance.row_30");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(row_30 != 0);
    ecs_set_id(world, row_20, mass, sizeof(Mass), &(Mass){42});

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, {0, 1, 1}, 3});

    test_assert(!ecs_is_alive(world, row_10));
    test_uint(ecs_lookup(world, "instance.row_10"), 0);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    test_uint(ecs_lookup(world, "instance.row_30"), row_30);

    const Mass *m = ecs_get_id(world, row_20, mass);
    test_assert(m != NULL);
    test_int(m->value, 42);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20, 30}, {1, 1, 1}, 3});

    test_assert(ecs_lookup(world, "instance.row_10") != 0);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    test_uint(ecs_lookup(world, "instance.row_30"), row_30);

    ecs_fini(world);
}

void Reactivity_template_conditional_component_on_keyed_for_entity(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t active[4];
        ecs_i32_t count;
    } Ids;

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"active", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop ids: Ids = {}"
            LINE "  for i in 0..ids.count {"
            LINE "    const id = ids.values[i]"
            LINE "    \"row_{id}\" {"
            LINE "      Position: {id, 0}"
            LINE "      if ids.active[i] > 0 {"
            LINE "        Velocity: {3, 4}"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Rows instance()"
    });
    test_assert(script != 0);
    ecs_entity_t rows = ecs_lookup(world, "Rows");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(rows != 0);
    test_assert(instance != 0);
    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, {1, 1}, 2});

    ecs_entity_t row_10 = ecs_lookup(world, "instance.row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "instance.row_20");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(ecs_has_id(world, row_10, velocity));
    test_assert(ecs_has_id(world, row_20, velocity));

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, {0, 1}, 2});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    test_uint(ecs_lookup(world, "instance.row_20"), row_20);
    test_assert(!ecs_has_id(world, row_10, velocity));
    test_assert(ecs_has_id(world, row_20, velocity));

    const Position *p = ecs_get_id(world, row_10, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    ecs_set_id(world, instance, rows, sizeof(Ids), &(Ids){{10, 20}, {1, 1}, 2});

    test_uint(ecs_lookup(world, "instance.row_10"), row_10);
    const Velocity *v = ecs_get_id(world, row_10, velocity);
    test_assert(v != NULL);
    test_int(v->x, 3);
    test_int(v->y, 4);

    ecs_fini(world);
}

void Reactivity_component_ref_via_loop_var_entity_is_reactive(void) {
    typedef struct {
        ecs_entity_t items[4];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_entity_t it2 = ecs_entity(world, { .name = "it2" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});
    ecs_set_id(world, it2, icon, sizeof(Icon), &(Icon){12});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items), 
        &(Items){{it0, it1, it2}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for i in 0..source[Items].count {"
            LINE "    const it = source[Items].items[i]"
            LINE "    \"r{i}\" { Text: {text: \"icon {it[Icon].v}\"} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t r1 = ecs_lookup(world, "list.r1");
    test_assert(r1 != 0);
    const void *t = ecs_get_id(world, r1, text);
    test_assert(t != NULL);
    test_str(*(char**)t, "icon 11");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){99});

    r1 = ecs_lookup(world, "list.r1");
    test_assert(r1 != 0);
    t = ecs_get_id(world, r1, text);
    test_assert(t != NULL);
    test_str(*(char**)t, "icon 99");

    ecs_fini(world);
}

void Reactivity_for_keyed_reorders_children(void) {
    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{1, 2, 3}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for i in 0..source[Ids].count {"
            LINE "    const k = source[Ids].values[i]"
            LINE "    \"r{k}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t r1 = ecs_lookup(world, "list.r1");
    ecs_entity_t r2 = ecs_lookup(world, "list.r2");
    ecs_entity_t r3 = ecs_lookup(world, "list.r3");
    test_assert(r1 != 0);
    test_assert(r2 != 0);
    test_assert(r3 != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], r1);
        test_uint(children.ids[1], r2);
        test_uint(children.ids[2], r3);
    }

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{1, 9, 2, 3}, 4});

    ecs_entity_t r9 = ecs_lookup(world, "list.r9");
    test_assert(r9 != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 4);
        test_uint(children.ids[0], r1);
        test_uint(children.ids[1], r9);
        test_uint(children.ids[2], r2);
        test_uint(children.ids[3], r3);
    }

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{3, 2, 1, 9}, 4});

    test_uint(ecs_lookup(world, "list.r1"), r1);
    test_uint(ecs_lookup(world, "list.r2"), r2);
    test_uint(ecs_lookup(world, "list.r3"), r3);
    test_uint(ecs_lookup(world, "list.r9"), r9);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 4);
        test_uint(children.ids[0], r3);
        test_uint(children.ids[1], r2);
        test_uint(children.ids[2], r1);
        test_uint(children.ids[3], r9);
    }

    ecs_fini(world);
}

void Reactivity_base_component_w_conditional_override(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Rgba" }),
        .members = {
            {"r", ecs_id(ecs_u8_t)},
            {"g", ecs_id(ecs_u8_t)},
            {"b", ecs_id(ecs_u8_t)},
            {"a", ecs_id(ecs_u8_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "WidgetState" }),
        .members = {
            {"hover", ecs_id(ecs_bool_t)}
        }
    });

    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template StockSlot {"
            LINE "  mut filled = false"
            LINE "  mut active = false"
            LINE "  WidgetState"
            LINE "  Rgba: {1, 1, 1, 1}"
            LINE "  if filled { Rgba: {2, 2, 2, 2} }"
            LINE "  if filled && $this[WidgetState].hover { Rgba: {3, 3, 3, 3} }"
            LINE "  if filled && active { Rgba: {4, 4, 4, 4} }"
            LINE "}"
            LINE "StockSlot s0()"
    });
    test_assert(script != 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);
    test_assert(strstr(s->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_ref_via_var_entity_is_reactive(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const it = source[Items].items[0]"
            LINE "row { Text: {text: \"icon {it[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);
    const void *t = ecs_get_id(world, row, text);
    test_assert(t != NULL);
    test_str(*(char**)t, "icon 10");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){99});

    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    t = ecs_get_id(world, row, text);
    test_assert(t != NULL);
    test_str(*(char**)t, "icon 99");

    ecs_fini(world);
}

void Reactivity_component_ref_via_for_elem_var_entity_is_reactive(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for (i, it) in source[Items].items {"
            LINE "    \"r{i}\" { Text: {text: \"icon {it[Icon].v}\"} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t r1 = ecs_lookup(world, "list.r1");
    test_assert(r1 != 0);
    const void *t = ecs_get_id(world, r1, text);
    test_assert(t != NULL);
    test_str(*(char**)t, "icon 11");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){99});

    r1 = ecs_lookup(world, "list.r1");
    test_assert(r1 != 0);
    t = ecs_get_id(world, r1, text);
    test_assert(t != NULL);
    test_str(*(char**)t, "icon 99");

    ecs_fini(world);
}

void Reactivity_component_presence_via_var_entity_is_reactive(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    ecs_world_t *world = ecs_init();

    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t flag = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Flag" }),
        .members = {
            {"value", ecs_id(ecs_bool_t)}
        }
    });

    ECS_TAG(world, Marker);

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const it = source[Items].items[0]"
            LINE "row { Flag: {it?[Marker]} }"
    });
    test_assert(script != 0);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);
    const bool *f = ecs_get_id(world, row, flag);
    test_assert(f != NULL);
    test_bool(*f, false);

    ecs_add_id(world, it0, Marker);

    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    f = ecs_get_id(world, row, flag);
    test_assert(f != NULL);
    test_bool(*f, true);

    ecs_fini(world);
}

void Reactivity_component_ref_via_var_entity_in_if_is_reactive(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){0});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const it = source[Items].items[0]"
            LINE "if it[Icon].v > 0 {"
            LINE "  row { Text: {text: \"on\"} }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_lookup(world, "row") == 0);

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){5});

    test_assert(ecs_lookup(world, "row") != 0);

    ecs_fini(world);
}

void Reactivity_two_dyn_refs_alternating_updates(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_lookup(world, "Items");
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a = source[Items].items[0]"
            LINE "const b = source[Items].items[1]"
            LINE "rowa { Text: {text: \"a {a[Icon].v}\"} }"
            LINE "rowb { Text: {text: \"b {b[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t rowa = ecs_lookup(world, "rowa");
    ecs_entity_t rowb = ecs_lookup(world, "rowb");
    test_assert(rowa != 0);
    test_assert(rowb != 0);
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 10");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 11");

    int32_t child_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        child_count += it.count;
    }

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 20");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 11");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){21});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 20");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 21");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){30});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 30");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 21");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){31});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 30");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 31");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){40});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 40");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){41});
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 41");

    int32_t count_1 = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        count_1 += it.count;
    }
    test_int(count_1, child_count);

    ecs_fini(world);
}

void Reactivity_three_dyn_refs_alternating_updates(void) {
    typedef struct {
        ecs_entity_t items[3];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 3},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_entity_t it2 = ecs_entity(world, { .name = "it2" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});
    ecs_set_id(world, it2, icon, sizeof(Icon), &(Icon){12});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1, it2}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a = source[Items].items[0]"
            LINE "const b = source[Items].items[1]"
            LINE "const c = source[Items].items[2]"
            LINE "rowa { Text: {text: \"a {a[Icon].v}\"} }"
            LINE "rowb { Text: {text: \"b {b[Icon].v}\"} }"
            LINE "rowc { Text: {text: \"c {c[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t rowa = ecs_lookup(world, "rowa");
    ecs_entity_t rowb = ecs_lookup(world, "rowb");
    ecs_entity_t rowc = ecs_lookup(world, "rowc");
    test_assert(rowa != 0);
    test_assert(rowb != 0);
    test_assert(rowc != 0);
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 10");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 11");
    test_str(*(char**)ecs_get_id(world, rowc, text), "c 12");

    int32_t child_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        child_count += it.count;
    }

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){21});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 10");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 21");
    test_str(*(char**)ecs_get_id(world, rowc, text), "c 12");

    ecs_set_id(world, it2, icon, sizeof(Icon), &(Icon){22});
    test_str(*(char**)ecs_get_id(world, rowc, text), "c 22");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 20");

    ecs_set_id(world, it2, icon, sizeof(Icon), &(Icon){32});
    test_str(*(char**)ecs_get_id(world, rowc, text), "c 32");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){31});
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 31");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){30});
    test_str(*(char**)ecs_get_id(world, rowa, text), "a 30");
    test_str(*(char**)ecs_get_id(world, rowb, text), "b 31");
    test_str(*(char**)ecs_get_id(world, rowc, text), "c 32");

    int32_t count_1 = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        count_1 += it.count;
    }
    test_int(count_1, child_count);

    ecs_fini(world);
}

void Reactivity_static_ref_and_dyn_ref_in_same_script(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_entity_t stat = ecs_entity(world, { .name = "stat" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});
    ecs_set_id(world, stat, icon, sizeof(Icon), &(Icon){1});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a = source[Items].items[0]"
            LINE "rows { Text: {text: \"s {stat[Icon].v}\"} }"
            LINE "rowd { Text: {text: \"d {a[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t rows = ecs_lookup(world, "rows");
    ecs_entity_t rowd = ecs_lookup(world, "rowd");
    test_assert(rows != 0);
    test_assert(rowd != 0);
    test_str(*(char**)ecs_get_id(world, rows, text), "s 1");
    test_str(*(char**)ecs_get_id(world, rowd, text), "d 10");

    ecs_set_id(world, stat, icon, sizeof(Icon), &(Icon){2});
    test_str(*(char**)ecs_get_id(world, rows, text), "s 2");
    test_str(*(char**)ecs_get_id(world, rowd, text), "d 10");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    test_str(*(char**)ecs_get_id(world, rowd, text), "d 20");
    test_str(*(char**)ecs_get_id(world, rows, text), "s 2");

    ecs_set_id(world, stat, icon, sizeof(Icon), &(Icon){3});
    test_str(*(char**)ecs_get_id(world, rows, text), "s 3");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){30});
    test_str(*(char**)ecs_get_id(world, rowd, text), "d 30");

    ecs_fini(world);
}

void Reactivity_dyn_ref_in_nested_scope_is_independent(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a = source[Items].items[0]"
            LINE "const b = source[Items].items[1]"
            LINE "outer {"
            LINE "  inner_a { Text: {text: \"a {a[Icon].v}\"} }"
            LINE "  deep {"
            LINE "    inner_b { Text: {text: \"b {b[Icon].v}\"} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t ia = ecs_lookup(world, "outer.inner_a");
    ecs_entity_t ib = ecs_lookup(world, "outer.deep.inner_b");
    test_assert(ia != 0);
    test_assert(ib != 0);
    test_str(*(char**)ecs_get_id(world, ia, text), "a 10");
    test_str(*(char**)ecs_get_id(world, ib, text), "b 11");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    test_str(*(char**)ecs_get_id(world, ia, text), "a 20");
    test_str(*(char**)ecs_get_id(world, ib, text), "b 11");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){21});
    test_str(*(char**)ecs_get_id(world, ib, text), "b 21");
    test_str(*(char**)ecs_get_id(world, ia, text), "a 20");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){30});
    test_str(*(char**)ecs_get_id(world, ia, text), "a 30");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){31});
    test_str(*(char**)ecs_get_id(world, ib, text), "b 31");

    ecs_fini(world);
}

void Reactivity_dyn_ref_var_retargeting(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const it = source[Items].items[0]"
            LINE "row { Text: {text: \"icon {it[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "icon 10");

    int32_t child_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        child_count += it.count;
    }

    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it1, it0}, 2});
    test_str(*(char**)ecs_get_id(world, row, text), "icon 11");

    int32_t count_1 = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        count_1 += it.count;
    }
    test_int(count_1, child_count);

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){99});
    test_str(*(char**)ecs_get_id(world, row, text), "icon 99");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){55});
    test_str(*(char**)ecs_get_id(world, row, text), "icon 99");

    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});
    test_str(*(char**)ecs_get_id(world, row, text), "icon 55");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){66});
    test_str(*(char**)ecs_get_id(world, row, text), "icon 66");

    count_1 = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        count_1 += it.count;
    }
    test_int(count_1, child_count);

    ecs_fini(world);
}

void Reactivity_dyn_ref_in_if_condition_flips_both_ways(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){0});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const it = source[Items].items[0]"
            LINE "if it[Icon].v > 0 {"
            LINE "  row { Text: {text: \"on\"} }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_lookup(world, "row") == 0);

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){5});
    test_assert(ecs_lookup(world, "row") != 0);

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){0});
    test_assert(ecs_lookup(world, "row") == 0);

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){7});
    test_assert(ecs_lookup(world, "row") != 0);

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){0});
    test_assert(ecs_lookup(world, "row") == 0);

    ecs_fini(world);
}

void Reactivity_dyn_ref_guarded_by_static_if(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_entity_t guard = ecs_entity(world, { .name = "guard" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});
    ecs_set_id(world, guard, icon, sizeof(Icon), &(Icon){1});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const it = source[Items].items[0]"
            LINE "if guard[Icon].v > 0 {"
            LINE "  row { Text: {text: \"icon {it[Icon].v}\"} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "icon 10");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "icon 20");

    ecs_set_id(world, guard, icon, sizeof(Icon), &(Icon){0});
    test_assert(ecs_lookup(world, "row") == 0);

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){30});
    test_assert(ecs_lookup(world, "row") == 0);

    ecs_set_id(world, guard, icon, sizeof(Icon), &(Icon){1});
    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "icon 30");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){40});
    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "icon 40");

    ecs_fini(world);
}

void Reactivity_dyn_ref_in_for_rows_are_independent(void) {
    typedef struct {
        ecs_entity_t items[3];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 3},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_entity_t it2 = ecs_entity(world, { .name = "it2" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});
    ecs_set_id(world, it2, icon, sizeof(Icon), &(Icon){12});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1, it2}, 3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for (i, it) in source[Items].items {"
            LINE "    \"r{i}\" { Text: {text: \"icon {it[Icon].v}\"} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r0"), text),
        "icon 10");
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r1"), text),
        "icon 11");
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r2"), text),
        "icon 12");

    int32_t child_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        child_count += it.count;
    }

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){21});
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r0"), text),
        "icon 10");
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r1"), text),
        "icon 21");
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r2"), text),
        "icon 12");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r0"), text),
        "icon 20");

    ecs_set_id(world, it2, icon, sizeof(Icon), &(Icon){22});
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r2"), text),
        "icon 22");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){31});
    test_str(*(char**)ecs_get_id(world, ecs_lookup(world, "list.r1"), text),
        "icon 31");

    int32_t count_1 = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        count_1 += it.count;
    }
    test_int(count_1, child_count);

    ecs_fini(world);
}

void Reactivity_dyn_ref_in_nested_for(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t a0 = ecs_entity(world, { .name = "a0" });
    ecs_entity_t a1 = ecs_entity(world, { .name = "a1" });
    ecs_entity_t b0 = ecs_entity(world, { .name = "b0" });
    ecs_entity_t b1 = ecs_entity(world, { .name = "b1" });
    ecs_set_id(world, a0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, a1, icon, sizeof(Icon), &(Icon){11});
    ecs_set_id(world, b0, icon, sizeof(Icon), &(Icon){20});
    ecs_set_id(world, b1, icon, sizeof(Icon), &(Icon){21});

    ecs_entity_t outer = ecs_entity(world, { .name = "outer_src" });
    ecs_entity_t inner = ecs_entity(world, { .name = "inner_src" });
    ecs_set_id(world, outer, items, sizeof(Items), &(Items){{a0, a1}, 2});
    ecs_set_id(world, inner, items, sizeof(Items), &(Items){{b0, b1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for (i, oi) in outer_src[Items].items {"
            LINE "    \"o{i}\" {"
            LINE "      for (j, ii) in inner_src[Items].items {"
            LINE "        \"c{j}\" { Text: {text:"
            LINE "          \"{oi[Icon].v}-{ii[Icon].v}\"} }"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c0"), text), "10-20");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c1"), text), "10-21");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o1.c0"), text), "11-20");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o1.c1"), text), "11-21");

    int32_t child_count = 0;
    ecs_iter_t it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        child_count += it.count;
    }

    ecs_set_id(world, a1, icon, sizeof(Icon), &(Icon){31});
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o1.c0"), text), "31-20");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c0"), text), "10-20");

    ecs_set_id(world, b1, icon, sizeof(Icon), &(Icon){41});
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c1"), text), "10-41");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o1.c1"), text), "31-41");

    ecs_set_id(world, a0, icon, sizeof(Icon), &(Icon){50});
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c0"), text), "50-20");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c1"), text), "50-41");

    ecs_set_id(world, b0, icon, sizeof(Icon), &(Icon){60});
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o0.c0"), text), "50-60");
    test_str(*(char**)ecs_get_id(world,
        ecs_lookup(world, "list.o1.c0"), text), "31-60");

    int32_t count_1 = 0;
    it = ecs_children(world, script);
    while (ecs_children_next(&it)) {
        count_1 += it.count;
    }
    test_int(count_1, child_count);

    ecs_fini(world);
}

void Reactivity_dyn_ref_in_template_instance_and_script(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });
    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){10});
    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){11});

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Card {"
            LINE "  prop target: entity = 0"
            LINE "  label { Text: {text: \"t {$target[Icon].v}\"} }"
            LINE "}"
            LINE "const a = source[Items].items[0]"
            LINE "card { Card: {target: it1} }"
            LINE "plain { Text: {text: \"p {a[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t label = ecs_lookup(world, "card.label");
    ecs_entity_t plain = ecs_lookup(world, "plain");
    test_assert(label != 0);
    test_assert(plain != 0);
    test_str(*(char**)ecs_get_id(world, label, text), "t 11");
    test_str(*(char**)ecs_get_id(world, plain, text), "p 10");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){20});
    test_str(*(char**)ecs_get_id(world, plain, text), "p 20");
    label = ecs_lookup(world, "card.label");
    test_assert(label != 0);
    test_str(*(char**)ecs_get_id(world, label, text), "t 11");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){21});
    label = ecs_lookup(world, "card.label");
    test_assert(label != 0);
    test_str(*(char**)ecs_get_id(world, label, text), "t 21");
    plain = ecs_lookup(world, "plain");
    test_str(*(char**)ecs_get_id(world, plain, text), "p 20");

    ecs_set_id(world, it0, icon, sizeof(Icon), &(Icon){30});
    plain = ecs_lookup(world, "plain");
    test_str(*(char**)ecs_get_id(world, plain, text), "p 30");

    ecs_set_id(world, it1, icon, sizeof(Icon), &(Icon){31});
    label = ecs_lookup(world, "card.label");
    test_assert(label != 0);
    test_str(*(char**)ecs_get_id(world, label, text), "t 31");

    ecs_fini(world);
}

void Reactivity_dyn_ref_presence_two_independent_refs(void) {
    typedef struct {
        ecs_entity_t items[2];
        ecs_i32_t count;
    } Items;

    ecs_world_t *world = ecs_init();

    ecs_entity_t items = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Items" }),
        .members = {
            {"items", ecs_id(ecs_entity_t), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t flag = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Flag" }),
        .members = {
            {"value", ecs_id(ecs_bool_t)}
        }
    });

    ECS_TAG(world, Marker);

    ecs_entity_t it0 = ecs_entity(world, { .name = "it0" });
    ecs_entity_t it1 = ecs_entity(world, { .name = "it1" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, items, sizeof(Items),
        &(Items){{it0, it1}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a = source[Items].items[0]"
            LINE "const b = source[Items].items[1]"
            LINE "rowa { Flag: {a?[Marker]} }"
            LINE "rowb { Flag: {b?[Marker]} }"
    });
    test_assert(script != 0);

    ecs_entity_t rowa = ecs_lookup(world, "rowa");
    ecs_entity_t rowb = ecs_lookup(world, "rowb");
    test_assert(rowa != 0);
    test_assert(rowb != 0);
    test_bool(*(const bool*)ecs_get_id(world, rowa, flag), false);
    test_bool(*(const bool*)ecs_get_id(world, rowb, flag), false);

    ecs_add_id(world, it0, Marker);
    test_bool(*(const bool*)ecs_get_id(world, rowa, flag), true);
    test_bool(*(const bool*)ecs_get_id(world, rowb, flag), false);

    ecs_add_id(world, it1, Marker);
    test_bool(*(const bool*)ecs_get_id(world, rowb, flag), true);
    test_bool(*(const bool*)ecs_get_id(world, rowa, flag), true);

    ecs_remove_id(world, it0, Marker);
    test_bool(*(const bool*)ecs_get_id(world, rowa, flag), false);
    test_bool(*(const bool*)ecs_get_id(world, rowb, flag), true);

    ecs_remove_id(world, it1, Marker);
    test_bool(*(const bool*)ecs_get_id(world, rowb, flag), false);

    ecs_add_id(world, it0, Marker);
    test_bool(*(const bool*)ecs_get_id(world, rowa, flag), true);

    ecs_fini(world);
}

void Reactivity_dyn_ref_recovers_after_invalid_entity(void) {
    typedef struct {
        ecs_i32_t v;
    } Icon;

    ecs_world_t *world = ecs_init();

    ecs_entity_t icon = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Icon" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });
    ecs_entity_t holder = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Holder" }),
        .members = {
            {"target", ecs_id(ecs_entity_t)}
        }
    });
    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t tgt = ecs_entity(world, { .name = "tgt" });
    ecs_set_id(world, tgt, icon, sizeof(Icon), &(Icon){7});

    ecs_entity_t h = ecs_entity(world, { .name = "h" });
    ecs_set_id(world, h, holder, sizeof(ecs_entity_t), &tgt);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const t = h[Holder].target"
            LINE "row { Text: {text: \"{t[Icon].v}\"} }"
    });
    test_assert(script != 0);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "7");

    ecs_set_id(world, tgt, icon, sizeof(Icon), &(Icon){8});
    test_str(*(char**)ecs_get_id(world, row, text), "8");

    ecs_log_set_level(-4);
    ecs_set_id(world, h, holder, sizeof(ecs_entity_t), &(ecs_entity_t){0});
    ecs_log_set_level(-1);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error != NULL);

    ecs_set_id(world, h, holder, sizeof(ecs_entity_t), &tgt);

    s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "8");

    ecs_set_id(world, tgt, icon, sizeof(Icon), &(Icon){9});
    row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(*(char**)ecs_get_id(world, row, text), "9");

    ecs_fini(world);
}

void Reactivity_template_prop_change_keeps_for_entities(void) {
    typedef struct {
        ecs_bool_t ok;
        ecs_i32_t count;
    } Props;

    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  prop ok: bool = false"
            LINE "  prop count: i32 = 2"
            LINE "  for i in 0..count {"
            LINE "    \"child_$i\" {}"
            LINE "  }"
            LINE "}"
            LINE "List instance()"
    });
    test_assert(script != 0);

    ecs_entity_t list = ecs_lookup(world, "List");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t old_0 = ecs_lookup(world, "instance.child_0");
    ecs_entity_t old_1 = ecs_lookup(world, "instance.child_1");
    test_assert(list != 0);
    test_assert(instance != 0);
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    const Props *ptr = ecs_get_id(world, instance, list);
    test_assert(ptr != NULL);
    test_bool(ptr->ok, false);
    test_int(ptr->count, 2);

    Props props = *ptr;
    props.ok = true;
    ecs_set_id(world, instance, list, sizeof(Props), &props);

    test_assert(ecs_is_alive(world, old_0));
    test_assert(ecs_is_alive(world, old_1));
    test_uint(ecs_lookup(world, "instance.child_0"), old_0);
    test_uint(ecs_lookup(world, "instance.child_1"), old_1);

    ecs_fini(world);
}

void Reactivity_template_prop_change_keeps_for_entities_in_child_scope(void) {
    typedef struct {
        ecs_bool_t ok;
        ecs_i32_t count;
    } Props;

    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  prop ok: bool = false"
            LINE "  prop count: i32 = 2"
            LINE "  holder {"
            LINE "    for i in 0..count {"
            LINE "      \"child_$i\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "List instance()"
    });
    test_assert(script != 0);

    ecs_entity_t list = ecs_lookup(world, "List");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t holder = ecs_lookup(world, "instance.holder");
    ecs_entity_t old_0 = ecs_lookup(world, "instance.holder.child_0");
    ecs_entity_t old_1 = ecs_lookup(world, "instance.holder.child_1");
    test_assert(list != 0);
    test_assert(instance != 0);
    test_assert(holder != 0);
    test_assert(old_0 != 0);
    test_assert(old_1 != 0);

    const Props *ptr = ecs_get_id(world, instance, list);
    test_assert(ptr != NULL);

    Props props = *ptr;
    props.ok = true;
    ecs_set_id(world, instance, list, sizeof(Props), &props);

    test_assert(ecs_is_alive(world, old_0));
    test_assert(ecs_is_alive(world, old_1));
    test_uint(ecs_lookup(world, "instance.holder.child_0"), old_0);
    test_uint(ecs_lookup(world, "instance.holder.child_1"), old_1);

    ecs_fini(world);
}

void Reactivity_template_for_range_change_keeps_named_and_anonymous(void) {
    typedef struct {
        ecs_bool_t ok;
        ecs_i32_t count;
    } Props;

    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  prop ok: bool = false"
            LINE "  prop count: i32 = 2"
            LINE "  for i in 0..count {"
            LINE "    _ { Position: {i, 0} }"
            LINE "    \"named_$i\" {}"
            LINE "  }"
            LINE "}"
            LINE "List instance()"
    });
    test_assert(script != 0);

    ecs_entity_t list = ecs_lookup(world, "List");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t named_0 = ecs_lookup(world, "instance.named_0");
    ecs_entity_t named_1 = ecs_lookup(world, "instance.named_1");
    test_assert(list != 0);
    test_assert(instance != 0);
    test_assert(named_0 != 0);
    test_assert(named_1 != 0);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { .id = position },
            { .id = ecs_childof(instance) }
        }
    });
    test_assert(q != NULL);

    ecs_entity_t anon = 0;
    int32_t count = 0;
    ecs_iter_t it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (!count) {
                anon = it.entities[i];
            }
            count ++;
        }
    }
    test_int(count, 2);
    test_assert(anon != 0);

    const Props *ptr = ecs_get_id(world, instance, list);
    test_assert(ptr != NULL);

    Props props = *ptr;
    props.count = 3;
    ecs_set_id(world, instance, list, sizeof(Props), &props);

    test_uint(ecs_lookup(world, "instance.named_0"), named_0);
    test_uint(ecs_lookup(world, "instance.named_1"), named_1);
    test_assert(ecs_lookup(world, "instance.named_2") != 0);

    test_assert(ecs_is_alive(world, anon));

    count = 0;
    it = ecs_query_iter(world, q);
    while (ecs_query_next(&it)) {
        count += it.count;
    }
    test_int(count, 3);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Reactivity_for_keyed_template_instance_survives_collection_change(void) {
    typedef struct {
        ecs_i32_t values[4];
        ecs_i32_t count;
    } Ids;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 4},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{10, 20}, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  prop v: i32 = 0"
            LINE "  label { Position: {v, 0} }"
            LINE "}"
            LINE "for i in 0..source[Ids].count {"
            LINE "  const id = source[Ids].values[i]"
            LINE "  Row \"row_{id}\"(v: id)"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t row_10 = ecs_lookup(world, "row_10");
    ecs_entity_t row_20 = ecs_lookup(world, "row_20");
    ecs_entity_t label_10 = ecs_lookup(world, "row_10.label");
    test_assert(row_10 != 0);
    test_assert(row_20 != 0);
    test_assert(label_10 != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{5, 10, 20}, 3});

    test_assert(ecs_is_alive(world, row_10));
    test_assert(ecs_is_alive(world, row_20));
    test_uint(ecs_lookup(world, "row_10"), row_10);
    test_uint(ecs_lookup(world, "row_20"), row_20);
    test_uint(ecs_lookup(world, "row_10.label"), label_10);

    ecs_entity_t row_5 = ecs_lookup(world, "row_5");
    test_assert(row_5 != 0);
    test_assert(row_5 != row_10);
    test_assert(row_5 != row_20);
    test_assert(ecs_lookup(world, "row_5.label") != 0);

    ecs_fini(world);
}

void Reactivity_same_entity_in_two_non_exclusive_scopes(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a: bool = true"
            LINE "const b: bool = true"
            LINE "if a {"
            LINE "  item { Foo }"
            LINE "}"
            LINE "if b {"
            LINE "  item { Bar }"
            LINE "}"
    });

    test_assert(script != 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);
    test_assert(s->error == NULL);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    test_assert(ecs_has(world, item, Foo));
    test_assert(ecs_has(world, item, Bar));

    ecs_fini(world);
}

void Reactivity_partial_component_in_two_non_exclusive_scopes(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const a: bool = true"
            LINE "const b: bool = true"
            LINE "item {"
            LINE "  Position: {1, 2}"
            LINE "}"
            LINE "if a {"
            LINE "  item { Position = {x: 10} }"
            LINE "}"
            LINE "if b {"
            LINE "  item { Position = {y: 20} }"
            LINE "}"
    });

    test_assert(script != 0);

    const EcsScript *s = ecs_get(world, script, EcsScript);
    test_assert(s != NULL);
    test_assert(s->error == NULL);

    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);

    const Position *p = ecs_get_id(world, item, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

static ecs_entity_t reactivity_sys_target = 0;
static ecs_entity_t reactivity_sys_component = 0;
static bool reactivity_sys_done = false;

static void ReactivitySetFromSystem(ecs_iter_t *it) {
    if (reactivity_sys_done) {
        return;
    }
    reactivity_sys_done = true;
    ecs_f32_t *ptr = ecs_ensure_id(it->stage, reactivity_sys_target,
        reactivity_sys_component, sizeof(ecs_f32_t));
    ptr[0] = 30;
    ecs_modified_id(it->stage, reactivity_sys_target,
        reactivity_sys_component);
}

static void ReactivityModifiedOnWorldFromSystem(ecs_iter_t *it) {
    if (reactivity_sys_done) {
        return;
    }
    reactivity_sys_done = true;
    ecs_f32_t *ptr = ecs_get_mut_id(it->world, reactivity_sys_target,
        reactivity_sys_component);
    ptr[0] = 30;
    ecs_modified_id(it->world, reactivity_sys_target,
        reactivity_sys_component);
}

static void ReactivitySetValueFromSystem(ecs_iter_t *it) {
    if (reactivity_sys_done) {
        return;
    }
    reactivity_sys_done = true;
    ecs_f32_t value = 30;
    ecs_set_id(it->stage, reactivity_sys_target, reactivity_sys_component,
        sizeof(ecs_f32_t), &value);
}

void Reactivity_component_ref_set_from_system_reevaluates(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "child { Position: {source[Mass].value, 0} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "child");
    test_assert(child != 0);
    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    reactivity_sys_target = source;
    reactivity_sys_component = mass;
    reactivity_sys_done = false;
    ECS_SYSTEM(world, ReactivitySetFromSystem, EcsOnUpdate, 0);

    ecs_progress(world, 0);
    ecs_progress(world, 0);

    p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reactivity_template_prop_ensure_modified_from_system_reevaluates(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop width: f32 = 10"
            LINE "  child { Position: {width, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);

    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(panel != 0);
    test_assert(instance != 0);
    test_assert(child != 0);

    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    reactivity_sys_target = instance;
    reactivity_sys_component = panel;
    reactivity_sys_done = false;
    ECS_SYSTEM(world, ReactivitySetFromSystem, EcsOnUpdate, 0);

    ecs_progress(world, 0);
    ecs_progress(world, 0);

    const ecs_f32_t *props = ecs_get_id(world, instance, panel);
    test_assert(props != NULL);
    test_int(props[0], 30);

    p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reactivity_template_prop_set_from_system_reevaluates(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  prop width: f32 = 10"
            LINE "  child { Position: {width, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);

    ecs_entity_t panel = ecs_lookup(world, "Panel");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(panel != 0);
    test_assert(instance != 0);
    test_assert(child != 0);

    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    reactivity_sys_target = instance;
    reactivity_sys_component = panel;
    reactivity_sys_done = false;
    ECS_SYSTEM(world, ReactivitySetValueFromSystem, EcsOnUpdate, 0);

    ecs_progress(world, 0);
    ecs_progress(world, 0);

    const ecs_f32_t *props = ecs_get_id(world, instance, panel);
    test_assert(props != NULL);
    test_int(props[0], 30);

    p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reactivity_template_first_stmt_conditional_component_on_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  bulb {"
            LINE "    Position: {10, 20}"
            LINE "    if on {"
            LINE "      Velocity: {30, 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.bulb");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(ecs_owns_id(world, child, position));
    test_assert(!ecs_owns_id(world, child, velocity));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(ecs_owns_id(world, child, position));
        test_assert(ecs_owns_id(world, child, velocity));
        test_assert(!ecs_owns_id(world, instance, velocity));

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(ecs_owns_id(world, child, position));
        test_assert(!ecs_owns_id(world, child, velocity));
    }

    ecs_fini(world);
}

void Reactivity_template_first_stmt_conditional_pair_on_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_id_t pair = ecs_pair(rel, velocity);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  bulb {"
            LINE "    Position: {10, 20}"
            LINE "    if on {"
            LINE "      (Rel, Velocity): {30, 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.bulb");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(ecs_owns_id(world, child, position));
    test_assert(!ecs_owns_id(world, child, pair));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(ecs_owns_id(world, child, pair));
        test_assert(!ecs_owns_id(world, instance, pair));

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(!ecs_owns_id(world, child, pair));
    }

    ecs_fini(world);
}

void Reactivity_template_first_stmt_conditional_tag_on_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  bulb {"
            LINE "    Position: {10, 20}"
            LINE "    if on {"
            LINE "      Foo"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.bulb");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(ecs_owns_id(world, child, position));
    test_assert(!ecs_owns_id(world, child, foo));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(ecs_owns_id(world, child, foo));
        test_assert(!ecs_owns_id(world, instance, foo));

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(!ecs_owns_id(world, child, foo));
    }

    ecs_fini(world);
}

void Reactivity_template_first_stmt_conditional_component_on_root(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  Position: {10, 20}"
            LINE "  if on {"
            LINE "    Velocity: {30, 40}"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(ecs_owns_id(world, instance, position));
    test_assert(!ecs_owns_id(world, instance, velocity));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_owns_id(world, instance, velocity));

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(!ecs_owns_id(world, instance, velocity));
    }

    ecs_fini(world);
}

void Reactivity_template_after_stmt_conditional_component_on_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "before {}"
            LINE "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  bulb {"
            LINE "    Position: {10, 20}"
            LINE "    if on {"
            LINE "      Velocity: {30, 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.bulb");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(ecs_owns_id(world, child, position));
    test_assert(!ecs_owns_id(world, child, velocity));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(ecs_owns_id(world, child, velocity));

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_lookup(world, "instance.bulb") == child);
        test_assert(!ecs_owns_id(world, child, velocity));
    }

    ecs_fini(world);
}

void Reactivity_conditional_component_w_named_initializer_toggles(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "before {}"
            LINE "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  bulb {"
            LINE "    Position: {10, 20}"
            LINE "    if on {"
            LINE "      Velocity: {x: 30, y: 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.bulb");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(ecs_owns_id(world, child, position));
    test_assert(!ecs_owns_id(world, child, velocity));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_owns_id(world, child, velocity));
        const Velocity *vptr = ecs_get_id(world, child, velocity);
        test_assert(vptr != NULL);
        test_flt(vptr->x, 30);
        test_flt(vptr->y, 40);

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(!ecs_owns_id(world, child, velocity));
    }

    ecs_fini(world);
}

void Reactivity_conditional_pair_w_named_initializer_toggles(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_id_t pair = ecs_pair(rel, velocity);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "before {}"
            LINE "template Lamp {"
            LINE "  prop on: bool = false"
            LINE "  bulb {"
            LINE "    if on {"
            LINE "      (Rel, Velocity): {x: 30, y: 40}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Lamp instance()"
    });
    test_assert(script != 0);

    ecs_entity_t lamp = ecs_lookup(world, "Lamp");
    ecs_entity_t instance = ecs_lookup(world, "instance");
    ecs_entity_t child = ecs_lookup(world, "instance.bulb");
    test_assert(lamp != 0);
    test_assert(instance != 0);
    test_assert(child != 0);
    test_assert(!ecs_owns_id(world, child, pair));

    int i;
    for (i = 0; i < 3; i ++) {
        bool on = true;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(ecs_owns_id(world, child, pair));

        on = false;
        ecs_set_id(world, instance, lamp, sizeof(on), &on);
        test_assert(!ecs_owns_id(world, child, pair));
    }

    ecs_fini(world);
}

void Reactivity_conditional_component_w_named_initializer_on_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t velocity = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "e {"
            LINE "  if condition[Mass].value > 0 {"
            LINE "    Velocity: {x: 30, y: 40}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_owns_id(world, e, velocity));

    int i;
    for (i = 0; i < 3; i ++) {
        ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){0});
        test_assert(!ecs_owns_id(world, e, velocity));

        ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});
        test_assert(ecs_owns_id(world, e, velocity));
    }

    ecs_fini(world);
}

void Reactivity_branch_cleanup_deletes_entity_w_child(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t condition = ecs_entity(world, { .name = "condition" });
    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "if condition[Mass].value > 0 {"
            LINE "  parent {"
            LINE "    child {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t parent = ecs_lookup(world, "parent");
    test_assert(parent != 0);
    ecs_entity_t child = ecs_lookup(world, "parent.child");
    test_assert(child != 0);

    ecs_entity_t sparse_child = ecs_new_w_parent(world, parent, "sparse_child");
    test_assert(sparse_child != 0);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){0});

    test_assert(!ecs_is_alive(world, parent));
    test_assert(!ecs_is_alive(world, child));
    test_assert(!ecs_is_alive(world, sparse_child));
    test_uint(ecs_lookup(world, "parent"), 0);

    ecs_set_id(world, condition, mass, sizeof(Mass), &(Mass){1});

    test_assert(ecs_lookup(world, "parent") != 0);

    ecs_fini(world);
}

void Reactivity_sparse_blocks_preserve_ownership(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Mass"}),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t marker = ecs_entity(world, {.name = "Marker"});
    ecs_entity_t hot = ecs_entity(world, {.name = "hot"});
    ecs_entity_t cold = ecs_entity(world, {.name = "cold"});
    ecs_set_id(world, hot, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, cold, mass, sizeof(Mass), &(Mass){10});

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 128; i ++) {
        if (i == 48) {
            ecs_strbuf_appendstr(&buf,
                "if hot[Mass].value > 0 { Active { child {} } }\n");
        }
        if (i == 112) {
            ecs_strbuf_appendstr(&buf,
                "for i in 0..2 { \"loop_$i\" { Mass: {cold[Mass].value} } }\n");
        }
        ecs_strbuf_append(&buf,
            "e%d { Mass: {cold[Mass].value}; entity: {new { Marker }} }\n", i);
    }
    char *code = ecs_strbuf_get(&buf);
    test_assert(ecs_script(world, {.code = code, .ir = ir_enabled}) != 0);
    ecs_os_free(code);

    ecs_entity_t entities[128], created[128], loops[2];
    for (int i = 0; i < 128; i ++) {
        char name[32];
        snprintf(name, sizeof(name), "e%d", i);
        entities[i] = ecs_lookup(world, name);
        test_assert(entities[i] != 0);
        const ecs_entity_t *value = ecs_get(world, entities[i], ecs_entity_t);
        test_assert(value != NULL);
        created[i] = *value;
        ecs_set_id(world, entities[i], mass, sizeof(Mass), &(Mass){99});
    }
    loops[0] = ecs_lookup(world, "loop_0");
    loops[1] = ecs_lookup(world, "loop_1");
    test_assert(loops[0] != 0);
    test_assert(loops[1] != 0);

    for (int pass = 0; pass < 4; pass ++) {
        ecs_entity_t active = ecs_lookup(world, "Active");
        ecs_entity_t child = ecs_lookup(world, "Active.child");
        ecs_set_id(world, hot, mass, sizeof(Mass), &(Mass){pass % 2});
        if (pass % 2) {
            test_assert(ecs_lookup(world, "Active.child") != 0);
        } else {
            test_assert(!ecs_is_alive(world, active));
            test_assert(!ecs_is_alive(world, child));
            test_uint(ecs_lookup(world, "Active"), 0);
        }
        for (int i = 0; i < 128; i ++) {
            test_assert(ecs_is_alive(world, entities[i]));
            test_assert(ecs_has_id(world, created[i], marker));
            const ecs_entity_t *value = ecs_get(world, entities[i], ecs_entity_t);
            test_assert(value != NULL);
            test_uint(*value, created[i]);
            const Mass *m = ecs_get_id(world, entities[i], mass);
            test_assert(m != NULL);
            test_int(m->value, 99);
        }
        test_uint(ecs_lookup(world, "loop_0"), loops[0]);
        test_uint(ecs_lookup(world, "loop_1"), loops[1]);
    }
    ecs_fini(world);
}

void Reactivity_sparse_blocks_restore_cached_constants(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Mass"}),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t hot = ecs_entity(world, {.name = "hot"});
    ecs_entity_t cold = ecs_entity(world, {.name = "cold"});
    ecs_set_id(world, hot, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, cold, mass, sizeof(Mass), &(Mass){10});

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 96; i ++) {
        if (i == 40) {
            ecs_strbuf_appendstr(&buf, "const value = hot[Mass].value * 2\n");
        }
        ecs_strbuf_append(&buf, "e%d { Mass: {cold[Mass].value} }\n", i);
    }
    ecs_strbuf_appendstr(&buf, "result { Mass: {value + cold[Mass].value} }\n");
    char *code = ecs_strbuf_get(&buf);
    test_assert(ecs_script(world, {.code = code, .ir = ir_enabled}) != 0);
    ecs_os_free(code);
    ecs_entity_t result = ecs_lookup(world, "result");
    test_assert(result != 0);

    for (int i = 1; i <= 4; i ++) {
        ecs_set_id(world, cold, mass, sizeof(Mass), &(Mass){i * 10});
        const Mass *m = ecs_get_id(world, result, mass);
        test_assert(m != NULL);
        test_int(m->value, i * 10 + i * 2);
        ecs_set_id(world, hot, mass, sizeof(Mass), &(Mass){i + 1});
        m = ecs_get_id(world, result, mass);
        test_assert(m != NULL);
        test_int(m->value, i * 10 + (i + 1) * 2);
    }
    ecs_fini(world);
}

static void reactivity_const_on_set(ecs_iter_t *it) {
    int32_t *count = it->ctx;
    *count += it->count;
}

void Reactivity_computed_const_skips_unchanged(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Mass"}),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ecs_id(Position)}},
        .events = {EcsOnSet},
        .callback = reactivity_const_on_set,
        .ctx = &count
    });
    ecs_entity_t source = ecs_entity(world, {.name = "source"});
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.1});

    const char *code =
    HEAD "const x: bool = source[Mass].value < 0.5"
    LINE "const lit = x * 2"
    LINE "@brief Computed output"
    LINE "output { Position: {lit, 1} }";
    ecs_entity_t script = ecs_script(world, {.ir = ir_enabled, .code = code});
    test_assert(script != 0);
    const EcsScript *sc = ecs_get(world, script, EcsScript);
    test_assert(sc != NULL);
    test_assert(sc->error == NULL);
    ecs_entity_t output = ecs_lookup(world, "output");
    test_assert(output != 0);
    test_int(count, 1);
    test_flt(ecs_get(world, output, Position)->x, 2);

    for (int32_t i = 2; i <= 4; i ++) {
        ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){i * 0.1f});
        test_int(count, 1);
    }
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.6});
    test_int(count, 2);
    test_flt(ecs_get(world, output, Position)->x, 0);
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.7});
    test_int(count, 2);
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.1});
    test_int(count, 3);
    test_flt(ecs_get(world, output, Position)->x, 2);
    test_uint(ecs_lookup(world, "output"), output);
    test_str(ecs_doc_get_brief(world, output), "Computed output");
    ecs_fini(world);
}

void Reactivity_computed_const_capture_skips_unchanged(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Mass"}),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ecs_id(Position)}},
        .events = {EcsOnSet},
        .callback = reactivity_const_on_set,
        .ctx = &count
    });
    ecs_entity_t source = ecs_entity(world, {.name = "source"});
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.1});

    const char *code =
    HEAD "const x: bool = source[Mass].value < 0.5"
    LINE "template Panel {"
    LINE "  const lit = x * 2"
    LINE "  child { Position: {lit, 1} }"
    LINE "}"
    LINE "Panel output()";
    ecs_entity_t script = ecs_script(world, {.ir = ir_enabled, .code = code});
    test_assert(script != 0);
    const EcsScript *sc = ecs_get(world, script, EcsScript);
    test_assert(sc != NULL);
    test_assert(sc->error == NULL);
    ecs_entity_t output = ecs_lookup(world, "output.child");
    test_assert(output != 0);
    test_int(count, 1);
    test_flt(ecs_get(world, output, Position)->x, 2);

    for (int32_t i = 2; i <= 4; i ++) {
        ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){i * 0.1f});
        test_int(count, 1);
    }
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.6});
    test_int(count, 2);
    test_flt(ecs_get(world, output, Position)->x, 0);
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.7});
    test_int(count, 2);
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.1});
    test_int(count, 3);
    test_flt(ecs_get(world, output, Position)->x, 2);
    test_uint(ecs_lookup(world, "output.child"), output);
    ecs_fini(world);
}

void Reactivity_computed_const_cache_restored_and_reset(void) {
    ecs_world_t *world = ecs_init();
    ECS_COMPONENT(world, Position);
    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Mass"}),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t source = ecs_entity(world, {.name = "source"});
    ecs_entity_t other = ecs_entity(world, {.name = "other"});
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.1});
    ecs_set_id(world, other, mass, sizeof(Mass), &(Mass){10});
    ecs_entity_t script = ecs_script(world, {.ir = ir_enabled, .code =
        HEAD "const x: bool = source[Mass].value < 0.5"
        LINE "output { Position: {x * 2, other[Mass].value} }"
    });
    test_assert(script != 0);
    ecs_entity_t output = ecs_lookup(world, "output");
    test_assert(output != 0);
    ecs_set_id(world, other, mass, sizeof(Mass), &(Mass){20});
    const Position *p = ecs_get(world, output, Position);
    test_assert(p != NULL);
    test_flt(p->x, 2);
    test_flt(p->y, 20);

    test_int(ecs_script_update(world, script, 0,
        HEAD "const x: bool = source[Mass].value > 0.5"
        LINE "output { Position: {x * 2, other[Mass].value} }"), 0);
    output = ecs_lookup(world, "output");
    ecs_set_id(world, other, mass, sizeof(Mass), &(Mass){30});
    p = ecs_get(world, output, Position);
    test_assert(p != NULL);
    test_flt(p->x, 0);
    test_flt(p->y, 30);
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){0.6});
    p = ecs_get(world, output, Position);
    test_assert(p != NULL);
    test_flt(p->x, 2);
    test_flt(p->y, 30);
    ecs_fini(world);
}

void Reactivity_count_vector_is_reactive(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, type);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code =
            HEAD "const values = source[Values]"
            LINE "const count = values.count()"
            LINE "item { i32: {count} }"
            LINE "if count > 0 { nonempty {} }"
            LINE "for i in 0..count { \"element_{i}\" {} }"
    });
    test_assert(script != 0);

    int32_t counts[] = {0, 3, 1, 0, 2};
    for (int32_t i = 0; i < 5; i ++) {
        ecs_vec_t *values = ecs_get_mut_id(world, source, type);
        ecs_vec_set_count_t(NULL, values, int32_t, counts[i]);
        ecs_modified_id(world, source, type);

        ecs_entity_t item = ecs_lookup(world, "item");
        test_assert(item != 0);
        const int32_t *count = ecs_get(world, item, ecs_i32_t);
        test_assert(count != NULL);
        test_int(*count, counts[i]);
        test_bool(ecs_lookup(world, "nonempty") != 0, counts[i] != 0);
        test_bool(ecs_lookup(world, "element_0") != 0, counts[i] > 0);
        test_bool(ecs_lookup(world, "element_1") != 0, counts[i] > 1);
        test_bool(ecs_lookup(world, "element_2") != 0, counts[i] > 2);
    }

    ecs_fini(world);
}

void Reactivity_count_map_is_reactive(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .key_type = ecs_id(ecs_i64_t), .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, type);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code = HEAD "item { i32: {source[Values].count()} }"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    const int32_t *count = ecs_get(world, item, ecs_i32_t);
    test_assert(count != NULL);
    test_int(*count, 0);

    for (int32_t i = 1; i <= 3; i ++) {
        ecs_map_t *values = ecs_get_mut_id(world, source, type);
        ecs_map_init_if(values, NULL);
        ecs_map_ensure(values, i);
        ecs_modified_id(world, source, type);
        count = ecs_get(world, item, ecs_i32_t);
        test_assert(count != NULL);
        test_int(*count, i);
    }

    ecs_map_t *values = ecs_get_mut_id(world, source, type);
    ecs_map_clear(values);
    ecs_modified_id(world, source, type);
    count = ecs_get(world, item, ecs_i32_t);
    test_assert(count != NULL);
    test_int(*count, 0);

    ecs_fini(world);
}

void Reactivity_count_template_prop_is_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code =
            HEAD "template Dropdown {"
            LINE "  prop labels = [\"Apple\", \"Banana\", \"Pear\"]"
            LINE "  const count = labels.count()"
            LINE "  i32: {count}"
            LINE "  for i in 0..count { \"option_{i}\" {} }"
            LINE "}"
            LINE "Dropdown dropdown()"
    });
    test_assert(script != 0);
    ecs_entity_t dropdown = ecs_lookup(world, "dropdown");
    ecs_entity_t type = ecs_lookup(world, "Dropdown");
    test_assert(dropdown != 0);
    test_assert(type != 0);
    const int32_t *count = ecs_get(world, dropdown, ecs_i32_t);
    test_assert(count != NULL);
    test_int(*count, 3);
    test_assert(ecs_lookup(world, "dropdown.option_2") != 0);

    ecs_vec_t labels = {0};
    ecs_vec_init_t(NULL, &labels, char*, 0);
    ecs_set_id(world, dropdown, type, sizeof(labels), &labels);
    count = ecs_get(world, dropdown, ecs_i32_t);
    test_assert(count != NULL);
    test_int(*count, 0);
    test_assert(ecs_lookup(world, "dropdown.option_0") == 0);
    test_assert(ecs_lookup(world, "dropdown.option_2") == 0);

    ecs_vec_set_count_t(NULL, &labels, char*, 2);
    char **elems = ecs_vec_first(&labels);
    elems[0] = "Orange";
    elems[1] = "Lemon";
    ecs_set_id(world, dropdown, type, sizeof(labels), &labels);
    ecs_vec_fini_t(NULL, &labels, char*);
    count = ecs_get(world, dropdown, ecs_i32_t);
    test_assert(count != NULL);
    test_int(*count, 2);
    test_assert(ecs_lookup(world, "dropdown.option_0") != 0);
    test_assert(ecs_lookup(world, "dropdown.option_1") != 0);
    test_assert(ecs_lookup(world, "dropdown.option_2") == 0);

    ecs_fini(world);
}

void Reactivity_count_array_is_reactive(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_entity(world, { .name = "Values" });
    ecs_array(world, {
        .entity = type, .type = ecs_id(ecs_i32_t), .count = 3
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    int32_t values[3] = {10, 20, 30};
    ecs_set_id(world, source, type, sizeof(values), values);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code =
        HEAD "const values = source[Values]"
        LINE "item { i32: {values[values.count() - 1]} }"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    const int32_t *value = ecs_get(world, item, ecs_i32_t);
    test_assert(value != NULL);
    test_int(*value, 30);

    values[2] = 60;
    ecs_set_id(world, source, type, sizeof(values), values);
    value = ecs_get(world, item, ecs_i32_t);
    test_assert(value != NULL);
    test_int(*value, 60);

    ecs_fini(world);
}

void Reactivity_count_inline_array_is_reactive(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_entity(world, { .name = "Values" });
    ecs_struct(world, {
        .entity = type,
        .members = {{"values", ecs_id(ecs_i32_t), .count = 3}}
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    int32_t values[3] = {10, 20, 30};
    ecs_set_id(world, source, type, sizeof(values), values);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code =
        HEAD "const values = source[Values].values"
        LINE "item { i32: {values[values.count() - 1]} }"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    const int32_t *value = ecs_get(world, item, ecs_i32_t);
    test_assert(value != NULL);
    test_int(*value, 30);

    values[2] = 60;
    ecs_set_id(world, source, type, sizeof(values), values);
    value = ecs_get(world, item, ecs_i32_t);
    test_assert(value != NULL);
    test_int(*value, 60);

    ecs_fini(world);
}

void Reactivity_count_range_is_reactive(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set(world, source, ecs_i32_t, {0});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .code = HEAD "item { i32: {[0..source[i32]].count()} }"
    });
    test_assert(script != 0);
    ecs_entity_t item = ecs_lookup(world, "item");
    test_assert(item != 0);
    int32_t counts[] = {0, 3, 1, 0};
    for (int32_t i = 0; i < 4; i ++) {
        ecs_set(world, source, ecs_i32_t, {counts[i]});
        const int32_t *count = ecs_get(world, item, ecs_i32_t);
        test_assert(count != NULL);
        test_int(*count, counts[i]);
    }

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_children_w_string_prefix_collision(void) {
    ecs_world_t *world = ecs_init();
    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, {
        .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "using flecs.meta\n"
            "struct Position(x: f32, y: f32)\n"
            "template Panel {\n"
            "  prop name: string = \"top_0\"\n"
            "  \"post_{name}\" { Position: {1, 2} }\n"
            "  for i in 0..1 {\n"
            "    \"post_top_{i}\" { Position: {3, 4} }\n"
            "  }\n"
            "}\n"
            "Panel e()\n"
    });
    test_assert(script != 0);
    const EcsScript *data = ecs_get(world, script, EcsScript);
    test_assert(data != NULL);
    test_assert(data->error != NULL);
    test_assert(strstr(data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_children_w_string_suffix_collision(void) {
    ecs_world_t *world = ecs_init();
    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, {
        .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "using flecs.meta\n"
            "struct Position(x: f32, y: f32)\n"
            "template Panel {\n"
            "  prop name: string = \"0_top\"\n"
            "  \"post_{name}\" { Position: {1, 2} }\n"
            "  for i in 0..1 {\n"
            "    \"post_{i}_top\" { Position: {3, 4} }\n"
            "  }\n"
            "}\n"
            "Panel e()\n"
    });
    test_assert(script != 0);
    const EcsScript *data = ecs_get(world, script, EcsScript);
    test_assert(data != NULL);
    test_assert(data->error != NULL);
    test_assert(strstr(data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_children_w_string_middle_collision(void) {
    ecs_world_t *world = ecs_init();
    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, {
        .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "using flecs.meta\n"
            "struct Position(x: f32, y: f32)\n"
            "template Panel {\n"
            "  prop name: string = \"0_m_0\"\n"
            "  \"post_{name}\" { Position: {1, 2} }\n"
            "  for i in 0..1 {\n"
            "    \"post_{i}_m_{i}\" { Position: {3, 4} }\n"
            "  }\n"
            "}\n"
            "Panel e()\n"
    });
    test_assert(script != 0);
    const EcsScript *data = ecs_get(world, script, EcsScript);
    test_assert(data != NULL);
    test_assert(data->error != NULL);
    test_assert(strstr(data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_children_w_numeric_boundary_collision(void) {
    ecs_world_t *world = ecs_init();
    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, {
        .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "using flecs.meta\n"
            "struct Position(x: f32, y: f32)\n"
            "template Panel {\n"
            "  prop index: i32 = 1\n"
            "  \"post_{index}0\" { Position: {1, 2} }\n"
            "  for i in 0..1 {\n"
            "    \"post_1{i}\" { Position: {3, 4} }\n"
            "  }\n"
            "}\n"
            "Panel e()\n"
    });
    test_assert(script != 0);
    const EcsScript *data = ecs_get(world, script, EcsScript);
    test_assert(data != NULL);
    test_assert(data->error != NULL);
    test_assert(strstr(data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_children_w_formatted_integer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, {
        .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "for i in 0..2 {"
            LINE "  \"post_{i:02}\" { Position: {1, 2} }"
            LINE "  \"post_top_{i:02}\" { Position: {3, 4} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *data = ecs_get(world, script, EcsScript);
    test_assert(data != NULL);
    test_assert(data->error == NULL);
    test_assert(ecs_lookup(world, "post_00") != 0);
    test_assert(ecs_lookup(world, "post_01") != 0);
    test_assert(ecs_lookup(world, "post_top_00") != 0);
    test_assert(ecs_lookup(world, "post_top_01") != 0);

    ecs_fini(world);
}

void Reactivity_component_in_interpolated_children_w_fill_collision(void) {
    ecs_world_t *world = ecs_init();
    ecs_log_set_level(-4);

    ecs_entity_t script = ecs_script(world, {
        .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "for i in 0..1 {"
            LINE "  \"post_{i:a>3}\" { Position: {1, 2} }"
            LINE "  \"post_aa{i}\" { Position: {3, 4} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *data = ecs_get(world, script, EcsScript);
    test_assert(data != NULL);
    test_assert(data->error != NULL);
    test_assert(strstr(data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_switch_keeps_child_of_same_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Ta {}"
            LINE "Tb {}"
            LINE "template A {"
            LINE "  child { Ta }"
            LINE "}"
            LINE "template B {"
            LINE "  child { Tb }"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  A x()"
            LINE "} else {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    ecs_entity_t child = ecs_lookup(world, "x.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, tb));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x") == x);
    test_assert(ecs_has_id(world, x, a));
    test_assert(!ecs_has_id(world, x, b));
    child = ecs_lookup(world, "x.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, ta));
    test_assert(!ecs_has_id(world, child, tb));

    ecs_fini(world);
}

void Reactivity_template_switch_in_for_keeps_child_of_same_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Ta {}"
            LINE "Tb {}"
            LINE "template A {"
            LINE "  child { Ta }"
            LINE "}"
            LINE "template B {"
            LINE "  child { Tb }"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "for i in 0..2 {"
            LINE "  if cfg.flag {"
            LINE "    A \"x_{i}\"()"
            LINE "  } else {"
            LINE "    B \"x_{i}\"()"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x_0");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    ecs_entity_t child = ecs_lookup(world, "x_0.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, tb));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x_0") == x);
    test_assert(ecs_has_id(world, x, a));
    test_assert(!ecs_has_id(world, x, b));
    child = ecs_lookup(world, "x_0.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, ta));
    test_assert(!ecs_has_id(world, child, tb));

    ecs_entity_t x1 = ecs_lookup(world, "x_1");
    test_assert(x1 != 0);
    test_assert(ecs_has_id(world, x1, a));
    child = ecs_lookup(world, "x_1.child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, ta));
    test_assert(!ecs_has_id(world, child, tb));

    ecs_fini(world);
}

void Reactivity_template_switch_keeps_tag_both_templates_add(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Shared {}"
            LINE "Ta {}"
            LINE "Tb {}"
            LINE "template A {"
            LINE "  Shared"
            LINE "  Ta"
            LINE "}"
            LINE "template B {"
            LINE "  Shared"
            LINE "  Tb"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  A x()"
            LINE "} else {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t shared = ecs_lookup(world, "Shared");
    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    test_assert(ecs_has_id(world, x, shared));
    test_assert(ecs_has_id(world, x, tb));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x") == x);
    test_assert(ecs_has_id(world, x, a));
    test_assert(!ecs_has_id(world, x, b));
    test_assert(ecs_has_id(world, x, ta));
    test_assert(!ecs_has_id(world, x, tb));
    test_assert(ecs_has_id(world, x, shared));

    ecs_fini(world);
}

void Reactivity_template_this_has_ref_add_tag_reinstantiates(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Hovered {}"
            LINE "Hot {}"
            LINE "Cold {}"
            LINE "template A {"
            LINE "  if this?[Hovered] {"
            LINE "    Hot"
            LINE "  } else {"
            LINE "    Cold"
            LINE "  }"
            LINE "}"
            LINE "A x()"
    });
    test_assert(script != 0);

    ecs_entity_t hovered = ecs_lookup(world, "Hovered");
    ecs_entity_t hot = ecs_lookup(world, "Hot");
    ecs_entity_t cold = ecs_lookup(world, "Cold");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, cold));
    test_assert(!ecs_has_id(world, x, hot));

    ecs_add_id(world, x, hovered);
    test_assert(ecs_has_id(world, x, hot));
    test_assert(!ecs_has_id(world, x, cold));

    ecs_remove_id(world, x, hovered);
    test_assert(ecs_has_id(world, x, cold));
    test_assert(!ecs_has_id(world, x, hot));

    ecs_fini(world);
}

void Reactivity_template_switch_keeps_child_created_in_for_of_new_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Ta {}"
            LINE "Tb {}"
            LINE "template A {"
            LINE "  for i in 0..1 {"
            LINE "    \"child_{i}\" { Ta }"
            LINE "  }"
            LINE "}"
            LINE "template B {"
            LINE "  child_0 { Tb }"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  A x()"
            LINE "} else {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    ecs_entity_t child = ecs_lookup(world, "x.child_0");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, tb));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x") == x);
    test_assert(ecs_has_id(world, x, a));
    test_assert(!ecs_has_id(world, x, b));
    child = ecs_lookup(world, "x.child_0");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, ta));
    test_assert(!ecs_has_id(world, child, tb));

    ecs_fini(world);
}

void Reactivity_template_switch_keeps_child_created_in_for_of_old_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Ta {}"
            LINE "Tb {}"
            LINE "template A {"
            LINE "  child_0 { Ta }"
            LINE "}"
            LINE "template B {"
            LINE "  for i in 0..1 {"
            LINE "    \"child_{i}\" { Tb }"
            LINE "  }"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  A x()"
            LINE "} else {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    ecs_entity_t child = ecs_lookup(world, "x.child_0");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, tb));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x") == x);
    test_assert(ecs_has_id(world, x, a));
    test_assert(!ecs_has_id(world, x, b));
    child = ecs_lookup(world, "x.child_0");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, ta));
    test_assert(!ecs_has_id(world, child, tb));

    ecs_fini(world);
}

void Reactivity_template_switch_keeps_shared_base_template_state(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Shared {}"
            LINE "Ta {}"
            LINE "Tb {}"
            LINE "template Base {"
            LINE "  Shared"
            LINE "  base_child { Shared }"
            LINE "}"
            LINE "template A : Base {"
            LINE "  Ta"
            LINE "}"
            LINE "template B : Base {"
            LINE "  Tb"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  A x()"
            LINE "} else {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t shared = ecs_lookup(world, "Shared");
    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    test_assert(ecs_has_id(world, x, shared));
    test_assert(ecs_has_id(world, x, tb));
    ecs_entity_t child = ecs_lookup(world, "x.base_child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, shared));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x") == x);
    test_assert(ecs_has_id(world, x, a));
    test_assert(!ecs_has_id(world, x, b));
    test_assert(ecs_has_id(world, x, ta));
    test_assert(!ecs_has_id(world, x, tb));
    test_assert(ecs_has_id(world, x, shared));
    child = ecs_lookup(world, "x.base_child");
    test_assert(child != 0);
    test_assert(ecs_has_id(world, child, shared));

    ecs_fini(world);
}

void Reactivity_template_switch_keeps_tag_added_by_script(void) {
    test_quarantine("23 Sep 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Shared {}"
            LINE "template B {"
            LINE "  Shared"
            LINE "}"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  x { Shared }"
            LINE "} else {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t shared = ecs_lookup(world, "Shared");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, b));
    test_assert(ecs_has_id(world, x, shared));

    flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x") == x);
    test_assert(!ecs_has_id(world, x, b));
    test_assert(ecs_has_id(world, x, shared));

    ecs_fini(world);
}

void Reactivity_fini_w_instance_of_derived_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_add_id(world, parent, EcsModule);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main", .parent = parent }),
        .code =
            HEAD "module templates"
            LINE "Ta {}"
            LINE "Tb {}"
            LINE "template Base {"
            LINE "  prop flag = true"
            LINE "  if flag {"
            LINE "    Ta"
            LINE "  }"
            LINE "}"
            LINE "template A : Base {"
            LINE "  Tb"
            LINE "}"
            LINE "A x()"
    });
    test_assert(script != 0);

    ecs_entity_t ta = ecs_lookup(world, "templates.Ta");
    ecs_entity_t tb = ecs_lookup(world, "templates.Tb");
    ecs_entity_t x = ecs_lookup(world, "templates.x");
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, ta));
    test_assert(ecs_has_id(world, x, tb));

    ecs_entity_t a = ecs_lookup(world, "templates.A");
    test_assert(a != 0);
    ecs_add_id(world, a, ecs_entity(world, { .name = "templates.Tc" }));

    ecs_fini(world);
}

void Reactivity_template_update_reads_own_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Mass) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set(world, src, Mass, {1});

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const k = src[Mass].value"
            LINE "template T {"
            LINE "  Mass: {k}"
            LINE "  Position: {this[Mass].value, 0}"
            LINE "}"
            LINE "e { T: {} }"
    });
    test_assert(s != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_int(ecs_get(world, e, Position)->x, 1);

    ecs_set(world, src, Mass, {2});
    test_int(ecs_get(world, e, Mass)->value, 2);
    test_int(ecs_get(world, e, Position)->x, 2);

    test_int(ecs_script_template_update(world, e, t), 0);
    test_int(ecs_get(world, e, Mass)->value, 2);
    test_int(ecs_get(world, e, Position)->x, 2);

    ecs_fini(world);
}

void Reactivity_template_reeval_error_stored_on_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {{"x", ecs_id(ecs_i32_t)}, {"y", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop d: i32 = 1"
            LINE "  child { PositionI: {10 / d, 0} }"
            LINE "}"
            LINE "e { T: {d: 1} }"
    });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_get(world, t, EcsScript)->error == NULL);

    ecs_log_set_level(-4);
    int32_t d = 0;
    ecs_set_id(world, e, t, sizeof(int32_t), &d);
    ecs_log_set_level(-1);

    test_assert(ecs_get(world, s, EcsScript)->error == NULL);
    test_assert(ecs_get(world, t, EcsScript)->error != NULL);

    d = 2;
    ecs_set_id(world, e, t, sizeof(int32_t), &d);

    test_assert(ecs_get(world, s, EcsScript)->error == NULL);
    test_assert(ecs_get(world, t, EcsScript)->error == NULL);

    ecs_fini(world);
}

void Reactivity_template_reeval_error_in_other_script_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {{"x", ecs_id(ecs_i32_t)}, {"y", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  child { PositionI: {10 / (source[PositionI].x - 2), 0} }"
            LINE "}"
            LINE "e { T }"
    });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);

    ecs_log_set_level(-4);
    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "A" }),
        .code =
            HEAD "source { PositionI: {2, 0} }"
            LINE "ok {}"
    });
    ecs_log_set_level(-1);
    test_assert(a != 0);

    test_assert(ecs_get(world, a, EcsScript)->error == NULL);
    test_assert(ecs_lookup(world, "ok") != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);
    test_assert(ecs_get(world, t, EcsScript)->error != NULL);

    ecs_fini(world);
}

void Reactivity_template_first_instantiation_error_from_c(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {{"x", ecs_id(ecs_i32_t)}, {"y", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop d: i32 = 1"
            LINE "  child { PositionI: {10 / d, 0} }"
            LINE "}"
    });
    test_assert(s != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);

    ecs_log_set_level(-4);
    ecs_entity_t e = ecs_new(world);
    int32_t d = 0;
    ecs_set_id(world, e, t, sizeof(int32_t), &d);
    ecs_log_set_level(-1);

    test_assert(ecs_get(world, s, EcsScript)->error == NULL);
    test_assert(ecs_get(world, t, EcsScript)->error != NULL);

    ecs_fini(world);
}

void Reactivity_script_reeval_error_in_other_script_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position_i = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "PositionI" }),
        .members = {{"x", ecs_id(ecs_i32_t)}, {"y", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, position_i,
        sizeof(PositionI), &(PositionI){1, 0});

    ecs_entity_t b = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "B" }),
        .code =
            HEAD "out { PositionI: {10 / (source[PositionI].x - 2), 0} }"
    });
    test_assert(b != 0);
    test_assert(ecs_get(world, b, EcsScript)->error == NULL);

    ecs_log_set_level(-4);
    ecs_entity_t a = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "A" }),
        .code =
            HEAD "source { PositionI: {2, 0} }"
            LINE "ok {}"
    });
    ecs_log_set_level(-1);
    test_assert(a != 0);

    test_assert(ecs_get(world, a, EcsScript)->error == NULL);
    test_assert(ecs_lookup(world, "ok") != 0);
    test_assert(ecs_get(world, b, EcsScript)->error != NULL);

    ecs_fini(world);
}

void Reactivity_if_else_switch_keeps_component_w_fewer_members(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "struct Border(width: f32, radius: f32, extra: f32)"
            LINE "template Toggle {"
            LINE "  prop on: bool = false"
            LINE "  if on {"
            LINE "    Border: {width: 2, radius: 4, extra: 5}"
            LINE "  } else {"
            LINE "    Border: {width: 1}"
            LINE "  }"
            LINE "}"
            LINE "Toggle x()"
    });
    test_assert(script != 0);

    ecs_entity_t border = ecs_lookup(world, "Border");
    ecs_entity_t toggle = ecs_lookup(world, "Toggle");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(border != 0);
    test_assert(toggle != 0);
    test_assert(x != 0);
    test_assert(ecs_has_id(world, x, border));

    bool on = true;
    ecs_set_id(world, x, toggle, sizeof(bool), &on);
    test_assert(ecs_has_id(world, x, border));
    test_flt(((const float*)ecs_get_id(world, x, border))[0], 2);

    on = false;
    ecs_set_id(world, x, toggle, sizeof(bool), &on);
    test_assert(ecs_has_id(world, x, border));
    test_flt(((const float*)ecs_get_id(world, x, border))[0], 1);

    ecs_fini(world);
}

void Reactivity_partial_after_conditional_owner_reapplied(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "struct Border(width: f32, radius: f32, extra: f32)"
            LINE "template Toggle {"
            LINE "  prop on: bool = false"
            LINE "  if on {"
            LINE "    Border: {width: 2, radius: 4, extra: 5}"
            LINE "  }"
            LINE "  Border = {width: 1}"
            LINE "}"
            LINE "Toggle x(on: true)"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t border = ecs_lookup(world, "Border");
    ecs_entity_t toggle = ecs_lookup(world, "Toggle");
    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(border != 0);
    test_assert(toggle != 0);
    test_assert(x != 0);

    const float *b = ecs_get_id(world, x, border);
    test_assert(b != NULL);
    test_flt(b[0], 1);
    test_flt(b[1], 4);
    test_flt(b[2], 5);

    ecs_log_set_level(-4);
    bool on = false;
    ecs_set_id(world, x, toggle, sizeof(bool), &on);
    ecs_log_set_level(-1);
    test_assert(ecs_get(world, toggle, EcsScript)->error != NULL);

    on = true;
    ecs_set_id(world, x, toggle, sizeof(bool), &on);
    test_assert(ecs_get(world, toggle, EcsScript)->error == NULL);
    b = ecs_get_id(world, x, border);
    test_assert(b != NULL);
    test_flt(b[0], 1);
    test_flt(b[1], 4);
    test_flt(b[2], 5);

    ecs_fini(world);
}

void Reactivity_component_in_literal_and_interpolated_named_children_w_disjoint_range(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template M {"
            LINE "  prop n: i32 = 3"
            LINE "  first_ok { Position: {0, 0} }"
            LINE "  \"l_0\" { Position: {0, 0} }"
            LINE "  for j in 1..n {"
            LINE "    \"l_{j}\" { Position: {j, 0} }"
            LINE "  }"
            LINE "}"
            LINE "M m()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t position = ecs_lookup(world, "Position");
    test_assert(position != 0);

    ecs_entity_t l0 = ecs_lookup(world, "m.l_0");
    ecs_entity_t l1 = ecs_lookup(world, "m.l_1");
    ecs_entity_t l2 = ecs_lookup(world, "m.l_2");
    test_assert(l0 != 0);
    test_assert(l1 != 0);
    test_assert(l2 != 0);
    test_assert(ecs_lookup(world, "m.l_3") == 0);

    const float *p = ecs_get_id(world, l0, position);
    test_assert(p != NULL);
    test_flt(p[0], 0);
    p = ecs_get_id(world, l1, position);
    test_assert(p != NULL);
    test_flt(p[0], 1);
    p = ecs_get_id(world, l2, position);
    test_assert(p != NULL);
    test_flt(p[0], 2);

    ecs_fini(world);
}

void Reactivity_component_in_literal_and_interpolated_named_children_w_overlapping_range_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template M {"
            LINE "  prop n: i32 = 3"
            LINE "  \"l_10\" { Position: {0, 0} }"
            LINE "  for j in 1..n {"
            LINE "    \"l_{j}\" { Position: {j, 0} }"
            LINE "  }"
            LINE "}"
            LINE "M m()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_component_in_same_literal_named_children_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template M {"
            LINE "  prop n: i32 = 3"
            LINE "  \"l_0\" { Position: {0, 0} }"
            LINE "  if n > 0 {"
            LINE "    \"l_0\" { Position: {1, 0} }"
            LINE "  }"
            LINE "}"
            LINE "M m()"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_template_component_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "template Panel {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "}"
            LINE "export mut n: i32 = 0"
            LINE "parent {"
            LINE "  if n >= 0 {"
            LINE "    Panel p(pad: n) {"
            LINE "      Position: {7, 7}"
            LINE "      \"child_{n}\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_template_component_w_const_prop_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "template Panel {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "}"
            LINE "export mut n: i32 = 0"
            LINE "parent {"
            LINE "  if n >= 0 {"
            LINE "    Panel p(pad: 2) {"
            LINE "      Position: {}"
            LINE "      \"child_{n}\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_template_component_after_template_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "template Panel {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "}"
            LINE "p {"
            LINE "  Panel: {pad: 2}"
            LINE "  Position: {7, 7}"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_template_component_before_template_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "template Panel {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "}"
            LINE "p {"
            LINE "  Position: {7, 7}"
            LINE "  Panel: {pad: 2}"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_base_template_component_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "template Base {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "}"
            LINE "template Panel : Base {"
            LINE "}"
            LINE "Panel p(pad: 2) {"
            LINE "  Position: {7, 7}"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_partial_assigns_template_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "template Panel {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "}"
            LINE "export mut n: i32 = 0"
            LINE "parent {"
            LINE "  if n >= 0 {"
            LINE "    Panel p(pad: 2) {"
            LINE "      Position = {x: 7}"
            LINE "      \"child_{n}\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t position = ecs_lookup(world, "Position");
    ecs_entity_t p = ecs_lookup(world, "parent.p");
    ecs_entity_t n = ecs_lookup(world, "n");
    test_assert(position != 0);
    test_assert(p != 0);
    test_assert(n != 0);

    const float *v = ecs_get_id(world, p, position);
    test_assert(v != NULL);
    test_flt(v[0], 7);
    test_flt(v[1], 2);

    EcsScriptMutVar *nv = ecs_ensure(world, n, EcsScriptMutVar);
    *(int32_t*)nv->value.ptr = 1;
    ecs_modified(world, n, EcsScriptMutVar);

    test_assert(ecs_lookup(world, "parent.p.child_1") != 0);
    v = ecs_get_id(world, p, position);
    test_assert(v != NULL);
    test_flt(v[0], 7);
    test_flt(v[1], 2);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_other_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using flecs.meta"
            LINE "struct Position(x: f32, y: f32)"
            LINE "struct Velocity(x: f32, y: f32)"
            LINE "template Panel {"
            LINE "  prop pad: f32 = 14"
            LINE "  Position: {pad, pad}"
            LINE "  child { Velocity: {1, 1} }"
            LINE "}"
            LINE "Panel p(pad: 2) {"
            LINE "  Velocity: {7, 7}"
            LINE "  child { Position: {3, 3} }"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error == NULL);

    ecs_entity_t position = ecs_lookup(world, "Position");
    ecs_entity_t velocity = ecs_lookup(world, "Velocity");
    ecs_entity_t p = ecs_lookup(world, "p");
    test_assert(p != 0);
    const float *v = ecs_get_id(world, p, position);
    test_assert(v != NULL);
    test_flt(v[0], 2);
    v = ecs_get_id(world, p, velocity);
    test_assert(v != NULL);
    test_flt(v[0], 7);

    ecs_fini(world);
}

void Reactivity_template_instance_scope_assigns_template_component_from_other_script_fails(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    test_assert(ecs_script_run_w_desc(world, "templates",
        HEAD "template Panel {"
        LINE "  prop pad: f32 = 14"
        LINE "  Position: {pad, pad}"
        LINE "}", &ir_desc, NULL) == 0);

    ecs_log_set_level(-4);
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Panel p(pad: 2) {"
            LINE "  Position: {7, 7}"
            LINE "}"
    });
    test_assert(script != 0);
    const EcsScript *script_data = ecs_get(world, script, EcsScript);
    test_assert(script_data != NULL);
    test_assert(script_data->error != NULL);
    test_assert(strstr(script_data->error,
        "component can only be created in one scope or "
        "mutually exclusive scopes") != NULL);

    ecs_fini(world);
}

static int32_t query_set_count = 0;

static void QueryCountSet(ecs_iter_t *it) {
    query_set_count += it->count;
}

static ecs_entity_t query_sys_component = 0;
static int32_t query_sys_new = 0;

static void QueryNewFromSystem(ecs_iter_t *it) {
    int32_t i;
    for (i = 0; i < query_sys_new; i ++) {
        ecs_entity_t e = ecs_new(it->stage);
        ecs_set_id(it->stage, e, query_sys_component, sizeof(Mass),
            &(Mass){(float)(i + 2)});
    }

    query_sys_new = 0;
}

void Reactivity_query_loop_entity_created(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m_a = ecs_lookup(world, "m_a");
    test_assert(m_a != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, b, tag);

    test_uint(ecs_lookup(world, "m_a"), m_a);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_fini(world);
}

void Reactivity_query_loop_component_added(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t other = ecs_entity(world, { .name = "Other" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, a, tag);
    ecs_add_id(world, a, other);
    ecs_add_id(world, b, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag, Other }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_add_id(world, b, other);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_fini(world);
}

void Reactivity_query_loop_component_removed(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t other = ecs_entity(world, { .name = "Other" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, a, tag);
    ecs_add_id(world, a, other);
    ecs_add_id(world, b, tag);
    ecs_add_id(world, b, other);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag, Other }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m_a = ecs_lookup(world, "m_a");
    test_assert(m_a != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_remove_id(world, b, other);

    test_uint(ecs_lookup(world, "m_a"), m_a);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_fini(world);
}

void Reactivity_query_loop_entity_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, a, tag);
    ecs_add_id(world, b, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m_a = ecs_lookup(world, "m_a");
    test_assert(m_a != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_delete(world, b);

    test_uint(ecs_lookup(world, "m_a"), m_a);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_fini(world);
}

void Reactivity_query_loop_value_set(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Mass }"
            LINE "for (e, m) in q {"
            LINE "  \"m_{e.name()}\" { Position: {m.value, 0} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m_a = ecs_lookup(world, "m_a");
    test_assert(m_a != 0);
    const Position *p = ecs_get_id(world, m_a, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){20});

    test_uint(ecs_lookup(world, "m_a"), m_a);
    p = ecs_get_id(world, m_a, position);
    test_assert(p != NULL);
    test_int(p->x, 20);

    ecs_fini(world);
}

void Reactivity_query_loop_childof_child_added(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity(world, { .name = "a", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (flecs.core.ChildOf, parent) }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_add_pair(world, ecs_entity(world, { .name = "b" }), EcsChildOf, parent);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_fini(world);
}

void Reactivity_query_loop_childof_child_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity(world, { .name = "a", .parent = parent });
    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (flecs.core.ChildOf, parent) }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_delete(world, b);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_fini(world);
}

void Reactivity_query_loop_childof_reparent_away(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_entity(world, { .name = "a", .parent = parent });
    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (flecs.core.ChildOf, parent) }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_add_pair(world, b, EcsChildOf, other);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_fini(world);
}

void Reactivity_query_loop_childof_reparent_in(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_entity(world, { .name = "a", .parent = parent });
    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = other });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (flecs.core.ChildOf, parent) }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_add_pair(world, b, EcsChildOf, parent);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_fini(world);
}

void Reactivity_query_loop_childof_nonfragmenting(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_new_w_parent(world, parent, "a");
    ecs_entity_t b = ecs_new_w_parent(world, parent, "b");

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (flecs.core.ChildOf, parent) }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_new_w_parent(world, parent, "c");
    test_assert(ecs_lookup(world, "m_c") != 0);

    ecs_set(world, b, EcsParent, {other});
    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);
    test_assert(ecs_lookup(world, "m_c") != 0);

    ecs_set(world, b, EcsParent, {parent});
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_fini(world);
}

void Reactivity_query_loop_outside_not_rerun(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "outside { Position: {1, 2} }"
            LINE "query q { Tag }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
            LINE "after { Position: {3, 4} }"
    });
    test_assert(script != 0);

    ecs_entity_t outside = ecs_lookup(world, "outside");
    ecs_entity_t after = ecs_lookup(world, "after");
    test_assert(outside != 0);
    test_assert(after != 0);
    ecs_set_id(world, outside, position, sizeof(Position), &(Position){10, 20});
    ecs_set_id(world, after, position, sizeof(Position), &(Position){30, 40});

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, b, tag);
    test_assert(ecs_lookup(world, "m_b") != 0);

    const Position *p = ecs_get_id(world, outside, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    p = ecs_get_id(world, after, position);
    test_assert(p != NULL);
    test_int(p->x, 30);
    test_int(p->y, 40);

    ecs_fini(world);
}

void Reactivity_query_instance_delete_deletes_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t p1 = ecs_entity(world, { .name = "p1" });
    ecs_entity(world, { .name = "a", .parent = p1 });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Children {"
            LINE "  prop target: entity = 0"
            LINE "  query q { (flecs.core.ChildOf, p1) }"
            LINE "  for e in q {"
            LINE "    \"m_{e.name()}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t children = ecs_lookup(world, "Children");
    test_assert(children != 0);

    int32_t observer_count = 0;
    ecs_iter_t it = ecs_each_id(world, EcsObserver);
    observer_count = 0;
    while (ecs_each_next(&it)) {
        observer_count += it.count;
    }

    ecs_entity_t ui = ecs_entity(world, { .name = "ui" });
    ecs_set_id(world, ui, children, sizeof(ecs_entity_t), &p1);
    test_assert(ecs_lookup(world, "ui.m_a") != 0);

    int32_t instance_observer_count = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        instance_observer_count += it.count;
    }
    test_assert(instance_observer_count > observer_count);

    ecs_delete(world, ui);

    int32_t after_count = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        after_count += it.count;
    }
    test_int(after_count, observer_count);

    ecs_fini(world);
}

void Reactivity_query_script_update_deletes_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);

    int32_t observer_count = 0;
    ecs_iter_t it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        observer_count += it.count;
    }

    const char *code =
        HEAD "query q { Tag }"
        LINE "for e in q {"
        LINE "  \"m_{e.name()}\" {}"
        LINE "}";

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    test_assert(script != 0);

    int32_t script_count = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        script_count += it.count;
    }
    test_assert(script_count > observer_count);

    int32_t i;
    for (i = 0; i < 5; i ++) {
        test_int(ecs_script_update(world, script, 0, code), 0);
    }

    int32_t update_count = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        update_count += it.count;
    }
    test_int(update_count, script_count);

    ecs_delete(world, script);

    int32_t after_count = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        after_count += it.count;
    }
    test_int(after_count, observer_count);

    ecs_fini(world);
}

void Reactivity_query_if_first_match(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "if q {"
            LINE "  yes {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "yes") == 0);

    ecs_entity_t a = ecs_new(world);
    ecs_add_id(world, a, tag);

    test_assert(ecs_lookup(world, "yes") != 0);

    ecs_fini(world);
}

void Reactivity_query_if_last_match(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_new(world);
    ecs_add_id(world, a, tag);
    ecs_entity_t b = ecs_new(world);
    ecs_add_id(world, b, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "if q {"
            LINE "  yes {}"
            LINE "} else {"
            LINE "  no {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "yes") != 0);
    test_assert(ecs_lookup(world, "no") == 0);

    ecs_delete(world, a);
    test_assert(ecs_lookup(world, "yes") != 0);
    test_assert(ecs_lookup(world, "no") == 0);

    ecs_remove_id(world, b, tag);
    test_assert(ecs_lookup(world, "yes") == 0);
    test_assert(ecs_lookup(world, "no") != 0);

    ecs_fini(world);
}

void Reactivity_query_if_second_match_no_rerun(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_new(world);
    ecs_add_id(world, a, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "if q {"
            LINE "  yes { Position: {1, 2} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t yes = ecs_lookup(world, "yes");
    test_assert(yes != 0);
    ecs_set_id(world, yes, position, sizeof(Position), &(Position){10, 20});

    ecs_entity_t b = ecs_new(world);
    ecs_add_id(world, b, tag);

    const Position *p = ecs_get_id(world, yes, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_delete(world, b);

    p = ecs_get_id(world, yes, position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Reactivity_query_if_in_template_reactive(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Node {"
            LINE "  query kids { (flecs.core.ChildOf, parent) }"
            LINE "  if kids {"
            LINE "    chevron {}"
            LINE "  }"
            LINE "}"
            LINE "n { Node }"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "n.chevron") == 0);

    ecs_entity_t a = ecs_entity(world, { .name = "a", .parent = parent });
    test_assert(ecs_lookup(world, "n.chevron") != 0);

    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = parent });
    test_assert(ecs_lookup(world, "n.chevron") != 0);

    ecs_delete(world, a);
    test_assert(ecs_lookup(world, "n.chevron") != 0);

    ecs_delete(world, b);
    test_assert(ecs_lookup(world, "n.chevron") == 0);

    ecs_fini(world);
}

void Reactivity_query_loop_named_instance_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m_a = ecs_lookup(world, "m_a");
    test_assert(m_a != 0);

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, b, tag);

    test_uint(ecs_lookup(world, "m_a"), m_a);
    ecs_entity_t m_b = ecs_lookup(world, "m_b");
    test_assert(m_b != 0);

    ecs_entity_t c = ecs_entity(world, { .name = "c" });
    ecs_add_id(world, c, tag);

    test_uint(ecs_lookup(world, "m_a"), m_a);
    test_uint(ecs_lookup(world, "m_b"), m_b);

    ecs_fini(world);
}

void Reactivity_query_loop_rename(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag, (flecs.core.Identifier, flecs.core.Name) }"
            LINE "for (e, n) in q {"
            LINE "  \"m_{n.value}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);

    ecs_set_name(world, a, "b");

    test_assert(ecs_lookup(world, "m_a") == 0);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_fini(world);
}

void Reactivity_query_loop_root_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);
    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = parent });
    ecs_add_id(world, b, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query roots { Tag, !(flecs.core.ChildOf, *) }"
            LINE "for e in roots {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_b") == 0);

    ecs_remove_pair(world, b, EcsChildOf, parent);
    test_assert(ecs_lookup(world, "m_b") != 0);

    ecs_add_pair(world, a, EcsChildOf, parent);
    test_assert(ecs_lookup(world, "m_a") == 0);

    ecs_fini(world);
}

void Reactivity_query_loop_exclude_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);
    ecs_entity_t excluded = ecs_entity(world, { .name = "excluded" });
    ecs_add_id(world, excluded, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag, $this != excluded }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {}"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "m_a") != 0);
    test_assert(ecs_lookup(world, "m_excluded") == 0);

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, b, tag);
    test_assert(ecs_lookup(world, "m_b") != 0);
    test_assert(ecs_lookup(world, "m_excluded") == 0);

    ecs_fini(world);
}

void Reactivity_query_bind_child_added(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_entity(world, { .name = "a", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Children {"
            LINE "  prop target: entity = 0"
            LINE "  query q { (flecs.core.ChildOf, $target) }"
            LINE "  for e in q {"
            LINE "    \"m_{e.name()}\" {}"
            LINE "  }"
            LINE "}"
            LINE "n { Children: {target: parent} }"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "n.m_a") != 0);
    test_assert(ecs_lookup(world, "n.m_b") == 0);

    ecs_add_pair(world, ecs_entity(world, { .name = "b" }), EcsChildOf, parent);
    test_assert(ecs_lookup(world, "n.m_a") != 0);
    test_assert(ecs_lookup(world, "n.m_b") != 0);

    ecs_add_pair(world, ecs_entity(world, { .name = "c" }), EcsChildOf, other);
    test_assert(ecs_lookup(world, "n.m_c") == 0);

    ecs_fini(world);
}

void Reactivity_query_bind_child_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity(world, { .name = "a", .parent = parent });
    ecs_entity_t b = ecs_entity(world, { .name = "b", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Children {"
            LINE "  prop target: entity = 0"
            LINE "  query q { (flecs.core.ChildOf, $target) }"
            LINE "  for e in q {"
            LINE "    \"m_{e.name()}\" {}"
            LINE "  }"
            LINE "}"
            LINE "n { Children: {target: parent} }"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "n.m_a") != 0);
    test_assert(ecs_lookup(world, "n.m_b") != 0);

    ecs_delete(world, b);
    test_assert(ecs_lookup(world, "n.m_a") != 0);
    test_assert(ecs_lookup(world, "n.m_b") == 0);

    ecs_fini(world);
}

void Reactivity_query_bind_prop_changed(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_entity(world, { .name = "a", .parent = parent });
    ecs_entity(world, { .name = "b", .parent = other });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Children {"
            LINE "  prop target: entity = 0"
            LINE "  query q { (flecs.core.ChildOf, $target) }"
            LINE "  for e in q {"
            LINE "    \"m_{e.name()}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t children = ecs_lookup(world, "Children");
    test_assert(children != 0);

    ecs_entity_t n = ecs_entity(world, { .name = "n" });
    ecs_set_id(world, n, children, sizeof(ecs_entity_t), &parent);
    test_assert(ecs_lookup(world, "n.m_a") != 0);
    test_assert(ecs_lookup(world, "n.m_b") == 0);

    ecs_set_id(world, n, children, sizeof(ecs_entity_t), &other);
    test_assert(ecs_lookup(world, "n.m_a") == 0);
    test_assert(ecs_lookup(world, "n.m_b") != 0);

    ecs_add_pair(world, ecs_entity(world, { .name = "c" }), EcsChildOf, parent);
    test_assert(ecs_lookup(world, "n.m_c") == 0);

    ecs_add_pair(world, ecs_entity(world, { .name = "d" }), EcsChildOf, other);
    test_assert(ecs_lookup(world, "n.m_d") != 0);

    ecs_fini(world);
}

void Reactivity_query_bind_if(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Node {"
            LINE "  prop target: entity = 0"
            LINE "  query kids { (flecs.core.ChildOf, $target) }"
            LINE "  if kids {"
            LINE "    chevron {}"
            LINE "  }"
            LINE "}"
            LINE "n { Node: {target: parent} }"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "n.chevron") == 0);

    ecs_entity_t a = ecs_entity(world, { .name = "a", .parent = parent });
    test_assert(ecs_lookup(world, "n.chevron") != 0);

    ecs_delete(world, a);
    test_assert(ecs_lookup(world, "n.chevron") == 0);

    ecs_fini(world);
}

void Reactivity_query_bind_optional_prefab(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity(world, { .name = "a", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Children {"
            LINE "  prop target: entity = 0"
            LINE "  query q { (flecs.core.ChildOf, $target), ?flecs.core.Prefab }"
            LINE "  for e in q {"
            LINE "    \"m_{e.name()}\" {}"
            LINE "  }"
            LINE "}"
            LINE "n { Children: {target: parent} }"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "n.m_a") != 0);

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_add_id(world, b, EcsPrefab);
    ecs_add_pair(world, b, EcsChildOf, parent);
    test_assert(ecs_lookup(world, "n.m_a") != 0);
    test_assert(ecs_lookup(world, "n.m_b") != 0);

    ecs_delete(world, b);
    test_assert(ecs_lookup(world, "n.m_b") == 0);

    ecs_fini(world);
}

void Reactivity_query_bind_recursive_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t a = ecs_entity(world, { .name = "a", .parent = parent });
    ecs_entity(world, { .name = "b", .parent = a });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Node {"
            LINE "  prop target: entity = 0"
            LINE "  query kids { (flecs.core.ChildOf, $target) }"
            LINE "  for e in kids {"
            LINE "    \"n_{e.name()}\" { Node: {target: e} }"
            LINE "  }"
            LINE "}"
            LINE "tree { Node: {target: parent} }"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "tree.n_a") != 0);
    test_assert(ecs_lookup(world, "tree.n_a.n_b") != 0);

    ecs_add_pair(world, ecs_entity(world, { .name = "c" }), EcsChildOf, a);
    test_assert(ecs_lookup(world, "tree.n_a.n_b") != 0);
    test_assert(ecs_lookup(world, "tree.n_a.n_c") != 0);

    ecs_delete(world, a);
    test_assert(ecs_lookup(world, "tree.n_a") == 0);

    ecs_fini(world);
}

static int32_t query_fini_tag_added = 0;
static bool query_fini_started = false;

static void Reactivity_on_add_tag_at_fini(ecs_iter_t *it) {
    if (query_fini_started) {
        query_fini_tag_added += it->count;
    }
}

void Reactivity_query_no_update_at_fini(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity(world, { .name = "a" });
    ecs_entity(world, { .name = "b" });

    query_fini_tag_added = 0;
    query_fini_started = false;
    ecs_observer(world, {
        .query.terms = {{ .id = tag }},
        .events = { EcsOnAdd },
        .callback = Reactivity_on_add_tag_at_fini
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "flecs.main" }),
        .code =
            HEAD "query roots { !(flecs.core.ChildOf, *) }"
            LINE "out {"
            LINE "  for e in roots {"
            LINE "    \"x_{e}\" { Tag }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    test_assert(ecs_lookup(world, "out.x_a") != 0);
    test_assert(ecs_lookup(world, "out.x_b") != 0);

    query_fini_started = true;
    ecs_fini(world);

    test_int(query_fini_tag_added, 0);
}

void Reactivity_for_range_anonymous_shrink(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t count = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Count" }),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){3});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Count].value {"
            LINE "  _ { Pos: {i} }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, pos), 3);

    ecs_entity_t by_x[3] = {0};
    ecs_iter_t it = ecs_each_id(world, pos);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            const int32_t *x = ecs_get_id(world, it.entities[j], pos);
            by_x[*x] = it.entities[j];
        }
    }

    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){2});
    test_int(ecs_count_id(world, pos), 2);
    test_assert(ecs_is_alive(world, by_x[0]));
    test_assert(ecs_is_alive(world, by_x[1]));
    test_assert(!ecs_is_alive(world, by_x[2]));

    ecs_fini(world);
}

void Reactivity_for_array_anonymous_kept(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[3];
    } Values;

    ecs_entity_t values = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .members = {{"values", ecs_id(ecs_i32_t), .count = 3}}
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, values, sizeof(Values), &(Values){{1, 2, 3}});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for v in source[Values].values {"
            LINE "  _ { Pos: {v} }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, pos), 3);

    ecs_entity_t old[3] = {0};
    ecs_iter_t it = ecs_each_id(world, pos);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            const int32_t *x = ecs_get_id(world, it.entities[j], pos);
            old[*x - 1] = it.entities[j];
        }
    }

    ecs_set_id(world, source, values, sizeof(Values), &(Values){{4, 5, 6}});
    test_int(ecs_count_id(world, pos), 3);
    for (int32_t i = 0; i < 3; i ++) {
        test_assert(ecs_is_alive(world, old[i]));
        const int32_t *x = ecs_get_id(world, old[i], pos);
        test_int(*x, i + 4);
    }

    ecs_fini(world);
}

void Reactivity_for_map_anonymous_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t count = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Count" }),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const m: map(i32, i32) = [1: source[Count].value, 2: 0]"
            LINE "for (k, v) in m {"
            LINE "  _ { Pos: {k * 100 + v} }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, pos), 2);

    ecs_entity_t key_1 = 0, key_2 = 0;
    ecs_iter_t it = ecs_each_id(world, pos);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            const int32_t *x = ecs_get_id(world, it.entities[j], pos);
            if (*x == 110) {
                key_1 = it.entities[j];
            } else if (*x == 200) {
                key_2 = it.entities[j];
            }
        }
    }
    test_assert(key_1 != 0);
    test_assert(key_2 != 0);

    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){20});
    test_int(ecs_count_id(world, pos), 2);
    test_assert(ecs_is_alive(world, key_1));
    test_assert(ecs_is_alive(world, key_2));
    test_int(((const int32_t*)ecs_get_id(world, key_1, pos))[0], 120);
    test_int(((const int32_t*)ecs_get_id(world, key_2, pos))[0], 200);

    ecs_fini(world);
}

void Reactivity_for_query_anonymous_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t row = ecs_entity(world, { .name = "Row" });
    ecs_entity_t a = ecs_new_w_id(world, tag);
    ecs_entity_t b = ecs_new_w_id(world, tag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "out {"
            LINE "  for e in q {"
            LINE "    _ { Row }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, row), 2);

    ecs_entity_t old[2] = {0};
    int32_t i = 0;
    ecs_iter_t it = ecs_each_id(world, row);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            old[i ++] = it.entities[j];
        }
    }

    ecs_entity_t c = ecs_new_w_id(world, tag);
    test_int(ecs_count_id(world, row), 3);
    test_assert(ecs_is_alive(world, old[0]));
    test_assert(ecs_is_alive(world, old[1]));

    ecs_delete(world, a);
    ecs_delete(world, b);
    test_int(ecs_count_id(world, row), 1);
    test_assert(!ecs_is_alive(world, old[0]));
    test_assert(!ecs_is_alive(world, old[1]));

    ecs_delete(world, c);
    test_int(ecs_count_id(world, row), 0);

    ecs_fini(world);
}

void Reactivity_for_nested_anonymous_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t count = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Count" }),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Count].value {"
            LINE "  for j in 0..2 {"
            LINE "    _ { Pos: {i * 10 + j} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, pos), 4);

    ecs_entity_t by_x[32] = {0};
    ecs_iter_t it = ecs_each_id(world, pos);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            const int32_t *x = ecs_get_id(world, it.entities[j], pos);
            by_x[*x] = it.entities[j];
        }
    }

    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){3});
    test_int(ecs_count_id(world, pos), 6);
    test_assert(ecs_is_alive(world, by_x[0]));
    test_assert(ecs_is_alive(world, by_x[1]));
    test_assert(ecs_is_alive(world, by_x[10]));
    test_assert(ecs_is_alive(world, by_x[11]));
    test_int(((const int32_t*)ecs_get_id(world, by_x[10], pos))[0], 10);
    test_int(((const int32_t*)ecs_get_id(world, by_x[11], pos))[0], 11);

    ecs_fini(world);
}

void Reactivity_for_anonymous_child_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t count = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Count" }),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t inner = ecs_entity(world, { .name = "Inner" });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Count].value {"
            LINE "  _ {"
            LINE "    _ { Inner }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, inner), 1);

    ecs_entity_t child = 0;
    ecs_iter_t it = ecs_each_id(world, inner);
    while (ecs_each_next(&it)) {
        child = it.entities[0];
    }
    ecs_entity_t parent = ecs_get_parent(world, child);
    test_assert(parent != 0);

    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){2});
    test_int(ecs_count_id(world, inner), 2);
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_is_alive(world, parent));
    test_uint(ecs_get_parent(world, child), parent);

    ecs_fini(world);
}

void Reactivity_for_query_duplicate_anonymous_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t likes = ecs_entity(world, { .name = "Likes" });
    ecs_entity_t row = ecs_entity(world, { .name = "Row" });
    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_entity_t y = ecs_entity(world, { .name = "y" });
    ecs_entity_t z = ecs_entity(world, { .name = "z" });
    ecs_entity_t e = ecs_new(world);
    ecs_add_pair(world, e, likes, x);
    ecs_add_pair(world, e, likes, y);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (Likes, *) }"
            LINE "out {"
            LINE "  for e in q {"
            LINE "    _ { Row }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, row), 2);

    ecs_entity_t old[2] = {0};
    int32_t i = 0;
    ecs_iter_t it = ecs_each_id(world, row);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            old[i ++] = it.entities[j];
        }
    }
    test_assert(old[0] != old[1]);

    ecs_entity_t f = ecs_new(world);
    ecs_add_pair(world, f, likes, z);
    test_int(ecs_count_id(world, row), 3);
    test_assert(ecs_is_alive(world, old[0]));
    test_assert(ecs_is_alive(world, old[1]));

    ecs_fini(world);
}

void Reactivity_for_new_expr_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t count = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Count" }),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Count].value {"
            LINE "  const e = new { Tag }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, tag), 1);

    ecs_entity_t old = 0;
    ecs_iter_t it = ecs_each_id(world, tag);
    while (ecs_each_next(&it)) {
        old = it.entities[0];
    }

    ecs_set_id(world, source, count, sizeof(int32_t), &(int32_t){2});
    test_int(ecs_count_id(world, tag), 2);
    test_assert(ecs_is_alive(world, old));

    ecs_fini(world);
}

void Reactivity_template_for_query_anonymous_kept(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t row = ecs_entity(world, { .name = "Row" });
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t a = ecs_new_w_pair(world, EcsChildOf, parent);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop target: entity = 0"
            LINE "  query kids { (flecs.core.ChildOf, $target) }"
            LINE "  for e in kids {"
            LINE "    _ { Row }"
            LINE "  }"
            LINE "}"
            LINE "inst { Rows: {target: parent} }"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, row), 1);

    ecs_entity_t old = 0;
    ecs_iter_t it = ecs_each_id(world, row);
    while (ecs_each_next(&it)) {
        old = it.entities[0];
    }

    ecs_entity_t b = ecs_new_w_pair(world, EcsChildOf, parent);
    test_int(ecs_count_id(world, row), 2);
    test_assert(ecs_is_alive(world, old));

    ecs_delete(world, a);
    test_int(ecs_count_id(world, row), 1);
    test_assert(!ecs_is_alive(world, old));

    ecs_delete(world, b);
    test_int(ecs_count_id(world, row), 0);

    ecs_fini(world);
}

static int32_t batch_value_set = 0;

static void Reactivity_on_set_batch_value(ecs_iter_t *it) {
    batch_value_set += it->count;
}

void Reactivity_template_query_batch_single_update(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t value = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Value" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });
    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });

    batch_value_set = 0;
    ecs_observer(world, {
        .query.terms = {{ .id = value }},
        .events = { EcsOnSet },
        .callback = Reactivity_on_set_batch_value
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Rows {"
            LINE "  prop target: entity = 0"
            LINE "  query kids { (flecs.core.ChildOf, $target) }"
            LINE "  for e in kids {"
            LINE "    _ { Value: {1} }"
            LINE "  }"
            LINE "}"
            LINE "inst { Rows: {target: parent} }"
    });
    test_assert(script != 0);
    test_int(batch_value_set, 0);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    for (int32_t i = 0; i < 10; i ++) {
        ecs_new_w_pair(stage, EcsChildOf, parent);
    }
    ecs_readonly_end(world);

    test_int(ecs_count_id(world, value), 10);
    test_int(batch_value_set, 10);

    ecs_fini(world);
}

void Reactivity_remove_sibling_template_w_for(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t config = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Config" }),
        .members = {
            {"flag", ecs_id(ecs_bool_t)}
        }
    });

    bool flag = true;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "Ta {}"
            LINE "Tb {}"
            LINE "template A {"
            LINE "  for i in 0..2 {"
            LINE "    \"c_{i}\" { Ta }"
            LINE "  }"
            LINE "}"
            LINE "template B {"
            LINE "  for i in 0..2 {"
            LINE "    \"c_{i}\" { Tb }"
            LINE "  }"
            LINE "}"
            LINE "A x()"
            LINE "const cfg = Config[Config]"
            LINE "if cfg.flag {"
            LINE "  B x()"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t ta = ecs_lookup(world, "Ta");
    ecs_entity_t tb = ecs_lookup(world, "Tb");
    ecs_entity_t c0 = ecs_lookup(world, "x.c_0");
    test_assert(c0 != 0);
    test_assert(ecs_has_id(world, c0, ta));
    test_assert(ecs_has_id(world, c0, tb));

    flag = false;
    ecs_set_id(world, config, config, sizeof(flag), &flag);

    test_assert(ecs_lookup(world, "x.c_0") == c0);
    test_assert(ecs_has_id(world, c0, ta));
    test_assert(!ecs_has_id(world, c0, tb));

    ecs_fini(world);
}

void Reactivity_for_range_from_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const n: i32 = 1"
            LINE "for i in n..3 {"
            LINE "  \"e_{i}\" {}"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    test_assert(ecs_lookup(world, "e_0") == 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    test_assert(ecs_lookup(world, "e_2") != 0);

    ecs_fini(world);
}

void Reactivity_delete_component_used_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){1});
    test_assert(ecs_script(world, { .code = "struct Label(s: string, n: f32)" }));
    test_assert(ecs_script(world, { .ir = ir_enabled,
        .code = "a { Label: {s: \"hello\", n: b[Mass].value} }" }));

    ecs_delete(world, ecs_lookup(world, "Label"));
    ecs_log_set_level(-4);
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){5});

    ecs_fini(world);
}

void Reactivity_delete_tag_used_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "a { Tag }", &ir_desc, NULL);
    test_assert(script != NULL);

    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(ecs_has_id(world, a, tag));

    ecs_delete(world, tag);
    test_assert(!ecs_is_alive(world, tag));

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_get_type(world, a) != NULL);
    test_int(ecs_get_type(world, a)->count, 1);
    test_assert(ecs_has_pair(world, a, ecs_id(EcsIdentifier), EcsName));

    ecs_script_free(script);
    ecs_fini(world);
}

void Reactivity_delete_pair_target_used_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "a { (Rel, Tgt) }", &ir_desc, NULL);
    test_assert(script != NULL);

    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    test_assert(ecs_has_pair(world, a, rel, tgt));

    ecs_delete(world, tgt);
    test_assert(!ecs_is_alive(world, tgt));

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    test_assert(ecs_is_alive(world, a));
    test_assert(!ecs_has_pair(world, a, rel, EcsWildcard));

    ecs_script_free(script);
    ecs_fini(world);
}

void Reactivity_delete_relationship_of_entity_pair_used_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "b {}"
        LINE "a { (Rel, b) }", &ir_desc, NULL);
    test_assert(script != NULL);

    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    test_assert(ecs_has_pair(world, a, rel, b));

    ecs_delete(world, rel);
    test_assert(!ecs_is_alive(world, rel));

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(!ecs_has_pair(world, a, EcsWildcard, b));

    ecs_script_free(script);
    ecs_fini(world);
}

void Reactivity_delete_target_of_entity_pair_used_by_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "b {}"
        LINE "a { (b, Tgt) }", &ir_desc, NULL);
    test_assert(script != NULL);

    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(a != 0);
    test_assert(b != 0);
    test_assert(ecs_has_pair(world, a, b, tgt));

    ecs_delete(world, tgt);
    test_assert(!ecs_is_alive(world, tgt));

    ecs_log_set_level(-4);
    test_assert(ecs_script_eval(script, &ir_desc, NULL) != 0);

    test_assert(ecs_is_alive(world, a));
    test_assert(ecs_is_alive(world, b));
    test_assert(!ecs_has_pair(world, a, b, EcsWildcard));

    ecs_script_free(script);
    ecs_fini(world);
}

void Reactivity_for_field_after_body_grows_table(void) {
}


void Reactivity_for_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"item_{i}\" {"
            LINE "    Position: {0, 0}"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_entity_t item_1 = ecs_lookup(world, "item_1");
    test_assert(item_1 != 0);
    m = ecs_get_id(world, item_1, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_for_array_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_i32_t values[2];
    } Values;

    ecs_entity_t values = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .members = {{"values", ecs_id(ecs_i32_t), .count = 2}}
    });
    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t list = ecs_entity(world, { .name = "list" });
    ecs_set_id(world, list, values, sizeof(Values), &(Values){{10, 20}});
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for v in list[Values].values {"
            LINE "  \"item_{v}\" {"
            LINE "    Position: {v, 0}"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_10 = ecs_lookup(world, "item_10");
    test_assert(item_10 != 0);
    ecs_set_id(world, item_10, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_10"), item_10);
    const Position *p = ecs_get_id(world, item_10, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_10, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_entity_t item_20 = ecs_lookup(world, "item_20");
    test_assert(item_20 != 0);
    p = ecs_get_id(world, item_20, position);
    test_assert(p != NULL);
    test_int(p->x, 20);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Reactivity_for_query_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);
    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Tag }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" {"
            LINE "    Position: {0, 0}"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m_a = ecs_lookup(world, "m_a");
    test_assert(m_a != 0);
    ecs_set_id(world, m_a, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "m_a"), m_a);
    const Position *p = ecs_get_id(world, m_a, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, m_a, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_for_anonymous_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "parent {"
            LINE "  for i in 0..2 {"
            LINE "    _ {"
            LINE "      Position: {i, 0}"
            LINE "      Mass: {source[Mass].value}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(ecs_count_id(world, position), 2);

    ecs_entity_t items[2] = {0};
    ecs_iter_t it = ecs_each_id(world, position);
    while (ecs_each_next(&it)) {
        for (int32_t j = 0; j < it.count; j ++) {
            const Position *p = ecs_get_id(world, it.entities[j], position);
            items[(int32_t)p->x] = it.entities[j];
        }
    }
    test_assert(items[0] != 0);
    test_assert(items[1] != 0);
    ecs_set_id(world, items[0], position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_assert(ecs_is_alive(world, items[0]));
    test_assert(ecs_is_alive(world, items[1]));
    const Position *p = ecs_get_id(world, items[0], position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, items[0], mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    p = ecs_get_id(world, items[1], position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Reactivity_for_nested_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  for j in 0..2 {"
            LINE "    \"item_{i}_{j}\" {"
            LINE "      Position: {i, j}"
            LINE "      Mass: {source[Mass].value}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_1_0 = ecs_lookup(world, "item_1_0");
    test_assert(item_1_0 != 0);
    ecs_set_id(world, item_1_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_1_0"), item_1_0);
    const Position *p = ecs_get_id(world, item_1_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_1_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_entity_t item_1_1 = ecs_lookup(world, "item_1_1");
    test_assert(item_1_1 != 0);
    p = ecs_get_id(world, item_1_1, position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 1);

    ecs_fini(world);
}

void Reactivity_for_child_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"item_{i}\" {"
            LINE "    Mass: {source[Mass].value}"
            LINE "    child {"
            LINE "      Position: {0, 0}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "item_0.child");
    test_assert(child != 0);
    ecs_set_id(world, child, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0.child"), child);
    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, ecs_lookup(world, "item_0"), mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_for_partial_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"item_{i}\" {"
            LINE "    Position: {0, 0}"
            LINE "    Position = {y: 1}"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 1);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_for_if_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"item_{i}\" {"
            LINE "    if i == 0 {"
            LINE "      Position: {0, 0}"
            LINE "    }"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_entity_t item_1 = ecs_lookup(world, "item_1");
    test_assert(item_1 != 0);
    test_assert(!ecs_has_id(world, item_1, position));

    ecs_fini(world);
}

void Reactivity_for_with_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  with Position(0, 0) {"
            LINE "    \"item_{i}\" {"
            LINE "      Mass: {source[Mass].value}"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_for_pair_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_id_t pair = ecs_pair(position, tgt);

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"item_{i}\" {"
            LINE "    (Position, Tgt): {0, 0}"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    ecs_set_id(world, item_0, pair, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, pair);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_for_range_grow_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..source[Mass].value {"
            LINE "  \"item_{i}\" {"
            LINE "    Position: {0, 0}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    test_assert(ecs_lookup(world, "item_2") == 0);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){3});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);

    ecs_entity_t item_2 = ecs_lookup(world, "item_2");
    test_assert(item_2 != 0);
    p = ecs_get_id(world, item_2, position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    test_int(p->y, 0);

    ecs_fini(world);
}

void Reactivity_for_removed_component_is_reapplied(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for i in 0..2 {"
            LINE "  \"item_{i}\" {"
            LINE "    Position: {1, 2}"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    ecs_remove_id(world, item_0, position);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 1);
    test_int(p->y, 2);

    ecs_fini(world);
}

typedef struct {
    char *value;
} Reactivity_Text;

static void Reactivity_change_vector(ecs_iter_t *it) {
    ecs_entity_t *ctx = it->ctx;
    ecs_entity_t source = ctx[0];
    if (source) {
        ctx[0] = 0;
        ecs_set_id(it->world, source, ctx[1], sizeof(ecs_vec_t), &(ecs_vec_t){
            .array = (char*[]){ "changed" }, .count = 1, .size = 1 });
    }
}

void Reactivity_change_vector_in_observer_while_looping(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {{ "value", ecs_id(ecs_string_t) }}
    });

    ecs_entity_t strings = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Strings" }),
        .type = ecs_id(ecs_string_t)
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, strings, sizeof(ecs_vec_t), &(ecs_vec_t){
        .array = (char*[]){ "a", "b", "c" }, .count = 3, .size = 3 });

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "for (i, s) in source[Strings] { \"c{i}\" { Text: {s} } }"
    }) != 0);

    ecs_entity_t ctx[2] = { source, strings };
    ecs_observer(world, {
        .query.terms = {{ .id = text }},
        .events = { EcsOnSet },
        .callback = Reactivity_change_vector,
        .ctx = ctx
    });

    ecs_set_id(world, source, strings, sizeof(ecs_vec_t), &(ecs_vec_t){
        .array = (char*[]){ "d", "e", "f" }, .count = 3, .size = 3 });
    test_uint(ctx[0], 0);

    ecs_iter_t it = ecs_each_id(world, text);
    while (ecs_each_next(&it)) {
        const Reactivity_Text *t = ecs_field_w_size(
            &it, sizeof(Reactivity_Text), 0);
        for (int i = 0; i < it.count; i ++) {
            test_assert(t[i].value != NULL);
        }
    }

    ecs_fini(world);
}

void Reactivity_template_for_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop m: f32 = 1"
            LINE "  for i in 0..2 {"
            LINE "    \"item_{i}\" {"
            LINE "      Position: {0, 0}"
            LINE "      Mass: {m}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "T inst()"
    });
    test_assert(script != 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    test_assert(t != 0);
    ecs_entity_t inst = ecs_lookup(world, "inst");
    test_assert(inst != 0);
    ecs_entity_t item_0 = ecs_lookup(world, "inst.item_0");
    test_assert(item_0 != 0);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, inst, t, sizeof(ecs_f32_t), &(ecs_f32_t){2});

    test_uint(ecs_lookup(world, "inst.item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_with_interpolated_name_unchanged_component_keeps_external_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const i = 0"
            LINE "with Position(0, 0) {"
            LINE "  \"item_{i}\" {"
            LINE "    Mass: {source[Mass].value}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t item_0 = ecs_lookup(world, "item_0");
    test_assert(item_0 != 0);
    ecs_set_id(world, item_0, position, sizeof(Position), &(Position){5, 6});

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    test_uint(ecs_lookup(world, "item_0"), item_0);
    const Position *p = ecs_get_id(world, item_0, position);
    test_assert(p != NULL);
    test_int(p->x, 5);
    test_int(p->y, 6);
    const Mass *m = ecs_get_id(world, item_0, mass);
    test_assert(m != NULL);
    test_int(m->value, 2);

    ecs_fini(world);
}

void Reactivity_external_set_on_entity_declared_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "src { Position: {0, 0} }"
            LINE "if src[Position].x > 1 {"
            LINE "  dst { Position: {1, 0} }"
            LINE "}"
    });
    test_assert(s != 0);

    ecs_entity_t src = ecs_lookup(world, "src");
    test_assert(src != 0);
    test_assert(ecs_lookup(world, "dst") == 0);

    ecs_set(world, src, Position, {5, 0});
    test_int(ecs_get(world, src, Position)->x, 5);

    ecs_entity_t dst = ecs_lookup(world, "dst");
    test_assert(dst != 0);
    test_int(ecs_get(world, dst, Position)->x, 1);

    ecs_set(world, src, Position, {0, 0});
    test_int(ecs_get(world, src, Position)->x, 0);
    test_assert(ecs_lookup(world, "dst") == 0);

    ecs_fini(world);
}

void Reactivity_external_set_on_entity_declared_in_same_script_component_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "src { Position: {0, 0} }"
            LINE "dst { Position: {src[Position].x, 0} }"
    });
    test_assert(s != 0);

    ecs_entity_t src = ecs_lookup(world, "src");
    test_assert(src != 0);
    ecs_entity_t dst = ecs_lookup(world, "dst");
    test_assert(dst != 0);
    test_int(ecs_get(world, dst, Position)->x, 0);

    ecs_set(world, src, Position, {5, 0});
    test_int(ecs_get(world, src, Position)->x, 5);
    test_uint(ecs_lookup(world, "dst"), dst);
    test_int(ecs_get(world, dst, Position)->x, 5);

    ecs_set(world, src, Position, {7, 0});
    test_int(ecs_get(world, src, Position)->x, 7);
    test_int(ecs_get(world, dst, Position)->x, 7);

    ecs_fini(world);
}

void Reactivity_external_set_on_entity_declared_in_same_script_loop(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "src { Position: {0, 0} }"
            LINE "for i in 0..3 {"
            LINE "  if src[Position].x >= i {"
            LINE "    \"e_{i}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(s != 0);

    ecs_entity_t src = ecs_lookup(world, "src");
    test_assert(src != 0);
    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") == 0);
    test_assert(ecs_lookup(world, "e_2") == 0);

    ecs_set(world, src, Position, {2, 0});
    test_int(ecs_get(world, src, Position)->x, 2);
    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    test_assert(ecs_lookup(world, "e_2") != 0);

    ecs_set(world, src, Position, {1, 0});
    test_int(ecs_get(world, src, Position)->x, 1);
    test_assert(ecs_lookup(world, "e_0") != 0);
    test_assert(ecs_lookup(world, "e_1") != 0);
    test_assert(ecs_lookup(world, "e_2") == 0);

    ecs_fini(world);
}

void Reactivity_external_set_on_entity_declared_in_same_script_deferred(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "src { Position: {0, 0} }"
            LINE "dst { Position: {src[Position].x, 0} }"
    });
    test_assert(s != 0);

    ecs_entity_t src = ecs_lookup(world, "src");
    test_assert(src != 0);
    ecs_entity_t dst = ecs_lookup(world, "dst");
    test_assert(dst != 0);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_set(stage, src, Position, {5, 0});
    ecs_readonly_end(world);

    test_int(ecs_get(world, src, Position)->x, 5);
    test_int(ecs_get(world, dst, Position)->x, 5);

    ecs_fini(world);
}

void Reactivity_external_set_on_entity_declared_in_same_script_with_input(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Mass) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t game = ecs_entity(world, { .name = "game" });
    ecs_set(world, game, Mass, {1});

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "src { Position: {game[Mass].value, 0} }"
            LINE "dst { Position: {src[Position].x * 2, 0} }"
    });
    test_assert(s != 0);

    ecs_entity_t src = ecs_lookup(world, "src");
    test_assert(src != 0);
    ecs_entity_t dst = ecs_lookup(world, "dst");
    test_assert(dst != 0);
    test_int(ecs_get(world, dst, Position)->x, 2);

    ecs_set(world, game, Mass, {3});
    test_int(ecs_get(world, src, Position)->x, 3);
    test_int(ecs_get(world, dst, Position)->x, 6);

    ecs_set(world, src, Position, {5, 0});
    test_int(ecs_get(world, src, Position)->x, 5);
    test_int(ecs_get(world, dst, Position)->x, 10);

    ecs_set(world, game, Mass, {4});
    test_int(ecs_get(world, src, Position)->x, 4);
    test_int(ecs_get(world, dst, Position)->x, 8);

    ecs_fini(world);
}

void Reactivity_external_set_on_entity_declared_in_same_script_self_ref(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Mass) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t s = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "x { Mass: {1} }"
            LINE "x { Mass = {value: x[Mass].value + 1} }"
    });
    test_assert(s != 0);

    ecs_entity_t x = ecs_lookup(world, "x");
    test_assert(x != 0);
    test_int(ecs_get(world, x, Mass)->value, 2);

    ecs_set(world, x, Mass, {50});
    test_int(ecs_get(world, x, Mass)->value, 51);

    ecs_set(world, x, Mass, {60});
    test_int(ecs_get(world, x, Mass)->value, 61);

    ecs_fini(world);
}

static int32_t reactivity_age_check_invoked = 0;

static void reactivity_age_check(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    reactivity_age_check_invoked ++;
    *(ecs_f32_t*)result->ptr = *(ecs_f32_t*)argv[0].ptr;
}

void Reactivity_for_var_change_skips_unrelated_dependents(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_function(world, {
        .name = "age_check",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "v", .type = ecs_id(ecs_f32_t) }},
        .callback = reactivity_age_check
    });

    reactivity_age_check_invoked = 0;

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "colony_script" }),
        .code = "colony { export mut age_q: f32 = 100 }"
    }) != 0);

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "comms_script" }),
        .code = "comms { export mut sweep: f32 = 0 }"
    }) != 0);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "for bx in 0..2 {"
            LINE "  \"b_{bx}\" {"
            LINE "    for li in 0..3 {"
            LINE "      if li != 1 {"
            LINE "        \"lot_{li}\" {"
            LINE "          Position: {0, 0}"
            LINE "          if age_check(colony.age_q) >= li * 10 {"
            LINE "            a { Position: {colony.age_q, 0} }"
            LINE "          }"
            LINE "          for q in 0..2 {"
            LINE "            if age_check(colony.age_q) >= q * 30 {"
            LINE "              \"c_{q}\" { Position: {colony.age_q + q, 0} }"
            LINE "            }"
            LINE "          }"
            LINE "        }"
            LINE "      } else {"
            LINE "        \"site_{li}\" {"
            LINE "          Position: {0, 0}"
            LINE "          jib { Position: {comms.sweep * (bx + 1), 0} }"
            LINE "        }"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_int(reactivity_age_check_invoked, 12);

    ecs_entity_t lot_0 = ecs_lookup(world, "b_0.lot_0");
    ecs_entity_t lot_0_a = ecs_lookup(world, "b_0.lot_0.a");
    ecs_entity_t lot_2_a = ecs_lookup(world, "b_1.lot_2.a");
    ecs_entity_t lot_2_c_1 = ecs_lookup(world, "b_1.lot_2.c_1");
    ecs_entity_t jib_0 = ecs_lookup(world, "b_0.site_1.jib");
    ecs_entity_t jib_1 = ecs_lookup(world, "b_1.site_1.jib");
    test_assert(lot_0 != 0);
    test_assert(lot_0_a != 0);
    test_assert(lot_2_a != 0);
    test_assert(lot_2_c_1 != 0);
    test_assert(jib_0 != 0);
    test_assert(jib_1 != 0);

    test_int(0, ecs_mut_var_set_t(world, "comms.sweep", ecs_f32_t, {2}));
    test_int(reactivity_age_check_invoked, 12);

    const Position *p = ecs_get_id(world, jib_0, position);
    test_assert(p != NULL);
    test_int(p->x, 2);
    p = ecs_get_id(world, jib_1, position);
    test_assert(p != NULL);
    test_int(p->x, 4);

    test_uint(ecs_lookup(world, "b_0.lot_0"), lot_0);
    test_uint(ecs_lookup(world, "b_0.lot_0.a"), lot_0_a);
    test_uint(ecs_lookup(world, "b_1.lot_2.a"), lot_2_a);
    test_uint(ecs_lookup(world, "b_1.lot_2.c_1"), lot_2_c_1);
    p = ecs_get_id(world, lot_0, position);
    test_assert(p != NULL);
    test_int(p->x, 0);
    p = ecs_get_id(world, lot_0_a, position);
    test_assert(p != NULL);
    test_int(p->x, 100);
    p = ecs_get_id(world, lot_2_c_1, position);
    test_assert(p != NULL);
    test_int(p->x, 101);

    test_int(0, ecs_mut_var_set_t(world, "colony.age_q", ecs_f32_t, {15}));
    test_int(reactivity_age_check_invoked, 24);

    test_uint(ecs_lookup(world, "b_0.lot_0.a"), lot_0_a);
    test_assert(ecs_lookup(world, "b_1.lot_2.a") == 0);
    test_assert(ecs_lookup(world, "b_1.lot_2.c_1") == 0);
    test_assert(!ecs_is_alive(world, lot_2_a));
    test_assert(!ecs_is_alive(world, lot_2_c_1));
    p = ecs_get_id(world, lot_0_a, position);
    test_assert(p != NULL);
    test_int(p->x, 15);
    ecs_entity_t lot_2_c_0 = ecs_lookup(world, "b_1.lot_2.c_0");
    test_assert(lot_2_c_0 != 0);
    p = ecs_get_id(world, lot_2_c_0, position);
    test_assert(p != NULL);
    test_int(p->x, 15);
    p = ecs_get_id(world, jib_0, position);
    test_assert(p != NULL);
    test_int(p->x, 2);

    test_int(0, ecs_mut_var_set_t(world, "comms.sweep", ecs_f32_t, {3}));
    test_int(reactivity_age_check_invoked, 24);

    p = ecs_get_id(world, jib_0, position);
    test_assert(p != NULL);
    test_int(p->x, 3);
    p = ecs_get_id(world, jib_1, position);
    test_assert(p != NULL);
    test_int(p->x, 6);
    test_uint(ecs_lookup(world, "b_0.lot_0.a"), lot_0_a);
    test_uint(ecs_lookup(world, "b_1.lot_2.c_0"), lot_2_c_0);
    test_assert(ecs_lookup(world, "b_1.lot_2.a") == 0);
    test_assert(ecs_lookup(world, "b_1.lot_2.c_1") == 0);
    p = ecs_get_id(world, lot_0_a, position);
    test_assert(p != NULL);
    test_int(p->x, 15);

    ecs_fini(world);
}

void Reactivity_script_update_keeps_export_mut_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t state = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "state" }),
        .code =
            HEAD "colony {"
            LINE "  export mut age: f32 = 0"
            LINE "  export mut hour: f32 = 14"
            LINE "}"
    });
    test_assert(state != 0);

    ecs_entity_t main = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "using colony"
            LINE "if age >= 100 {"
            LINE "  old { Position: {age, hour} }"
            LINE "}"
    });
    test_assert(main != 0);
    test_assert(ecs_lookup(world, "old") == 0);

    test_int(0, ecs_mut_var_set_t(world, "colony.age", ecs_f32_t, {500}));

    {
        ecs_entity_t old = ecs_lookup(world, "old");
        test_assert(old != 0);
        const Position *p = ecs_get(world, old, Position);
        test_assert(p != NULL);
        test_int(p->x, 500);
        test_int(p->y, 14);
    }

    test_int(0, ecs_script_update(world, state, 0,
        HEAD "colony {"
        LINE "  export mut age: f32 = 0"
        LINE "  export mut hour: f32 = 14"
        LINE "  export mut dust: f32 = 0.3"
        LINE "}"));

    test_int(ecs_mut_var_get_t(world, "colony.age", ecs_f32_t), 500);
    test_int(ecs_mut_var_get_t(world, "colony.hour", ecs_f32_t), 14);
    test_flt(ecs_mut_var_get_t(world, "colony.dust", ecs_f32_t), 0.3f);

    {
        ecs_entity_t old = ecs_lookup(world, "old");
        test_assert(old != 0);
        const Position *p = ecs_get(world, old, Position);
        test_assert(p != NULL);
        test_int(p->x, 500);
        test_int(p->y, 14);
    }

    ecs_fini(world);
}

void Reactivity_script_update_keeps_export_mut_value_used_in_same_script(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t state = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "state" }),
        .code =
            HEAD "colony {"
            LINE "  export mut age: f32 = 0"
            LINE "}"
            LINE "foo { Position: {colony.age, 0} }"
    });
    test_assert(state != 0);

    test_int(0, ecs_mut_var_set_t(world, "colony.age", ecs_f32_t, {500}));

    {
        const Position *p = ecs_get(world, ecs_lookup(world, "foo"), Position);
        test_assert(p != NULL);
        test_int(p->x, 500);
    }

    test_int(0, ecs_script_update(world, state, 0,
        HEAD "colony {"
        LINE "  export mut age: f32 = 0"
        LINE "}"
        LINE "foo { Position: {colony.age, 1} }"));

    test_int(ecs_mut_var_get_t(world, "colony.age", ecs_f32_t), 500);

    {
        const Position *p = ecs_get(world, ecs_lookup(world, "foo"), Position);
        test_assert(p != NULL);
        test_int(p->x, 500);
        test_int(p->y, 1);
    }

    ecs_fini(world);
}

void Reactivity_script_update_w_changed_initializer_resets_export_mut_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t state = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "state" }),
        .code =
            HEAD "colony {"
            LINE "  export mut age: f32 = 0"
            LINE "  export mut hour: f32 = 14"
            LINE "}"
    });
    test_assert(state != 0);

    test_int(0, ecs_mut_var_set_t(world, "colony.age", ecs_f32_t, {500}));
    test_int(0, ecs_mut_var_set_t(world, "colony.hour", ecs_f32_t, {20}));

    test_int(0, ecs_script_update(world, state, 0,
        HEAD "colony {"
        LINE "  export mut age: f32 = 50"
        LINE "  export mut hour: f32 = 14"
        LINE "}"));

    test_int(ecs_mut_var_get_t(world, "colony.age", ecs_f32_t), 50);
    test_int(ecs_mut_var_get_t(world, "colony.hour", ecs_f32_t), 20);

    ecs_fini(world);
}

void Reactivity_script_update_w_changed_type_resets_export_mut_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t state = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "state" }),
        .code =
            HEAD "colony {"
            LINE "  export mut age: f32 = 10"
            LINE "}"
    });
    test_assert(state != 0);

    test_int(0, ecs_mut_var_set_t(world, "colony.age", ecs_f32_t, {500}));

    test_int(0, ecs_script_update(world, state, 0,
        HEAD "colony {"
        LINE "  export mut age: i32 = 10"
        LINE "}"));

    ecs_entity_t age = ecs_lookup(world, "colony.age");
    test_assert(age != 0);
    ecs_value_t value = ecs_mut_var_get(world, age);
    test_uint(value.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)value.ptr, 10);

    ecs_fini(world);
}

void Reactivity_for_swap_reorders_named_children(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    typedef struct {
        ecs_string_t value;
    } Text;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Table {"
            LINE "  mut rows: RowData[] = []"
            LINE "  for row in rows {"
            LINE "    \"r{row.id}\" {"
            LINE "      _ { Text: {\"{row.id}\"} }"
            LINE "      _ { Text: {row.label} }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Table app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);
    test_int(ecs_get_type_info(world, mut)->size, ECS_SIZEOF(ecs_vec_t));
    ecs_add_id(world, app, EcsOrderedChildren);

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 1000);
    for (int32_t i = 0; i < 1000; i ++) {
        RowData *row = ecs_vec_append_t(NULL, &rows, RowData);
        row->id = i + 1;
        row->label = ECS_CONST_CAST(char*, "label");
    }
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    ecs_entity_t before[1000];
    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            char name[16];
            ecs_os_snprintf(name, sizeof(name), "r%d", i + 1);
            test_str(ecs_get_name(world, children.ids[i]), name);
            before[i] = children.ids[i];
        }
    }

    RowData *elems = ecs_vec_first_t(&rows, RowData);
    RowData tmp = elems[1];
    elems[1] = elems[998];
    elems[998] = tmp;
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            int32_t expect = i == 1 ? 998 : i == 998 ? 1 : i;
            char name[16];
            ecs_os_snprintf(name, sizeof(name), "r%d", expect + 1);
            test_str(ecs_get_name(world, children.ids[i]), name);
            test_uint(children.ids[i], before[expect]);
        }
    }

    {
        ecs_entity_t r999 = ecs_lookup(world, "app.r999");
        test_uint(r999, before[998]);
        ecs_entity_t cells[2];
        int32_t count = 0;
        ecs_iter_t it = ecs_children(world, r999);
        while (ecs_children_next(&it)) {
            for (int32_t i = 0; i < it.count; i ++) {
                test_assert(count < 2);
                cells[count ++] = it.entities[i];
            }
        }
        test_int(count, 2);
        const Text *t0 = ecs_get_id(world, cells[0], text);
        const Text *t1 = ecs_get_id(world, cells[1], text);
        test_assert(t0 != NULL);
        test_assert(t1 != NULL);
        test_str(t0->value, "999");
        test_str(t1->value, "label");
    }

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_for_swap_reorders_anonymous_children(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    typedef struct {
        ecs_i32_t value;
    } Value;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t value = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Value" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Table {"
            LINE "  mut rows: RowData[] = []"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for row in rows {"
            LINE "    _ {"
            LINE "      Value: {row.id}"
            LINE "      _ { Value: {row.id * 10} }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Table app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);
    test_assert(ecs_has_id(world, app, EcsOrderedChildren));

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 1000);
    for (int32_t i = 0; i < 1000; i ++) {
        RowData *row = ecs_vec_append_t(NULL, &rows, RowData);
        row->id = i + 1;
        row->label = ECS_CONST_CAST(char*, "label");
    }
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    ecs_entity_t before[1000];
    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            const Value *v = ecs_get_id(world, children.ids[i], value);
            test_assert(v != NULL);
            test_int(v->value, i + 1);
            before[i] = children.ids[i];
        }
    }

    RowData *elems = ecs_vec_first_t(&rows, RowData);
    RowData tmp = elems[1];
    elems[1] = elems[998];
    elems[998] = tmp;
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            int32_t expect = i == 1 ? 998 : i == 998 ? 1 : i;
            const Value *v = ecs_get_id(world, children.ids[i], value);
            test_assert(v != NULL);
            test_int(v->value, expect + 1);
            test_uint(children.ids[i], before[i]);
        }

        ecs_entity_t cell = 0;
        ecs_iter_t it = ecs_children(world, children.ids[1]);
        while (ecs_children_next(&it)) {
            test_int(it.count, 1);
            cell = it.entities[0];
        }
        test_assert(cell != 0);
        const Value *v = ecs_get_id(world, cell, value);
        test_assert(v != NULL);
        test_int(v->value, 9990);
    }

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_for_swap_reorders_w_static_siblings(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Table {"
            LINE "  mut rows: RowData[] = [{1, \"a\"}, {2, \"b\"}, {3, \"c\"}]"
            LINE "  flecs.core.OrderedChildren"
            LINE "  header {}"
            LINE "  for row in rows {"
            LINE "    \"r{row.id}\" {}"
            LINE "  }"
            LINE "  footer {}"
            LINE "}"
            LINE "Table app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);

    ecs_entity_t header = ecs_lookup(world, "app.header");
    ecs_entity_t footer = ecs_lookup(world, "app.footer");
    ecs_entity_t r1 = ecs_lookup(world, "app.r1");
    ecs_entity_t r2 = ecs_lookup(world, "app.r2");
    ecs_entity_t r3 = ecs_lookup(world, "app.r3");
    test_assert(header != 0);
    test_assert(footer != 0);
    test_assert(r1 != 0);
    test_assert(r2 != 0);
    test_assert(r3 != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 5);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], r1);
        test_uint(children.ids[2], r2);
        test_uint(children.ids[3], r3);
        test_uint(children.ids[4], footer);
    }

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 4);
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){3, ECS_CONST_CAST(char*, "c")};
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){2, ECS_CONST_CAST(char*, "b")};
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){1, ECS_CONST_CAST(char*, "a")};
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 5);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], r3);
        test_uint(children.ids[2], r2);
        test_uint(children.ids[3], r1);
        test_uint(children.ids[4], footer);
    }

    ecs_vec_get_t(&rows, RowData, 2)[0] =
        (RowData){4, ECS_CONST_CAST(char*, "d")};
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){1, ECS_CONST_CAST(char*, "a")};
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    ecs_entity_t r4 = ecs_lookup(world, "app.r4");
    test_assert(r4 != 0);
    test_uint(ecs_lookup(world, "app.r1"), r1);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 6);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], r3);
        test_uint(children.ids[2], r2);
        test_uint(children.ids[3], r4);
        test_uint(children.ids[4], r1);
        test_uint(children.ids[5], footer);
    }

    ecs_vec_remove_ordered_t(&rows, RowData, 1);
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    test_assert(!ecs_is_alive(world, r2));

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 5);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], r3);
        test_uint(children.ids[2], r4);
        test_uint(children.ids[3], r1);
        test_uint(children.ids[4], footer);
    }

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_for_swap_reorders_nested_for(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_i32_t shift;
    } Item;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Item" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"shift", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  mut items: Item[] = []"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for item in items {"
            LINE "    \"i{item.id}\" {"
            LINE "      flecs.core.OrderedChildren"
            LINE "      for j in 0..3 {"
            LINE "        \"c{(j + item.shift) % 3}\" {}"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "List app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "List.mut");
    test_assert(app != 0);
    test_assert(mut != 0);

    ecs_vec_t items;
    ecs_vec_init_t(NULL, &items, Item, 3);
    ecs_vec_append_t(NULL, &items, Item)[0] = (Item){1, 0};
    ecs_vec_append_t(NULL, &items, Item)[0] = (Item){2, 0};
    ecs_vec_append_t(NULL, &items, Item)[0] = (Item){3, 0};
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &items);

    ecs_entity_t i1 = ecs_lookup(world, "app.i1");
    ecs_entity_t i2 = ecs_lookup(world, "app.i2");
    ecs_entity_t i3 = ecs_lookup(world, "app.i3");
    test_assert(i1 != 0);
    test_assert(i2 != 0);
    test_assert(i3 != 0);

    ecs_entity_t c0 = ecs_lookup(world, "app.i2.c0");
    ecs_entity_t c1 = ecs_lookup(world, "app.i2.c1");
    ecs_entity_t c2 = ecs_lookup(world, "app.i2.c2");
    test_assert(c0 != 0);
    test_assert(c1 != 0);
    test_assert(c2 != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, i2);
        test_int(children.count, 3);
        test_uint(children.ids[0], c0);
        test_uint(children.ids[1], c1);
        test_uint(children.ids[2], c2);
    }

    ecs_vec_get_t(&items, Item, 0)[0] = (Item){3, 0};
    ecs_vec_get_t(&items, Item, 1)[0] = (Item){2, 1};
    ecs_vec_get_t(&items, Item, 2)[0] = (Item){1, 0};
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &items);

    test_uint(ecs_lookup(world, "app.i1"), i1);
    test_uint(ecs_lookup(world, "app.i2"), i2);
    test_uint(ecs_lookup(world, "app.i3"), i3);
    test_uint(ecs_lookup(world, "app.i2.c0"), c0);
    test_uint(ecs_lookup(world, "app.i2.c1"), c1);
    test_uint(ecs_lookup(world, "app.i2.c2"), c2);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 3);
        test_uint(children.ids[0], i3);
        test_uint(children.ids[1], i2);
        test_uint(children.ids[2], i1);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, i2);
        test_int(children.count, 3);
        test_uint(children.ids[0], c1);
        test_uint(children.ids[1], c2);
        test_uint(children.ids[2], c0);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, i1);
        test_int(children.count, 3);
        test_uint(children.ids[0], ecs_lookup(world, "app.i1.c0"));
        test_uint(children.ids[1], ecs_lookup(world, "app.i1.c1"));
        test_uint(children.ids[2], ecs_lookup(world, "app.i1.c2"));
    }

    ecs_vec_fini_t(NULL, &items, Item);
    ecs_fini(world);
}

void Reactivity_for_swap_reorders_nested_for_same_parent(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Table {"
            LINE "  mut rows: RowData[] = []"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for row in rows {"
            LINE "    for k in 0..2 {"
            LINE "      \"r{row.id}_{k}\" {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "Table app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 3);
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){1, ECS_CONST_CAST(char*, "a")};
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){2, ECS_CONST_CAST(char*, "b")};
    ecs_vec_append_t(NULL, &rows, RowData)[0] =
        (RowData){3, ECS_CONST_CAST(char*, "c")};
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    const char *names[] = {"r1_0", "r1_1", "r2_0", "r2_1", "r3_0", "r3_1"};
    ecs_entity_t e[6];
    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 6);
        for (int32_t i = 0; i < 6; i ++) {
            test_str(ecs_get_name(world, children.ids[i]), names[i]);
            e[i] = children.ids[i];
        }
    }

    ecs_vec_get_t(&rows, RowData, 0)[0] =
        (RowData){3, ECS_CONST_CAST(char*, "c")};
    ecs_vec_get_t(&rows, RowData, 2)[0] =
        (RowData){1, ECS_CONST_CAST(char*, "a")};
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 6);
        test_uint(children.ids[0], e[4]);
        test_uint(children.ids[1], e[5]);
        test_uint(children.ids[2], e[2]);
        test_uint(children.ids[3], e[3]);
        test_uint(children.ids[4], e[0]);
        test_uint(children.ids[5], e[1]);
    }

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_for_swap_reorders_template_instances(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    typedef struct {
        ecs_string_t value;
    } Text;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  prop id: i32 = 0"
            LINE "  prop label: string = \"\""
            LINE "  _ { Text: {\"{id}\"} }"
            LINE "  _ { Text: {label} }"
            LINE "}"
            LINE "template Table {"
            LINE "  mut rows: RowData[] = []"
            LINE "  for row in rows {"
            LINE "    \"r{row.id}\" { Row: {id: row.id, label: row.label} }"
            LINE "  }"
            LINE "}"
            LINE "Table app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);
    ecs_add_id(world, app, EcsOrderedChildren);

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 1000);
    for (int32_t i = 0; i < 1000; i ++) {
        RowData *row = ecs_vec_append_t(NULL, &rows, RowData);
        row->id = i + 1;
        row->label = ECS_CONST_CAST(char*, "label");
    }
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    ecs_entity_t before[1000];
    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            char name[16];
            ecs_os_snprintf(name, sizeof(name), "r%d", i + 1);
            test_str(ecs_get_name(world, children.ids[i]), name);
            before[i] = children.ids[i];
        }
    }

    RowData *elems = ecs_vec_first_t(&rows, RowData);
    RowData tmp = elems[1];
    elems[1] = elems[998];
    elems[998] = tmp;
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            int32_t expect = i == 1 ? 998 : i == 998 ? 1 : i;
            char name[16];
            ecs_os_snprintf(name, sizeof(name), "r%d", expect + 1);
            test_str(ecs_get_name(world, children.ids[i]), name);
            test_uint(children.ids[i], before[expect]);
        }
    }

    {
        ecs_entity_t r999 = ecs_lookup(world, "app.r999");
        test_uint(r999, before[998]);
        int32_t count = 0;
        bool found_id = false;
        ecs_iter_t it = ecs_children(world, r999);
        while (ecs_children_next(&it)) {
            for (int32_t i = 0; i < it.count; i ++) {
                const Text *t = ecs_get_id(world, it.entities[i], text);
                test_assert(t != NULL);
                if (!ecs_os_strcmp(t->value, "999")) {
                    found_id = true;
                }
                count ++;
            }
        }
        test_int(count, 2);
        test_bool(found_id, true);
    }

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_for_swap_reorders_in_script_scope(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Table {"
            LINE "  mut rows: RowData[] = []"
            LINE "}"
            LINE "template Row : parent Table {"
            LINE "  prop id: i32 = 0"
            LINE "  prop label: string = \"\""
            LINE "  _ { Text: {\"{id}\"} }"
            LINE "  _ { Text: {label} }"
            LINE "}"
            LINE "Table app {"
            LINE "  for row in app[Table.mut].rows {"
            LINE "    \"r{row.id}\" { Row: {id: row.id, label: row.label} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);
    ecs_add_id(world, app, EcsOrderedChildren);

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 1000);
    for (int32_t i = 0; i < 1000; i ++) {
        RowData *row = ecs_vec_append_t(NULL, &rows, RowData);
        row->id = i + 1;
        row->label = ECS_CONST_CAST(char*, "label");
    }
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    ecs_entity_t before[1000];
    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            char name[16];
            ecs_os_snprintf(name, sizeof(name), "r%d", i + 1);
            test_str(ecs_get_name(world, children.ids[i]), name);
            before[i] = children.ids[i];
        }
    }

    RowData *elems = ecs_vec_first_t(&rows, RowData);
    RowData tmp = elems[1];
    elems[1] = elems[998];
    elems[998] = tmp;
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 1000);
        for (int32_t i = 0; i < 1000; i ++) {
            int32_t expect = i == 1 ? 998 : i == 998 ? 1 : i;
            char name[16];
            ecs_os_snprintf(name, sizeof(name), "r%d", expect + 1);
            test_str(ecs_get_name(world, children.ids[i]), name);
            test_uint(children.ids[i], before[expect]);
        }
    }

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_for_swap_wo_ordered_children(void) {
    typedef struct {
        ecs_i32_t id;
        ecs_string_t label;
    } RowData;

    typedef struct {
        ecs_string_t value;
    } Text;

    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowData" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"label", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t text = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Text" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "@tree ChildOf"
            LINE "template Table {"
            LINE "  mut rows: RowData[] = []"
            LINE "  for row in rows {"
            LINE "    \"r{row.id}\" { Text: {row.label} }"
            LINE "  }"
            LINE "}"
            LINE "Table app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Table.mut");
    test_assert(app != 0);
    test_assert(mut != 0);

    ecs_vec_t rows;
    ecs_vec_init_t(NULL, &rows, RowData, 10);
    for (int32_t i = 0; i < 10; i ++) {
        RowData *row = ecs_vec_append_t(NULL, &rows, RowData);
        row->id = i + 1;
        row->label = ECS_CONST_CAST(char*, i == 1 ? "b" : i == 8 ? "i" : "x");
    }
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    ecs_entity_t r2 = ecs_lookup(world, "app.r2");
    ecs_entity_t r9 = ecs_lookup(world, "app.r9");
    test_assert(r2 != 0);
    test_assert(r9 != 0);
    test_int(ecs_count_id(world, ecs_childof(app)), 10);

    RowData *elems = ecs_vec_first_t(&rows, RowData);
    RowData tmp = elems[1];
    elems[1] = elems[8];
    elems[8] = tmp;
    ecs_set_id(world, app, mut, ECS_SIZEOF(ecs_vec_t), &rows);

    test_assert(!ecs_has_id(world, app, EcsOrderedChildren));
    test_uint(ecs_lookup(world, "app.r2"), r2);
    test_uint(ecs_lookup(world, "app.r9"), r9);
    test_int(ecs_count_id(world, ecs_childof(app)), 10);
    test_str(ecs_get_id(world, r2, text) ?
        ((const Text*)ecs_get_id(world, r2, text))->value : NULL, "b");
    test_str(ecs_get_id(world, r9, text) ?
        ((const Text*)ecs_get_id(world, r9, text))->value : NULL, "i");

    ecs_vec_fini_t(NULL, &rows, RowData);
    ecs_fini(world);
}

void Reactivity_template_more_than_64_consts_memoized(void) {
    typedef struct {
        ecs_i64_t value;
    } Out;

    ecs_world_t *world = ecs_init();

    ecs_entity_t out = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Out" }),
        .members = {
            {"value", ecs_id(ecs_i64_t)}
        }
    });

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ out }},
        .events = { EcsOnSet },
        .callback = reactivity_const_on_set,
        .ctx = &count
    });

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&buf, "template T {\n  mut heads: i64[] = [0");
    for (int32_t i = 1; i < 100; i ++) {
        ecs_strbuf_appendstr(&buf, ", 0");
    }
    ecs_strbuf_appendstr(&buf, "]\n  const mux = heads\n");
    for (int32_t i = 0; i < 100; i ++) {
        ecs_strbuf_append(&buf,
            "  const s%d = mux[%d]\n"
            "  const p%d = s%d + 1\n"
            "  e%d { Out: {p%d} }\n", i, i, i, i, i, i);
    }
    ecs_strbuf_appendstr(&buf, "}\nT inst\n");
    char *code = ecs_strbuf_get(&buf);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    ecs_os_free(code);
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    ecs_entity_t mut = ecs_lookup(world, "T.mut");
    test_assert(inst != 0);
    test_assert(mut != 0);
    test_int(ecs_get_type_info(world, mut)->size, ECS_SIZEOF(ecs_vec_t));

    ecs_entity_t e[100];
    for (int32_t i = 0; i < 100; i ++) {
        char name[16];
        ecs_os_snprintf(name, sizeof(name), "inst.e%d", i);
        e[i] = ecs_lookup(world, name);
        test_assert(e[i] != 0);
        const Out *o = ecs_get_id(world, e[i], out);
        test_assert(o != NULL);
        test_int(o->value, 1);
    }

    ecs_i64_t heads[100] = {0};
    ecs_vec_t vec = { .array = heads, .count = 100, .size = 100 };
    int32_t indices[] = {0, 1, 31, 62, 63, 64, 90, 99};
    for (int32_t k = 0; k < 8; k ++) {
        int32_t i = indices[k];
        heads[i] = i + 10;
        count = 0;
        ecs_set_id(world, inst, mut, ECS_SIZEOF(ecs_vec_t), &vec);
        test_int(count, 1);
        const Out *o = ecs_get_id(world, e[i], out);
        test_assert(o != NULL);
        test_int(o->value, i + 11);
    }

    count = 0;
    ecs_set_id(world, inst, mut, ECS_SIZEOF(ecs_vec_t), &vec);
    test_int(count, 0);

    for (int32_t i = 0; i < 100; i ++) {
        const Out *o = ecs_get_id(world, e[i], out);
        test_assert(o != NULL);
        test_int(o->value, heads[i] + 1);
    }

    ecs_fini(world);
}

void Reactivity_template_more_than_64_consts_chain(void) {
    typedef struct {
        ecs_i64_t value;
    } Out;

    typedef struct {
        ecs_i32_t a;
        ecs_i32_t b;
    } Muts;

    ecs_world_t *world = ecs_init();

    ecs_entity_t out = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Out" }),
        .members = {
            {"value", ecs_id(ecs_i64_t)}
        }
    });

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ out }},
        .events = { EcsOnSet },
        .callback = reactivity_const_on_set,
        .ctx = &count
    });

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendstr(&buf,
        "template T {\n  mut a: i32 = 0\n  mut b: i32 = 0\n");
    for (int32_t i = 0; i < 70; i ++) {
        ecs_strbuf_append(&buf, "  const pad%d = b + %d\n", i, i);
    }
    ecs_strbuf_appendstr(&buf,
        "  const x = a % 2\n"
        "  const y = x + 10\n"
        "  ex { Out: {y} }\n"
        "  const z = pad69 * 2\n"
        "  ez { Out: {z} }\n"
        "}\nT inst\n");
    char *code = ecs_strbuf_get(&buf);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    ecs_os_free(code);
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t inst = ecs_lookup(world, "inst");
    ecs_entity_t mut = ecs_lookup(world, "T.mut");
    ecs_entity_t ex = ecs_lookup(world, "inst.ex");
    ecs_entity_t ez = ecs_lookup(world, "inst.ez");
    test_assert(inst != 0);
    test_assert(mut != 0);
    test_assert(ex != 0);
    test_assert(ez != 0);
    test_int(ecs_get_type_info(world, mut)->size, ECS_SIZEOF(Muts));

    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 10);
    test_int(((const Out*)ecs_get_id(world, ez, out))->value, 138);

    count = 0;
    ecs_set_id(world, inst, mut, ECS_SIZEOF(Muts), &(Muts){2, 0});
    test_int(count, 0);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 10);

    count = 0;
    ecs_set_id(world, inst, mut, ECS_SIZEOF(Muts), &(Muts){3, 0});
    test_int(count, 1);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 11);
    test_int(((const Out*)ecs_get_id(world, ez, out))->value, 138);

    count = 0;
    ecs_set_id(world, inst, mut, ECS_SIZEOF(Muts), &(Muts){3, 1});
    test_int(count, 1);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 11);
    test_int(((const Out*)ecs_get_id(world, ez, out))->value, 140);

    ecs_fini(world);
}

void Reactivity_more_than_64_consts_memoized(void) {
    typedef struct {
        ecs_i64_t value;
    } Out;

    typedef struct {
        ecs_i32_t v;
    } Value;

    ecs_world_t *world = ecs_init();

    ecs_entity_t out = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Out" }),
        .members = {
            {"value", ecs_id(ecs_i64_t)}
        }
    });

    ecs_entity_t value = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Value" }),
        .members = {
            {"v", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_entity_t source_b = ecs_entity(world, { .name = "source_b" });
    ecs_set_id(world, source, value, ECS_SIZEOF(Value), &(Value){0});
    ecs_set_id(world, source_b, value, ECS_SIZEOF(Value), &(Value){0});

    int32_t count = 0;
    ecs_observer(world, {
        .query.terms = {{ out }},
        .events = { EcsOnSet },
        .callback = reactivity_const_on_set,
        .ctx = &count
    });

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int32_t i = 0; i < 70; i ++) {
        ecs_strbuf_append(&buf, "const pad%d = source_b[Value].v + %d\n", i, i);
    }
    ecs_strbuf_appendstr(&buf,
        "const x = source[Value].v % 2\n"
        "const y = x + 10\n"
        "ex { Out: {y} }\n"
        "const z = pad69 * 2\n"
        "ez { Out: {z} }\n");
    char *code = ecs_strbuf_get(&buf);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code
    });
    ecs_os_free(code);
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t ex = ecs_lookup(world, "ex");
    ecs_entity_t ez = ecs_lookup(world, "ez");
    test_assert(ex != 0);
    test_assert(ez != 0);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 10);
    test_int(((const Out*)ecs_get_id(world, ez, out))->value, 138);

    count = 0;
    ecs_set_id(world, source, value, ECS_SIZEOF(Value), &(Value){2});
    test_int(count, 0);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 10);

    count = 0;
    ecs_set_id(world, source, value, ECS_SIZEOF(Value), &(Value){3});
    test_int(count, 1);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 11);
    test_int(((const Out*)ecs_get_id(world, ez, out))->value, 138);

    count = 0;
    ecs_set_id(world, source_b, value, ECS_SIZEOF(Value), &(Value){1});
    test_int(count, 1);
    test_int(((const Out*)ecs_get_id(world, ex, out))->value, 11);
    test_int(((const Out*)ecs_get_id(world, ez, out))->value, 140);

    ecs_fini(world);
}

void Reactivity_for_from_empty_keeps_declaration_order(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  mut depth: i32 = 0"
            LINE "  flecs.core.OrderedChildren"
            LINE "  header {}"
            LINE "  for d in 0..depth {"
            LINE "    \"guide_{d}\" {}"
            LINE "  }"
            LINE "  footer {}"
            LINE "}"
            LINE "Row app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Row.mut");
    ecs_entity_t header = ecs_lookup(world, "app.header");
    ecs_entity_t footer = ecs_lookup(world, "app.footer");
    test_assert(app != 0);
    test_assert(mut != 0);
    test_assert(header != 0);
    test_assert(footer != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 2);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], footer);
    }

    int32_t depth = 2;
    ecs_set_id(world, app, mut, ECS_SIZEOF(int32_t), &depth);

    ecs_entity_t g0 = ecs_lookup(world, "app.guide_0");
    ecs_entity_t g1 = ecs_lookup(world, "app.guide_1");
    test_assert(g0 != 0);
    test_assert(g1 != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 4);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], g0);
        test_uint(children.ids[2], g1);
        test_uint(children.ids[3], footer);
    }

    depth = 0;
    ecs_set_id(world, app, mut, ECS_SIZEOF(int32_t), &depth);
    depth = 1;
    ecs_set_id(world, app, mut, ECS_SIZEOF(int32_t), &depth);

    g0 = ecs_lookup(world, "app.guide_0");
    test_assert(g0 != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 3);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], g0);
        test_uint(children.ids[2], footer);
    }

    ecs_fini(world);
}

void Reactivity_if_branch_keeps_declaration_order(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  mut shown: bool = false"
            LINE "  flecs.core.OrderedChildren"
            LINE "  header {}"
            LINE "  if shown {"
            LINE "    on {}"
            LINE "  } else {"
            LINE "    off {}"
            LINE "  }"
            LINE "  footer {}"
            LINE "}"
            LINE "Row app"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t app = ecs_lookup(world, "app");
    ecs_entity_t mut = ecs_lookup(world, "Row.mut");
    ecs_entity_t header = ecs_lookup(world, "app.header");
    ecs_entity_t footer = ecs_lookup(world, "app.footer");
    ecs_entity_t off = ecs_lookup(world, "app.off");
    test_assert(app != 0);
    test_assert(mut != 0);
    test_assert(header != 0);
    test_assert(footer != 0);
    test_assert(off != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 3);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], off);
        test_uint(children.ids[2], footer);
    }

    bool shown = true;
    ecs_set_id(world, app, mut, ECS_SIZEOF(bool), &shown);

    ecs_entity_t on = ecs_lookup(world, "app.on");
    test_assert(on != 0);
    test_assert(ecs_lookup(world, "app.off") == 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 3);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], on);
        test_uint(children.ids[2], footer);
    }

    shown = false;
    ecs_set_id(world, app, mut, ECS_SIZEOF(bool), &shown);

    off = ecs_lookup(world, "app.off");
    test_assert(off != 0);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, app);
        test_int(children.count, 3);
        test_uint(children.ids[0], header);
        test_uint(children.ids[1], off);
        test_uint(children.ids[2], footer);
    }

    ecs_fini(world);
}

void Reactivity_pair_component_read(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value;
    } Label;

    ecs_entity_t ecs_id(Label) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t target = ecs_entity(world, { .name = "target" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  prop e: entity = 0"
            LINE "  Label: {e[(flecs.core.Identifier, flecs.core.Name)].value}"
            LINE "}"
            LINE "Row row(e: target)"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t row = ecs_lookup(world, "row");
    test_assert(row != 0);
    test_str(ecs_get(world, row, Label)->value, "target");

    ecs_set_name(world, target, "renamed");
    test_str(ecs_get(world, row, Label)->value, "renamed");

    ecs_fini(world);
}

void Reactivity_query_loop_pair_read_child_created_w_name(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value;
    } Label;

    ecs_entity_t ecs_id(Label) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity(world, { .name = "a", .parent = parent });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  prop e: entity = 0"
            LINE "  Label: {e[(flecs.core.Identifier, flecs.core.Name)].value}"
            LINE "}"
            LINE "rows {"
            LINE "  query q { (flecs.core.ChildOf, parent) }"
            LINE "  for k in q {"
            LINE "    Row(e: k)"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t rows = ecs_lookup(world, "rows");
    test_assert(rows != 0);

    ecs_entity(world, { .name = "b", .parent = parent });

    int32_t count = 0;
    bool found_a = false, found_b = false;
    ecs_iter_t it = ecs_children(world, rows);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            const Label *l = ecs_get(world, it.entities[i], Label);
            test_assert(l != NULL);
            test_assert(l->value != NULL);
            if (!ecs_os_strcmp(l->value, "a")) found_a = true;
            if (!ecs_os_strcmp(l->value, "b")) found_b = true;
            count ++;
        }
    }

    test_int(count, 2);
    test_bool(found_a, true);
    test_bool(found_b, true);

    ecs_fini(world);
}

static int reactivity_read_calls = 0;

static void reactivity_read_mass(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = *(ecs_entity_t*)argv[0].ptr;
    ecs_entity_t mass = (ecs_entity_t)(uintptr_t)ctx->ctx;
    reactivity_read_calls ++;
    ecs_function_read(ctx, e, mass);
    const Mass *m = ecs_get_id(ctx->world, e, mass);
    *(ecs_f32_t*)result->ptr = m ? m->value : 0;
}

static int reactivity_dead_reads = 0;

static void reactivity_read_mass_alive(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = *(ecs_entity_t*)argv[0].ptr;
    ecs_entity_t mass = (ecs_entity_t)(uintptr_t)ctx->ctx;
    if (!ecs_is_alive(ctx->world, e)) {
        reactivity_dead_reads ++;
        *(ecs_f32_t*)result->ptr = -1;
        return;
    }

    ecs_function_read_has(ctx, e, mass);
    ecs_function_read(ctx, e, mass);
    const Mass *m = ecs_get_id(ctx->world, e, mass);
    *(ecs_f32_t*)result->ptr = m ? m->value : 0;
}

static void reactivity_count_mass(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)argv;
    ecs_id_t mass = *(const ecs_id_t*)ctx->ctx;
    ecs_function_read(ctx, 0, mass);
    ecs_f32_t total = 0;
    ecs_iter_t it = ecs_each_id(ctx->world, mass);
    while (ecs_each_next(&it)) {
        const Mass *m = ecs_field_w_size(&it, sizeof(Mass), 0);
        for (int32_t i = 0; i < it.count; i ++) {
            total += m[i].value;
        }
    }
    *(ecs_f32_t*)result->ptr = total;
}

static void reactivity_id_count(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    ecs_entity_t e = *(ecs_entity_t*)argv[0].ptr;
    ecs_function_read_has(ctx, e, EcsWildcard);
    const ecs_type_t *type = ecs_get_type(ctx->world, e);
    *(ecs_i32_t*)result->ptr = type ? type->count : 0;
}

void Reactivity_reactive_function_call(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const e: entity = src"
            LINE "out { Mass: {mass_of(e)} }"
    });
    test_assert(script != 0);

    ecs_entity_t out = ecs_lookup(world, "out");
    test_assert(out != 0);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 10);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){20});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 20);
    test_assert(ecs_lookup(world, "out") == out);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){30});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 30);

    ecs_fini(world);
}

void Reactivity_non_reactive_function_call_not_reevaluated(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const e: entity = src"
            LINE "out { Mass: {mass_of(e)} }"
    });
    test_assert(script != 0);

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 10);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){20});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 10);

    ecs_fini(world);
}

void Reactivity_reactive_function_call_only_reevaluates_call(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){2});

    reactivity_read_calls = 0;
    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const ea: entity = a"
            LINE "const eb: entity = b"
            LINE "out_a { Mass: {mass_of(ea)} }"
            LINE "out_b { Mass: {mass_of(eb)} }"
    });
    test_assert(script != 0);
    test_int(reactivity_read_calls, 2);

    ecs_entity_t out_a = ecs_lookup(world, "out_a");
    ecs_entity_t out_b = ecs_lookup(world, "out_b");

    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){20});
    test_int(reactivity_read_calls, 3);
    test_int(((const Mass*)ecs_get_id(world, out_a, mass))->value, 1);
    test_int(((const Mass*)ecs_get_id(world, out_b, mass))->value, 20);

    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){10});
    test_int(reactivity_read_calls, 4);
    test_int(((const Mass*)ecs_get_id(world, out_a, mass))->value, 10);
    test_int(((const Mass*)ecs_get_id(world, out_b, mass))->value, 20);

    ecs_fini(world);
}

void Reactivity_reactive_function_call_follows_argument(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){2});

    ecs_entity_t var = ecs_mut_var(world, {
        .name = "target",
        .type = ecs_id(ecs_entity_t),
        .value = &a
    });
    test_assert(var != 0);

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "out { Mass: {mass_of(target)} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 1);

    EcsScriptMutVar *mv = ecs_ensure(world, var, EcsScriptMutVar);
    *(ecs_entity_t*)mv->value.ptr = b;
    ecs_modified(world, var, EcsScriptMutVar);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 2);

    reactivity_read_calls = 0;
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){10});
    test_int(reactivity_read_calls, 0);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 2);

    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){20});
    test_int(reactivity_read_calls, 1);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 20);

    ecs_fini(world);
}

void Reactivity_reactive_function_read_any_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t total = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Total" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "total_mass",
        .return_type = ecs_id(ecs_f32_t),
        .callback = reactivity_count_mass,
        .ctx = &mass,
        .reactive = true
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){1});

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = "out { Total: {total_mass()} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, total))->value, 1);

    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){2});
    test_int(((const Mass*)ecs_get_id(world, out, total))->value, 3);

    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){11});
    test_int(((const Mass*)ecs_get_id(world, out, total))->value, 13);

    ecs_delete(world, b);
    test_int(((const Mass*)ecs_get_id(world, out, total))->value, 11);

    ecs_fini(world);
}

void Reactivity_reactive_function_read_has_wildcard(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "id_count",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_id_count,
        .reactive = true
    });

    ecs_entity_t tag_a = ecs_entity(world, { .name = "TagA" });
    ecs_entity_t tag_b = ecs_entity(world, { .name = "TagB" });
    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_add_id(world, src, tag_a);
    int32_t base = ecs_get_type(world, src)->count;

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const e: entity = src"
            LINE "out { Mass: {id_count(e)} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, base);

    ecs_add_id(world, src, tag_b);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, base + 1);

    ecs_remove_id(world, src, tag_a);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, base);

    ecs_fini(world);
}

void Reactivity_user_function_dynamic_read(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){10});

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "fn mass_of(e: entity) -> f32 {"
            LINE "  e.has(Mass) ? e[Mass].value * 2 : 0"
            LINE "}"
            LINE "const e: entity = src"
            LINE "out { Mass: {mass_of(e)} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_assert(out != 0);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 20);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){15});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 30);

    ecs_remove_id(world, src, mass);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 0);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){4});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 8);

    ecs_fini(world);
}

void Reactivity_user_function_calls_reactive_function(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){10});

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "fn double(e: entity) -> f32 {"
            LINE "  mass_of(e) * 2"
            LINE "}"
            LINE "fn quad(e: entity) -> f32 {"
            LINE "  double(e) * 2"
            LINE "}"
            LINE "const e: entity = src"
            LINE "out { Mass: {quad(e)} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 40);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){3});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 12);

    ecs_fini(world);
}

void Reactivity_user_function_static_read_not_dynamic(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){10});

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "fn plain(v: f32) -> f32 {"
            LINE "  v * 2"
            LINE "}"
            LINE "fn src_mass() -> f32 {"
            LINE "  src[Mass].value"
            LINE "}"
            LINE "out { Mass: {plain(src_mass())} }"
    });

    ecs_entity_t plain = ecs_lookup(world, "plain");
    ecs_entity_t src_mass = ecs_lookup(world, "src_mass");
    test_assert(plain != 0);
    test_assert(src_mass != 0);
    test_bool(ecs_get(world, plain, EcsScriptFunction)->reactive, false);
    test_bool(ecs_get(world, src_mass, EcsScriptFunction)->reactive, false);

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 20);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){7});
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 14);

    ecs_fini(world);
}

void Reactivity_has_method_w_id_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t src = ecs_entity(world, { .name = "src" });

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const e: entity = src"
            LINE "const c: id = Tag"
            LINE "out { Mass: {e.has(c) ? 1 : 0} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 0);

    ecs_add_id(world, src, tag);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 1);

    ecs_remove_id(world, src, tag);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 0);

    ecs_fini(world);
}

void Reactivity_name_method_follows_rename(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t label = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {{"text", ecs_id(ecs_string_t)}}
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const e: entity = src"
            LINE "out { Label: {e.name()} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_str(*(char**)ecs_get_id(world, out, label), "src");

    ecs_set_name(world, src, "renamed");
    test_str(*(char**)ecs_get_id(world, out, label), "renamed");

    ecs_fini(world);
}

void Reactivity_path_method_follows_parent_rename(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t label = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {{"text", ecs_id(ecs_string_t)}}
    });

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_entity_t child = ecs_entity(world, { .name = "child", .parent = parent });

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const e: entity = parent.child"
            LINE "out { Label: {e.path()} }"
    });

    ecs_entity_t out = ecs_lookup(world, "out");
    test_str(*(char**)ecs_get_id(world, out, label), "parent.child");

    ecs_set_name(world, parent, "base");
    test_str(*(char**)ecs_get_id(world, out, label), "base.child");

    ecs_add_pair(world, child, EcsChildOf, other);
    test_str(*(char**)ecs_get_id(world, out, label), "other.child");

    ecs_fini(world);
}

void Reactivity_reactive_function_call_in_template(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){2});

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Show {"
            LINE "  prop target: entity = 0"
            LINE "  Mass: {mass_of(target)}"
            LINE "}"
            LINE "Show show_a(target: a)"
            LINE "Show show_b(target: b)"
    });

    ecs_entity_t show_a = ecs_lookup(world, "show_a");
    ecs_entity_t show_b = ecs_lookup(world, "show_b");
    test_int(((const Mass*)ecs_get_id(world, show_a, mass))->value, 1);
    test_int(((const Mass*)ecs_get_id(world, show_b, mass))->value, 2);

    reactivity_read_calls = 0;
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){10});
    test_int(reactivity_read_calls, 1);
    test_int(((const Mass*)ecs_get_id(world, show_a, mass))->value, 10);
    test_int(((const Mass*)ecs_get_id(world, show_b, mass))->value, 2);

    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){20});
    test_int(reactivity_read_calls, 2);
    test_int(((const Mass*)ecs_get_id(world, show_a, mass))->value, 10);
    test_int(((const Mass*)ecs_get_id(world, show_b, mass))->value, 20);

    ecs_fini(world);
}

void Reactivity_reactive_function_call_in_for(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){2});

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const list: entity[] = [a, b]"
            LINE "for i in 0..2 {"
            LINE "  \"out_{i}\" { Mass: {mass_of(list[i])} }"
            LINE "}"
    });

    ecs_entity_t out_0 = ecs_lookup(world, "out_0");
    ecs_entity_t out_1 = ecs_lookup(world, "out_1");
    test_int(((const Mass*)ecs_get_id(world, out_0, mass))->value, 1);
    test_int(((const Mass*)ecs_get_id(world, out_1, mass))->value, 2);

    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){20});
    test_int(((const Mass*)ecs_get_id(world, out_0, mass))->value, 1);
    test_int(((const Mass*)ecs_get_id(world, out_1, mass))->value, 20);
    test_assert(ecs_lookup(world, "out_1") == out_1);

    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){10});
    test_int(((const Mass*)ecs_get_id(world, out_0, mass))->value, 10);
    test_int(((const Mass*)ecs_get_id(world, out_1, mass))->value, 20);

    ecs_fini(world);
}

void Reactivity_reactive_function_call_in_async_not_tracked(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){1});

    ecs_entity_t var = ecs_mut_var(world, {
        .name = "seen",
        .type = ecs_id(ecs_f32_t),
        .value = &(ecs_f32_t){0}
    });
    test_assert(var != 0);

    reactivity_read_calls = 0;
    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "async {"
            LINE "  const e: entity = src"
            LINE "  seen = mass_of(e)"
            LINE "}"
    });

    ecs_progress(world, 0);
    test_int(reactivity_read_calls, 1);
    test_int(*(ecs_f32_t*)ecs_get(world, var, EcsScriptMutVar)->value.ptr, 1);

    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){5});
    ecs_progress(world, 0);
    test_int(reactivity_read_calls, 1);
    test_int(*(ecs_f32_t*)ecs_get(world, var, EcsScriptMutVar)->value.ptr, 1);

    ecs_fini(world);
}

void Reactivity_instance_updates_after_parent_instance(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_function(world, {
        .name = "mass_of",
        .return_type = ecs_id(ecs_f32_t),
        .params = {{ .name = "e", .type = ecs_id(ecs_entity_t) }},
        .callback = reactivity_read_mass_alive,
        .ctx = (void*)(uintptr_t)mass,
        .reactive = true
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, a, mass, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, b, mass, sizeof(Mass), &(Mass){2});

    ecs_entity_t var = ecs_mut_var(world, {
        .name = "target",
        .type = ecs_id(ecs_entity_t),
        .value = &a
    });
    test_assert(var != 0);

    ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            "template Inner {\n"
            "  prop e: entity = 0\n"
            "  Mass: {mass_of(e)}\n"
            "}\n"
            "template Outer {\n"
            "  Inner inner(e: target)\n"
            "}\n"
            "Outer outer\n"
    });

    ecs_entity_t inner = ecs_lookup(world, "outer.inner");
    test_assert(inner != 0);
    test_int(((const Mass*)ecs_get_id(world, inner, mass))->value, 1);

    reactivity_dead_reads = 0;
    EcsScriptMutVar *mv = ecs_get_mut(world, var, EcsScriptMutVar);
    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_delete(stage, a);
    *(ecs_entity_t*)mv->value.ptr = b;
    ecs_modified(stage, var, EcsScriptMutVar);
    ecs_readonly_end(world);

    test_int(reactivity_dead_reads, 0);
    test_int(((const Mass*)ecs_get_id(world, inner, mass))->value, 2);

    ecs_fini(world);
}

void Reactivity_reactive_function_read_pair_target_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t target = ecs_new(world);
    ecs_id_t pair = ecs_pair(mass, target);
    ecs_entity_t src = ecs_new(world);
    ecs_set_id(world, src, pair, sizeof(Mass), &(Mass){1});

    ecs_function(world, {
        .name = "total_mass",
        .return_type = ecs_id(ecs_f32_t),
        .callback = reactivity_count_mass,
        .ctx = &pair,
        .reactive = true
    });

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .code = "out { Mass: {total_mass()} }"
    }) != 0);
    ecs_entity_t out = ecs_lookup(world, "out");
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 1);

    ecs_delete(world, target);
    test_bool(ecs_is_alive(world, target), false);
    test_int(((const Mass*)ecs_get_id(world, out, mass))->value, 0);

    ecs_fini(world);
}

void Reactivity_dyn_has_reads_same_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity(world, { .name = "C" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");
    ecs_entity_t c = ecs_lookup(world, "C");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_entity_t y = ecs_entity(world, { .name = "y" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : e?[C] ? 3 : 0"
            LINE "  child { Kind: {k} }"
            LINE "}"
            LINE "tx { T: {x} }"
            LINE "ty { T: {y} }"
    });
    test_assert(script != 0);

    ecs_entity_t cx = ecs_lookup(world, "tx.child");
    ecs_entity_t cy = ecs_lookup(world, "ty.child");
    test_assert(cx != 0);
    test_assert(cy != 0);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_add_id(world, x, c);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 3);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 2);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 1);

    ecs_add_id(world, y, b);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 2);

    ecs_remove_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 2);

    ecs_remove_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 3);

    ecs_remove_id(world, x, c);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 2);

    ecs_remove_id(world, y, b);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_fini(world);
}

void Reactivity_dyn_has_and_value_reads_same_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ECS_TAG(world, Tag);

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_set_id(world, x, position, sizeof(Position), &(Position){1, 2});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  child { Position: {e[Position].x, e?[Tag] ? 1 : 0} }"
            LINE "}"
            LINE "t { T: {x} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    {
        const Position *p = ecs_get_id(world, child, position);
        test_int(p->x, 1);
        test_int(p->y, 0);
    }

    ecs_set_id(world, x, position, sizeof(Position), &(Position){5, 2});
    {
        const Position *p = ecs_get_id(world, child, position);
        test_int(p->x, 5);
        test_int(p->y, 0);
    }

    ecs_add(world, x, Tag);
    {
        const Position *p = ecs_get_id(world, child, position);
        test_int(p->x, 5);
        test_int(p->y, 1);
    }

    ecs_set_id(world, x, position, sizeof(Position), &(Position){7, 2});
    {
        const Position *p = ecs_get_id(world, child, position);
        test_int(p->x, 7);
        test_int(p->y, 1);
    }

    ecs_remove(world, x, Tag);
    {
        const Position *p = ecs_get_id(world, child, position);
        test_int(p->x, 7);
        test_int(p->y, 0);
    }

    ecs_fini(world);
}

void Reactivity_dyn_reads_share_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t b = ecs_lookup(world, "B");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_entity_t y = ecs_entity(world, { .name = "y" });
    ecs_entity_t z = ecs_entity(world, { .name = "z" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
            LINE "  child { Kind: {k} }"
            LINE "}"
            LINE "tx { T: {x} }"
    });
    test_assert(script != 0);

    ecs_entity_t tmpl = ecs_lookup(world, "T");
    test_assert(tmpl != 0);

    int32_t count_x = 0;
    ecs_iter_t it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count_x ++;
            }
        }
    }
    test_int(count_x, 2);

    int32_t total_x = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total_x += it.count;
    }

    ecs_entity_t ty = ecs_entity(world, { .name = "ty" });
    ecs_set_id(world, ty, tmpl, sizeof(ecs_entity_t), &y);
    ecs_entity_t tz = ecs_entity(world, { .name = "tz" });
    ecs_set_id(world, tz, tmpl, sizeof(ecs_entity_t), &z);

    int32_t count_xyz = 0;
    it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count_xyz ++;
            }
        }
    }
    test_int(count_xyz, 2);

    int32_t total_xyz = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total_xyz += it.count;
    }
    test_int(total_xyz, total_x);

    ecs_entity_t cy = ecs_lookup(world, "ty.child");
    ecs_entity_t cz = ecs_lookup(world, "tz.child");
    test_assert(cy != 0);
    test_assert(cz != 0);

    ecs_add_id(world, z, b);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, cz, kind), 2);

    ecs_add_id(world, y, b);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 2);
    test_int(*(const int32_t*)ecs_get_id(world, cz, kind), 2);

    ecs_fini(world);
}

void Reactivity_dyn_reads_instance_delete_releases_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });

    int32_t count_before = 0;
    ecs_iter_t it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_before += it.count;
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
            LINE "  child { Kind: {k} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t tmpl = ecs_lookup(world, "T");
    test_assert(tmpl != 0);

    int32_t count_script = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_script += it.count;
    }

    ecs_entity_t t1 = ecs_entity(world, { .name = "t1" });
    ecs_set_id(world, t1, tmpl, sizeof(ecs_entity_t), &x);
    ecs_entity_t t2 = ecs_entity(world, { .name = "t2" });
    ecs_set_id(world, t2, tmpl, sizeof(ecs_entity_t), &x);

    ecs_entity_t c2 = ecs_lookup(world, "t2.child");
    test_assert(c2 != 0);

    int32_t count_instances = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_instances += it.count;
    }
    test_assert(count_instances > count_script);

    ecs_delete(world, t1);

    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 2);

    ecs_delete(world, t2);

    int32_t count_after = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_after += it.count;
    }
    test_int(count_after, count_script);

    ecs_add_id(world, x, a);
    ecs_remove_id(world, x, b);

    ecs_delete(world, script);

    count_after = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_after += it.count;
    }
    test_int(count_after, count_before);

    ecs_fini(world);
}

void Reactivity_dyn_reads_script_delete_releases_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "Items" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t items = ecs_lookup(world, "Items");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_add_id(world, x, items);

    int32_t count_before = 0;
    ecs_iter_t it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_before += it.count;
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { Items }"
            LINE "for e in q {"
            LINE "  \"m_{e.name()}\" { Kind: {e?[A] ? 1 : 0} }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t m = ecs_lookup(world, "m_x");
    test_assert(m != 0);
    test_int(*(const int32_t*)ecs_get_id(world, m, kind), 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, m, kind), 1);

    ecs_delete(world, script);

    int32_t count_after = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        count_after += it.count;
    }
    test_int(count_after, count_before);

    ecs_remove_id(world, x, a);

    ecs_fini(world);
}

void Reactivity_dyn_reads_prop_retarget(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_entity_t y = ecs_entity(world, { .name = "y" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
            LINE "  child { Kind: {k} }"
            LINE "}"
            LINE "t { T: {x} }"
    });
    test_assert(script != 0);

    ecs_entity_t tmpl = ecs_lookup(world, "T");
    ecs_entity_t t = ecs_lookup(world, "t");
    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(tmpl != 0);
    test_assert(t != 0);
    test_assert(child != 0);

    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 2);

    ecs_set_id(world, t, tmpl, sizeof(ecs_entity_t), &y);
    test_uint(ecs_lookup(world, "t.child"), child);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 0);

    ecs_add_id(world, y, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 1);

    ecs_remove_id(world, y, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 0);

    ecs_set_id(world, t, tmpl, sizeof(ecs_entity_t), &x);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 1);

    ecs_remove_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 2);

    ecs_fini(world);
}

void Reactivity_dyn_reads_observed_entity_deleted(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t a = ecs_lookup(world, "A");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_entity_t y = ecs_entity(world, { .name = "y" });
    ecs_add_id(world, x, a);
    ecs_add_id(world, y, a);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
            LINE "  child { Kind: {k} }"
            LINE "}"
            LINE "tx { T: {x} }"
            LINE "ty { T: {y} }"
    });
    test_assert(script != 0);

    ecs_entity_t cx = ecs_lookup(world, "tx.child");
    ecs_entity_t cy = ecs_lookup(world, "ty.child");
    test_assert(cx != 0);
    test_assert(cy != 0);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 1);

    ecs_delete(world, x);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 1);

    ecs_entity_t x2 = ecs_new(world);
    ecs_add_id(world, x2, a);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 1);

    ecs_remove_id(world, y, a);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_fini(world);
}

void Reactivity_dyn_has_read_inherited(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t a = ecs_entity(world, { .name = "A" });
    ecs_add_pair(world, a, EcsOnInstantiate, EcsInherit);

    ecs_entity_t base = ecs_entity(world, { .name = "base" });
    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_add_pair(world, x, EcsIsA, base);

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  child { Kind: {e?[A] ? 1 : 0} }"
            LINE "}"
            LINE "t { T: {x} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 0);

    ecs_add_id(world, base, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 1);

    ecs_remove_id(world, base, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, child, kind), 1);

    ecs_fini(world);
}

void Reactivity_dyn_has_read_pair_wildcard_shared(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt_a = ecs_entity(world, { .name = "TgtA" });
    ecs_entity_t tgt_b = ecs_entity(world, { .name = "TgtB" });

    ecs_entity_t x = ecs_entity(world, { .name = "x" });
    ecs_entity_t y = ecs_entity(world, { .name = "y" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  child { Kind: {e.target(Rel) == TgtA ? 1 : e.target(Rel) == TgtB ? 2 : 0} }"
            LINE "}"
            LINE "tx { T: {x} }"
            LINE "ty { T: {y} }"
    });
    test_assert(script != 0);

    ecs_entity_t cx = ecs_lookup(world, "tx.child");
    ecs_entity_t cy = ecs_lookup(world, "ty.child");
    test_assert(cx != 0);
    test_assert(cy != 0);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_add_pair(world, x, rel, tgt_a);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 0);

    ecs_add_pair(world, y, rel, tgt_b);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 2);

    ecs_remove_pair(world, x, rel, tgt_a);
    test_int(*(const int32_t*)ecs_get_id(world, cx, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, cy, kind), 2);

    ecs_fini(world);
}

void Reactivity_dyn_reads_template_delete_removes_observers(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop e: entity = 0"
            LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
            LINE "  child { Kind: {k} }"
            LINE "}"
            LINE "t1 { T: {x} }"
            LINE "t2 { T: {x} }"
    });
    test_assert(script != 0);

    ecs_entity_t tmpl = ecs_lookup(world, "T");
    test_assert(tmpl != 0);
    ecs_entity_t c1 = ecs_lookup(world, "t1.child");
    test_assert(c1 != 0);

    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 2);

    ecs_entity_t observers[8];
    int32_t count = 0;
    ecs_iter_t it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                test_assert(count < 8);
                observers[count ++] = it.entities[i];
            }
        }
    }
    test_int(count, 2);

    ecs_delete(world, tmpl);
    test_assert(!ecs_is_alive(world, tmpl));

    int32_t i;
    for (i = 0; i < count; i ++) {
        test_assert(!ecs_is_alive(world, observers[i]));
    }

    ecs_add_id(world, x, a);
    ecs_remove_id(world, x, b);
    ecs_remove_id(world, x, a);

    ecs_fini(world);
}

void Reactivity_dyn_reads_template_redefine(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });

    const char *code_ab =
        HEAD "template T {"
        LINE "  prop e: entity = 0"
        LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
        LINE "  child { Kind: {k} }"
        LINE "}";

    const char *code_b =
        HEAD "template T {"
        LINE "  prop e: entity = 0"
        LINE "  const k = e?[B] ? 2 : 0"
        LINE "  child { Kind: {k} }"
        LINE "}";

    test_assert(ecs_script_run_w_desc(world, "s1", code_ab, &ir_desc, NULL) == 0);

    ecs_entity_t tmpl = ecs_lookup(world, "T");
    test_assert(tmpl != 0);

    ecs_entity_t t1 = ecs_entity(world, { .name = "t1" });
    ecs_set_id(world, t1, tmpl, sizeof(ecs_entity_t), &x);
    ecs_entity_t t2 = ecs_entity(world, { .name = "t2" });
    ecs_set_id(world, t2, tmpl, sizeof(ecs_entity_t), &x);

    int32_t total_ab = 0;
    ecs_iter_t it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total_ab += it.count;
    }

    int32_t count = 0;
    it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count ++;
            }
        }
    }
    test_int(count, 2);

    test_assert(ecs_script_run_w_desc(world, "s2", code_b, &ir_desc, NULL) == 0);
    test_uint(ecs_lookup(world, "T"), tmpl);

    count = 0;
    it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count ++;
            }
        }
    }
    test_int(count, 1);

    ecs_entity_t c1 = ecs_lookup(world, "t1.child");
    ecs_entity_t c2 = ecs_lookup(world, "t2.child");
    test_assert(c1 != 0);
    test_assert(c2 != 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 0);
    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 2);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 2);
    ecs_remove_id(world, x, a);
    ecs_remove_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 0);

    test_assert(ecs_script_run_w_desc(world, "s3", code_ab, &ir_desc, NULL) == 0);
    test_assert(ecs_script_run_w_desc(world, "s4", code_ab, &ir_desc, NULL) == 0);
    test_uint(ecs_lookup(world, "T"), tmpl);

    count = 0;
    it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count ++;
            }
        }
    }
    test_int(count, 2);

    int32_t total = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total += it.count;
    }
    test_int(total, total_ab);

    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 2);
    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 1);

    ecs_delete(world, t1);
    ecs_delete(world, t2);

    count = 0;
    it = ecs_children(world, tmpl);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count ++;
            }
        }
    }
    test_int(count, 0);

    ecs_fini(world);
}

void Reactivity_dyn_reads_script_update_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity(world, { .name = "B" });
    ecs_entity_t a = ecs_lookup(world, "A");
    ecs_entity_t b = ecs_lookup(world, "B");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });

    const char *code_ok =
        HEAD "template T {"
        LINE "  prop e: entity = 0"
        LINE "  const k = e?[A] ? 1 : e?[B] ? 2 : 0"
        LINE "  child { Kind: {k} }"
        LINE "}"
        LINE "t1 { T: {x} }"
        LINE "\"m_x\" { Kind: {x?[A] ? 1 : x?[B] ? 2 : 0} }";

    int32_t total_before = 0;
    ecs_iter_t it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total_before += it.count;
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code = code_ok
    });
    test_assert(script != 0);

    int32_t total_ok = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total_ok += it.count;
    }
    test_assert(total_ok > total_before);

    ecs_log_set_level(-4);
    test_assert(ecs_script_update(world, script, 0,
        "template T {\n  prop e: entity = 0\n") != 0);
    test_assert(ecs_script_update(world, script, 0,
        HEAD "t1 { Unknown: {} }") != 0);
    ecs_log_set_level(-1);

    test_int(ecs_script_update(world, script, 0, code_ok), 0);

    int32_t total = 0;
    it = ecs_each_id(world, EcsObserver);
    while (ecs_each_next(&it)) {
        total += it.count;
    }
    test_int(total, total_ok);

    ecs_entity_t c1 = ecs_lookup(world, "t1.child");
    ecs_entity_t m = ecs_lookup(world, "m_x");
    test_assert(c1 != 0);
    test_assert(m != 0);

    ecs_add_id(world, x, b);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 2);
    test_int(*(const int32_t*)ecs_get_id(world, m, kind), 2);
    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, m, kind), 1);

    ecs_remove_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 2);
    test_int(*(const int32_t*)ecs_get_id(world, m, kind), 2);

    ecs_fini(world);
}

void Reactivity_dyn_reads_two_templates_same_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t kind = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Kind" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity(world, { .name = "A" });
    ecs_entity_t a = ecs_lookup(world, "A");

    ecs_entity_t x = ecs_entity(world, { .name = "x" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T1 {"
            LINE "  prop e: entity = 0"
            LINE "  child { Kind: {e?[A] ? 1 : 0} }"
            LINE "}"
            LINE "template T2 {"
            LINE "  prop e: entity = 0"
            LINE "  child { Kind: {e?[A] ? 2 : 0} }"
            LINE "}"
            LINE "t1 { T1: {x} }"
            LINE "t2 { T2: {x} }"
    });
    test_assert(script != 0);

    ecs_entity_t tmpl1 = ecs_lookup(world, "T1");
    ecs_entity_t tmpl2 = ecs_lookup(world, "T2");
    test_assert(tmpl1 != 0);
    test_assert(tmpl2 != 0);

    int32_t count1 = 0;
    ecs_iter_t it = ecs_children(world, tmpl1);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count1 ++;
            }
        }
    }
    test_int(count1, 1);

    int32_t count2 = 0;
    it = ecs_children(world, tmpl2);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            if (ecs_has_id(world, it.entities[i], EcsObserver)) {
                count2 ++;
            }
        }
    }
    test_int(count2, 1);

    ecs_entity_t c1 = ecs_lookup(world, "t1.child");
    ecs_entity_t c2 = ecs_lookup(world, "t2.child");
    test_assert(c1 != 0);
    test_assert(c2 != 0);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 0);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c1, kind), 1);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 2);

    ecs_delete(world, tmpl1);
    ecs_remove_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 0);

    ecs_add_id(world, x, a);
    test_int(*(const int32_t*)ecs_get_id(world, c2, kind), 2);

    ecs_fini(world);
}

void Reactivity_template_ref_modified_on_world_from_system_reevaluates(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){10});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Panel {"
            LINE "  child { Position: {source[Mass].value, 0} }"
            LINE "}"
            LINE "Panel instance()"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "instance.child");
    test_assert(child != 0);
    const Position *p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 10);

    reactivity_sys_target = source;
    reactivity_sys_component = mass;
    reactivity_sys_done = false;
    ECS_SYSTEM(world, ReactivityModifiedOnWorldFromSystem, EcsOnUpdate, 0);

    ecs_progress(world, 0);

    child = ecs_lookup(world, "instance.child");
    test_assert(child != 0);
    p = ecs_get_id(world, child, position);
    test_assert(p != NULL);
    test_int(p->x, 30);

    ecs_fini(world);
}

void Reactivity_template_rerun_by_other_script_keeps_children(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t src = ecs_entity(world, { .name = "src" });
    ecs_set_id(world, src, mass, sizeof(Mass), &(Mass){5});

    ecs_entity_t ui = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "ui" }),
        .code =
            HEAD "template Panel {"
            LINE "  if src[Mass].value > 10 {"
            LINE "    big {}"
            LINE "  } else {"
            LINE "    small {}"
            LINE "  }"
            LINE "}"
            LINE "Panel panel()"
    });
    test_assert(ui != 0);
    test_assert(ecs_lookup(world, "panel.small") != 0);

    ecs_entity_t scene = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "scene" }),
        .code =
            HEAD "src { Mass: {20} }"
    });
    test_assert(scene != 0);

    ecs_entity_t big = ecs_lookup(world, "panel.big");
    test_assert(big != 0);
    test_assert(!ecs_has_pair(world, big, ecs_id(EcsScript), scene));

    test_int(0, ecs_script_update(world, scene, 0,
        HEAD "src { Mass: {20} }"
        LINE "other {}"));

    test_assert(ecs_is_alive(world, big));
    test_uint(ecs_lookup(world, "panel.big"), big);

    ecs_fini(world);
}

static int reactivity_error_count = 0;

static void reactivity_error_count_callback(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)file;
    (void)line;
    (void)msg;
    if (level <= -3) {
        reactivity_error_count ++;
    }
}

void Reactivity_template_rerun_of_deleted_entity_row(void) {
    ecs_os_set_api_defaults();
    ecs_os_api_t os_api = ecs_os_api;
    os_api.log_ = reactivity_error_count_callback;
    ecs_os_set_api(&os_api);
    reactivity_error_count = 0;

    ecs_world_t *world = ecs_init();

    ecs_entity_t leaf_val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "LeafVal" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t item_val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "ItemVal" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t row_val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "RowVal" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });
    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_add_id(world, a, tag);
    ecs_set_id(world, a, leaf_val, sizeof(Mass), &(Mass){1});
    ecs_set_id(world, a, item_val, sizeof(Mass), &(Mass){1});
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, b, row_val, sizeof(Mass), &(Mass){1});

    ecs_entity_t ui = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "ui" }),
        .code =
            HEAD "template Leaf {"
            LINE "  prop e: entity = 0"
            LINE "  const v = e[LeafVal].value"
            LINE "}"
            LINE "template Row {"
            LINE "  prop e: entity = 0"
            LINE "  prop src: entity = 0"
            LINE "  \"r_{e.name()}_{src[RowVal].value}\" {}"
            LINE "  Leaf leaf(e: e)"
            LINE "}"
            LINE "template Item {"
            LINE "  prop e: entity = 0"
            LINE "  const v = e[ItemVal].value"
            LINE "  Row row(e: e, src: b)"
            LINE "}"
            LINE "template List {"
            LINE "  query items { Tag }"
            LINE "  for k in items {"
            LINE "    Item \"item_{k.name()}\"(e: k)"
            LINE "  }"
            LINE "}"
            LINE "List list()"
    });
    test_assert(ui != 0);
    test_assert(ecs_lookup(world, "list.item_a.row.leaf") != 0);
    test_assert(ecs_get(world, ui, EcsScript)->error == NULL);

    ecs_readonly_begin(world, false);
    ecs_world_t *stage = ecs_get_stage(world, 0);
    ecs_set_id(stage, a, leaf_val, sizeof(Mass), &(Mass){2});
    ecs_set_id(stage, a, item_val, sizeof(Mass), &(Mass){2});
    ecs_delete(stage, a);
    ecs_set_id(stage, b, row_val, sizeof(Mass), &(Mass){2});
    ecs_readonly_end(world);

    test_assert(ecs_lookup(world, "list.item_a") == 0);
    test_assert(ecs_get(world, ui, EcsScript)->error == NULL);
    test_int(reactivity_error_count, 0);

    ecs_fini(world);
}

void Reactivity_query_member_value_term(void) {
    typedef struct {
        ecs_entity_t e;
    } Step;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Step) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Step" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        },
        .create_member_entities = true
    });

    ecs_entity_t tgt = ecs_entity(world, { .name = "tgt" });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });
    ecs_entity_t a = ecs_entity(world, { .name = "a" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query q { (Step.e, tgt) }"
            LINE "if q {"
            LINE "  found {}"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    test_assert(ecs_lookup(world, "found") == 0);

    ecs_set(world, a, Step, {tgt});
    test_assert(ecs_lookup(world, "found") != 0);

    ecs_set(world, a, Step, {other});
    test_assert(ecs_lookup(world, "found") == 0);

    ecs_set(world, a, Step, {tgt});
    test_assert(ecs_lookup(world, "found") != 0);

    ecs_remove(world, a, Step);
    test_assert(ecs_lookup(world, "found") == 0);

    ecs_fini(world);
}

void Reactivity_query_member_value_term_bound_loop_var(void) {
    typedef struct {
        ecs_entity_t e;
    } Step;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Step) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Step" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        },
        .create_member_entities = true
    });

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });
    ecs_entity_t t1 = ecs_entity(world, { .name = "t1" });
    ecs_entity_t t2 = ecs_entity(world, { .name = "t2" });
    ecs_add_id(world, t1, tag);
    ecs_add_id(world, t2, tag);
    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set(world, a, Step, {t1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "query targets { Tag }"
            LINE "for t in targets {"
            LINE "  query q { (Step.e, $t) }"
            LINE "  if q {"
            LINE "    \"m_{t.name()}\" {}"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    test_assert(ecs_lookup(world, "m_t1") != 0);
    test_assert(ecs_lookup(world, "m_t2") == 0);

    ecs_set(world, b, Step, {t2});
    test_assert(ecs_lookup(world, "m_t1") != 0);
    test_assert(ecs_lookup(world, "m_t2") != 0);

    ecs_remove(world, a, Step);
    test_assert(ecs_lookup(world, "m_t1") == 0);
    test_assert(ecs_lookup(world, "m_t2") != 0);

    ecs_delete(world, b);
    test_assert(ecs_lookup(world, "m_t1") == 0);
    test_assert(ecs_lookup(world, "m_t2") == 0);

    ecs_fini(world);
}

void Reactivity_lookup_root_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t found = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Found" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  const root: entity = 0"
            LINE "  child { Found: {root.lookup(\"a\")} }"
            LINE "}"
            LINE "t { T: {} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), a);

    ecs_delete(world, a);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_entity_t a2 = ecs_entity(world, { .name = "a" });
    test_assert(a2 != a);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), a2);

    ecs_set_name(world, a2, "b");
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_set_name(world, a2, "a");
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), a2);

    ecs_fini(world);
}

void Reactivity_lookup_child_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t found = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Found" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t q = ecs_entity(world, { .name = "q" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  const root: entity = 0"
            LINE "  child { Found: {root.lookup(\"p.c\")} }"
            LINE "}"
            LINE "t { T: {} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_entity_t c = ecs_entity(world, { .name = "c", .parent = p });
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), c);

    ecs_add_pair(world, c, EcsChildOf, q);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_add_pair(world, c, EcsChildOf, p);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), c);

    ecs_set_name(world, p, "r");
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_set_name(world, p, "p");
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), c);

    ecs_delete(world, c);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_fini(world);
}

void Reactivity_lookup_from_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t found = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Found" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t p = ecs_entity(world, { .name = "p" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop scope: entity = 0"
            LINE "  child { Found: {scope.lookup(\"c\")} }"
            LINE "}"
            LINE "t { T: {p} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_entity_t c = ecs_entity(world, { .name = "c", .parent = p });
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), c);

    ecs_delete(world, c);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_fini(world);
}

void Reactivity_lookup_in_function(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t found = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Found" }),
        .members = {
            {"e", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "fn find(path: string) -> entity {"
            LINE "  const root: entity = 0"
            LINE "  root.lookup(path)"
            LINE "}"
            LINE "template T {"
            LINE "  child { Found: {find(\"a\")} }"
            LINE "}"
            LINE "t { T: {} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), a);

    ecs_delete(world, a);
    test_uint(*(const ecs_entity_t*)ecs_get_id(world, child, found), 0);

    ecs_fini(world);
}

static int Reactivity_count_calls = 0;

static void Reactivity_count_call(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    Reactivity_count_calls ++;
    *(int32_t*)result->ptr = 0;
}

void Reactivity_root_query_loop_not_reevaluated_by_own_observers(void) {
    ecs_world_t *world = ecs_init();

    Reactivity_count_calls = 0;

    ecs_function(world, {
        .name = "count_call",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Reactivity_count_call,
        .reactive = true
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  query roots {"
            LINE "    !(flecs.core.ChildOf, *), !flecs.script.ConstVar,"
            LINE "    !flecs.script.MutVar, ?flecs.core.Prefab, ?flecs.core.Disabled"
            LINE "  }"
            LINE "  for k in roots {"
            LINE "    const c = count_call()"
            LINE "    if k.name() == \"a\" {"
            LINE "      child {}"
            LINE "    }"
            LINE "  }"
            LINE "}"
            LINE "a {}"
            LINE "t { T: {} }"
    });
    test_assert(script != 0);
    test_assert(ecs_lookup(world, "t.child") != 0);

    ecs_query_t *q = ecs_query(world, {
        .expr = "!(ChildOf, *), !flecs.script.ConstVar, "
            "!flecs.script.MutVar, ?Prefab, ?Disabled"
    });
    test_assert(q != NULL);
    int32_t roots = ecs_query_count(q).entities;
    ecs_query_fini(q);

    test_int(Reactivity_count_calls, roots);

    ecs_fini(world);
}

static void Reactivity_count_matches(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    const char *expr = *(const char**)argv[0].ptr;
    ecs_function_read_query(ctx, expr);
    ecs_query_t *q = ecs_query(ctx->world, { .expr = expr });
    *(int32_t*)result->ptr = q ? ecs_query_count(q).entities : 0;
    if (q) {
        ecs_query_fini(q);
    }
}

void Reactivity_function_reads_query(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);
    ECS_TAG(world, Other);

    ecs_entity_t count = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Count" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_function(world, {
        .name = "count_matches",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{ .name = "expr", .type = ecs_id(ecs_string_t) }},
        .callback = Reactivity_count_matches,
        .reactive = true
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  child { Count: {count_matches(\"Tag, !Other\")} }"
            LINE "}"
            LINE "t { T: {} }"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 0);

    ecs_entity_t a = ecs_new_w(world, Tag);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 1);

    ecs_entity_t b = ecs_new_w(world, Tag);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 2);

    ecs_add(world, a, Other);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 1);

    ecs_remove(world, a, Other);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 2);

    ecs_delete(world, b);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 1);

    ecs_remove(world, a, Tag);
    test_int(*(const int32_t*)ecs_get_id(world, child, count), 0);

    ecs_fini(world);
}

void Reactivity_query_loop_read_component_set_later(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template Row {"
            LINE "  prop target: entity = 0"
            LINE "  Val: {target[Mass].value + 1}"
            LINE "}"
            LINE "rows {"
            LINE "  query q { Tag }"
            LINE "  for k in q {"
            LINE "    Row(target: k)"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t rows = ecs_lookup(world, "rows");
    test_assert(rows != 0);

    ecs_log_set_level(-4);
    ecs_entity_t e = ecs_new_w(world, Tag);
    ecs_set_id(world, e, mass, sizeof(int32_t), &(int32_t){10});

    int32_t count = 0;
    ecs_iter_t it = ecs_children(world, rows);
    while (ecs_children_next(&it)) {
        int32_t i;
        for (i = 0; i < it.count; i ++) {
            const int32_t *v = ecs_get_id(world, it.entities[i], val);
            test_assert(v != NULL);
            test_int(*v, 11);
            count ++;
        }
    }

    test_int(count, 1);

    ecs_fini(world);
}

void Reactivity_template_prop_has_component_added_later(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Tag);

    ecs_entity_t val = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Val" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template T {"
            LINE "  prop target: entity = 0"
            LINE "  out { Val: {target?[Tag] ? 1 : 0} }"
            LINE "}"
            LINE "t { T: {e} }"
    });
    test_assert(script != 0);

    ecs_entity_t out = ecs_lookup(world, "t.out");
    test_assert(out != 0);
    test_int(*(const int32_t*)ecs_get_id(world, out, val), 0);

    ecs_add(world, e, Tag);
    test_int(*(const int32_t*)ecs_get_id(world, out, val), 1);

    ecs_remove(world, e, Tag);
    test_int(*(const int32_t*)ecs_get_id(world, out, val), 0);

    ecs_fini(world);
}

void Reactivity_script_reload_keeps_export_mut_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t state = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "state" }),
        .code =
            HEAD "colony {"
            LINE "  export mut age: f32 = 0"
            LINE "}"
    });
    test_assert(state != 0);

    test_int(0, ecs_mut_var_set_t(world, "colony.age", ecs_f32_t, {500}));

    test_int(0, ecs_script_reload(world, state,
        HEAD "colony {"
        LINE "  export mut age: f32 = 0"
        LINE "}"
        LINE "foo {}"));

    test_int(ecs_mut_var_get_t(world, "colony.age", ecs_f32_t), 500);

    ecs_fini(world);
}

void Reactivity_script_reset_resets_export_mut_value(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t state = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "state" }),
        .code =
            HEAD "colony {"
            LINE "  export mut age: f32 = 10"
            LINE "}"
            LINE "foo { Position: {colony.age, 0} }"
    });
    test_assert(state != 0);

    test_int(0, ecs_mut_var_set_t(world, "colony.age", ecs_f32_t, {500}));

    ecs_entity_t foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    test_int(ecs_get(world, foo, Position)->x, 500);

    test_int(0, ecs_script_reset(world, state,
        HEAD "colony {"
        LINE "  export mut age: f32 = 10"
        LINE "}"
        LINE "foo { Position: {colony.age, 0} }"));

    test_int(ecs_mut_var_get_t(world, "colony.age", ecs_f32_t), 10);
    foo = ecs_lookup(world, "foo");
    test_assert(foo != 0);
    test_int(ecs_get(world, foo, Position)->x, 10);

    ecs_fini(world);
}

void Reactivity_for_entity_vector_insert_keeps_items(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .type = ecs_id(ecs_entity_t)
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });
    ecs_entity_t editing = ecs_entity(world, { .name = "Editing" });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_entity_t c = ecs_entity(world, { .name = "c" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, ids);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 2);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = a;
        e[1] = b;
        ecs_modified_id(world, source, ids);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for e in source[Ids] {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_a, item_b;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        item_a = children.ids[0];
        item_b = children.ids[1];
        const ecs_entity_t *r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);
    }

    ecs_add_id(world, item_b, editing);

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 3);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = c;
        e[1] = a;
        e[2] = b;
        ecs_modified_id(world, source, ids);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        ecs_entity_t item_c = children.ids[0];
        test_assert(item_c != item_a);
        test_assert(item_c != item_b);
        test_uint(children.ids[1], item_a);
        test_uint(children.ids[2], item_b);

        const ecs_entity_t *r = ecs_get_id(world, item_c, ref);
        test_assert(r != NULL);
        test_uint(*r, c);
        r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);

        test_assert(!ecs_has_id(world, item_c, editing));
        test_assert(!ecs_has_id(world, item_a, editing));
        test_assert(ecs_has_id(world, item_b, editing));
    }

    ecs_fini(world);
}

void Reactivity_for_entity_vector_reorder_moves_items(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .type = ecs_id(ecs_entity_t)
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_entity_t c = ecs_entity(world, { .name = "c" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, ids);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 3);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = a;
        e[1] = b;
        e[2] = c;
        ecs_modified_id(world, source, ids);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for e in source[Ids] {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_a, item_b, item_c;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        item_a = children.ids[0];
        item_b = children.ids[1];
        item_c = children.ids[2];
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = c;
        e[1] = a;
        e[2] = b;
        ecs_modified_id(world, source, ids);
    }

    test_assert(ecs_is_alive(world, item_a));
    test_assert(ecs_is_alive(world, item_b));
    test_assert(ecs_is_alive(world, item_c));

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_c);
        test_uint(children.ids[1], item_a);
        test_uint(children.ids[2], item_b);

        const ecs_entity_t *r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);
        r = ecs_get_id(world, item_c, ref);
        test_assert(r != NULL);
        test_uint(*r, c);
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = b;
        e[1] = c;
        e[2] = a;
        ecs_modified_id(world, source, ids);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_b);
        test_uint(children.ids[1], item_c);
        test_uint(children.ids[2], item_a);

        const ecs_entity_t *r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);
        r = ecs_get_id(world, item_c, ref);
        test_assert(r != NULL);
        test_uint(*r, c);
    }

    ecs_fini(world);
}

void Reactivity_for_entity_array_reorder_moves_items(void) {
    typedef struct {
        ecs_entity_t values[3];
    } Ids;

    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .members = {{"values", ecs_id(ecs_entity_t), .count = 3}}
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_entity_t c = ecs_entity(world, { .name = "c" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{a, b, c}});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for e in source[Ids].values {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);
    test_int(ecs_count_id(world, ref), 3);

    ecs_entity_t items[3] = {0};
    {
        ecs_iter_t it = ecs_each_id(world, ref);
        while (ecs_each_next(&it)) {
            for (int32_t j = 0; j < it.count; j ++) {
                const ecs_entity_t *r = ecs_get_id(world, it.entities[j], ref);
                if (*r == a) items[0] = it.entities[j];
                if (*r == b) items[1] = it.entities[j];
                if (*r == c) items[2] = it.entities[j];
            }
        }
    }
    test_assert(items[0] != 0);
    test_assert(items[1] != 0);
    test_assert(items[2] != 0);

    ecs_set_id(world, source, ids, sizeof(Ids), &(Ids){{c, a, b}});
    test_int(ecs_count_id(world, ref), 3);

    {
        const ecs_entity_t *r = ecs_get_id(world, items[0], ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, items[1], ref);
        test_assert(r != NULL);
        test_uint(*r, b);
        r = ecs_get_id(world, items[2], ref);
        test_assert(r != NULL);
        test_uint(*r, c);
    }

    ecs_fini(world);
}

void Reactivity_for_entity_vector_replace_deletes_item(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .type = ecs_id(ecs_entity_t)
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_entity_t c = ecs_entity(world, { .name = "c" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, ids);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 2);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = a;
        e[1] = b;
        ecs_modified_id(world, source, ids);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for e in source[Ids] {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_a, item_b;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        item_a = children.ids[0];
        item_b = children.ids[1];
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[1] = c;
        ecs_modified_id(world, source, ids);
    }

    test_assert(ecs_is_alive(world, item_a));
    test_assert(!ecs_is_alive(world, item_b));

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        test_uint(children.ids[0], item_a);
        ecs_entity_t item_c = children.ids[1];
        test_assert(item_c != item_b);

        const ecs_entity_t *r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_c, ref);
        test_assert(r != NULL);
        test_uint(*r, c);
    }

    ecs_fini(world);
}

void Reactivity_for_entity_vector_duplicate_entities(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .type = ecs_id(ecs_entity_t)
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, ids);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 3);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = a;
        e[1] = a;
        e[2] = b;
        ecs_modified_id(world, source, ids);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for e in source[Ids] {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_a1, item_a2, item_b;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        item_a1 = children.ids[0];
        item_a2 = children.ids[1];
        item_b = children.ids[2];
        test_assert(item_a1 != item_a2);

        const ecs_entity_t *r = ecs_get_id(world, item_a1, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_a2, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = b;
        e[1] = a;
        e[2] = a;
        ecs_modified_id(world, source, ids);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_b);
        test_uint(children.ids[1], item_a1);
        test_uint(children.ids[2], item_a2);
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 2);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = a;
        e[1] = b;
        ecs_modified_id(world, source, ids);
    }

    test_assert(ecs_is_alive(world, item_a1));
    test_assert(!ecs_is_alive(world, item_a2));
    test_assert(ecs_is_alive(world, item_b));

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        test_uint(children.ids[0], item_a1);
        test_uint(children.ids[1], item_b);
    }

    ecs_fini(world);
}

void Reactivity_for_entity_vector_null_element_uses_index(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ids = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Ids" }),
        .type = ecs_id(ecs_entity_t)
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, ids);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 2);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = 0;
        e[1] = a;
        ecs_modified_id(world, source, ids);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for e in source[Ids] {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_null, item_a;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        item_null = children.ids[0];
        item_a = children.ids[1];

        const ecs_entity_t *r = ecs_get_id(world, item_null, ref);
        test_assert(r != NULL);
        test_uint(*r, 0);
        r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_vec_set_count_t(NULL, v, ecs_entity_t, 3);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = 0;
        e[1] = b;
        e[2] = a;
        ecs_modified_id(world, source, ids);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_null);
        ecs_entity_t item_b = children.ids[1];
        test_assert(item_b != item_null);
        test_assert(item_b != item_a);
        test_uint(children.ids[2], item_a);

        const ecs_entity_t *r = ecs_get_id(world, item_null, ref);
        test_assert(r != NULL);
        test_uint(*r, 0);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);
        r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, ids);
        ecs_entity_t *e = ecs_vec_first_t(v, ecs_entity_t);
        e[0] = a;
        e[1] = b;
        e[2] = 0;
        ecs_modified_id(world, source, ids);
    }

    test_assert(!ecs_is_alive(world, item_null));
    test_assert(ecs_is_alive(world, item_a));

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_a);
        ecs_entity_t item_null_2 = children.ids[2];
        test_assert(item_null_2 != item_null);

        const ecs_entity_t *r = ecs_get_id(world, item_null_2, ref);
        test_assert(r != NULL);
        test_uint(*r, 0);
    }

    ecs_fini(world);
}

void Reactivity_for_vector_insert_keys_by_index(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t values = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, values);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, values);
        ecs_vec_set_count_t(NULL, v, ecs_i32_t, 2);
        ecs_i32_t *e = ecs_vec_first_t(v, ecs_i32_t);
        e[0] = 1;
        e[1] = 2;
        ecs_modified_id(world, source, values);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for v in source[Values] {"
            LINE "    _ { Pos: {v} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_0, item_1;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        item_0 = children.ids[0];
        item_1 = children.ids[1];
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, values);
        ecs_vec_set_count_t(NULL, v, ecs_i32_t, 3);
        ecs_i32_t *e = ecs_vec_first_t(v, ecs_i32_t);
        e[0] = 3;
        e[1] = 1;
        e[2] = 2;
        ecs_modified_id(world, source, values);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_0);
        test_uint(children.ids[1], item_1);
        ecs_entity_t item_2 = children.ids[2];
        test_assert(item_2 != item_0);
        test_assert(item_2 != item_1);

        const ecs_i32_t *x = ecs_get_id(world, item_0, pos);
        test_assert(x != NULL);
        test_int(*x, 3);
        x = ecs_get_id(world, item_1, pos);
        test_assert(x != NULL);
        test_int(*x, 1);
        x = ecs_get_id(world, item_2, pos);
        test_assert(x != NULL);
        test_int(*x, 2);
    }

    ecs_fini(world);
}

void Reactivity_for_vector_remove_keeps_children_of_named_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t values = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, values);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, values);
        ecs_vec_set_count_t(NULL, v, ecs_i32_t, 3);
        ecs_i32_t *e = ecs_vec_first_t(v, ecs_i32_t);
        e[0] = 1;
        e[1] = 2;
        e[2] = 3;
        ecs_modified_id(world, source, values);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for v in source[Values] {"
            LINE "    \"r{v}\" {"
            LINE "      flecs.core.OrderedChildren"
            LINE "      _ { Pos: {v} }"
            LINE "      for i in 0..2 {"
            LINE "        _ { Pos: {i} }"
            LINE "      }"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t r3 = ecs_lookup(world, "list.r3");
    test_assert(r3 != 0);
    ecs_entity_t ids[3];
    {
        ecs_entities_t children = ecs_get_ordered_children(world, r3);
        test_int(children.count, 3);
        ecs_os_memcpy_n(ids, children.ids, ecs_entity_t, 3);
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, values);
        ecs_vec_set_count_t(NULL, v, ecs_i32_t, 2);
        ecs_i32_t *e = ecs_vec_first_t(v, ecs_i32_t);
        e[0] = 1;
        e[1] = 3;
        ecs_modified_id(world, source, values);
    }

    test_assert(ecs_lookup(world, "list.r2") == 0);
    test_uint(ecs_lookup(world, "list.r3"), r3);
    {
        ecs_entities_t children = ecs_get_ordered_children(world, r3);
        test_int(children.count, 3);
        test_uint(children.ids[0], ids[0]);
        test_uint(children.ids[1], ids[1]);
        test_uint(children.ids[2], ids[2]);
    }

    {
        const ecs_i32_t *x = ecs_get_id(world, ids[0], pos);
        test_assert(x != NULL);
        test_int(*x, 3);
        x = ecs_get_id(world, ids[1], pos);
        test_assert(x != NULL);
        test_int(*x, 0);
        x = ecs_get_id(world, ids[2], pos);
        test_assert(x != NULL);
        test_int(*x, 1);
    }

    ecs_fini(world);
}

void Reactivity_for_vector_remove_keeps_first_child_of_repeated_named_parent(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t values = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Values" }),
        .type = ecs_id(ecs_i32_t)
    });
    ecs_entity_t pos = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Pos" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, values);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, values);
        ecs_vec_set_count_t(NULL, v, ecs_i32_t, 3);
        ecs_i32_t *e = ecs_vec_first_t(v, ecs_i32_t);
        e[0] = 1;
        e[1] = 2;
        e[2] = 1;
        ecs_modified_id(world, source, values);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  for v in source[Values] {"
            LINE "    \"r{v}\" {"
            LINE "      flecs.core.OrderedChildren"
            LINE "      _ { Pos: {v} }"
            LINE "    }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t r1 = ecs_lookup(world, "list.r1");
    test_assert(r1 != 0);
    ecs_entity_t child_0, child_1;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, r1);
        test_int(children.count, 2);
        child_0 = children.ids[0];
        child_1 = children.ids[1];
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, values);
        ecs_vec_set_count_t(NULL, v, ecs_i32_t, 2);
        ecs_i32_t *e = ecs_vec_first_t(v, ecs_i32_t);
        e[0] = 2;
        e[1] = 1;
        ecs_modified_id(world, source, values);
    }

    test_uint(ecs_lookup(world, "list.r1"), r1);
    {
        ecs_entities_t children = ecs_get_ordered_children(world, r1);
        test_int(children.count, 1);
        test_uint(children.ids[0], child_0);
    }
    test_assert(!ecs_is_alive(world, child_1));

    const ecs_i32_t *x = ecs_get_id(world, child_0, pos);
    test_assert(x != NULL);
    test_int(*x, 1);

    ecs_fini(world);
}

void Reactivity_for_struct_w_entity_vector_insert_keys_by_index(void) {
    typedef struct {
        ecs_entity_t e;
    } Elem;

    ecs_world_t *world = ecs_init();

    ecs_entity_t elem = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Elem" }),
        .members = {{"e", ecs_id(ecs_entity_t)}}
    });
    ecs_entity_t elems = ecs_vector(world, {
        .entity = ecs_entity(world, { .name = "Elems" }),
        .type = elem
    });
    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_entity_t c = ecs_entity(world, { .name = "c" });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_add_id(world, source, elems);
    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, elems);
        ecs_vec_set_count_t(NULL, v, Elem, 2);
        Elem *e = ecs_vec_first_t(v, Elem);
        e[0].e = a;
        e[1].e = b;
        ecs_modified_id(world, source, elems);
    }

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "list {"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for el in source[Elems] {"
            LINE "    _ { Ref: {el.e} }"
            LINE "  }"
            LINE "}"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    test_assert(list != 0);

    ecs_entity_t item_0, item_1;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        item_0 = children.ids[0];
        item_1 = children.ids[1];
    }

    {
        ecs_vec_t *v = ecs_get_mut_id(world, source, elems);
        ecs_vec_set_count_t(NULL, v, Elem, 3);
        Elem *e = ecs_vec_first_t(v, Elem);
        e[0].e = c;
        e[1].e = a;
        e[2].e = b;
        ecs_modified_id(world, source, elems);
    }

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        test_uint(children.ids[0], item_0);
        test_uint(children.ids[1], item_1);

        const ecs_entity_t *r = ecs_get_id(world, item_0, ref);
        test_assert(r != NULL);
        test_uint(*r, c);
        r = ecs_get_id(world, item_1, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, children.ids[2], ref);
        test_assert(r != NULL);
        test_uint(*r, b);
    }

    ecs_fini(world);
}

void Reactivity_template_for_entity_vector_insert_keeps_items(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ref = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ref" }),
        .members = {{"value", ecs_id(ecs_entity_t)}}
    });
    ecs_entity_t editing = ecs_entity(world, { .name = "Editing" });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_entity_t c = ecs_entity(world, { .name = "c" });

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "template List {"
            LINE "  mut items: entity[] = []"
            LINE "  flecs.core.OrderedChildren"
            LINE "  for e in items {"
            LINE "    _ { Ref: {e} }"
            LINE "  }"
            LINE "}"
            LINE "List list"
    });
    test_assert(script != 0);
    test_assert(ecs_get(world, script, EcsScript)->error == NULL);

    ecs_entity_t list = ecs_lookup(world, "list");
    ecs_entity_t mut = ecs_lookup(world, "List.mut");
    test_assert(list != 0);
    test_assert(mut != 0);

    ecs_vec_t items;
    ecs_vec_init_t(NULL, &items, ecs_entity_t, 3);
    ecs_vec_append_t(NULL, &items, ecs_entity_t)[0] = a;
    ecs_vec_append_t(NULL, &items, ecs_entity_t)[0] = b;
    ecs_set_id(world, list, mut, ECS_SIZEOF(ecs_vec_t), &items);

    ecs_entity_t item_a, item_b;
    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 2);
        item_a = children.ids[0];
        item_b = children.ids[1];
        const ecs_entity_t *r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);
    }

    ecs_add_id(world, item_b, editing);

    {
        ecs_vec_append_t(NULL, &items, ecs_entity_t);
        ecs_entity_t *e = ecs_vec_first_t(&items, ecs_entity_t);
        e[0] = c;
        e[1] = a;
        e[2] = b;
    }
    ecs_set_id(world, list, mut, ECS_SIZEOF(ecs_vec_t), &items);

    {
        ecs_entities_t children = ecs_get_ordered_children(world, list);
        test_int(children.count, 3);
        ecs_entity_t item_c = children.ids[0];
        test_assert(item_c != item_a);
        test_assert(item_c != item_b);
        test_uint(children.ids[1], item_a);
        test_uint(children.ids[2], item_b);

        const ecs_entity_t *r = ecs_get_id(world, item_c, ref);
        test_assert(r != NULL);
        test_uint(*r, c);
        r = ecs_get_id(world, item_a, ref);
        test_assert(r != NULL);
        test_uint(*r, a);
        r = ecs_get_id(world, item_b, ref);
        test_assert(r != NULL);
        test_uint(*r, b);

        test_assert(!ecs_has_id(world, item_c, editing));
        test_assert(!ecs_has_id(world, item_a, editing));
        test_assert(ecs_has_id(world, item_b, editing));
    }

    ecs_vec_fini_t(NULL, &items, ecs_entity_t);
    ecs_fini(world);
}

static int32_t reactivity_count_tag_calls = 0;

static void reactivity_count_tag(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)argc;
    (void)argv;
    ecs_entity_t tag = (ecs_entity_t)(uintptr_t)ctx->ctx;
    reactivity_count_tag_calls ++;
    ecs_function_read_query(ctx, "Tag");
    *(ecs_f32_t*)result->ptr = (ecs_f32_t)ecs_count_id(ctx->world, tag);
}

void Reactivity_template_of_other_script_runs_once_per_update(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t tag = ecs_entity(world, { .name = "Tag" });

    ecs_function(world, {
        .name = "count_tag",
        .return_type = ecs_id(ecs_f32_t),
        .callback = reactivity_count_tag,
        .ctx = (void*)(uintptr_t)tag,
        .reactive = true
    });

    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "ui" }),
        .code =
            HEAD "template Watch {"
            LINE "  Mass: {count_tag()}"
            LINE "}"
            LINE "Watch watch()"
    }) != 0);

    ecs_entity_t watch = ecs_lookup(world, "watch");
    test_assert(watch != 0);
    test_int(((const Mass*)ecs_get_id(world, watch, mass))->value, 0);

    ecs_entity_t scene = ecs_entity(world, { .name = "scene" });
    test_assert(ecs_script(world, { .ir = ir_enabled,
        .entity = scene, .code = "" }) == scene);

    const int32_t count = 100;
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    int32_t i;
    for (i = 0; i < count; i ++) {
        ecs_strbuf_append(&buf, "e_%d { Tag }\n", i);
    }

    char *code = ecs_strbuf_get(&buf);
    int32_t calls = reactivity_count_tag_calls;
    test_int(ecs_script_update(world, scene, 0, code), 0);
    test_int(reactivity_count_tag_calls - calls, 1);
    test_int(((const Mass*)ecs_get_id(world, watch, mass))->value, count);

    calls = reactivity_count_tag_calls;
    test_int(ecs_script_update(world, scene, 0, ""), 0);
    test_int(reactivity_count_tag_calls - calls, 1);
    test_int(((const Mass*)ecs_get_id(world, watch, mass))->value, 0);

    ecs_os_free(code);
    ecs_fini(world);
}

void Reactivity_nested_lookup_after_reparent(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t p = ecs_entity(world, { .name = "p" });
    ecs_entity_t q = ecs_entity(world, { .name = "q", .parent = p });
    ecs_entity_t leaf = ecs_entity(world, { .name = "leaf", .parent = q });
    ecs_entity_t other = ecs_entity(world, { .name = "other" });

    ecs_script(world, { .ir = ir_enabled, .code =
        HEAD "template T {"
        LINE "  prop scope: entity = 0"
        LINE "  child { flecs.meta.entity: {scope.lookup(\"q.leaf\")} }"
        LINE "}"
        LINE "t { T: {p} }"
    });

    ecs_entity_t child = ecs_lookup(world, "t.child");
    test_assert(child != 0);
    const ecs_entity_t *found = ecs_get(world, child, ecs_entity_t);
    test_assert(found != NULL);
    test_uint(*found, leaf);

    ecs_add_pair(world, leaf, EcsChildOf, other);
    test_uint(ecs_lookup(world, "p.q.leaf"), 0);
    found = ecs_get(world, child, ecs_entity_t);
    test_assert(found != NULL);
    test_uint(*found, 0);

    ecs_fini(world);
}

void Reactivity_new_expr_children_kept_when_branch_changes(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t level = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Level" }),
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t game = ecs_entity(world, { .name = "game" });
    ecs_set_id(world, game, level, sizeof(int32_t), &(int32_t){1});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "const x = new parent { child {} }"
            LINE "if game[Level].value > 1 {"
            LINE "  door {}"
            LINE "}"
    });
    test_assert(script != 0);

    ecs_entity_t child = ecs_lookup(world, "parent.child");
    test_assert(child != 0);
    test_assert(ecs_lookup(world, "door") == 0);

    ecs_set_id(world, game, level, sizeof(int32_t), &(int32_t){2});

    test_assert(ecs_lookup(world, "door") != 0);
    test_assert(ecs_is_alive(world, child));
    test_assert(ecs_lookup(world, "parent.child") == child);

    ecs_fini(world);
}

void Reactivity_partial_assign_before_full_assign(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t mass = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Mass" }),
        .members = {
            {"value", ecs_id(ecs_f32_t)}
        }
    });
    ecs_entity_t position = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t source = ecs_entity(world, { .name = "source" });
    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){1});
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set_id(world, e, position, sizeof(Position), &(Position){3, 4});

    ecs_entity_t script = ecs_script(world, { .ir = ir_enabled,
        .entity = ecs_entity(world, { .name = "main" }),
        .code =
            HEAD "e { Position = {x: source[Mass].value} }"
            LINE "e { Position: {7, 8} }"
    });
    test_assert(script != 0);

    const EcsScript *ptr = ecs_get(world, script, EcsScript);
    test_assert(ptr != NULL);
    test_assert(ptr->error == NULL);

    ecs_set_id(world, source, mass, sizeof(Mass), &(Mass){2});

    ptr = ecs_get(world, script, EcsScript);
    test_assert(ptr != NULL);
    test_assert(ptr->error == NULL);
    test_assert(ecs_has_id(world, e, position));

    ecs_fini(world);
}
