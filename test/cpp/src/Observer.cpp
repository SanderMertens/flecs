#include <cpp.h>
#include <functional>

struct ObserverUnit {
    int32_t hp;
};

struct ObserverWarrior : ObserverUnit {
    int32_t dmg;
};

void Observer_2_terms_on_add(void) {
    flecs::world ecs;

    int32_t count = 0;

    ecs.observer<Position, Velocity>()
        .event(flecs::OnAdd)
        .each([&](Position& p, Velocity& v) {
            count ++;          
        });

    auto e = ecs.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 0);

    e.set<Velocity>({1, 2});
    test_int(count, 1);
}

void Observer_2_terms_on_remove(void) {
    flecs::world ecs;

    int32_t count = 0;

    ecs.observer<Position, Velocity>()
        .event(flecs::OnRemove)
        .each([&](Position& p, Velocity& v) {
            count ++;
            test_int(p.x, 10);
            test_int(p.y, 20);
            test_int(v.x, 1);
            test_int(v.y, 2);
        });

    auto e = ecs.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 0);

    e.set<Velocity>({1, 2});
    test_int(count, 0);

    e.remove<Velocity>();
    test_int(count, 1);

    e.remove<Position>();
    test_int(count, 1);    
}

void Observer_2_terms_on_set(void) {
    flecs::world ecs;

    int32_t count = 0;

    ecs.observer<Position, Velocity>()
        .event(flecs::OnSet)
        .each([&](Position& p, Velocity& v) {
            count ++;
            test_int(p.x, 10);
            test_int(p.y, 20);
            test_int(v.x, 1);
            test_int(v.y, 2);            
        });

    auto e = ecs.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 0);

    e.set<Velocity>({1, 2});
    test_int(count, 1);
}

void Observer_10_terms(void) {
    flecs::world ecs;

    int count = 0;

    auto e = ecs.entity();

    ecs.observer<>()
        .event(flecs::OnAdd)
        .with<Tag0>()
        .with<Tag1>()
        .with<Tag2>()
        .with<Tag3>()
        .with<Tag4>()
        .with<Tag5>()
        .with<Tag6>()
        .with<Tag7>()
        .with<Tag8>()
        .with<Tag9>()
        .each([&](flecs::iter& it, size_t) {
            test_int(it.count(), 1);
            test_assert(it.entity(0) == e);
            test_int(it.field_count(), 10);
            count ++;
        });

    e.add<Tag0>()
        .add<Tag1>()
        .add<Tag2>()
        .add<Tag3>()
        .add<Tag4>()
        .add<Tag5>()
        .add<Tag6>()
        .add<Tag7>()
        .add<Tag8>()
        .add<Tag9>();

    test_int(count, 1);
}

void Observer_16_terms(void) {
    flecs::world ecs;

    int count = 0;

    auto e = ecs.entity();

    ecs.observer<>()
        .event(flecs::OnAdd)
        .with<Tag0>()
        .with<Tag1>()
        .with<Tag2>()
        .with<Tag3>()
        .with<Tag4>()
        .with<Tag5>()
        .with<Tag6>()
        .with<Tag7>()
        .with<Tag8>()
        .with<Tag9>()
        .with<Tag10>()
        .with<Tag11>()
        .with<Tag12>()
        .with<Tag13>()
        .with<Tag14>()
        .with<Tag15>()
        .each([&](flecs::iter& it, size_t) {
            test_int(it.count(), 1);
            test_assert(it.entity(0) == e);
            test_int(it.field_count(), 16);
            count ++;
        });

    e.add<Tag0>()
        .add<Tag1>()
        .add<Tag2>()
        .add<Tag3>()
        .add<Tag4>()
        .add<Tag5>()
        .add<Tag6>()
        .add<Tag7>()
        .add<Tag8>()
        .add<Tag9>()
        .add<Tag10>()
        .add<Tag11>()
        .add<Tag12>()
        .add<Tag13>()
        .add<Tag14>()
        .add<Tag15>()
        .add<Tag16>()
        .add<Tag17>()
        .add<Tag18>()
        .add<Tag19>();

    test_int(count, 1);
}

void Observer_2_entities_iter(void) {
    flecs::world ecs;

    auto e1 = ecs.entity();
    auto e2 = ecs.entity();

    int32_t count = 0;
    flecs::entity last;

    ecs.observer<const Position>()
        .event(flecs::OnSet)
        .run([&](flecs::iter& it) {
            while (it.next()) {
                auto p = it.field<const Position>(0);

                for (auto i : it) {
                    count ++;
                    if (it.entity(i) == e1) {
                        test_int(p[i].x, 10);
                        test_int(p[i].y, 20);
                    } else if (it.entity(i) == e2) {
                        test_int(p[i].x, 30);
                        test_int(p[i].y, 40);
                    } else {
                        test_assert(false);
                    }

                    last = it.entity(i);
                }
            }
        });

    e1.set<Position>({ 10, 20 });
    test_int(count, 1);
    test_assert(last == e1);

    e2.set<Position>({ 30, 40 }); 
    test_int(count, 2);
    test_assert(last == e2);
}

void Observer_2_entities_table_column(void) {
    flecs::world ecs;

    auto e1 = ecs.entity();
    auto e2 = ecs.entity();

    int32_t count = 0;
    flecs::entity last;

    ecs.observer<const Position>()
        .event(flecs::OnSet)
        .run([&](flecs::iter& it) {
            while (it.next()) {
                auto p = it.range().get<Position>();

                for (auto i : it) {
                    count ++;
                    if (it.entity(i) == e1) {
                        test_int(p[i].x, 10);
                        test_int(p[i].y, 20);
                    } else if (it.entity(i) == e2) {
                        test_int(p[i].x, 30);
                        test_int(p[i].y, 40);
                    } else {
                        test_assert(false);
                    }

                    last = it.entity(i);
                }
            }
        });

    e1.set<Position>({ 10, 20 });
    test_int(count, 1);
    test_assert(last == e1);

    e2.set<Position>({ 30, 40 }); 
    test_int(count, 2);
    test_assert(last == e2);
}

