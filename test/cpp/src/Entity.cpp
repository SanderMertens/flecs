#include <cpp.h>

struct Parent {
    struct EntityType { };
};

void Entity_new(void) {
    flecs::world world;

    auto entity = world.entity();
    test_assert(entity);
}

void Entity_new_named(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo");
    test_assert(entity);
    test_str(entity.name().c_str(), "Foo");
}

void Entity_new_named_from_scope(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo");
    test_assert(entity);
    test_str(entity.name().c_str(), "Foo");

    auto prev = world.set_scope(entity);

    auto child = world.entity("Bar");
    test_assert(child != 0);

    world.set_scope(prev);

    test_str(child.name().c_str(), "Bar");
    test_str(child.path().c_str(), "::Foo::Bar");
}

void Entity_new_nested_named_from_scope(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo");
    test_assert(entity);
    test_str(entity.name().c_str(), "Foo");

    auto prev = world.set_scope(entity);

    auto child = world.entity("Bar::Hello");
    test_assert(child != 0);

    world.set_scope(prev);

    test_str(child.name().c_str(), "Hello");
    test_str(child.path().c_str(), "::Foo::Bar::Hello");
}

void Entity_new_nested_named_from_nested_scope(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo::Bar");
    test_assert(entity);
    test_str(entity.name().c_str(), "Bar");
    test_str(entity.path().c_str(), "::Foo::Bar");

    auto prev = world.set_scope(entity);

    auto child = world.entity("Hello::World");
    test_assert(child != 0);

    world.set_scope(prev);

    test_str(child.name().c_str(), "World");
    test_str(child.path().c_str(), "::Foo::Bar::Hello::World");
}

void Entity_new_named_from_scope_with_custom_separator(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo.Bar", ".", ".");
    test_assert(entity);
    test_str(entity.name().c_str(), "Bar");
    test_str(entity.path(".", ".").c_str(), ".Foo.Bar");

    auto parent = world.lookup("Foo");
    test_assert(parent != 0);
    test_str(parent.name().c_str(), "Foo");

    auto child = world.lookup("Foo.Bar", ".", ".");
    test_assert(child != 0);
    test_str(child.name().c_str(), "Bar");
    test_str(child.path(".", ".").c_str(), ".Foo.Bar");
}


void Entity_new_add(void) {
    flecs::world world;

    world.component<Position>();

    auto entity = world.entity()
        .add<Position>();

    test_assert(entity);
    test_assert(entity.has<Position>());
}

void Entity_new_add_2(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>();

    auto entity = world.entity()
        .add<Position>()
        .add<Velocity>();

    test_assert(entity);
    test_assert(entity.has<Position>());
    test_assert(entity.has<Velocity>());
}

void Entity_new_set(void) {
    flecs::world world;

    world.component<Position>();

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    const Position *p = entity.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_new_set_2(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>();

    auto entity = world.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    test_assert(entity);
    test_assert(entity.has<Position>());
    test_assert(entity.has<Velocity>());

    const Position *p = entity.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = entity.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_add(void) {
    flecs::world world;

    world.component<Position>();

    auto entity = world.entity();
    test_assert(entity);

    entity.add<Position>();
    test_assert(entity.has<Position>());
}

void Entity_remove(void) {
    flecs::world world;

    world.component<Position>();

    auto entity = world.entity();
    test_assert(entity);

    entity.add<Position>();
    test_assert(entity.has<Position>());

    entity.remove<Position>();
    test_assert(!entity.has<Position>());
}

void Entity_set(void) {
    flecs::world world;

    world.component<Position>();

    auto entity = world.entity();
    test_assert(entity);

    entity.set<Position>({10, 20});
    test_assert(entity.has<Position>());

    const Position *p = entity.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_emplace_2(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .emplace<Position>(10.0f, 20.0f)
        .emplace<Velocity>(30.0f, 40.0f);

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = e.try_get<Velocity>();
    test_assert(v != NULL);
    test_int(v->x, 30);
    test_int(v->y, 40);
}

void Entity_emplace_after_add(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .add<Position>()
        .emplace<Velocity>(30.0f, 40.0f);

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_assert(v != NULL);
    test_int(v->x, 30);
    test_int(v->y, 40);
}

void Entity_emplace_after_add_pair(void) {
    flecs::world ecs;

    auto dummy = ecs.entity();

    auto e = ecs.entity()
        .add(flecs::ChildOf, dummy)
        .emplace<Velocity>(30.0f, 40.0f);

    test_assert(e.has(flecs::ChildOf, dummy));
    test_assert(e.has<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_assert(v != NULL);
    test_int(v->x, 30);
    test_int(v->y, 40);
}

void Entity_emplace_pair(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .emplace<Position, Tag>(10.0f, 20.0f);

    test_assert((e.has<Position, Tag>()));

    const Position *p = e.try_get<Position, Tag>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_emplace_pair_w_entity(void) {
    flecs::world ecs;

    auto tag = ecs.entity();

    auto e = ecs.entity()
        .emplace_first<Position>(tag, 10.0f, 20.0f);

    test_assert((e.has<Position>(tag)));

    const Position *p = e.try_get<Position>(tag);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_emplace_pair_type(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .emplace<flecs::pair<Position, Tag>>(10.0f, 20.0f);

    test_assert((e.has<Position, Tag>()));

    const Position *p = e.try_get<Position, Tag>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_emplace_pair_second(void) {
    flecs::world ecs;

    auto tag = ecs.entity();

    auto e = ecs.entity()
        .emplace_second<Position>(tag, 10.0f, 20.0f);

    test_assert((e.has_second<Position>(tag)));

    const Position *p = e.try_get_second<Position>(tag);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_add_2(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>();

    auto entity = world.entity();
    test_assert(entity);

    entity.add<Position>()
          .add<Velocity>();

    test_assert(entity.has<Position>());
    test_assert(entity.has<Velocity>());
}

void Entity_add_entity(void) {
    flecs::world world;

    auto tag = world.entity();
    test_assert(tag != 0);

    auto entity = world.entity();
    test_assert(entity);

    entity.add(tag);
    test_assert(entity.has(tag));
}

void Entity_add_childof(void) {
    flecs::world world;

    auto parent = world.entity();
    test_assert(parent != 0);

    auto entity = world.entity();
    test_assert(entity);

    entity.add(flecs::ChildOf, parent);
    test_assert(entity.has(flecs::ChildOf, parent));
}

void Entity_add_instanceof(void) {
    flecs::world world;

    auto base = world.entity();
    test_assert(base != 0);

    auto entity = world.entity();
    test_assert(entity);

    entity.add(flecs::IsA, base);
    test_assert(entity.has(flecs::IsA, base));
}

void Entity_remove_2(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>();

    auto entity = world.entity();
    test_assert(entity);

    entity.add<Position>()
          .add<Velocity>();

    test_assert(entity.has<Position>());
    test_assert(entity.has<Velocity>());

    entity.remove<Position>()
          .remove<Velocity>();

    test_assert(!entity.has<Position>());
    test_assert(!entity.has<Velocity>());          
}

void Entity_set_2(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>();

    auto entity = world.entity();
    test_assert(entity);

    entity.set<Position>({10, 20})
        .set<Velocity>({1, 2});    
    test_assert(entity.has<Position>());
    test_assert(entity.has<Velocity>());

    const Position *p = entity.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = entity.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);    
}

void Entity_remove_entity(void) {
    flecs::world world;

    auto tag = world.entity();
    test_assert(tag != 0);

    auto entity = world.entity();
    test_assert(entity);

    entity.add(tag);
    test_assert(entity.has(tag));

    entity.remove(tag);
    test_assert(!entity.has(tag));
}

void Entity_remove_childof(void) {
    flecs::world world;

    auto parent = world.entity();
    test_assert(parent != 0);

    auto entity = world.entity();
    test_assert(entity);

    entity.add(flecs::ChildOf, parent);
    test_assert(entity.has(flecs::ChildOf, parent));

    entity.remove(flecs::ChildOf, parent);
    test_assert(!entity.has(flecs::ChildOf, parent));
}

void Entity_remove_instanceof(void) {
    flecs::world world;

    auto base = world.entity();
    test_assert(base != 0);

    auto entity = world.entity();
    test_assert(entity);

    entity.add(flecs::IsA, base);
    test_assert(entity.has(flecs::IsA, base));
    
    entity.remove(flecs::IsA, base);
    test_assert(!entity.has(flecs::IsA, base));
}

void Entity_get_generic(void) {
    flecs::world world;

    auto position = world.component<Position>();

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    const void *void_p = entity.get(position);
    test_assert(void_p != nullptr);

    const Position *p = static_cast<const Position*>(void_p);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_ensure_generic(void) {
    flecs::world world;

    auto position = world.component<Position>();

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    bool invoked;
    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&invoked](flecs::entity e, Position& p) {
            invoked = true;
        });

    void *void_p = entity.ensure(position);
    test_assert(void_p != nullptr);

    Position *p = static_cast<Position*>(void_p);
    test_int(p->x, 10);
    test_int(p->y, 20);

    entity.modified(position);
    test_bool(invoked, true);
}

void Entity_get_generic_w_id(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id id = position;

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    const void *void_p = entity.get(id);
    test_assert(void_p != nullptr);

    const Position *p = static_cast<const Position*>(void_p);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_get_generic_w_id_t(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id_t id = position;

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    const void *void_p = entity.get(id);
    test_assert(void_p != nullptr);

    const Position *p = static_cast<const Position*>(void_p);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_ensure_generic_w_id(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id id = position;

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    bool invoked;
    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&invoked](flecs::entity e, Position& p) {
            invoked = true;
        });

    void *void_p = entity.ensure(id);
    test_assert(void_p != nullptr);

    Position *p = static_cast<Position*>(void_p);
    test_int(p->x, 10);
    test_int(p->y, 20);

    entity.modified(id);
    test_bool(invoked, true);
}

void Entity_ensure_generic_w_id_t(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id_t id = position;

    auto entity = world.entity()
        .set<Position>({10, 20});

    test_assert(entity);
    test_assert(entity.has<Position>());

    bool invoked;
    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&invoked](flecs::entity e, Position& p) {
            invoked = true;
        });

    void *void_p = entity.ensure(id);
    test_assert(void_p != nullptr);

    Position *p = static_cast<Position*>(void_p);
    test_int(p->x, 10);
    test_int(p->y, 20);

    entity.modified(id);
    test_bool(invoked, true);
}

void Entity_get_w_id(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set<Position>({10, 20});
    
    const Position *p = static_cast<const Position*>(e.get(world.id<Position>()));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_get_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set<Position>({10, 20});
    
    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_n_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set<Position>({10, 20});
    e.set<Velocity>({1, 2});

    const auto [p, v] = e.get_n<Position, Velocity>();
    test_int(p.x, 10);
    test_int(p.y, 20);
    test_int(v.x, 1);
    test_int(v.y, 2);
}

void Entity_get_r_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();

    e.set<Position>(tgt, {10, 20});
    
    const Position* p = static_cast<const Position*>(e.get(world.id<Position>(), tgt));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_get_R_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();
    e.set<Position>(tgt, {10, 20});
    
    const Position& p = e.get<Position>(tgt);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_R_T(void) {
    flecs::world world;

    struct Tgt { };

    flecs::entity e = world.entity();
    e.set<Position, Tgt>({10, 20});
    
    const Position& p = e.get<Position, Tgt>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_r_T(void) {
    flecs::world world;

    flecs::entity rel = world.entity();
    flecs::entity e = world.entity();
    e.set_second<Position>(rel, {10, 20});
    
    const Position& p = e.get_second<Position>(rel);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_w_id_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();

    test_expect_abort();
    e.get(world.id<Position>());
}

void Entity_get_T_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();

    test_expect_abort();
    e.get<Position>();
}

void Entity_get_r_t_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity tgt = world.entity();

    test_expect_abort();
    e.get(world.id<Position>(), tgt);
}

void Entity_get_R_t_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity tgt = world.entity();

    test_expect_abort();
    e.get<Position>(tgt);
}

void Entity_get_R_T_not_found(void) {
    struct Tgt { };

    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();

    test_expect_abort();
    e.get<Position, Tgt>();
}

void Entity_get_r_T_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity tgt = world.entity();

    test_expect_abort();
    e.get_second<Position>(tgt);
}

void Entity_try_get_w_id(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    const Position *p = static_cast<const Position*>(e.try_get(world.id<Position>()));
    test_assert(p == nullptr);

    e.set<Position>({10, 20});
    
    p = static_cast<const Position*>(e.try_get(world.id<Position>()));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    const Position *p = e.try_get<Position>();
    test_assert(p == nullptr);

    e.set<Position>({10, 20});
    
    p = e.try_get<Position>();
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_n_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    {
        const auto [p, v] = e.try_get_n<Position, Velocity>();
        test_assert(p == nullptr);
        test_assert(v == nullptr);
    }

    e.set<Position>({10, 20});
    e.set<Velocity>({1, 2});

    {
        const auto [p, v] = e.try_get_n<Position, Velocity>();
        test_assert(p != nullptr);
        test_assert(v != nullptr);

        test_int(p->x, 10);
        test_int(p->y, 20);
        test_int(v->x, 1);
        test_int(v->y, 2);
    }
}

void Entity_try_get_r_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();

    const Position *p = static_cast<const Position*>(e.try_get_mut(world.id<Position>(), tgt));
    test_assert(p == nullptr);

    e.set<Position>(tgt, {10, 20});
    
    p = static_cast<const Position*>(e.get_mut(world.id<Position>(), tgt));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_R_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();

    const Position *p = e.try_get<Position>(tgt);
    test_assert(p == nullptr);

    e.set<Position>(tgt, {10, 20});
    
    p = e.try_get<Position>(tgt);
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_R_T(void) {
    flecs::world world;

    struct Tgt { };

    flecs::entity e = world.entity();

    const Position *p = e.try_get<Position, Tgt>();
    test_assert(p == nullptr);

    e.set<Position, Tgt>({10, 20});
    
    p = e.try_get<Position, Tgt>();
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_r_T(void) {
    flecs::world world;

    flecs::entity rel = world.entity();
    flecs::entity e = world.entity();

    const Position *p = e.try_get_second<Position>(rel);
    test_assert(p == nullptr);

    e.set_second<Position>(rel, {10, 20});
    
    p = e.try_get_second<Position>(rel);
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_get_mut_w_id(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set<Position>({10, 20});
    
    Position *p = static_cast<Position*>(e.get_mut(world.id<Position>()));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_get_mut_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set<Position>({10, 20});
    
    Position& p = e.get_mut<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_mut_n_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set<Position>({10, 20});
    e.set<Velocity>({1, 2});

    auto [p, v] = e.get_mut_n<Position, Velocity>();
    p.x += 15;
    v.y += 2;
    test_int(e.get<Position>().x, 25);
    test_int(e.get<Position>().y, 20);
    test_int(e.get<Velocity>().x, 1);
    test_int(e.get<Velocity>().y, 4);
}

void Entity_get_mut_r_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();

    e.set<Position>(tgt, {10, 20});
    
    Position* p = static_cast<Position*>(e.get_mut(world.id<Position>(), tgt));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_get_mut_R_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();
    e.set<Position>(tgt, {10, 20});
    
    Position& p = e.get_mut<Position>(tgt);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_mut_R_T(void) {
    flecs::world world;

    struct Tgt { };

    flecs::entity e = world.entity();
    e.set<Position, Tgt>({10, 20});
    
    Position& p = e.get_mut<Position, Tgt>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_mut_r_T(void) {
    flecs::world world;

    flecs::entity rel = world.entity();
    flecs::entity e = world.entity();
    e.set_second<Position>(rel, {10, 20});
    
    Position& p = e.get_mut_second<Position>(rel);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_get_mut_pair_second_type(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    e.set_second<Tag, Position>({10, 20});

    Position& p = e.get_mut_second<Tag, Position>();
    p.x += 5;
    p.y += 7;

    const Position *ptr = e.try_get_second<Tag, Position>();
    test_assert(ptr != nullptr);
    test_int(ptr->x, 15);
    test_int(ptr->y, 27);
}


void Entity_get_mut_w_id_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();

    test_expect_abort();
    e.get_mut(world.id<Position>());
}

void Entity_get_mut_T_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();

    test_expect_abort();
    e.get_mut<Position>();
}

void Entity_get_mut_r_t_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity tgt = world.entity();

    test_expect_abort();
    e.get_mut(world.id<Position>(), tgt);
}

void Entity_get_mut_R_t_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity tgt = world.entity();

    test_expect_abort();
    e.get_mut<Position>(tgt);
}

void Entity_get_mut_R_T_not_found(void) {
    struct Tgt { };

    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();

    test_expect_abort();
    e.get_mut<Position, Tgt>();
}

void Entity_get_mut_r_T_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity tgt = world.entity();

    test_expect_abort();
    e.get_mut_second<Position>(tgt);
}

