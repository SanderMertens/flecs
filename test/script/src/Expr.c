#include <script.h>
#include <math.h>

static ecs_query_cache_kind_t disable_folding = false;

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Expr_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
    const char *folding_param = test_param("folding");
    if (folding_param) {
        if (!strcmp(folding_param, "disabled")) {
            disable_folding = true;
        } else if (!strcmp(folding_param, "enabled")) {
            // already set to default
        } else {
            printf("unexpected value for folding '%s'\n", folding_param);
        }
    }
}

void Expr_add_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_2_int_literals_twice(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20);

    test_assert(ecs_expr_run(world, "10 + 20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20 - 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 20 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20 * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_u64_t*)v.ptr, 20 * 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 / 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 10 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 20 + 30", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20 + 30);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_3_int_literals_dec_hex_bin(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 0xABCDEF1 + 0b1101", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 0xABCDEF1 + 0b1101);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_3_int_literals_twice(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 20 + 30", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20 + 30);

    test_assert(ecs_expr_run(world, "10 + 20 + 30", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20 + 30);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "30 - 10 - 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, 30 - 10 - 5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 * 5 * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 2 * 5 * 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "40 / 5 / 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 40 / 5 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mod_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 % 3", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_i64_t*)v.ptr, 1);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mod_2_flt_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 % 3.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mod_flt_by_int_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "7.5 % 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 1.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mod_int_by_flt_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "7 % 2.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 2.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mod_negative_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-7.5 % 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, -1.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mod_f32_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_f32_t);
    *(ecs_f32_t*)var->value.ptr = 7.25f;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo % 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f32_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f32_t*)v.ptr, 0.25f);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_mod_flt_by_0_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_f64_t);
    *(ecs_f64_t*)var->value.ptr = 0;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "7.5 % foo", &v, &desc) == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_mod_flt_component_member(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Value(v: f32)"
    LINE "struct Result(v: f32)"
    LINE "a { Value: {7.75} }"
    LINE "b { Result: {a[Value].v % 2} }";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t b = ecs_lookup(world, "b");
    ecs_entity_t result = ecs_lookup(world, "Result");
    const void *ptr = ecs_get_id(world, b, result);
    test_assert(ptr != NULL);
    char *str = ecs_ptr_to_expr(world, result, ptr);
    test_str(str, "{v: 1.75}");
    ecs_os_free(str);

    ecs_fini(world);
}

void Expr_add_no_space(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10+20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_no_space(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20-10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 20 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_no_space(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20/2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(double*)v.ptr, 20 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_no_space(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10*2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_no_space_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "10+foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_sub_no_space_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 10;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "20-foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 20 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_div_no_space_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 2;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "20/foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(double*)v.ptr, 20 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_mul_no_space_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 2;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "10*foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 10 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_add_no_space_var_reverse(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "foo+10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_sub_no_space_var_reverse(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "foo-10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 20 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_sub_space_before_operator(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20 -10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 20 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_space_before_operator_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int64_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$foo -10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 20 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_div_no_space_var_reverse(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "foo/2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(double*)v.ptr, 20 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_mul_no_space_var_reverse(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 10;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "foo*2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 10 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_div_by_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_parse(world, "10 / 0", &desc) == NULL);

    ecs_fini(world);
}

void Expr_div_by_0_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    *(int32_t*)var->value.ptr = 0;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "10 / foo", &v, &desc) == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_mod_by_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_parse(world, "10 % 0", &desc) == NULL);

    ecs_fini(world);
}

void Expr_mod_by_0_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    *(int32_t*)var->value.ptr = 0;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "10 % foo", &v, &desc) == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_int_to_bool(void) {
    ecs_world_t *world = ecs_init();

    bool b = false;
    ecs_value_t v = { .type = ecs_id(ecs_bool_t), .ptr = &b };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_bool_t*)v.ptr, true);

    test_assert(ecs_expr_run(world, "0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_bool_t*)v.ptr, false);

    test_assert(ecs_expr_run(world, "256", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_bool_t*)v.ptr, true);

    ecs_fini(world);
}

void Expr_bool_to_int(void) {
    ecs_world_t *world = ecs_init();

    int32_t i = 0;
    ecs_value_t v = { .type = ecs_id(ecs_i32_t), .ptr = &i };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_i32_t*)v.ptr, 1);

    test_assert(ecs_expr_run(world, "false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_i32_t*)v.ptr, 0);

    ecs_fini(world);
}

void Expr_bool_to_uint(void) {
    ecs_world_t *world = ecs_init();

    uint32_t i = 0;
    ecs_value_t v = { .type = ecs_id(ecs_u32_t), .ptr = &i };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_u32_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_u32_t*)v.ptr, 1);

    test_assert(ecs_expr_run(world, "false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_u32_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_u32_t*)v.ptr, 0);

    ecs_fini(world);
}

void Expr_bool_to_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "true", &v, &desc) == NULL);
    test_uint(e, 0);

    ecs_fini(world);
}

void Expr_float_to_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "2.5", &v, &desc) == NULL);
    test_uint(e, 0);

    ecs_fini(world);
}

void Expr_char(void) {
    ecs_world_t *world = ecs_init();

    char c = 0;
    ecs_value_t v = { .type = ecs_id(ecs_char_t), .ptr = &c };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "'a'", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_char_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_char_t*)v.ptr, 'a');

    test_assert(ecs_expr_run(world, "'\\''", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_char_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_char_t*)v.ptr, '\'');

    test_assert(ecs_expr_run(world, "'\\\\'", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_char_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_char_t*)v.ptr, '\\');

    ecs_fini(world);
}

void Expr_char_to_int(void) {
    ecs_world_t *world = ecs_init();

    int32_t c = 0;
    ecs_value_t v = { .type = ecs_id(ecs_i32_t), .ptr = &c };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "'a'", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i32_t*)v.ptr, 'a');

    test_assert(ecs_expr_run(world, "'\\''", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i32_t*)v.ptr, '\'');

    test_assert(ecs_expr_run(world, "'\\\\'", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i32_t*)v.ptr, '\\');

    ecs_fini(world);
}

void Expr_add_mul_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 20 * 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(uint64_t*)v.ptr, 10 + 20 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_mul_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "50 - 10 * 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 50 - 10 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_mul_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 / 5 * 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 10 / 5 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_div_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 30 / 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_f64_t*)v.ptr, 10 + 30 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_div_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "30 - 10 / 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_f64_t*)v.ptr, 30 - 10 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_div_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20 * 10 / 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_f64_t*)v.ptr, 20 * 10 / 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_add_mul_add_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 * 4 + 6 * 8 + 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 2 * 4 + 6 * 8 + 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_sub_mul_sub_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 * 4 - 6 * 8 - 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, 2 * 4 - 6 * 8 - 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_div_mul_div_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 * 4 / 6 * 8 / 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 2.0 * 4.0 / 6.0 * 8.0 / 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_add_div_add_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 / 4 + 6 / 8 + 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 2.0 / 4.0 + 6.0 / 8.0 + 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_sub_div_sub_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 / 4 - 6 / 8 - 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 2.0 / 4.0 - 6.0 / 8.0 - 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_sub_div_mul_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 / 4 - 6 / 8 * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 2.0 / 4.0 - 6.0 / 8.0 * 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_mul_div_mul_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "2 / 4 * 6 / 8 * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 2.0 / 4.0 * 6.0 / 8.0 * 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_2_flt_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 + 20.0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 10.5 + 20.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_2_flt_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20.5 - 10.0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 20.5 - 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_2_flt_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "20.5 * 10.0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 20.5 * 10.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_2_flt_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 / 2.0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, 10.5 / 2.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_2_int_neg_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-10 + -20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, -10 + -20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_sub_2_int_neg_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-10 - -20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, -10 - -20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_2_int_neg_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-10 * -20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, -10 * -20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_div_2_int_neg_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-10 / -20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(ecs_f64_t*)v.ptr, -10.0 / -20.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_lparen_add_add_rparen_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 * (20 + 30)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 10 * (20 + 30));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_lparen_add_add_add_rparen_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 * (20 + 30 + 40)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 10 * (20 + 30 + 40));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_lparen_add_add_rparen_add_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 * (20 + 30) + 40", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 10 * (20 + 30) + 40);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_lparen_add_add_rparen_mul_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "(20 + 30) * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, (20 + 30) * 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_lparen_add_add_add_rparen_mul_int_literals(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "(20 + 30 + 40) * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, (20 + 30 + 40) * 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_double_paren_add_add(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "((20 + 30))", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, ((20 + 30)));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_double_paren_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "((20))", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, ((20)));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_lparen_add_add_rparen_mul_lparen_add_add_rparen(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "(10 + 20) * (20 + 30)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, (10 + 20) * (20 + 30));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_float_result_add_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    float value = 0;
    ecs_value_t v = {
        .type = ecs_id(ecs_f32_t),
        .ptr = &value
    };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f32_t));
    test_assert(v.ptr != NULL);
    test_flt(value, 10 + 20);

    ecs_fini(world);
}

void Expr_struct_result_implicit_members(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    Position v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{5 + 5, 10 + 10}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);

    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.x, 10);
    test_uint(v.y, 20);

    ecs_fini(world);
}

void Expr_struct_result_explicit_members(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    Position v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{x: 5 + 5, y: 10 + 10}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.x, 10);
    test_uint(v.y, 20);

    ecs_fini(world);
}

void Expr_struct_result_explicit_members_reverse(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    Position v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{y: 5 + 5, x: 10 + 10}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.y, 10);
    test_uint(v.x, 20);

    ecs_fini(world);
}

void Expr_struct_result_nested_implicit_members(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t point = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t line = ecs_struct(world, {
        .members = {
            {"start", point},
            {"stop", point}
        }
    });

    Line v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{{5 + 5, 10 + 10}, {10 + 20, 20 + 20}}", 
        &(ecs_value_t){
            .type = line, .ptr = &v
        }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.start.x, 10);
    test_uint(v.start.y, 20);
    test_uint(v.stop.x, 30);
    test_uint(v.stop.y, 40);

    ecs_fini(world);
}

void Expr_struct_result_nested_explicit_members(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t point = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t line = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", point},
            {"stop", point}
        }
    });

    Line v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, 
        "{start: {x: 5 + 5, y: 10 + 10}, stop: {x: 10 + 20, y: 20 + 20}}", 
        &(ecs_value_t){
            .type = line, .ptr = &v
        }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.start.x, 10);
    test_uint(v.start.y, 20);
    test_uint(v.stop.x, 30);
    test_uint(v.stop.y, 40);

    ecs_fini(world);
}

void Expr_struct_result_nested_explicit_members_reverse(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t point = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t line = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", point},
            {"stop", point}
        }
    });

    Line v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, 
        "{stop: {x: 5 + 5, y: 10 + 10}, start: {x: 10 + 20, y: 20 + 20}}", 
        &(ecs_value_t){
            .type = line, .ptr = &v
        }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.stop.x, 10);
    test_uint(v.stop.y, 20);
    test_uint(v.start.x, 30);
    test_uint(v.start.y, 40);

    ecs_fini(world);
}

void Expr_struct_result_nested_explicit_dotmembers(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t point = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t line = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", point},
            {"stop", point}
        }
    });

    Line v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, 
        "{stop.x: 5 + 5, start.x: 10 + 10, stop.y: 10 + 20, start.y: 20 + 20}", 
        &(ecs_value_t){
            .type = line, .ptr = &v
        }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.stop.x, 10);
    test_uint(v.stop.y, 30);
    test_uint(v.start.x, 20);
    test_uint(v.start.y, 40);

    ecs_fini(world);
}

void Expr_struct_result_add_2_int_literals(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t value;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{10 + 20}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.value, 10 + 20);

    ecs_fini(world);
}

void Expr_struct_result_add_2_2_fields_int_literals(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{10 + 20, 20 + 30}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.x, 10 + 20);
    test_uint(v.y, 20 + 30);

    ecs_fini(world);
}

void Expr_struct_result_add_3_int_literals(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t value;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{10 + 20 + 30}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.value, 10 + 20 + 30);

    ecs_fini(world);
}

void Expr_struct_result_lparen_int_rparen(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t value;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{(10)}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.value, 10);

    ecs_fini(world);
}