void Observer_2_entities_each(void) {
    flecs::world ecs;

    auto e1 = ecs.entity();
    auto e2 = ecs.entity();

    int32_t count = 0;
    flecs::entity last;

    ecs.observer<const Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, const Position& p) {
            count ++;
            if (e == e1) {
                test_int(p.x, 10);
                test_int(p.y, 20);
            } else if (e == e2) {
                test_int(p.x, 30);
                test_int(p.y, 40);
            } else {
                test_assert(false);
            }

            last = e;
        });

    e1.set<Position>({ 10, 20 });
    test_int(count, 1);
    test_assert(last == e1);

    e2.set<Position>({ 30, 40 }); 
    test_int(count, 2);
    test_assert(last == e2);
}

void Observer_create_w_no_template_args(void) {
    flecs::world ecs;

    auto e1 = ecs.entity();

    int32_t count = 0;

    ecs.observer()
        .with<Position>()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e) {
            test_assert(e == e1);
            count ++;          
        });

    e1.set<Position>({10, 20});
    test_int(count, 1);
}

void Observer_yield_existing(void) {
    flecs::world world;

    struct Tag0 { };
    struct Tag1 { };

    auto e1 = world.entity().add<Tag0>();
    auto e2 = world.entity().add<Tag0>();
    auto e3 = world.entity().add<Tag0>().add<Tag1>();

    int32_t count = 0;

    world.observer<Tag0>()
        .event(flecs::OnAdd)
        .yield_existing()
        .each([&](flecs::entity e, Tag0) {
            if (e == e1) count ++;
            if (e == e2) count += 2;
            if (e == e3) count += 3;
        });

    test_int(count, 6);
}

void Observer_yield_existing_2_terms(void) {
    flecs::world world;

    struct Tag0 { };
    struct Tag1 { };

    auto e1 = world.entity().add<Tag0>().add<Tag1>();
    auto e2 = world.entity().add<Tag0>().add<Tag1>();
    auto e3 = world.entity().add<Tag0>().add<Tag1>().add<Tag2>();
    world.entity().add<Tag0>();
    world.entity().add<Tag1>();

    int32_t count = 0;

    world.observer<Tag0, Tag1>()
        .event(flecs::OnAdd)
        .yield_existing()
        .each([&](flecs::entity e, Tag0, Tag1) {
            if (e == e1) count ++;
            if (e == e2) count += 2;
            if (e == e3) count += 3;
        });

    test_int(count, 6);
}


void Observer_yield_existing_on_create_flag(void) {
    flecs::world world;

    struct Tag0 { };
    struct Tag1 { };

    auto e1 = world.entity().add<Tag0>();
    auto e2 = world.entity().add<Tag0>();
    auto e3 = world.entity().add<Tag0>().add<Tag1>();

    int32_t count = 0;

    auto o = world.observer<Tag0>()
        .event(flecs::OnAdd)
        .event(flecs::OnRemove)
        .observer_flags(EcsObserverYieldOnCreate)
        .each([&](flecs::entity e, Tag0) {
            if (e == e1) count ++;
            if (e == e2) count += 2;
            if (e == e3) count += 3;
        });

    test_int(count, 6);

    o.destruct();

    test_int(count, 6);
}

void Observer_yield_existing_on_delete_flag(void) {
    flecs::world world;

    struct Tag0 { };
    struct Tag1 { };

    auto e1 = world.entity().add<Tag0>();
    auto e2 = world.entity().add<Tag0>();
    auto e3 = world.entity().add<Tag0>().add<Tag1>();

    int32_t count = 0;

    auto o = world.observer<Tag0>()
        .event(flecs::OnAdd)
        .event(flecs::OnRemove)
        .observer_flags(EcsObserverYieldOnDelete)
        .each([&](flecs::entity e, Tag0) {
            if (e == e1) count ++;
            if (e == e2) count += 2;
            if (e == e3) count += 3;
        });

    test_int(count, 0);

    o.destruct();

    test_int(count, 6);
}

void Observer_yield_existing_on_create_delete_flag(void) {
    flecs::world world;

    struct Tag0 { };
    struct Tag1 { };

    auto e1 = world.entity().add<Tag0>();
    auto e2 = world.entity().add<Tag0>();
    auto e3 = world.entity().add<Tag0>().add<Tag1>();

    int32_t count = 0;

    auto o = world.observer<Tag0>()
        .event(flecs::OnAdd)
        .event(flecs::OnRemove)
        .observer_flags(EcsObserverYieldOnCreate|EcsObserverYieldOnDelete)
        .each([&](flecs::entity e, Tag0) {
            if (e == e1) count ++;
            if (e == e2) count += 2;
            if (e == e3) count += 3;
        });

    test_int(count, 6);

    o.destruct();

    test_int(count, 12);
}

void Observer_default_ctor(void) {
    flecs::world world;

    struct Tag0 { };

    flecs::observer o;
    test_assert(o == 0);

    int32_t count = 0;
    o = world.observer<Tag0>()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e, Tag0) {
            count ++;
        });
    
    world.entity().add<Tag0>();
    
    test_int(count, 1);
}

void Observer_entity_ctor(void) {
    flecs::world world;

    struct Tag0 { };

    flecs::observer o = world.observer<Tag0>()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e, Tag0) { });
    
    flecs::entity oe = o;

    flecs::observer eo = world.observer(oe);
    test_assert(eo == o);
}

void Observer_on_add(void) {
    flecs::world world;

    int invoked = 0;

    world.observer<Position>()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e, Position& p) {
            invoked ++;
        });

    world.entity()
        .add<Position>();

    test_int(invoked, 1);
}

void Observer_on_remove(void) {
    flecs::world world;

    int invoked = 0;

    world.observer<Position>()
        .event(flecs::OnRemove)
        .each([&](flecs::entity e, Position& p) {
            invoked ++;
        });

    auto e = world.entity()
        .add<Position>();

    test_int(invoked, 0);
    
    e.remove<Position>();

    test_int(invoked, 1);
}

struct MyTag { };

void Observer_on_add_tag_iter(void) {
    flecs::world world;

    int invoked = 0;

    world.observer<MyTag>()
        .event(flecs::OnAdd)
        .run([&](flecs::iter it) {
            while (it.next()) {
                invoked ++;
            }
        });

    world.entity()
        .add<MyTag>();

    test_int(invoked, 1);
}