void Entity_try_get_mut_w_id(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    Position *p = static_cast<Position*>(e.try_get_mut(world.id<Position>()));
    test_assert(p == nullptr);

    e.set<Position>({10, 20});
    
    p = static_cast<Position*>(e.try_get_mut(world.id<Position>()));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_mut_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    Position *p = e.try_get_mut<Position>();
    test_assert(p == nullptr);

    e.set<Position>({10, 20});
    
    p = e.try_get_mut<Position>();
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_mut_n_T(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    {
        auto [p, v] = e.try_get_mut_n<Position, Velocity>();
        test_assert(p == nullptr);
        test_assert(v == nullptr);
    }

    e.set<Position>({10, 20});
    e.set<Velocity>({1, 2});

    {
        auto [p, v] = e.try_get_mut_n<Position, Velocity>();
        test_assert(p != nullptr);
        test_assert(v != nullptr);

        p->x += 15;
        v->y += 2;

        test_int(e.get<Position>().x, 25);
        test_int(e.get<Position>().y, 20);
        test_int(e.get<Velocity>().x, 1);
        test_int(e.get<Velocity>().y, 4);
    }
}

void Entity_try_get_mut_r_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();

    Position *p = static_cast<Position*>(e.try_get_mut(world.id<Position>(), tgt));
    test_assert(p == nullptr);

    e.set<Position>(tgt, {10, 20});
    
    p = static_cast<Position*>(e.get_mut(world.id<Position>(), tgt));
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_mut_R_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity();

    Position *p = e.try_get_mut<Position>(tgt);
    test_assert(p == nullptr);

    e.set<Position>(tgt, {10, 20});
    
    p = e.try_get_mut<Position>(tgt);
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_mut_R_T(void) {
    flecs::world world;

    struct Tgt { };

    flecs::entity e = world.entity();

    Position *p = e.try_get_mut<Position, Tgt>();
    test_assert(p == nullptr);

    e.set<Position, Tgt>({10, 20});
    
    p = e.try_get_mut<Position, Tgt>();
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_mut_enum_constant(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    Position *p = e.try_get_mut<Position>(One);
    test_assert(p == nullptr);

    e.set<Position>(One, {10, 20});

    p = e.try_get_mut<Position>(One);
    test_assert(p != nullptr);

    p->x += 1;
    p->y += 2;

    const Position *ptr = e.try_get<Position>(One);
    test_assert(ptr != nullptr);
    test_int(ptr->x, 11);
    test_int(ptr->y, 22);
}

void Entity_try_get_mut_r_T(void) {
    flecs::world world;

    flecs::entity rel = world.entity();
    flecs::entity e = world.entity();

    Position *p = e.try_get_mut_second<Position>(rel);
    test_assert(p == nullptr);

    e.set_second<Position>(rel, {10, 20});
    
    p = e.try_get_mut_second<Position>(rel);
    test_assert(p != nullptr);

    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_try_get_mut_pair_second_type(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    Position *p = e.try_get_mut_second<Tag, Position>();
    test_assert(p == nullptr);

    e.set_second<Tag, Position>({10, 20});

    p = e.try_get_mut_second<Tag, Position>();
    test_assert(p != nullptr);

    p->x += 1;
    p->y += 2;

    const Position *ptr = e.try_get_second<Tag, Position>();
    test_assert(ptr != nullptr);
    test_int(ptr->x, 11);
    test_int(ptr->y, 22);
}

void Entity_set_generic(void) {
    flecs::world world;

    auto position = world.component<Position>();

    Position p = {10, 20};

    auto e = world.entity()
        .set_ptr(position, sizeof(Position), &p);

    test_assert(e.has<Position>());
    test_assert(e.has(position));

    const Position *ptr = e.try_get<Position>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_set_generic_w_id(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id id = position;

    Position p = {10, 20};

    auto e = world.entity()
        .set_ptr(id, sizeof(Position), &p);

    test_assert(e.has<Position>());
    test_assert(e.has(id));

    const Position *ptr = e.try_get<Position>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_set_generic_w_id_t(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id_t id = position;

    Position p = {10, 20};

    auto e = world.entity()
        .set_ptr(id, sizeof(Position), &p);

    test_assert(e.has<Position>());
    test_assert(e.has(id));

    const Position *ptr = e.try_get<Position>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_set_generic_no_size(void) {
    flecs::world world;

    auto position = world.component<Position>();

    Position p = {10, 20};

    auto e = world.entity()
        .set_ptr(position, &p);

    test_assert(e.has<Position>());
    test_assert(e.has(position));

    const Position *ptr = e.try_get<Position>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_set_generic_no_size_w_id(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id id = position;

    Position p = {10, 20};

    auto e = world.entity()
        .set_ptr(id, &p);

    test_assert(e.has<Position>());
    test_assert(e.has(id));

    const Position *ptr = e.try_get<Position>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_set_generic_no_size_w_id_t(void) {
    flecs::world world;

    auto position = world.component<Position>();
    flecs::id_t id = position;

    Position p = {10, 20};

    auto e = world.entity()
        .set_ptr(id, &p);

    test_assert(e.has<Position>());
    test_assert(e.has(id));

    const Position *ptr = e.try_get<Position>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_set_T(void) {
    flecs::world world;

    flecs::entity e = world.entity()
        .set(Position{10, 20});

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_set_R_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity()
        .set<Position>(tgt, {10, 20});

    const Position& p = e.get<Position>(tgt);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_set_R_T(void) {
    flecs::world world;

    struct Tgt { };
    
    flecs::entity e = world.entity()
        .set<Position, Tgt>({10, 20});

    const Position& p = e.get<Position, Tgt>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_set_r_T(void) {
    flecs::world world;

    flecs::entity rel = world.entity();
    
    flecs::entity e = world.entity()
        .set_second<Position>(rel, {10, 20});

    const Position& p = e.get_second<Position>(rel);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_set_r_t_generic_no_size(void) {
    flecs::world world;

    auto position = world.component<Position>();

    Position position_data = {10, 20};

    flecs::entity rel = world.entity();
    
    flecs::entity e = world.entity()
        .set_ptr(ecs_pair(rel, position), &position_data);

    const Position* p = e.try_get_second<Position>(rel);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_assign_T(void) {
    flecs::world world;

    flecs::entity e = world.entity().add<Position>();

    e.assign(Position{10, 20});

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_assign_R_t(void) {
    flecs::world world;

    flecs::entity tgt = world.entity();
    flecs::entity e = world.entity().add<Position>(tgt);
    e.assign<Position>(tgt, {10, 20});

    const Position& p = e.get<Position>(tgt);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_assign_R_T(void) {
    flecs::world world;

    struct Tgt { };
    
    flecs::entity e = world.entity().add<Position, Tgt>();
    e.assign<Position, Tgt>({10, 20});

    const Position& p = e.get<Position, Tgt>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_assign_r_T(void) {
    flecs::world world;

    flecs::entity rel = world.entity();
    
    flecs::entity e = world.entity().add_second<Position>(rel);
    e.assign_second<Position>(rel, {10, 20});

    const Position& p = e.get_second<Position>(rel);
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_assign_T_not_found(void) {
    install_test_abort();
    
    flecs::world world;

    test_expect_abort();
    world.entity()
        .assign(Position{10, 20});
}

void Entity_assign_R_t_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity tgt = world.entity();

    test_expect_abort();
    world.entity()
        .assign<Position>(tgt, {10, 20});
}

void Entity_assign_R_T_not_found(void) {
    install_test_abort();

    flecs::world world;

    struct Tgt { };
    
    test_expect_abort();
    world.entity()
        .assign<Position, Tgt>({10, 20});
}

void Entity_assign_r_T_not_found(void) {
    install_test_abort();

    flecs::world world;

    flecs::entity rel = world.entity();
    
    test_expect_abort();
    world.entity()
        .assign_second<Position>(rel, {10, 20});
}

void Entity_assign_w_on_set_hook(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_set([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();

    test_int(invoked, 0);

    e.assign(Position{10, 20});

    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_assign_w_on_set_observer(void) {
    flecs::world world;

    int invoked = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();

    test_int(invoked, 0);

    e.assign(Position{10, 20});

    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_assign_w_change_detect(void) {
    flecs::world world;

    auto q = world.query_builder<const Position>()
        .detect_changes()
        .build();

    test_bool(true, q.changed());
    q.each([](const Position& p) {});
    test_bool(false, q.changed());

    flecs::entity e = world.entity().add<Position>();

    test_bool(true, q.changed());
    q.each([](const Position& p) {});
    test_bool(false, q.changed());

    e.assign(Position{10, 20});

    test_bool(true, q.changed());
    q.each([](const Position& p) {});
    test_bool(false, q.changed());

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_defer_assign_w_on_set_hook(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_set([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();

    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    test_int(invoked, 0);
    stage_1.merge();

    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_defer_assign_w_on_set_observer(void) {
    flecs::world world;

    int invoked = 0;

    world.observer<Position>()
        .event(flecs::OnSet)
        .each([&](Position& p) {
            test_int(p.x, 10);
            test_int(p.y, 20);
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();

    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    test_int(invoked, 0);
    stage_1.merge();

    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_defer_assign_w_change_detect(void) {
    flecs::world world;

    auto q = world.query_builder<const Position>()
        .detect_changes()
        .build();

    test_bool(true, q.changed());
    q.each([](const Position& p) {});
    test_bool(false, q.changed());

    flecs::entity e = world.entity().add<Position>();

    test_bool(true, q.changed());
    q.each([](const Position& p) {});
    test_bool(false, q.changed());

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    test_bool(false, q.changed());
    stage_1.merge();

    test_bool(true, q.changed());
    q.each([](const Position& p) {});
    test_bool(false, q.changed());

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_add_role(void) {
    flecs::world world;

    auto entity = world.entity();

    entity = entity.add_flags(flecs::PAIR);

    test_assert(entity & ECS_PAIR);
}

void Entity_remove_role(void) {
    flecs::world world;

    auto entity = world.entity();

    flecs::entity_t id = entity;

    entity = entity.add_flags(flecs::PAIR);

    test_assert(entity & ECS_PAIR);

    entity = entity.remove_flags();

    test_assert(entity == id);
}

void Entity_has_role(void) {
    flecs::world world;

    auto entity = world.entity();

    entity = entity.add_flags(flecs::PAIR);

    test_assert(entity.has_flags(flecs::PAIR));

    entity = entity.remove_flags();

    test_assert(!entity.has_flags(flecs::PAIR));
}

void Entity_pair_role(void) {
    flecs::world world;

    auto a = world.entity();
    auto b = world.entity();

    auto pair = flecs::id(a, b);
    pair = pair.add_flags(flecs::PAIR);
    
    test_assert(pair.has_flags(flecs::PAIR));

    auto rel = pair.first();
    auto obj = pair.second();

    test_assert(rel == a);
    test_assert(obj == b);
}

void Entity_equals(void) {
    flecs::world world;

    auto e1 = world.entity();
    auto e2 = world.entity();

    auto e1_2 = world.entity(e1);
    auto e2_2 = world.entity(e2);

    test_assert(e1 == e1_2);
    test_assert(e2 == e2_2);
    test_assert(e1 >= e1_2);
    test_assert(e1 <= e1_2);
    test_assert(e2 >= e2_2);
    test_assert(e2 <= e2_2);
    test_assert(e1 != e2);

    test_assert(!(e2 == e1_2));
    test_assert(!(e1 == e2_2));
    test_assert(!(e2 <= e1_2));
    test_assert(!(e1 >= e2_2));
    test_assert(!(e2 != e2));
}

void Entity_compare_0(void) {
    flecs::world world;

    auto e = world.entity();
    auto e0 = world.entity(0);
    auto e0_2 = world.entity(0);

    test_assert(e != e0);
    test_assert(e > e0);
    test_assert(e >= e0);
    test_assert(e0 < e);
    test_assert(e0 <= e);

    test_assert(e0 == e0_2);
    test_assert(e0 >= e0_2);
    test_assert(e0 <= e0_2);
}

void Entity_compare_id_t(void) {
    flecs::world world;

    auto e1 = world.entity();
    auto e2 = world.entity();

    flecs::id_t id1 = e1;
    flecs::id_t id2 = e2;

    test_assert(e1 == id1);
    test_assert(e2 == id2);

    test_assert(e1 != id2);
    test_assert(e2 != id1);

    test_assert(e1 >= id1);
    test_assert(e2 >= id2);

    test_assert(e1 <= id1);
    test_assert(e2 <= id2);

    test_assert(e1 <= id2);
    test_assert(e2 >= id1);

    test_assert(e1 < id2);
    test_assert(e2 > id1); 
    

    test_assert(!(e2 == id1));
    test_assert(!(e1 == id2));

    test_assert(!(e2 != id2));
    test_assert(!(e1 != id1));

    test_assert(!(e1 >= id2));
    test_assert(!(e2 <= id1));

    test_assert(!(e2 < id2));
    test_assert(!(e1 > id1)); 
}

void Entity_compare_id(void) {
    flecs::world world;

    auto e1 = world.entity();
    auto e2 = world.entity();

    flecs::id id1 = e1;
    flecs::id id2 = e2;

    test_assert(e1 == id1);
    test_assert(e2 == id2);

    test_assert(e1 != id2);
    test_assert(e2 != id1);

    test_assert(e1 >= id1);
    test_assert(e2 >= id2);

    test_assert(e1 <= id1);
    test_assert(e2 <= id2);

    test_assert(e1 <= id2);
    test_assert(e2 >= id1);

    test_assert(e1 < id2);
    test_assert(e2 > id1); 
    

    test_assert(!(e2 == id1));
    test_assert(!(e1 == id2));

    test_assert(!(e2 != id2));
    test_assert(!(e1 != id1));

    test_assert(!(e1 >= id2));
    test_assert(!(e2 <= id1));

    test_assert(!(e2 < id2));
    test_assert(!(e1 > id1)); 
}

void Entity_compare_literal(void) {
    flecs::world world;

    auto e1 = world.entity(500);
    auto e2 = world.entity(600);

    test_assert(e1 == 500);
    test_assert(e2 == 600);

    test_assert(e1 != 600);
    test_assert(e2 != 500);

    test_assert(e1 >= 500);
    test_assert(e2 >= 600);

    test_assert(e1 <= 500);
    test_assert(e2 <= 600);

    test_assert(e1 <= 600);
    test_assert(e2 >= 500);

    test_assert(e1 < 600);
    test_assert(e2 > 500); 
    

    test_assert(!(e2 == 500));
    test_assert(!(e1 == 600));

    test_assert(!(e2 != 600));
    test_assert(!(e1 != 500));

    test_assert(!(e1 >= 600));
    test_assert(!(e2 <= 500));

    test_assert(!(e2 < 600));
    test_assert(!(e1 > 500));
}

void Entity_greater_than(void) {
    flecs::world world;

    auto e1 = world.entity();
    auto e2 = world.entity();

    test_assert(e2 > e1);
    test_assert(e2 >= e1);
}

void Entity_less_than(void) {
    flecs::world world;

    auto e1 = world.entity();
    auto e2 = world.entity();

    test_assert(e1 < e2);
    test_assert(e1 <= e2);
}

void Entity_not_0_or_1(void) {
    flecs::world world;

    auto e = world.entity();

    flecs::id_t id = e;

    test_assert(id != 0);
    test_assert(id != 1);
}

void Entity_not_true_or_false(void) {
    flecs::world world;

    auto e = world.entity();

    flecs::id_t id = e;

    test_assert(id != true);
    test_assert(id != false);
}

void Entity_has_childof(void) {
    flecs::world world;

    auto parent = world.entity();

    auto e = world.entity()
        .add(flecs::ChildOf, parent);

    test_assert(e.has(flecs::ChildOf, parent));
}

void Entity_has_instanceof(void) {
    flecs::world world;

    auto base = world.entity();

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has(flecs::IsA, base));
}

void Entity_has_instanceof_indirect(void) {
    flecs::world world;

    auto base_of_base = world.entity();

    auto base = world.entity()
        .add(flecs::IsA, base_of_base);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has(flecs::IsA, base_of_base));
}

void Entity_null_string(void) {
    flecs::world world;

    auto e = world.entity();

    test_str(e.name().c_str(), "");
}

void Entity_set_name(void) {
    flecs::world world;

    auto e = world.entity();
    test_str(e.name().c_str(), "");

    e.set_name("Foo");
    test_str(e.name().c_str(), "Foo");
}

void Entity_change_name(void) {
    flecs::world world;

    auto e = world.entity("Bar");
    test_str(e.name().c_str(), "Bar");

    e.set_name("Foo");
    test_str(e.name().c_str(), "Foo");
}

void Entity_delete(void) {
    flecs::world world;

    auto e = world.entity()
        .add<Position>()
        .add<Velocity>();

    e.destruct();

    test_assert(!e.is_alive());

    auto e2 = world.entity();

    // Entity ids should be equal without the generation
    test_assert((uint32_t)e2 == (uint32_t)e);
    test_assert(e2 != e);
}

void Entity_clear(void) {
    flecs::world world;

    auto e = world.entity()
        .add<Position>()
        .add<Velocity>();

    e.clear();

    test_assert(!e.has<Position>());
    test_assert(!e.has<Velocity>());

    auto e2 = world.entity();
    test_assert(e2 > e);
}

void Entity_foce_owned(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);
    world.component<Velocity>().add(flecs::OnInstantiate, flecs::Inherit);

    auto prefab = world.prefab()
        .add<Position>()
        .add<Velocity>()
        .auto_override<Position>();

    auto e = world.entity()
        .add(flecs::IsA, prefab);
    
    test_assert(e.has<Position>());
    test_assert(e.owns<Position>());
    test_assert(e.has<Velocity>());
    test_assert(!e.owns<Velocity>());
}

void Entity_force_owned_2(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);
    world.component<Velocity>().add(flecs::OnInstantiate, flecs::Inherit);

    auto prefab = world.prefab()
        .add<Position>()
        .add<Velocity>()
        .auto_override<Position>()
        .auto_override<Velocity>();

    auto e = world.entity()
        .add(flecs::IsA, prefab);
    
    test_assert(e.has<Position>());
    test_assert(e.owns<Position>());
    test_assert(e.has<Velocity>());
    test_assert(e.owns<Velocity>());
}

void Entity_force_owned_nested(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);
    world.component<Velocity>().add(flecs::OnInstantiate, flecs::Inherit);

    auto prefab = world.prefab()
        .add<Position>()
        .add<Velocity>()
        .auto_override<Position>();

    auto prefab_2 = world.prefab()
        .add(flecs::IsA, prefab);

    auto e = world.entity()
        .add(flecs::IsA, prefab_2);
    
    test_assert(e.has<Position>());
    test_assert(e.owns<Position>());
    test_assert(e.has<Velocity>());
    test_assert(!e.owns<Velocity>());
}

struct MyTag { };

void Entity_tag_has_size_zero(void) {
    flecs::world world;

    auto comp = world.component<MyTag>();

    auto ptr = comp.try_get<flecs::Component>();
    test_int(ptr->size, 0);
    test_int(ptr->alignment, 0);
}

void Entity_get_null_name(void) {
    flecs::world world;

    auto e = world.entity().set_name(nullptr);

    auto n = e.name();
    test_assert(n.size() == 0);
}

void Entity_get_target(void) {
    flecs::world world;

    auto Rel = world.entity();

    auto obj1 = world.entity()
        .add<Position>();

    auto obj2 = world.entity()
        .add<Velocity>();

    auto obj3 = world.entity()
        .add<Mass>();

    auto child = world.entity()
        .add(Rel, obj1)
        .add(Rel, obj2)
        .add(Rel, obj3);

    auto p = child.target(Rel);
    test_assert(p != 0);
    test_assert(p == obj1);

    p = child.target(Rel, 0);
    test_assert(p != 0);
    test_assert(p == obj1);

    p = child.target(Rel, 1);
    test_assert(p != 0);
    test_assert(p == obj2);

    p = child.target(Rel, 2);
    test_assert(p != 0);
    test_assert(p == obj3);

    p = child.target(Rel, 3);
    test_assert(p == 0);
}

void Entity_get_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity child = world.entity().child_of(parent);
    
    test_assert(child.target(flecs::ChildOf) == parent);
    test_assert(child.parent() == parent);
}

void Entity_is_component_enabled(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    auto e = world.entity()
        .add<Position>();

    test_assert(e.enabled<Position>());
    test_assert(!e.enabled<Velocity>());
}

void Entity_is_enabled_component_enabled(void) {
    flecs::world world;
    
    world.component<Position>().add(flecs::CanToggle);

    auto e = world.entity()
        .add<Position>()
        .enable<Position>();

    test_assert(e.enabled<Position>());
}

void Entity_is_disabled_component_enabled(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    auto e = world.entity()
        .add<Position>()
        .disable<Position>();

    test_assert(!e.enabled<Position>());
}

void Entity_is_pair_enabled(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    struct TgtA { };
    struct TgtB { };

    auto e = world.entity()
        .add<Position, TgtA>();

    test_assert((e.enabled<Position, TgtA>()));
    test_assert((!e.enabled<Position, TgtB>()));
}

void Entity_is_enabled_pair_enabled(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    struct Tgt { };

    world.component<Position>().add(flecs::CanToggle);

    auto e = world.entity()
        .add<Position, Tgt>()
        .enable<Position, Tgt>();

    test_assert((e.enabled<Position, Tgt>()));
}

void Entity_is_disabled_pair_enabled(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    struct Tgt { };

    auto e = world.entity()
        .add<Position, Tgt>()
        .disable<Position, Tgt>();

    test_assert((!e.enabled<Position, Tgt>()));
}

void Entity_is_pair_enabled_w_ids(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    auto rel = world.entity();
    auto tgt_a = world.entity();
    auto tgt_b = world.entity();

    auto e = world.entity()
        .add(rel, tgt_a);

    test_assert((e.enabled(rel, tgt_a)));
    test_assert((!e.enabled(rel, tgt_b)));
}

void Entity_is_enabled_pair_enabled_w_ids(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::CanToggle);
    auto tgt = world.entity();

    auto e = world.entity()
        .add(rel, tgt)
        .enable(rel, tgt);

    test_assert((e.enabled(rel, tgt)));
}

void Entity_is_disabled_pair_enabled_w_ids(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::CanToggle);
    auto tgt = world.entity();

    auto e = world.entity()
        .add(rel, tgt)
        .disable(rel, tgt);

    test_assert((!e.enabled(rel, tgt)));
}

void Entity_is_pair_enabled_w_tgt_id(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    auto tgt_a = world.entity();
    auto tgt_b = world.entity();

    auto e = world.entity()
        .add<Position>(tgt_a);

    test_assert((e.enabled<Position>(tgt_a)));
    test_assert((!e.enabled<Position>(tgt_b)));
}

void Entity_is_enabled_pair_enabled_w_tgt_id(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    auto tgt = world.entity();

    auto e = world.entity()
        .add<Position>(tgt)
        .enable<Position>(tgt);

    test_assert((e.enabled<Position>(tgt)));
}

void Entity_is_disabled_pair_enabled_w_tgt_id(void) {
    flecs::world world;

    world.component<Position>().add(flecs::CanToggle);

    auto tgt = world.entity();

    auto e = world.entity()
        .add<Position>(tgt)
        .disable<Position>(tgt);

    test_assert((!e.enabled<Position>(tgt)));
}

void Entity_get_type(void) {
    flecs::world world;

    auto entity = world.entity();
    test_assert(entity);

    auto type_1 = entity.type();
    test_int(type_1.count(), 0);

    auto type_2 = entity.type();
    test_int(type_2.count(), 0);
}

void Entity_get_nonempty_type(void) {
    flecs::world world;

    auto entity = world.entity()
        .add<Position>();
    test_assert(entity);

    auto type_1 = entity.type();
    test_int(type_1.count(), 1);
    test_int(type_1.get(0), world.id<Position>());

    auto type_2 = entity.type();
    test_int(type_2.count(), 1);
    test_int(type_2.get(0), world.id<Position>());
}

void Entity_set_no_copy(void) {
    flecs::world world;

    auto e = world.entity()
        .set<Pod>({10});
    test_int(Pod::copy_invoked, 0);

    test_assert(e.has<Pod>());
    const Pod *p = e.try_get<Pod>();
    test_assert(p != NULL);
    test_int(p->value, 10);
}

void Entity_set_copy(void) {
    flecs::world world;

    Pod val(10);

    auto e = world.entity()
        .set<Pod>(val);
    test_int(Pod::copy_invoked, 1);

    test_assert(e.has<Pod>());
    const Pod *p = e.try_get<Pod>();
    test_assert(p != NULL);
    test_int(p->value, 10);
}

void Entity_set_deduced(void) {
    flecs::world world;

    auto e = world.entity()
        .set(Position{10, 20});

    test_assert(e.has<Position>());

    const Position *p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_override(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = world.entity()
        .auto_override<Position>();

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has<Position>());
    test_assert(e.owns<Position>());
}

void Entity_override_id(void) {
    flecs::world world;
    
    auto tag_a = world.entity().add(flecs::OnInstantiate, flecs::Inherit);
    auto tag_b = world.entity().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = world.entity()
        .auto_override(tag_a)
        .add(tag_b);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has(tag_a));
    test_assert(e.owns(tag_a));

    test_assert(e.has(tag_b));
    test_assert(!e.owns(tag_b));
}

void Entity_override_pair_w_tgt_id(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);
    auto tgt_a = world.entity();
    auto tgt_b = world.entity();

    auto base = world.entity()
        .auto_override<Position>(tgt_a)
        .add<Position>(tgt_b);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has<Position>(tgt_a));
    test_assert(e.owns<Position>(tgt_a));

    test_assert(e.has<Position>(tgt_b));
    test_assert(!e.owns<Position>(tgt_b));
}

void Entity_override_pair_w_rel_id(void) {
    flecs::world world;

    world.component<Position>();
    auto rel_a = world.entity().add(flecs::OnInstantiate, flecs::Inherit);
    auto rel_b = world.entity().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = world.entity()
        .auto_override_second<Position>(rel_a)
        .add_second<Position>(rel_b);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has_second<Position>(rel_a));
    test_assert(e.owns_second<Position>(rel_a));

    test_assert(e.has_second<Position>(rel_b));
    test_assert(!e.owns_second<Position>(rel_b));
}

void Entity_override_pair_w_ids(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::OnInstantiate, flecs::Inherit);
    auto tgt_a = world.entity();
    auto tgt_b = world.entity();

    auto base = world.entity()
        .auto_override(rel, tgt_a)
        .add(rel, tgt_b);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has(rel, tgt_a));
    test_assert(e.owns(rel, tgt_a));

    test_assert(e.has(rel, tgt_b));
    test_assert(!e.owns(rel, tgt_b));
}

void Entity_override_pair(void) {
    flecs::world world;

    struct TagA { };
    struct TagB { };

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = world.entity()
        .auto_override<Position, TagA>()
        .add<Position, TagB>();

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert((e.has<Position, TagA>()));
    test_assert((e.owns<Position, TagA>()));

    test_assert((e.has<Position, TagB>()));
    test_assert((!e.owns<Position, TagB>()));
}

void Entity_override_pair_second(void) {
    flecs::world world;

    flecs::entity TagA = world.entity().add(flecs::OnInstantiate, flecs::Inherit);
    flecs::entity TagB = world.entity().add(flecs::OnInstantiate, flecs::Inherit);

    world.component<Position>();

    auto base = world.entity()
        .auto_override_second<Position>(TagA)
        .add_second<Position>(TagB);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert((e.has_second<Position>(TagA)));
    test_assert((e.owns_second<Position>(TagA)));

    test_assert((e.has_second<Position>(TagB)));
    test_assert((!e.owns_second<Position>(TagB)));
}

void Entity_set_override(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = world.entity()
        .set_auto_override<Position>({10, 20});

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has<Position>());
    test_assert(e.owns<Position>());

    const Position* p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Position* p_base = base.try_get<Position>();
    test_assert(p != p_base);
    test_int(p_base->x, 10);
    test_int(p_base->y, 20);
}

void Entity_set_override_lvalue(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    Position plvalue = {10, 20};

    auto base = world.entity()
        .set_auto_override<Position>(plvalue);

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert(e.has<Position>());
    test_assert(e.owns<Position>());

    const Position* p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Position* p_base = base.try_get<Position>();
    test_assert(p != p_base);
    test_int(p_base->x, 10);
    test_int(p_base->y, 20);
}

void Entity_set_override_pair(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    struct Tgt { };

    auto base = world.entity()
        .set_auto_override<Position, Tgt>({10, 20});

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert((e.has<Position, Tgt>()));
    test_assert((e.owns<Position, Tgt>()));

    const Position* p = e.try_get<Position, Tgt>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Position* p_base = base.try_get<Position, Tgt>();
    test_assert(p != p_base);
    test_int(p_base->x, 10);
    test_int(p_base->y, 20);
}

void Entity_set_override_pair_w_tgt_id(void) {
    flecs::world world;

    world.component<Position>().add(flecs::OnInstantiate, flecs::Inherit);

    auto tgt = world.entity();

    auto base = world.entity()
        .set_auto_override<Position>(tgt, {10, 20});

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert((e.has<Position>(tgt)));
    test_assert((e.owns<Position>(tgt)));

    const Position* p = e.try_get<Position>(tgt);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Position* p_base = base.try_get<Position>(tgt);
    test_assert(p != p_base);
    test_int(p_base->x, 10);
    test_int(p_base->y, 20);
}

void Entity_set_override_pair_w_rel_tag(void) {
    flecs::world world;

    struct Tgt { };

    world.component<Tgt>().add(flecs::OnInstantiate, flecs::Inherit);

    auto base = world.entity()
        .set_auto_override<Tgt, Position>({10, 20});

    auto e = world.entity()
        .add(flecs::IsA, base);

    test_assert((e.has<Tgt, Position>()));
    test_assert((e.owns<Tgt, Position>()));

    const Position* p = e.try_get<Tgt, Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Position* p_base = base.try_get<Tgt, Position>();
    test_assert(p != p_base);
    test_int(p_base->x, 10);
    test_int(p_base->y, 20);
}

void Entity_emplace_override(void) {
    flecs::world world;

    auto e = world.entity().emplace_auto_override<NoDefaultCtor>(10);
    test_assert(e.has<NoDefaultCtor>());

    const NoDefaultCtor *ptr = e.try_get<NoDefaultCtor>();
    test_assert(ptr != nullptr);
    test_int(ptr->x_, 10);
}

void Entity_emplace_override_pair(void) {
    flecs::world world;

    auto e = world.entity().emplace_auto_override<NoDefaultCtor, Tag>(10);
    test_assert((e.has<NoDefaultCtor, Tag>()));

    const NoDefaultCtor *ptr = e.try_get<NoDefaultCtor, Tag>();
    test_assert(ptr != nullptr);
    test_int(ptr->x_, 10);
}

void Entity_implicit_name_to_char(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo");
    test_assert(entity);
    test_str(entity.name().c_str(), "Foo");

    test_str(entity.name(), "Foo");
}

void Entity_path(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    test_str(child.path().c_str(), "::parent::child");
}

void Entity_path_from(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    flecs::entity grandchild = world.entity(child,"grandchild");
    test_str(grandchild.path().c_str(), "::parent::child::grandchild");
    test_str(grandchild.path_from(parent).c_str(), "child::grandchild");
}

void Entity_path_from_type(void) {
    flecs::world world;

    flecs::entity parent = world.entity<Parent>();
    flecs::entity child = world.entity(parent,"child");
    flecs::entity grandchild = world.entity(child,"grandchild");
    test_str(grandchild.path().c_str(), "::Parent::child::grandchild");
    test_str(grandchild.path_from<Parent>().c_str(), "child::grandchild");
}

void Entity_path_custom_sep(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    test_str(child.path("_", "").c_str(), "parent_child");
}

void Entity_path_from_custom_sep(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    flecs::entity grandchild = world.entity(child,"grandchild");
    test_str(grandchild.path().c_str(), "::parent::child::grandchild");
    test_str(grandchild.path_from(parent, "_").c_str(), "child_grandchild");
}

void Entity_path_from_type_custom_sep(void) {
    flecs::world world;

    flecs::entity parent = world.entity<Parent>();
    flecs::entity child = world.entity(parent,"child");
    flecs::entity grandchild = world.entity(child,"grandchild");
    test_str(grandchild.path().c_str(), "::Parent::child::grandchild");
    test_str(grandchild.path_from<Parent>("_").c_str(), "child_grandchild");
}

void Entity_implicit_path_to_char(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo::Bar");
    test_assert(entity);
    test_str(entity.name().c_str(), "Bar");

    test_str(entity.path(), "::Foo::Bar");
}

void Entity_implicit_type_str_to_char(void) {
    flecs::world world;

    auto entity = flecs::entity(world, "Foo");
    test_assert(entity);

    test_str(entity.type().str(), "(Identifier,Name)");
}

void Entity_entity_to_entity_view(void) {
    flecs::world world;

    flecs::entity e = world.entity()
        .set<Position>({10, 20});
    test_assert(e != 0);

    flecs::entity_view ev = e;
    test_assert(ev != 0);
    test_assert(e == ev);

    const Position *p = ev.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_entity_view_to_entity_world(void) {
    flecs::world world;

    flecs::entity e = world.entity()
        .set<Position>({10, 20});
    test_assert(e != 0);

    flecs::entity_view ev = e;
    test_assert(ev != 0);
    test_assert(e == ev);

    flecs::entity ew = ev.stage(world);
    ew.set<Position>({10, 20});

    test_assert(ev.has<Position>());
    const Position *p = ev.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_entity_view_to_entity_stage(void) {
    flecs::world world;

    flecs::entity_view ev = world.entity();

    auto stage = world.get_stage(0);

    world.readonly_begin();

    flecs::entity ew = ev.stage(stage);

    ew.set<Position>({10, 20});
    test_assert(!ew.has<Position>());

    world.readonly_end();

    test_assert(ew.has<Position>());
    test_assert(ev.has<Position>());

    const Position *p = ev.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_entity_view_to_entity_default_stage(void) {
    flecs::world world;

    flecs::entity_view ev = world.entity();

    world.readonly_begin();

    flecs::entity ew = ev.stage();
    test_assert(ew.world().c_ptr() == world.get_stage(0).c_ptr());

    ew.set<Position>({10, 20});
    test_assert(!ew.has<Position>());

    world.readonly_end();

    test_assert(ew.has<Position>());
    test_assert(ev.has<Position>());

    const Position *p = ev.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_entity_to_entity_default_stage(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    world.readonly_begin();

    flecs::entity s = world.get_stage(0).entity(e).stage();
    test_assert(s.world().c_ptr() == world.get_stage(0).c_ptr());

    s.set<Position>({10, 20});
    test_assert(!e.has<Position>());

    world.readonly_end();

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_entity_to_entity_non_default_stage(void) {
    flecs::world world;

    world.set_stage_count(2);

    flecs::entity e = world.entity();

    world.readonly_begin();

    flecs::world stage_1 = world.get_stage(1);
    flecs::entity s = stage_1.entity(e).stage();
    test_assert(s.world().c_ptr() == stage_1.c_ptr());

    s.set<Position>({10, 20});
    test_assert(!e.has<Position>());

    world.readonly_end();

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_create_entity_view_from_stage(void) {
    flecs::world world;

    auto stage = world.get_stage(0);

    world.readonly_begin();

    flecs::entity_view ev = stage.entity();
    test_assert(ev != 0);

    world.readonly_end();

    // Ensure we can use created ev out of stage
    auto ew = ev.stage(world);
    ew.set<Position>({10, 20});
    test_assert(ev.has<Position>());

    const Position *p = ev.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_set_template(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .set<Template<int>>({10, 20});

    const Template<int> *ptr = e.try_get<Template<int>>();
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_get_1_component_w_callback(void) {
    flecs::world ecs;

    auto e_1 = ecs.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    auto e_2 = ecs.entity()
        .set<Position>({11, 22});

    auto e_3 = ecs.entity()
        .set<Velocity>({1, 2});

    test_bool(e_1.get([](const Position& p) {
        test_int(p.x, 10);
        test_int(p.y, 20);
    }), true);

    test_bool(e_2.get([](const Position& p) {
        test_int(p.x, 11);
        test_int(p.y, 22);
    }), true);

    test_bool(e_3.get([](const Position& p) {}), false);
}

void Entity_get_2_components_w_callback(void) {
    flecs::world ecs;

    auto e_1 = ecs.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    auto e_2 = ecs.entity()
        .set<Position>({11, 22});

    auto e_3 = ecs.entity()
        .set<Velocity>({1, 2});

    test_bool(e_1.get([](const Position& p, const Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
    }), true);

    test_bool(e_2.get([](const Position& p, const Velocity& v) {}), false);

    test_bool(e_3.get([](const Position& p, const Velocity& v) {}), false);
}

void Entity_ensure_1_component_w_callback(void) {
    flecs::world ecs;

    auto e_1 = ecs.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    auto e_2 = ecs.entity()
        .set<Position>({11, 22});

    auto e_3 = ecs.entity()
        .set<Velocity>({1, 2});

    test_bool(e_1.get([](Position& p) {
        test_int(p.x, 10);
        test_int(p.y, 20);
        p.x ++;
        p.y += 2;
    }), true);

    test_bool(e_2.get([](Position& p) {
        test_int(p.x, 11);
        test_int(p.y, 22);
        p.x ++;
        p.y += 2;
    }), true);

    const Position* 
    p = e_1.try_get<Position>();
    test_int(p->x, 11);
    test_int(p->y, 22);

    p = e_2.try_get<Position>();
    test_int(p->x, 12);
    test_int(p->y, 24);

    test_bool(e_3.get([](const Position& p) {}), false);
}

void Entity_ensure_2_components_w_callback(void) {
    flecs::world ecs;

    auto e_1 = ecs.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    auto e_2 = ecs.entity()
        .set<Position>({11, 22});

    auto e_3 = ecs.entity()
        .set<Velocity>({1, 2});

    test_bool(e_1.get([](Position& p, Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);

        p.x ++;
        p.y += 2;
        v.x += 3;
        v.y += 4;
    }), true);

    test_bool(e_2.get([](const Position& p, const Velocity& v) {}), false);

    test_bool(e_3.get([](const Position& p, const Velocity& v) {}), false);

    const Position* p = e_1.try_get<Position>();
    test_int(p->x, 11);
    test_int(p->y, 22);

    const Velocity* v = e_1.try_get<Velocity>();
    test_int(v->x, 4);
    test_int(v->y, 6);
}

void Entity_get_component_w_callback_nested(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    test_bool(e.get([&](const Position& p) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_bool(e.get([](const Velocity& v) {
            test_int(v.x, 1);
            test_int(v.y, 2);
        }), true);
    }), true);
}

void Entity_ensure_component_w_callback_nested(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .set<Position>({10, 20})
        .set<Velocity>({1, 2});

    test_bool(e.get([&](Position& p) {
        test_int(p.x, 10);
        test_int(p.y, 20);
        p.x ++;

        test_bool(e.get([](Velocity& v) {
            test_int(v.x, 1);
            test_int(v.y, 2);
            v.y ++;
        }), true);
    }), true);

    test_int(e.get<Position>().x, 11);
    test_int(e.get<Velocity>().y, 3);
}

void Entity_set_1_component_w_callback(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .insert([](Position& p){
            p.x = 10;
            p.y = 20;
        });

    test_assert(e.has<Position>());

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_set_2_components_w_callback(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .insert([](Position& p, Velocity& v){
            p = {10, 20};
            v = {1, 2};
        });

    test_assert(e.has<Position>());

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = e.try_get<Velocity>();
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_set_3_components_w_callback(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .insert([](Position& p, Velocity& v, Mass& m){
            p = {10, 20};
            v = {1, 2};
            m = {50};
        });

    test_assert(e.has<Position>());

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = e.try_get<Velocity>();
    test_assert(v != NULL);
    test_int(v->x, 1);
    test_int(v->y, 2);

    const Mass *m = e.try_get<Mass>();
    test_assert(m != NULL);
    test_int(m->value, 50);
}

void Entity_defer_set_1_component(void) {
    flecs::world ecs;

    flecs::world stage_1 = ecs.get_stage(0);

    auto e = stage_1.entity()
        .insert([](Position& p){
            p.x = 10;
            p.y = 20;
        });

    test_assert(!e.has<Position>());

    stage_1.merge();

    test_assert(e.has<Position>());

    e.get([](const Position& p) {
        test_int(p.x, 10);
        test_int(p.y, 20);
    });
}

void Entity_defer_set_2_components(void) {
    flecs::world ecs;

    flecs::world stage_1 = ecs.get_stage(0);

    auto e = stage_1.entity()
        .insert([](Position& p, Velocity& v){
            p = {10, 20};
            v = {1, 2};
        });

    test_assert(!e.has<Position>());
    test_assert(!e.has<Velocity>());

    stage_1.merge();

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());

    e.get([](const Position& p, const Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
    });    
}

void Entity_defer_set_3_components(void) {
    flecs::world ecs;

    flecs::world stage_1 = ecs.get_stage(0);

    auto e = stage_1.entity()
        .insert([](Position& p, Velocity& v, Mass& m){
            p = {10, 20};
            v = {1, 2};
            m = {50};
        });

    test_assert(!e.has<Position>());
    test_assert(!e.has<Velocity>());
    test_assert(!e.has<Mass>());

    stage_1.merge();

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());
    test_assert(e.has<Mass>());

    e.get([](const Position& p, const Velocity& v, const Mass& m) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);

        test_int(m.value, 50);
    });  
}

void Entity_set_2_w_on_set(void) {
    flecs::world ecs;

    int32_t position_set = 0;
    int32_t velocity_set = 0;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Position& p) {
            position_set ++;
            test_int(p.x, 10);
            test_int(p.y, 20);
        });

    ecs.observer<Velocity>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Velocity& v) {
            velocity_set ++;
            test_int(v.x, 1);
            test_int(v.y, 2);
        });

    auto e = ecs.entity()
        .insert([](Position& p, Velocity& v){
            p = {10, 20};
            v = {1, 2};
        });

    test_int(position_set, 1);
    test_int(velocity_set, 1);

    test_bool(e.get([](const Position& p, const Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
    }), true);
}

void Entity_defer_set_2_w_on_set(void) {
    flecs::world ecs;

    int32_t position_set = 0;
    int32_t velocity_set = 0;

    ecs.observer<Position>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Position& p) {
            position_set ++;
            test_int(p.x, 10);
            test_int(p.y, 20);
        });

    ecs.observer<Velocity>()
        .event(flecs::OnSet)
        .each([&](flecs::entity e, Velocity& v) {
            velocity_set ++;
            test_int(v.x, 1);
            test_int(v.y, 2);
        });

    flecs::world stage_1 = ecs.get_stage(0);

    auto e = stage_1.entity()
        .insert([](Position& p, Velocity& v){
            p = {10, 20};
            v = {1, 2};
        });

    test_int(position_set, 0);
    test_int(velocity_set, 0);

    stage_1.merge();

    test_int(position_set, 1);
    test_int(velocity_set, 1);

    test_bool(e.get([](const Position& p, const Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
    }), true);
}

void Entity_set_2_after_fluent(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .set<Mass>({50})
        .insert([](Position& p, Velocity& v){
            p = {10, 20};
            v = {1, 2};
        });

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());
    test_assert(e.has<Mass>());

    test_bool(e.get([](const Position& p, const Velocity& v, const Mass& m) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
        
        test_int(m.value, 50);
    }), true);
}

void Entity_set_2_before_fluent(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .insert([](Position& p, Velocity& v){
            p = {10, 20};
            v = {1, 2};
        })
        .set<Mass>({50});

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());
    test_assert(e.has<Mass>());

    test_bool(e.get([](const Position& p, const Velocity& v, const Mass& m) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
        
        test_int(m.value, 50);
    }), true);
}

void Entity_set_2_after_set_1(void) {
    flecs::world ecs;

    int called = 0;

    auto e = ecs.entity().set<Position>({5, 10});
    test_assert(e.has<Position>());

    test_bool(e.get([](const Position& p) {
        test_int(p.x, 5);
        test_int(p.y, 10);
    }), true);

    // Set both Position and Velocity
    e.insert([](Position& p, Velocity& v) {
        p = {10, 20};
        v = {1, 2};
    });

    test_bool(e.get([&](const Position& p, const Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 1);
        test_int(v.y, 2);
        
        called ++;
    }), true);

    test_int(called, 1);
}

void Entity_set_2_after_set_2(void) {
    flecs::world ecs;

    int called = 0;

    auto e = ecs.entity()
        .set<Position>({5, 10})
        .set<Velocity>({1, 2});
    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());    

    test_bool(e.get([&](const Position& p, const Velocity& v) {
        test_int(p.x, 5);
        test_int(p.y, 10);

        test_int(v.x, 1);
        test_int(v.y, 2);

        called ++;
    }), true);

    test_int(called, 1);

    // Set both Position and Velocity (doesn't add any components)
    e.insert([](Position& p, Velocity& v) {
        p = {10, 20};
        v = {3, 4};
    });

    test_bool(e.get([&](const Position& p, const Velocity& v) {
        test_int(p.x, 10);
        test_int(p.y, 20);

        test_int(v.x, 3);
        test_int(v.y, 4);

        called ++;
    }), true);  

    test_int(called, 2);
}

void Entity_with_scope(void) {
    flecs::world ecs;

    auto parent = ecs.entity("P").scope([&]{
        auto e1 = ecs.entity("C1"); e1.set<Self>({e1});
        auto e2 = ecs.entity("C2"); e2.set<Self>({e2});
        auto e3 = ecs.entity("C3"); e3.set<Self>({e3});

        // Ensure relative lookups work
        test_assert(ecs.lookup("C1") == e1);
        test_assert(ecs.lookup("C2") == e2);
        test_assert(ecs.lookup("C3") == e3);

        test_assert(ecs.lookup("::P::C1") == e1);
        test_assert(ecs.lookup("::P::C2") == e2);
        test_assert(ecs.lookup("::P::C3") == e3);        
    });

    // Ensure entities are created in correct scope
    test_assert(ecs.lookup("C1") == 0);
    test_assert(ecs.lookup("C2") == 0);
    test_assert(ecs.lookup("C3") == 0);

    test_assert(parent.lookup("C1") != 0);
    test_assert(parent.lookup("C2") != 0);
    test_assert(parent.lookup("C3") != 0);

    test_assert(ecs.lookup("P::C1") == parent.lookup("C1"));
    test_assert(ecs.lookup("P::C2") == parent.lookup("C2"));
    test_assert(ecs.lookup("P::C3") == parent.lookup("C3"));

    // Ensures that while Self is (implicitly) registered within the with, it
    // does not become a child of the parent.
    auto self = ecs.component<Self>();
    test_assert(!self.has(flecs::ChildOf, parent));

    int count = 0;
    auto q = ecs.query_builder<>()
        .with(flecs::ChildOf, parent)
        .build();

    q.each([&](flecs::entity e) {
        test_assert(e.has(flecs::ChildOf, parent));

        test_bool(e.get([&](const Self& s){
            test_assert(s.value == e);
        }), true);

        count ++;
    });

    test_int(count, 3);
}

void Entity_with_scope_nested(void) {
    flecs::world ecs;

    auto parent = ecs.entity("P").scope([&]{
        auto child = ecs.entity("C").scope([&]{
            auto gchild = ecs.entity("GC");
            test_assert(gchild == ecs.lookup("GC"));
            test_assert(gchild == ecs.lookup("::P::C::GC"));
        });

        // Ensure relative lookups work
        test_assert(ecs.lookup("C") == child);
        test_assert(ecs.lookup("::P::C") == child);
        test_assert(ecs.lookup("::P::C::GC") != 0);
    });

    test_assert(0 == ecs.lookup("C"));
    test_assert(0 == ecs.lookup("GC"));
    test_assert(0 == ecs.lookup("C::GC"));

    auto child = ecs.lookup("P::C");
    test_assert(0 != child);
    test_assert(child.has(flecs::ChildOf, parent));

    auto gchild = ecs.lookup("P::C::GC");
    test_assert(0 != gchild);
    test_assert(gchild.has(flecs::ChildOf, child));
}

void Entity_with_scope_nested_same_name_as_parent(void) {
    flecs::world ecs;

    auto parent = ecs.entity("P").scope([&]{
        auto child = ecs.entity("C").scope([&]{
            auto gchild = ecs.entity("C");
            test_assert(gchild == ecs.lookup("C"));
            test_assert(gchild == ecs.lookup("::P::C::C"));
        });

        // Ensure relative lookups work
        test_assert(ecs.lookup("C") == child);
        test_assert(ecs.lookup("::P::C") == child);
        test_assert(ecs.lookup("::P::C::C") != 0);
    });

    test_assert(0 == ecs.lookup("C"));
    test_assert(0 == ecs.lookup("C"));
    test_assert(0 == ecs.lookup("C::C"));

    auto child = ecs.lookup("P::C");
    test_assert(0 != child);
    test_assert(child.has(flecs::ChildOf, parent));

    auto gchild = ecs.lookup("P::C::C");
    test_assert(0 != gchild);
    test_assert(gchild.has(flecs::ChildOf, child));
}

void Entity_no_recursive_lookup(void) {
    flecs::world ecs;

    auto p = ecs.entity("P");
    auto c = ecs.entity("C").child_of(p);
    auto gc = ecs.entity("GC").child_of(c);

    test_assert(c.lookup("GC") == gc);
    test_assert(c.lookup("C") == 0);
    test_assert(c.lookup("P") == 0);
}

void Entity_defer_new_w_name(void) {
    flecs::world ecs;

    flecs::entity e;

    flecs::world stage_1 = ecs.get_stage(0);
    e = stage_1.entity("Foo");
    test_assert(e != 0);
    stage_1.merge();

    test_assert(e.has<flecs::Identifier>(flecs::Name));
    test_str(e.name(), "Foo");
}

void Entity_defer_new_w_nested_name(void) {
    flecs::world ecs;

    flecs::entity e;

    flecs::world stage_1 = ecs.get_stage(0);
    e = stage_1.entity("Foo::Bar");
    test_assert(e != 0);
    stage_1.merge();

    test_assert(e.has<flecs::Identifier>(flecs::Name));
    test_str(e.name(), "Bar");
    test_str(e.path(), "::Foo::Bar");
}


void Entity_defer_new_w_scope_name(void) {
    flecs::world ecs;

    flecs::entity e, parent = ecs.entity("Parent");

    flecs::world stage_1 = ecs.get_stage(0);
    parent.scope([&]{
        e = stage_1.entity("Foo");
        test_assert(e != 0);
    });
    stage_1.merge();

    test_assert(e.has<flecs::Identifier>(flecs::Name));
    test_str(e.name(), "Foo");
    test_str(e.path(), "::Parent::Foo");
}

void Entity_defer_new_w_scope_nested_name(void) {
    flecs::world ecs;

    flecs::entity e, parent = ecs.entity("Parent");

    flecs::world stage_1 = ecs.get_stage(0);
    parent.scope([&]{
        e = stage_1.entity("Foo::Bar");
        test_assert(e != 0);
    });
    stage_1.merge();

    test_assert(e.has<flecs::Identifier>(flecs::Name));
    test_str(e.name(), "Bar");
    test_str(e.path(), "::Parent::Foo::Bar");
}

void Entity_defer_new_w_deferred_scope_nested_name(void) {
    flecs::world ecs;

    flecs::entity e, parent;

    flecs::world stage_1 = ecs.get_stage(0);
    parent = stage_1.entity("Parent").scope([&]{
        e = stage_1.entity("Foo::Bar");
        test_assert(e != 0);
    });
    stage_1.merge();

    test_assert(parent.has<flecs::Identifier>(flecs::Name));
    test_str(parent.name(), "Parent");
    test_str(parent.path(), "::Parent");

    test_assert(e.has<flecs::Identifier>(flecs::Name));
    test_str(e.name(), "Bar");
    test_str(e.path(), "::Parent::Foo::Bar");
}

void Entity_defer_new_w_scope(void) {
    flecs::world ecs;

    flecs::entity e, parent = ecs.entity();

    flecs::world stage_1 = ecs.get_stage(0);
    parent.scope([&]{
        e = stage_1.entity();
        test_assert(e != 0);
    });
    stage_1.merge();

    test_assert(e.has(flecs::ChildOf, parent));
}

void Entity_defer_suspend_resume(void) {
    flecs::world ecs;

    struct TagA { };
    struct TagB { };

    flecs::entity e = ecs.entity();

    flecs::world stage_1 = ecs.get_stage(0);
    e.stage(stage_1).add<TagA>();
    test_assert(!e.has<TagA>());

    e.add<TagB>();
    test_assert(!e.has<TagA>());
    test_assert(e.has<TagB>());

    test_assert(!e.has<TagA>());
    test_assert(e.has<TagB>());
    stage_1.merge();

    test_assert(e.has<TagA>());
    test_assert(e.has<TagB>());
}

void Entity_defer_ensure(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    {
        flecs::world stage_1 = world.get_stage(0);
        Position& p = e.stage(stage_1).ensure<Position>();
        p.x = 10;
        p.y = 20;
        stage_1.merge();
    }

    Position* p = e.try_get_mut<Position>();
    test_assert(p != nullptr);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_scope_after_builder_method(void) {
    flecs::world ecs;

    ecs.entity("P")
        .set<Position>({10, 20})
        .scope([&]{
            ecs.entity("C");
        });

    auto C = ecs.lookup("P::C");
    test_assert(C != 0);
}

void Entity_scope_before_builder_method(void) {
    flecs::world ecs;

    ecs.entity("P")
        .scope([&]{
            ecs.entity("C");
        })
        .set<Position>({10, 20});

    auto C = ecs.lookup("P::C");
    test_assert(C != 0);
}

void Entity_emplace(void) {
    flecs::world ecs;

    auto e = ecs.entity()
        .emplace<Position>(10.0f, 20.0f);

    test_assert(e.has<Position>());

    const Position *p = e.try_get<Position>();
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
}

void Entity_entity_id_str(void) {
    flecs::world ecs;

    flecs::id id = ecs.entity("Foo");

    test_str("Foo", id.str());
}

void Entity_pair_id_str(void) {
    flecs::world ecs;

    flecs::id id = ecs.pair( ecs.entity("Rel"), ecs.entity("Obj") );

    test_str("(Rel,Obj)", id.str());
}

void Entity_role_id_str(void) {
    flecs::world ecs;

    flecs::id id = flecs::id(ecs, ECS_AUTO_OVERRIDE | ecs.entity("Foo"));

    test_str("AUTO_OVERRIDE|Foo", id.str());
}

void Entity_id_str_from_entity_view(void) {
    flecs::world ecs;

    flecs::entity_view id = ecs.entity("Foo");

    test_str("Foo", id.str());
}

void Entity_id_str_from_entity(void) {
    flecs::world ecs;

    flecs::entity id = ecs.entity("Foo");

    test_str("Foo", id.str());
}

void Entity_null_entity(void) {
    flecs::entity e = flecs::entity::null();
    test_assert(e.id() == 0);
}

void Entity_null_entity_w_world(void) {
    flecs::world ecs;

    flecs::entity e = flecs::entity::null(ecs);
    test_assert(e.id() == 0);
    test_assert(e.world().c_ptr() == ecs.c_ptr());
}

void Entity_null_entity_w_0(void) {
    flecs::entity e = flecs::entity(static_cast<flecs::id_t>(0));
    test_assert(e.id() == 0);
    test_assert(e.world().c_ptr() == nullptr);
}

void Entity_null_entity_w_world_w_0(void) {
    flecs::world ecs;

    flecs::entity_t id = 0;
    flecs::entity e = flecs::entity(ecs, id);
    test_assert(e.id() == 0);
    test_assert(e.world().c_ptr() == ecs.c_ptr());
}

void Entity_entity_view_null_entity(void) {
    flecs::entity_view e = flecs::entity::null();
    test_assert(e.id() == 0);
}

void Entity_entity_view_null_entity_w_world(void) {
    flecs::world ecs;

    flecs::entity_view e = flecs::entity::null(ecs);
    test_assert(e.id() == 0);
    test_assert(e.world().c_ptr() == ecs.c_ptr());
}

void Entity_entity_view_null_entity_w_0(void) {
    flecs::entity_view e = flecs::entity(static_cast<flecs::id_t>(0));
    test_assert(e.id() == 0);
    test_assert(e.world().c_ptr() == nullptr);
}

void Entity_entity_view_null_entity_w_world_w_0(void) {
    flecs::world ecs;

    flecs::entity_view e = flecs::entity_view(ecs, static_cast<flecs::entity_t>(0));
    test_assert(e.id() == 0);
    test_assert(e.world().c_ptr() == ecs.c_ptr());
}

void Entity_is_wildcard(void) {
    flecs::world ecs;

    auto e1 = ecs.entity();
    auto e2 = ecs.entity();

    auto p0 = e1;
    auto p1 = ecs.pair(e1, e2);
    auto p2 = ecs.pair(e1, flecs::Wildcard);
    auto p3 = ecs.pair(flecs::Wildcard, e2);
    auto p4 = ecs.pair(flecs::Wildcard, flecs::Wildcard);

    test_bool(e1.is_wildcard(), false);
    test_bool(e2.is_wildcard(), false);
    test_bool(p0.is_wildcard(), false);
    test_bool(p1.is_wildcard(), false);
    test_bool(p2.is_wildcard(), true);
    test_bool(p3.is_wildcard(), true);
    test_bool(p4.is_wildcard(), true);   
}

void Entity_has_id_t(void) {
    flecs::world ecs;

    flecs::id_t id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id_t id_2 = ecs.entity();
    test_assert(id_2 != 0);    

    auto e = ecs.entity()
        .add(id_1);

    test_assert(e != 0);
    test_bool(e.has(id_1), true);
    test_bool(e.has(id_2), false);
}

void Entity_has_pair_id_t(void) {
    flecs::world ecs;

    flecs::id_t id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id_t id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id_t id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add(id_1, id_2);

    test_assert(e != 0);
    test_bool(e.has(id_1, id_2), true);
    test_bool(e.has(id_1, id_3), false);
}

void Entity_has_pair_id_t_w_type(void) {
    flecs::world ecs;

    struct Rel { };

    flecs::id_t id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id_t id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add<Rel>(id_2);

    test_assert(e != 0);
    test_bool(e.has<Rel>(id_2), true);
    test_bool(e.has<Rel>(id_3), false);
}

void Entity_has_id(void) {
    flecs::world ecs;

    flecs::id id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id id_2 = ecs.entity();
    test_assert(id_2 != 0);    

    auto e = ecs.entity()
        .add(id_1);

    test_assert(e != 0);
    test_bool(e.has(id_1), true);
    test_bool(e.has(id_2), false);
}

void Entity_has_pair_id(void) {
    flecs::world ecs;

    flecs::id id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add(id_1, id_2);

    test_assert(e != 0);
    test_bool(e.has(id_1, id_2), true);
    test_bool(e.has(id_1, id_3), false);
}

void Entity_has_pair_id_w_type(void) {
    flecs::world ecs;

    struct Rel { };

    flecs::id id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add<Rel>(id_2);

    test_assert(e != 0);
    test_bool(e.has<Rel>(id_2), true);
    test_bool(e.has<Rel>(id_3), false);
}

void Entity_has_wildcard_id(void) {
    flecs::world ecs;

    flecs::id id = ecs.entity();
    test_assert(id != 0);

    auto e1 = ecs.entity().add(id);
    auto e2 = ecs.entity();

    test_assert(e1 != 0);
    test_assert(e2 != 0);

    test_bool(e1.has(flecs::Wildcard), true);
    test_bool(e2.has(flecs::Wildcard), false);
}

void Entity_has_wildcard_pair_id(void) {
    flecs::world ecs;

    flecs::id rel = ecs.entity();
    test_assert(rel != 0);

    flecs::id obj = ecs.entity();
    test_assert(obj != 0);

    flecs::id obj_2 = ecs.entity();
    test_assert(obj_2 != 0);

    flecs::id w1 = ecs.id(rel, flecs::Wildcard);
    flecs::id w2 = ecs.id(flecs::Wildcard, obj);

    auto e1 = ecs.entity().add(rel, obj);
    auto e2 = ecs.entity().add(rel, obj_2);

    test_assert(e1 != 0);
    test_assert(e2 != 0);

    test_bool(e1.has(w1), true);
    test_bool(e1.has(w2), true);

    test_bool(e2.has(w1), true);
    test_bool(e2.has(w2), false);
}

void Entity_owns_id_t(void) {
    flecs::world ecs;

    flecs::id_t id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id_t id_2 = ecs.entity();
    test_assert(id_2 != 0);    

    auto e = ecs.entity()
        .add(id_1);

    test_assert(e != 0);
    test_bool(e.owns(id_1), true);
    test_bool(e.owns(id_2), false);
}

void Entity_owns_pair_id_t(void) {
    flecs::world ecs;

    flecs::id_t id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id_t id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id_t id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add(id_1, id_2);

    test_assert(e != 0);
    test_bool(e.owns(id_1, id_2), true);
    test_bool(e.owns(id_1, id_3), false);
}

void Entity_owns_pair_id_t_w_type(void) {
    flecs::world ecs;

    struct Rel { };

    flecs::id_t id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id_t id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add<Rel>(id_2);

    test_assert(e != 0);
    test_bool(e.owns<Rel>(id_2), true);
    test_bool(e.owns<Rel>(id_3), false);
}

void Entity_owns_id(void) {
    flecs::world ecs;

    flecs::id id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id id_2 = ecs.entity();
    test_assert(id_2 != 0);    

    auto e = ecs.entity()
        .add(id_1);

    test_assert(e != 0);
    test_bool(e.owns(id_1), true);
    test_bool(e.owns(id_2), false);
}

void Entity_owns_pair_id(void) {
    flecs::world ecs;

    flecs::id id_1 = ecs.entity();
    test_assert(id_1 != 0);

    flecs::id id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add(id_1, id_2);

    test_assert(e != 0);
    test_bool(e.owns(id_1, id_2), true);
    test_bool(e.owns(id_1, id_3), false);
}

void Entity_owns_wildcard_id(void) {
    flecs::world ecs;

    flecs::id id = ecs.entity();
    test_assert(id != 0);

    auto e1 = ecs.entity().add(id);
    auto e2 = ecs.entity();

    test_assert(e1 != 0);
    test_assert(e2 != 0);

    test_bool(e1.owns(flecs::Wildcard), true);
    test_bool(e2.owns(flecs::Wildcard), false);
}

void Entity_owns_wildcard_pair(void) {
    flecs::world ecs;

    flecs::id rel = ecs.entity();
    test_assert(rel != 0);

    flecs::id obj = ecs.entity();
    test_assert(obj != 0);

    flecs::id obj_2 = ecs.entity();
    test_assert(obj_2 != 0);

    flecs::id w1 = ecs.id(rel, flecs::Wildcard);
    flecs::id w2 = ecs.id(flecs::Wildcard, obj);

    auto e1 = ecs.entity().add(rel, obj);
    auto e2 = ecs.entity().add(rel, obj_2);

    test_assert(e1 != 0);
    test_assert(e2 != 0);

    test_bool(e1.owns(w1), true);
    test_bool(e1.owns(w2), true);

    test_bool(e2.owns(w1), true);
    test_bool(e2.owns(w2), false);
}

void Entity_owns_pair_id_w_type(void) {
    flecs::world ecs;

    struct Rel { };

    flecs::id id_2 = ecs.entity();
    test_assert(id_2 != 0);  

    flecs::id id_3 = ecs.entity();
    test_assert(id_3 != 0);

    auto e = ecs.entity()
        .add<Rel>(id_2);

    test_assert(e != 0);
    test_bool(e.owns<Rel>(id_2), true);
    test_bool(e.owns<Rel>(id_3), false);
}

void Entity_id_from_world(void) {
    flecs::world ecs;

    auto e = ecs.entity();
    test_assert(e != 0);

    flecs::id id_1 = ecs.id(e);
    test_assert(id_1 != 0);
    test_assert(id_1 == e);
    test_assert(id_1.world() == ecs);
    test_bool(id_1.is_pair(), false);
    test_bool(id_1.is_wildcard(), false);

    flecs::id id_2 = ecs.id(flecs::Wildcard);
    test_assert(id_2 != 0);
    test_assert(id_2 == flecs::Wildcard);
    test_assert(id_2.world() == ecs);
    test_bool(id_2.is_pair(), false);
    test_bool(id_2.is_wildcard(), true);
}

void Entity_id_pair_from_world(void) {
    flecs::world ecs;

    auto rel = ecs.entity();
    test_assert(rel != 0);

    auto obj = ecs.entity();
    test_assert(obj != 0);    

    flecs::id id_1 = ecs.id(rel, obj);
    test_assert(id_1 != 0);
    test_assert(id_1.first() == rel);
    test_assert(id_1.second() == obj);
    test_assert(id_1.world() == ecs);
    test_bool(id_1.is_pair(), true);
    test_bool(id_1.is_wildcard(), false);

    flecs::id id_2 = ecs.id(rel, flecs::Wildcard);
    test_assert(id_2 != 0);
    test_assert(id_2.first() == rel);
    test_assert(id_2.second() == flecs::Wildcard);
    test_assert(id_2.world() == ecs);
    test_bool(id_2.is_pair(), true);
    test_bool(id_2.is_wildcard(), true);
}

void Entity_id_value_pair_is_pair(void) {
    flecs::world ecs;

    flecs::id_t val = 10376293567231426561ULL;
    flecs::id id(ecs, val);
    test_bool(ecs_id_is_pair(val), true);
    test_bool(id.is_pair(), ecs_id_is_pair(val));
    test_bool(id.is_entity(), false);
    test_bool(id.is_wildcard(), false);
}

void Entity_id_value_pair_is_pair_no_world(void) {
    flecs::id_t val = 10376293567231426561ULL;
    flecs::id id(val);
    test_bool(ecs_id_is_pair(val), true);
    test_bool(id.is_pair(), ecs_id_is_pair(val));
    test_bool(id.is_entity(), false);
    test_assert(id.first() == 6);
    test_assert(id.second() == 1);
}

void Entity_id_value_pair_from_world(void) {
    flecs::world ecs;

    auto rel = ecs.entity();
    test_assert(rel != 0);

    flecs::id id_1 = ecs.id(ecs_value_pair(rel, 10));
    test_assert(id_1 != 0);
    test_assert(id_1.world() == ecs);
    test_bool(id_1.is_pair(), true);
    test_bool(id_1.is_pair(), ecs_id_is_pair(id_1));
    test_bool(id_1.is_wildcard(), false);
    test_bool(id_1.has_relation(rel), true);
    test_assert(id_1.first() == rel);
    test_assert(id_1.second() == 10);

    flecs::id id_2 = ecs.id(ecs_value_pair(flecs::Wildcard, 10));
    test_bool(id_2.is_pair(), true);
    test_bool(id_2.is_wildcard(), true);
    test_assert(id_2.first() == flecs::Wildcard);
    test_assert(id_2.second() == 10);
}

void Entity_id_default_from_world(void) {
    flecs::world ecs;

    flecs::id id_default = ecs.id();
    test_assert(id_default == 0);
}

void Entity_is_a(void) {
    flecs::world world;

    auto base = world.entity();

    auto e = world.entity().is_a(base);

    test_assert(e.has(flecs::IsA, base));
}

void Entity_is_a_w_type(void) {
    flecs::world world;

    struct Prefab { };

    auto base = world.entity<Prefab>();

    auto e = world.entity().is_a<Prefab>();

    test_assert(e.has(flecs::IsA, base));
    test_assert(e.has_second<Prefab>(flecs::IsA));
}

void Entity_child_of(void) {
    flecs::world world;

    auto base = world.entity();

    auto e = world.entity().child_of(base);

    test_assert(e.has(flecs::ChildOf, base));
}

void Entity_child_of_w_type(void) {
    flecs::world world;

    struct Parent { };

    auto base = world.entity<Parent>();

    auto e = world.entity().child_of<Parent>();

    test_assert(e.has(flecs::ChildOf, base));
    test_assert(e.has_second<Parent>(flecs::ChildOf));
}


void Entity_child(void) {
    flecs::world world;

    auto base = world.entity();

    auto e = world.entity(base, nullptr);

    test_assert(e.has(flecs::ChildOf, base));
}

void Entity_child_custom_rel(void) {
    flecs::world world;

    auto r = world.entity();

    auto base = world.entity();

    auto e = world.entity().add(r, base);

    test_assert(e.has(r, base));
}

void Entity_child_custom_type(void) {
    flecs::world world;

    struct R { };

    auto base = world.entity();

    auto e = world.entity().add<R>(base);

    test_assert(e.has<R>(base));
}

void Entity_id_get_entity(void) {
    flecs::world world;

    auto e = world.entity();

    auto id = world.id(e);

    test_assert(id.entity() == e);
}

void Entity_id_get_invalid_entity(void) {
    install_test_abort();
    
    flecs::world world;

    auto r = world.entity();
    auto o = world.entity();

    auto id = world.id(r, o);

    test_expect_abort();
    
    id.entity();
}

void Entity_each_in_stage(void) {
    flecs::world world;

    struct Rel { };
    struct Obj { };

    auto e = world.entity().add<Rel, Obj>();
    test_assert((e.has<Rel, Obj>()));

    world.readonly_begin();

    auto s = world.get_stage(0);
    auto em = e.stage(s);
    test_assert((em.has<Rel, Obj>()));

    int count = 0;

    em.each<Rel>([&](flecs::entity obj) {
        count ++;
        test_assert(obj == world.id<Obj>());
    });

    test_int(count, 1);

    world.readonly_end();
}

struct EachDontFragment {
    static constexpr bool dont_fragment = true;
    float x, y;
};

struct OtherDontFragment {
    static constexpr bool dont_fragment = true;
    float x, y;
};

void Entity_each_w_dont_fragment_component(void) {
    flecs::world world;

    auto tag = world.entity();

    auto e = world.entity()
        .add(tag)
        .set<EachDontFragment>({10, 20});

    /* DontFragment component on another entity should not be matched. */
    world.entity().set<OtherDontFragment>({1, 2});

    int32_t count = 0;
    bool tag_found = false, df_found = false;

    e.each([&](flecs::id id) {
        test_assert(id != world.id<OtherDontFragment>());
        if (id == tag) {
            tag_found = true;
        } else if (id == world.id<EachDontFragment>()) {
            df_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tag_found, true);
    test_bool(df_found, true);
}

void Entity_each_w_dont_fragment_tag(void) {
    flecs::world world;

    auto df_tag = world.entity().add(flecs::DontFragment);
    auto df_tag_other = world.entity().add(flecs::DontFragment);
    auto tag = world.entity();

    auto e = world.entity()
        .add(tag)
        .add(df_tag);

    /* DontFragment tag on another entity should not be matched. */
    world.entity().add(df_tag_other);

    int32_t count = 0;
    bool tag_found = false, df_found = false;

    e.each([&](flecs::id id) {
        test_assert(id != df_tag_other);
        if (id == tag) {
            tag_found = true;
        } else if (id == df_tag) {
            df_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tag_found, true);
    test_bool(df_found, true);
}

void Entity_each_w_dont_fragment_pair(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto tgt = world.entity();
    auto tgt_other = world.entity();
    auto tag = world.entity();

    auto e = world.entity()
        .add(tag)
        .add(rel, tgt);

    /* Pair with same relationship on another entity should not be matched. */
    world.entity().add(rel, tgt_other);

    int32_t count = 0;
    bool tag_found = false, pair_found = false;

    e.each([&](flecs::id id) {
        test_assert(id != world.pair(rel, tgt_other));
        if (id == tag) {
            tag_found = true;
        } else if (id == world.pair(rel, tgt)) {
            pair_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tag_found, true);
    test_bool(pair_found, true);
}

void Entity_each_w_only_dont_fragment(void) {
    flecs::world world;

    auto e = world.entity()
        .set<EachDontFragment>({10, 20});

    /* DontFragment component on another entity should not be matched. */
    world.entity().set<OtherDontFragment>({1, 2});

    int32_t count = 0;

    e.each([&](flecs::id id) {
        test_assert(id == world.id<EachDontFragment>());
        count ++;
    });

    test_int(count, 1);
}

void Entity_each_w_only_dont_fragment_tag(void) {
    flecs::world world;

    auto df_tag = world.entity().add(flecs::DontFragment);
    auto df_tag_other = world.entity().add(flecs::DontFragment);

    auto e = world.entity()
        .add(df_tag);

    /* DontFragment tag on another entity should not be matched. */
    world.entity().add(df_tag_other);

    int32_t count = 0;

    e.each([&](flecs::id id) {
        test_assert(id == df_tag);
        count ++;
    });

    test_int(count, 1);
}

void Entity_each_w_only_dont_fragment_pair(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto tgt = world.entity();
    auto tgt_other = world.entity();

    auto e = world.entity()
        .add(rel, tgt);

    /* Pair with same relationship on another entity should not be matched. */
    world.entity().add(rel, tgt_other);

    int32_t count = 0;

    e.each([&](flecs::id id) {
        test_assert(id == world.pair(rel, tgt));
        count ++;
    });

    test_int(count, 1);
}

void Entity_each_pair_w_dont_fragment(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();
    auto tgt_other = world.entity();

    auto e = world.entity()
        .add(rel, tgt_1)
        .add(rel, tgt_2);

    /* Pair with same relationship on another entity should not be matched. */
    world.entity().add(rel, tgt_other);

    int32_t count = 0;
    bool tgt_1_found = false, tgt_2_found = false;

    e.each(rel, flecs::Wildcard, [&](flecs::id id) {
        test_assert(id.first() == rel);
        test_assert(id.second() != tgt_other);
        if (id.second() == tgt_1) {
            tgt_1_found = true;
        } else if (id.second() == tgt_2) {
            tgt_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tgt_1_found, true);
    test_bool(tgt_2_found, true);
}

void Entity_each_rel_w_dont_fragment(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();
    auto tgt_other = world.entity();

    auto e = world.entity()
        .add(rel, tgt_1)
        .add(rel, tgt_2);

    /* Pair with same relationship on another entity should not be matched. */
    world.entity().add(rel, tgt_other);

    int32_t count = 0;
    bool tgt_1_found = false, tgt_2_found = false;

    e.each(rel, [&](flecs::entity tgt) {
        test_assert(tgt != tgt_other);
        if (tgt == tgt_1) {
            tgt_1_found = true;
        } else if (tgt == tgt_2) {
            tgt_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tgt_1_found, true);
    test_bool(tgt_2_found, true);
}

void Entity_each_pair_w_dont_fragment_mixed(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto frag_rel = world.entity();
    auto tag = world.entity();
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();
    auto tgt_other = world.entity();

    auto e = world.entity()
        .add(tag)
        .add(frag_rel, tgt_1)
        .add(rel, tgt_1)
        .add(rel, tgt_2);

    /* Pair with same relationship on another entity should not be matched. */
    world.entity().add(rel, tgt_other);

    int32_t count = 0;
    bool tgt_1_found = false, tgt_2_found = false;

    e.each(rel, flecs::Wildcard, [&](flecs::id id) {
        test_assert(id.first() == rel);
        test_assert(id.second() != tgt_other);
        if (id.second() == tgt_1) {
            tgt_1_found = true;
        } else if (id.second() == tgt_2) {
            tgt_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tgt_1_found, true);
    test_bool(tgt_2_found, true);

    /* Fragmenting pairs should still be matched when the entity also has
     * DontFragment pairs. */
    count = 0;

    e.each(frag_rel, flecs::Wildcard, [&](flecs::id id) {
        test_assert(id.first() == frag_rel);
        test_assert(id.second() == tgt_1);
        count ++;
    });

    test_int(count, 1);
}

void Entity_each_rel_w_dont_fragment_mixed(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto frag_rel = world.entity();
    auto tag = world.entity();
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();
    auto tgt_other = world.entity();

    auto e = world.entity()
        .add(tag)
        .add(frag_rel, tgt_1)
        .add(rel, tgt_1)
        .add(rel, tgt_2);

    /* Pair with same relationship on another entity should not be matched. */
    world.entity().add(rel, tgt_other);

    int32_t count = 0;
    bool tgt_1_found = false, tgt_2_found = false;

    e.each(rel, [&](flecs::entity tgt) {
        test_assert(tgt != tgt_other);
        if (tgt == tgt_1) {
            tgt_1_found = true;
        } else if (tgt == tgt_2) {
            tgt_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tgt_1_found, true);
    test_bool(tgt_2_found, true);

    /* Fragmenting pairs should still be matched when the entity also has
     * DontFragment pairs. */
    count = 0;

    e.each(frag_rel, [&](flecs::entity tgt) {
        test_assert(tgt == tgt_1);
        count ++;
    });

    test_int(count, 1);
}

void Entity_each_rel_w_dont_fragment_exclusive(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment).add(flecs::Exclusive);
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();

    auto e = world.entity().add(rel, tgt_1);
    world.entity().add(rel, tgt_2);

    int32_t count = 0;
    e.each(rel, [&](flecs::entity tgt) {
        test_assert(tgt == tgt_1);
        count ++;
    });
    test_int(count, 1);

    e.add(rel, tgt_2);

    count = 0;
    e.each(rel, [&](flecs::entity tgt) {
        test_assert(tgt == tgt_2);
        count ++;
    });
    test_int(count, 1);

    e.remove(rel, tgt_2);

    count = 0;
    e.each(rel, [&](flecs::entity) {
        count ++;
    });
    test_int(count, 0);
}

void Entity_each_rel_w_dont_fragment_many_records(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto other_rel = world.entity().add(flecs::DontFragment);
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();

    auto e = world.entity()
        .add(rel, tgt_1)
        .add(rel, tgt_2)
        .add(other_rel, tgt_1);

    for (int i = 0; i < 100; i ++) {
        auto tgt = world.entity();
        world.entity().add(rel, tgt).add(other_rel, tgt);
        e.add(other_rel, tgt);
    }

    int32_t count = 0;
    bool tgt_1_found = false, tgt_2_found = false;

    e.each(rel, [&](flecs::entity tgt) {
        if (tgt == tgt_1) {
            tgt_1_found = true;
        } else if (tgt == tgt_2) {
            tgt_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tgt_1_found, true);
    test_bool(tgt_2_found, true);

    count = 0;
    e.each(other_rel, [&](flecs::entity tgt) {
        test_assert(tgt != tgt_2);
        count ++;
    });

    test_int(count, 101);
}

void Entity_each_pair_w_dont_fragment_concrete(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();
    auto tgt_3 = world.entity();

    auto e = world.entity()
        .add(rel, tgt_1)
        .add(rel, tgt_2);
    world.entity().add(rel, tgt_3);

    int32_t count = 0;
    e.each(rel, tgt_1, [&](flecs::id id) {
        test_assert(id == world.pair(rel, tgt_1));
        count ++;
    });
    test_int(count, 1);

    count = 0;
    e.each(rel, tgt_2, [&](flecs::id id) {
        test_assert(id == world.pair(rel, tgt_2));
        count ++;
    });
    test_int(count, 1);

    count = 0;
    e.each(rel, tgt_3, [&](flecs::id) {
        count ++;
    });
    test_int(count, 0);

    e.remove(rel, tgt_1);

    count = 0;
    e.each(rel, tgt_1, [&](flecs::id) {
        count ++;
    });
    test_int(count, 0);
}

void Entity_each_rel_w_dont_fragment_target(void) {
    flecs::world world;

    world.component<Position>().add(flecs::DontFragment);

    auto rel = world.entity();
    auto tgt = world.entity();

    auto e = world.entity()
        .set_second<Position>(rel, {10, 20})
        .add(rel, tgt);

    test_assert(e.has_second<Position>(rel));

    bool pos_found = false, tgt_found = false;
    e.each(rel, [&](flecs::entity t) {
        if (t == world.id<Position>()) {
            pos_found = true;
        } else if (t == tgt) {
            tgt_found = true;
        } else {
            test_assert(false);
        }
    });

    test_bool(pos_found, true);
    test_bool(tgt_found, true);

    pos_found = false;
    e.each(rel, world.id<Position>(), [&](flecs::id id) {
        test_assert(id == world.pair(rel, world.id<Position>()));
        pos_found = true;
    });
    test_bool(pos_found, true);
}

void Entity_each_rel_w_dont_fragment_target_no_duplicates(void) {
    flecs::world world;

    world.component<Position>().add(flecs::DontFragment);

    auto rel = world.entity();
    auto tgt = world.entity();

    auto e = world.entity()
        .set_second<Position>(rel, {10, 20})
        .add(rel, tgt);

    int32_t count = 0;
    e.each(rel, [&](flecs::entity) {
        count ++;
    });
    test_int(count, 2);

    count = 0;
    e.each(rel, world.id<Position>(), [&](flecs::id) {
        count ++;
    });
    test_int(count, 1);
}

void Entity_each_rel_w_dont_fragment_after_remove(void) {
    flecs::world world;

    auto rel = world.entity().add(flecs::DontFragment);
    auto tgt_1 = world.entity();
    auto tgt_2 = world.entity();
    auto tgt_3 = world.entity();

    auto e = world.entity()
        .add(rel, tgt_1)
        .add(rel, tgt_2)
        .add(rel, tgt_3);

    e.remove(rel, tgt_2);

    int32_t count = 0;
    bool tgt_1_found = false, tgt_3_found = false;
    e.each(rel, [&](flecs::entity tgt) {
        test_assert(tgt != tgt_2);
        if (tgt == tgt_1) {
            tgt_1_found = true;
        } else if (tgt == tgt_3) {
            tgt_3_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_bool(tgt_1_found, true);
    test_bool(tgt_3_found, true);

    e.remove(rel, tgt_1);
    e.remove(rel, tgt_3);

    count = 0;
    e.each(rel, [&](flecs::entity) {
        count ++;
    });
    test_int(count, 0);
}

void Entity_each_rel_w_dont_fragment_deleted_rel(void) {
    flecs::world world;

    world.component<Position>().add(flecs::DontFragment);

    auto e = world.entity().set<Position>({10, 20});

    auto rel = world.entity();
    rel.destruct();

    int32_t count = 0;
    e.each(rel, [&](flecs::entity) {
        count ++;
    });
    test_int(count, 0);
}

void Entity_each_w_dont_fragment_target_no_duplicates(void) {
    flecs::world world;

    world.component<Position>().add(flecs::DontFragment);

    auto rel = world.entity();

    auto e = world.entity()
        .set_second<Position>(rel, {10, 20});

    int32_t count = 0;
    e.each([&](flecs::id id) {
        if (id == world.pair(rel, world.id<Position>())) {
            count ++;
        }
    });
    test_int(count, 1);
}

void Entity_each_wildcard_rel_w_dont_fragment_target_no_duplicates(void) {
    flecs::world world;

    world.component<Position>().add(flecs::DontFragment);

    auto rel = world.entity();

    auto e = world.entity()
        .set_second<Position>(rel, {10, 20});

    int32_t count = 0;
    e.each(flecs::Wildcard, world.id<Position>(), [&](flecs::id id) {
        test_assert(id == world.pair(rel, world.id<Position>()));
        count ++;
    });
    test_int(count, 1);
}

void Entity_each_dont_fragment_rel_w_component_target(void) {
    flecs::world world;

    world.component<Velocity>();

    auto rel = world.entity().add(flecs::DontFragment);

    auto e = world.entity()
        .set_second<Velocity>(rel, {1, 2});

    test_assert(e.has(rel, world.id<Velocity>()));

    int32_t count = 0;
    e.each(rel, world.id<Velocity>(), [&](flecs::id id) {
        test_assert(id == world.pair(rel, world.id<Velocity>()));
        count ++;
    });
    test_int(count, 1);
}

void Entity_iter_recycled_parent(void) {
    flecs::world ecs;
    
    auto e = ecs.entity();
    e.destruct();

    auto e2 = ecs.entity();
    test_assert(e != e2);
    test_assert((uint32_t)e.id() == (uint32_t)e2.id());

    auto e_child = ecs.entity().child_of(e2);
    int32_t count = 0;

    e2.children([&](flecs::entity child){
        count ++;
        test_assert(child == e_child);
    });

    test_int(count, 1);
}

void Entity_get_lambda_from_stage(void) {
    flecs::world ecs;

    auto e = ecs.entity().set<Position>({10, 20});

    ecs.readonly_begin();

    flecs::world stage = ecs.get_stage(0);

    bool invoked = false;
    e.stage(stage).get([&](const Position& p) {
        invoked = true;
        test_int(p.x, 10);
        test_int(p.y, 20);
    });
    test_bool(invoked, true);
    
    ecs.readonly_end();
}

void Entity_default_ctor(void) {
    flecs::world ecs;

    flecs::entity e1;
    flecs::entity e2 = {};

    flecs::entity_view e3;
    flecs::entity_view e4 = {};

    flecs::id id1;
    flecs::id id2 = {};

    e1 = ecs.entity();
    e2 = ecs.entity();
    e3 = ecs.entity();
    e4 = ecs.entity();

    test_assert(e1 != 0);
    test_assert(e2 != 0);
    test_assert(e3 != 0);
    test_assert(e4 != 0);

    test_assert(id2 == 0);
}

void Entity_get_obj_by_template(void) {
    flecs::world ecs;

    struct Rel {};

    flecs::entity e1 = ecs.entity();
    flecs::entity o1 = ecs.entity();
    flecs::entity o2 = ecs.entity();

    e1.add<Rel>(o1);
    e1.add<Rel>(o2);

    test_assert(o1 == e1.target<Rel>());
    test_assert(o1 == e1.target<Rel>(0));
    test_assert(o2 == e1.target<Rel>(1));
}

void Entity_create_named_twice_deferred(void) {
    flecs::world ecs;

    flecs::world stage_1 = ecs.get_stage(0);

    auto e1 = stage_1.entity("e");
    auto e2 = stage_1.entity("e");

    auto f1 = stage_1.entity("p::f");
    auto f2 = stage_1.entity("p::f");

    auto g1 = stage_1.entity(stage_1.entity("q"), "g");
    auto g2 = stage_1.entity(stage_1.entity("q"), "g");

    stage_1.merge();

    test_str(e1.path().c_str(), "::e");
    test_str(f1.path().c_str(), "::p::f");
    test_str(g1.path().c_str(), "::q::g");

    test_assert(e1 == e2);
    test_assert(f1 == f2);
    test_assert(g1 == g2);
}

struct PositionInitialized { 
    PositionInitialized() { }
    PositionInitialized(float x_, float y_) : x(x_), y(y_) { }
    float x = -1.0;
    float y = -1.0;
};

void Entity_clone(void) {
    flecs::world ecs;

    PositionInitialized v(10, 20);

    auto src = ecs.entity().add<Tag>().set<PositionInitialized>(v);
    auto dst = src.clone(false);
    test_assert(dst.has<Tag>());
    test_assert(dst.has<PositionInitialized>());

    const PositionInitialized *ptr = dst.try_get<PositionInitialized>();
    test_assert(ptr != NULL);
    test_int(ptr->x, -1);
    test_int(ptr->y, -1);
}

void Entity_clone_w_value(void) {
    flecs::world ecs;

    PositionInitialized v = {10, 20};

    auto src = ecs.entity().add<Tag>().set<PositionInitialized>(v);
    auto dst = src.clone();
    test_assert(dst.has<Tag>());
    test_assert(dst.has<PositionInitialized>());

    const PositionInitialized *ptr = dst.try_get<PositionInitialized>();
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_clone_to_existing(void) {
    flecs::world ecs;

    PositionInitialized v = {10, 20};

    auto src = ecs.entity().add<Tag>().set<PositionInitialized>(v);
    auto dst = ecs.entity();
    auto result = src.clone(true, dst);
    test_assert(result == dst);

    test_assert(dst.has<Tag>());
    test_assert(dst.has<PositionInitialized>());

    const PositionInitialized *ptr = dst.try_get<PositionInitialized>();
    test_assert(ptr != NULL);
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
}

void Entity_clone_to_existing_overlap(void) {
    install_test_abort();
    flecs::world ecs;

    PositionInitialized v = {10, 20};

    auto src = ecs.entity().add<Tag>().set<PositionInitialized>(v);
    auto dst = ecs.entity().add<PositionInitialized>();

    test_expect_abort();
    src.clone(true, dst);
}

void Entity_set_doc_name(void) {
    flecs::world ecs;

    auto e = ecs.entity("foo_bar")
        .set_doc_name("Foo Bar");

    test_str(e.name(), "foo_bar");
    test_str(e.doc_name(), "Foo Bar");
}

void Entity_set_doc_brief(void) {
    flecs::world ecs;

    auto e = ecs.entity("foo_bar")
        .set_doc_brief("Foo Bar");

    test_str(e.name(), "foo_bar");
    test_str(e.doc_brief(), "Foo Bar");
}

void Entity_set_doc_detail(void) {
    flecs::world ecs;

    auto e = ecs.entity("foo_bar")
        .set_doc_detail("Foo Bar");

    test_str(e.name(), "foo_bar");
    test_str(e.doc_detail(), "Foo Bar");
}

void Entity_set_doc_link(void) {
    flecs::world ecs;

    auto e = ecs.entity("foo_bar")
        .set_doc_link("Foo Bar");

    test_str(e.name(), "foo_bar");
    test_str(e.doc_link(), "Foo Bar");
}

void Entity_entity_w_root_name(void) {
    flecs::world ecs;

    auto e = ecs.entity("::foo");
    test_str(e.name(), "foo");
    test_str(e.path(), "::foo");
}

void Entity_entity_w_root_name_from_scope(void) {
    flecs::world ecs;

    auto p = ecs.entity("parent");
    ecs.set_scope(p);
    auto e = ecs.entity("::foo");
    ecs.set_scope(0);
    
    test_str(e.name(), "foo");
    test_str(e.path(), "::foo");
}

struct EntityType { };

void Entity_entity_w_type(void) {
    flecs::world ecs;

    auto e = ecs.entity<EntityType>();

    test_str(e.name().c_str(), "EntityType");
    test_str(e.path().c_str(), "::EntityType");
    test_assert(!e.has<flecs::Component>());

    auto e_2 = ecs.entity<EntityType>();
    test_assert(e == e_2);
}

void Entity_prefab_w_type(void) {
    flecs::world ecs;

    auto e = ecs.prefab<EntityType>();

    test_str(e.name().c_str(), "EntityType");
    test_str(e.path().c_str(), "::EntityType");
    test_assert(!e.has<flecs::Component>());
    test_assert(e.has(flecs::Prefab));

    auto e_2 = ecs.entity<EntityType>();
    test_assert(e == e_2);
}

struct Turret {
    struct Base { };
};

struct Railgun {
    struct Base { };
    struct Head { };
    struct Beam { };
};

void Entity_prefab_hierarchy_w_types(void) {
    flecs::world ecs;

    auto turret = ecs.prefab<Turret>();
        auto turret_base = ecs.prefab<Turret::Base>();

    test_assert(turret != 0);
    test_assert(turret_base != 0);
    test_assert(turret_base.has(flecs::ChildOf, turret));
    
    test_str(turret.path().c_str(), "::Turret");
    test_str(turret_base.path().c_str(), "::Turret::Base");

    test_str(turret.symbol(), "Turret");
    test_str(turret_base.symbol(), "Turret.Base");

    auto railgun = ecs.prefab<Railgun>().is_a<Turret>();
        auto railgun_base = railgun.lookup("Base");
        auto railgun_head = ecs.prefab<Railgun::Head>();
        auto railgun_beam = ecs.prefab<Railgun::Beam>();

    test_assert(railgun != 0);
    test_assert(railgun_base != 0);
    test_assert(railgun_head != 0);
    test_assert(railgun_beam != 0);
    test_assert(railgun_base.has(flecs::ChildOf, railgun));
    test_assert(railgun_head.has(flecs::ChildOf, railgun));
    test_assert(railgun_beam.has(flecs::ChildOf, railgun));

    test_str(railgun.path().c_str(), "::Railgun");
    test_str(railgun_base.path().c_str(), "::Railgun::Base");
    test_str(railgun_head.path().c_str(), "::Railgun::Head");
    test_str(railgun_beam.path().c_str(), "::Railgun::Beam");

    test_str(railgun.symbol().c_str(), "Railgun");
    test_str(railgun_head.symbol().c_str(), "Railgun.Head");
    test_str(railgun_beam.symbol().c_str(), "Railgun.Beam");
}

struct Base { };

void Entity_prefab_hierarchy_w_root_types(void) {
    flecs::world ecs;

    auto turret = ecs.prefab<Turret>();
    auto turret_base = ecs.prefab<Base>().child_of<Turret>();

    test_assert(turret != 0);
    test_assert(turret_base != 0);
    test_assert(turret_base.has(flecs::ChildOf, turret));

    test_str(turret.path().c_str(), "::Turret");
    test_str(turret_base.path().c_str(), "::Turret::Base");

    test_str(turret.symbol(), "Turret");
    test_str(turret_base.symbol(), "Base");

    auto inst = ecs.entity().is_a<Turret>();
    test_assert(inst != 0);

    auto inst_base = inst.lookup("Base");
    test_assert(inst_base != 0);
}

void Entity_prefab_hierarchy_w_child_override(void) {
    flecs::world ecs;

    struct Foo {};
    struct Bar {};

    auto t = ecs.prefab<Turret>();
    auto tb = ecs.prefab<Turret::Base>().add<Foo>();
    test_assert(t != 0);
    test_assert(tb != 0);

    auto r = ecs.prefab<Railgun>().is_a<Turret>();
    auto rb = ecs.prefab<Railgun::Base>().add<Bar>();
    test_assert(r != 0);
    test_assert(rb != 0);

    auto i = ecs.entity().is_a<Railgun>();
    test_assert(i != 0);
    auto ib = i.lookup("Base");
    test_assert(ib != 0);

    test_assert(ib.has<Foo>());
    test_assert(ib.has<Bar>());
}

void Entity_entity_w_nested_type(void) {
    flecs::world ecs;

    auto e = ecs.entity<Parent::EntityType>();
    auto p = ecs.entity<Parent>();

    test_str(e.name().c_str(), "EntityType");
    test_str(e.path().c_str(), "::Parent::EntityType");
    test_assert(e.has(flecs::ChildOf, p));
    test_assert(!e.has<flecs::Component>());

    auto e_2 = ecs.entity<Parent::EntityType>();
    test_assert(e == e_2);
}

void Entity_entity_array(void) {
    struct TagA {};
    struct TagB {};

    flecs::world ecs;

    flecs::to_array({
        ecs.entity(),
        ecs.entity(),
        ecs.entity()
    }).each([](flecs::entity e) { e.add<TagA>().add<TagB>(); });

    test_int( ecs.count<TagA>(), 3 );
    test_int( ecs.count<TagB>(), 3 );
}

void Entity_entity_w_type_defer(void) {
    flecs::world ecs;

    flecs::world stage_1 = ecs.get_stage(0);
    auto e = stage_1.entity<Tag>();
    stage_1.merge();

    test_str(e.name(), "Tag");
    test_str(e.symbol(), "Tag");
    test_assert(ecs.id<Tag>() == e);
}

void Entity_add_if_true_T(void) {
    flecs::world ecs;

    auto e = ecs.entity();

    e.add_if<Tag>(true);
    test_assert( e.has<Tag>());
}

void Entity_add_if_false_T(void) {
    flecs::world ecs;

    auto e = ecs.entity();

    e.add_if<Tag>(false);
    test_assert( !e.has<Tag>());

    e.add<Tag>();
    test_assert( e.has<Tag>());
    e.add_if<Tag>(false);
    test_assert( !e.has<Tag>());
}

void Entity_add_if_true_id(void) {
    flecs::world ecs;

    auto e = ecs.entity();
    auto t = ecs.entity();

    e.add_if(true, t);
    test_assert( e.has(t));
}

void Entity_add_if_false_id(void) {
    flecs::world ecs;

    auto e = ecs.entity();
    auto t = ecs.entity();

    e.add_if(false, t);
    test_assert( !e.has(t));
    e.add(t);
    test_assert( e.has(t));
    e.add_if(false, t);
    test_assert( !e.has(t));
}

void Entity_add_if_true_R_O(void) {
    flecs::world ecs;

    struct Rel { };
    struct Obj { };

    auto e = ecs.entity();

    e.add_if<Rel, Obj>(true);
    test_assert( (e.has<Rel, Obj>()) );
}

void Entity_add_if_false_R_O(void) {
    flecs::world ecs;

    struct Rel { };
    struct Obj { };

    auto e = ecs.entity();

    e.add_if<Rel, Obj>(false);
    test_assert( (!e.has<Rel, Obj>()));
    e.add<Rel, Obj>();
    test_assert( (e.has<Rel, Obj>()));
    e.add_if<Rel, Obj>(false);
    test_assert( (!e.has<Rel, Obj>()));
}

void Entity_add_if_true_R_o(void) {
    flecs::world ecs;

    struct Rel { };

    auto e = ecs.entity();
    auto o = ecs.entity();

    e.add_if<Rel>(true, o);
    test_assert( e.has<Rel>(o));
}

void Entity_add_if_false_R_o(void) {
    flecs::world ecs;

    struct Rel { };

    auto e = ecs.entity();
    auto o = ecs.entity();

    e.add_if<Rel>(false, o);
    test_assert( !e.has<Rel>(o));
    e.add<Rel>(o);
    test_assert( e.has<Rel>(o));
    e.add_if<Rel>(false, o);
    test_assert( !e.has<Rel>(o));
}

void Entity_add_if_true_r_o(void) {
    flecs::world ecs;

    auto e = ecs.entity();
    auto r = ecs.entity();
    auto o = ecs.entity();

    e.add_if(true, r, o);
    test_assert( e.has(r, o));
}

void Entity_add_if_false_r_o() {
    flecs::world ecs;

    auto e = ecs.entity();
    auto r = ecs.entity();
    auto o = ecs.entity();

    e.add_if(false, r, o);
    test_assert( !e.has(r, o));
    e.add(r, o);
    test_assert( e.has(r, o));
    e.add_if(false, r, o);
    test_assert( !e.has(r, o));
}

void Entity_add_if_exclusive_r_o(void) {
    flecs::world ecs;

    auto e = ecs.entity();
    auto r = ecs.entity().add(flecs::Exclusive);
    auto o_1 = ecs.entity();
    auto o_2 = ecs.entity();

    e.add(r, o_1);
    test_assert(e.has(r, o_1));

    e.add_if(true, r, o_2);
    test_assert(!e.has(r, o_1));
    test_assert(e.has(r, o_2));

    e.add_if(false, r, o_1);
    test_assert(!e.has(r, o_1));
    test_assert(!e.has(r, o_2));
}

void Entity_add_if_exclusive_R_o(void) {
    flecs::world ecs;

    struct First { };

    ecs.component<First>().add(flecs::Exclusive);

    auto e = ecs.entity();
    auto o_1 = ecs.entity();
    auto o_2 = ecs.entity();

    e.add<First>(o_1);
    test_assert(e.has<First>(o_1));

    e.add_if<First>(true, o_2);
    test_assert(!e.has<First>(o_1));
    test_assert(e.has<First>(o_2));

    e.add_if<First>(false, o_1);
    test_assert(!e.has<First>(o_1));
    test_assert(!e.has<First>(o_2));
}

void Entity_add_if_exclusive_R_O(void) {
    flecs::world ecs;

    struct R { };
    struct O_1 { };
    struct O_2 { };

    ecs.component<R>().add(flecs::Exclusive);

    auto e = ecs.entity();

    e.add<R, O_1>();
    test_assert((e.has<R, O_1>()));

    e.add_if<R, O_2>(true);
    test_assert((!e.has<R, O_1>()));
    test_assert((e.has<R, O_2>()));

    e.add_if<R, O_1>(false);
    test_assert((!e.has<R, O_1>()));
    test_assert((!e.has<R, O_2>()));
}

void Entity_add_if_pair_w_0_object(void) {
    flecs::world ecs;

    auto e = ecs.entity();
    auto r = ecs.entity();
    auto o_1 = ecs.entity();

    e.add(r, o_1);
    test_assert(e.has(r, o_1));

    e.add_if(0, r, 0);
    test_assert(!e.has(r, o_1));
    test_assert(!e.has(r, flecs::Wildcard));
}

void Entity_children_w_custom_relation(void) {
    flecs::world ecs;

    flecs::entity rel = ecs.entity();

    flecs::entity parent = ecs.entity();
    flecs::entity child_1 = ecs.entity().add(rel, parent);
    flecs::entity child_2 = ecs.entity().add(rel, parent);
    ecs.entity().child_of(parent);

    bool child_1_found = false;
    bool child_2_found = false;
    int32_t count = 0;

    parent.children(rel, [&](flecs::entity child) {
        if (child == child_1) {
            child_1_found = true;
        } else if (child == child_2) {
            child_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_assert(child_1_found == true);
    test_assert(child_2_found == true);
}

void Entity_children_w_custom_relation_type(void) {
    flecs::world ecs;

    struct Rel { };

    flecs::entity parent = ecs.entity();
    flecs::entity child_1 = ecs.entity().add<Rel>(parent);
    flecs::entity child_2 = ecs.entity().add<Rel>(parent);
    ecs.entity().child_of(parent);

    bool child_1_found = false;
    bool child_2_found = false;
    int32_t count = 0;

    parent.children<Rel>([&](flecs::entity child) {
        if (child == child_1) {
            child_1_found = true;
        } else if (child == child_2) {
            child_2_found = true;
        }
        count ++;
    });

    test_int(count, 2);
    test_assert(child_1_found == true);
    test_assert(child_2_found == true);
}

void Entity_children_w_this(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.entity(flecs::This).children([&](flecs::entity) {
        count ++;
    });
    test_assert(count == 0);
}

void Entity_children_w_wildcard(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.entity(flecs::Wildcard).children([&](flecs::entity) {
        count ++;
    });
    test_assert(count == 0);
}

void Entity_children_w_any(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.entity(flecs::Any).children([&](flecs::entity) {
        count ++;
    });
    test_assert(count == 0);
}

void Entity_children_from_root(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.entity(0).children([&](flecs::entity e) {
        test_assert(e == ecs.entity("flecs"));
        count ++;
    });
    test_assert(count == 1);
}

void Entity_children_from_root_world(void) {
    flecs::world ecs;

    int32_t count = 0;
    ecs.children([&](flecs::entity e) {
        test_assert(e == ecs.entity("flecs"));
        count ++;
    });
    test_assert(count == 1);
}

void Entity_get_depth(void) {
    flecs::world world;

    flecs::entity e1 = world.entity();
    flecs::entity e2 = world.entity().child_of(e1);
    flecs::entity e3 = world.entity().child_of(e2);
    flecs::entity e4 = world.entity().child_of(e3);

    test_int(0, e1.depth(flecs::ChildOf));
    test_int(1, e2.depth(flecs::ChildOf));
    test_int(2, e3.depth(flecs::ChildOf));
    test_int(3, e4.depth(flecs::ChildOf));
}

void Entity_get_depth_w_type(void) {
    flecs::world world;

    struct Rel { };
    world.component<Rel>().add(flecs::Traversable);

    flecs::entity e1 = world.entity();
    flecs::entity e2 = world.entity().add<Rel>(e1);
    flecs::entity e3 = world.entity().add<Rel>(e2);
    flecs::entity e4 = world.entity().add<Rel>(e3);

    test_int(0, e1.depth<Rel>());
    test_int(1, e2.depth<Rel>());
    test_int(2, e3.depth<Rel>());
    test_int(3, e4.depth<Rel>());
}

void Entity_to_view(void) {
    flecs::world world;

    flecs::entity e = world.entity();
    flecs::entity_view ev = e.view();
    test_assert(e == ev);
}

void Entity_to_view_from_stage(void) {
    flecs::world world;

    auto stage = world.get_stage(0);

    flecs::entity e = stage.entity();
    flecs::entity_view ev = e.view();
    test_assert(e == ev);
    test_assert(e.world() == stage);
    test_assert(ev.world() == world);
}

void Entity_set_alias(void) {
    flecs::world world;

    flecs::entity e = world.entity("parent::child");
    e.set_alias("parent_child");

    test_assert(e == world.lookup("parent::child"));
    test_assert(e == world.lookup("parent_child"));
}

void Entity_emplace_w_observer(void) {
    flecs::world ecs;

    ecs.observer<Position>()
        .event(flecs::OnAdd)
        .each([](flecs::entity e, Position&) {
            e.emplace<Velocity>(1.0f, 2.0f);
        });

    auto e = ecs.entity()
        .emplace<Position>(10.0f, 20.0f);

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());
    test_int(e.try_get<Velocity>()->x, 1);
    test_int(e.try_get<Velocity>()->y, 2);
    test_int(e.try_get<Position>()->x, 10);
    test_int(e.try_get<Position>()->y, 20);
}

void Entity_scoped_world(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity child = world.entity(parent, nullptr);
    test_assert(child.parent() == parent);
}

void Entity_entity_lookup_not_recursive(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    flecs::entity foo = world.entity(parent,"foo");

    test_assert(child.lookup("foo") == 0);
    test_assert(child.lookup("foo", true) == foo);
}

void Entity_world_lookup_not_recursive(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    flecs::entity foo = world.entity(parent,"foo");

    test_assert(child.lookup("foo", true) == foo);
    test_assert(child.lookup("foo") == 0);
}

void Entity_world_lookup_custom_sep(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    flecs::entity foo = world.entity(parent,"foo");

    test_assert(world.lookup("parent.child", ".") == child);
    test_assert(world.lookup("parent.foo", ".") == foo);
}

void Entity_world_lookup_custom_root_sep(void) {
    flecs::world world;

    flecs::entity parent = world.entity("parent");
    flecs::entity child = world.entity(parent,"child");
    flecs::entity foo = world.entity(parent,"foo");

    test_assert(world.lookup(".parent.child", ".", ".") == child);
    test_assert(world.lookup(".parent.foo", ".", ".") == foo);
}

void Entity_depends_on(void) {
    flecs::world world;

    flecs::entity a = world.entity();
    flecs::entity b = world.entity().depends_on(a);
    test_assert(b.has(flecs::DependsOn, a));
}

void Entity_depends_on_type(void) {
    flecs::world world;

    flecs::entity b = world.entity().depends_on<Position>();
    test_assert(b.has(flecs::DependsOn, world.id<Position>()));
}

void Entity_const_entity_add_remove(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    e.add<Tag>();
    test_assert(e.has<Tag>());

    e.remove<Tag>();
    test_assert(!e.has<Tag>());
}

void Entity_const_entity_set(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    e.set<Position>({10, 20});
    test_assert(e.try_get<Position>() != nullptr);
    test_int(e.try_get<Position>()->x, 10);
    test_int(e.try_get<Position>()->y, 20);
}

void Entity_const_entity_get_mut(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    Position *p = e.try_get_mut<Position>();
    test_assert(p == nullptr);
    test_assert(!e.has<Position>());

    e.add<Position>();
    p = e.try_get_mut<Position>();
    test_assert(p != nullptr);
    test_assert(e.has<Position>());

    e.modified<Position>();
}

void Entity_const_entity_ensure(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    e.ensure<Position>();
    test_assert(e.has<Position>());
    e.modified<Position>();
}

void Entity_const_entity_destruct(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    e.destruct();
    test_assert(!e.is_alive());
}

void Entity_const_entity_emit_after_build(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    int32_t count = 0;
    e.observe([&](Velocity& v) {
        test_int(v.x, 1);
        test_int(v.y, 2);
        count ++;
    });

    e.set<Position>({10, 20}).emit<Velocity>({1, 2});

    test_assert(e.try_get<Position>() != nullptr);
    test_int(e.try_get<Position>()->x, 10);
    test_int(e.try_get<Position>()->y, 20);

    test_int(count, 1);
}

void Entity_const_entity_set_doc(void) {
    flecs::world world;

    const flecs::entity e = world.entity();

    e.set_doc_name("name");
    e.set_doc_color("color");
    e.set_doc_detail("detail");
    e.set_doc_brief("brief");
    e.set_doc_link("link");

    test_str(e.doc_name(), "name");
    test_str(e.doc_color(), "color");
    test_str(e.doc_detail(), "detail");
    test_str(e.doc_brief(), "brief");
    test_str(e.doc_link(), "link");
}

void Entity_set_sparse(void) {
    flecs::world world;

    world.component<Velocity>().add(flecs::Sparse);

    flecs::entity e = world.entity().set(Velocity{1, 2});

    test_assert(e.has<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_insert_1_sparse(void) {
    flecs::world world;

    world.component<Velocity>().add(flecs::Sparse);

    flecs::entity e = world.entity().insert([](Velocity& v) {
        v.x = 1;
        v.y = 2;
    });

    test_assert(e.has<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_insert_2_w_1_sparse(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>().add(flecs::Sparse);

    flecs::entity e = world.entity().insert([](Position& p, Velocity& v) {
        p.x = 10;
        p.y = 20;
        v.x = 1;
        v.y = 2;
    });

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());

    const Position *p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_insert_1_dont_fragment(void) {
    flecs::world world;

    world.component<Velocity>().add(flecs::DontFragment);

    flecs::entity e = world.entity().insert([](Velocity& v) {
        v.x = 1;
        v.y = 2;
    });

    test_assert(e.has<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_insert_2_w_1_dont_fragment(void) {
    flecs::world world;

    world.component<Position>();
    world.component<Velocity>().add(flecs::DontFragment);

    flecs::entity e = world.entity().insert([](Position& p, Velocity& v) {
        p.x = 10;
        p.y = 20;
        v.x = 1;
        v.y = 2;
    });

    test_assert(e.has<Position>());
    test_assert(e.has<Velocity>());

    const Position *p = e.try_get<Position>();
    test_int(p->x, 10);
    test_int(p->y, 20);

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_emplace_sparse(void) {
    flecs::world world;

    world.component<Velocity>().add(flecs::Sparse);

    flecs::entity e = world.entity().emplace<Velocity>(1.0f, 2.0f);

    test_assert(e.has<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_override_sparse(void) {
    flecs::world world;

    world.component<Velocity>().add(flecs::Sparse);

    flecs::entity base = world.entity().set(Velocity{1, 2});

    flecs::entity e = world.entity().is_a(base);

    test_assert(e.has<Velocity>());
    test_assert(e.owns<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);
}

void Entity_delete_w_override_sparse(void) {
    flecs::world world;

    world.component<Velocity>().add(flecs::Sparse);

    flecs::entity base = world.entity().set(Velocity{1, 2});

    flecs::entity e = world.entity().is_a(base);

    test_assert(e.has<Velocity>());
    test_assert(e.owns<Velocity>());

    const Velocity *v = e.try_get<Velocity>();
    test_int(v->x, 1);
    test_int(v->y, 2);

    e.destruct();
}

void Entity_get_pair_second_invalid_type(void) {
    install_test_abort();

    flecs::world world;

    auto v = world.component<Velocity>();

    test_expect_abort();
    world.entity().get_second<Position>(v);
}

void Entity_get_mut_pair_second_invalid_type(void) {
    install_test_abort();

    flecs::world world;

    auto v = world.component<Velocity>();

    test_expect_abort();
    world.entity().get_mut_second<Position>(v);
}

void Entity_ensure_pair_second_invalid_type(void) {
    install_test_abort();

    flecs::world world;

    auto v = world.component<Velocity>();

    test_expect_abort();
    world.entity().ensure_second<Position>(v);
}

void Entity_set_pair_second_invalid_type(void) {
    install_test_abort();

    flecs::world world;

    auto v = world.component<Velocity>();

    test_expect_abort();
    world.entity().set_second<Position>(v, {0});
}

void Entity_get_ref_pair_second_invalid_type(void) {
    install_test_abort();

    flecs::world world;

    auto v = world.component<Velocity>();

    test_expect_abort();
    world.entity().get_ref_second<Position>(v);
}

void Entity_iter_type(void) {
    flecs::world world;

    flecs::entity e = world.entity().add<Position>().add<Velocity>();

    int32_t count = 0;
    bool pos_found = false;
    bool velocity_found = false;

    for (auto id : e.type()) {
        count ++;
        if (id == world.id<Position>()) {
            pos_found = true;
        }
        if (id == world.id<Velocity>()) {
            velocity_found = true;
        }
    }

    test_int(count, 2);
    test_assert(pos_found == true);
    test_assert(velocity_found == true);
}

void Entity_iter_empty_type(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    int32_t count = 0;

    for (auto id : e.type()) {
        test_assert(id != 0);
        count ++;
    }

    test_int(count, 0);
}

void Entity_untyped_component_use_low_id(void) {
    flecs::world world;
    
    flecs::untyped_component c = world.component("test_low_id_comp");
    test_assert(c.is_valid());
    test_assert(c < FLECS_HI_COMPONENT_ID);
}

enum Color {
    Red, Green, Blue
};

void Entity_add_remove_enum_component(void) {
    flecs::world world;

    flecs::entity e = world.entity();

    e.set<Color>(Blue);
    test_assert(e.has<Color>());

    {
        const Color *c = e.try_get<Color>();
        test_assert(c != nullptr);
        test_assert(*c == Blue);
    }

    e.set<Color>(Green);
    test_assert(e.has<Color>());

    {
        const Color *c = e.try_get<Color>();
        test_assert(c != nullptr);
        test_assert(*c == Green);
    }

    e.remove<Color>();
    test_assert(!e.has<Color>());
}

void Entity_on_replace_w_get_mut(void) {
    install_test_abort();

    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_replace([&](Position& prev, Position& next) {
            invoked ++;
        });

    test_expect_abort();
    world.entity().get_mut<Position>();
}

void Entity_on_replace_w_ensure(void) {
    install_test_abort();

    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_replace([&](Position& prev, Position& next) {
            invoked ++;
        });

    test_expect_abort();
    world.entity().ensure<Position>();
}

void Entity_on_replace_w_emplace(void) {
    install_test_abort();

    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_replace([&](Position& prev, Position& next) {
            invoked ++;
        });

    test_expect_abort();
    world.entity().emplace<Position>();
}

void Entity_on_replace_w_set(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    e.set(Position{10, 20});
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_on_replace_w_set_existing(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    e.set(Position{10, 20});
    test_int(invoked, 1);

    e.set(Position{11, 21});
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);
}

void Entity_on_replace_w_assign(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    e.assign(Position{10, 20});
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_on_replace_w_assign_existing(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    e.assign(Position{10, 20});
    test_int(invoked, 1);

    e.assign(Position{11, 21});
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);
}

void Entity_defer_on_replace_w_set(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    test_int(invoked, 0);
    stage_1.merge();
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_defer_on_replace_w_set_twice(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    test_int(invoked, 0);
    e.stage(stage_1).set(Position{11, 21});
    test_int(invoked, 0);
    stage_1.merge();
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);
}

void Entity_defer_on_replace_w_set_existing(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    test_int(invoked, 1);
    stage_1.merge();
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_defer_on_replace_w_set_existing_twice(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    test_int(invoked, 1);
    e.stage(stage_1).set(Position{11, 21});
    test_int(invoked, 2);
    stage_1.merge();
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);
}

void Entity_defer_on_replace_w_set_batched(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    e.stage(stage_1).add<Velocity>();
    test_int(invoked, 0);
    stage_1.merge();
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);

    test_assert(e.has<Velocity>());
}

void Entity_defer_on_replace_w_set_batched_twice(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    e.stage(stage_1).set(Position{11, 21});
    e.stage(stage_1).add<Velocity>();
    test_int(invoked, 0);
    stage_1.merge();
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);

    test_assert(e.has<Velocity>());
}

void Entity_defer_on_replace_w_set_batched_existing(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    e.stage(stage_1).add<Velocity>();
    test_int(invoked, 1);
    stage_1.merge();
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);

    test_assert(e.has<Velocity>());
}

void Entity_defer_on_replace_w_set_batched_existing_twice(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).set(Position{10, 20});
    test_int(invoked, 1);
    e.stage(stage_1).set(Position{11, 21});
    test_int(invoked, 2);
    e.stage(stage_1).add<Velocity>();
    stage_1.merge();
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);

    test_assert(e.has<Velocity>());
}

void Entity_defer_on_replace_w_assign(void) {
    install_test_abort();

    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);

    test_expect_abort();
    e.stage(stage_1).assign(Position{10, 20});
}

void Entity_defer_on_replace_w_assign_existing(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    test_int(invoked, 1);
    stage_1.merge();
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);
}

void Entity_defer_on_replace_w_assign_existing_twice(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    test_int(invoked, 1);
    e.stage(stage_1).assign(Position{11, 21});
    test_int(invoked, 2);
    stage_1.merge();
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);
}

void Entity_defer_on_replace_w_assign_batched_existing(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    e.stage(stage_1).add<Velocity>();
    test_int(invoked, 1);
    stage_1.merge();
    test_int(invoked, 1);

    const Position& p = e.get<Position>();
    test_int(p.x, 10);
    test_int(p.y, 20);

    test_assert(e.has<Velocity>());
}

void Entity_defer_on_replace_w_assign_batched_existing_twice(void) {
    flecs::world world;

    int invoked = 0;

    world.component<Position>()
        .on_add([&](Position& p) {
            p.x = 0; p.y = 0;
        })
        .on_replace([&](Position& prev, Position& next) {
            switch(invoked) {
            case 0:
                test_int(prev.x, 0); test_int(prev.y, 0);
                test_int(next.x, 10); test_int(next.y, 20);
                break;
            case 1:
                test_int(prev.x, 10); test_int(prev.y, 20);
                test_int(next.x, 11); test_int(next.y, 21);
                break;
            }
            invoked ++;
        });

    flecs::entity e = world.entity().add<Position>();
    test_int(invoked, 0);

    flecs::world stage_1 = world.get_stage(0);
    e.stage(stage_1).assign(Position{10, 20});
    test_int(invoked, 1);
    e.stage(stage_1).assign(Position{11, 21});
    test_int(invoked, 2);
    e.stage(stage_1).add<Velocity>();
    stage_1.merge();
    test_int(invoked, 2);

    const Position& p = e.get<Position>();
    test_int(p.x, 11);
    test_int(p.y, 21);

    test_assert(e.has<Velocity>());
}

void Entity_set_lvalue_to_mutable(void) {
    flecs::world world;

    auto e = world.entity();

    LifecycleTracker src;

    e.set(src);

    // Assertions are the exact same as in set_lvalue_to_const; src should have been copied, not moved
    const auto* attached = e.try_get<LifecycleTracker>();
    test_assert(attached != nullptr);
    
    test_assert(attached->constructed_via == LifecycleTracker::Constructor::default_);
    test_int(attached->times_copy_assigned_into, 1);
    test_int(attached->times_copy_assigned_from, 0);
    test_int(attached->times_copy_constructed_from, 0);
    test_false(attached->moved_into() || attached->moved_from());
    test_int(attached->times_destructed, 0);
    
    test_assert(src.constructed_via == LifecycleTracker::Constructor::default_);
    test_int(src.times_copy_assigned_into, 0);
    test_int(src.times_copy_assigned_from, 1);
    test_int(src.times_copy_constructed_from, 0);
    test_false(src.moved_into() || src.moved_from());
    test_int(src.times_destructed, 0);
}

void Entity_set_lvalue_to_const(void) {
    flecs::world world;

    auto e = world.entity();

    LifecycleTracker const src;

    e.set(src);

    const auto* attached = e.try_get<LifecycleTracker>();
    test_assert(attached != nullptr);
    
    test_assert(attached->constructed_via == LifecycleTracker::Constructor::default_);
    test_int(attached->times_copy_assigned_into, 1);
    test_int(attached->times_copy_assigned_from, 0);
    test_int(attached->times_copy_constructed_from, 0);
    test_false(attached->moved_into() || attached->moved_from());
    test_int(attached->times_destructed, 0);
    
    test_assert(src.constructed_via == LifecycleTracker::Constructor::default_);
    test_int(src.times_copy_assigned_into, 0);
    test_int(src.times_copy_assigned_from, 1);
    test_int(src.times_copy_constructed_from, 0);
    test_false(src.moved_into() || src.moved_from());
    test_int(src.times_destructed, 0);
}

void Entity_set_rvalue(void) {
    flecs::world world;

    auto e = world.entity();

    LifecycleTracker src;

    e.set(std::move(src));

    const auto* attached = e.try_get<LifecycleTracker>();
    test_assert(attached != nullptr);
    
    test_assert(attached->constructed_via == LifecycleTracker::Constructor::default_);
    test_int(attached->times_move_assigned_into, 1);
    test_int(attached->times_move_assigned_from, 0);
    test_int(attached->times_move_constructed_from, 0);
    test_false(attached->copied_into() || attached->copied_from());
    test_int(attached->times_destructed, 0);
    
    test_assert(src.constructed_via == LifecycleTracker::Constructor::default_);
    test_int(src.times_move_assigned_into, 0);
    test_int(src.times_move_assigned_from, 1);
    test_int(src.times_move_constructed_from, 0);
    test_false(src.copied_into() || src.copied_from());
    test_int(src.times_destructed, 0);
}

void Entity_assign_rvalue(void) {
    flecs::world world;

    auto e = world.entity();

    LifecycleTracker src;

    e.add<LifecycleTracker>();
    e.assign(std::move(src));

    const auto* attached = e.try_get<LifecycleTracker>();
    test_assert(attached != nullptr);
    
    test_assert(attached->constructed_via == LifecycleTracker::Constructor::default_);
    test_int(attached->times_move_assigned_into, 1);
    test_int(attached->times_move_assigned_from, 0);
    test_int(attached->times_move_constructed_from, 0);
    test_false(attached->copied_into() || attached->copied_from());
    test_int(attached->times_destructed, 0);
    
    test_assert(src.constructed_via == LifecycleTracker::Constructor::default_);
    test_int(src.times_move_assigned_into, 0);
    test_int(src.times_move_assigned_from, 1);
    test_int(src.times_move_constructed_from, 0);
    test_false(src.copied_into() || src.copied_from());
    test_int(src.times_destructed, 0);
}

struct NonCopyAssignable {
    NonCopyAssignable() { }
    NonCopyAssignable(const NonCopyAssignable& obj) = delete;
    NonCopyAssignable& operator=(const NonCopyAssignable& obj) = delete;

    NonCopyAssignable(NonCopyAssignable&& obj) = default;
    NonCopyAssignable& operator=(NonCopyAssignable&& obj) = default;
    
    int x;
};

struct NonCopyAssignableWMoveAssign {
    NonCopyAssignableWMoveAssign() { }
    NonCopyAssignableWMoveAssign(const NonCopyAssignableWMoveAssign& obj) = delete;
    NonCopyAssignableWMoveAssign& operator=(const NonCopyAssignableWMoveAssign& obj) = delete;

    NonCopyAssignableWMoveAssign(NonCopyAssignableWMoveAssign&& obj) {
        x = obj.x;
        moved = 1;
    }
    NonCopyAssignableWMoveAssign& operator=(NonCopyAssignableWMoveAssign&& obj) {
        x = obj.x;
        moved = 1;
        return *this;
    }
    
    int x;
    int moved = 0;
};

void Entity_set_non_copy_assignable(void) {
    flecs::world world;

    NonCopyAssignable v;
    v.x = 10;

    flecs::entity e = world.entity().set(v);

    const NonCopyAssignable* comp = e.try_get<NonCopyAssignable>();
    test_assert(comp != nullptr);
    test_int(comp->x, 10);
}

void Entity_set_non_copy_assignable_w_move_assign(void) {
    flecs::world world;

    NonCopyAssignableWMoveAssign v;
    v.x = 10;
    test_int(v.moved, 0);

    flecs::entity e = world.entity().set(v);

    const NonCopyAssignableWMoveAssign* comp = e.try_get<NonCopyAssignableWMoveAssign>();
    test_assert(comp != nullptr);
    test_int(comp->x, 10);
    test_int(comp->moved, 1);
}

void Entity_assign_non_copy_assignable(void) {
    flecs::world world;

    NonCopyAssignable v;
    v.x = 10;

    flecs::entity e = world.entity().add<NonCopyAssignable>();
    e.assign(v);

    const NonCopyAssignable* comp = e.try_get<NonCopyAssignable>();
    test_assert(comp != nullptr);
    test_int(comp->x, 10);
}

void Entity_assign_non_copy_assignable_w_move_assign(void) {
    flecs::world world;

    NonCopyAssignableWMoveAssign v;
    v.x = 10;
    test_int(v.moved, 0);

    flecs::entity e = world.entity().add<NonCopyAssignableWMoveAssign>();
    e.assign(v);

    const NonCopyAssignableWMoveAssign* comp = e.try_get<NonCopyAssignableWMoveAssign>();
    test_assert(comp != nullptr);
    test_int(comp->x, 10);
    test_int(comp->moved, 1);
}

void Entity_set_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity child = world.entity().set(flecs::Parent{parent});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    const flecs::Parent& p = child.get<flecs::Parent>();
    test_assert(p.value == parent);
}

void Entity_defer_set_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();

    flecs::world stage_1 = world.get_stage(0);
    flecs::entity child = stage_1.entity().set(flecs::Parent{parent});

    test_assert(!child.has<flecs::Parent>());
    test_assert(!child.has(ecs_value_pair(flecs::ParentDepth, 1)));
    stage_1.merge();

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    const flecs::Parent& p = child.get<flecs::Parent>();
    test_assert(p.value == parent);
}

void Entity_set_change_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity parent_2 = world.entity().child_of(parent);
    flecs::entity child = world.entity().set(flecs::Parent{parent});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent);
    }

    child.set(flecs::Parent{parent_2});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 2)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent_2);
    }
}

void Entity_defer_set_change_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity parent_2 = world.entity().child_of(parent);
    flecs::entity child = world.entity().set(flecs::Parent{parent});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent);
    }

    flecs::world stage_1 = world.get_stage(0);
    child.stage(stage_1).set(flecs::Parent{parent_2});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));
    test_assert(!child.has(ecs_value_pair(flecs::ParentDepth, 2)));
    stage_1.merge();

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 2)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent_2);
    }
}

void Entity_assign_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity parent_2 = world.entity().child_of(parent);
    flecs::entity child = world.entity().set(flecs::Parent{parent});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent);
    }

    child.assign(flecs::Parent{parent_2});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 2)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent_2);
    }
}

void Entity_defer_assign_parent(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity parent_2 = world.entity().child_of(parent);
    flecs::entity child = world.entity().set(flecs::Parent{parent});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent);
    }

    flecs::world stage_1 = world.get_stage(0);
    child.stage(stage_1).assign(flecs::Parent{parent_2});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));
    test_assert(!child.has(ecs_value_pair(flecs::ParentDepth, 2)));
    stage_1.merge();

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 2)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent_2);
    }
}