void Expr_add_to_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    *(int32_t*)var->value.ptr = 10;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "foo + 20", &v, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_int(*(int32_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_add_var_to(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    *(int32_t*)var->value.ptr = 10;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "20 + foo", &v, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_int(*(int32_t*)v.ptr, 20 + 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_member(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_struct(world, {
        .entity = ecs_id(PositionI),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "y", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", PositionI);
    *(PositionI*)var->value.ptr = (PositionI){10, 20};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.x", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.y", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_member_w_dtor_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *name;
        int32_t count;
    } Label;

    ecs_entity_t ecs_id(Label) = ecs_struct(world, {
        .members = {
            {"name", ecs_id(ecs_string_t)},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(vars, "foo", Label);
    Label *label = var->value.ptr;
    label->name = ecs_os_strdup("hello");
    label->count = 42;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    int i;
    for (i = 0; i < 3; i ++) {
        {
            ecs_value_t v = {0};
            const char *ptr = ecs_expr_run(world, "foo.count", &v, &desc);
            test_assert(ptr != NULL);
            test_assert(!ptr[0]);
            test_uint(v.type, ecs_id(ecs_i32_t));
            test_int(*(ecs_i32_t*)v.ptr, 42);
            ecs_ptr_free(world, v.type, v.ptr);
        }
        {
            ecs_value_t v = {0};
            const char *ptr = ecs_expr_run(world, "foo.name", &v, &desc);
            test_assert(ptr != NULL);
            test_assert(!ptr[0]);
            test_uint(v.type, ecs_id(ecs_string_t));
            test_str(*(char**)v.ptr, "hello");
            test_assert(*(char**)v.ptr != label->name);
            ecs_ptr_free(world, v.type, v.ptr);
        }
        test_str(label->name, "hello");
        test_int(label->count, 42);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_member_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Line) = ecs_struct(world, {
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", Line);
    *(Line*)var->value.ptr = (Line){{10, 20}, {30, 40}};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.start.x", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.start.y", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.stop.x", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 30);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.stop.y", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 40);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t array = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "array" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", array);
    ((int*)var->value.ptr)[0] = 10;
    ((int*)var->value.ptr)[1] = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_out_of_range(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t array = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "array" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", array);
    ((int*)var->value.ptr)[0] = 10;
    ((int*)var->value.ptr)[1] = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo[2]", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo[1000000]", &v, &desc) == NULL);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_element_on_non_collection(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "10[0]", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "true[0]", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "\"foo\"[0]", &v, &desc) == NULL);
    }

    ecs_fini(world);
}

void Expr_var_element_w_var_index(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t array = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "array" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", array);
    ((int*)var->value.ptr)[0] = 10;
    ((int*)var->value.ptr)[1] = 20;

    ecs_script_var_t *index = ecs_script_vars_define(
        vars, "i", ecs_i32_t);

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        *(ecs_i32_t*)index->value.ptr = 0;
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "$foo[$i]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        *(ecs_i32_t*)index->value.ptr = 1;
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "$foo[$i]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_w_i64_var_index(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t array = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "array" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", array);
    ((int*)var->value.ptr)[0] = 10;
    ((int*)var->value.ptr)[1] = 20;

    ecs_script_var_t *index = ecs_script_vars_define(
        vars, "i", ecs_i64_t);
    *(ecs_i64_t*)index->value.ptr = 1;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    ecs_value_t v = {0};
    const char *ptr = ecs_expr_run(world, "$foo[$i]", &v, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)v.ptr, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_member_element_w_var_member_index(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t values[2];
        int32_t index;
        int32_t next;
    } Foo;

    ecs_entity_t ecs_id(Foo) = ecs_struct(world, {
        .members = {
            {"values", ecs_id(ecs_i32_t), .count = 2},
            {"index", ecs_id(ecs_i32_t)},
            {"next", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", Foo);
    *((Foo*)var->value.ptr) = (Foo){{10, 20}, 1, 1};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    ecs_value_t v = {0};
    const char *ptr = ecs_expr_run(world, "$foo.values[$foo.index]", &v, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)v.ptr, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_vector_member_element_w_var_member_index(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_vec_t values;
        int32_t index;
        int32_t next;
    } Foo;

    ecs_entity_t ecs_id(IntVec) = ecs_vector(world, {
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t ecs_id(Foo) = ecs_struct(world, {
        .members = {
            {"values", ecs_id(IntVec)},
            {"index", ecs_id(ecs_i32_t)},
            {"next", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", Foo);
    Foo *foo = var->value.ptr;
    ecs_vec_init_t(NULL, &foo->values, int32_t, 2);
    ecs_vec_set_count_t(NULL, &foo->values, int32_t, 2);
    int32_t *array = ecs_vec_first(&foo->values);
    array[0] = 10;
    array[1] = 20;
    foo->index = 1;
    foo->next = 1;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    ecs_value_t v = {0};
    const char *ptr = ecs_expr_run(world, "$foo.values[$foo.index]", &v, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(ecs_i32_t*)v.ptr, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_element(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ints = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t arrays = ecs_array(world, {
        .type = ints,
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", arrays);

    typedef int32_t Ints[2];
    Ints value[] = {{10, 20}, {30, 40}, {50, 60}};
    ecs_os_memcpy(var->value.ptr, value, sizeof(value));

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[0][0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[0][1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[1][0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 30);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[1][1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 40);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_member_element(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x[2];
        int32_t y[2];
    } Points;

    ecs_entity_t Ints = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t ecs_id(Points) = ecs_struct(world, {
        .members = {
            {"x", Ints },
            {"y", Ints }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", Points);
    *((Points*)var->value.ptr) = (Points){{10, 20}, {30, 40}};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.x[0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.x[1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.y[0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 30);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.y[1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 40);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_member_element_inline(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x[2];
        int32_t y[2];
    } Points;

    ecs_entity_t ecs_id(Points) = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t), .count = 2},
            {"y", ecs_id(ecs_i32_t), .count = 2}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", Points);
    *((Points*)var->value.ptr) = (Points){{10, 20}, {30, 40}};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.x[0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.x[1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.y[0]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 30);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo.y[1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 40);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t array = ecs_array(world, {
        .type = ecs_id(Point),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", array);
    ((Point*)var->value.ptr)[0] = (Point){10, 20};
    ((Point*)var->value.ptr)[1] = (Point){30, 40};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[0].x", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[0].y", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[1].x", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 30);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[1].y", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 40);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_bool_cond_and_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true && true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true && false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false && true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false && false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_cond_or_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true || true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true || false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false || true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false || false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_int_cond_and_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 && 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 && 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "0 && 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "0 && 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_int_cond_or_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 || 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 || 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "0 || 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "0 || 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_cond_and_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true && 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true && 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false && 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false && 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_int_cond_and_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 && true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 && false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "0 && true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "0 && false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_cond_or_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true || 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true || 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false || 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false || 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_int_cond_or_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 || true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 || false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "0 || true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "0 || false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_and_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "false && 10 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "0 && 10 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "1 > 2 && 10 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_or_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true || 10 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 || 10 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "2 > 1 || 10 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_chained_short_circuit(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(
        world, "false && 10 / (1 - 1) > 1 && 20 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(
        world, "true || 10 / (1 - 1) > 1 || 20 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(
        world, "true || 10 / (1 - 1) > 1 && 20 / (1 - 1) > 1", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(
        world, "(false && 10 / (1 - 1) > 1) || (false && 20 / (1 - 1) > 1)",
        &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_no_short_circuit_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true && 10 / (1 - 1) > 1", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "false || 10 / (1 - 1) > 1", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_cond_eq_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true == true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true == false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false == true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false == false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_eq_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 == 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 == 20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "10 == 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "0 == 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_eq_enum(void) {
    ecs_world_t *world = ecs_init();

    ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, 
            {"Green"}, 
            {"Blue"}
        }
    });

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, 
            {"Green"}, 
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        *(Color*)x_var->value.ptr = Red;
        *(Color*)y_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x == $y", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        *(Color*)y_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x == $y", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        *(Color*)y_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x == $y", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x == 0", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x == 0", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x == 0", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x == 1", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x == 1", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x == 1", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x == 2", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x == 2", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x == 2", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_eq_enum_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "x == Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "x == Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_eq_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "\"foo\" == \"foo\"", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "\"foo\" == \"bar\"", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_eq_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "flecs.core == flecs.core", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "flecs.core == flecs", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "flecs.core == 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_neq_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true != true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "true != false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false != true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false != false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_neq_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 != 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "10 != 20", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 != 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "0 != 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_neq_enum(void) {
    ecs_world_t *world = ecs_init();

    ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, 
            {"Green"}, 
            {"Blue"}
        }
    });

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, 
            {"Green"}, 
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        *(Color*)x_var->value.ptr = Red;
        *(Color*)y_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x != $y", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        *(Color*)y_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x != $y", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        *(Color*)y_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x != $y", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x != 0", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x != 0", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x != 0", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x != 1", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x != 1", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    {
        *(Color*)x_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x != 1", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Red;
        test_assert(ecs_expr_run(world, "$x != 2", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Green;
        test_assert(ecs_expr_run(world, "$x != 2", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
    }

    {
        *(Color*)x_var->value.ptr = Blue;
        test_assert(ecs_expr_run(world, "$x != 2", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
    }

    ecs_script_vars_fini(vars);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_neq_enum_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "x != Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "x != Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_neq_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "\"foo\" != \"foo\"", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "\"foo\" != \"bar\"", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_neq_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "flecs.core != flecs.core", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "flecs.core != flecs", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "flecs.core != 0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_eq_bool_int(void) {
    ecs_world_t *world = ecs_init();

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "true == 1", &v, NULL) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(*(bool*)v.ptr == true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "true == 2", &v, NULL) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(*(bool*)v.ptr == true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "true == 0", &v, NULL) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(*(bool*)v.ptr == false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "false == 1", &v, NULL) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(*(bool*)v.ptr == false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "false == 2", &v, NULL) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(*(bool*)v.ptr == false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "false == 0", &v, NULL) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(*(bool*)v.ptr == true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_cond_eq_int_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};

    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "1 == 1.0", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "1 == 0.0", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "0 == 0.0", &v, NULL) == NULL);

    test_assert(ecs_expr_run(world, "1 != 1.0", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "1 != 0.0", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "0 != 0.0", &v, NULL) == NULL);

    ecs_fini(world);
}

void Expr_cond_eq_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};

    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "1.5 == 1.5", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "1.5 == 0.5", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "1.5 != 1.5", &v, NULL) == NULL);
    test_assert(ecs_expr_run(world, "1.5 != 0.5", &v, NULL) == NULL);

    ecs_fini(world);
}

void Expr_cond_eq_cond_and(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true == true && false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true == true && false);

    test_assert(ecs_expr_run(world, "true && false == false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true && false == false);

    test_assert(ecs_expr_run(world, "true && true == true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true && true == true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_eq_cond_or(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true == true || false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true == true || false);

    test_assert(ecs_expr_run(world, "true || false == false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true || false == false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gt_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true > false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true > true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false > true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false > false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gt_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 > 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 > 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5 > 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5 > 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gt_flt(void) {
        ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 > 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10.5 > 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5.5 > 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5.5 > 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gt_enum(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Blue;
    *(Color*)y_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "$x > $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Green;
    *(Color*)y_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "$x > $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_gt_enum_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "x > Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Red;
    test_assert(ecs_expr_run(world, "x > Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_gteq_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true >= false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "true >= true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false >= true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false >= false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gteq_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 >= 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10 >= 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5 >= 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5 >= 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gteq_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 >= 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "10.5 >= 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5.5 >= 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5.5 >= 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gteq_enum(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Green;
    *(Color*)y_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "$x >= $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Red;
    *(Color*)y_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "$x >= $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_gteq_enum_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "x >= Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Red;
    test_assert(ecs_expr_run(world, "x >= Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_lt_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true < false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "true < true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "false < true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false < false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_lt_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 < 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "10 < 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5 < 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5 < 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_lt_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 < 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "10.5 < 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "5.5 < 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5.5 < 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_lt_enum(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Red;
    *(Color*)y_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "$x < $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Blue;
    *(Color*)y_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "$x < $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_lt_enum_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Red;
    test_assert(ecs_expr_run(world, "x < Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "x < Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_lteq_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true <= false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "true <= true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false <= true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "false <= false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_lteq_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 <= 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "10 <= 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5 <= 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5 <= 5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_lteq_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10.5 <= 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "10.5 <= 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5.5 <= 10.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "5.5 <= 5.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_lteq_enum(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Blue;
    *(Color*)y_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "$x <= $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Blue;
    *(Color*)y_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "$x <= $y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_lteq_enum_literal(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"},
            {"Green"},
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", Color);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    *(Color*)x_var->value.ptr = Green;
    test_assert(ecs_expr_run(world, "x <= Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    *(Color*)x_var->value.ptr = Blue;
    test_assert(ecs_expr_run(world, "x <= Green", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_cond_gt_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    test_assert(a < b);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    test_assert(ecs_expr_run(world, "b > a", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "a > b", &v, &desc) != NULL);
    test_bool(*(bool*)v.ptr, false);

    test_assert(ecs_expr_run(world, "a < b", &v, &desc) != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "a >= a", &v, &desc) != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(world, "b <= a", &v, &desc) != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_cond_gt_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "\"a\" > \"b\"", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "\"a\" <= \"b\"", &v, &desc) == NULL);
    }

    ecs_fini(world);
}

void Expr_cond_gt_large_uint_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    test_assert(ecs_expr_run(
        world, "18446744069414584320 > true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);

    test_assert(ecs_expr_run(
        world, "18446744069414584320 < true", &v, &desc) != NULL);
    test_bool(*(bool*)v.ptr, false);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_min_lparen_int_rparen(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-(10)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, -10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_min_lparen_int_add_int_rparen(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-(10 + 20)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, -30);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_min_number_hex(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "0xABCDEF9", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, 0xABCDEF9);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_min_number_bin(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "0b10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, 0b10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_number_hex_w_fraction(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "0x1.8", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_number_bin_w_fraction(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "0b1.1", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_min_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_u64_t);
    *(ecs_u64_t*)var->value.ptr = 10;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars };
    test_assert(ecs_expr_run(world, "-foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_i64_t*)v.ptr, -10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_min_lparen_int_rparen_to_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_i64_t vi = 0;
    ecs_value_t v = { .type = ecs_id(ecs_i64_t), .ptr = &vi };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "-(10)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(vi, -10);

    ecs_fini(world);
}

void Expr_min_lparen_int_rparen_to_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_i32_t vi = 0;
    ecs_value_t v = { .type = ecs_id(ecs_i32_t), .ptr = &vi };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };;
    test_assert(ecs_expr_run(world, "-(10)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(vi, -10);

    ecs_fini(world);
}

void Expr_min_var_add(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(ecs_i64_t*)var->value.ptr = 10;

    int64_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "-foo + 5", &(ecs_value_t){
        .type = ecs_id(ecs_i64_t), .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v, -5);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_min_var_sub(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(ecs_i64_t*)var->value.ptr = 10;

    int64_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "-foo - 5", &(ecs_value_t){
        .type = ecs_id(ecs_i64_t), .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v, -15);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_min_var_mul(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(ecs_i64_t*)var->value.ptr = 10;

    int64_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "-foo * 5", &(ecs_value_t){
        .type = ecs_id(ecs_i64_t), .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v, -50);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_min_var_div(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(ecs_i64_t*)var->value.ptr = 10;

    int64_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "-foo / 5", &(ecs_value_t){
        .type = ecs_id(ecs_i64_t), .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v, -2);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_struct_w_min_var(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t value;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(ecs_i64_t*)var->value.ptr = 10;

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{-foo}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.value, -10);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_struct_w_min_lparen_int_rparen(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t value;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{-(10)}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.value, -10);

    ecs_fini(world);
}

void Expr_struct_w_min_lparen_var_rparen(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t value;
    } Mass;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"value", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_u64_t);
    *(ecs_u64_t*)var->value.ptr = 10;

    Mass v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{-(foo)}", &(ecs_value_t){
        .type = t, .ptr = &v
    }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_uint(v.value, -10);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_not_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "!false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);
    
    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "!true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_not_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "!0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "!10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_not_paren_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "!(0)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "!(10)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_not_paren_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "!(10 - 10)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "!(5 + 5)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_not_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(var != NULL);
    *(int32_t*)var->value.ptr = 10;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "!foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_uint(*(bool*)v.ptr, false);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_os_zeromem(&v);

    *(int32_t*)var->value.ptr = 0;
    test_assert(ecs_expr_run(world, "!foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_uint(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_shift_left_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "1 << 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 1 << 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_shift_right_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "4 >> 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 4 >> 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_shift_left_int_add_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "1 << 2 + 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 1 << (2 + 10));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_shift_left_int_mul_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "1 << 2 * 10", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 1 << 2 * 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_int_shift_left_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 1 << 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, (10 + 1) << 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_int_shift_left_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 * 1 << 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 10 * 1 << 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_add_int_shift_left_int_add_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 + 1 << 2 + 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, (10 + 1) << (2 + 2));
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_mul_int_shift_left_int_mul_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "10 * 1 << 2 * 2", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_i64_t*)v.ptr, 10 * 1 << 2 * 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, foo);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_0_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "#0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_path_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, foo);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_root_lookup_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "#0.lookup(\"foo\")", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, foo);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_root_lookup_func_not_found(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "#0.lookup(\"bar\")", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_root_lookup_func_w_entity_arg(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    test_assert(
        ecs_expr_run(world, "#0.lookup(foo)", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_entity_lookup_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.lookup(\"foo\")", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, foo);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_lookup_func_w_path(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t bar = ecs_entity(world, { .name = "parent.foo.bar" });
    test_assert(bar != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.lookup(\"foo.bar\")", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, bar);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_lookup_func_not_found(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.lookup(\"bar\")", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_lookup_func_w_entity_arg(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    test_assert(
        ecs_expr_run(world, "parent.lookup(parent.foo)", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_entity_parent_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.parent()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, parent);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_name_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.name()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "foo");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_has_func(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Velocity);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    test_assert(e != 0);

    ecs_add(world, e, Position);

    {
        ecs_value_t v = {0};
        ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
        test_assert(ecs_expr_run(world, "e.has(Position)", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
        test_assert(ecs_expr_run(world, "e.has(Velocity)", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_entity_has_func_w_pair(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);
    ECS_TAG(world, Pears);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    test_assert(e != 0);

    ecs_add_pair(world, e, Likes, Apples);

    {
        ecs_value_t v = {0};
        ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
        test_assert(ecs_expr_run(world, "e.has(flecs.script.core.pair(Likes, Apples))", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
        test_assert(ecs_expr_run(world, "e.has(flecs.script.core.pair(Likes, Pears))", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_entity_has_func_w_pair_pair_invalid(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Likes);
    ECS_TAG(world, Apples);
    ECS_TAG(world, Pears);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    test_assert(e != 0);

    ecs_add_pair(world, e, Likes, Apples);

    {
        ecs_value_t v = {0};
        ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
        ecs_log_set_level(-4);
        test_assert(ecs_expr_run(world, 
            "e.has(flecs.script.core.pair(flecs.script.core.pair(Likes, Apples), Pears))", 
            &v, &desc) == NULL);
    }

    ecs_fini(world);
}

void Expr_entity_doc_name_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);
    ecs_doc_set_name(world, foo, "FooName");
    ecs_doc_set_uuid(world, foo, "FooUuid");
    ecs_doc_set_brief(world, foo, "FooBrief");
    ecs_doc_set_detail(world, foo, "FooDetail");
    ecs_doc_set_link(world, foo, "FooLink");
    ecs_doc_set_color(world, foo, "FooColor");

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.doc_name()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "FooName");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_doc_uuid_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);
    ecs_doc_set_name(world, foo, "FooName");
    ecs_doc_set_uuid(world, foo, "FooUuid");
    ecs_doc_set_brief(world, foo, "FooBrief");
    ecs_doc_set_detail(world, foo, "FooDetail");
    ecs_doc_set_link(world, foo, "FooLink");
    ecs_doc_set_color(world, foo, "FooColor");

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.doc_uuid()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "FooUuid");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_doc_brief_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);
    ecs_doc_set_name(world, foo, "FooName");
    ecs_doc_set_uuid(world, foo, "FooUuid");
    ecs_doc_set_brief(world, foo, "FooBrief");
    ecs_doc_set_detail(world, foo, "FooDetail");
    ecs_doc_set_link(world, foo, "FooLink");
    ecs_doc_set_color(world, foo, "FooColor");

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.doc_brief()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "FooBrief");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_doc_detail_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);
    ecs_doc_set_name(world, foo, "FooName");
    ecs_doc_set_uuid(world, foo, "FooUuid");
    ecs_doc_set_brief(world, foo, "FooBrief");
    ecs_doc_set_detail(world, foo, "FooDetail");
    ecs_doc_set_link(world, foo, "FooLink");
    ecs_doc_set_color(world, foo, "FooColor");

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.doc_detail()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "FooDetail");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_doc_link_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);
    ecs_doc_set_name(world, foo, "FooName");
    ecs_doc_set_uuid(world, foo, "FooUuid");
    ecs_doc_set_brief(world, foo, "FooBrief");
    ecs_doc_set_detail(world, foo, "FooDetail");
    ecs_doc_set_link(world, foo, "FooLink");
    ecs_doc_set_color(world, foo, "FooColor");

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.doc_link()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "FooLink");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_doc_color_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);
    ecs_doc_set_name(world, foo, "FooName");
    ecs_doc_set_uuid(world, foo, "FooUuid");
    ecs_doc_set_brief(world, foo, "FooBrief");
    ecs_doc_set_detail(world, foo, "FooDetail");
    ecs_doc_set_link(world, foo, "FooLink");
    ecs_doc_set_color(world, foo, "FooColor");

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.doc_color()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "FooColor");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_path_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.path()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "parent.foo");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_chain_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.parent().name()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "parent");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_var_parent_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t child = ecs_entity(world, { .name = "parent.child" });
    test_assert(child != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(var != NULL);
    *(ecs_entity_t*)var->value.ptr = child;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo.parent()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, parent);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_name_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t child = ecs_entity(world, { .name = "parent.child" });
    test_assert(child != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(var != NULL);
    *(ecs_entity_t*)var->value.ptr = child;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo.name()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "child");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_doc_name_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t child = ecs_entity(world, { .name = "parent.child" });
    test_assert(child != 0);
    ecs_doc_set_name(world, child, "ChildDoc");

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(var != NULL);
    *(ecs_entity_t*)var->value.ptr = child;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo.doc_name()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "ChildDoc");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_chain_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t child = ecs_entity(world, { .name = "parent.child" });
    test_assert(child != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(var != NULL);
    *(ecs_entity_t*)var->value.ptr = child;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo.parent().name()", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    test_str(*(char**)v.ptr, "parent");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

static ecs_entity_t func_function = 0;
static void *func_ctx = NULL;

static void func_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    *(ecs_i32_t*)result->ptr = 10;
    func_function = ctx->function;
    func_ctx = ctx->ctx;
}

static void func_1_arg_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    test_int(argc, 1);
    test_assert(argv != NULL);

    *(ecs_i32_t*)result->ptr = *(int32_t*)argv[0].ptr;
    func_function = ctx->function;
    func_ctx = ctx->ctx;
}

static void func_2_args_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    test_int(argc, 2);
    test_assert(argv != NULL);

    *(ecs_i32_t*)result->ptr = 
        *(int32_t*)argv[0].ptr +
        *(int32_t*)argv[1].ptr;

    func_function = ctx->function;
    func_ctx = ctx->ctx;
}

static void i64_method_1_arg_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    test_int(argc, 1);
    test_assert(argv != NULL);

    *(ecs_i64_t*)result->ptr = 
        *(int64_t*)argv[0].ptr +
        *(int64_t*)argv[1].ptr;
    func_function = ctx->function;
    func_ctx = ctx->ctx;
}

static void func_1_position_arg_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    test_int(argc, 1);
    test_assert(argv != NULL);

    Position *p = argv[0].ptr;

    *(ecs_i32_t*)result->ptr = p->x + p->y;
    func_function = ctx->function;
    func_ctx = ctx->ctx;
}

static void func_1_array_arg_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result) 
{
    test_assert(result != NULL);
    test_int(argc, 1);
    test_assert(argv != NULL);

    typedef int32_t Ints[2];

    Ints *p = argv[0].ptr;

    *(ecs_i32_t*)result->ptr = (*p)[0] + (*p)[1];
    func_function = ctx->function;
    func_ctx = ctx->ctx;
}

void Expr_root_func_void_return(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .callback = func_callback
    });
    test_assert(func != 0);

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    const char *ptr = ecs_expr_run(
        world, "func()", &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr == NULL);

    ecs_fini(world);
}

void Expr_root_func(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .callback = func_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func()", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 10);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_scoped_func(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .parent = ecs_entity(world, { .name = "parent" }),
        .return_type = ecs_id(ecs_i32_t),
        .callback = func_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.func()",
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 10);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_w_1_arg(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) }
        },
        .callback = func_1_arg_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func(10)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 10);

    test_assert(ecs_expr_run(world, "func(20)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 20);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_w_1_arg_expr(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) }
        },
        .callback = func_1_arg_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func(10 + 20)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 30);

    test_assert(ecs_expr_run(world, "func(20 + 30)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 50);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_w_2_args(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t) }
        },
        .callback = func_2_args_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func(10, 20)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 30);

    test_assert(ecs_expr_run(world, "func(20, 30)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 50);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_w_enum_arg(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t color = ecs_enum(world, {
        .constants = {
            {"Red"}, 
            {"Green"}, 
            {"Blue"}
        }
    });

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = color,
        .params = {
            { "a", color }
        },
        .callback = func_1_arg_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func(Red)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 0);

    test_assert(ecs_expr_run(world, "func(Green)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 1);

    test_assert(ecs_expr_run(world, "func(Blue)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 2);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_w_struct_arg(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { .name = "x", .type = ecs_id(ecs_f32_t) },
            { .name = "y", .type = ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(Position) }
        },
        .callback = func_1_position_arg_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func({10, 20})", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 30);

    test_assert(ecs_expr_run(world, "func({30, 40})", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 70);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_w_array_arg(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    typedef int32_t Ints[2];

    ECS_COMPONENT(world, Ints);

    ecs_array(world, {
        .entity = ecs_id(Ints),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_entity_t func = ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(Ints) }
        },
        .callback = func_1_array_arg_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "func([10, 20])", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 30);

    test_assert(ecs_expr_run(world, "func([30, 40])", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 70);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

void Expr_root_func_mismatching_args(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_function(world, {
        .name = "func",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            { "a", ecs_id(ecs_i32_t) },
            { "b", ecs_id(ecs_i32_t) }
        },
        .callback = func_2_args_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_log_set_level(-4);

    test_assert(ecs_expr_run(world, "func(10)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) == NULL);

    test_assert(ecs_expr_run(world, "func(10, 20, 30)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) == NULL);

    ecs_fini(world);
}

void Expr_method_w_1_arg(void) {
    ecs_world_t *world = ecs_init();

    int ctx;

    ecs_entity_t func = ecs_method(world, {
        .name = "add",
        .parent = ecs_id(ecs_i64_t),
        .return_type = ecs_id(ecs_i64_t),
        .params = {
            { "a", ecs_id(ecs_i64_t) },
        },
        .callback = i64_method_1_arg_callback,
        .ctx = &ctx
    });

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "(10).add(20)", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 30);

    test_assert(ecs_expr_run(world, "(20).add(30))",
        &ecs_value_ptr(ecs_i32_t, &v), &desc) != NULL);
    test_int(v, 50);

    test_assert(func_function == func);
    test_assert(func_ctx == &ctx);

    ecs_fini(world);
}

static void fn_sum_i32(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    int32_t *v = argv[0].ptr;

    ((double*)result->ptr)[0] = 0;
    for (int32_t i = 0; i < elem_count; i ++) {
        ((double*)result->ptr)[0] += v[i];
    }
}

static void fn_sum_i64(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    int64_t *v = argv[0].ptr;

    ((double*)result->ptr)[0] = 0;
    for (int32_t i = 0; i < elem_count; i ++) {
        ((double*)result->ptr)[0] += v[i];
    }
}

static void fn_sum_f32(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    float *v = argv[0].ptr;

    ((double*)result->ptr)[0] = 0;
    for (int32_t i = 0; i < elem_count; i ++) {
        ((double*)result->ptr)[0] += v[i];
    }
}

static void fn_sum_f64(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    double *v = argv[0].ptr;

    ((double*)result->ptr)[0] = 0;
    for (int32_t i = 0; i < elem_count; i ++) {
        ((double*)result->ptr)[0] += v[i];
    }
}

void Expr_vector_func_sum_w_int_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "sum(20)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 20);

    test_assert(ecs_expr_run(world, "sum(30)",
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_float_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "sum(10.5)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_assert(v == 10.5);

    test_assert(ecs_expr_run(world, "sum(0.5)",
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_assert(v == 0.5);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(var != NULL);
    *(int32_t*)var->value.ptr = 20;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 20);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    test_assert(var != NULL);
    *(int64_t*)var->value.ptr = 20;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 20);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_int_literal_no_int_callback(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "sum(20)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 20);

    test_assert(ecs_expr_run(world, "sum(30)",
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_i32_no_int_callback(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(var != NULL);
    *(int32_t*)var->value.ptr = 20;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 20);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_i64_no_int_callback(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    test_assert(var != NULL);
    *(int64_t*)var->value.ptr = 20;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 20);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(var != NULL);
    ((Position*)var->value.ptr)->x = 10;
    ((Position*)var->value.ptr)->y = 20;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 30);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_array(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_entity_t ecs_id(IntVec) = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 3
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", IntVec);
    test_assert(var != NULL);
    int32_t *array = var->value.ptr;
    array[0] = 10;
    array[1] = 20;
    array[2] = 30;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 60);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_sum_w_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_sum_i32,
            [EcsI64] = fn_sum_i64,
            [EcsF32] = fn_sum_f32,
            [EcsF64] = fn_sum_f64
        }
    });

    test_assert(func != 0);

    ecs_entity_t ecs_id(IntVec) = ecs_vector(world, {
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", IntVec);
    test_assert(var != NULL);
    ecs_vec_t *vec = var->value.ptr;
    ecs_vec_init_t(NULL, vec, int32_t, 3);
    ecs_vec_set_count_t(NULL, vec, int32_t, 3);
    int32_t *array = ecs_vec_first(vec);
    array[0] = 10;
    array[1] = 20;
    array[2] = 30;

    double v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "sum(foo)", 
        &ecs_value_ptr(ecs_f64_t, &v), &desc) != NULL);
    test_int(v, 60);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

static void fn_add_i32(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    int32_t *a = argv[0].ptr;
    int32_t *b = argv[1].ptr;
    int32_t *r = result->ptr;

    for (int32_t i = 0; i < elem_count; i ++) {
        r[i] = a[i] + b[i];
    }
}

static void fn_add_i64(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    int64_t *a = argv[0].ptr;
    int64_t *b = argv[1].ptr;
    int64_t *r = result->ptr;

    for (int32_t i = 0; i < elem_count; i ++) {
        r[i] = a[i] + b[i];
    }
}

static void fn_add_f32(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    float *a = argv[0].ptr;
    float *b = argv[1].ptr;
    float *r = result->ptr;

    for (int32_t i = 0; i < elem_count; i ++) {
        r[i] = a[i] + b[i];
    }
}

static void fn_add_f64(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result,
    int32_t elem_count)
{
    double *a = argv[0].ptr;
    double *b = argv[1].ptr;
    double *r = result->ptr;

    for (int32_t i = 0; i < elem_count; i ++) {
        r[i] = a[i] + b[i];
    }
}

void Expr_vector_func_add_w_int_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "add(10, 20)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)v.ptr, 30);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_vector_func_add_w_float_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "add(1.5, 2.5)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_f64_t));
    test_int(*(double*)v.ptr, 4);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_vector_func_add_w_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(foo_var != NULL);
    *(int32_t*)foo_var->value.ptr = 10;

    ecs_script_var_t *bar_var = ecs_script_vars_define(
        vars, "bar", ecs_i32_t);
    test_assert(bar_var != NULL);
    *(int32_t*)bar_var->value.ptr = 20;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, bar)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 30);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    test_assert(foo_var != NULL);
    *(int64_t*)foo_var->value.ptr = 10;

    ecs_script_var_t *bar_var = ecs_script_vars_define(
        vars, "bar", ecs_i64_t);
    test_assert(bar_var != NULL);
    *(int64_t*)bar_var->value.ptr = 20;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, bar)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)v.ptr, 30);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_i32_w_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(foo_var != NULL);
    *(int32_t*)foo_var->value.ptr = 10;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, 20)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)v.ptr, 30);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_i64_w_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    test_assert(foo_var != NULL);
    *(int64_t*)foo_var->value.ptr = 10;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, 20)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_i64_t));
    test_int(*(int64_t*)v.ptr, 30);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_f32_w_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "foo", ecs_f32_t);
    test_assert(foo_var != NULL);
    *(ecs_f32_t*)foo_var->value.ptr = 1.5;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, 0.5)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_f32_t));
    test_int(*(ecs_f32_t*)v.ptr, 2);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_f64_w_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "foo", ecs_f64_t);
    test_assert(foo_var != NULL);
    *(ecs_f64_t*)foo_var->value.ptr = 1.5;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, 0.5)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(ecs_f64_t));
    test_int(*(ecs_f64_t*)v.ptr, 2);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *bar = ecs_script_vars_define(
        vars, "bar", Position);
    test_assert(bar != NULL);
    ((Position*)bar->value.ptr)->x = 30;
    ((Position*)bar->value.ptr)->y = 40;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, bar)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x, 40);
    test_int(((Position*)v.ptr)->y, 60);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_vector(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_entity_t ecs_id(IntVec) = ecs_vector(world, {
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", IntVec);
    test_assert(foo != NULL);
    ecs_vec_t *foo_vec = foo->value.ptr;
    ecs_vec_init_t(NULL, foo_vec, int32_t, 3);
    ecs_vec_set_count_t(NULL, foo_vec, int32_t, 3);
    int32_t *foo_array = ecs_vec_first(foo_vec);
    foo_array[0] = 10;
    foo_array[1] = 20;
    foo_array[2] = 30;

    ecs_script_var_t *bar = ecs_script_vars_define(vars, "bar", IntVec);
    test_assert(bar != NULL);
    ecs_vec_t *bar_vec = bar->value.ptr;
    ecs_vec_init_t(NULL, bar_vec, int32_t, 3);
    ecs_vec_set_count_t(NULL, bar_vec, int32_t, 3);
    int32_t *bar_array = ecs_vec_first(bar_vec);
    bar_array[0] = 1;
    bar_array[1] = 2;
    bar_array[2] = 3;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "add(foo, bar)", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(IntVec));
    ecs_vec_t *result = v.ptr;
    test_int(ecs_vec_count(result), 3);
    int32_t *result_array = ecs_vec_first(result);
    test_int(result_array[0], 11);
    test_int(result_array[1], 22);
    test_int(result_array[2], 33);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_add_w_vector_different_lengths(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t func = ecs_function(world, {
        .name = "add",
        .return_type = EcsScriptVectorType,
        .params = {
            { "a", EcsScriptVectorType },
            { "b", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsI32] = fn_add_i32,
            [EcsI64] = fn_add_i64,
            [EcsF32] = fn_add_f32,
            [EcsF64] = fn_add_f64
        }
    });

    test_assert(func != 0);

    ecs_entity_t ecs_id(IntVec) = ecs_vector(world, {
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", IntVec);
    test_assert(foo != NULL);
    ecs_vec_t *foo_vec = foo->value.ptr;
    ecs_vec_init_t(NULL, foo_vec, int32_t, 3);
    ecs_vec_set_count_t(NULL, foo_vec, int32_t, 3);

    ecs_script_var_t *bar = ecs_script_vars_define(vars, "bar", IntVec);
    test_assert(bar != NULL);
    ecs_vec_t *bar_vec = bar->value.ptr;
    ecs_vec_init_t(NULL, bar_vec, int32_t, 2);
    ecs_vec_set_count_t(NULL, bar_vec, int32_t, 2);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "add(foo, bar)", &v, &desc) == NULL);

    if (v.ptr) {
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_int_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + 2", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x, 12);
    test_int(((Position*)v.ptr)->y, 22);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_float_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + 0.5", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x * 10, 105);
    test_int(((Position*)v.ptr)->y * 10, 205);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "bar", ecs_i32_t);
    test_assert(foo_var != NULL);
    *(ecs_i32_t*)foo_var->value.ptr = 2;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x, 12);
    test_int(((Position*)v.ptr)->y, 22);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_i64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "bar", ecs_i64_t);
    test_assert(foo_var != NULL);
    *(ecs_i64_t*)foo_var->value.ptr = 2;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x, 12);
    test_int(((Position*)v.ptr)->y, 22);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "bar", ecs_f32_t);
    test_assert(foo_var != NULL);
    *(ecs_f32_t*)foo_var->value.ptr = 0.5;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x * 10.0, 105);
    test_int(((Position*)v.ptr)->y * 10.0, 205);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_f64(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *foo_var = ecs_script_vars_define(
        vars, "bar", ecs_f64_t);
    test_assert(foo_var != NULL);
    *(ecs_f64_t*)foo_var->value.ptr = 0.5;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x * 10.0, 105);
    test_int(((Position*)v.ptr)->y * 10.0, 205);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *bar = ecs_script_vars_define(
        vars, "bar", Position);
    test_assert(bar != NULL);
    ((Position*)bar->value.ptr)->x = 30;
    ((Position*)bar->value.ptr)->y = 40;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x, 40);
    test_int(((Position*)v.ptr)->y, 60);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_struct_const_vars(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;
    foo->is_const = true;

    ecs_script_var_t *bar = ecs_script_vars_define(
        vars, "bar", Position);
    test_assert(bar != NULL);
    ((Position*)bar->value.ptr)->x = 30;
    ((Position*)bar->value.ptr)->y = 40;
    bar->is_const = true;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) != NULL);
    test_uint(v.type, ecs_id(Position));
    test_int(((Position*)v.ptr)->x, 40);
    test_int(((Position*)v.ptr)->y, 60);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_shift_struct_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };

    ecs_log_set_level(-4);
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo << 1", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo >> 1", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo & foo", &v, &desc) == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo | foo", &v, &desc) == NULL);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_add_struct_incompatible_struct(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t ecs_id(Velocity) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Velocity" }),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", Position);
    test_assert(foo != NULL);
    ((Position*)foo->value.ptr)->x = 10;
    ((Position*)foo->value.ptr)->y = 20;

    ecs_script_var_t *bar = ecs_script_vars_define(
        vars, "bar", Velocity);
    test_assert(bar != NULL);
    ((Velocity*)bar->value.ptr)->x = 30;
    ((Velocity*)bar->value.ptr)->y = 40;

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "foo + bar", &v, &desc) == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_i32_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(world, "$foo", vars);
    test_assert(result != NULL);
    test_str(result, "10");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_string_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    test_assert(v != NULL);
    *(ecs_string_t*)v->value.ptr = ecs_os_strdup("Hello World");

    char *result = ecs_script_string_interpolate(world, "$foo", vars);
    test_assert(result != NULL);
    test_str(result, "Hello World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_null_string_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    test_assert(v != NULL);
    *(ecs_string_t*)v->value.ptr = NULL;

    char *result = ecs_script_string_interpolate(world, "a{$foo}b", vars);
    test_assert(result != NULL);
    test_str(result, "ab");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_null_string_member(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            { .name = "text", .type = ecs_id(ecs_string_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_string_t *label = ecs_ensure_id(world, e, ecs_id(Position), sizeof(char*));
    *label = NULL;

    char *result = ecs_script_string_interpolate(world, "[{e[Label].text}]", NULL);
    test_assert(result != NULL);
    test_str(result, "[]");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_entity_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(v != NULL);
    *(ecs_entity_t*)v->value.ptr = ecs_id(ecs_i32_t);

    char *result = ecs_script_string_interpolate(world, "$foo", vars);
    test_assert(result != NULL);
    test_str(result, "flecs.meta.i32");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_id_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_id_t);
    test_assert(v != NULL);
    *(ecs_id_t*)v->value.ptr = ecs_id(ecs_i32_t);

    char *result = ecs_script_string_interpolate(world, "$foo", vars);
    test_assert(result != NULL);
    test_str(result, "flecs.meta.i32");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_var_not_found(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_log_set_level(-4);
    char *result = ecs_script_string_interpolate(world, "$foo", vars);
    test_assert(result == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_entity_var_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(v != NULL);
    *(ecs_entity_t*)v->value.ptr = 0;

    char *result = ecs_script_string_interpolate(world, "$foo", vars);
    test_assert(result != NULL);
    test_str(result, "#0");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_var_special_chars(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "_foo_bar_10", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(world, "$_foo_bar_10", vars);
    test_assert(result != NULL);
    test_str(result, "10");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_var_before_after_text(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(world, "Hello $foo World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello 10 World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_curly_brackets_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(world, "Hello {$foo}World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello 10World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_curly_brackets_expr(void) {
    ecs_world_t *world = ecs_init();

    char *result = ecs_script_string_interpolate(world, "Hello {10 + 20}World", NULL);
    test_assert(result != NULL);
    test_str(result, "Hello 30World");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_curly_brackets_expr_w_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(world, "Hello {$foo + 5}World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello 15World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_curly_brackets_expr_w_composite_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_struct(world, {
        .entity = ecs_id(PositionI),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "y", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", PositionI);
    test_assert(v != NULL);
    *(PositionI*)v->value.ptr = (PositionI){10, 20};

    char *result = ecs_script_string_interpolate(
        world, "Hello {$foo.x + $foo.y}World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello 30World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_escape_var_operator(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(world, "Hello \\$foo World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello $foo World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_escape_curly_brackets(void) {
    ecs_world_t *world = ecs_init();

    char *result = ecs_script_string_interpolate(world, "Hello \\{10 + 20}World", NULL);
    test_assert(result != NULL);
    test_str(result, "Hello {10 + 20}World");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_escape_var_operator_and_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(v != NULL);
    *(int32_t*)v->value.ptr = 10;

    char *result = ecs_script_string_interpolate(
        world, "Hello \\$foo $foo World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello $foo 10 World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_escape_curly_brackets_and_expr(void) {
    ecs_world_t *world = ecs_init();

    char *result = ecs_script_string_interpolate(
        world, "Hello \\{10} {10 + 20}", NULL);
    test_assert(result != NULL);
    test_str(result, "Hello {10} 30");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_escape_sequence_and_expr(void) {
    ecs_world_t *world = ecs_init();

    char *result = ecs_script_string_interpolate(
        world, "Hello\\t{10 + 20}\\n", NULL);
    test_assert(result != NULL);
    test_str(result, "Hello\t30\n");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_escaped_backslash_and_expr(void) {
    ecs_world_t *world = ecs_init();

    char *result = ecs_script_string_interpolate(
        world, "a\\\\b {10}", NULL);
    test_assert(result != NULL);
    test_str(result, "a\\b 10");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);

    ecs_entity_t child = ecs_entity(world, { .name = "parent.child" });
    test_assert(child != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(var != NULL);
    *(ecs_entity_t*)var->value.ptr = child;

    char *result = ecs_script_string_interpolate(
        world, "Hello {$foo.name()} World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello child World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_func_chain(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    test_assert(parent != 0);
    ecs_doc_set_name(world, parent, "Parent");

    ecs_entity_t child = ecs_entity(world, { .name = "parent.child" });
    test_assert(child != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(var != NULL);
    *(ecs_entity_t*)var->value.ptr = child;

    char *result = ecs_script_string_interpolate(
        world, "Hello {$foo.parent().doc_name()} World", vars);
    test_assert(result != NULL);
    test_str(result, "Hello Parent World");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_var_followed_by_curly_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *a = ecs_script_vars_define(vars, "a", ecs_string_t);
    test_assert(a != NULL);
    *(ecs_string_t*)a->value.ptr = ecs_os_strdup("AAA");

    ecs_script_var_t *b = ecs_script_vars_define(vars, "b", ecs_string_t);
    test_assert(b != NULL);
    *(ecs_string_t*)b->value.ptr = ecs_os_strdup("BBB");

    char *result = ecs_script_string_interpolate(world, "$a{$b}", vars);
    test_assert(result != NULL);
    test_str(result, "AAABBB");
    ecs_os_free(result);

    result = ecs_script_string_interpolate(world, "x$a {$b}{$a} y", vars);
    test_assert(result != NULL);
    test_str(result, "xAAA BBBAAA y");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_adjacent_curly_vars(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *a = ecs_script_vars_define(vars, "a", ecs_string_t);
    test_assert(a != NULL);
    *(ecs_string_t*)a->value.ptr = ecs_os_strdup("AAA");

    ecs_script_var_t *b = ecs_script_vars_define(vars, "b", ecs_string_t);
    test_assert(b != NULL);
    *(ecs_string_t*)b->value.ptr = ecs_os_strdup("BBB");

    char *result = ecs_script_string_interpolate(world, "{$a}{$b}", vars);
    test_assert(result != NULL);
    test_str(result, "AAABBB");
    ecs_os_free(result);

    result = ecs_script_string_interpolate(world, "{$a}{$b}{$a}", vars);
    test_assert(result != NULL);
    test_str(result, "AAABBBAAA");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_adjacent_curly_exprs(void) {
    ecs_world_t *world = ecs_init();

    char *result = ecs_script_string_interpolate(
        world, "{1 + 2}{3 + 4}", NULL);
    test_assert(result != NULL);
    test_str(result, "37");
    ecs_os_free(result);

    result = ecs_script_string_interpolate(
        world, "a{1 + 2}{3 + 4}{5 + 6}b", NULL);
    test_assert(result != NULL);
    test_str(result, "a3711b");
    ecs_os_free(result);

    ecs_fini(world);
}

void Expr_interpolate_string_w_adjacent_curly_vars_w_trailing_text(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *a = ecs_script_vars_define(vars, "a", ecs_string_t);
    test_assert(a != NULL);
    *(ecs_string_t*)a->value.ptr = ecs_os_strdup("AAA");

    ecs_script_var_t *b = ecs_script_vars_define(vars, "b", ecs_string_t);
    test_assert(b != NULL);
    *(ecs_string_t*)b->value.ptr = ecs_os_strdup("BBB");

    char *result = ecs_script_string_interpolate(world, "{$a}{$b}end", vars);
    test_assert(result != NULL);
    test_str(result, "AAABBBend");
    ecs_os_free(result);

    result = ecs_script_string_interpolate(world, "pre{$a}{$b}", vars);
    test_assert(result != NULL);
    test_str(result, "preAAABBB");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_string_parts(void) {
    ecs_world_t *world = ecs_init();

    static const char *parts[8] = {
        "<svg viewBox=\"0 0 8 8\">",
        "<defs><mask id=\"m\">",
        "<rect width=\"8\" height=\"8\" fill=\"#fff\"/>",
        "</mask></defs>",
        "<g mask=\"url(#m)\">",
        "<path d=\"M0 0 L8 8\"/>",
        "</g>",
        "<g><circle cx=\"4\" cy=\"4\" r=\"2\"/></g>"
    };

    static const char *names[8] = {
        "p0", "p1", "p2", "p3", "p4", "p5", "p6", "p7"
    };

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    int32_t i;
    for (i = 0; i < 8; i ++) {
        ecs_script_var_t *v = ecs_script_vars_define(
            vars, names[i], ecs_string_t);
        test_assert(v != NULL);
        *(ecs_string_t*)v->value.ptr = ecs_os_strdup(parts[i]);
    }

    ecs_strbuf_t expect_buf = ECS_STRBUF_INIT;
    for (i = 0; i < 8; i ++) {
        ecs_strbuf_appendstr(&expect_buf, parts[i]);
    }
    ecs_strbuf_appendstr(&expect_buf, "</svg>");
    char *expect = ecs_strbuf_get(&expect_buf);

    char *result = ecs_script_string_interpolate(world,
        "{$p0}{$p1}{$p2}{$p3}{$p4}{$p5}{$p6}{$p7}</svg>", vars);
    test_assert(result != NULL);
    test_str(result, expect);
    ecs_os_free(result);

    ecs_strbuf_t expect_no_tail_buf = ECS_STRBUF_INIT;
    for (i = 0; i < 8; i ++) {
        ecs_strbuf_appendstr(&expect_no_tail_buf, parts[i]);
    }
    char *expect_no_tail = ecs_strbuf_get(&expect_no_tail_buf);

    result = ecs_script_string_interpolate(world,
        "{$p0}{$p1}{$p2}{$p3}{$p4}{$p5}{$p6}{$p7}", vars);
    test_assert(result != NULL);
    test_str(result, expect_no_tail);
    ecs_os_free(result);

    ecs_os_free(expect);
    ecs_os_free(expect_no_tail);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_part_boundary_special_chars(void) {
    ecs_world_t *world = ecs_init();

    static const char *parts[6] = {
        "head</g>",
        "slash/>",
        "brace}",
        "dollar$",
        "curly{",
        "backslash\\"
    };

    static const char *names[6] = {
        "p0", "p1", "p2", "p3", "p4", "p5"
    };

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    int32_t i;
    for (i = 0; i < 6; i ++) {
        ecs_script_var_t *v = ecs_script_vars_define(
            vars, names[i], ecs_string_t);
        test_assert(v != NULL);
        *(ecs_string_t*)v->value.ptr = ecs_os_strdup(parts[i]);
    }

    ecs_strbuf_t expect_buf = ECS_STRBUF_INIT;
    for (i = 0; i < 6; i ++) {
        ecs_strbuf_appendstr(&expect_buf, parts[i]);
    }
    ecs_strbuf_appendstr(&expect_buf, "tail");
    char *expect = ecs_strbuf_get(&expect_buf);

    char *result = ecs_script_string_interpolate(world,
        "{$p0}{$p1}{$p2}{$p3}{$p4}{$p5}tail", vars);
    test_assert(result != NULL);
    test_str(result, expect);
    ecs_os_free(result);

    ecs_os_free(expect);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_string_w_300_expressions(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define(vars, "v", ecs_string_t);
    test_assert(v != NULL);
    *(ecs_string_t*)v->value.ptr = ecs_os_strdup("ab");

    ecs_strbuf_t code_buf = ECS_STRBUF_INIT;
    ecs_strbuf_t expect_buf = ECS_STRBUF_INIT;
    int32_t i;
    for (i = 0; i < 300; i ++) {
        ecs_strbuf_appendstr(&code_buf, "{$v}");
        ecs_strbuf_appendstr(&expect_buf, "ab");
    }
    char *code = ecs_strbuf_get(&code_buf);
    char *expect = ecs_strbuf_get(&expect_buf);

    char *result = ecs_script_string_interpolate(world, code, vars);
    test_assert(result != NULL);
    test_str(result, expect);
    ecs_os_free(result);

    ecs_os_free(code);
    ecs_os_free(expect);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    test_assert(foo != NULL);
    *(char**)foo->value.ptr = ecs_os_strdup("World");

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "World");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_w_pre(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    test_assert(foo != NULL);
    *(char**)foo->value.ptr = ecs_os_strdup("World");

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"Hello $foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "Hello World");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_w_post(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    test_assert(foo != NULL);
    *(char**)foo->value.ptr = ecs_os_strdup("World");

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo Hello\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "World Hello");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_w_pre_post(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    test_assert(foo != NULL);
    *(char**)foo->value.ptr = ecs_os_strdup("World");

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"Hello $foo!\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "Hello World!");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_bool_t);
    test_assert(foo != NULL);
    *(bool*)foo->value.ptr = true;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "true");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_char(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_char_t);
    test_assert(foo != NULL);
    *(char*)foo->value.ptr = 'a';

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "a");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(foo != NULL);
    *(int32_t*)foo->value.ptr = 10;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "10");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_u32(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_u32_t);
    test_assert(foo != NULL);
    *(ecs_u32_t*)foo->value.ptr = 10;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "10");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_f32(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_f32_t);
    test_assert(foo != NULL);
    *(ecs_f32_t*)foo->value.ptr = 10.5;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "10.5");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_var_name_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    test_assert(foo != NULL);
    *(ecs_entity_t*)foo->value.ptr = EcsFlecsCore;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "flecs.core");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_w_curly_brackets(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"{10 + 20}\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "30");
    ecs_os_free(v);

    ecs_fini(world);
}

void Expr_interpolate_in_expr_w_curly_brackets_w_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_i32_t);
    test_assert(foo != NULL);
    *(int32_t*)foo->value.ptr = 10;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"{foo * 2}\"", 
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "20");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_iter_to_vars_no_data(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);

    ecs_query_t *query = ecs_query(world, { .expr = "Foo" });
    test_assert(query != NULL);

    ecs_entity_t e1 = ecs_new_w(world, Foo);
    ecs_entity_t e2 = ecs_new_w(world, Foo);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 2);
    test_uint(it.entities[0], e1);
    test_uint(it.entities[1], e2);

    ecs_script_vars_from_iter(&it, vars, 0);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e1);
    }

    ecs_script_vars_from_iter(&it, vars, 1);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e2);
    }

    test_bool(ecs_query_next(&it), false);

    ecs_script_vars_fini(vars);
    ecs_query_fini(query);

    ecs_fini(world);
}

void Expr_iter_to_vars_1_comp(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_query_t *query = ecs_query(world, { .expr = "PositionI" });
    test_assert(query != NULL);

    ecs_entity_t e1 = ecs_new_w(world, PositionI);
    ecs_entity_t e2 = ecs_new_w(world, PositionI);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 2);
    test_uint(it.entities[0], e1);
    test_uint(it.entities[1], e2);

    ecs_script_vars_from_iter(&it, vars, 0);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e1);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, PositionI));
    }

    ecs_script_vars_from_iter(&it, vars, 1);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e2);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, PositionI));
    }

    test_bool(ecs_query_next(&it), false);

    ecs_script_vars_fini(vars);
    ecs_query_fini(query);

    ecs_fini(world);
}

void Expr_iter_to_vars_2_comps(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);
    ECS_COMPONENT(world, Velocity);

    ecs_query_t *query = ecs_query(world, { .expr = "PositionI, Velocity" });
    test_assert(query != NULL);

    ecs_entity_t e1 = ecs_new_w(world, PositionI);
    ecs_entity_t e2 = ecs_new_w(world, PositionI);
    ecs_add(world, e1, Velocity);
    ecs_add(world, e2, Velocity);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 2);
    test_uint(it.entities[0], e1);
    test_uint(it.entities[1], e2);

    ecs_script_vars_from_iter(&it, vars, 0);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e1);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, PositionI));
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "1");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(Velocity));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, Velocity));
    }

    ecs_script_vars_from_iter(&it, vars, 1);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e2);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, PositionI));
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "1");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(Velocity));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, Velocity));
    }

    test_bool(ecs_query_next(&it), false);

    ecs_script_vars_fini(vars);
    ecs_query_fini(query);

    ecs_fini(world);
}