void Observer_on_add_tag_each(void) {
    flecs::world world;

    int invoked = 0;

    world.observer<MyTag>()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e, MyTag) {
            invoked ++;
        });

    world.entity()
        .add<MyTag>();

    test_int(invoked, 1);
}

void Observer_on_add_expr(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Tag>();

    world.observer<>().expr("Tag")
        .event(flecs::OnAdd)
        .each([&](flecs::entity e) {
            invoked ++;
        });

    auto e = world.entity().add<Tag>();

    test_int(invoked, 1);
    
    e.remove<Tag>();

    test_int(invoked, 1);
}

void Observer_observer_w_filter_term(void) {
    flecs::world world;

    flecs::entity Tag0 = world.entity();
    flecs::entity Tag1 = world.entity();

    int invoked = 0;

    world.observer()
        .with(Tag0)
        .with(Tag1).filter()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e) {
            invoked ++;
        });

    flecs::entity e = world.entity();
    test_int(invoked, 0);

    e.add(Tag1);
    test_int(invoked, 0);

    e.add(Tag0);
    test_int(invoked, 1);

    e.remove(Tag1);
    test_int(invoked, 1);

    e.add(Tag1);
    test_int(invoked, 1);

    e.clear();
    test_int(invoked, 1);

    e.add(Tag0);
    test_int(invoked, 1);
}

void Observer_run_callback(void) {
    flecs::world ecs;

    int32_t count = 0;

    ecs.observer<Position>()
        .event(flecs::OnAdd)
        .run([](flecs::iter& it) {
            while (it.next()) {
                it.each();
            }
        },
        [&](Position& p) {
            count ++;          
        });

    auto e = ecs.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 1);
}

void Observer_run_callback_w_1_field(void) {
    flecs::world ecs;

    int32_t count = 0;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .run([&](flecs::iter& it) {
            while (it.next()) {
                auto p = it.field<Position>(0);
                test_int(p->x, 10);
                test_int(p->y, 20);
                
                count ++;
            }
        });

    auto e = ecs.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 1);
}

void Observer_run_callback_w_2_fields(void) {
    flecs::world ecs;

    int32_t count = 0;

    ecs.observer<Position, Velocity>()
        .event(flecs::OnSet)
        .run([&](flecs::iter& it) {
            while (it.next()) {
                auto p = it.field<Position>(0);
                auto v = it.field<Velocity>(1);

                test_int(p->x, 10);
                test_int(p->y, 20);
                test_int(v->x, 1);
                test_int(v->y, 2);

                count ++;
            }
        });

    auto e = ecs.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 0);

    e.set<Velocity>({1, 2});
    test_int(count, 1);
}

void Observer_run_callback_w_yield_existing_1_field(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.entity().set<Position>({10, 20});

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .yield_existing()
        .run([&](flecs::iter& it) {
            while (it.next()) {
                auto p = it.field<Position>(0);

                test_int(p->x, 10);
                test_int(p->y, 20);

                count ++;
            }
        });
    
    test_int(count, 1);
}

void Observer_run_callback_w_yield_existing_2_fields(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.entity().set<Position>({10, 20}).set<Velocity>({1, 2});

    ecs.observer<Position, Velocity>()
        .event(flecs::OnSet)
        .yield_existing()
        .run([&](flecs::iter& it) {
            while (it.next()) {
                auto p = it.field<Position>(0);
                auto v = it.field<Velocity>(1);

                test_int(p->x, 10);
                test_int(p->y, 20);
                test_int(v->x, 1);
                test_int(v->y, 2);

                count ++;
            }
        });
    
    test_int(count, 1);
}

void Observer_get_query(void) {
    flecs::world world;

    world.entity().set<Position>({0, 0});
    world.entity().set<Position>({1, 0});
    world.entity().set<Position>({2, 0});

    int32_t count = 0;

    auto sys = world.observer<const Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, const Position& p) {
            // Not used
        });

    auto q = sys.query();

    q.run([&](flecs::iter& it) {
        while (it.next()) {
            auto pos = it.field<const Position>(0);
            for (auto i : it) {
                test_int(i, pos[i].x);
                count ++;
            }
        }
    });

    test_int(count, 3);
}

void Observer_get_query_w_mutable_component(void) {
    test_quarantine("24 Dec 2026");

    flecs::world world;

    world.entity().set<Position>({0, 0});
    world.entity().set<Position>({1, 0});
    world.entity().set<Position>({2, 0});

    int32_t count = 0;

    auto o = world.observer<Position>()
        .event(flecs::OnSet)
        .each([](flecs::entity, Position&) {
        });

    auto q = o.query();

    q.run([&](flecs::iter& it) {
        while (it.next()) {
            auto pos = it.field<Position>(0);
            for (auto i : it) {
                test_int(i, pos[i].x);
                count ++;
            }
        }
    });

    test_int(count, 3);
}

void Observer_on_set_w_set(void) {
    flecs::world world;

    int32_t count = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Position& p) {
            count ++;          
        });

    flecs::entity e = world.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 1);
}

void Observer_on_set_w_defer_set(void) {
    flecs::world world;

    int32_t count = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Position& p) {
            count ++;          
        });

    flecs::entity e = world.entity();
    test_int(count, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set<Position>({10, 20});

    test_int(count, 0);
    stage_1.merge();

    test_int(count, 1);
}

void Observer_on_set_w_set_sparse(void) {
    flecs::world world;

    world.component<Position>().add(flecs::Sparse);

    int32_t count = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Position& p) {
            count ++;          
        });

    flecs::entity e = world.entity();
    test_int(count, 0);

    e.set<Position>({10, 20});
    test_int(count, 1);
}

void Observer_on_add_singleton(void) {
    flecs::world world;

    world.component<Position>().add(flecs::Singleton);

    int32_t count = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            count ++;
        });

    world.set<Position>({10, 20});

    test_int(count, 1);
}

void Observer_on_add_pair_singleton(void) {
    flecs::world world;

    world.component<Position>().add(flecs::Singleton);

    int32_t count = 0;

    flecs::entity tgt = world.entity();

    world.observer<Position>()
        .term_at(0).second(tgt)
        .event(flecs::OnSet)
        .each([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            count ++;
        });

    world.set<Position>(tgt, {10, 20});

    test_int(count, 1);
}