void Entity_set_parent_on_stage(void) {
    flecs::world world;

    flecs::world stage = world.get_stage(0);

    flecs::entity parent = world.entity();

    world.readonly_begin();

    flecs::entity child = stage.entity().set(flecs::Parent{parent});

    test_assert(!child.has<flecs::Parent>());
    test_assert(!child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    world.readonly_end();

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    const flecs::Parent& p = child.get<flecs::Parent>();
    test_assert(p.value == parent);
}

void Entity_assign_parent_on_stage(void) {
    flecs::world world;

    flecs::world stage = world.get_stage(0);

    flecs::entity parent = world.entity();
    flecs::entity parent_2 = world.entity().child_of(parent);

    world.readonly_begin();

    flecs::entity child = stage.entity().set(flecs::Parent{parent});

    test_assert(!child.has<flecs::Parent>());
    test_assert(!child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    world.readonly_end();

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent);
    }

    world.readonly_begin();

    child.assign(flecs::Parent{parent_2});

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 1)));

    world.readonly_end();

    test_assert(child.has<flecs::Parent>());
    test_assert(child.has(ecs_value_pair(flecs::ParentDepth, 2)));

    {
        const flecs::Parent& p = child.get<flecs::Parent>();
        test_assert(p.value == parent_2);
    }
}