void Expr_iter_to_vars_1_comp_1_tag(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);
    ECS_COMPONENT(world, Velocity);
    ECS_TAG(world, Foo);

    ecs_query_t *query = ecs_query(world, { .expr = "PositionI, Foo, Velocity" });
    test_assert(query != NULL);

    ecs_entity_t e1 = ecs_new_w(world, PositionI);
    ecs_entity_t e2 = ecs_new_w(world, PositionI);
    ecs_add(world, e1, Velocity);
    ecs_add(world, e2, Velocity);
    ecs_add(world, e1, Foo);
    ecs_add(world, e2, Foo);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 2);
    test_uint(it.entities[0], e1);
    test_uint(it.entities[1], e2);

    ecs_script_vars_from_iter(&it, vars, 0);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e1);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, PositionI));
    }
    test_assert(ecs_script_vars_lookup(vars, "1") == NULL);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "2");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(Velocity));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, Velocity));
    }

    ecs_script_vars_from_iter(&it, vars, 1);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "this");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_uint(*(ecs_entity_t*)v->value.ptr, e2);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, PositionI));
    }
    test_assert(ecs_script_vars_lookup(vars, "1") == NULL);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "2");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(Velocity));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, Velocity));
    }

    test_bool(ecs_query_next(&it), false);

    ecs_script_vars_fini(vars);
    ecs_query_fini(query);

    ecs_fini(world);
}