void Observer_on_add_pair_wildcard_singleton(void) {
    flecs::world world;

    world.component<Position>().add(flecs::Singleton);

    int32_t count = 0;

    flecs::entity tgt_1 = world.entity();
    flecs::entity tgt_2 = world.entity();

    world.observer<Position>()
        .term_at(0).second(flecs::Wildcard)
        .event(flecs::OnSet)
        .each([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            count ++;
        });

    world.set<Position>(tgt_1, {10, 20});
    test_int(count, 1);

    world.set<Position>(tgt_2, {10, 20});
    test_int(count, 2);
}

void Observer_on_add_with_pair_singleton(void) {
    flecs::world world;
    
    world.component<Position>().add(flecs::Singleton);

    int32_t count = 0;

    flecs::entity tgt = world.entity();

    world.observer()
        .with<Position>(tgt)
        .event(flecs::OnSet)
        .each([&](flecs::iter&, size_t) {
            count ++;
        });

    world.set<Position>(tgt, {10, 20});
    test_int(count, 1);
}

void Observer_on_set_singleton_set_component_named_entity(void) {
    flecs::world world;

    struct MyComponent {
        int v = 0;
    };

    struct MySingletonComponent {
        int v = 0;
    };

    world.component<MyComponent>();
    world.component<MySingletonComponent>().add(flecs::Singleton);

    world.observer<const MySingletonComponent>()
        .write<MySingletonComponent>()
        .event(flecs::OnSet)
        .each([](flecs::iter &it, size_t, const MySingletonComponent &c1) {
            it.stage().entity("A").set<MyComponent>({c1.v});
        });

    world.set<MySingletonComponent>({1});

    test_int(world.entity("A").get<MyComponent>().v, 1);
}

void Observer_add_in_yield_existing(void) {
    flecs::world world;

    flecs::entity e1 = world.entity().set<Position>({});
    flecs::entity e2 = world.entity().set<Position>({});
    flecs::entity e3 = world.entity().set<Position>({});

    world.observer()
        .with<Position>()
        .event(flecs::OnAdd)
        .yield_existing()
        .each([](flecs::entity e) {
            e.add<Velocity>();
        });

    test_assert(e1.has<Position>());
    test_assert(e1.has<Velocity>());

    test_assert(e2.has<Position>());
    test_assert(e2.has<Velocity>());

    test_assert(e3.has<Position>());
    test_assert(e3.has<Velocity>());
}

void Observer_add_in_yield_existing_multi(void) {
    flecs::world world;

    flecs::entity e1 = world.entity().set<Position>({}).set<Mass>({});
    flecs::entity e2 = world.entity().set<Position>({}).set<Mass>({});
    flecs::entity e3 = world.entity().set<Position>({}).set<Mass>({});

    world.observer()
        .with<Position>()
        .with<Mass>()
        .event(flecs::OnAdd)
        .yield_existing()
        .each([](flecs::entity e) {
            e.add<Velocity>();
        });

    test_assert(e1.has<Position>());
    test_assert(e1.has<Mass>());
    test_assert(e1.has<Velocity>());

    test_assert(e2.has<Position>());
    test_assert(e2.has<Mass>());
    test_assert(e2.has<Velocity>());

    test_assert(e3.has<Position>());
    test_assert(e3.has<Mass>());
    test_assert(e3.has<Velocity>());
}

void Observer_name_from_root(void) {
    flecs::world ecs;

    flecs::entity sys = ecs.observer<Position>("::ns::MySystem")
        .event(flecs::OnSet)
        .each([](Position& p) { });

    test_str(sys.name(), "MySystem");

    flecs::entity ns = ecs.entity("::ns");
    test_assert(ns == sys.parent());
}

void Observer_term_index(void) {
    flecs::world ecs;

    auto e1 = ecs.entity().add<Position>().add<Velocity>();

    int32_t last_term = -1;

    ecs.observer<const Position, const Velocity>()
        .event(flecs::OnSet)
        .each([&](flecs::iter& it, size_t row, const Position &p, const Velocity &v) {
            last_term = it.term_index();
        });

    e1.set<Position>({ 10, 20 });
    test_int(last_term, 0);

    e1.set<Velocity>({ 30, 40 }); 
    test_int(last_term, 1);
}

void Observer_implicit_register_in_emit_for_named_entity(void) {
    flecs::world world;

    struct MyEvent { float value; };

    flecs::entity e1 = world.entity("e1");
    flecs::entity e2 = world.entity();

    e1.observe<MyEvent>([&](MyEvent& evt) {
        test_int(evt.value, 10);
        e2.set<Position>({10, 20});
    });

    e1.emit<MyEvent>({ 10 });
}

void Observer_add_to_named_in_emit_for_named_entity(void) {
    flecs::world world;

    world.component<Position>();

    struct MyEvent { float value; };

    flecs::entity e1 = world.entity("e1");
    flecs::entity e2 = world.entity("e2");

    e1.observe<MyEvent>([&](MyEvent& evt) {
        test_int(evt.value, 10);
        e2.set<Position>({10, 20});
    });

    e1.emit<MyEvent>({ 10 });
}

void Observer_implicit_register_in_emit_for_named_entity_w_defer(void) {
    flecs::world world;

    struct MyEvent { float value; };

    flecs::entity e1 = world.entity("e1");
    flecs::entity e2 = world.entity();

    e1.observe<MyEvent>([&](MyEvent& evt) {
        test_int(evt.value, 10);
        e2.set<Position>({10, 20});
    });

    flecs::world stage_1 = world.get_stage(0);
    e1.emit<MyEvent>({ 10 });
    stage_1.merge();
}

void Observer_add_to_named_in_emit_for_named_entity_w_defer(void) {
    flecs::world world;

    world.component<Position>();

    struct MyEvent { float value; };

    flecs::entity e1 = world.entity("e1");
    flecs::entity e2 = world.entity("e2");

    e1.observe<MyEvent>([&](MyEvent& evt) {
        test_int(evt.value, 10);
        e2.set<Position>({10, 20});
    });

    flecs::world stage_1 = world.get_stage(0);
    e1.emit<MyEvent>({ 10 });
    stage_1.merge();
}