void Entity_entity_w_childof(void) {
    flecs::world world;

    flecs::entity p = world.entity();
    flecs::entity e = world.entity(p, nullptr);

    test_assert(e.has(flecs::ChildOf, p));
}

void Entity_entity_w_childof_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity e = world.entity(p, "Foo");

    test_assert(e.has(flecs::ChildOf, p));
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == 0);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_entity_w_childof_w_name_existing_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity f = world.entity("Foo");
    flecs::entity e = world.entity(p, "Foo");

    test_assert(f != e);
    test_assert(!f.has(flecs::ChildOf, flecs::Wildcard));
    test_assert(e.has(flecs::ChildOf, p));
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == f);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_entity_w_parent(void) {
    flecs::world world;

    flecs::entity p = world.entity();
    flecs::entity e = world.entity(flecs::Parent{p});

    test_assert(e.has<flecs::Parent>());
    test_assert(e.get<flecs::Parent>().value == p);
}

void Entity_entity_w_parent_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity e = world.entity(flecs::Parent{p}, "Foo");

    test_assert(e.has<flecs::Parent>());
    test_assert(e.get<flecs::Parent>().value == p);
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == 0);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_entity_w_parent_w_name_existing_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity f = world.entity("Foo");
    flecs::entity e = world.entity(flecs::Parent{p}, "Foo");

    test_assert(f != e);
    test_assert(!f.has(flecs::ChildOf, flecs::Wildcard));
    test_assert(!f.has<flecs::Parent>());
    test_assert(e.has(flecs::ChildOf, flecs::Wildcard));
    test_assert(e.has(flecs::ChildOf, p));
    test_assert(e.has<flecs::Parent>());
    test_assert(e.get<flecs::Parent>().value == p);
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == f);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_prefab_w_childof(void) {
    flecs::world world;

    flecs::entity p = world.entity();
    flecs::entity e = world.prefab(p, nullptr);

    test_assert(e.has(flecs::Prefab));
    test_assert(e.has(flecs::ChildOf, p));
}