void Expr_iter_to_vars_w_1_query_var(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_query_t *query = ecs_query(world, { .expr = "PositionI($x)" });
    test_assert(query != NULL);

    ecs_entity_t e1 = ecs_new_w(world, PositionI);
    ecs_entity_t e2 = ecs_new_w(world, PositionI);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 0);

    ecs_script_vars_from_iter(&it, vars, 0);
    test_assert(ecs_script_vars_lookup(vars, "this") == NULL);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "x");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_assert(*(ecs_entity_t*)v->value.ptr == e1);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, PositionI));
    }

    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 0);

    ecs_script_vars_from_iter(&it, vars, 0);
    test_assert(ecs_script_vars_lookup(vars, "this") == NULL);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "x");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_assert(*(ecs_entity_t*)v->value.ptr == e2);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, PositionI));
    }

    test_bool(ecs_query_next(&it), false);

    ecs_script_vars_fini(vars);
    ecs_query_fini(query);

    ecs_fini(world);
}

void Expr_iter_to_vars_w_2_query_vars(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, PositionI);

    ecs_query_t *query = ecs_query(world, { .expr = "PositionI($x), ChildOf($x, $y)" });
    test_assert(query != NULL);

    ecs_entity_t parent = ecs_new(world);
    ecs_entity_t e1 = ecs_new_w(world, PositionI);
    ecs_entity_t e2 = ecs_new_w(world, PositionI);
    ecs_add_pair(world, e1, EcsChildOf, parent);
    ecs_add_pair(world, e2, EcsChildOf, parent);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_iter_t it = ecs_query_iter(world, query);
    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 0);

    ecs_script_vars_from_iter(&it, vars, 0);
    test_assert(ecs_script_vars_lookup(vars, "this") == NULL);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "x");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_assert(*(ecs_entity_t*)v->value.ptr == e1);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "y");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_assert(*(ecs_entity_t*)v->value.ptr == parent);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e1, PositionI));
    }

    test_bool(ecs_query_next(&it), true);
    test_int(it.count, 0);

    ecs_script_vars_from_iter(&it, vars, 0);
    test_assert(ecs_script_vars_lookup(vars, "this") == NULL);
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "x");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_assert(*(ecs_entity_t*)v->value.ptr == e2);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "y");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(ecs_entity_t));
        test_assert(v->value.ptr != NULL);
        test_assert(*(ecs_entity_t*)v->value.ptr == parent);
    }
    {
        ecs_script_var_t *v = ecs_script_vars_lookup(vars, "0");
        test_assert(v != NULL);
        test_assert(v->value.type == ecs_id(PositionI));
        test_assert(v->value.ptr != NULL);
        test_assert(v->value.ptr == ecs_get(world, e2, PositionI));
    }

    test_bool(ecs_query_next(&it), false);

    ecs_script_vars_fini(vars);
    ecs_query_fini(query);

    ecs_fini(world);
}

void Expr_component_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[Position]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(Position));
    test_assert(v.ptr != NULL);

    Position *p = v.ptr;
    test_int(p->x, 10);
    test_int(p->y, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_component_member_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[Position].x", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f32_t));
    test_assert(v.ptr != NULL);
    {
        float *ptr = v.ptr;
        test_int(*ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    v = (ecs_value_t){0};

    test_assert(ecs_expr_run(world, "e[Position].y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f32_t));
    test_assert(v.ptr != NULL);
    {
        float *ptr = v.ptr;
        test_int(*ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_elem_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef char* Strings[2];

    ecs_entity_t ecs_id(Strings) = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Strings" }),
        .type = ecs_id(ecs_string_t),
        .count = 2
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Strings, { "Hello", "World" });

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[Strings][0]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "Hello");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[Strings][1]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "World");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value;
    } String;

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, String, { "Hello World" });

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[String]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(String));
    test_assert(v.ptr != NULL);
    {
        String *ptr = v.ptr;
        test_str(ptr->value, "Hello World");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    const String *s = ecs_get(world, e, String);
    test_assert(s != NULL);
    test_str(s->value, "Hello World");

    ecs_fini(world);
}

void Expr_component_member_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value;
    } String;

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, String, { "Hello World" });

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[String].value", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "Hello World");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_elem_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value[2];
    } String;

    ecs_entity_t arr = ecs_array(world, {
        .type = ecs_id(ecs_string_t),
        .count = 2
    });

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", arr}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, String, {{ "Hello", "World" }});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[String].value[0]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "Hello");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[String].value[1]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "World");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_inline_elem_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value[2];
    } String;

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", ecs_id(ecs_string_t), .count = 2}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, String, {{ "Hello", "World" }});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[String].value[0]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "Hello");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[String].value[1]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "World");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_member_inline_elem_member_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point points[3];
        int32_t count;
    } Polygon;

    typedef struct {
        int32_t id;
        Polygon polygon;
    } Shape;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Polygon) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Polygon" }),
        .members = {
            {"points", ecs_id(Point), .count = 3},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Shape) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Shape" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"polygon", ecs_id(Polygon)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Shape, {7, {{{10, 20}, {30, 40}, {50, 60}}, 3}});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[Shape].polygon.count", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    {
        int32_t *ptr = v.ptr;
        test_int(*ptr, 3);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[Shape].polygon.points[0].x", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    {
        int32_t *ptr = v.ptr;
        test_int(*ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[Shape].polygon.points[0].y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    {
        int32_t *ptr = v.ptr;
        test_int(*ptr, 20);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[Shape].polygon.points[1].x", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    {
        int32_t *ptr = v.ptr;
        test_int(*ptr, 30);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);

    test_assert(ecs_expr_run(world, "e[Shape].polygon.points[2].y", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    {
        int32_t *ptr = v.ptr;
        test_int(*ptr, 60);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_member_inline_elem_member_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value;
    } String;

    typedef struct {
        String values[2];
        int32_t count;
    } Strings;

    typedef struct {
        int32_t id;
        Strings strings;
    } Container;

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t ecs_id(Strings) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Strings" }),
        .members = {
            {"values", ecs_id(String), .count = 2},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Container) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Container" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"strings", ecs_id(Strings)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Container, {7, {{{"Hello"}, {"World"}}, 2}});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(
        world, "e[Container].strings.values[0].value", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_assert(v.ptr != NULL);
    {
        char **ptr = v.ptr;
        test_str(*ptr, "Hello");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_component_member_inline_elem_member_elem_member_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point points[3];
        int32_t count;
    } Polygon;

    typedef struct {
        Polygon polygons[2];
    } Polygons;

    typedef struct {
        int32_t id;
        Polygons polygons;
    } Scene;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Polygon) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Polygon" }),
        .members = {
            {"points", ecs_id(Point), .count = 3},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Polygons) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Polygons" }),
        .members = {
            {"polygons", ecs_id(Polygon), .count = 2}
        }
    });

    ecs_entity_t ecs_id(Scene) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Scene" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"polygons", ecs_id(Polygons)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Scene, {9, {{
        {{{1, 2}, {3, 4}, {5, 6}}, 30},
        {{{7, 8}, {9, 10}, {11, 12}}, 31}
    }}});

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    struct {
        const char *expr;
        int32_t value;
    } cases[] = {
        {"e[Scene].polygons.polygons[0].points[0].x", 1},
        {"e[Scene].polygons.polygons[0].points[2].y", 6},
        {"e[Scene].polygons.polygons[1].points[0].x", 7},
        {"e[Scene].polygons.polygons[1].points[2].y", 12},
        {"e[Scene].polygons.polygons[0].count", 30},
        {"e[Scene].polygons.polygons[1].count", 31}
    };

    int32_t i;
    for (i = 0; i < 6; i ++) {
        ecs_os_zeromem(&v);
        test_assert(ecs_expr_run(world, cases[i].expr, &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_i32_t));
        test_assert(v.ptr != NULL);
        test_int(*(int32_t*)v.ptr, cases[i].value);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_var_member_inline_elem_member_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point points[3];
        int32_t count;
    } Polygon;

    typedef struct {
        int32_t id;
        Polygon polygon;
    } Shape;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Polygon) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Polygon" }),
        .members = {
            {"points", ecs_id(Point), .count = 3},
            {"count", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Shape) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Shape" }),
        .members = {
            {"id", ecs_id(ecs_i32_t)},
            {"polygon", ecs_id(Polygon)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "shape", ecs_id(Shape));
    test_assert(var != NULL);
    *(Shape*)var->value.ptr = (Shape){
        7, {{{10, 20}, {30, 40}, {50, 60}}, 3}};

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = {
        .vars = vars,
        .disable_folding = disable_folding
    };

    struct {
        const char *expr;
        int32_t value;
    } cases[] = {
        {"shape.polygon.points[0].x", 10},
        {"shape.polygon.points[0].y", 20},
        {"shape.polygon.points[1].x", 30},
        {"shape.polygon.points[2].y", 60},
        {"shape.polygon.count", 3}
    };

    int32_t i;
    for (i = 0; i < 5; i ++) {
        ecs_os_zeromem(&v);
        test_assert(ecs_expr_run(world, cases[i].expr, &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_i32_t));
        test_assert(v.ptr != NULL);
        test_int(*(int32_t*)v.ptr, cases[i].value);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_component_expr_in_object(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Line) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Point, {10, 20});

    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });
    ecs_set(world, e2, Point, {30, 40});

    ecs_value_t v = { .type = ecs_id(Line) };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "{ e1[Point], e2[Point] }", &v, &desc) != NULL);

    test_assert(v.ptr != NULL);
    Line *ptr = v.ptr;
    test_int(ptr->start.x, 10);
    test_int(ptr->start.y, 20);
    test_int(ptr->stop.x, 30);
    test_int(ptr->stop.y, 40);

    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_component_member_expr_in_object(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_set(world, e1, Point, {10, 20});

    ecs_value_t v = { .type = ecs_id(Point) };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "{ e1[Point].x, e1[Point].y }", &v, &desc) != NULL);

    test_assert(v.ptr != NULL);
    Point *ptr = v.ptr;
    test_int(ptr->x, 10);
    test_int(ptr->y, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_var_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", ecs_i32_t);
    *(int32_t*)foo->value.ptr = 10;

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(
        world, "foo", &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 10);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_member_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "PositionI"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", PositionI);
    *(PositionI*)foo->value.ptr = (PositionI){10, 20};

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        const char *ptr = ecs_expr_run(
            world, "foo.x", &ecs_value_ptr(ecs_i32_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_int(v, 10);
    }

    {
        const char *ptr = ecs_expr_run(
            world, "foo.y", &ecs_value_ptr(ecs_i32_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_int(v, 20);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_elem_expr(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", Ints);
    Ints *var = foo->value.ptr;
    (*var)[0] = 10;
    (*var)[1] = 20;

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        const char *ptr = ecs_expr_run(
            world, "foo[0]", &ecs_value_ptr(ecs_i32_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_int(v, 10);
    }

    {
        const char *ptr = ecs_expr_run(
            world, "foo[1]", &ecs_value_ptr(ecs_i32_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_int(v, 20);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_expr_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", ecs_string_t);
    *(char**)foo->value.ptr = "Hello World";

    char* v = NULL;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(
        world, "foo", &ecs_value_ptr(ecs_string_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_str(v, "Hello World");
    
    ecs_os_free(v);

    *(char**)foo->value.ptr = NULL;
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_member_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *x;
        char *y;
    } Strings;

    ecs_entity_t ecs_id(Strings) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"x", ecs_id(ecs_string_t)},
            {"y", ecs_id(ecs_string_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", Strings);
    Strings *var = foo->value.ptr;
    var->x = "Hello";
    var->y = "World";

    char *v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        const char *ptr = ecs_expr_run(
            world, "foo.x", &ecs_value_ptr(ecs_string_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_str(v, "Hello");
        ecs_os_free(v);
    }

    v = NULL;

    {
        const char *ptr = ecs_expr_run(
            world, "foo.y", &ecs_value_ptr(ecs_string_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_str(v, "World");
        ecs_os_free(v);
    }

    test_str(var->x, "Hello");
    test_str(var->y, "World");

    var->x = NULL;
    var->y = NULL;
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_elem_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef char* Strings[2];

    ecs_entity_t ecs_id(Strings) = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Strings" }),
        .type = ecs_id(ecs_string_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", Strings);
    Strings *var = foo->value.ptr;
    (*var)[0] = "Hello";
    (*var)[1] = "World";

    char *v = NULL;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        const char *ptr = ecs_expr_run(
            world, "foo[0]", &ecs_value_ptr(ecs_string_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_str(v, "Hello");
        ecs_os_free(v);
    }

    v = NULL;

    {
        const char *ptr = ecs_expr_run(
            world, "foo[1]", &ecs_value_ptr(ecs_string_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_str(v, "World");
        ecs_os_free(v);
    }

    test_str((*var)[0], "Hello");
    test_str((*var)[1], "World");
    (*var)[0] = NULL;
    (*var)[1] = NULL;

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_inline_elem_expr_string(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value[2];
    } Strings;

    ecs_entity_t ecs_id(Strings) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Strings"}),
        .members = {
            {"value", ecs_id(ecs_string_t), .count = 2},
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", Strings);
    Strings *var = foo->value.ptr;
    var->value[0] = "Hello";
    var->value[1] = "World";

    char *v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        const char *ptr = ecs_expr_run(
            world, "foo.value[0]", &ecs_value_ptr(ecs_string_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_str(v, "Hello");
        ecs_os_free(v);
    }

    v = NULL;

    {
        const char *ptr = ecs_expr_run(
            world, "foo.value[1]", &ecs_value_ptr(ecs_string_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_str(v, "World");
        ecs_os_free(v);
    }

    test_str(var->value[0], "Hello");
    test_str(var->value[1], "World");

    var->value[0] = NULL;
    var->value[1] = NULL;
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_var_expr_no_desc(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 0;

    ecs_log_set_level(-4);
    const char *ptr = ecs_expr_run(
        world, "$foo", &ecs_value_ptr(ecs_i32_t, &v), NULL);
    test_assert(ptr == NULL);

    ecs_fini(world);
}

void Expr_var_expr_desc_w_no_vars(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 0;

    ecs_log_set_level(-4);
    ecs_expr_eval_desc_t desc = { .vars = NULL, .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(
        world, "$foo", &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr == NULL);

    ecs_fini(world);
}

void Expr_parse_eval(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", ecs_i32_t);
    *(int32_t*)foo->value.ptr = 10;

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_script_t *s = ecs_expr_parse(world, "foo + 20", &desc);
    test_assert(s != NULL);

    test_int(0, ecs_expr_eval(s, 
        &ecs_value_ptr(ecs_i32_t, &v), &desc));
    test_int(v, 30);

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_parse_eval_multiple_times(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(vars, "foo", ecs_i32_t);
    *(int32_t*)foo->value.ptr = 10;

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_script_t *s = ecs_expr_parse(world, "foo + 20", &desc);
    test_assert(s != NULL);

    test_int(0, ecs_expr_eval(s, 
        &ecs_value_ptr(ecs_i32_t, &v), &desc));
    test_int(v, 30);

    *(int32_t*)foo->value.ptr = 30;

    test_int(0, ecs_expr_eval(s, 
        &ecs_value_ptr(ecs_i32_t, &v), &desc));
    test_int(v, 50);

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_parse_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_script_t *s = ecs_expr_parse(world, "10 +", &desc);
    test_assert(s == NULL);

    ecs_fini(world);
}

void Expr_parse_eval_error(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_add(world, e, Position);

    ecs_log_set_level(-4);
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_script_t *s = ecs_expr_parse(world, "e[Position]", &desc);
    test_assert(s != NULL);

    ecs_remove(world, e, Position);

    Position v;
    test_assert(0 != ecs_expr_eval(s, 
        &ecs_value_ptr(Position, &v), NULL));

    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_remainder_after_number(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "10 foo", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v, 10);

    ecs_fini(world);
}

void Expr_remainder_after_string(void) {
    ecs_world_t *world = ecs_init();

    char *v = 0;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "\"bar\" foo", 
        &ecs_value_ptr(ecs_string_t, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_str(v, "bar");
    
    ecs_os_free(v);

    ecs_fini(world);
}

void Expr_remainder_after_unary(void) {
    ecs_world_t *world = ecs_init();

    bool v = false;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "!false foo", 
        &ecs_value_ptr(ecs_bool_t, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_bool(v, true);

    ecs_fini(world);
}

void Expr_remainder_after_binary(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = false;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "10 + 20 foo", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_remainder_after_parens(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = false;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "(10 + 20) foo", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_remainder_after_initializer(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    Position v = {0, 0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{10, 20} foo", 
        &ecs_value_ptr(Position, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v.x, 10);
    test_int(v.y, 20);

    ecs_fini(world);
}

void Expr_remainder_after_collection_initializer(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ECS_COMPONENT(world, Ints);

    ecs_array(world, {
        .entity = ecs_id(Ints),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    Ints v = {0, 0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "[10, 20] foo", 
        &ecs_value_ptr(Ints, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v[0], 10);
    test_int(v[1], 20);

    ecs_fini(world);
}

void Expr_remainder_after_initializer_w_newlines(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    Position v = {0, 0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{\n10,\n 20\n} foo", 
        &ecs_value_ptr(Position, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v.x, 10);
    test_int(v.y, 20);

    ecs_fini(world);
}

void Expr_remainder_after_initializer_w_crlf(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    Position v = {0, 0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{\r\n10,\r\n 20\r\n} foo", 
        &ecs_value_ptr(Position, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " foo");
    test_int(v.x, 10);
    test_int(v.y, 20);

    ecs_fini(world);
}

void Expr_remainder_after_initializer_before_parens(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {
            { "x", ecs_id(ecs_f32_t) },
            { "y", ecs_id(ecs_f32_t) }
        }
    });

    Position v = {0, 0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "{10, 20} ()", 
        &ecs_value_ptr(Position, &v), &desc);
    test_assert(ptr != NULL);
    test_str(ptr, " ()");
    test_int(v.x, 10);
    test_int(v.y, 20);

    ecs_fini(world);
}

void Expr_space_at_start(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = false;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, " 10 + 20", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_newline_at_start(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = false;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "\n10 + 20", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_crlf_at_start(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = false;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "\r\n10 + 20", 
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_global_const_var(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 10;

    test_assert(0 != ecs_const_var(world, {
        .name = "FOO",
        .type = ecs_id(ecs_i32_t),
        .value = &v
    }));

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "FOO + 20",
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_scoped_global_const_var(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 10;

    ecs_entity_t parent = ecs_entity(world, {
        .name = "parent"
    });

    test_assert(0 != ecs_const_var(world, {
        .name = "FOO",
        .parent = parent,
        .type = ecs_id(ecs_i32_t),
        .value = &v
    }));

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, 
        "parent.$FOO + 20",
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_escape_newline(void) {
    ecs_world_t *world = ecs_init();

    char *v = NULL;
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "\"Hello\\nWorld\"",
        &ecs_value_ptr(ecs_string_t, &v), &desc) != NULL);
    test_str(v, "Hello\nWorld");
    ecs_os_free(v);

    ecs_fini(world);
}

void Expr_match_i32_1_i_case(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_2_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_2_i_f_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20.5"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 20.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_2_f_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10.5"
    LINE "  2: 20"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 10.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_3_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  3: 30"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_3_i_i_f_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  3: 30.5"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 30.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_3_i_f_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20.5"
    LINE "  3: 30"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 20.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_3_f_i_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10.5"
    LINE "  2: 20"
    LINE "  3: 30"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 10.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_1_struct_case(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Position) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: {10, 20}"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 10);
        test_int(p.y, 20);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_2_struct_cases(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Position) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: {10, 20}"
    LINE "  2: {30, 40}"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 10);
        test_int(p.y, 20);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 30);
        test_int(p.y, 40);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_3_struct_cases(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Position) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: {10, 20}"
    LINE "  2: {30, 40}"
    LINE "  3: {50, 60}"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 10);
        test_int(p.y, 20);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 30);
        test_int(p.y, 40);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 50);
        test_int(p.y, 60);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_empty_struct_cases(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Position) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: {10, 20}"
    LINE "  2: {30, 40}"
    LINE "  3: {}"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 10);
        test_int(p.y, 20);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 30);
        test_int(p.y, 40);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        Position p = {0};
        ecs_value_t result = { .type = ecs_id(Position), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Position));
        test_int(p.x, 0);
        test_int(p.y, 0);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_struct_cases_unknown_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: {10, 20}"
    LINE "  2: {30, 40}"
    LINE "}";

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_i32_1_collection_case(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Ints) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: [10, 20]"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 10);
        test_int(p[1], 20);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_1_collection_case_crlf(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding,
        .type = ecs_id(Ints) };

    const char *expr =
        "match i {\r\n"
        "  1: [10, 20]\r\n"
        "}\r\n";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 10);
        test_int(p[1], 20);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_2_collection_cases(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Ints) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: [10, 20]"
    LINE "  2: [20, 30]"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 10);
        test_int(p[1], 20);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 20);
        test_int(p[1], 30);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_3_collection_cases(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Ints) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: [10, 20]"
    LINE "  2: [20, 30]"
    LINE "  3: [30, 40]"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 10);
        test_int(p[1], 20);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 20);
        test_int(p[1], 30);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 30);
        test_int(p[1], 40);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_empty_collection_case(void) {
    ecs_world_t *world = ecs_init();

    typedef int32_t Ints[2];

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Ints) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: [10, 20]"
    LINE "  2: [20, 30]"
    LINE "  3: []"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 10);
        test_int(p[1], 20);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 20);
        test_int(p[1], 30);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        Ints p = {0};
        ecs_value_t result = { .type = ecs_id(Ints), .ptr = &p };
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(Ints));
        test_int(p[0], 0);
        test_int(p[1], 0);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_collection_case_unknown_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr =
    HEAD "match i {"
    LINE "  1: [10, 20]"
    LINE "  2: [30, 40]"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    ecs_entity_t vector_type = ecs_lookup(
        world, "flecs.script.typecache.vector<i64>");
    test_assert(vector_type != 0);

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_uint(result.type, vector_type);
        test_assert(result.ptr != NULL);

        ecs_vec_t *vec = result.ptr;
        test_int(ecs_vec_count(vec), 2);
        int64_t *elems = ecs_vec_first(vec);
        test_int(elems[0], 10);
        test_int(elems[1], 20);

        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_uint(result.type, vector_type);
        test_assert(result.ptr != NULL);

        ecs_vec_t *vec = result.ptr;
        test_int(ecs_vec_count(vec), 2);
        int64_t *elems = ecs_vec_first(vec);
        test_int(elems[0], 30);
        test_int(elems[1], 40);

        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_struct_invalid_case_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, 
        .type = ecs_id(Position) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "}";

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s == NULL);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_i32_collection_invalid_case_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Ints) = ecs_array(world, {
        .type = ecs_id(ecs_i32_t),
        .count = 2
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding,
        .type = ecs_id(Ints) };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "}";

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_i32_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: \"100\""
    LINE "  2: \"200\""
    LINE "  3: \"300\""
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_string_t));
        test_str(*(char**)result.ptr, "100");
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_string_t));
        test_str(*(char**)result.ptr, "200");
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_string_t));
        test_str(*(char**)result.ptr, "300");
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_enum_string(void) {
    ecs_world_t *world = ecs_init();

    typedef enum {
        Red, Green, Blue
    } Color;

    ecs_entity_t ecs_id(Color) = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {
            {"Red"}, 
            {"Green"}, 
            {"Blue"}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", Color);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  Red:   \"Red\""
    LINE "  Green: \"Green\""
    LINE "  Blue:  \"Blue\""
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(Color*)var->value.ptr = 100;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(Color*)var->value.ptr = Red;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_string_t));
        test_str(*(char**)result.ptr, "Red");
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(Color*)var->value.ptr = Green;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_string_t));
        test_str(*(char**)result.ptr, "Green");
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(Color*)var->value.ptr = Blue;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_string_t));
        test_str(*(char**)result.ptr, "Blue");
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_string_i(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_string_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  \"100\": 1"
    LINE "  \"200\": 2"
    LINE "  \"300\": 3"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(char**)var->value.ptr = NULL;
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(char**)var->value.ptr = "10";
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        *(char**)var->value.ptr = "100";
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 1);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(char**)var->value.ptr = "200";
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 2);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(char**)var->value.ptr = "300";
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 3);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    *(char**)var->value.ptr = NULL;

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_w_any(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  3: 30"
    LINE "  _: 40"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 40);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 4;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 40);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_w_any_not_last(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  _: 40"
    LINE "  3: 30"
    LINE "}";

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_w_any_first(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  _: 40"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  3: 30"
    LINE "}";

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_w_any_mismatching_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  3: 30"
    LINE "  _: \"Hello\""
    LINE "}";

    ecs_log_set_level(-4);
    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_i_w_any_f(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match i {"
    LINE "  1: 10"
    LINE "  2: 20"
    LINE "  _: 30.5"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 0;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 30.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 3;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_f64_t));
        test_assert(*(ecs_f64_t*)result.ptr == 30.5);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_f64_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "f", ecs_f64_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match f {"
    LINE "  0: 10"
    LINE "  1: 20"
    LINE "  _: 30"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(ecs_f64_t*)var->value.ptr = 0.0;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(ecs_f64_t*)var->value.ptr = 1.0;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(ecs_f64_t*)var->value.ptr = 2.0;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_f32_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "f", ecs_f32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match f {"
    LINE "  0: 10"
    LINE "  1: 20"
    LINE "  _: 30"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(ecs_f32_t*)var->value.ptr = 0.0f;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(ecs_f32_t*)var->value.ptr = 1.0f;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(ecs_f32_t*)var->value.ptr = 5.0f;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_f64_i_cases_no_match(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "f", ecs_f64_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr = 
    HEAD "match f {"
    LINE "  0: 10"
    LINE "  1: 20"
    LINE "  _: 30"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(ecs_f64_t*)var->value.ptr = 1.5;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(ecs_f64_t*)var->value.ptr = 0.5;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 30);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_f64_literal_i_cases(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, 
        "match 1.0 { 0: 10\n 1: 20\n _: 30\n }", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_int(*(int64_t*)v.ptr, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_match_case_expr_runtime_error(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_script_var_t *zero = ecs_script_vars_define(vars, "zero", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr =
    HEAD "match $i {"
    LINE "  1 / $zero: 10"
    LINE "  2: 20"
    LINE "}";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    *(int32_t*)var->value.ptr = 2;
    *(int32_t*)zero->value.ptr = 0;

    {
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    {
        ecs_value_t result = {0};
        ecs_log_set_level(-4);
        test_assert(0 != ecs_expr_eval(s, &result, &desc));
        ecs_log_set_level(-1);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_identifier_as_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_member_w_identifier_as_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "PositionI"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "foo", PositionI);
    *(PositionI*)var->value.ptr = (PositionI){10, 20};

    int32_t v = 0;
    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    const char *ptr = ecs_expr_run(
        world, "foo.x", &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 10);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_member_w_identifier_as_var_and_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(PositionI) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "PositionI"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);
    ecs_entity_t foo_x = ecs_entity(world, { .name = "foo.x" });
    test_assert(foo_x != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "foo", PositionI);
    *(PositionI*)var->value.ptr = (PositionI){10, 20};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo.x", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_entity_t));
        test_assert(v.ptr != NULL);
        test_uint(*(ecs_entity_t*)v.ptr, foo_x);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        int32_t v = 0;
        const char *ptr = ecs_expr_run(
            world, "$foo.x", &ecs_value_ptr(ecs_i32_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_int(v, 10);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_nested_member_w_identifier_as_var_and_entity(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Point;

    typedef struct {
        Point start;
        Point stop;
    } Line;

    ecs_entity_t ecs_id(Point) = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t ecs_id(Line) = ecs_struct(world, {
        .members = {
            {"start", ecs_id(Point)},
            {"stop", ecs_id(Point)}
        }
    });

    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);
    ecs_entity_t foo_start = ecs_entity(world, { .name = "foo.start" });
    test_assert(foo_start != 0);
    ecs_entity_t foo_start_x = ecs_entity(world, { .name = "foo.start.x" });
    test_assert(foo_start_x != 0);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "foo", Line);
    *(Line*)var->value.ptr = (Line){{10, 20}, {30, 40}};

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo.start.x", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_entity_t));
        test_assert(v.ptr != NULL);
        test_uint(*(ecs_entity_t*)v.ptr, foo_start_x);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        int32_t v = 0;
        const char *ptr = ecs_expr_run(
            world, "$foo.start.x", &ecs_value_ptr(ecs_i32_t, &v), &desc);
        test_assert(ptr != NULL);
        test_assert(ptr[0] == 0);
        test_int(v, 10);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_identifier_as_const_var(void) {
    ecs_world_t *world = ecs_init();

    int32_t value = 10;

    test_assert(0 != ecs_const_var(world, {
        .name = "FOO",
        .type = ecs_id(ecs_i32_t),
        .value = &value
    }));

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "FOO", &v, NULL) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int32_t*)v.ptr, 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_expr_w_identifier_as_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int32_t*)var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "10 + foo", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int64_t*)v.ptr, 10 + 20);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_initializer_w_identifier_as_var(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", ecs_i32_t);
    *(int32_t*)x_var->value.ptr = 10;
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", ecs_i32_t);
    *(int32_t*)y_var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    Position p;
    ecs_value_t v = { .type = ecs_id(Position), .ptr = &p };
    test_assert(ecs_expr_run(world, "{x, y}", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(Position));
    test_assert(v.ptr != NULL);
    test_int(p.x, 10);
    test_int(p.y, 20);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_new_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new {}", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_int(ecs_get_type(world, e)->count, 0);

    ecs_fini(world);
}

static int expr_on_replace_position_invoked = 0;

static void expr_on_replace_position(ecs_iter_t *it) {
    expr_on_replace_position_invoked ++;
    test_int(it->count, 1);
}

void Expr_new_entity_w_component_w_on_replace(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_set_hooks(world, Position, {
        .on_replace = expr_on_replace_position
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    expr_on_replace_position_invoked = 0;

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new { Position: {10, 20} }", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_int(ecs_get_type(world, e)->count, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);
    test_int(expr_on_replace_position_invoked, 1);

    ecs_fini(world);
}

void Expr_new_entity_w_component(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new { Position: {10, 20} }", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_int(ecs_get_type(world, e)->count, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_entity_w_component_w_newline(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new {\n Position: {\n10, 20\n}\n}", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_int(ecs_get_type(world, e)->count, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_entity_w_kind(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new Position(10, 20)", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_int(ecs_get_type(world, e)->count, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_entity_w_component_w_vars(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x_var = ecs_script_vars_define(vars, "x", ecs_i32_t);
    *(int32_t*)x_var->value.ptr = 10;
    ecs_script_var_t *y_var = ecs_script_vars_define(vars, "y", ecs_i32_t);
    *(int32_t*)y_var->value.ptr = 20;

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding, .vars = vars };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new { Position: {x, y} }", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_int(ecs_get_type(world, e)->count, 1);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_new_named_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new Foo {}", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "Foo");

    ecs_fini(world);
}

void Expr_new_named_entity_w_component(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new Foo { Position: {10, 20} }", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "Foo");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_named_entity_w_kind(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new Position Foo(10, 20)", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "Foo");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_name_expr_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new \"Foo\" {}", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "Foo");

    ecs_fini(world);
}

void Expr_new_name_expr_entity_w_component(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new \"Foo\" { Position: {10, 20} }", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "Foo");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_name_expr_entity_w_kind(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x;
        int32_t y;
    } Position;

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    test_assert(ecs_expr_run(world, "new Position \"Foo\"(10, 20)", &v, &desc) != NULL);
    test_assert(e != 0);
    test_assert(ecs_is_alive(world, e));
    test_str(ecs_get_name(world, e), "Foo");

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_fini(world);
}

void Expr_new_entity_w_unterminated_scope(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_entity_t e = 0;
    ecs_value_t v = { .type = ecs_id(ecs_entity_t), .ptr = &e };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "new {", &v, &desc) == NULL);
    test_assert(e == 0);

    ecs_fini(world);
}

void Expr_var_element_map_i64_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure(var->value.ptr, 10) = 100;
    *(int32_t*)ecs_map_ensure(var->value.ptr, 20) = 200;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[10]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 100);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[20]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 200);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_entity_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e1 = ecs_entity(world, { .name = "e1" });
    ecs_entity_t e2 = ecs_entity(world, { .name = "e2" });

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = ecs_id(ecs_entity_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure(var->value.ptr, e1) = 100;
    *(int32_t*)ecs_map_ensure(var->value.ptr, e2) = 200;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[e1]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 100);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[e2]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 200);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_enum_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t c = ecs_enum_init(world, &(ecs_enum_desc_t){
        .entity = ecs_entity(world, {.name = "Color"}),
        .constants = {
            {"Red"}, {"Green"}, {"Blue"}
        }
    });

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = c,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure(var->value.ptr, 0) = 100;
    *(int32_t*)ecs_map_ensure(var->value.ptr, 1) = 200;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[Red]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 100);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[Green]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 200);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_bitmask_i32(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t b = ecs_bitmask_init(world, &(ecs_bitmask_desc_t){
        .entity = ecs_entity(world, {.name = "Toppings"}),
        .constants = {
            {"Lettuce"}, {"Bacon"}, {"Tomato"}
        }
    });

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = b,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure(var->value.ptr, 1) = 100;
    *(int32_t*)ecs_map_ensure(var->value.ptr, 3) = 200;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[Lettuce]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 100);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[Lettuce|Bacon]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 200);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_expr_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure(var->value.ptr, 30) = 100;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[10 + 20]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 100);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_struct(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y, z;
    } N;

    ecs_entity_t n = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = n
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    N *value = ecs_map_ensure_alloc_t((ecs_map_t*)var->value.ptr, N, 10);
    value->x = 1;
    value->y = 2;
    value->z = 3;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[10]", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, n);
        test_int(((N*)v.ptr)->x, 1);
        test_int(((N*)v.ptr)->y, 2);
        test_int(((N*)v.ptr)->z, 3);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_struct_member(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int32_t x, y, z;
    } N;

    ecs_entity_t n = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "N"}),
        .members = {
            {"x", ecs_id(ecs_i32_t)},
            {"y", ecs_id(ecs_i32_t)},
            {"z", ecs_id(ecs_i32_t)}
        }
    });

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = n
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    N *value = ecs_map_ensure_alloc_t((ecs_map_t*)var->value.ptr, N, 10);
    value->x = 1;
    value->y = 2;
    value->z = 3;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[10].x", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 1);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        const char *ptr = ecs_expr_run(world, "foo[10].z", &v, &desc);
        test_assert(ptr != NULL);
        test_assert(!ptr[0]);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 3);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_var_element_map_missing_key(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t m = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "map" }),
        .key_type = ecs_id(ecs_i64_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "foo", m);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure(var->value.ptr, 10) = 100;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "foo[30]", &v, &desc) == NULL);
    }

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_global_mut_var(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 10;

    test_assert(0 != ecs_mut_var(world, {
        .name = "FOO",
        .type = ecs_id(ecs_i32_t),
        .value = &v
    }));

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, "FOO + 20",
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_scoped_global_mut_var(void) {
    ecs_world_t *world = ecs_init();

    int32_t v = 10;

    ecs_entity_t parent = ecs_entity(world, {
        .name = "parent"
    });

    test_assert(0 != ecs_mut_var(world, {
        .name = "FOO",
        .parent = parent,
        .type = ecs_id(ecs_i32_t),
        .value = &v
    }));

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world, 
        "parent.$FOO + 20",
        &ecs_value_ptr(ecs_i32_t, &v), &desc);
    test_assert(ptr != NULL);
    test_assert(ptr[0] == 0);
    test_int(v, 30);

    ecs_fini(world);
}