void Observer_register_twice_w_each(void) {
    flecs::world ecs;

    int count1 = 0, count2 = 0;

    auto o = ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .each([&](Position&) {
            count1 ++;
        });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);

    o.each([&](Position&) {
        count2 ++;
    });

    ecs.entity().set(Position{10, 20});
    test_int(count2, 1);
}

void Observer_register_twice_w_run(void) {
    flecs::world ecs;

    int count1 = 0, count2 = 0;

    auto o = ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .run([&](flecs::iter&) {
            count1 ++;
        });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);

    o.run([&](flecs::iter&) {
        count2 ++;
    });

    ecs.entity().set(Position{10, 20});
    test_int(count2, 1);
}

void Observer_register_twice_w_run_each(void) {
    flecs::world ecs;

    int count1 = 0, count2 = 0;

    auto o = ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .run([&](flecs::iter&) {
            count1 ++;
        });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);

    o.each([&](Position&) {
        count2 ++;
    });

    ecs.entity().set(Position{10, 20});
    test_int(count2, 1);
}

void Observer_register_twice_w_each_run(void) {
    flecs::world ecs;

    int count1 = 0, count2 = 0;

    auto o = ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .each([&](Position&) {
            count1 ++;
        });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);

    o.run([&](flecs::iter&) {
        count2 ++;
    });

    ecs.entity().set(Position{10, 20});
    test_int(count2, 1);
}

void Observer_lookup_and_update_each(void) {
    flecs::world ecs;

    int count1 = 0, count2 = 0;

    ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .each([&](Position&) {
            count1 ++;
        });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);

    flecs::entity e = ecs.lookup("Test");
    test_assert(e != 0);

    flecs::observer o = ecs.observer(e);
    o.each([&](Position&) {
        count2 ++;
    });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);
    test_int(count2, 1);
}

void Observer_lookup_and_update_run(void) {
    flecs::world ecs;

    int count1 = 0, count2 = 0;

    ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .each([&](Position&) {
            count1 ++;
        });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);

    flecs::observer o = ecs.observer(ecs.lookup("Test"));
    o.run([&](flecs::iter&) {
        count2 ++;
    });

    ecs.entity().set(Position{10, 20});
    test_int(count1, 1);
    test_int(count2, 1);
}

void Observer_lookup_and_update_ctx(void) {
    flecs::world ecs;

    int my_ctx = 42;

    ecs.observer<Position>("Test")
        .event(flecs::OnSet)
        .each([](Position&) { });

    flecs::observer o = ecs.observer(ecs.lookup("Test"));
    test_assert(o.ctx() == nullptr);

    o.ctx(&my_ctx);
    test_assert(o.ctx() == &my_ctx);
}

void Observer_other_table(void) {
    flecs::world ecs;

    int32_t count = 0;
    flecs::entity matched;

    ecs.observer<Velocity>()
        .event(flecs::OnAdd)
        .each([&](flecs::iter& it, size_t row, Velocity&) {
            test_assert(it.table().has<Velocity>());
            test_assert(!it.other_table().has<Velocity>());
            matched = it.entity(row);
            count ++;
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();
    test_assert(e == matched);
    test_int(count, 1);
}

void Observer_other_table_w_pair(void) {
    flecs::world ecs;

    struct Likes {};
    struct Apples {};

    int32_t count = 0;
    flecs::entity matched;

    ecs.observer()
        .with<Likes, Apples>()
        .event(flecs::OnAdd)
        .each([&](flecs::iter& it, size_t row) {
            test_assert((it.table().has<Likes, Apples>()));
            test_assert((!it.other_table().has<Likes, Apples>()));
            matched = it.entity(row);
            count ++;
        });

    flecs::entity e = ecs.entity().add<Position>().add<Likes, Apples>();
    test_assert(e == matched);
    test_int(count, 1);
}

void Observer_other_table_w_pair_wildcard(void) {
    flecs::world ecs;

    struct Likes {};
    struct Apples {};

    int32_t count = 0;
    flecs::entity matched;

    ecs.observer()
        .with<Likes, Apples>()
        .event(flecs::OnAdd)
        .each([&](flecs::iter& it, size_t row) {
            test_assert((it.table().has<Likes>(flecs::Wildcard)));
            test_assert((!it.other_table().has<Likes>(flecs::Wildcard)));
            matched = it.entity(row);
            count ++;
        });

    flecs::entity e = ecs.entity().add<Position>().add<Likes, Apples>();
    test_assert(e == matched);
    test_int(count, 1);
}

void Observer_on_add_inherited(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    int32_t count = 0;
    flecs::entity matched;

    ecs.observer<Position>()
        .event(flecs::OnAdd)
        .each([&](flecs::entity e, Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            count ++;
            matched = e;
        });

    auto p = ecs.prefab().set(Position{10, 20});
    test_int(count, 0);

    auto i = ecs.entity().is_a(p);
    test_int(count, 1);
    test_assert(i == matched);
}

void Observer_on_set_inherited(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    int32_t count = 0;
    flecs::entity matched;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            count ++;
            matched = e;
        });

    auto p = ecs.prefab().set(Position{10, 20});
    test_int(count, 0);

    auto i = ecs.entity().is_a(p);
    test_int(count, 1);
    test_assert(i == matched);
}

void Observer_on_remove_inherited(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    int32_t count = 0;
    flecs::entity matched;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([&](flecs::entity e, Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            count ++;
            matched = e;
        });

    auto p = ecs.prefab().set(Position{10, 20});
    test_int(count, 0);

    auto i = ecs.entity().is_a(p);
    test_int(count, 0);

    p.remove<Position>();
    test_int(count, 1);
    test_assert(i == matched);
}

void Observer_on_set_after_remove_override(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = ecs.prefab()
        .set(Position{1, 2});

    auto e1 = ecs.entity().is_a(base)
        .set(Position{10, 20});

    int count = 0;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::iter& it, size_t row, Position& p) {
            test_assert(it.entity(row) == e1);
            test_assert(it.src(0) == base);
            test_int(p.x, 1);
            test_int(p.y, 2);
            count ++;
        });

    e1.remove<Position>();

    test_int(count, 1);
}