void Entity_prefab_w_childof_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity e = world.prefab(p, "Foo");

    test_assert(e.has(flecs::Prefab));
    test_assert(e.has(flecs::ChildOf, p));
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == 0);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_prefab_w_childof_w_name_existing_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity f = world.entity("Foo");
    flecs::entity e = world.prefab(p, "Foo");

    test_assert(f != e);
    test_assert(!f.has(flecs::ChildOf, flecs::Wildcard));
    test_assert(e.has(flecs::Prefab));
    test_assert(e.has(flecs::ChildOf, p));
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == f);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_prefab_w_parent(void) {
    flecs::world world;

    flecs::entity p = world.entity();
    flecs::entity e = world.prefab(flecs::Parent{p});

    test_assert(e.has(flecs::Prefab));
    test_assert(e.has<flecs::Parent>());
    test_assert(e.get<flecs::Parent>().value == p);
}

void Entity_prefab_w_parent_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity e = world.prefab(flecs::Parent{p}, "Foo");

    test_assert(e.has(flecs::Prefab));
    test_assert(e.has<flecs::Parent>());
    test_assert(e.get<flecs::Parent>().value == p);
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == 0);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_prefab_w_parent_w_name_existing_w_name(void) {
    flecs::world world;

    flecs::entity p = world.entity("Parent");
    flecs::entity f = world.entity("Foo");
    flecs::entity e = world.prefab(flecs::Parent{p}, "Foo");

    test_assert(f != e);
    test_assert(!f.has(flecs::ChildOf, flecs::Wildcard));
    test_assert(!f.has<flecs::Parent>());
    test_assert(e.has(flecs::Prefab));
    test_assert(e.has(flecs::ChildOf, flecs::Wildcard));
    test_assert(e.has(flecs::ChildOf, p));
    test_assert(e.has<flecs::Parent>());
    test_assert(e.get<flecs::Parent>().value == p);
    test_str(e.name().c_str(), "Foo");

    test_assert(world.lookup("Foo") == f);
    test_assert(world.lookup("Parent::Foo") == e);
}