void Expr_identifier_as_mut_var(void) {
    ecs_world_t *world = ecs_init();

    int32_t value = 10;

    test_assert(0 != ecs_mut_var(world, {
        .name = "FOO",
        .type = ecs_id(ecs_i32_t),
        .value = &value
    }));

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "FOO", &v, NULL) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_uint(*(int32_t*)v.ptr, 10);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_has_component(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "e?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_set(world, e, Position, {10, 20});

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "e?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_tag(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t on_fire = ecs_entity(world, { .name = "OnFire" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "e?[OnFire]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_add_id(world, e, on_fire);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "e?[OnFire]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t likes = ecs_entity(world, { .name = "Likes" });
    ecs_entity_t pizza = ecs_entity(world, { .name = "Pizza" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[(Likes, Pizza)]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_add_pair(world, e, likes, pizza);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[(Likes, Pizza)]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_singleton(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_singleton_set(world, Position, {10, 20});

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_singleton_pair(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t state = ecs_entity(world, { .name = "State" });
    ecs_entity_t playing = ecs_entity(world, { .name = "Playing" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "$?[(State, Playing)]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_add_pair(world, state, state, playing);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "$?[(State, Playing)]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_not(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "!e?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_set(world, e, Position, {10, 20});

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "!e?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_w_space_before(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "e ?[Position]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_has_question_space_bracket_not_has(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set(world, e, Position, {10, 20});

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_value_t v = {0};
    const char *ptr = ecs_expr_run(world, "e ? [Position]", &v, &desc);
    test_assert(ptr != NULL);
    test_assert(strchr(ptr, '?') != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, e);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_has_pair_w_enum_constant_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t state = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "State" }),
        .constants = {
            {"Playing"}, {"Paused"}
        }
    });

    test_assert(state != 0);
    ecs_entity_t playing = ecs_lookup(world, "State.Playing");
    test_assert(playing != 0);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[(State, Playing)]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_add_pair(world, e, state, playing);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[(State, Playing)]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_has_w_entity_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, {.name = "Position"}),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_entity_t);
    *(ecs_entity_t*)var->value.ptr = e;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$foo?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_set(world, e, Position, {10, 20});

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$foo?[Position]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_has_in_binary_expr(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t on_fire = ecs_entity(world, { .name = "OnFire" });
    ecs_entity_t frozen = ecs_entity(world, { .name = "Frozen" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    ecs_add_id(world, e, on_fire);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[OnFire] && e?[Frozen]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[OnFire] || e?[Frozen]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_add_id(world, e, frozen);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(
            world, "e?[OnFire] && e?[Frozen]", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_assert(v.ptr != NULL);
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_fini(world);
}

void Expr_member_of_large_struct_var_no_leak(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t large = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Large" }),
        .members = {
            { .name = "x", .type = ecs_id(ecs_i32_t) },
            { .name = "pad", .type = ecs_id(ecs_i32_t), .count = 1024 }
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(vars, "big", large);
    ((int32_t*)var->value.ptr)[0] = 10;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "big.x", &v, &desc) != NULL);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    int64_t balance_before = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;

    int32_t i;
    for (i = 0; i < 100; i ++) {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "big.x", &v, &desc) != NULL);
        test_uint(v.type, ecs_id(ecs_i32_t));
        test_int(*(ecs_i32_t*)v.ptr, 10);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    int64_t balance_after = (ecs_os_api_malloc_count + 
        ecs_os_api_calloc_count) - ecs_os_api_free_count;
    test_int(0, balance_after - balance_before);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_i32_1_i_case_one_line(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr =
    HEAD "match i { 1: 10 }";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_match_i32_2_i_cases_one_line(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "i", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    const char *expr =
    HEAD "match i { 1: 10; 2: 20 }";

    ecs_script_t *s = ecs_expr_parse(world, expr, &desc);
    test_assert(s != NULL);

    {
        *(int32_t*)var->value.ptr = 1;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 10);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    {
        *(int32_t*)var->value.ptr = 2;
        ecs_value_t result = {0};
        test_assert(0 == ecs_expr_eval(s, &result, &desc));
        test_assert(result.type == ecs_id(ecs_i64_t));
        test_int(*(int64_t*)result.ptr, 20);
        ecs_ptr_free(world, result.type, result.ptr);
    }

    ecs_script_vars_fini(vars);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_platform_consts(void) {
#ifdef FLECS_SCRIPT_PLATFORM
    ecs_world_t *world = ecs_init();

    ECS_IMPORT(world, FlecsScriptPlatform);

    ecs_entity_t os_var = ecs_lookup(world, "flecs.script.platform.os");
    test_assert(os_var != 0);
    ecs_value_t os = ecs_const_var_get(world, os_var);
    test_assert(os.type == ecs_id(ecs_string_t));
    test_assert(os.ptr != NULL);
    test_assert(*(char**)os.ptr != NULL);

    ecs_entity_t mobile_var = ecs_lookup(
        world, "flecs.script.platform.mobile");
    test_assert(mobile_var != 0);
    ecs_value_t mobile = ecs_const_var_get(world, mobile_var);
    test_assert(mobile.type == ecs_id(ecs_bool_t));
    test_assert(mobile.ptr != NULL);
    test_bool(*(bool*)mobile.ptr, false);

    const char *expr =
    HEAD "using flecs.script"
    LINE "const tier: i32 = match platform.mobile {"
    LINE "  true: 1"
    LINE "  _: 2"
    LINE "}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(ecs_const_var_get_t(world, "tier", ecs_i32_t), 2);

    ecs_fini(world);
#else
    test_assert(true);
#endif
}

void Expr_match_bool_enum_const_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Quality(Low, Medium, High)"
    LINE "export const flag: bool = false"
    LINE "export const q: Quality = match flag {"
    LINE "  true: Low"
    LINE "  _: High"
    LINE "}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    ecs_entity_t q_var = ecs_lookup(world, "q");
    test_assert(q_var != 0);
    ecs_value_t q = ecs_const_var_get(world, q_var);
    test_assert(q.ptr != NULL);
    test_int(*(int32_t*)q.ptr, 2);

    ecs_fini(world);
}

void Expr_match_bool_enum_const_var_to_mut_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Quality(Low, Medium, High)"
    LINE "export const flag: bool = false"
    LINE "export const q: Quality = match flag {"
    LINE "  true: Low"
    LINE "  _: High"
    LINE "}"
    LINE "export mut r: Quality = q";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t r = ecs_lookup(world, "r");
    test_assert(r != 0);
    ecs_value_t rv = ecs_mut_var_get(world, r);
    test_assert(rv.ptr != NULL);
    test_int(*(int32_t*)rv.ptr, 2);

    ecs_fini(world);
}

void Expr_enum_const_var_to_mut_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Quality(Low, Medium, High)"
    LINE "export const q: Quality = High"
    LINE "export mut r: Quality = q";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t r = ecs_lookup(world, "r");
    test_assert(r != 0);
    ecs_value_t rv = ecs_mut_var_get(world, r);
    test_assert(rv.ptr != NULL);
    test_int(*(int32_t*)rv.ptr, 2);

    ecs_fini(world);
}

void Expr_bool_mul_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true * 1.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 1.5);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "false * 1.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_flt_mul_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "1.5 * true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 1.5);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "1.5 * false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_add_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true + 1.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 2.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_sub_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true - 1.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, -0.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_div_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true / 2.0", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 0.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_flt_div_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "1.5 / true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 1.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_mul_int(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true * 6", &v, &desc) != NULL);
    test_assert(v.ptr != NULL);
    test_int(*(int8_t*)v.ptr, 6);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_mul_bool(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true * true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 1);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "true + true", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 2);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "true - false", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i32_t));
    test_assert(v.ptr != NULL);
    test_int(*(int32_t*)v.ptr, 1);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bool_var_mul_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "on_off", ecs_bool_t);
    *(bool*)var->value.ptr = true;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "6.0 * $on_off", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 6.0);
    ecs_ptr_free(world, v.type, v.ptr);

    *(bool*)var->value.ptr = false;

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "6.0 * $on_off", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_bool_var_mul_flt_lvalue(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "on_off", ecs_bool_t);
    *(bool*)var->value.ptr = true;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    float f = 0;
    ecs_value_t v = { .type = ecs_id(ecs_f32_t), .ptr = &f };
    test_assert(ecs_expr_run(world, "6 * $on_off", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f32_t));
    test_flt(f, 6.0);

    *(bool*)var->value.ptr = false;
    test_assert(ecs_expr_run(world, "6 * $on_off", &v, &desc) != NULL);
    test_flt(f, 0);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_iptr_var_mul_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "v", ecs_id(ecs_iptr_t));
    *(ecs_iptr_t*)var->value.ptr = 3;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$v * 1.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 4.5);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_uptr_var_mul_flt(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(
        vars, "v", ecs_id(ecs_uptr_t));
    *(ecs_uptr_t*)var->value.ptr = 4;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$v * 1.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_assert(v.ptr != NULL);
    test_flt(*(double*)v.ptr, 6.0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_count_array(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_array(world, {
        .type = ecs_id(ecs_i32_t), .count = 3
    });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define_id(vars, "values", type);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *ptr = ecs_expr_run(world, "values.count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 3);
    ecs_ptr_free(world, result.type, result.ptr);

    desc = (ecs_expr_eval_desc_t){
        .vars = vars, .disable_folding = disable_folding
    };
    result = (ecs_value_t){0};
    ptr = ecs_expr_run(world, "$values.count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 3);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_inline_array(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_struct(world, {
        .members = {
            {"before", ecs_id(ecs_i32_t)},
            {"values", ecs_id(ecs_i32_t), .count = 4}
        }
    });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define_id(vars, "data", type);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *ptr = ecs_expr_run(world, "data.values.count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 4);
    ecs_ptr_free(world, result.type, result.ptr);

    desc = (ecs_expr_eval_desc_t){
        .vars = vars, .disable_folding = disable_folding
    };
    result = (ecs_value_t){0};
    ptr = ecs_expr_run(world, "$data.values.count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 4);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_vector_empty(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define_id(vars, "values", type);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *ptr = ecs_expr_run(world, "values.count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 0);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_vector(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(vars, "values", type);
    ecs_vec_set_count_t(NULL, var->value.ptr, int32_t, 3);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *val = ecs_expr_run(world, "values.count()", &result, &desc);
    test_assert(val != NULL);
    test_assert(!val[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 3);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_collection_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_expr_eval_desc_t desc = {
        .vars = NULL, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *ptr = ecs_expr_run(world, "[10, 20, 30].count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 3);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_fini(world);
}

void Expr_count_map_empty(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_map_type(world, {
        .key_type = ecs_id(ecs_i64_t), .type = ecs_id(ecs_i32_t)
    });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define_id(vars, "values", type);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *ptr = ecs_expr_run(world, "values.count()", &result, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 0);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_map(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_map_type(world, {
        .key_type = ecs_id(ecs_i64_t), .type = ecs_id(ecs_i32_t)
    });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(vars, "values", type);
    ecs_map_t *map = var->value.ptr;
    ecs_map_init_if(map, NULL);
    ecs_map_ensure(map, 10);
    ecs_map_ensure(map, 20);
    ecs_map_ensure(map, 20);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};
    const char *val = ecs_expr_run(world, "values.count()", &result, &desc);
    test_assert(val != NULL);
    test_assert(!val[0]);
    test_uint(result.type, ecs_id(ecs_i32_t));
    test_assert(result.ptr != NULL);
    test_int(*(int32_t*)result.ptr, 2);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_w_arguments(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t type = ecs_vector(world, { .type = ecs_id(ecs_i32_t) });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define_id(vars, "values", type);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};

    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "values.count(10)", &result, &desc) == NULL);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_count_non_collection(void) {
    ecs_world_t *world = ecs_init();
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "value", ecs_i32_t);
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };
    ecs_value_t result = {0};

    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "value.count()", &result, &desc) == NULL);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_uptr_var_add_uptr_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    *(ecs_uptr_t*)ecs_script_vars_define_id(
        vars, "a", ecs_id(ecs_uptr_t))->value.ptr = 3;
    *(ecs_uptr_t*)ecs_script_vars_define_id(
        vars, "b", ecs_id(ecs_uptr_t))->value.ptr = 4;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$a + $b", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_uptr_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_uptr_t*)v.ptr, 7);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_iptr_var_add_iptr_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    *(ecs_iptr_t*)ecs_script_vars_define_id(
        vars, "a", ecs_id(ecs_iptr_t))->value.ptr = 3;
    *(ecs_iptr_t*)ecs_script_vars_define_id(
        vars, "b", ecs_id(ecs_iptr_t))->value.ptr = -4;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$a + $b", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_iptr_t));
    test_assert(v.ptr != NULL);
    test_int(*(ecs_iptr_t*)v.ptr, -1);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_byte_var_eq_byte_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    *(ecs_byte_t*)ecs_script_vars_define_id(
        vars, "a", ecs_id(ecs_byte_t))->value.ptr = 3;
    *(ecs_byte_t*)ecs_script_vars_define_id(
        vars, "b", ecs_id(ecs_byte_t))->value.ptr = 3;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$a == $b", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_id_var_eq_id_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    *(ecs_id_t*)ecs_script_vars_define_id(
        vars, "a", ecs_id(ecs_id_t))->value.ptr = 4294967301;
    *(ecs_id_t*)ecs_script_vars_define_id(
        vars, "b", ecs_id(ecs_id_t))->value.ptr = 4294967301;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$a == $b", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_bool_t));
    test_assert(v.ptr != NULL);
    test_bool(*(bool*)v.ptr, true);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_entity_var_add_entity_var(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    *(ecs_entity_t*)ecs_script_vars_define_id(
        vars, "a", ecs_id(ecs_entity_t))->value.ptr = 1;
    *(ecs_entity_t*)ecs_script_vars_define_id(
        vars, "b", ecs_id(ecs_entity_t))->value.ptr = 2;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    ecs_log_set_level(-4);
    ecs_value_t v = {0};
    test_assert(ecs_expr_run(world, "$a + $b", &v, &desc) == NULL);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_w_large_var_case(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t type = ecs_array(world, {
        .type = ecs_id(ecs_f32_t), .count = 2000
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x = ecs_script_vars_define(vars, "x", ecs_i32_t);
    ecs_script_var_t *b = ecs_script_vars_define_id(vars, "b", type);
    *(int32_t*)x->value.ptr = 1;
    ((float*)b->value.ptr)[1999] = 10;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    ecs_value_t result = {0};
    test_assert(ecs_expr_run(world, 
        "match $x {\n  1: $b\n  2: $b\n}", &result, &desc) != NULL);
    test_assert(result.type == type);
    test_assert(result.ptr != NULL);
    test_flt(((float*)result.ptr)[1999], 10);
    ecs_ptr_free(world, result.type, result.ptr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_match_w_string_var_case(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x = ecs_script_vars_define(vars, "x", ecs_i32_t);
    ecs_script_var_t *s = ecs_script_vars_define(vars, "s", ecs_string_t);
    *(int32_t*)x->value.ptr = 2;
    *(char**)s->value.ptr = ecs_os_strdup("Hello");

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    char *str = ecs_os_strdup("World");
    ecs_value_t result = { .type = ecs_id(ecs_string_t), .ptr = &str };
    test_assert(ecs_expr_run(world, 
        "match $x {\n  1: \"Foo\"\n  2: $s\n}", &result, &desc) != NULL);
    test_str(str, "Hello");
    test_assert(str != *(char**)s->value.ptr);
    ecs_os_free(str);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_initializer_w_many_var_elements(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t type = ecs_array(world, {
        .type = ecs_id(ecs_i32_t), .count = 300
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x = ecs_script_vars_define(vars, "x", ecs_i32_t);
    *(int32_t*)x->value.ptr = 7;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, .type = type };

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendch(&buf, '[');
    for (int i = 0; i < 300; i ++) {
        if (i) {
            ecs_strbuf_appendlit(&buf, ", ");
        }
        ecs_strbuf_appendlit(&buf, "$x + 1");
    }
    ecs_strbuf_appendch(&buf, ']');
    char *expr = ecs_strbuf_get(&buf);

    int32_t result[300] = {0};
    ecs_value_t v = { .type = type, .ptr = result };
    test_assert(ecs_expr_run(world, expr, &v, &desc) != NULL);
    for (int i = 0; i < 300; i ++) {
        test_int(result[i], 8);
    }

    ecs_os_free(expr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_dynamic_initializer_w_many_var_elements(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t type = ecs_vector(world, {
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x = ecs_script_vars_define(vars, "x", ecs_i32_t);
    *(int32_t*)x->value.ptr = 7;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding, .type = type };

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    ecs_strbuf_appendch(&buf, '[');
    for (int i = 0; i < 300; i ++) {
        if (i) {
            ecs_strbuf_appendlit(&buf, ", ");
        }
        ecs_strbuf_appendlit(&buf, "$x + 1");
    }
    ecs_strbuf_appendch(&buf, ']');
    char *expr = ecs_strbuf_get(&buf);

    ecs_value_t v = { .type = type, .ptr = NULL };
    test_assert(ecs_expr_run(world, expr, &v, &desc) != NULL);
    ecs_vec_t *vec = v.ptr;
    test_int(ecs_vec_count(vec), 300);
    for (int i = 0; i < 300; i ++) {
        test_int(ecs_vec_get_t(vec, int32_t, i)[0], 8);
    }

    ecs_ptr_free(world, type, v.ptr);
    ecs_os_free(expr);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

static void *expr_tracked_ptr;
static bool expr_tracked_freed;
static ecs_os_api_free_t expr_prev_free;

static void expr_tracking_free(void *ptr) {
    if (ptr && ptr == expr_tracked_ptr) {
        expr_tracked_freed = true;
    }
    expr_prev_free(ptr);
}

void Expr_method_into_existing_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t foo = ecs_entity(world, { .name = "Foo" });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *e = ecs_script_vars_define(vars, "e", ecs_entity_t);
    *(ecs_entity_t*)e->value.ptr = foo;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    char *str = ecs_os_strdup("old");
    expr_tracked_ptr = str;
    expr_tracked_freed = false;
    expr_prev_free = ecs_os_api.free_;
    ecs_os_api.free_ = expr_tracking_free;

    ecs_value_t v = { .type = ecs_id(ecs_string_t), .ptr = &str };
    const char *ptr = ecs_expr_run(world, "$e.name()", &v, &desc);

    ecs_os_api.free_ = expr_prev_free;

    test_assert(ptr != NULL);
    test_str(str, "Foo");
    test_bool(expr_tracked_freed, true);
    ecs_os_free(str);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolated_string_into_existing_string(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x = ecs_script_vars_define(vars, "x", ecs_i32_t);
    *(int32_t*)x->value.ptr = 10;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    char *str = ecs_os_strdup("old");
    expr_tracked_ptr = str;
    expr_tracked_freed = false;
    expr_prev_free = ecs_os_api.free_;
    ecs_os_api.free_ = expr_tracking_free;

    ecs_value_t v = { .type = ecs_id(ecs_string_t), .ptr = &str };
    const char *ptr = ecs_expr_run(world, "\"a{$x}\"", &v, &desc);

    ecs_os_api.free_ = expr_prev_free;

    test_assert(ptr != NULL);
    test_str(str, "a10");
    test_bool(expr_tracked_freed, true);
    ecs_os_free(str);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_entity_method_on_0_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *e = ecs_script_vars_define(vars, "e", ecs_entity_t);
    *(ecs_entity_t*)e->value.ptr = 0;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    ecs_log_set_level(-4);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.name()", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.path()", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.parent()", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.has(flecs.core.Name)", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_entity_method_on_dead_entity(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t dead = ecs_new(world);
    ecs_delete(world, dead);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *e = ecs_script_vars_define(vars, "e", ecs_entity_t);
    *(ecs_entity_t*)e->value.ptr = dead;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    ecs_log_set_level(-4);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.name()", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.path()", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.parent()", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$e.has(flecs.core.Name)", &v, &desc) == NULL);
        test_assert(v.ptr == NULL);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_collection_literal_types_w_same_short_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t fa = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "a.Foo" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    ecs_entity_t fb = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "b.Foo" }),
        .members = {{"x", ecs_id(ecs_i32_t)}}
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define_id(vars, "fa", fa);
    ecs_script_vars_define_id(vars, "fb", fb);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    ecs_entity_t types[3];
    const char *exprs[3] = { "[$fa, $fa]", "[$fb, $fb]", "[$fb, $fb]" };
    for (int i = 0; i < 3; i ++) {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, exprs[i], &v, &desc) != NULL);
        types[i] = v.type;
        ecs_ptr_free(world, v.type, v.ptr);
    }

    test_assert(types[0] != types[1]);
    test_assert(types[1] == types[2]);

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "[$fa, $fa]", &v, &desc) != NULL);
        test_assert(v.type == types[0]);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_id_var_eq_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    *(ecs_id_t*)ecs_script_vars_define_id(
        vars, "a", ecs_id(ecs_id_t))->value.ptr = 4294967301;

    ecs_expr_eval_desc_t desc = { 
        .vars = vars, .disable_folding = disable_folding };

    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$a == 5", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_bool(*(bool*)v.ptr, false);
        ecs_ptr_free(world, v.type, v.ptr);
    }
    {
        ecs_value_t v = {0};
        test_assert(ecs_expr_run(world, "$a == 4294967301", &v, &desc) != NULL);
        test_assert(v.type == ecs_id(ecs_bool_t));
        test_bool(*(bool*)v.ptr, true);
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_vector_func_array_of_struct_error_type_name(void) {
    ecs_world_t *world = ecs_init();

    ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsF32] = fn_sum_f32
        }
    });

    ecs_entity_t point = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Point" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_array(world, {
        .entity = ecs_entity(world, { .name = "Points" }),
        .type = point,
        .count = 2
    });

    const char *expr =
    HEAD "const p: Points = [{1, 2}, {3, 4}]"
    LINE "const s: f64 = sum($p)";

    ecs_script_eval_result_t result = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, &result) != 0);
    ecs_log_set_level(-1);

    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "type 'Points'") != NULL);
    test_assert(strstr(result.error, "type 'Point' is not") != NULL);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Expr_partial_initializer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    Position p = {1, 2};
    ecs_expr_eval_desc_t desc = {
        .disable_folding = disable_folding,
        .partial = true
    };

    const char *ptr = ecs_expr_run(
        world, "{y: 20}", &ecs_value_ptr(Position, &p), &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);
    test_int(p.x, 1);
    test_int(p.y, 20);

    ptr = ecs_expr_run(
        world, "{x: 10 + 5}", &ecs_value_ptr(Position, &p), &desc);
    test_assert(ptr != NULL);
    test_int(p.x, 15);
    test_int(p.y, 20);

    ecs_fini(world);
}