void Observer_on_set_after_remove_override_create_observer_before(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    int count = 0;

    flecs::entity base = ecs.prefab();
    flecs::entity e1 = ecs.entity();

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::iter& it, size_t row, Position& p) {
            test_assert(it.entity(row) == e1);
            test_assert(it.src(0) == base);
            count ++;
        });

    base.set(Position{1, 2});
    e1.add<Position>().is_a(base);

    test_int(count, 0);

    e1.remove<Position>();

    test_int(count, 1);
}

void Observer_on_set_w_override_after_delete(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = ecs.prefab()
        .set(Position{1, 2});

    auto e1 = ecs.entity().is_a(base)
        .set(Position{10, 20});

    int count = 0;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::iter& it, size_t row, Position& p) {
            count ++;
        });

    e1.destruct();

    test_int(count, 0);
}

void Observer_on_set_w_override_after_clear(void) {
    flecs::world ecs;

    ecs.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = ecs.prefab()
        .set(Position{1, 2});

    auto e1 = ecs.entity().is_a(base)
        .set(Position{10, 20});

    int count = 0;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::iter& it, size_t row, Position& p) {
            count ++;
        });

    e1.clear();

    test_int(count, 0);
}

void Observer_trigger_on_set_in_on_add_implicit_registration(void) {
  flecs::world world;

  struct Tag {};
  
  world.observer<Tag>()
    .event(flecs::OnAdd)
    .each([](flecs::entity e, Tag) {
        e.set<Position>({ 10, 20 });
    });

  world.observer<Position>()
    .event(flecs::OnSet)
    .each([](flecs::entity e, Position&) {
        e.set<Velocity>({ 1, 2 });
    });

  auto e = world.entity().add<Tag>();

  {
    const Position *p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);
  }

  {
    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
  }
}

namespace ns {
    struct Velocity {
        float x, y;
    };
}

void Observer_trigger_on_set_in_on_add_implicit_registration_namespaced(void) {
    flecs::world world;

    struct Tag { };
    
    world.observer<Tag>()
        .event(flecs::OnAdd)
        .each([](flecs::entity e, Tag) {
            e.set<Position>({ 10, 20 });
        });

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([](flecs::entity e, Position&) {
            e.set<ns::Velocity>({ 1, 2 });
        });

    auto e = world.entity().add<Tag>();

    {
        const Position *p = e.try_get<Position>();
        test_int(p->x, 10);
        test_int(p->y, 20);
    }

    {
        const ns::Velocity *v = e.try_get<ns::Velocity>();
        test_int(v->x, 1);
        test_int(v->y, 2);
    }
}

void Observer_query_eval_w_component_that_triggered_observer(void) {
    flecs::world world;

    auto entry_event = world.entity();
    auto sequence_shared = world.entity().add(flecs::Trait);
    auto sequence = world.entity().add(sequence_shared);
    auto child = world.entity();

    int32_t invoked = 0;

    world.observer()
        .with("$Sequence")
        .with(sequence_shared).src("$Sequence").filter()
        .event(entry_event)
        .each([&](flecs::iter& it, size_t i) {
            test_assert(it.id(0) == sequence);
            if (!invoked ++) {
                auto e = it.entity(i).add(child);
                e.world().event(entry_event).entity(e).id(child).enqueue();
            }
        });

    world.event(entry_event).entity(world.entity().add(sequence)).id(sequence)
        .enqueue();

    test_int(invoked, 1);
}

void Observer_query_eval_w_pair_first_var_that_triggered_observer(void) {
    flecs::world world;

    auto entry_event = world.entity();
    auto rel_tag = world.entity("RelTag");
    auto rel = world.entity("MatchRel").add(rel_tag);
    auto tgt = world.entity("MatchTgt");
    auto other_rel = world.entity("OtherRel");
    int32_t invoked = 0;

    world.observer()
        .expr("($Rel, MatchTgt), RelTag($Rel)")
        .event(entry_event)
        .each([&](flecs::iter& it, size_t i) {
            test_assert(it.id(0) == ecs_pair(rel, tgt));
            test_assert(it.get_var("Rel") == rel);
            if (!invoked ++) {
                auto e = it.entity(i).add(other_rel, tgt);
                e.world().event(entry_event).entity(e).id(ecs_pair(other_rel, tgt))
                    .enqueue();
            }
        });

    world.event(entry_event).entity(world.entity().add(rel, tgt)).id(ecs_pair(rel, tgt))
        .enqueue();

    test_int(invoked, 1);
}

void Observer_query_eval_w_pair_second_var_that_triggered_observer(void) {
    flecs::world world;

    auto entry_event = world.entity();
    auto tgt_tag = world.entity("TgtTag");
    auto rel = world.entity("MatchRel");
    auto tgt = world.entity("MatchTgt").add(tgt_tag);
    auto other_tgt = world.entity("OtherTgt");
    int32_t invoked = 0;

    world.observer()
        .expr("(MatchRel, $Tgt), TgtTag($Tgt)")
        .event(entry_event)
        .each([&](flecs::iter& it, size_t i) {
            test_assert(it.id(0) == ecs_pair(rel, tgt));
            test_assert(it.get_var("Tgt") == tgt);
            if (!invoked ++) {
                auto e = it.entity(i).add(rel, other_tgt);
                e.world().event(entry_event).entity(e).id(ecs_pair(rel, other_tgt))
                    .enqueue();
            }
        });

    world.event(entry_event).entity(world.entity().add(rel, tgt)).id(ecs_pair(rel, tgt))
        .enqueue();

    test_int(invoked, 1);
}

void Observer_query_eval_w_pair_both_vars_that_triggered_observer(void) {
    flecs::world world;

    auto entry_event = world.entity();
    auto rel_tag = world.entity("RelTag");
    auto tgt_tag = world.entity("TgtTag");
    auto rel = world.entity("MatchRel").add(rel_tag);
    auto tgt = world.entity("MatchTgt").add(tgt_tag);
    auto other_rel = world.entity("OtherRel");
    auto other_tgt = world.entity("OtherTgt");
    int32_t invoked = 0;

    world.observer()
        .expr("($Rel, $Tgt), RelTag($Rel), TgtTag($Tgt)")
        .event(entry_event)
        .each([&](flecs::iter& it, size_t i) {
            test_assert(it.id(0) == ecs_pair(rel, tgt));
            test_assert(it.get_var("Rel") == rel);
            test_assert(it.get_var("Tgt") == tgt);
            if (!invoked ++) {
                auto e = it.entity(i).add(other_rel, other_tgt);
                e.world().event(entry_event)
                    .entity(e)
                    .id(ecs_pair(other_rel, other_tgt))
                    .enqueue();
            }
        });

    world.event(entry_event).entity(world.entity().add(rel, tgt)).id(ecs_pair(rel, tgt))
        .enqueue();

    test_int(invoked, 1);
}