void Entity_defer_set_parent_to_deleted(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity child = world.entity();

    flecs::world stage_1 = world.get_stage(0);
    parent.stage(stage_1).destruct();
    child.stage(stage_1).set(flecs::Parent{parent});
    stage_1.merge();

    test_assert(!parent.is_alive());
    test_assert(!child.is_alive());
}

void Entity_defer_set_parent_to_deleted_batched(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    flecs::entity child = world.entity();

    flecs::world stage_1 = world.get_stage(0);
    parent.stage(stage_1).destruct();
    child.stage(stage_1).set(Position{10, 20});
    child.stage(stage_1).set(flecs::Parent{parent});
    child.stage(stage_1).set(Velocity{1, 2});
    stage_1.merge();

    test_assert(!parent.is_alive());
    test_assert(!child.is_alive());
}

void Entity_defer_set_existing_parent_to_deleted(void) {
    flecs::world world;

    flecs::entity parent_a = world.entity();
    flecs::entity parent_b = world.entity();
    flecs::entity child = world.entity(flecs::Parent{parent_a}, nullptr);

    flecs::world stage_1 = world.get_stage(0);
    parent_b.stage(stage_1).destruct();
    child.stage(stage_1).set(flecs::Parent{parent_b});
    stage_1.merge();

    test_assert(parent_a.is_alive());
    test_assert(!parent_b.is_alive());
    test_assert(!child.is_alive());
}