void Expr_partial_nested_initializer(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_entity_t line = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Line" }),
        .members = {
            {"start", ecs_id(Position)},
            {"stop", ecs_id(Position)}
        }
    });

    Position l[2] = {{1, 2}, {3, 4}};
    ecs_expr_eval_desc_t desc = {
        .disable_folding = disable_folding,
        .partial = true
    };

    ecs_value_t v = { .type = line, .ptr = l };
    const char *ptr = ecs_expr_run(world, "{stop: {30, 40}}", &v, &desc);
    test_assert(ptr != NULL);
    test_int(l[0].x, 1);
    test_int(l[0].y, 2);
    test_int(l[1].x, 30);
    test_int(l[1].y, 40);

    ecs_fini(world);
}

void Expr_conditional(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: i32 = true ? 1 : 2"
    LINE "export const b: i32 = false ? 1 : 2"
    LINE "export const c: f64 = 2 > 1 ? 1.5 : 2"
    LINE "export const d: i32 = 1 + 2 == 3 ? 3 * 3 : 2 * 2"
    LINE "export const e: string = false ? \"foo\" : \"bar\""
    LINE "export const r_a = a"
    LINE "export const r_b = b"
    LINE "export const r_c = c"
    LINE "export const r_d = d"
    LINE "export const r_e = e";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "r_a")).ptr, 1);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "r_b")).ptr, 2);
    test_flt(*(double*)ecs_const_var_get(world, ecs_lookup(world, "r_c")).ptr, 1.5);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "r_d")).ptr, 9);
    test_str(*(char**)ecs_const_var_get(world, ecs_lookup(world, "r_e")).ptr, "bar");

    ecs_fini(world);
}

void Expr_conditional_nested(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "false ? 1 : false ? 2 : 3", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, 3);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "true ? false ? 1 : 2 : 3", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, 2);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "(true ? 1 : 2) + 1", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_conditional_non_bool_condition(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "5 ? 1 : 2", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, 1);
    ecs_ptr_free(world, v.type, v.ptr);

    v = (ecs_value_t){0};
    test_assert(ecs_expr_run(world, "0 ? 1 : 2", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

static int32_t expr_conditional_count = 0;

static void expr_conditional_func(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    expr_conditional_count ++;
    *(int32_t*)result->ptr = *(int32_t*)argv[0].ptr;
}

void Expr_conditional_evaluates_one_branch(void) {
    ecs_world_t *world = ecs_init();

    expr_conditional_count = 0;

    ecs_function(world, {
        .name = "count_call",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"v", ecs_id(ecs_i32_t)}},
        .callback = expr_conditional_func
    });

    const char *expr =
    HEAD "export mut flag: bool = true"
    LINE "export const a: i32 = flag ? count_call(1) : count_call(2)";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "a")).ptr, 1);
    test_int(expr_conditional_count, 1);

    ecs_fini(world);
}

void Expr_conditional_collection_branches(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct P(x: i32)"
    LINE "const flag: bool = false"
    LINE "const v = flag ? [1, 2] : [3, 4]"
    LINE "e { P: {v[1]} }";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    const int32_t *r = ecs_get_id(world,
        ecs_lookup(world, "e"), ecs_lookup(world, "P"));
    test_assert(r != NULL);
    test_int(*r, 4);

    ecs_fini(world);
}

void Expr_conditional_unify_types(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true ? 1 : 2.5", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_f64_t));
    test_flt(*(double*)v.ptr, 1);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_error_conditional(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "true ? 1", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "true ? : 1", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "true ? 1 :", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_bitwise_xor(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "1 ^ 3", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, 2);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_bitwise_xor_precedence(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: i32 = 1 | 3 ^ 3"
    LINE "export const b: i32 = 7 ^ 3 & 1"
    LINE "export const c: i32 = 1 ^ 1 == 1";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "a")).ptr, 1);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "b")).ptr, 6);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "c")).ptr, 0);

    ecs_fini(world);
}

void Expr_bitwise_xor_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut m: i32 = 5"
    LINE "async {"
    LINE "  m = m ^ 1"
    LINE "}";
    ecs_entity_t s = ecs_script(world, { .code = expr, .ir = ir_enabled });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_script_tasks_progress(world);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "m")).ptr, 4);

    ecs_fini(world);
}

void Expr_bitwise_not(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a_i8: flecs.meta.i8 = 1"
    LINE "export const a_u8: flecs.meta.u8 = 1"
    LINE "export const a_i32: i32 = 1"
    LINE "export const a_u32: u32 = 1"
    LINE "export const a_i64: i64 = 1"
    LINE "export const a_u64: u64 = 1"
    LINE "export const r_i8 = ~a_i8"
    LINE "export const r_u8 = ~a_u8"
    LINE "export const r_i32 = ~a_i32"
    LINE "export const r_u32 = ~a_u32"
    LINE "export const r_i64 = ~a_i64"
    LINE "export const r_u64 = ~a_u64";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    test_int(*(int8_t*)ecs_const_var_get(world, ecs_lookup(world, "r_i8")).ptr, -2);
    test_int(*(uint8_t*)ecs_const_var_get(world, ecs_lookup(world, "r_u8")).ptr, 254);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "r_i32")).ptr, -2);
    test_uint(*(uint32_t*)ecs_const_var_get(world, ecs_lookup(world, "r_u32")).ptr, 4294967294u);
    test_int(*(int64_t*)ecs_const_var_get(world, ecs_lookup(world, "r_i64")).ptr, -2);
    test_uint(*(uint64_t*)ecs_const_var_get(world, ecs_lookup(world, "r_u64")).ptr, ~(uint64_t)1);

    ecs_fini(world);
}

void Expr_bitwise_not_precedence(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: i32 = ~1 & 7"
    LINE "export const b: i32 = ~(1 | 2) & 7"
    LINE "export const c: i32 = ~~5";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "a")).ptr, 6);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "b")).ptr, 4);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "c")).ptr, 5);

    ecs_fini(world);
}

void Expr_bitwise_not_var(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut m: i32 = 5"
    LINE "async {"
    LINE "  m = ~m"
    LINE "}";
    ecs_entity_t s = ecs_script(world, { .code = expr, .ir = ir_enabled });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_script_tasks_progress(world);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "m")).ptr, -6);

    ecs_fini(world);
}

void Expr_bitwise_not_literal(void) {
    ecs_world_t *world = ecs_init();

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "~0", &v, &desc) != NULL);
    test_uint(*(uint64_t*)v.ptr, ~(uint64_t)0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_error_bitwise_invalid_type(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "~1.5", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "~\"foo\"", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "~true", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "1.5 ^ 2", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_match_multiple_patterns(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut in_1: i32 = 1"
    LINE "export mut in_2: i32 = 2"
    LINE "export mut in_3: i32 = 3"
    LINE "export mut in_4: i32 = 4"
    LINE "export mut in_5: i32 = 5"
    LINE "export mut r_1: i32 = 0"
    LINE "export mut r_2: i32 = 0"
    LINE "export mut r_3: i32 = 0"
    LINE "export mut r_4: i32 = 0"
    LINE "export mut r_5: i32 = 0"
    LINE "async {"
    LINE "  r_1 = match in_1 { 1, 2: 10; 3, 4: 20; _: 30 }"
    LINE "  r_2 = match in_2 { 1, 2: 10; 3, 4: 20; _: 30 }"
    LINE "  r_3 = match in_3 { 1, 2: 10; 3, 4: 20; _: 30 }"
    LINE "  r_4 = match in_4 { 1, 2: 10; 3, 4: 20; _: 30 }"
    LINE "  r_5 = match in_5 { 1, 2: 10; 3, 4: 20; _: 30 }"
    LINE "}";
    ecs_entity_t s = ecs_script(world, { .code = expr, .ir = ir_enabled });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_script_tasks_progress(world);

    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r_1")).ptr, 10);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r_2")).ptr, 10);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r_3")).ptr, 20);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r_4")).ptr, 20);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r_5")).ptr, 30);

    ecs_fini(world);
}

void Expr_match_multiple_patterns_const(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: i32 = match 2 {"
    LINE "  1, 2, 3: 10"
    LINE "  4: 20"
    LINE "}"
    LINE "export const b: i32 = match 3 {"
    LINE "  1,"
    LINE "  2: 10"
    LINE "  3,"
    LINE "  4: 20"
    LINE "}";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "a")).ptr, 10);
    test_int(*(int32_t*)ecs_const_var_get(world, ecs_lookup(world, "b")).ptr, 20);

    ecs_fini(world);
}

void Expr_match_multiple_patterns_enum(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "enum Color(Red, Green, Blue)"
    LINE "export mut color: Color = Green"
    LINE "export mut r: i32 = 0"
    LINE "async {"
    LINE "  r = match color { Red, Green: 1; Blue: 2 }"
    LINE "}";
    ecs_entity_t s = ecs_script(world, { .code = expr, .ir = ir_enabled });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_script_tasks_progress(world);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r")).ptr, 1);

    ecs_fini(world);
}

void Expr_match_multiple_patterns_no_match(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    const char *expr =
    HEAD "export mut x: i32 = 5"
    LINE "export mut r: i32 = 0"
    LINE "async {"
    LINE "  r = match x { 1, 2: 10 }"
    LINE "}";
    ecs_entity_t s = ecs_script(world, { .code = expr, .ir = ir_enabled });
    test_assert(s != 0);
    test_assert(ecs_get(world, s, EcsScript)->error == NULL);

    ecs_script_tasks_progress(world);
    test_int(*(int32_t*)ecs_mut_var_get(world, ecs_lookup(world, "r")).ptr, 0);

    ecs_fini(world);
}

void Expr_error_match_multiple_patterns(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "match 1 { 1, }", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "match 1 { 1, : 2 }", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "match 1 { 1, _: 2 }", &v, &desc) == NULL);
    test_assert(ecs_expr_run(world, "match 1 { _, 1: 2 }", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_match_multiple_patterns_to_str(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "const i = 1"
        LINE "const r = match i { 1, 2: 10; 3, 4, 5: 20; _: 30 }",
        &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_str(str,
    HEAD "{"
    LINE "  const: i = 1"
    LINE "  const: r = match @i {"
    LINE "  1, 2: 10"
    LINE "  3, 4, 5: 20"
    LINE "  @_: 30"
    LINE "}"
    LINE ""
    LINE "}"
    LINE "");
    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

void Expr_conditional_vector_w_strings(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const c = true"
    LINE "export const r: string[] = c ? [\"a]\", \"b\\\"]\"] : [\"d\"]";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t v = ecs_const_var_get(world, ecs_lookup(world, "r"));
    char *str = ecs_ptr_to_expr(world, v.type, v.ptr);
    test_str(str, "[\"a]\", \"b\\\"]\"]");
    ecs_os_free(str);

    ecs_fini(world);
}

void Expr_bitwise_not_uptr(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export const a: uptr = 1"
    LINE "export const r = ~a";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_value_t v = ecs_const_var_get(world, ecs_lookup(world, "r"));
    test_uint(v.type, ecs_id(ecs_uptr_t));
    test_uint(*(ecs_uptr_t*)v.ptr, ~(ecs_uptr_t)1);

    ecs_fini(world);
}

void Expr_long_binary_chain(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_i64_t);
    *(int64_t*)var->value.ptr = 1;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 1000; i ++) {
        if (i) {
            ecs_strbuf_appendstr(&buf, " + ");
        }
        ecs_strbuf_appendstr(&buf, "foo");
    }
    char *expr = ecs_strbuf_get(&buf);

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, expr, &v, &desc) == NULL);
    ecs_log_set_level(-1);
    ecs_os_free(expr);

    for (int i = 0; i < 32; i ++) {
        if (i) {
            ecs_strbuf_appendstr(&buf, " + ");
        }
        ecs_strbuf_appendstr(&buf, "foo");
    }
    expr = ecs_strbuf_get(&buf);

    test_assert(ecs_expr_run(world, expr, &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_i64_t));
    test_assert(v.ptr != NULL);
    test_int(*(int64_t*)v.ptr, 32);
    ecs_ptr_free(world, v.type, v.ptr);
    ecs_os_free(expr);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolated_string_w_script_and_query(void) {
    ecs_world_t *world = ecs_init();

    ECS_TAG(world, Foo);
    ECS_TAG(world, Bar);

    const char *expr =
    HEAD "const x = \"{script { }}\""
    LINE "const y = \"{new Foo { query q { Bar } }}\"";

    test_assert(ecs_script_run(world, NULL, expr, NULL) == 0);

    ecs_fini(world);
}