void Observer_fixed_src_w_each(void) {
    flecs::world world;

    struct Tag { };

    flecs::entity matched;
    flecs::entity e = world.entity();

    world.observer()
        .with<Tag>().src(e)
        .event(flecs::OnAdd)
        .each([&](flecs::iter& it, size_t) {
            matched = it.src(0);
        });

    test_assert(matched == 0);

    e.add<Tag>();

    test_assert(matched == e);

    matched = flecs::entity::null();

    world.entity().add<Tag>();
    
    test_assert(matched == 0);
}

void Observer_fixed_src_w_run(void) {
    flecs::world world;

    struct Tag { };

    flecs::entity matched;
    flecs::entity e = world.entity();

    world.observer()
        .with<Tag>().src(e)
        .event(flecs::OnAdd)
        .run([&](flecs::iter& it) {
            while (it.next()) {
                test_int(it.count(), 0);
                matched = it.src(0);
            }
        });

    test_assert(matched == 0);

    e.add<Tag>();

    test_assert(matched == e);

    matched = flecs::entity::null();

    world.entity().add<Tag>();
    
    test_assert(matched == 0);
}

void Observer_untyped_field(void) {
    flecs::world world;

    int invoked = 0, count = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .run([&](flecs::iter& it) {
            invoked ++;
            while (it.next()) {
                count ++;
                test_uint(sizeof(Position), it.size(0));
                auto f = it.field(0);
                Position *p = static_cast<Position*>(f[0]);
                test_int(p->x, 10);
                test_int(p->y, 20);
            }
        });

    world.entity().set(Position{10, 20});

    test_int(invoked, 1);
    test_int(count, 1);
}

void Observer_reuse_observer_builder(void) {
    flecs::world ecs;

    auto ob = ecs.observer<Position>().event(flecs::OnSet);

    int count_1 = 0;
    flecs::observer o1 = ob.each([&](Position& p) {
        count_1 ++;
    });

    int count_2 = 0;
    flecs::observer o2 = ob.with<Velocity>().each([&](Position& p) {
        count_2 ++;
    });

    test_assert(o1 != o2);

    ecs.entity().set(Position {10, 20});
    ecs.entity().set(Position {10, 20}).set(Velocity{1, 2});

    test_int(count_1, 2);
    test_int(count_2, 1);
}

void Observer_single_term_observer_w_var_get_var_pair_second(void) {
    flecs::world ecs;

    struct Relationship {};
    ecs.component<Relationship>();

    auto source = ecs.entity("SourceEntity");
    flecs::entity instance;
    int32_t invoked = 0;

    ecs.observer().event(flecs::OnAdd).with<Relationship>("$Source")
        .each([&](flecs::iter& it, size_t row) {
            test_assert(it.entity(row) == instance);
            test_assert(it.get_var("this") == instance);
            test_assert(it.get_var("Source") == source);
            invoked ++;
        });

    instance = ecs.entity("Instance");
    instance.add<Relationship>(source);
    test_int(invoked, 1);

    int32_t query_invoked = 0;
    ecs.query_builder().with<Relationship>("$Source")
        .each([&](flecs::iter& it, size_t row) {
            test_assert(it.entity(row) == instance);
            test_assert(it.get_var("Source") == source);
            query_invoked ++;
        });
    test_int(query_invoked, 1);
}

void Observer_single_term_observer_w_var_get_var_pair_first(void) {
    flecs::world ecs;

    auto tgt = ecs.entity("Tgt");
    auto rel = ecs.entity("Rel");
    flecs::entity instance;
    int32_t invoked = 0;

    ecs.observer().event(flecs::OnRemove).with("$Rel", tgt)
        .each([&](flecs::iter& it, size_t row) {
            test_assert(it.entity(row) == instance);
            test_assert(it.get_var("this") == instance);
            test_assert(it.get_var("Rel") == rel);
            invoked ++;
        });

    instance = ecs.entity("Instance").add(rel, tgt);
    test_int(invoked, 0);
    instance.remove(rel, tgt);
    test_int(invoked, 1);
}

void Observer_component_inheritance_each_multi_entity(void) {
    flecs::world ecs;

    ecs.component<ObserverUnit>();
    ecs.component<ObserverWarrior>().is_a<ObserverUnit>();

    flecs::entity tag = ecs.entity();

    int32_t count = 0, sum = 0;
    ecs.observer<ObserverUnit>()
        .with(tag)
        .event(flecs::OnRemove)
        .each([&](ObserverUnit& u) {
            sum += u.hp;
            count ++;
        });

    ecs.entity().set<ObserverWarrior>({{10}, 1}).add(tag);
    ecs.entity().set<ObserverWarrior>({{20}, 2}).add(tag);
    ecs.entity().set<ObserverWarrior>({{30}, 3}).add(tag);

    test_int(count, 0);

    ecs.remove_all(tag);

    test_int(count, 3);
    test_int(sum, 60);
}

void Observer_delete_w_on_remove_removing_other_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).remove<Velocity>();
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    e.destruct();
}

void Observer_delete_w_on_remove_removing_other_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::entity e, Position&) {
            e.remove<Velocity>();
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();

    e.destruct();

    test_assert(!e.is_alive());
}

void Observer_clear_w_on_remove_removing_other_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).remove<Velocity>();
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    e.clear();
}

void Observer_clear_w_on_remove_removing_other_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::entity e, Position&) {
            e.remove<Velocity>();
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();

    e.clear();

    test_assert(e.is_alive());
    test_assert(!e.has<Position>());
    test_assert(!e.has<Velocity>());
}

void Observer_delete_with_w_on_remove_removing_other_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).remove<Velocity>();
        });

    ecs.entity().add<Tag>().add<Position>().add<Velocity>();
    ecs.entity().add<Tag>().add<Position>().add<Velocity>();
    ecs.entity().add<Tag>().add<Position>().add<Velocity>();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs.delete_with<Tag>();
}