void Entity_defer_set_existing_parent_to_deleted_batched(void) {
    flecs::world world;

    flecs::entity parent_a = world.entity();
    flecs::entity parent_b = world.entity();
    flecs::entity child = world.entity(flecs::Parent{parent_a}, nullptr);

    flecs::world stage_1 = world.get_stage(0);
    parent_b.stage(stage_1).destruct();
    child.stage(stage_1).set(Position{10, 20});
    child.stage(stage_1).set(flecs::Parent{parent_b});
    child.stage(stage_1).set(Velocity{1, 2});
    stage_1.merge();

    test_assert(parent_a.is_alive());
    test_assert(!parent_b.is_alive());
    test_assert(!child.is_alive());
}

void Entity_defer_assign_parent_to_deleted(void) {
    flecs::world world;

    flecs::entity parent_a = world.entity();
    flecs::entity parent_b = world.entity();
    flecs::entity child = world.entity(flecs::Parent{parent_a}, nullptr);

    flecs::world stage_1 = world.get_stage(0);
    parent_b.stage(stage_1).destruct();
    child.stage(stage_1).assign(flecs::Parent{parent_b});
    stage_1.merge();

    test_assert(parent_a.is_alive());
    test_assert(!parent_b.is_alive());
    test_assert(!child.is_alive());
}