void Expr_index_vector_of_interpolated_strings(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *i = ecs_script_vars_define(vars, "i", ecs_i32_t);
    *(int32_t*)i->value.ptr = 10;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    char *str = NULL;
    ecs_value_t v = { .type = ecs_id(ecs_string_t), .ptr = &str };
    test_assert(ecs_expr_run(world, "[\"a{$i}\", \"b\"][0]", &v, &desc) != NULL);
    test_str(str, "a10");
    ecs_os_free(str);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_string_w_escaped_single_quote(void) {
    ecs_world_t *world = ecs_init();

    char *str = NULL;
    ecs_value_t v = { .type = ecs_id(ecs_string_t), .ptr = &str };
    test_assert(ecs_expr_run(world, "\"it\\'s\"", &v, NULL) != NULL);
    test_str(str, "it's");
    ecs_os_free(str);

    ecs_fini(world);
}

void Expr_conditional_w_comment_in_vector(void) {
    ecs_world_t *world = ecs_init();

    test_assert(ecs_script_run(world, NULL,
        "const c = true ? [1, 2 /* ] */] : [3, 4]", NULL) == 0);

    ecs_fini(world);
}

void Expr_entity_has_func_w_0(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    test_assert(e != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, "e.has(0)", &v, &desc) == NULL);

    ecs_fini(world);
}

void Expr_parse_eval_var_type_changed(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_vars_define(vars, "foo", ecs_i32_t);

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = true };
    ecs_script_t *s = ecs_expr_parse(world, "$foo", &desc);
    test_assert(s != NULL);

    ecs_script_vars_t *vars2 = ecs_script_vars_init(world);
    ecs_script_vars_define(vars2, "foo", ecs_i64_t);
    desc.vars = vars2;

    int64_t v = 0;
    ecs_log_set_level(-4);
    test_assert(0 != ecs_expr_eval(s, &ecs_value_ptr(ecs_i64_t, &v), &desc));

    ecs_script_vars_fini(vars);
    ecs_script_vars_fini(vars2);
    ecs_script_free(s);

    ecs_fini(world);
}

void Expr_int_overflow_shift_and_division(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *max = ecs_script_vars_define(vars, "max", ecs_i64_t);
    *(int64_t*)max->value.ptr = INT64_MAX;
    ecs_script_var_t *min = ecs_script_vars_define(vars, "min", ecs_i64_t);
    *(int64_t*)min->value.ptr = INT64_MIN;
    ecs_script_var_t *s = ecs_script_vars_define(vars, "s", ecs_i64_t);
    *(int64_t*)s->value.ptr = 70;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    int64_t v = 0;
    test_assert(ecs_expr_run(world, "max + 1",
        &ecs_value_ptr(ecs_i64_t, &v), &desc) != NULL);
    test_int(v, INT64_MIN);
    test_assert(ecs_expr_run(world, "min * -1",
        &ecs_value_ptr(ecs_i64_t, &v), &desc) != NULL);
    test_int(v, INT64_MIN);
    test_assert(ecs_expr_run(world, "min % -1",
        &ecs_value_ptr(ecs_i64_t, &v), &desc) != NULL);
    test_int(v, 0);
    test_assert(ecs_expr_run(world, "1 << s",
        &ecs_value_ptr(ecs_i64_t, &v), &desc) != NULL);
    test_int(v, 64);
    test_assert(ecs_expr_run(world, "9223372036854775807 + 1",
        &ecs_value_ptr(ecs_i64_t, &v), &desc) != NULL);
    test_int(v, INT64_MIN);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_cast_int_literal_to_narrower_int(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct V(v: i8)"
    LINE "const a: i8 = 300"
    LINE "e { V: {a} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);
    test_assert(ecs_lookup(world, "e") == 0);

    ecs_fini(world);
}

void Expr_cast_out_of_range_float_to_int(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "f", ecs_f64_t);
    *(double*)var->value.ptr = 300.5;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    int8_t i8 = 0;
    test_assert(ecs_expr_run(world, "f",
        &ecs_value_ptr(ecs_i8_t, &i8), &desc) != NULL);
    test_int(i8, INT8_MAX);

    *(double*)var->value.ptr = -1e20;
    int32_t i32 = 0;
    test_assert(ecs_expr_run(world, "f",
        &ecs_value_ptr(ecs_i32_t, &i32), &desc) != NULL);
    test_int(i32, INT32_MIN);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_cast_float_literal_to_int_saturate_max(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        intptr_t iptr;
        uintptr_t uptr;
    } Ints;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)},
            {"iptr", ecs_id(ecs_iptr_t)},
            {"uptr", ecs_id(ecs_uptr_t)}
        }
    });

    Ints v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world,
        "{1e20, 1e20, 1e20, 1e20, 1e20, 1e20, 1e20, 1e20, 1e20, 1e20}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MAX);
    test_int(v.i16, INT16_MAX);
    test_int(v.i32, INT32_MAX);
    test_int(v.i64, INT64_MAX);
    test_uint(v.u8, UINT8_MAX);
    test_uint(v.u16, UINT16_MAX);
    test_uint(v.u32, UINT32_MAX);
    test_uint(v.u64, UINT64_MAX);
    test_int(v.iptr, INT64_MAX);
    test_uint(v.uptr, UINT64_MAX);

    ecs_fini(world);
}

void Expr_cast_float_literal_to_int_saturate_min(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        intptr_t iptr;
        uintptr_t uptr;
    } Ints;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)},
            {"iptr", ecs_id(ecs_iptr_t)},
            {"uptr", ecs_id(ecs_uptr_t)}
        }
    });

    Ints v = {
        .i8 = 1, .i16 = 1, .i32 = 1, .i64 = 1, .u8 = 1,
        .u16 = 1, .u32 = 1, .u64 = 1, .iptr = 1, .uptr = 1
    };
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world,
        "{-1e20, -1e20, -1e20, -1e20, -1e20, -1e20, -1e20, -1e20, -1e20, -1e20}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MIN);
    test_int(v.i16, INT16_MIN);
    test_int(v.i32, INT32_MIN);
    test_int(v.i64, INT64_MIN);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);
    test_int(v.iptr, INT64_MIN);
    test_uint(v.uptr, 0);

    ecs_fini(world);
}

void Expr_cast_float_literal_to_int_in_range(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        intptr_t iptr;
        uintptr_t uptr;
    } Ints;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)},
            {"iptr", ecs_id(ecs_iptr_t)},
            {"uptr", ecs_id(ecs_uptr_t)}
        }
    });

    Ints v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    const char *ptr = ecs_expr_run(world,
        "{-100.7, -30000.7, -2000000000.7, -9000000000.7, "
        "200.7, 60000.7, 4000000000.7, 10000000000000000000.0, "
        "-2000000000.7, 4000000000.7}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, -100);
    test_int(v.i16, -30000);
    test_int(v.i32, -2000000000);
    test_int(v.i64, -9000000000);
    test_uint(v.u8, 200);
    test_uint(v.u16, 60000);
    test_uint(v.u32, 4000000000u);
    test_uint(v.u64, 10000000000000000000u);
    test_int(v.iptr, -2000000000);
    test_uint(v.uptr, 4000000000u);

    ecs_fini(world);
}

void Expr_cast_f32_var_to_int_saturate(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        float f32;
        double f64;
    } Values;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)},
            {"f32", ecs_id(ecs_f32_t)},
            {"f64", ecs_id(ecs_f64_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "f", ecs_f32_t);
    *(float*)var->value.ptr = 1e20f;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    Values v = {0};
    const char *ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MAX);
    test_int(v.i16, INT16_MAX);
    test_int(v.i32, INT32_MAX);
    test_int(v.i64, INT64_MAX);
    test_uint(v.u8, UINT8_MAX);
    test_uint(v.u16, UINT16_MAX);
    test_uint(v.u32, UINT32_MAX);
    test_uint(v.u64, UINT64_MAX);
    test_flt(v.f32, 1e20f);
    test_flt(v.f64, (double)1e20f);

    *(float*)var->value.ptr = -1e20f;
    ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MIN);
    test_int(v.i16, INT16_MIN);
    test_int(v.i32, INT32_MIN);
    test_int(v.i64, INT64_MIN);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);
    test_flt(v.f32, -1e20f);
    test_flt(v.f64, (double)-1e20f);

    *(float*)var->value.ptr = 100.5f;
    ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, 100);
    test_int(v.i16, 100);
    test_int(v.i32, 100);
    test_int(v.i64, 100);
    test_uint(v.u8, 100);
    test_uint(v.u16, 100);
    test_uint(v.u32, 100);
    test_uint(v.u64, 100);
    test_flt(v.f32, 100.5f);
    test_flt(v.f64, 100.5);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_cast_f64_var_to_int_saturate(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        float f32;
        double f64;
    } Values;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)},
            {"f32", ecs_id(ecs_f32_t)},
            {"f64", ecs_id(ecs_f64_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "f", ecs_f64_t);
    *(double*)var->value.ptr = 1e20;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    Values v = {0};
    const char *ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MAX);
    test_int(v.i16, INT16_MAX);
    test_int(v.i32, INT32_MAX);
    test_int(v.i64, INT64_MAX);
    test_uint(v.u8, UINT8_MAX);
    test_uint(v.u16, UINT16_MAX);
    test_uint(v.u32, UINT32_MAX);
    test_uint(v.u64, UINT64_MAX);
    test_flt(v.f32, (float)1e20);
    test_flt(v.f64, 1e20);

    *(double*)var->value.ptr = -1e20;
    ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MIN);
    test_int(v.i16, INT16_MIN);
    test_int(v.i32, INT32_MIN);
    test_int(v.i64, INT64_MIN);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);
    test_flt(v.f32, (float)-1e20);
    test_flt(v.f64, -1e20);

    *(double*)var->value.ptr = -100.5;
    ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, -100);
    test_int(v.i16, -100);
    test_int(v.i32, -100);
    test_int(v.i64, -100);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);
    test_flt(v.f32, -100.5f);
    test_flt(v.f64, -100.5);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_cast_nan_to_int(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
    } Ints;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *f32 = ecs_script_vars_define(vars, "f", ecs_f32_t);
    *(float*)f32->value.ptr = NAN;
    ecs_script_var_t *f64 = ecs_script_vars_define(vars, "d", ecs_f64_t);
    *(double*)f64->value.ptr = NAN;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    Ints v = {
        .i8 = 1, .i16 = 1, .i32 = 1, .i64 = 1,
        .u8 = 1, .u16 = 1, .u32 = 1, .u64 = 1
    };
    const char *ptr = ecs_expr_run(world, "{f, f, f, f, f, f, f, f}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, 0);
    test_int(v.i16, 0);
    test_int(v.i32, 0);
    test_int(v.i64, 0);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);

    v = (Ints){
        .i8 = 1, .i16 = 1, .i32 = 1, .i64 = 1,
        .u8 = 1, .u16 = 1, .u32 = 1, .u64 = 1
    };
    ptr = ecs_expr_run(world, "{d, d, d, d, d, d, d, d}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, 0);
    test_int(v.i16, 0);
    test_int(v.i32, 0);
    test_int(v.i64, 0);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_cast_float_const_to_int_saturate(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
    } Ints;

    ecs_entity_t t = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Ints" }),
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)}
        }
    });

    const char *expr =
    HEAD "const hi: f32 = 1e20"
    LINE "const lo: f32 = -1e20"
    LINE "const dhi: f64 = 1e20"
    LINE "const dlo: f64 = -1e20"
    LINE "a { Ints: {hi, hi, hi, hi, hi, hi, hi, hi} }"
    LINE "b { Ints: {lo, lo, lo, lo, lo, lo, lo, lo} }"
    LINE "c { Ints: {dhi, dhi, dhi, dhi, dhi, dhi, dhi, dhi} }"
    LINE "d { Ints: {dlo, dlo, dlo, dlo, dlo, dlo, dlo, dlo} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t a = ecs_lookup(world, "a");
    test_assert(a != 0);
    ecs_entity_t b = ecs_lookup(world, "b");
    test_assert(b != 0);
    ecs_entity_t c = ecs_lookup(world, "c");
    test_assert(c != 0);
    ecs_entity_t d = ecs_lookup(world, "d");
    test_assert(d != 0);

    {
        const Ints *v = ecs_get_id(world, a, t);
        test_assert(v != NULL);
        test_int(v->i8, INT8_MAX);
        test_int(v->i16, INT16_MAX);
        test_int(v->i32, INT32_MAX);
        test_int(v->i64, INT64_MAX);
        test_uint(v->u8, UINT8_MAX);
        test_uint(v->u16, UINT16_MAX);
        test_uint(v->u32, UINT32_MAX);
        test_uint(v->u64, UINT64_MAX);
    }
    {
        const Ints *v = ecs_get_id(world, b, t);
        test_assert(v != NULL);
        test_int(v->i8, INT8_MIN);
        test_int(v->i16, INT16_MIN);
        test_int(v->i32, INT32_MIN);
        test_int(v->i64, INT64_MIN);
        test_uint(v->u8, 0);
        test_uint(v->u16, 0);
        test_uint(v->u32, 0);
        test_uint(v->u64, 0);
    }
    {
        const Ints *v = ecs_get_id(world, c, t);
        test_assert(v != NULL);
        test_int(v->i8, INT8_MAX);
        test_int(v->i16, INT16_MAX);
        test_int(v->i32, INT32_MAX);
        test_int(v->i64, INT64_MAX);
        test_uint(v->u8, UINT8_MAX);
        test_uint(v->u16, UINT16_MAX);
        test_uint(v->u32, UINT32_MAX);
        test_uint(v->u64, UINT64_MAX);
    }
    {
        const Ints *v = ecs_get_id(world, d, t);
        test_assert(v != NULL);
        test_int(v->i8, INT8_MIN);
        test_int(v->i16, INT16_MIN);
        test_int(v->i32, INT32_MIN);
        test_int(v->i64, INT64_MIN);
        test_uint(v->u8, 0);
        test_uint(v->u16, 0);
        test_uint(v->u32, 0);
        test_uint(v->u64, 0);
    }

    ecs_fini(world);
}

#if UINTPTR_MAX == UINT32_MAX
#define PTR_MAX_LITERALS "2147483647, 4294967295"
#define PTR_MIN_LITERAL "-2147483648"
#else
#define PTR_MAX_LITERALS "9223372036854775807, 18446744073709551615"
#define PTR_MIN_LITERAL "-9223372036854775808"
#endif

void Expr_cast_int_literal_to_int_limits(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        int8_t i8;
        int16_t i16;
        int32_t i32;
        int64_t i64;
        uint8_t u8;
        uint16_t u16;
        uint32_t u32;
        uint64_t u64;
        intptr_t iptr;
        uintptr_t uptr;
    } Ints;

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"i8", ecs_id(ecs_i8_t)},
            {"i16", ecs_id(ecs_i16_t)},
            {"i32", ecs_id(ecs_i32_t)},
            {"i64", ecs_id(ecs_i64_t)},
            {"u8", ecs_id(ecs_u8_t)},
            {"u16", ecs_id(ecs_u16_t)},
            {"u32", ecs_id(ecs_u32_t)},
            {"u64", ecs_id(ecs_u64_t)},
            {"iptr", ecs_id(ecs_iptr_t)},
            {"uptr", ecs_id(ecs_uptr_t)}
        }
    });

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    Ints v = {0};
    const char *ptr = ecs_expr_run(world,
        "{127, 32767, 2147483647, 9223372036854775807, "
        "255, 65535, 4294967295, 18446744073709551615, "
        PTR_MAX_LITERALS "}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MAX);
    test_int(v.i16, INT16_MAX);
    test_int(v.i32, INT32_MAX);
    test_int(v.i64, INT64_MAX);
    test_uint(v.u8, UINT8_MAX);
    test_uint(v.u16, UINT16_MAX);
    test_uint(v.u32, UINT32_MAX);
    test_uint(v.u64, UINT64_MAX);
    test_int(v.iptr, INTPTR_MAX);
    test_uint(v.uptr, UINTPTR_MAX);

    ptr = ecs_expr_run(world,
        "{-128, -32768, -2147483648, -9223372036854775808, "
        "0, 0, 0, 0, " PTR_MIN_LITERAL ", 0}",
        &(ecs_value_t){ .type = t, .ptr = &v }, &desc);
    test_assert(ptr != NULL);
    test_assert(!ptr[0]);

    test_int(v.i8, INT8_MIN);
    test_int(v.i16, INT16_MIN);
    test_int(v.i32, INT32_MIN);
    test_int(v.i64, INT64_MIN);
    test_uint(v.u8, 0);
    test_uint(v.u16, 0);
    test_uint(v.u32, 0);
    test_uint(v.u64, 0);
    test_int(v.iptr, INTPTR_MIN);
    test_uint(v.uptr, 0);

    ecs_fini(world);
}

void Expr_cast_int_literal_out_of_range_signed(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i8 = 128", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 128 is out of range for type flecs.meta.i8") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i8 = -129", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -129 is out of range for type flecs.meta.i8") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i16 = 32768", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 32768 is out of range for type flecs.meta.i16") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i16 = -32769", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -32769 is out of range for type flecs.meta.i16") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i32 = 2147483648", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 2147483648 is out of range for type flecs.meta.i32")
            != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i32 = -2147483649", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -2147483649 is out of range for type flecs.meta.i32")
            != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: i64 = 9223372036854775808", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 9223372036854775808 is out of range for type "
        "flecs.meta.i64") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: iptr = 9223372036854775808", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 9223372036854775808 is out of range for type "
        "flecs.meta.iptr") != NULL);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Expr_cast_int_literal_out_of_range_unsigned(void) {
    test_quarantine("8 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    ecs_script_eval_result_t result = {0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u8 = 256", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 256 is out of range for type flecs.meta.u8") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u8 = -1", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -1 is out of range for type flecs.meta.u8") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u16 = 65536", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 65536 is out of range for type flecs.meta.u16") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u16 = -1", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -1 is out of range for type flecs.meta.u16") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u32 = 4294967296", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value 4294967296 is out of range for type flecs.meta.u32")
            != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u32 = -1", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -1 is out of range for type flecs.meta.u32") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: u64 = -1", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -1 is out of range for type flecs.meta.u64") != NULL);
    ecs_os_free(result.error);

    result = (ecs_script_eval_result_t){0};
    test_assert(ecs_script_run_w_desc(world, NULL,
        "const a: uptr = -1", &ir_desc, &result) != 0);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error,
        "integer value -1 is out of range for type flecs.meta.uptr") != NULL);
    ecs_os_free(result.error);

    ecs_fini(world);
}

void Expr_math_vector_var_arg(void) {
    ecs_world_t *world = ecs_init();

#ifdef FLECS_SCRIPT_MATH
    ECS_IMPORT(world, FlecsScriptMath);

    ecs_entity_t type = ecs_vector(world, { .type = ecs_id(ecs_f64_t) });
    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(vars, "values", type);
    ecs_vec_set_count_t(NULL, var->value.ptr, double, 2);
    ecs_vec_get_t(var->value.ptr, double, 0)[0] = 3.0;
    ecs_vec_get_t(var->value.ptr, double, 1)[0] = 4.0;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding
    };

    double r = 0;
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world,
        "flecs.script.math.length($values)",
        &ecs_value_ptr(ecs_f64_t, &r), &desc) == NULL);

    ecs_script_vars_fini(vars);
#else
    test_assert(ecs_lookup(world, "flecs.script.math") == 0);
#endif

    ecs_fini(world);
}

void Expr_math_vector_type_arg(void) {
    ecs_world_t *world = ecs_init();

#ifdef FLECS_SCRIPT_MATH
    ECS_IMPORT(world, FlecsScriptMath);

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    double r = 0;
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world,
        "flecs.script.math.dot([1.0, 2.0], [3.0, 4.0])",
        &ecs_value_ptr(ecs_f64_t, &r), &desc) == NULL);
#else
    test_assert(ecs_lookup(world, "flecs.script.math") == 0);
#endif

    ecs_fini(world);
}

void Expr_math_perlin2_large_coordinate(void) {
    ecs_world_t *world = ecs_init();

#ifdef FLECS_SCRIPT_MATH
    ECS_IMPORT(world, FlecsScriptMath);

    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };

    double near = 0, far = 0;
    test_assert(ecs_expr_run(world,
        "flecs.script.math.perlin2(0.5, 0.5)",
        &ecs_value_ptr(ecs_f64_t, &near), &desc) != NULL);
    test_assert(ecs_expr_run(world,
        "flecs.script.math.perlin2(2147483648.5, 0.5)",
        &ecs_value_ptr(ecs_f64_t, &far), &desc) != NULL);
    test_flt(far, near);
#else
    test_assert(ecs_lookup(world, "flecs.script.math") == 0);
#endif

    ecs_fini(world);
}

void Expr_math_clamp_out_of_range_bounds(void) {
    ecs_world_t *world = ecs_init();

#ifdef FLECS_SCRIPT_MATH
    ECS_IMPORT(world, FlecsScriptMath);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(vars, "v", ecs_i8_t);
    *(int8_t*)var->value.ptr = 5;

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };

    int8_t r = 0;
    test_assert(ecs_expr_run(world,
        "flecs.script.math.clamp(v, 300.0, 400.0)",
        &ecs_value_ptr(ecs_i8_t, &r), &desc) != NULL);
    test_int(r, INT8_MAX);

    *(int8_t*)var->value.ptr = 5;
    test_assert(ecs_expr_run(world,
        "flecs.script.math.clamp(v, -400.0, -300.0)",
        &ecs_value_ptr(ecs_i8_t, &r), &desc) != NULL);
    test_int(r, INT8_MIN);

    ecs_script_vars_fini(vars);
#else
    test_assert(ecs_lookup(world, "flecs.script.math") == 0);
#endif

    ecs_fini(world);
}