void Observer_delete_with_w_on_remove_removing_other_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::entity e, Position&) {
            e.remove<Velocity>();
        });

    flecs::entity e1 = ecs.entity().add<Tag>().add<Position>().add<Velocity>();
    flecs::entity e2 = ecs.entity().add<Tag>().add<Position>().add<Velocity>();
    flecs::entity e3 = ecs.entity().add<Tag>().add<Position>().add<Velocity>();
    flecs::entity e4 = ecs.entity().add<Position>().add<Velocity>();

    ecs.delete_with<Tag>();

    test_assert(!e1.is_alive());
    test_assert(!e2.is_alive());
    test_assert(!e3.is_alive());
    test_assert(e4.is_alive());
    test_assert(e4.has<Position>());
    test_assert(e4.has<Velocity>());
}

void Observer_remove_all_w_on_remove_removing_other_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).remove<Velocity>();
        });

    ecs.entity().add<Position>().add<Velocity>();
    ecs.entity().add<Position>().add<Velocity>();
    ecs.entity().add<Position>().add<Velocity>();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    ecs.remove_all<Position>();
}

void Observer_remove_all_w_on_remove_removing_other_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::entity e, Position&) {
            e.remove<Velocity>();
        });

    flecs::entity e1 = ecs.entity().add<Position>().add<Velocity>();
    flecs::entity e2 = ecs.entity().add<Position>().add<Velocity>();
    flecs::entity e3 = ecs.entity().add<Position>().add<Velocity>();

    ecs.remove_all<Position>();

    test_assert(e1.is_alive());
    test_assert(!e1.has<Position>());
    test_assert(!e1.has<Velocity>());
    test_assert(e2.is_alive());
    test_assert(!e2.has<Position>());
    test_assert(!e2.has<Velocity>());
    test_assert(e3.is_alive());
    test_assert(!e3.has<Position>());
    test_assert(!e3.has<Velocity>());
}

void Observer_delete_parent_w_on_remove_removing_other_from_child_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).remove<Velocity>();
        });

    flecs::entity parent = ecs.entity();
    ecs.entity().child_of(parent).add<Position>().add<Velocity>();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    parent.destruct();
}

void Observer_delete_parent_w_on_remove_removing_other_from_child_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::entity e, Position&) {
            e.remove<Velocity>();
        });

    flecs::entity parent = ecs.entity();
    flecs::entity child = ecs.entity().child_of(parent)
        .add<Position>().add<Velocity>();

    parent.destruct();

    test_assert(!parent.is_alive());
    test_assert(!child.is_alive());
}

void Observer_remove_w_on_remove_removing_other_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).remove<Velocity>();
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    e.remove<Position>();
}

void Observer_remove_w_on_remove_removing_other_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnRemove)
        .each([](flecs::entity e, Position&) {
            e.remove<Velocity>();
        });

    flecs::entity e = ecs.entity().add<Position>().add<Velocity>();

    e.remove<Position>();

    test_assert(e.is_alive());
    test_assert(!e.has<Position>());
    test_assert(!e.has<Velocity>());
}

void Observer_set_w_on_add_adding_other_w_world(void) {
    install_test_abort();

    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnAdd)
        .each([](flecs::iter& it, size_t i, Position&) {
            it.entity(i).stage(it.world()).add<Velocity>();
        });

    flecs::entity e = ecs.entity();

    test_expect_abort_code(ECS_LOCKED_STORAGE);
    e.set(Position{10, 20});
}

void Observer_set_w_on_add_adding_other_w_stage(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnAdd)
        .each([](flecs::entity e, Position&) {
            e.add<Velocity>();
        });

    flecs::entity e = ecs.entity();

    e.set(Position{10, 20});

    test_assert(e.has<Velocity>());
    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Observer_no_terms_custom_event(void) {
    flecs::world ecs;

    struct Evt { };

    flecs::entity e = ecs.entity();

    int32_t count = 0;
    flecs::entity last;

    ecs.observer()
        .event<Evt>()
        .each([&](flecs::entity src) {
            last = src;
            count ++;
        });

    test_int(count, 0);

    ecs.event<Evt>().entity(e).emit();

    test_int(count, 1);
    test_assert(last == e);
}

void Observer_no_terms_on_add(void) {
    flecs::world ecs;

    ecs.component<Position>();

    int32_t count = 0;
    flecs::entity last;

    ecs.observer()
        .event(flecs::OnAdd)
        .each([&](flecs::entity src) {
            last = src;
            count ++;
        });

    flecs::entity e = ecs.entity();
    e.add<Position>();

    test_int(count, 1);
    test_assert(last == e);
}

namespace {
class ObserverBindEntityClass {
public:
    void my_func(flecs::entity e) {
        last = e;
        count ++;
    }

    flecs::entity last;
    int32_t count = 0;
};
}

void Observer_each_w_std_bind_entity(void) {
    flecs::world ecs;

    ObserverBindEntityClass obj;

    ecs.observer()
        .with<Position>()
        .event(flecs::OnAdd)
        .each(std::bind(&ObserverBindEntityClass::my_func, &obj,
            std::placeholders::_1));

    flecs::entity e = ecs.entity();
    e.add<Position>();

    test_int(obj.count, 1);
    test_assert(obj.last == e);
}

void Observer_each_w_std_bind_front_entity(void) {
#ifdef __cpp_lib_bind_front
    flecs::world ecs;

    ObserverBindEntityClass obj;

    ecs.observer()
        .with<Position>()
        .event(flecs::OnAdd)
        .each(std::bind_front(&ObserverBindEntityClass::my_func, &obj));

    flecs::entity e = ecs.entity();
    e.add<Position>();

    test_int(obj.count, 1);
    test_assert(obj.last == e);
#else
    test_assert(true); // std::bind_front is not available
#endif
}

void Observer_copy_builder_w_events(void) {
    flecs::world ecs;

    int32_t count = 0;

    auto ob = ecs.observer<Position>().event(flecs::OnAdd);
    auto ob2 = ob;
    ob2.event(flecs::OnRemove).each([&](Position&) {
        count ++;
    });

    flecs::entity e = ecs.entity().set<Position>({10, 20});
    test_int(count, 1);

    e.remove<Position>();
    test_int(count, 2);
}