void Entity_defer_assign_parent_to_deleted_batched(void) {
    flecs::world world;

    flecs::entity parent_a = world.entity();
    flecs::entity parent_b = world.entity();
    flecs::entity child = world.entity(flecs::Parent{parent_a}, nullptr);

    flecs::world stage_1 = world.get_stage(0);
    parent_b.stage(stage_1).destruct();
    child.stage(stage_1).set(Position{10, 20});
    child.stage(stage_1).assign(flecs::Parent{parent_b});
    child.stage(stage_1).set(Velocity{1, 2});
    stage_1.merge();

    test_assert(parent_a.is_alive());
    test_assert(!parent_b.is_alive());
    test_assert(!child.is_alive());
}

void Entity_set_w_implicit_conversion(void) {
    flecs::world world;

    flecs::entity e = world.entity().set<double>(10);

    test_flt(e.get<double>(), 10.0);
}

void Entity_set_unique_ptr_w_derived(void) {
    flecs::world world;

    struct Base { virtual ~Base() = default; virtual int value() const { return 1; } };
    struct Derived : Base { int value() const override { return 2; } };

    world.component<std::unique_ptr<Base>>();

    flecs::entity e = world.entity()
        .set<std::unique_ptr<Base>>(std::make_unique<Derived>());

    const std::unique_ptr<Base>& ptr = e.get<std::unique_ptr<Base>>();
    test_assert(ptr != nullptr);
    test_int(ptr->value(), 2);
}

void Entity_assign_w_implicit_conversion(void) {
    flecs::world world;

    flecs::entity e = world.entity().set<double>(1.0);
    e.assign<double>(10);

    test_flt(e.get<double>(), 10.0);
}

void Entity_set_auto_override_w_implicit_conversion(void) {
    flecs::world world;

    flecs::entity e = world.entity().set_auto_override<double>(10);

    test_flt(e.get<double>(), 10.0);
    test_assert(e.has(flecs::AUTO_OVERRIDE | world.id<double>()));
}

void Entity_children_w_captured_vector_2_tables(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    world.entity().child_of(parent);
    world.entity().child_of(parent).add<Position>();

    std::vector<int> v = {1, 2, 3};
    int32_t count = 0, total = 0;
    parent.children([v, &count, &total](flecs::entity) {
        count ++;
        total += static_cast<int32_t>(v.size());
    });

    test_int(count, 2);
    test_int(total, 6);
}

void Entity_children_w_lvalue_functor_2_tables(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    world.entity().child_of(parent);
    world.entity().child_of(parent).add<Position>();

    struct Functor {
        std::vector<int> v;
        int32_t *total;
        void operator()(flecs::entity) const {
            *total += static_cast<int32_t>(v.size());
        }
    };

    int32_t total = 0;
    Functor f{{1, 2, 3}, &total};
    parent.children(f);

    test_int(total, 6);
    test_int(static_cast<int32_t>(f.v.size()), 3);
}

void Entity_children_w_rel_lvalue_functor_2_tables(void) {
    flecs::world world;

    flecs::entity parent = world.entity();
    world.entity().child_of(parent);
    world.entity().child_of(parent).add<Position>();

    struct Functor {
        std::vector<int> v;
        int32_t *total;
        void operator()(flecs::entity) const {
            *total += static_cast<int32_t>(v.size());
        }
    };

    int32_t total = 0;
    Functor f{{1, 2, 3}, &total};
    parent.children(flecs::ChildOf, f);

    test_int(total, 6);
    test_int(static_cast<int32_t>(f.v.size()), 3);
}

void Entity_insert_w_observer_that_removes(void) {
    flecs::world world;

    world.observer<Position>().event(flecs::OnAdd).each([](flecs::entity e, Position&) {
        e.remove<Position>();
    });

    flecs::log::set_level(-4);
    int invoked = 0;
    flecs::entity e = world.entity().insert([&](Position& p) {
        p.x = 10;
        invoked ++;
    });

    test_int(invoked, 0);
    test_assert(!e.has<Position>());
}

void Entity_insert_w_observer_that_deletes(void) {
    flecs::world world;

    world.observer<Position>().event(flecs::OnAdd).each([](flecs::entity e, Position&) {
        e.destruct();
    });

    flecs::log::set_level(-4);
    int invoked = 0;
    flecs::entity e = world.entity().insert([&](Position& p) {
        p.x = 10;
        invoked ++;
    });

    test_int(invoked, 0);
    test_assert(!e.is_alive());
}

struct InvalidIdNameTag { };

void Entity_entity_type_w_invalid_id_name(void) {
    install_test_abort();

    flecs::world ecs;

    test_expect_abort_code(ECS_INVALID_OPERATION);
    ecs.entity<InvalidIdNameTag>("#0");
}