void Expr_math_rng_self_copy(void) {
    ecs_world_t *world = ecs_init();

#ifdef FLECS_SCRIPT_MATH
    ECS_IMPORT(world, FlecsScriptMath);

    ecs_value_t v = ecs_value_new(world, ecs_id(EcsScriptRng));
    ecs_ptr_copy(world, ecs_id(EcsScriptRng), v.ptr, v.ptr);
    ecs_value_fini(world, &v);
#else
    test_assert(ecs_lookup(world, "flecs.script.math") == 0);
#endif

    ecs_fini(world);
}

void Expr_swizzle_string_members(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct T(x: string, y: string)"
    LINE "const t: T = {\"a\", \"b\"}"
    LINE "const u: T = {t.yx}"
    LINE "e { T: u }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(t != 0);
    test_assert(e != 0);
    char **v = ecs_get_mut_id(world, e, t);
    test_assert(v != NULL);
    test_str(v[0], "b");
    test_str(v[1], "a");

    ecs_fini(world);
}

void Expr_swizzle_string_members_no_initializer(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct T(x: string, y: string)"
    LINE "const t: T = {\"a\", \"b\"}"
    LINE "const u = t.yx"
    LINE "e { T: u }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(t != 0);
    test_assert(e != 0);
    char **v = ecs_get_mut_id(world, e, t);
    test_assert(v != NULL);
    test_str(v[0], "b");
    test_str(v[1], "a");

    ecs_fini(world);
}

void Expr_swizzle_string_members_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct T(x: string, y: string)"
    LINE "const t: T = {\"a\", \"b\"}"
    LINE "e { T: t.yx }"
    LINE "f { T: {t.yx} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t f = ecs_lookup(world, "f");
    test_assert(t != 0);
    test_assert(e != 0);
    test_assert(f != 0);
    char **v = ecs_get_mut_id(world, e, t);
    test_assert(v != NULL);
    test_str(v[0], "b");
    test_str(v[1], "a");
    v = ecs_get_mut_id(world, f, t);
    test_assert(v != NULL);
    test_str(v[0], "b");
    test_str(v[1], "a");

    ecs_fini(world);
}

void Expr_swizzle_string_members_array(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct T(x: string, y: string)"
    LINE "const t: T = {\"a\", \"b\"}"
    LINE "const v: T[] = [t.yx, t.xx]"
    LINE "e { T: v[1] }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t t = ecs_lookup(world, "T");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(t != 0);
    test_assert(e != 0);
    char **v = ecs_get_mut_id(world, e, t);
    test_assert(v != NULL);
    test_str(v[0], "a");
    test_str(v[1], "a");

    ecs_fini(world);
}

void Expr_error_assign_value_to_unreflected_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "e { flecs.timer.Timer: 1 }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_copy_non_copyable_component(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "const s = script { }"
    LINE "const r = s[flecs.script.Script]";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_copy_non_copyable_lambda_or_match_result(void) {
    ecs_world_t *world = ecs_init();

    ecs_log_set_level(-4);

    const char *expr_lambda =
    HEAD "const s = script { }"
    LINE "const r = [1].map((x) -> { s[flecs.script.Script] })";
    test_assert(ecs_script_run(world, NULL, expr_lambda, NULL) != 0);

    const char *expr_match =
    HEAD "const s = script { }"
    LINE "const r = \"{true ? s[flecs.script.Script] : s[flecs.script.Script]}\"";
    test_assert(ecs_script_run(world, NULL, expr_match, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_cast_to_type_wo_reflection(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Empty {}"
    LINE "const v: Empty = [1]";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_empty_initializer_type_wo_type_info(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Empty {}"
    LINE "const v: Empty = {}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_equality_on_custom_primitive(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(eq: bool, neq: bool)"
    LINE "primitive MyInt(kind: I32)"
    LINE "const x: MyInt = 1"
    LINE "const y: MyInt = 2"
    LINE "e { Result: {x == x, x != y} }";
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t result = ecs_lookup(world, "Result");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(result != 0);
    test_assert(e != 0);
    const bool *r = ecs_get_id(world, e, result);
    test_assert(r != NULL);
    test_bool(r[0], true);
    test_bool(r[1], true);

    ecs_fini(world);
}

void Expr_error_vector_func_w_id_arg(void) {
    ecs_world_t *world = ecs_init();

    int32_t ctx = 0;
    ecs_entity_t func = ecs_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_f64_t),
        .params = {
            { "v", EcsScriptVectorType },
        },
        .vector_callbacks = {
            [EcsF64] = fn_sum_f64
        },
        .ctx = &ctx
    });

    test_assert(func != 0);

    const char *expr =
    HEAD "const x: flecs.meta.id = flecs"
    LINE "const r = sum(x)";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_nested_paren_binary_chain_depth(void) {
    ecs_world_t *world = ecs_init();

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 60; i ++) {
        ecs_strbuf_appendch(&buf, '(');
    }
    ecs_strbuf_appendch(&buf, '1');
    for (int i = 0; i < 60; i ++) {
        for (int j = 0; j < 500; j ++) {
            ecs_strbuf_appendstr(&buf, "+1");
        }
        ecs_strbuf_appendch(&buf, ')');
    }
    char *expr = ecs_strbuf_get(&buf);

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, expr, &v, NULL) == NULL);
    ecs_log_set_level(-1);
    ecs_os_free(expr);

    ecs_fini(world);
}

void Expr_error_nested_right_operand_binary_chain_depth(void) {
    ecs_world_t *world = ecs_init();

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 60; i ++) {
        ecs_strbuf_appendstr(&buf, "1+(");
    }
    ecs_strbuf_appendch(&buf, '1');
    for (int i = 0; i < 60; i ++) {
        ecs_strbuf_appendch(&buf, ')');
        for (int j = 0; j < 400; j ++) {
            ecs_strbuf_appendstr(&buf, "+1");
        }
    }
    char *expr = ecs_strbuf_get(&buf);

    ecs_value_t v = {0};
    ecs_log_set_level(-4);
    test_assert(ecs_expr_run(world, expr, &v, NULL) == NULL);
    ecs_log_set_level(-1);
    ecs_os_free(expr);

    ecs_fini(world);
}

void Expr_error_vector_expr_to_map_output(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t type = ecs_map_type(world, {
        .key_type = ecs_id(ecs_i32_t), .type = ecs_id(ecs_i32_t)
    });

    ecs_log_set_level(-4);

    ecs_expr_eval_desc_t desc = {
        .type = type, .disable_folding = disable_folding
    };
    ecs_value_t result = { .type = type };
    test_assert(ecs_expr_run(world, "[1, 2].sort()", &result, &desc) == NULL);
    if (result.ptr) {
        ecs_ptr_free(world, type, result.ptr);
    }

    ecs_fini(world);
}

void Expr_map_var_enum_key_to_int_key_map(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t color = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {{ .name = "Red" }, { .name = "Green" }}
    });

    ecs_entity_t color_map = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "ColorMap" }),
        .key_type = color,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t int_map = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "IntMap" }),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(vars, "m", color_map);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure((ecs_map_t*)var->value.ptr, 0) = 1;

    ecs_log_set_level(-4);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .type = int_map, .disable_folding = disable_folding };
    ecs_value_t v = { .type = int_map, .ptr = ecs_ptr_new(world, int_map) };
    test_assert(ecs_expr_run(world, "$m", &v, &desc) == NULL);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_map_var_int_key_to_enum_key_map(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t color = ecs_enum(world, {
        .entity = ecs_entity(world, { .name = "Color" }),
        .constants = {{ .name = "Red" }, { .name = "Green" }}
    });

    ecs_entity_t color_map = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "ColorMap" }),
        .key_type = color,
        .type = ecs_id(ecs_i32_t)
    });

    ecs_entity_t int_map = ecs_map_type(world, {
        .entity = ecs_entity(world, { .name = "IntMap" }),
        .key_type = ecs_id(ecs_i32_t),
        .type = ecs_id(ecs_i32_t)
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define_id(vars, "m", int_map);
    ecs_map_init_if(var->value.ptr, NULL);
    *(int32_t*)ecs_map_ensure((ecs_map_t*)var->value.ptr, 0) = 1;

    ecs_log_set_level(-4);

    ecs_expr_eval_desc_t desc = {
        .vars = vars, .type = color_map, .disable_folding = disable_folding };
    ecs_value_t v = { .type = color_map, .ptr = ecs_ptr_new(world, color_map) };
    test_assert(ecs_expr_run(world, "$m", &v, &desc) == NULL);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_script_vars_fini(vars);
    ecs_fini(world);
}

void Expr_push_args_alias_vector(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct R(s: string)"
    LINE "fn f() -> string {"
    LINE "  mut v: string[] = [\"a\", \"b\"]"
    LINE "  v.push(v[1], v[0])"
    LINE "  v[2] + v[3]"
    LINE "}"
    LINE "e { R: {f()} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t r = ecs_lookup(world, "R");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(r != 0);
    test_assert(e != 0);
    char **v = ecs_get_mut_id(world, e, r);
    test_assert(v != NULL);
    test_str(v[0], "ba");

    ecs_fini(world);
}

void Expr_insert_args_alias_vector(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct R(s: string)"
    LINE "fn f() -> string {"
    LINE "  mut v: string[] = [\"a\", \"b\"]"
    LINE "  v.insert(0, v[1], v[0])"
    LINE "  v[0] + v[1] + v[2] + v[3]"
    LINE "}"
    LINE "e { R: {f()} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t r = ecs_lookup(world, "R");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(r != 0);
    test_assert(e != 0);
    char **v = ecs_get_mut_id(world, e, r);
    test_assert(v != NULL);
    test_str(v[0], "baab");

    ecs_fini(world);
}

void Expr_error_slice_non_copyable_elements(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct W(sc: flecs.script.Script, n: i32)"
    LINE "fn mk(x: i32) -> i32 { x }"
    LINE "const v: W[] = [{n: mk(1)}, {n: mk(2)}]"
    LINE "const r = v[0..1].count()";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, expr, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_slice_non_copyable_member_elements(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct W(sc: flecs.script.Script, n: i32)"
    LINE "struct C(v: W[])"
    LINE "e { C: {v: [{n: 1}, {n: 2}]} }"
    LINE "const r = e[C].v[0..1].count()";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, expr, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_vector_concat_result_too_large(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Out(v: i32)"
    LINE "fn f() -> i32 {"
    LINE "  mut v: i64[] = [1]"
    LINE "  for i in 0..40 {"
    LINE "    v = v + v"
    LINE "  }"
    LINE "  v.count()"
    LINE "}"
    LINE "e { Out: {f()} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_has_on_custom_entity_primitive(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: bool)"
    LINE "struct Pos(x: f32)"
    LINE "primitive MyEntity(kind: Entity)"
    LINE "foo { Pos: {10} }"
    LINE "const a: MyEntity = foo"
    LINE "e { Result: {a?[Pos]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t result = ecs_lookup(world, "Result");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(result != 0);
    test_assert(e != 0);
    const bool *r = ecs_get_id(world, e, result);
    test_assert(r != NULL);
    test_bool(r[0], true);

    ecs_fini(world);
}

void Expr_has_on_custom_id_primitive(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Result(v: bool)"
    LINE "struct Pos(x: f32)"
    LINE "primitive MyId(kind: Id)"
    LINE "foo { Pos: {10} }"
    LINE "const a: MyId = foo"
    LINE "e { Result: {a?[Pos]} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t result = ecs_lookup(world, "Result");
    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(result != 0);
    test_assert(e != 0);
    const bool *r = ecs_get_id(world, e, result);
    test_assert(r != NULL);
    test_bool(r[0], true);

    ecs_fini(world);
}

void Expr_error_collection_method_non_copyable_elements(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct W(sc: flecs.script.Script, n: i32)"
    LINE "fn mk(x: i32) -> i32 { x }"
    LINE "const v: W[] = [{n: mk(1)}, {n: mk(2)}]"
    LINE "const r = v.first().n";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run(world, NULL, expr, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_string_concat_result_too_large(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "struct Out(v: i32)"
    LINE "fn f() -> i32 {"
    LINE "  mut v: string = \"ab\""
    LINE "  for i in 0..31 {"
    LINE "    v += v"
    LINE "  }"
    LINE "  0"
    LINE "}"
    LINE "e { Out: {f()} }";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_iterate_collection_mutated_by_lambda(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "fn f() -> i32 {"
    LINE "  mut v: string[][] = [[\"a\"], [\"b\"], [\"c\"]]"
    LINE "  const w = v.map((x) -> { x[0] + v.pop()[0] })"
    LINE "  0"
    LINE "}"
    LINE "const r = f()";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_error_iterate_collection_mutated_by_function_in_lambda(void) {
    ecs_world_t *world = ecs_init();

    const char *expr =
    HEAD "export mut v: string[][] = [[\"a\"], [\"b\"], [\"c\"]]"
    LINE "fn g() -> string {"
    LINE "  v.pop()[0]"
    LINE "}"
    LINE "async {"
    LINE "  const w = v.map((x) -> { x[0] + g() })"
    LINE "}";

    ecs_log_set_level(-4);
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) != 0);

    ecs_fini(world);
}

void Expr_entity_target_func(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    ecs_add_pair(world, foo, rel, tgt);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo.target(Rel)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, tgt);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_target_func_no_target(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t rel = ecs_entity(world, { .name = "Rel" });
    test_assert(rel != 0);
    ecs_entity_t foo = ecs_entity(world, { .name = "foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "foo.target(Rel)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_assert(v.ptr != NULL);
    test_uint(*(ecs_entity_t*)v.ptr, 0);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_entity_target_func_childof(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t parent = ecs_entity(world, { .name = "parent" });
    ecs_entity_t foo = ecs_entity(world, { .name = "parent.foo" });
    test_assert(foo != 0);

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "parent.foo.target(flecs.core.ChildOf)", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_entity_t));
    test_uint(*(ecs_entity_t*)v.ptr, parent);
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_component_expr_pair(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        char *value;
    } String;

    ecs_entity_t ecs_id(String) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "String" }),
        .members = {
            {"value", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t tgt = ecs_entity(world, { .name = "Tgt" });
    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_set_pair(world, e, String, tgt, { "Hello World" });

    ecs_value_t v = {0};
    ecs_expr_eval_desc_t desc = { .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "e[(String, Tgt)]", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(String));
    test_assert(v.ptr != NULL);
    {
        String *ptr = v.ptr;
        test_str(ptr->value, "Hello World");
        ecs_ptr_free(world, v.type, v.ptr);
    }

    ecs_os_zeromem(&v);
    test_assert(ecs_expr_run(world, "e[(String, Tgt)].value", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "Hello World");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_os_zeromem(&v);
    test_assert(ecs_expr_run(world,
        "e[(flecs.core.Identifier, flecs.core.Name)].value", &v, &desc) != NULL);
    test_assert(v.type == ecs_id(ecs_string_t));
    test_str(*(char**)v.ptr, "e");
    ecs_ptr_free(world, v.type, v.ptr);

    ecs_fini(world);
}

void Expr_null_string_var_eq_neq(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *var = ecs_script_vars_define(
        vars, "foo", ecs_string_t);
    *(ecs_string_t*)var->value.ptr = NULL;
    var = ecs_script_vars_define(vars, "bar", ecs_string_t);
    *(ecs_string_t*)var->value.ptr = NULL;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    const char *exprs[] = {
        "$foo == \"\"", "$foo != \"\"",
        "$foo == \"x\"", "$foo != \"x\"",
        "\"x\" == $foo", "\"x\" != $foo",
        "$foo == $bar", "$foo != $bar"
    };
    bool expect[] = { false, true, false, true, false, true, true, false };

    int32_t i;
    for (i = 0; i < 8; i ++) {
        bool r = !expect[i];
        ecs_value_t v = { .type = ecs_id(ecs_bool_t), .ptr = &r };
        test_assert(ecs_expr_run(world, exprs[i], &v, &desc) != NULL);
        test_bool(r, expect[i]);
    }

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_null_string_member_eq_neq(void) {
    ecs_world_t *world = ecs_init();

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Named" }),
        .members = {
            {"name", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "const n: Named = {}"
    LINE "const a = n.name == \"\""
    LINE "const b = n.name != \"\""
    LINE "const c = n.name != \"x\""
    LINE "const d = n.name == \"x\""
    LINE "e { Named: {name: \"{a} {b} {c} {d}\"} }";

    ecs_script_eval_desc_t desc = ir_desc;
    test_assert(ecs_script_run_w_desc(world, NULL, expr, &desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const char **name = (const char**)ecs_get_id(world, e, ecs_lookup(world, "Named"));
    test_assert(name != NULL);
    test_str(*name, "false true true false");

    ecs_fini(world);
}

void Expr_interpolate_string_w_f32_struct_var(void) {
    typedef struct {
        ecs_f32_t x, y;
    } T;

    ecs_world_t *world = ecs_init();

    ecs_entity_t t = ecs_struct(world, {
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *v = ecs_script_vars_define_id(vars, "foo", t);
    test_assert(v != NULL);
    *(T*)v->value.ptr = (T){0.2f, 6.8f};

    char *result = ecs_script_string_interpolate(world, "$foo {$foo}", vars);
    test_assert(result != NULL);
    test_str(result, "{x: 0.2, y: 6.8} {x: 0.2, y: 6.8}");
    ecs_os_free(result);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_var_f32_shortest(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_vars_t *vars = ecs_script_vars_init(world);

    ecs_script_var_t *foo = ecs_script_vars_define(
        vars, "foo", ecs_f32_t);
    test_assert(foo != NULL);
    *(ecs_f32_t*)foo->value.ptr = 0.2f;

    ecs_script_var_t *bar = ecs_script_vars_define(
        vars, "bar", ecs_f64_t);
    test_assert(bar != NULL);
    *(ecs_f64_t*)bar->value.ptr = 0.1;

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    char *v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"$foo $bar\"",
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "0.2 0.1");
    ecs_os_free(v);

    v = NULL;
    test_assert(NULL != ecs_expr_run(world, "\"{$foo} {$bar}\"",
        &ecs_value_ptr(ecs_string_t, &v), &desc));
    test_str(v, "0.2 0.1");
    ecs_os_free(v);

    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_interpolate_member_f32_shortest(void) {
    ecs_world_t *world = ecs_init();

    typedef struct {
        ecs_f32_t f;
        ecs_f64_t d;
    } Value;

    typedef struct {
        char *text;
    } Label;

    ECS_COMPONENT(world, Value);

    ecs_struct(world, {
        .entity = ecs_id(Value),
        .members = {
            {"f", ecs_id(ecs_f32_t)},
            {"d", ecs_id(ecs_f64_t)}
        }
    });

    ecs_entity_t ecs_id(Label) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Label" }),
        .members = {
            {"text", ecs_id(ecs_string_t)}
        }
    });

    const char *expr =
    HEAD "src { Value: {0.2, 0.1} }"
    LINE "dst { Label: {\"{src[Value].f} {src[Value].d}\"} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t dst = ecs_lookup(world, "dst");
    test_assert(dst != 0);
    const Label *l = ecs_get(world, dst, Label);
    test_assert(l != NULL);
    test_str(l->text, "0.2 0.1");

    ecs_fini(world);
}

void Expr_null_string_eq_matches_type_hooks(void) {
    ecs_world_t *world = ecs_init();

    const ecs_type_info_t *ti = ecs_get_type_info(world, ecs_id(ecs_string_t));
    test_assert(ti != NULL);

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *a = ecs_script_vars_define(vars, "a", ecs_string_t);
    ecs_script_var_t *b = ecs_script_vars_define(vars, "b", ecs_string_t);

    ecs_expr_eval_desc_t desc = { .vars = vars, .disable_folding = disable_folding };

    const char *values[] = { NULL, "", "x" };

    int32_t i, j;
    for (i = 0; i < 3; i ++) {
        for (j = 0; j < 3; j ++) {
            *(const char**)a->value.ptr = values[i];
            *(const char**)b->value.ptr = values[j];

            bool equals = ti->hooks.equals(a->value.ptr, b->value.ptr, ti);
            test_bool(equals, ti->hooks.cmp(a->value.ptr, b->value.ptr, ti) == 0);
            test_bool(equals, i == j);

            bool eq = !equals;
            ecs_value_t eq_v = { .type = ecs_id(ecs_bool_t), .ptr = &eq };
            test_assert(ecs_expr_run(world, "$a == $b", &eq_v, &desc) != NULL);
            test_bool(eq, equals);

            bool neq = equals;
            ecs_value_t neq_v = { .type = ecs_id(ecs_bool_t), .ptr = &neq };
            test_assert(ecs_expr_run(world, "$a != $b", &neq_v, &desc) != NULL);
            test_bool(neq, !equals);
        }
    }

    *(const char**)a->value.ptr = NULL;
    *(const char**)b->value.ptr = NULL;
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}

void Expr_null_string_member_eq_matches_type_hooks(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t named = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Named" }),
        .members = {
            {"name", ecs_id(ecs_string_t)}
        }
    });

    ecs_entity_t result = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Result" }),
        .members = {
            {"value", ecs_id(ecs_bool_t)}
        }
    });

    ecs_entity_t a = ecs_entity(world, { .name = "a" });
    ecs_entity_t b = ecs_entity(world, { .name = "b" });
    ecs_set_id(world, a, named, sizeof(char*), &(char*){NULL});
    ecs_set_id(world, b, named, sizeof(char*), &(char*){""});

    const char *expr =
    HEAD "e { Result: {a[Named].name == b[Named].name} }";

    test_assert(ecs_script_run_w_desc(world, NULL, expr, &ir_desc, NULL) == 0);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    const bool *r = ecs_get_id(world, e, result);
    test_assert(r != NULL);

    const ecs_type_info_t *ti = ecs_get_type_info(world, named);
    test_assert(ti != NULL);
    bool equals = ti->hooks.equals(
        ecs_get_id(world, a, named), ecs_get_id(world, b, named), ti);
    test_bool(equals, false);
    test_bool(*r, equals);

    ecs_fini(world);
}

void Expr_new_w_vars_in_nested_scope(void) {
    test_quarantine("24 Dec 2026");

    ecs_world_t *world = ecs_init();

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_script_vars_t *vars = ecs_script_vars_init(world);
    ecs_script_var_t *x = ecs_script_vars_define(vars, "x", ecs_f32_t);
    *(float*)x->value.ptr = 1;

    vars = ecs_script_vars_push(vars);
    ecs_script_var_t *y = ecs_script_vars_define(vars, "y", ecs_f32_t);
    *(float*)y->value.ptr = 2;

    ecs_entity_t e = 0;
    ecs_expr_eval_desc_t desc = {
        .vars = vars, .disable_folding = disable_folding };
    test_assert(ecs_expr_run(world, "new { Position: {x, y} }",
        &ecs_value_ptr(ecs_entity_t, &e), &desc) != NULL);
    test_assert(e != 0);

    const Position *p = ecs_get(world, e, Position);
    test_assert(p != NULL);
    test_flt(p->x, 1);
    test_flt(p->y, 2);

    vars = ecs_script_vars_pop(vars);
    ecs_script_vars_fini(vars);

    ecs_fini(world);
}
