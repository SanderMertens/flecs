#include <query.h>

void Plan_reordered_plan_1(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, Rel($this, $p, $gp, $ggp), Bar($ggp)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  selfup       $[this]          (Foo)"
    LINE " 2. [ 1,  3]  and_wct      $[this]          (Rel, $p)"
    LINE " 3. [ 2,  4]  and_wct      $p               (Rel, $gp)"
    LINE " 4. [ 3,  5]  and_wct      $gp              (Rel, $ggp)"
    LINE " 5. [ 4,  6]  selfup       $ggp             (Bar)"
    LINE " 6. [ 5,  7]  setvars      "
    LINE " 7. [ 6,  8]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_2(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($ggp), Rel($this, $p, $gp, $ggp), Bar($this)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  selfup       $[ggp]           (Foo)"
    LINE " 2. [ 1,  3]  each         $ggp             ($[ggp])"
    LINE " 3. [ 2,  4]  and_wct      $[gp]            (Rel, $ggp)"
    LINE " 4. [ 3,  5]  each         $gp              ($[gp])"
    LINE " 5. [ 4,  6]  and_wct      $[p]             (Rel, $gp)"
    LINE " 6. [ 5,  7]  each         $p               ($[p])"
    LINE " 7. [ 6,  8]  and_wct      $[this]          (Rel, $p)"
    LINE " 8. [ 7,  9]  selfup       $[this]          (Bar)"
    LINE " 9. [ 8, 10]  setvars      "
    LINE "10. [ 9, 11]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_1_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, ChildOf($this, $p, $gp, $ggp), Bar($ggp)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  selfup       $[this]          (Foo)"
    LINE " 2. [ 1,  3]  tree_wc      $[this]          (ChildOf, $p)"
    LINE " 3. [ 2,  4]  tree_wc      $p               (ChildOf, $gp)"
    LINE " 4. [ 3,  5]  tree_wc      $gp              (ChildOf, $ggp)"
    LINE " 5. [ 4,  6]  selfup       $ggp             (Bar)"
    LINE " 6. [ 5,  7]  setvars      "
    LINE " 7. [ 6,  8]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_2_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($ggp), ChildOf($this, $p, $gp, $ggp), Bar($this)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  selfup       $[ggp]           (Foo)"
    LINE " 2. [ 1,  3]  each         $ggp             ($[ggp])"
    LINE " 3. [ 2,  4]  tree_wc      $[gp]            (ChildOf, $ggp)"
    LINE " 4. [ 3,  5]  each         $gp              ($[gp])"
    LINE " 5. [ 4,  6]  tree_wc      $[p]             (ChildOf, $gp)"
    LINE " 6. [ 5,  7]  each         $p               ($[p])"
    LINE " 7. [ 6,  8]  tree_wc      $[this]          (ChildOf, $p)"
    LINE " 8. [ 7,  9]  selfup       $[this]          (Bar)"
    LINE " 9. [ 8, 10]  setvars      "
    LINE "10. [ 9, 11]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_3(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *r = ecs_query(world, {
        .expr = "?Foo, Bar"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Bar)"
    LINE " 2. [ 1,  4]  option       "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_4(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);
    ECS_TAG(world, World);

    ecs_query_t *r = ecs_query(world, {
        .expr = "?Foo, ?Bar, Hello"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Hello)"
    LINE " 2. [ 1,  4]  option       "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  7]  option       "
    LINE " 6. [ 5,  7]   and          $[this]         (Bar)"
    LINE " 7. [ 5,  8]  end          $[this]          (Bar)"
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_5(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);

    ecs_query_t *r = ecs_query(world, {
        .expr = "?Foo, Hello, ?Bar"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Hello)"
    LINE " 2. [ 1,  4]  option       "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  7]  option       "
    LINE " 6. [ 5,  7]   and          $[this]         (Bar)"
    LINE " 7. [ 5,  8]  end          $[this]          (Bar)"
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_6(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);
    ECS_TAG(world, World);

    ecs_query_t *r = ecs_query(world, {
        .expr = "?Foo, Hello, ?Bar, World"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {1,3}"
    LINE " 2. [ 1,  4]  option       "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  7]  option       "
    LINE " 6. [ 5,  7]   and          $[this]         (Bar)"
    LINE " 7. [ 5,  8]  end          $[this]          (Bar)"
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_reordered_plan_7(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);
    ECS_TAG(world, Hello);
    ECS_TAG(world, World);

    ecs_query_t *r = ecs_query(world, {
        .expr = "?Foo, Hello, ?Bar($this, $foo), World($foo)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Hello)"
    LINE " 2. [ 1,  4]  option       "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  7]  option       "
    LINE " 6. [ 5,  7]   and          $[this]         (Bar, $foo)"
    LINE " 7. [ 5,  8]  end          $[this]          (Bar, $foo)"
    LINE " 8. [ 7, 10]  ifvar        $foo"
    LINE " 9. [ 8, 10]   and          $foo            (World)"
    LINE "10. [ 8, 11]  end          $foo             (World)"
    LINE "11. [10, 12]  setvars      "
    LINE "12. [11, 13]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_1_trivial_plan(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_2_trivial_plan(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_1_trivial_plan_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_2_trivial_plan_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_pair(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);
    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), Rel(self, p)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), Rel(self, *)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  and_wct      $[this]          (Rel, $*'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_any(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), Rel(self, _)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       " 
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  and_any      $[this]          (Rel, $_'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_pair_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), ChildOf(self, p)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree         $[this]          (ChildOf, p)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_wildcard_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), ChildOf(self, *)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree_wc      $[this]          (ChildOf, $*'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_any_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), ChildOf(self, _)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       " 
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree_wc      $[this]          (ChildOf, $_'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_pair_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self), ChildOf(self, p)"
    });
    
    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree         $[this]          (ChildOf, p)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_wildcard_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self), Rel(self, *)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  and_wct      $[this]          (Rel, $*'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_any_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self), Rel(self, _)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       " 
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  and_any      $[this]          (Rel, $_'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_pair_component_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self), ChildOf(self, p)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree         $[this]          (ChildOf, p)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_wildcard_component_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self), ChildOf(self, *)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree_wc      $[this]          (ChildOf, $*'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_any_component_childof(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(self), Velocity(self), ChildOf(self, _)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       " 
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree_wc      $[this]          (ChildOf, $_'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_any_cached(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Bar(self), ChildOf(self, _)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       " 
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree_pre     $[this]          (ChildOf, $_'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    
    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);

    const ecs_query_t *cq = ecs_query_get_cache_query(r);
    test_assert(cq != NULL);

    char *cached_plan = ecs_query_plan(cq);
    test_str(expect, cached_plan);
    ecs_os_free(cached_plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_3_trivial_plan_w_any_cached_no_expr(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_entity_t ecs_id(Foo) = Foo;
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_entity_t ecs_id(Bar) = Bar;
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .terms = {
            { ecs_id(Foo), .src.id = EcsSelf },
            { ecs_id(Bar), .src.id = EcsSelf },
            { ecs_childof(EcsAny), .src.id = EcsSelf }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       " 
    LINE " 1. [ 0,  2]  triv         {0,1}"
    LINE " 2. [ 1,  3]  tree_pre     $[this]          (ChildOf, $_'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    
    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);

    const ecs_query_t *cq = ecs_query_get_cache_query(r);
    test_assert(cq != NULL);

    char *cached_plan = ecs_query_plan(cq);
    test_str(expect, cached_plan);
    ecs_os_free(cached_plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_1_trivial_component_w_none(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "[none] Position(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_2_trivial_component_w_none(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "p" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "[none] Position(self), [none] Velocity(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(r);
    test_str(NULL, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_2_trivial_plan_w_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ECS_TAG(world, Rel);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), Rel(self, *)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Foo)"
    LINE " 2. [ 1,  3]  and_wct      $[this]          (Rel, $*'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_2_trivial_plan_w_wildcard_childof(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo(self), ChildOf(self, *)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Foo)"
    LINE " 2. [ 1,  3]  tree_wc      $[this]          (ChildOf, $*'1)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}


void Plan_this_before_fixed_src(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, Bar(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Bar)"
    LINE " 3. [ 2,  4]  selfup       $[this]          (Foo)"
    LINE " 4. [ 3,  5]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_fixed_src_before_this(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Bar(e), Foo"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Bar)"
    LINE " 3. [ 2,  4]  selfup       $[this]          (Foo)"
    LINE " 4. [ 3,  5]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_var_before_fixed_src(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo($var), Bar(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Bar)"
    LINE " 3. [ 2,  4]  selfup       $[var]           (Foo)"
    LINE " 4. [ 3,  5]  each         $var             ($[var])"
    LINE " 5. [ 4,  6]  setvars      "
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_fixed_src_before_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Bar(e), Foo($var)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Bar)"
    LINE " 3. [ 2,  4]  selfup       $[var]           (Foo)"
    LINE " 4. [ 3,  5]  each         $var             ($[var])"
    LINE " 5. [ 4,  6]  setvars      "
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_this_before_fixed_src_w_not(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, !Bar(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  4]  not          "
    LINE " 3. [ 2,  4]   selfup       e               (Bar)"
    LINE " 4. [ 2,  5]  end          e                (Bar)"
    LINE " 5. [ 4,  6]  selfup       $[this]          (Foo)"
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_this_before_fixed_src_w_first_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, $this(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  with         e                ($this)"
    LINE " 3. [ 2,  4]  selfup       $this            (Foo)"
    LINE " 4. [ 3,  5]  setthis                       ($this)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_this_before_fixed_src_w_first_var_w_not(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, !$this(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       $[this]          (Foo)"
    LINE " 3. [ 2,  4]  each         $this            ($[this])"
    LINE " 4. [ 3,  6]  not          "
    LINE " 5. [ 4,  6]   with         e               ($this)"
    LINE " 6. [ 4,  7]  end          e                ($this)"
    LINE " 7. [ 6,  8]  setthis                       ($this)"
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_this_before_fixed_src_w_second_var(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, Bar(e, $this)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Bar, $this)"
    LINE " 3. [ 2,  4]  selfup       $this            (Foo)"
    LINE " 4. [ 3,  5]  setthis                       ($this)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_this_before_fixed_src_w_second_var_w_not(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity_t Foo = ecs_entity(world, { .name = "Foo" });
    ecs_add_pair(world, Foo, EcsOnInstantiate, EcsInherit);
    ecs_entity_t Bar = ecs_entity(world, { .name = "Bar" });
    ecs_add_pair(world, Bar, EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Foo, !Bar(e, $this)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       $[this]          (Foo)"
    LINE " 3. [ 2,  4]  each         $this            ($[this])"
    LINE " 4. [ 3,  6]  not          "
    LINE " 5. [ 4,  6]   selfup       e               (Bar, $this)"
    LINE " 6. [ 4,  7]  end          e                (Bar, $this)"
    LINE " 7. [ 6,  8]  setthis                       ($this)"
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed_1_this_self(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  and          $[this]          (Velocity)"
    LINE " 4. [ 3,  5]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_self(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e), Mass(self), Rotation(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  triv         {2,3}"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_self_interleaved(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Mass(self), Velocity(e), Rotation(self)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  triv         {1,3}"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_this_self_2_fixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Mass(self), Rotation(self), Position(e), Velocity(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  triv         {0,1}"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed_1_this_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(up)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  up           $[this]          (Velocity)"
    LINE " 4. [ 3,  5]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e), Mass(up), Rotation(up)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  up           $[this]          (Mass)"
    LINE " 5. [ 4,  6]  up           $[this]          (Rotation)"
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_up_interleaved(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Mass(up), Velocity(e), Rotation(up)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  up           $[this]          (Mass)"
    LINE " 5. [ 4,  6]  up           $[this]          (Rotation)"
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_this_up_2_fixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Mass(up), Rotation(up), Position(e), Velocity(e)"
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  up           $[this]          (Mass)"
    LINE " 5. [ 4,  6]  up           $[this]          (Rotation)"
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed_1_this_self_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  cache        "
    LINE " 4. [ 3,  5]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_self_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e), Mass(self), Rotation(self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  cache        "
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_self_interleaved_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Mass(self), Velocity(e), Rotation(self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  cache        "
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_this_self_2_fixed_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Mass(self), Rotation(self), Position(e), Velocity(e)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  cache        "
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed_1_this_up_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  cache        "
    LINE " 4. [ 3,  5]  treeup_post  $[this]          (Velocity)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_up_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e), Mass(up), Rotation(up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  cache        "
    LINE " 5. [ 4,  6]  treeup_post  $[this]          (Mass)"
    LINE " 6. [ 5,  7]  treeup_post  $[this]          (Rotation)"
    LINE " 7. [ 6,  8]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_this_up_interleaved_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Mass(up), Velocity(e), Rotation(up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  cache        "
    LINE " 5. [ 4,  6]  treeup_post  $[this]          (Mass)"
    LINE " 6. [ 5,  7]  treeup_post  $[this]          (Rotation)"
    LINE " 7. [ 6,  8]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_this_up_2_fixed_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Mass(up), Rotation(up), Position(e), Velocity(e)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  cache        "
    LINE " 5. [ 4,  6]  treeup_post  $[this]          (Mass)"
    LINE " 6. [ 5,  7]  treeup_post  $[this]          (Rotation)"
    LINE " 7. [ 6,  8]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed_1_var_self(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity($var|self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  and          $[var]           (Velocity)"
    LINE " 4. [ 3,  5]  each         $var             ($[var])"
    LINE " 5. [ 4,  6]  setvars      "
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_var_self(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e), Mass($var|self), Rotation($var|self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  and          $[var]           (Mass)"
    LINE " 5. [ 4,  6]  and          $[var]           (Rotation)"
    LINE " 6. [ 5,  7]  each         $var             ($[var])"
    LINE " 7. [ 6,  8]  setvars      "
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_var_self_interleaved(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Mass($var|self), Velocity(e), Rotation($var|self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  and          $[var]           (Mass)"
    LINE " 5. [ 4,  6]  and          $[var]           (Rotation)"
    LINE " 6. [ 5,  7]  each         $var             ($[var])"
    LINE " 7. [ 6,  8]  setvars      "
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_var_self_2_fixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Mass($var|self), Rotation($var|self), Position(e), Velocity(e)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  and          $[var]           (Mass)"
    LINE " 5. [ 4,  6]  and          $[var]           (Rotation)"
    LINE " 6. [ 5,  7]  each         $var             ($[var])"
    LINE " 7. [ 6,  8]  setvars      "
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_1_fixed_1_var_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity($var|up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  up           $[var]           (Velocity)"
    LINE " 4. [ 3,  5]  each         $var             ($[var])"
    LINE " 5. [ 4,  6]  setvars      "
    LINE " 6. [ 5,  7]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_var_up(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Velocity(e), Mass($var|up), Rotation($var|up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  up           $[var]           (Mass)"
    LINE " 5. [ 4,  6]  up           $[var]           (Rotation)"
    LINE " 6. [ 5,  7]  each         $var             ($[var])"
    LINE " 7. [ 6,  8]  setvars      "
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_fixed_2_var_up_interleaved(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position(e), Mass($var|up), Velocity(e), Rotation($var|up)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  up           $[var]           (Mass)"
    LINE " 5. [ 4,  6]  up           $[var]           (Rotation)"
    LINE " 6. [ 5,  7]  each         $var             ($[var])"
    LINE " 7. [ 6,  8]  setvars      "
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_populate_2_var_up_2_fixed(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Rotation);
    ecs_add_pair(world, ecs_id(Rotation), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Mass($var|up), Rotation($var|up), Position(e), Velocity(e)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  selfup       e                (Position)"
    LINE " 3. [ 2,  4]  selfup       e                (Velocity)"
    LINE " 4. [ 3,  5]  up           $[var]           (Mass)"
    LINE " 5. [ 4,  6]  up           $[var]           (Rotation)"
    LINE " 6. [ 5,  7]  each         $var             ($[var])"
    LINE " 7. [ 6,  8]  setvars      "
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_cache_2_or(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position || Velocity",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = NULL;
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_cache_2_or_w_not(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ecs_add_pair(world, ecs_id(Position), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Velocity);
    ecs_add_pair(world, ecs_id(Velocity), EcsOnInstantiate, EcsInherit);
    ECS_COMPONENT(world, Mass);
    ecs_add_pair(world, ecs_id(Mass), EcsOnInstantiate, EcsInherit);

    ecs_entity(world, { .name = "e" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "Position || Velocity, !Mass",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = NULL;
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_1_plan_any_src(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "RelA(_)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  ids          $[_'1]           (RelA)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_first_var(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "$rel(_)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsa                          ($rel)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_first_var_any_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "$rel(_, _)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsa                          ($rel, $_'2)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_first_var_fixed_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tgt);

    ecs_query_t *r = ecs_query(world, {
        .expr = "$rel(_, Tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsl                          ($rel, Tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_first_var_wildcard_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "$rel(_, *)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsa                          ($rel, $*'2)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_first_var_var_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "$rel(_, $tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsa                          ($rel, $tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_fixed_first_var_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "RelA(_, $tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsr                          (RelA, $tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_any_first_var_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "_(_, $tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsa                          ($_'2, $tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_any_src_wildcard_first_var_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "*(_, $tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  idsa                          ($*'2, $tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);
    ecs_query_fini(r);
    ecs_fini(world);
}

void Plan_1_plan_not_any_src(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "!RelA(_)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  2]  not          "
    LINE " 1. [ 0,  2]   ids          $[_'1]          (RelA)"
    LINE " 2. [ 0,  3]  end          $[_'1]           (RelA)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);
    
    ecs_fini(world);
}

void Plan_1_plan_optional_any_src(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, RelA);
    ECS_TAG(world, Tag);

    ecs_query_t *r = ecs_query(world, {
        .expr = "?RelA(_)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  2]  option       "
    LINE " 1. [ 0,  2]   ids          $[_'1]          (RelA)"
    LINE " 2. [ 0,  3]  end          $[_'1]           (RelA)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_pair_first_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *r = ecs_query(world, {
        .expr = "(*, Tgt)",
        .cache_kind = EcsQueryCacheDefault
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  and_wct      $[this]          ($*'1, Tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_pair_first_wildcard_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *r = ecs_query(world, {
        .expr = "(*, Tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  and_wct      $[this]          ($*'1, Tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";    
    char *plan = ecs_query_plan(r);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_pair_second_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_query_t *r = ecs_query(world, {
        .expr = "(Rel, *)",
        .cache_kind = EcsQueryCacheDefault
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  and_wct      $[this]          (Rel, $*'1)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_pair_second_wildcard_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Rel);

    ecs_query_t *r = ecs_query(world, {
        .expr = "(Rel, *)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect =
    HEAD " 0. [-1,  1]  cache_df     $[this]          (Rel, $*'1)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}

void Plan_0_src_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo(#0)"
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_0_src_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(#0)"
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_0_src_w_sparse(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(#0)"
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_0_src_w_toggle(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);

    ecs_add_id(world, ecs_id(Position), EcsCanToggle);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(#0)"
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_0_src_w_sparse_and_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsSparse);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(#0), Velocity"
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  and          $[this]          (Velocity)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world); 
}

void Plan_0_src_w_toggle_and_component(void) {
    ecs_world_t *world = ecs_mini();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_add_id(world, ecs_id(Position), EcsCanToggle);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Position(#0), Velocity"
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setfix       "
    LINE " 1. [ 0,  2]  setids       "
    LINE " 2. [ 1,  3]  and          $[this]          (Velocity)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world); 
}

void Plan_cached_isa_tgt(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(IsA, Tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  trav         $[this]          (IsA, Tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_isa_tgt_w_self_second(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(IsA, Tgt|self)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = NULL;
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_isa_tgt_no_expr(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair(EcsIsA, Tgt) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  trav         $[this]          (IsA, Tgt)"
    LINE " 1. [ 0,  2]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_isa_tgt_w_self_second_no_expr(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_pair(EcsIsA, Tgt), .second.id = EcsSelf }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = NULL;
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_not_and_uncacheable(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(IsA, Tgt), !Foo",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  trav         $[this]          (IsA, Tgt)"
    LINE " 2. [ 1,  4]  not          "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_optional_and_uncacheable(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(IsA, Tgt), ?Foo",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  trav         $[this]          (IsA, Tgt)"
    LINE " 2. [ 1,  4]  option       "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_not_optional_and_uncacheable(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(IsA, Tgt), !Foo, ?Bar",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  trav         $[this]          (IsA, Tgt)"
    LINE " 2. [ 1,  4]  not          "
    LINE " 3. [ 2,  4]   and          $[this]         (Foo)"
    LINE " 4. [ 2,  5]  end          $[this]          (Foo)"
    LINE " 5. [ 4,  7]  option       "
    LINE " 6. [ 5,  7]   and          $[this]         (Bar)"
    LINE " 7. [ 5,  8]  end          $[this]          (Bar)"
    LINE " 8. [ 7,  9]  yield        "
    LINE "";
    char *plan = ecs_query_plan(q);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_not(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !Bar",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_not_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, !(Bar, *)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_not_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { Bar, .oper = EcsNot }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_not_wildcard_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_pair(Bar, EcsWildcard), .oper = EcsNot }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_optional(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?Bar",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_optional_wildcard(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, ?(Bar, *)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_optional_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { Bar, .oper = EcsOptional }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cached_w_optional_wildcard_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    ecs_query_t *q = ecs_query(world, {
        .terms = {
            { Foo },
            { ecs_pair(Bar, EcsWildcard), .oper = EcsOptional }
        },
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    char *plan = ecs_query_plan(q);

    test_str(NULL, plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cache_plan_childof_parent(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(ChildOf, Tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const ecs_query_t *cq = ecs_query_get_cache_query(q);
    test_assert(cq == NULL);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cache_plan_childof_parent_w_tag(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .expr = "(ChildOf, Tgt), Foo",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  cache        "
        LINE " 2. [ 1,  3]  tree         $[this]          (ChildOf, Tgt)"
        LINE " 3. [ 2,  4]  yield        "
        LINE "";

        char *plan = ecs_query_plan(q);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    {
        const ecs_query_t *cq = ecs_query_get_cache_query(q);
        test_assert(cq != NULL);
        char *plan = ecs_query_plan(cq);
        test_str(NULL, plan);
        ecs_os_free(plan);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cache_plan_childof_parent_written(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .expr = "Foo, (ChildOf, Tgt)",
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Foo)"
    LINE " 2. [ 1,  3]  tree_pre     $[this]          (ChildOf, Tgt)"
    LINE " 3. [ 2,  4]  yield        "
    LINE "";

    const ecs_query_t *cq = ecs_query_get_cache_query(q);
    test_assert(cq != NULL);
    char *plan = ecs_query_plan(cq);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cache_plan_childof_parent_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(Tgt) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  children     $[this]          (ChildOf, Tgt)"
        LINE " 2. [ 1,  3]  yield        "
        LINE "";

        char *plan = ecs_query_plan(q);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    {
        const ecs_query_t *cq = ecs_query_get_cache_query(q);
        test_assert(cq == NULL);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cache_plan_childof_parent_w_tag_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Tgt);
    ECS_TAG(world, Foo);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ ecs_childof(Tgt) }, { Foo }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  cache        "
        LINE " 2. [ 1,  3]  tree         $[this]          (ChildOf, Tgt)"
        LINE " 3. [ 2,  4]  yield        "
        LINE "";

        char *plan = ecs_query_plan(q);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    {
        const ecs_query_t *cq = ecs_query_get_cache_query(q);
        test_assert(cq != NULL);
        char *plan = ecs_query_plan(cq);
        test_str(NULL, plan);
        ecs_os_free(plan);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_cache_plan_childof_parent_written_simple(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Tgt);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo }, { ecs_childof(Tgt) }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  cache        "
        LINE " 2. [ 1,  3]  tree_post    $[this]          (ChildOf, Tgt)"
        LINE " 3. [ 2,  4]  yield        "
        LINE "";

        char *plan = ecs_query_plan(q);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  and          $[this]          (Foo)"
        LINE " 2. [ 1,  3]  tree_pre     $[this]          (ChildOf, Tgt)"
        LINE " 3. [ 2,  4]  yield        "
        LINE "";

        const ecs_query_t *cq = ecs_query_get_cache_query(q);
        test_assert(cq != NULL);
        char *plan = ecs_query_plan(cq);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_up_w_custom_rel(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp, .trav = Rel }},
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  up           $[this]          (Foo)"
    LINE " 2. [ 1,  3]  yield        "
    LINE "";

    char *plan = ecs_query_plan(q);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_up_w_custom_rel_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsUp, .trav = Rel }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    const ecs_query_t *cq = ecs_query_get_cache_query(q);
    test_assert(cq != NULL);

    ecs_log_enable_colors(false);

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  up           $[this]          (Foo)"
        LINE " 2. [ 1,  3]  yield        "
        LINE "";

        char *plan = ecs_query_plan(cq);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    {
        char *plan = ecs_query_plan(q);
        test_str(NULL, plan);
        ecs_os_free(plan);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_self_up_w_custom_rel(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsSelf | EcsUp, .trav = Rel }},
    });

    test_assert(q != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  selfup       $[this]          (Foo)"
    LINE " 2. [ 1,  3]  yield        "
    LINE "";

    char *plan = ecs_query_plan(q);
    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_self_up_w_custom_rel_cached(void) {
    ecs_world_t *world = ecs_mini();

    ECS_TAG(world, Foo);
    ecs_entity_t Rel = ecs_entity(world, { .name = "Rel" });
    ecs_add_id(world, Rel, EcsTraversable);

    ecs_query_t *q = ecs_query(world, {
        .terms = {{ Foo, .src.id = EcsSelf | EcsUp, .trav = Rel }},
        .cache_kind = EcsQueryCacheAuto
    });

    test_assert(q != NULL);

    const ecs_query_t *cq = ecs_query_get_cache_query(q);
    test_assert(cq != NULL);

    ecs_log_enable_colors(false);

    {
        const char *expect = 
        HEAD " 0. [-1,  1]  setids       "
        LINE " 1. [ 0,  2]  selfup       $[this]          (Foo)"
        LINE " 2. [ 1,  3]  yield        "
        LINE "";

        char *plan = ecs_query_plan(cq);
        test_str(expect, plan);
        ecs_os_free(plan);
    }

    {
        char *plan = ecs_query_plan(q);
        test_str(NULL, plan);
        ecs_os_free(plan);
    }

    ecs_query_fini(q);

    ecs_fini(world);
}

void Plan_leading_not_w_match_disabled(void) {
    ecs_world_t *world = ecs_mini();

    ecs_entity(world, { .name = "Foo" });
    ecs_entity(world, { .name = "Bar" });

    ecs_query_t *r = ecs_query(world, {
        .expr = "!Bar, Foo",
        .flags = EcsQueryMatchDisabled
    });

    test_assert(r != NULL);

    ecs_log_enable_colors(false);

    const char *expect = 
    HEAD " 0. [-1,  1]  setids       "
    LINE " 1. [ 0,  2]  and          $[this]          (Foo)"
    LINE " 2. [ 1,  4]  not          "
    LINE " 3. [ 2,  4]   and          $[this]         (Bar)"
    LINE " 4. [ 2,  5]  end          $[this]          (Bar)"
    LINE " 5. [ 4,  6]  yield        "
    LINE "";
    char *plan = ecs_query_plan(r);

    test_str(expect, plan);
    ecs_os_free(plan);

    ecs_query_fini(r);

    ecs_fini(world);
}
