#include <script.h>
#include "../../../src/addons/script/script.h"

static bool ir_enabled = false;
static ecs_script_eval_desc_t ir_desc = {0};

void Await_setup(void) {
    const char *ir_param = test_param("ir");
    ir_enabled = ir_param && !strcmp(ir_param, "enabled");
    ir_desc = (ecs_script_eval_desc_t){ .ir = ir_enabled };
}

static void Await_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    (void)future;
}

static ecs_script_future_t *await_futures[64];
static int32_t await_future_count;
static int32_t await_cancel_count;
static int32_t await_args[64];
static char *await_strings[64];
static ecs_entity_t await_functions[64];
static ecs_entity_t await_entities[64];
static ecs_entity_t await_entity_args[64][4];
static int32_t await_i32_args[64][4];

typedef struct AwaitJob {
    ecs_entity_t resource;
    int32_t amount;
    ecs_entity_t src;
    ecs_entity_t dst;
} AwaitJob;

typedef struct AwaitDrone {
    ecs_entity_t home;
} AwaitDrone;

typedef struct AwaitTracked {
    int32_t value;
} AwaitTracked;

static int32_t await_tracked_ctor_count;
static int32_t await_tracked_dtor_count;
static int32_t await_future_ctx_free_count;
static int32_t await_future_ctx;
static int64_t await_method_instance;

ECS_CTOR(AwaitTracked, ptr, {
    ptr->value = 0;
    await_tracked_ctor_count ++;
})

ECS_DTOR(AwaitTracked, ptr, {
    (void)ptr;
    await_tracked_dtor_count ++;
})

static void Await_store_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;

    if (argc) {
        await_args[await_future_count] = *(int32_t*)argv[0].ptr;
    }

    await_futures[await_future_count ++] = future;
}

static void Await_store_string_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;

    test_int(argc, 1);
    await_strings[await_future_count] = ecs_os_strdup(
        *(ecs_string_t*)argv[0].ptr);
    await_futures[await_future_count ++] = future;
}

static void Await_record_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    int32_t index = await_future_count;

    await_functions[index] = ctx->function;
    await_entities[index] = ctx->entity;

    for (int32_t i = 0; i < argc; i ++) {
        if (argv[i].type == ecs_id(ecs_entity_t)) {
            await_entity_args[index][i] = *(ecs_entity_t*)argv[i].ptr;
        } else if (argv[i].type == ecs_id(ecs_i32_t)) {
            await_i32_args[index][i] = *(int32_t*)argv[i].ptr;
        }
    }

    await_futures[await_future_count ++] = future;
}

static void Await_immediate_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)argc;
    (void)argv;

    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    ecs_script_future_resolve(future, &value);
    ecs_script_future_release(future);
    await_future_count ++;
}

static void Await_method_placeholder(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    (void)result;
}

static void Await_method_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;

    test_int(argc, 1);
    await_method_instance = *(int64_t*)argv[0].ptr;
    await_futures[await_future_count ++] = future;
}

static void Await_cancel_callback(
    const ecs_function_ctx_t *ctx,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)future;
    await_cancel_count ++;
}

static void Await_future_ctx_free(
    void *ctx)
{
    test_assert(ctx == &await_future_ctx);
    await_future_ctx_free_count ++;
}

static void Await_store_with_ctx_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    Await_store_callback(ctx, argc, argv, future);
    ecs_script_future_set_ctx(
        future, &await_future_ctx, Await_future_ctx_free);
}

static void Await_sum_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;

    test_int(argc, 2);
    ecs_value_t value = ecs_value(ecs_i32_t, {
        *(int32_t*)argv[0].ptr + *(int32_t*)argv[1].ptr });
    ecs_script_future_resolve(future, &value);
    ecs_script_future_release(future);
    await_future_count ++;
}

static void Await_sync_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    *(int32_t*)result->ptr = 10;
}

void Await_task_new_w_deleted_entity(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_new(world);
    ecs_delete(world, e);
    test_assert(!ecs_is_alive(world, e));

    test_expect_abort();
    ecs_script_task_new(script, &(ecs_script_task_desc_t){ .entity = e });
}

void Await_delete_scope_parent_while_suspended(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Parent {\n"
        "  await step()\n"
        "  Child {}\n"
        "}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    test_assert(parent != 0);
    ecs_delete(world, parent);
    test_assert(!ecs_is_alive(world, parent));

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);

    test_expect_abort();
    ecs_script_task_resume(task, NULL);
}

void Await_fini_w_alive_task(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task != NULL);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);
    ecs_script_future_release(await_futures[0]);

    test_expect_abort();
    ecs_fini(world);
}

void Await_free_script_w_alive_task(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);
    ecs_script_future_release(await_futures[0]);

    test_expect_abort();
    ecs_script_free(script);
}

void Await_parse_await_const(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "const value = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_assert(strstr(str, "const") != NULL);
    test_assert(strstr(str, "value") != NULL);
    test_assert(strstr(str, "await") != NULL);
    test_assert(strstr(str, "fetch") != NULL);

    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_parse_await_stmt(void) {
    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    char *str = ecs_script_ast_to_str(script, false);
    test_assert(strstr(str, "await") != NULL);
    test_assert(strstr(str, "fetch") != NULL);

    ecs_os_free(str);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_register_async(void) {
    ecs_world_t *world = ecs_init();

    ecs_entity_t function = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_callback
    });

    test_assert(function != 0);

    const EcsScriptFunction *f = ecs_get(
        world, function, EcsScriptFunction);
    test_assert(f != NULL);
    test_assert(f->callback == NULL);
    test_assert(f->async_callback == Await_callback);

    ecs_fini(world);
}

void Await_await_const_suspend_resume(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t ecs_id(Position) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "Position" }),
        .members = {
            {"x", ecs_id(ecs_f32_t)},
            {"y", ecs_id(ecs_f32_t)}
        }
    });

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const value = await fetch()\n"
        "Foo { Position: {value, 20} }", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);
    test_bool(ecs_script_task_is_ready(task), true);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);
    test_int(await_future_count, 1);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    const Position *p = ecs_get(world, foo, Position);
    test_assert(p != NULL);
    test_int(p->x, 10);
    test_int(p->y, 20);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_stmt_sequence(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "await step()\n"
        "await step()\n"
        "await step()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    for (int32_t i = 0; i < 3; i ++) {
        ecs_value_t value = ecs_value(ecs_i32_t, {i});
        test_int(ecs_script_future_resolve(await_futures[i], &value), 0);
        ecs_script_future_release(await_futures[i]);

        ecs_script_task_status_t status =
            ecs_script_task_resume(task, NULL);
        test_int(status, i == 2
            ? EcsScriptTaskDone
            : EcsScriptTaskPending);
        test_int(await_future_count, i == 2 ? 3 : i + 2);
    }

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_reject(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    test_int(ecs_script_future_reject(await_futures[0], "failed"), 0);
    ecs_script_future_release(await_futures[0]);

    ecs_script_eval_result_t result = {0};
    test_int(ecs_script_task_resume(task, &result),
        EcsScriptTaskError);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "failed") != NULL);
    ecs_os_free(result.error);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_cancel(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_script_task_free(task);
    test_int(await_cancel_count, 1);
    test_int(ecs_script_future_status(await_futures[0]), EcsScriptFutureCancelled);
    ecs_script_future_release(await_futures[0]);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_preserve_const_and_using(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t ns = ecs_entity(world, { .name = "ns" });
    ecs_entity_t tag = ecs_entity(world, {
        .name = "Tag",
        .parent = ns
    });

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_async_function(world, {
        .name = "use",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"value", ecs_id(ecs_i32_t)}},
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "using ns\n"
        "const value = 10\n"
        "await step()\n"
        "Foo { Tag }\n"
        "await use(value)", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 2);
    test_int(await_args[1], 10);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has_id(world, foo, tag));

    test_int(ecs_script_future_resolve(await_futures[1], &value), 0);
    ecs_script_future_release(await_futures[1]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_in_if(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "if true {\n"
        "  await step()\n"
        "  Foo {}\n"
        "}", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_in_for(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "use",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"value", ecs_id(ecs_i32_t)}},
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "for i in 0..3 { await use(i) }", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    for (int32_t i = 0; i < 3; i ++) {
        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);
        test_int(await_args[i], i);
        ecs_value_t value = ecs_value(ecs_i32_t, {i});
        ecs_script_future_resolve(await_futures[i], &value);
        ecs_script_future_release(await_futures[i]);
    }

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);
    test_int(await_future_count, 3);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_in_with(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_TAG(world, Tag);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "with Tag {\n"
        "  await step()\n"
        "  Foo {}\n"
        "}", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    test_assert(foo != 0);
    test_assert(ecs_has(world, foo, Tag));

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_in_entity(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Parent {\n"
        "  await step()\n"
        "  Child {}\n"
        "}", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_entity_t parent = ecs_lookup(world, "Parent");
    test_assert(parent != 0);
    test_assert(ecs_lookup_child(world, parent, "Child") != 0);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_in_pair_scope(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_TAG(world, Rel);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "(Rel, Tgt) {\n"
        "  await step()\n"
        "  Foo {}\n"
        "}", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_entity_t foo = ecs_lookup(world, "Foo");
    ecs_entity_t tgt = ecs_lookup(world, "Tgt");
    test_assert(foo != 0);
    test_assert(tgt != 0);
    test_assert(ecs_has_pair(world, foo, Rel, tgt));

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_preserve_string_const(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_async_function(world, {
        .name = "use",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"value", ecs_id(ecs_string_t)}},
        .callback = Await_store_string_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const value = \"hello\"\n"
        "await step()\n"
        "await use(value)", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_str(await_strings[1], "hello");

    ecs_script_future_resolve(await_futures[1], &value);
    ecs_script_future_release(await_futures[1]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_script_task_free(task);
    ecs_script_free(script);

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_fini(world);
}

void Await_owner_context(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t ecs_id(AwaitDrone) = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitDrone" }),
        .members = {{"home", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t home = ecs_entity(world, { .name = "Home" });
    ecs_entity_t drone = ecs_entity(world, { .name = "Drone1" });
    ecs_set(world, drone, AwaitDrone, {home});

    ecs_entity_t move = ecs_async_function(world, {
        .name = "moveTo",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"dst", ecs_id(ecs_entity_t)}},
        .callback = Await_record_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "await moveTo(this[AwaitDrone].home)", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .entity = drone });
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_uint(await_functions[0], move);
    test_uint(await_entities[0], drone);
    test_uint(await_entity_args[0][0], home);

    ecs_value_t value = ecs_value(ecs_i32_t, {0});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_qualified_call(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t logistics = ecs_entity(world, { .name = "logistics" });
    ecs_entity_t accept = ecs_async_function(world, {
        .name = "acceptJob",
        .parent = logistics,
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const job = await logistics.acceptJob()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_uint(await_functions[0], accept);

    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    ecs_script_future_resolve(await_futures[0], &value);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_haul_single(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t job_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitJob" }),
        .members = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t drone_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitDrone" }),
        .members = {{"home", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t logistics = ecs_entity(world, { .name = "logistics" });
    ecs_entity_t functions[6];
    functions[0] = ecs_async_function(world, {
        .name = "acceptJob",
        .parent = logistics,
        .return_type = job_type,
        .callback = Await_record_callback
    });

    functions[1] = ecs_async_function(world, {
        .name = "takeOff",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[2] = ecs_async_function(world, {
        .name = "moveTo",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"dst", ecs_id(ecs_entity_t)}},
        .callback = Await_record_callback
    });

    functions[3] = ecs_async_function(world, {
        .name = "land",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[4] = ecs_async_function(world, {
        .name = "pickUp",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"drone", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    functions[5] = ecs_async_function(world, {
        .name = "dropOff",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"drone", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    ecs_entity_t resource = ecs_entity(world, { .name = "Iron" });
    ecs_entity_t src = ecs_entity(world, { .name = "Mine" });
    ecs_entity_t dst = ecs_entity(world, { .name = "Factory" });
    ecs_entity_t home = ecs_entity(world, { .name = "Home" });

    ecs_entity_t owner = ecs_entity(world, { .name = "Drone1" });
    AwaitDrone value = {home};

    ecs_set_id(world, owner, drone_type,
        ECS_SIZEOF(AwaitDrone), &value);

    AwaitJob job = {resource, 20, src, dst};

    ecs_script_t *script = ecs_script_parse(
        world, NULL,
        "const job = await logistics.acceptJob()\n"
        "await takeOff()\n"
        "await moveTo(job.src)\n"
        "await land()\n"
        "await pickUp(job.resource, job.amount, job.src, this)\n"
        "await takeOff()\n"
        "await moveTo(job.dst)\n"
        "await land()\n"
        "await dropOff(job.resource, job.amount, this, job.dst)\n"
        "await takeOff()\n"
        "await moveTo(this[AwaitDrone].home)\n"
        "await land()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .entity = owner });

    for (int32_t i = 0; i < 12; i ++) {
        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);

        int32_t indices[12] = {0, 1, 2, 3, 4, 1, 2, 3, 5, 1, 2, 3};
        test_uint(await_functions[i], functions[indices[i % 12]]);

        test_uint(await_entities[i], owner);

        if (!(i % 12)) {
            ecs_value_t value = {job_type, &job};
            test_int(ecs_script_future_resolve(
                await_futures[i], &value), 0);
        } else {
            ecs_value_t value = ecs_value(ecs_i32_t, {0});
            test_int(ecs_script_future_resolve(
                await_futures[i], &value), 0);
        }

        ecs_script_future_release(await_futures[i]);

    }

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);
    test_int(await_future_count, 12);

    test_uint(await_entity_args[0 + 2][0], job.src);
    test_uint(await_entity_args[0 + 4][0], job.resource);
    test_int(await_i32_args[0 + 4][1], job.amount);
    test_uint(await_entity_args[0 + 4][2], job.src);
    test_uint(await_entity_args[0 + 4][3], owner);
    test_uint(await_entity_args[0 + 6][0], job.dst);
    test_uint(await_entity_args[0 + 8][0], job.resource);
    test_int(await_i32_args[0 + 8][1], job.amount);
    test_uint(await_entity_args[0 + 8][2], owner);
    test_uint(await_entity_args[0 + 8][3], job.dst);
    test_uint(await_entity_args[0 + 10][0], home);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_haul_loop_3(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t job_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitJob" }),
        .members = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t drone_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitDrone" }),
        .members = {{"home", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t logistics = ecs_entity(world, { .name = "logistics" });
    ecs_entity_t functions[6];
    functions[0] = ecs_async_function(world, {
        .name = "acceptJob",
        .parent = logistics,
        .return_type = job_type,
        .callback = Await_record_callback
    });

    functions[1] = ecs_async_function(world, {
        .name = "takeOff",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[2] = ecs_async_function(world, {
        .name = "moveTo",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"dst", ecs_id(ecs_entity_t)}},
        .callback = Await_record_callback
    });

    functions[3] = ecs_async_function(world, {
        .name = "land",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[4] = ecs_async_function(world, {
        .name = "pickUp",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"drone", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    functions[5] = ecs_async_function(world, {
        .name = "dropOff",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"drone", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    ecs_entity_t home = ecs_entity(world, { .name = "Home" });

    ecs_entity_t owner = ecs_entity(world, { .name = "Drone1" });
    AwaitDrone value = {home};

    ecs_set_id(world, owner, drone_type,
        ECS_SIZEOF(AwaitDrone), &value);

    AwaitJob jobs[3] = {
        {
            ecs_entity(world, { .name = "Iron" }), 20,
            ecs_entity(world, { .name = "Mine" }),
            ecs_entity(world, { .name = "Factory" })
        }, {
            ecs_entity(world, { .name = "Copper" }), 30,
            ecs_entity(world, { .name = "Quarry" }),
            ecs_entity(world, { .name = "Foundry" })
        }, {
            ecs_entity(world, { .name = "Water" }), 40,
            ecs_entity(world, { .name = "Well" }),
            ecs_entity(world, { .name = "Reservoir" })
        }
    };

    const char *code =
        "for i in 0..3 {\n"
        "  const job = await logistics.acceptJob()\n"
        "  await takeOff()\n"
        "  await moveTo(job.src)\n"
        "  await land()\n"
        "  await pickUp(job.resource, job.amount, job.src, this)\n"
        "  await takeOff()\n"
        "  await moveTo(job.dst)\n"
        "  await land()\n"
        "  await dropOff(job.resource, job.amount, this, job.dst)\n"
        "  await takeOff()\n"
        "  await moveTo(this[AwaitDrone].home)\n"
        "  await land()\n"
        "}";

    ecs_script_t *script = ecs_script_parse(world, NULL, code, &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .entity = owner });

    for (int32_t i = 0; i < 36; i ++) {
        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);

        int32_t indices[12] = {0, 1, 2, 3, 4, 1, 2, 3, 5, 1, 2, 3};
        test_uint(await_functions[i], functions[indices[i % 12]]);

        test_uint(await_entities[i], owner);

        if (!(i % 12)) {
            ecs_value_t value = {job_type, &jobs[i / 12]};
            test_int(ecs_script_future_resolve(
                await_futures[i], &value), 0);
        } else {
            ecs_value_t value = ecs_value(ecs_i32_t, {0});
            test_int(ecs_script_future_resolve(
                await_futures[i], &value), 0);
        }

        ecs_script_future_release(await_futures[i]);

    }

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);
    test_int(await_future_count, 36);

    test_uint(await_entity_args[0 + 2][0], jobs[0].src);
    test_uint(await_entity_args[0 + 4][0], jobs[0].resource);
    test_int(await_i32_args[0 + 4][1], jobs[0].amount);
    test_uint(await_entity_args[0 + 4][2], jobs[0].src);
    test_uint(await_entity_args[0 + 4][3], owner);
    test_uint(await_entity_args[0 + 6][0], jobs[0].dst);
    test_uint(await_entity_args[0 + 8][0], jobs[0].resource);
    test_int(await_i32_args[0 + 8][1], jobs[0].amount);
    test_uint(await_entity_args[0 + 8][2], owner);
    test_uint(await_entity_args[0 + 8][3], jobs[0].dst);
    test_uint(await_entity_args[0 + 10][0], home);

    test_uint(await_entity_args[12 + 2][0], jobs[1].src);
    test_uint(await_entity_args[12 + 4][0], jobs[1].resource);
    test_int(await_i32_args[12 + 4][1], jobs[1].amount);
    test_uint(await_entity_args[12 + 4][2], jobs[1].src);
    test_uint(await_entity_args[12 + 4][3], owner);
    test_uint(await_entity_args[12 + 6][0], jobs[1].dst);
    test_uint(await_entity_args[12 + 8][0], jobs[1].resource);
    test_int(await_i32_args[12 + 8][1], jobs[1].amount);
    test_uint(await_entity_args[12 + 8][2], owner);
    test_uint(await_entity_args[12 + 8][3], jobs[1].dst);
    test_uint(await_entity_args[12 + 10][0], home);

    test_uint(await_entity_args[24 + 2][0], jobs[2].src);
    test_uint(await_entity_args[24 + 4][0], jobs[2].resource);
    test_int(await_i32_args[24 + 4][1], jobs[2].amount);
    test_uint(await_entity_args[24 + 4][2], jobs[2].src);
    test_uint(await_entity_args[24 + 4][3], owner);
    test_uint(await_entity_args[24 + 6][0], jobs[2].dst);
    test_uint(await_entity_args[24 + 8][0], jobs[2].resource);
    test_int(await_i32_args[24 + 8][1], jobs[2].amount);
    test_uint(await_entity_args[24 + 8][2], owner);
    test_uint(await_entity_args[24 + 8][3], jobs[2].dst);
    test_uint(await_entity_args[24 + 10][0], home);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_haul_loop_count(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t job_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitJob" }),
        .members = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t drone_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitDrone" }),
        .members = {{"home", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t logistics = ecs_entity(world, { .name = "logistics" });
    ecs_entity_t functions[6];
    functions[0] = ecs_async_function(world, {
        .name = "acceptJob",
        .parent = logistics,
        .return_type = job_type,
        .callback = Await_record_callback
    });

    functions[1] = ecs_async_function(world, {
        .name = "takeOff",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[2] = ecs_async_function(world, {
        .name = "moveTo",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"dst", ecs_id(ecs_entity_t)}},
        .callback = Await_record_callback
    });

    functions[3] = ecs_async_function(world, {
        .name = "land",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[4] = ecs_async_function(world, {
        .name = "pickUp",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"drone", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    functions[5] = ecs_async_function(world, {
        .name = "dropOff",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"drone", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    ecs_entity_t home = ecs_entity(world, { .name = "Home" });

    ecs_entity_t owner = ecs_entity(world, { .name = "Drone1" });
    AwaitDrone value = {home};

    ecs_set_id(world, owner, drone_type,
        ECS_SIZEOF(AwaitDrone), &value);

    AwaitJob jobs[3] = {
        {
            ecs_entity(world, { .name = "Iron" }), 20,
            ecs_entity(world, { .name = "Mine" }),
            ecs_entity(world, { .name = "Factory" })
        }, {
            ecs_entity(world, { .name = "Copper" }), 30,
            ecs_entity(world, { .name = "Quarry" }),
            ecs_entity(world, { .name = "Foundry" })
        }, {
            ecs_entity(world, { .name = "Water" }), 40,
            ecs_entity(world, { .name = "Well" }),
            ecs_entity(world, { .name = "Reservoir" })
        }
    };

    ecs_script_t *script = ecs_script_parse(
        world, NULL,
        "const job = await logistics.acceptJob()\n"
        "await takeOff()\n"
        "await moveTo(job.src)\n"
        "await land()\n"
        "await pickUp(job.resource, job.amount, job.src, this)\n"
        "await takeOff()\n"
        "await moveTo(job.dst)\n"
        "await land()\n"
        "await dropOff(job.resource, job.amount, this, job.dst)\n"
        "await takeOff()\n"
        "await moveTo(this[AwaitDrone].home)\n"
        "await land()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){
            .entity = owner,
            .loop = EcsScriptTaskLoopCount,
            .iterations = 3
        });

    for (int32_t iteration = 0; iteration < 3; iteration ++) {
        for (int32_t step = 0; step < 12; step ++) {
            int32_t i = iteration * 12 + step;
            test_int(ecs_script_task_resume(task, NULL),
                EcsScriptTaskPending);
            test_bool(ecs_script_task_is_ready(task), false);

            int32_t indices[12] = {0, 1, 2, 3, 4, 1, 2, 3, 5, 1, 2, 3};
            test_uint(await_functions[i], functions[indices[step % 12]]);

            test_uint(await_entities[i], owner);

            if (!(step % 12)) {
                ecs_value_t value = {job_type, &jobs[iteration]};
                test_int(ecs_script_future_resolve(
                    await_futures[i], &value), 0);
            } else {
                ecs_value_t value = ecs_value(ecs_i32_t, {0});
                test_int(ecs_script_future_resolve(
                    await_futures[i], &value), 0);
            }

            ecs_script_future_release(await_futures[i]);

        }

        test_int(ecs_script_task_resume(task, NULL), iteration == 2
            ? EcsScriptTaskDone
            : EcsScriptTaskPending);
        test_bool(ecs_script_task_is_ready(task), true);
    }

    test_int(await_future_count, 36);

    test_uint(await_entity_args[0 + 2][0], jobs[0].src);
    test_uint(await_entity_args[0 + 4][0], jobs[0].resource);
    test_int(await_i32_args[0 + 4][1], jobs[0].amount);
    test_uint(await_entity_args[0 + 4][2], jobs[0].src);
    test_uint(await_entity_args[0 + 4][3], owner);
    test_uint(await_entity_args[0 + 6][0], jobs[0].dst);
    test_uint(await_entity_args[0 + 8][0], jobs[0].resource);
    test_int(await_i32_args[0 + 8][1], jobs[0].amount);
    test_uint(await_entity_args[0 + 8][2], owner);
    test_uint(await_entity_args[0 + 8][3], jobs[0].dst);
    test_uint(await_entity_args[0 + 10][0], home);

    test_uint(await_entity_args[12 + 2][0], jobs[1].src);
    test_uint(await_entity_args[12 + 4][0], jobs[1].resource);
    test_int(await_i32_args[12 + 4][1], jobs[1].amount);
    test_uint(await_entity_args[12 + 4][2], jobs[1].src);
    test_uint(await_entity_args[12 + 4][3], owner);
    test_uint(await_entity_args[12 + 6][0], jobs[1].dst);
    test_uint(await_entity_args[12 + 8][0], jobs[1].resource);
    test_int(await_i32_args[12 + 8][1], jobs[1].amount);
    test_uint(await_entity_args[12 + 8][2], owner);
    test_uint(await_entity_args[12 + 8][3], jobs[1].dst);
    test_uint(await_entity_args[12 + 10][0], home);

    test_uint(await_entity_args[24 + 2][0], jobs[2].src);
    test_uint(await_entity_args[24 + 4][0], jobs[2].resource);
    test_int(await_i32_args[24 + 4][1], jobs[2].amount);
    test_uint(await_entity_args[24 + 4][2], jobs[2].src);
    test_uint(await_entity_args[24 + 4][3], owner);
    test_uint(await_entity_args[24 + 6][0], jobs[2].dst);
    test_uint(await_entity_args[24 + 8][0], jobs[2].resource);
    test_int(await_i32_args[24 + 8][1], jobs[2].amount);
    test_uint(await_entity_args[24 + 8][2], owner);
    test_uint(await_entity_args[24 + 8][3], jobs[2].dst);
    test_uint(await_entity_args[24 + 10][0], home);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_haul_loop_forever(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t job_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitJob" }),
        .members = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t drone_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitDrone" }),
        .members = {{"home", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t logistics = ecs_entity(world, { .name = "logistics" });
    ecs_entity_t functions[6];
    functions[0] = ecs_async_function(world, {
        .name = "acceptJob",
        .parent = logistics,
        .return_type = job_type,
        .callback = Await_record_callback
    });

    functions[1] = ecs_async_function(world, {
        .name = "takeOff",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[2] = ecs_async_function(world, {
        .name = "moveTo",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"dst", ecs_id(ecs_entity_t)}},
        .callback = Await_record_callback
    });

    functions[3] = ecs_async_function(world, {
        .name = "land",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[4] = ecs_async_function(world, {
        .name = "pickUp",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"drone", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    functions[5] = ecs_async_function(world, {
        .name = "dropOff",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"drone", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    ecs_entity_t home = ecs_entity(world, { .name = "Home" });

    ecs_entity_t owner = ecs_entity(world, { .name = "Drone1" });
    AwaitDrone value = {home};

    ecs_set_id(world, owner, drone_type,
        ECS_SIZEOF(AwaitDrone), &value);

    AwaitJob jobs[3] = {
        {
            ecs_entity(world, { .name = "Iron" }), 20,
            ecs_entity(world, { .name = "Mine" }),
            ecs_entity(world, { .name = "Factory" })
        }, {
            ecs_entity(world, { .name = "Copper" }), 30,
            ecs_entity(world, { .name = "Quarry" }),
            ecs_entity(world, { .name = "Foundry" })
        }, {
            ecs_entity(world, { .name = "Water" }), 40,
            ecs_entity(world, { .name = "Well" }),
            ecs_entity(world, { .name = "Reservoir" })
        }
    };

    ecs_script_t *script = ecs_script_parse(
        world, NULL,
        "const job = await logistics.acceptJob()\n"
        "await takeOff()\n"
        "await moveTo(job.src)\n"
        "await land()\n"
        "await pickUp(job.resource, job.amount, job.src, this)\n"
        "await takeOff()\n"
        "await moveTo(job.dst)\n"
        "await land()\n"
        "await dropOff(job.resource, job.amount, this, job.dst)\n"
        "await takeOff()\n"
        "await moveTo(this[AwaitDrone].home)\n"
        "await land()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){
            .entity = owner,
            .loop = EcsScriptTaskLoopForever
        });

    for (int32_t iteration = 0; iteration < 3; iteration ++) {
        for (int32_t step = 0; step < 12; step ++) {
            int32_t i = iteration * 12 + step;
            test_int(ecs_script_task_resume(task, NULL),
                EcsScriptTaskPending);
            test_bool(ecs_script_task_is_ready(task), false);

            int32_t indices[12] = {0, 1, 2, 3, 4, 1, 2, 3, 5, 1, 2, 3};
            test_uint(await_functions[i], functions[indices[step % 12]]);

            test_uint(await_entities[i], owner);

            if (!(step % 12)) {
                ecs_value_t value = {job_type, &jobs[iteration]};
                test_int(ecs_script_future_resolve(
                    await_futures[i], &value), 0);
            } else {
                ecs_value_t value = ecs_value(ecs_i32_t, {0});
                test_int(ecs_script_future_resolve(
                    await_futures[i], &value), 0);
            }

            ecs_script_future_release(await_futures[i]);

        }

        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);
        test_bool(ecs_script_task_is_ready(task), true);
    }

    test_int(await_future_count, 36);

    test_uint(await_entity_args[0 + 2][0], jobs[0].src);
    test_uint(await_entity_args[0 + 4][0], jobs[0].resource);
    test_int(await_i32_args[0 + 4][1], jobs[0].amount);
    test_uint(await_entity_args[0 + 4][2], jobs[0].src);
    test_uint(await_entity_args[0 + 4][3], owner);
    test_uint(await_entity_args[0 + 6][0], jobs[0].dst);
    test_uint(await_entity_args[0 + 8][0], jobs[0].resource);
    test_int(await_i32_args[0 + 8][1], jobs[0].amount);
    test_uint(await_entity_args[0 + 8][2], owner);
    test_uint(await_entity_args[0 + 8][3], jobs[0].dst);
    test_uint(await_entity_args[0 + 10][0], home);

    test_uint(await_entity_args[12 + 2][0], jobs[1].src);
    test_uint(await_entity_args[12 + 4][0], jobs[1].resource);
    test_int(await_i32_args[12 + 4][1], jobs[1].amount);
    test_uint(await_entity_args[12 + 4][2], jobs[1].src);
    test_uint(await_entity_args[12 + 4][3], owner);
    test_uint(await_entity_args[12 + 6][0], jobs[1].dst);
    test_uint(await_entity_args[12 + 8][0], jobs[1].resource);
    test_int(await_i32_args[12 + 8][1], jobs[1].amount);
    test_uint(await_entity_args[12 + 8][2], owner);
    test_uint(await_entity_args[12 + 8][3], jobs[1].dst);
    test_uint(await_entity_args[12 + 10][0], home);

    test_uint(await_entity_args[24 + 2][0], jobs[2].src);
    test_uint(await_entity_args[24 + 4][0], jobs[2].resource);
    test_int(await_i32_args[24 + 4][1], jobs[2].amount);
    test_uint(await_entity_args[24 + 4][2], jobs[2].src);
    test_uint(await_entity_args[24 + 4][3], owner);
    test_uint(await_entity_args[24 + 6][0], jobs[2].dst);
    test_uint(await_entity_args[24 + 8][0], jobs[2].resource);
    test_int(await_i32_args[24 + 8][1], jobs[2].amount);
    test_uint(await_entity_args[24 + 8][2], owner);
    test_uint(await_entity_args[24 + 8][3], jobs[2].dst);
    test_uint(await_entity_args[24 + 10][0], home);

    ecs_script_task_cancel(task);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskCancelled);
    test_int(await_future_count, 36);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_haul_multiple_owners(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t job_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitJob" }),
        .members = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        }
    });

    ecs_entity_t drone_type = ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitDrone" }),
        .members = {{"home", ecs_id(ecs_entity_t)}}
    });

    ecs_entity_t logistics = ecs_entity(world, { .name = "logistics" });
    ecs_entity_t functions[6];
    functions[0] = ecs_async_function(world, {
        .name = "acceptJob",
        .parent = logistics,
        .return_type = job_type,
        .callback = Await_record_callback
    });

    functions[1] = ecs_async_function(world, {
        .name = "takeOff",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[2] = ecs_async_function(world, {
        .name = "moveTo",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"dst", ecs_id(ecs_entity_t)}},
        .callback = Await_record_callback
    });

    functions[3] = ecs_async_function(world, {
        .name = "land",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    functions[4] = ecs_async_function(world, {
        .name = "pickUp",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"src", ecs_id(ecs_entity_t)},
            {"drone", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    functions[5] = ecs_async_function(world, {
        .name = "dropOff",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"resource", ecs_id(ecs_entity_t)},
            {"amount", ecs_id(ecs_i32_t)},
            {"drone", ecs_id(ecs_entity_t)},
            {"dst", ecs_id(ecs_entity_t)}
        },
        .callback = Await_record_callback
    });

    ecs_entity_t homes[2] = {
        ecs_entity(world, { .name = "HomeA" }),
        ecs_entity(world, { .name = "HomeB" })
    };
    ecs_entity_t owners[2];

    ecs_entity_t result = ecs_entity(world, { .name = "DroneA" });
    AwaitDrone value = {homes[0]};

    ecs_set_id(world, result, drone_type,
        ECS_SIZEOF(AwaitDrone), &value);

    owners[0] = result;

    result = ecs_entity(world, { .name = "DroneB" });
    value = (AwaitDrone){homes[1]};

    ecs_set_id(world, result, drone_type,
        ECS_SIZEOF(AwaitDrone), &value);

    owners[1] = result;

    AwaitJob jobs[2] = {
        {
            ecs_entity(world, { .name = "Iron" }), 20,
            ecs_entity(world, { .name = "Mine" }),
            ecs_entity(world, { .name = "Factory" })
        }, {
            ecs_entity(world, { .name = "Copper" }), 30,
            ecs_entity(world, { .name = "Quarry" }),
            ecs_entity(world, { .name = "Foundry" })
        }
    };

    ecs_script_t *script = ecs_script_parse(
        world, NULL,
        "const job = await logistics.acceptJob()\n"
        "await takeOff()\n"
        "await moveTo(job.src)\n"
        "await land()\n"
        "await pickUp(job.resource, job.amount, job.src, this)\n"
        "await takeOff()\n"
        "await moveTo(job.dst)\n"
        "await land()\n"
        "await dropOff(job.resource, job.amount, this, job.dst)\n"
        "await takeOff()\n"
        "await moveTo(this[AwaitDrone].home)\n"
        "await land()", &ir_desc, NULL);

    ecs_script_task_t *tasks[2] = {
        ecs_script_task_new(script, &(
            ecs_script_task_desc_t){ .entity = owners[0] }),
        ecs_script_task_new(script, &(
            ecs_script_task_desc_t){ .entity = owners[1] })
    };

    for (int32_t step = 0; step < 12; step ++) {
        for (int32_t owner = 0; owner < 2; owner ++) {
            int32_t index = step * 2 + owner;
            test_int(ecs_script_task_resume(tasks[owner], NULL),
                EcsScriptTaskPending);

            int32_t indices[12] = {0, 1, 2, 3, 4, 1, 2, 3, 5, 1, 2, 3};
            test_uint(await_functions[index],
                functions[indices[step % 12]]);

            test_uint(await_entities[index], owners[owner]);
        }
        for (int32_t owner = 0; owner < 2; owner ++) {
            int32_t index = step * 2 + owner;

            if (!(step % 12)) {
                ecs_value_t value = {job_type, &jobs[owner]};
                test_int(ecs_script_future_resolve(
                    await_futures[index], &value), 0);
            } else {
                ecs_value_t value = ecs_value(ecs_i32_t, {0});
                test_int(ecs_script_future_resolve(
                    await_futures[index], &value), 0);
            }

            ecs_script_future_release(await_futures[index]);

        }
    }

    for (int32_t owner = 0; owner < 2; owner ++) {
        test_int(ecs_script_task_resume(tasks[owner], NULL),
            EcsScriptTaskDone);
    }

    test_int(await_future_count, 24);

    for (int32_t owner = 0; owner < 2; owner ++) {
        test_uint(await_entity_args[4 + owner][0], jobs[owner].src);
        test_uint(await_entity_args[8 + owner][0], jobs[owner].resource);
        test_int(await_i32_args[8 + owner][1], jobs[owner].amount);
        test_uint(await_entity_args[8 + owner][2], jobs[owner].src);
        test_uint(await_entity_args[8 + owner][3], owners[owner]);
        test_uint(await_entity_args[12 + owner][0], jobs[owner].dst);
        test_uint(await_entity_args[16 + owner][0], jobs[owner].resource);
        test_int(await_i32_args[16 + owner][1], jobs[owner].amount);
        test_uint(await_entity_args[16 + owner][2], owners[owner]);
        test_uint(await_entity_args[16 + owner][3], jobs[owner].dst);
        test_uint(await_entity_args[20 + owner][0], homes[owner]);
    }

    ecs_script_task_free(tasks[0]);
    ecs_script_task_free(tasks[1]);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_loop_once(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_immediate_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .loop = EcsScriptTaskLoopOnce });

    test_bool(ecs_script_task_is_ready(task), true);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);
    test_int(await_future_count, 1);
    test_bool(ecs_script_task_is_ready(task), true);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);
    test_int(await_future_count, 1);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_loop_count_multiple_owners(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t owners[2] = {
        ecs_entity(world, { .name = "OwnerA" }),
        ecs_entity(world, { .name = "OwnerB" })
    };

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_record_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await step()", &ir_desc, NULL);

    ecs_script_task_t *tasks[2] = {
        ecs_script_task_new(script, &(ecs_script_task_desc_t){
            .entity = owners[0],
            .loop = EcsScriptTaskLoopCount,
            .iterations = 2
        }),
        ecs_script_task_new(script, &(ecs_script_task_desc_t){
            .entity = owners[1],
            .loop = EcsScriptTaskLoopCount,
            .iterations = 3
        })
    };

    int32_t future = 0;
    for (int32_t owner = 0; owner < 2; owner ++) {
        int32_t iterations = owner + 2;
        for (int32_t iteration = 0; iteration < iterations; iteration ++) {
            test_int(ecs_script_task_resume(tasks[owner], NULL),
                EcsScriptTaskPending);
            test_uint(await_entities[future], owners[owner]);

            ecs_value_t value = ecs_value(ecs_i32_t, {iteration});
            test_int(ecs_script_future_resolve(
                await_futures[future], &value), 0);
            ecs_script_future_release(await_futures[future]);
            future ++;

            test_int(ecs_script_task_resume(tasks[owner], NULL),
                iteration == iterations - 1
                    ? EcsScriptTaskDone
                    : EcsScriptTaskPending);
            test_bool(ecs_script_task_is_ready(tasks[owner]), true);
        }
    }

    test_int(await_future_count, 5);

    ecs_script_task_free(tasks[0]);
    ecs_script_task_free(tasks[1]);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_loop_count_resets_state(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t ns = ecs_entity(world, { .name = "ns" });
    ecs_entity(world, {
        .name = "Tag",
        .parent = ns
    });

    ecs_async_function(world, {
        .name = "use",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"value", ecs_id(ecs_string_t)}},
        .callback = Await_store_string_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "using ns\n"
        "const value = \"hello\"\n"
        "await use(value)", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){
            .loop = EcsScriptTaskLoopCount,
            .iterations = 2
        });

    for (int32_t i = 0; i < 2; i ++) {
        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);
        test_str(await_strings[i], "hello");

        ecs_value_t value = ecs_value(ecs_i32_t, {i});
        test_int(ecs_script_future_resolve(
            await_futures[i], &value), 0);
        ecs_script_future_release(await_futures[i]);

        test_int(ecs_script_task_resume(task, NULL), i == 1
            ? EcsScriptTaskDone
            : EcsScriptTaskPending);
    }

    test_int(await_future_count, 2);

    ecs_script_task_free(task);
    ecs_script_free(script);

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_fini(world);
}

void Await_loop_count_invalid(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "Foo {}", &ir_desc, NULL);

    test_expect_abort();
    ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .loop = EcsScriptTaskLoopCount });
}

void Await_loop_error_is_terminal(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    await_future_ctx_free_count = 0;

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_with_ctx_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await step()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .loop = EcsScriptTaskLoopForever });

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    test_int(ecs_script_future_reject(
        await_futures[0], "failed"), 0);
    ecs_script_future_release(await_futures[0]);

    ecs_script_eval_result_t result = {0};
    test_int(ecs_script_task_resume(task, &result),
        EcsScriptTaskError);
    test_assert(result.error != NULL);
    ecs_os_free(result.error);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskError);
    test_int(await_future_count, 1);
    test_int(await_future_ctx_free_count, 1);

    ecs_script_task_free(task);
    test_int(await_future_ctx_free_count, 1);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_loop_sync_yields(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_immediate_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .loop = EcsScriptTaskLoopForever });

    for (int32_t i = 0; i < 3; i ++) {
        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);
        test_int(await_future_count, i + 1);
        test_bool(ecs_script_task_is_ready(task), true);
    }

    ecs_script_task_cancel(task);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskCancelled);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_entity_enter_error_restores_state(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "@tree Bogus\nEntity {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_impl_t *impl = flecs_script_impl(script);
    ecs_script_node_t **stmts = ecs_vec_first(&impl->root->stmts);
    ecs_script_node_t *annot = stmts[0];
    ecs_script_entity_t *node = (ecs_script_entity_t*)stmts[1];
    ecs_script_runtime_t *runtime = ecs_script_runtime_new();
    ecs_script_eval_desc_t desc = { .ir = ir_enabled, .runtime = runtime };
    ecs_script_eval_visitor_t visitor;

    flecs_script_eval_visit_init(impl, &visitor, &desc);

    visitor.base.next = (ecs_script_node_t*)node;
    test_int(flecs_script_eval_node(&visitor.base, annot), 0);

    ecs_script_entity_t previous = {0};
    visitor.entity = (flecs_script_entity_state_t*)&previous;

    int32_t log_level = ecs_log_get_level();

    ecs_log_set_level(-4);
    flecs_script_entity_state_t state;
    test_int(flecs_script_eval_entity_enter(&visitor, node, &state), -1);
    ecs_log_set_level(log_level);

    test_assert(visitor.entity == (flecs_script_entity_state_t*)&previous);

    flecs_script_eval_visit_fini(&visitor, &desc);
    ecs_script_runtime_free(runtime);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_with_enter_error_restores_state(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_COMPONENT(world, AwaitTracked);
    ecs_set_hooks(world, AwaitTracked, {
        .ctor = ecs_ctor(AwaitTracked),
        .dtor = ecs_dtor(AwaitTracked)
    });
    ecs_struct(world, {
        .entity = ecs_id(AwaitTracked),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });

    ecs_struct(world, {
        .entity = ecs_entity(world, { .name = "AwaitSource" }),
        .members = {{"value", ecs_id(ecs_i32_t)}}
    });
    ecs_entity(world, { .name = "src" });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "with AwaitTracked(src[AwaitSource].value) { Foo {} }", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);
    test_assert(task != NULL);
    ecs_script_eval_result_t result = {0};

    test_int(ecs_script_task_resume(task, &result),
        EcsScriptTaskError);
    test_assert(result.error != NULL);
    test_int(await_tracked_ctor_count, 1);
    test_int(await_tracked_dtor_count, 1);

    ecs_os_free(result.error);

    ecs_script_task_free(task);
    test_int(await_tracked_ctor_count, 1);
    test_int(await_tracked_dtor_count, 1);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_cancel_nested_frames(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_TAG(world, Tag);
    ECS_TAG(world, Rel);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "with Tag {\n"
        "  Parent {\n"
        "    (Rel, Tgt) {\n"
        "      for i in 0..2 {\n"
        "        await step()\n"
        "      }\n"
        "    }\n"
        "  }\n"
        "}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    ecs_script_task_cancel(task);
    test_int(await_cancel_count, 1);
    test_int(ecs_script_future_status(await_futures[0]), EcsScriptFutureCancelled);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskCancelled);
    ecs_script_future_release(await_futures[0]);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_reject_nested_frames(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_TAG(world, Tag);
    ECS_TAG(world, Rel);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "with Tag {\n"
        "  Parent {\n"
        "    (Rel, Tgt) {\n"
        "      for i in 0..2 {\n"
        "        await step()\n"
        "      }\n"
        "    }\n"
        "  }\n"
        "}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    test_int(ecs_script_future_reject(
        await_futures[0], "nested failure"), 0);
    ecs_script_future_release(await_futures[0]);

    ecs_script_eval_result_t result = {0};
    test_int(ecs_script_task_resume(task, &result),
        EcsScriptTaskError);
    test_assert(result.error != NULL);
    test_assert(strstr(result.error, "nested failure") != NULL);
    ecs_os_free(result.error);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_cancel_is_terminal(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await step()", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);

    ecs_script_task_cancel(task);
    test_int(await_cancel_count, 1);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskCancelled);
    test_int(await_future_count, 1);
    test_bool(ecs_script_task_is_ready(task), true);

    ecs_script_future_release(await_futures[0]);
    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_immediate_resolve(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_immediate_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const value = await fetch()\n"
        "Foo {}", &ir_desc, NULL);

    ecs_script_task_t *task = ecs_script_task_new(
        script, NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);
    test_int(await_future_count, 1);
    test_assert(ecs_lookup(world, "Foo") != 0);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_export_const(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "export const value = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    int32_t log_level = ecs_log_get_level();
    ecs_log_set_level(-4);
    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    ecs_log_set_level(log_level);

    test_assert(task == NULL);
    test_int(await_future_count, 0);
    test_assert(ecs_lookup(world, "value") == 0);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_method_receiver(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t method = ecs_method(world, {
        .name = "addAsync",
        .parent = ecs_id(ecs_i64_t),
        .return_type = ecs_id(ecs_i64_t),
        .params = {{"value", ecs_id(ecs_i64_t)}},
        .callback = Await_method_placeholder
    });
    EcsScriptMethod *method_data = ecs_ensure(
        world, method, EcsScriptMethod);
    method_data->callback = NULL;
    method_data->async_callback = Await_method_callback;
    ecs_modified(world, method, EcsScriptMethod);

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "await (10).addAsync(20)", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);
    test_int(await_method_instance, 10);

    ecs_value_t result = ecs_value(ecs_i64_t, {30});
    test_int(ecs_script_future_resolve(await_futures[0], &result), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_async_method_init(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_entity_t method = ecs_async_method(world, {
        .name = "addAsync",
        .parent = ecs_id(ecs_i64_t),
        .return_type = ecs_id(ecs_i64_t),
        .params = {{"value", ecs_id(ecs_i64_t)}},
        .callback = Await_method_callback
    });
    test_assert(method != 0);
    test_assert(ecs_has(world, method, EcsScriptMethod));

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "await (10).addAsync(20)", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);
    test_int(await_method_instance, 10);

    ecs_value_t result = ecs_value(ecs_i64_t, {30});
    test_int(ecs_script_future_resolve(await_futures[0], &result), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskDone);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_added_on_task_new(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task != NULL);
    test_assert(ecs_has(world, e, EcsScriptTask));

    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);
    test_int(ecs_vec_count(&t->tasks), 1);
    test_assert(*ecs_vec_first_t(&t->tasks, ecs_script_task_t*) == task);

    ecs_script_task_free(task);
    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_not_added_without_entity(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    int32_t count_before = ecs_count(world, EcsScriptTask);
    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_count(world, EcsScriptTask), count_before);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_two_tasks(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_script_task_t *task_a = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    ecs_script_task_t *task_b = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });

    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);
    test_int(ecs_vec_count(&t->tasks), 2);

    ecs_script_task_free(task_a);
    test_assert(ecs_has(world, e, EcsScriptTask));
    t = ecs_get(world, e, EcsScriptTask);
    test_int(ecs_vec_count(&t->tasks), 1);
    test_assert(*ecs_vec_first_t(&t->tasks, ecs_script_task_t*) == task_b);

    ecs_script_task_free(task_b);
    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_entity_delete_cancels_task(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);
    ecs_script_future_release(await_futures[0]);

    test_int(await_cancel_count, 0);
    ecs_delete(world, e);
    test_int(await_cancel_count, 1);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskCancelled);
    ecs_script_task_free(task);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_serialize(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, "task_script",
        "const speed = 0.5\n"
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t script_e = ecs_entity(world, { .name = "task_script" });
    flecs_script_impl(script)->entity = script_e;

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);

    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);

    char *json = ecs_ptr_to_json(world, ecs_id(EcsScriptTask), t);
    test_assert(json != NULL);
    test_str(json,
        "[{\"script\":\"task_script\", \"status\":\"Pending\", "
        "\"line\":2, \"column\":1, "
        "\"awaiting\":\"fetch\", \"iteration\":0}]");
    ecs_os_free(json);

    int32_t v = 10;
    test_int(0, ecs_script_future_resolve(await_futures[0],
        &(ecs_value_t){ .type = ecs_id(ecs_i32_t), .ptr = &v }));
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);

    json = ecs_ptr_to_json(world, ecs_id(EcsScriptTask), t);
    test_assert(json != NULL);
    test_str(json,
        "[{\"script\":\"task_script\", \"status\":\"Done\", "
        "\"line\":0, \"column\":0, "
        "\"awaiting\":\"#0\", \"iteration\":0}]");
    ecs_os_free(json);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_deferred_one_task(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task != NULL);
    test_assert(ecs_has(stage_1, e, EcsScriptTask));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, EcsScriptTask));
    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);
    test_int(ecs_vec_count(&t->tasks), 1);
    test_assert(*ecs_vec_first_t(&t->tasks, ecs_script_task_t*) == task);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);

    int32_t v = 10;
    test_int(0, ecs_script_future_resolve(await_futures[0],
        &(ecs_value_t){ .type = ecs_id(ecs_i32_t), .ptr = &v }));
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);

    ecs_script_task_free(task);
    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_deferred_three_tasks(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_script_task_t *task_a = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    ecs_script_task_t *task_b = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    ecs_script_task_t *task_c = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task_a != NULL);
    test_assert(task_b != NULL);
    test_assert(task_c != NULL);
    test_assert(ecs_has(stage_1, e, EcsScriptTask));
    ecs_merge(stage_1);

    test_assert(ecs_has(world, e, EcsScriptTask));
    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);
    test_int(ecs_vec_count(&t->tasks), 3);

    ecs_script_task_t **tasks = ecs_vec_first(&t->tasks);
    test_assert(tasks[0] == task_a);
    test_assert(tasks[1] == task_b);
    test_assert(tasks[2] == task_c);

    ecs_script_task_free(task_a);
    test_assert(ecs_has(world, e, EcsScriptTask));
    t = ecs_get(world, e, EcsScriptTask);
    test_int(ecs_vec_count(&t->tasks), 2);

    ecs_script_task_free(task_b);
    t = ecs_get(world, e, EcsScriptTask);
    test_int(ecs_vec_count(&t->tasks), 1);
    test_assert(*ecs_vec_first_t(&t->tasks, ecs_script_task_t*) == task_c);

    ecs_script_task_free(task_c);
    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_deferred_w_existing_task(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_script_task_t *task_a = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task_a != NULL);
    test_assert(ecs_has(world, e, EcsScriptTask));

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_script_task_t *task_b = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task_b != NULL);
    ecs_merge(stage_1);

    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);
    test_int(ecs_vec_count(&t->tasks), 2);

    ecs_script_task_t **tasks = ecs_vec_first(&t->tasks);
    test_assert(tasks[0] == task_a);
    test_assert(tasks[1] == task_b);

    ecs_script_task_free(task_a);
    ecs_script_task_free(task_b);
    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_await_export_mut(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "export mut value = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    int32_t log_level = ecs_log_get_level();
    ecs_log_set_level(-4);
    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    ecs_log_set_level(log_level);

    test_assert(task == NULL);
    test_int(await_future_count, 0);
    test_assert(ecs_lookup(world, "value") == 0);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_interleaved_tasks(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_TAG(world, Tag);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *scripts[2] = {
        ecs_script_parse(world, NULL,
            "EntityA {\n"
            "  await step()\n"
            "  Tag\n"
            "}", &ir_desc, NULL),
        ecs_script_parse(world, NULL,
            "EntityB {\n"
            "  await step()\n"
            "  Tag\n"
            "}", &ir_desc, NULL)
    };
    test_assert(scripts[0] != NULL);
    test_assert(scripts[1] != NULL);

    ecs_script_task_t *tasks[2] = {
        ecs_script_task_new(scripts[0], NULL),
        ecs_script_task_new(scripts[1], NULL)
    };

    test_int(ecs_script_task_resume(tasks[0], NULL),
        EcsScriptTaskPending);
    test_int(ecs_script_task_resume(tasks[1], NULL),
        EcsScriptTaskPending);

    ecs_value_t result = ecs_value(ecs_i32_t, {0});
    test_int(ecs_script_future_resolve(await_futures[0], &result), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(tasks[0], NULL),
        EcsScriptTaskDone);

    ecs_entity_t entity_a = ecs_lookup(world, "EntityA");
    ecs_entity_t entity_b = ecs_lookup(world, "EntityB");
    test_assert(entity_a != 0);
    test_assert(entity_b != 0);
    test_assert(ecs_has(world, entity_a, Tag));
    test_assert(!ecs_has(world, entity_b, Tag));

    test_int(ecs_script_future_resolve(await_futures[1], &result), 0);
    ecs_script_future_release(await_futures[1]);
    test_int(ecs_script_task_resume(tasks[1], NULL),
        EcsScriptTaskDone);
    test_assert(ecs_has(world, entity_b, Tag));

    ecs_script_task_free(tasks[0]);
    ecs_script_task_free(tasks[1]);
    ecs_script_free(scripts[0]);
    ecs_script_free(scripts[1]);
    ecs_fini(world);
}

void Await_second_task_same_script_while_suspended(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "Tag {}\n"
        "e {}\n"
        "const v = await fetch()\n"
        "e { Tag }", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task_a = ecs_script_task_new(script, NULL);
    test_assert(task_a != NULL);
    test_int(ecs_script_task_resume(task_a, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    ecs_script_task_t *task_b = ecs_script_task_new(script, NULL);
    test_assert(task_b != NULL);

    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);

    test_int(ecs_script_task_resume(task_a, NULL),
        EcsScriptTaskDone);

    ecs_entity_t e = ecs_lookup(world, "e");
    ecs_entity_t tag = ecs_lookup(world, "Tag");
    test_assert(e != 0);
    test_assert(tag != 0);
    test_assert(ecs_has_id(world, e, tag));

    ecs_script_task_free(task_a);
    ecs_script_task_free(task_b);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_loop_forever_recreate_deleted_entity(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "e {}\n"
        "const v = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, &(
        ecs_script_task_desc_t){ .loop = EcsScriptTaskLoopForever });
    test_assert(task != NULL);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);

    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);

    ecs_delete(world, e);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 1);

    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskPending);
    test_int(await_future_count, 2);

    ecs_entity_t e2 = ecs_lookup(world, "e");
    test_assert(e2 != 0);
    test_assert(ecs_is_alive(world, e2));

    ecs_script_task_cancel(task);
    test_int(ecs_script_task_resume(task, NULL),
        EcsScriptTaskCancelled);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_task_component_deferred_new_then_free(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });

    ecs_world_t *stage_1 = ecs_is_stage(world) ? world : ecs_get_stage(world, 0);
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task != NULL);
    ecs_script_task_free(task);
    ecs_merge(stage_1);

    test_assert(!ecs_has(world, e, EcsScriptTask));

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_loop_forever_counts_iterations(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, "task_script",
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t script_e = ecs_entity(world, { .name = "task_script" });
    flecs_script_impl(script)->entity = script_e;

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){
            .entity = e, .loop = EcsScriptTaskLoopForever });

    const EcsScriptTask *t = ecs_get(world, e, EcsScriptTask);
    test_assert(t != NULL);

    int32_t i;
    for (i = 0; i < 3; i ++) {
        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);
        test_int(await_future_count, i + 1);

        int32_t v = 10;
        test_int(0, ecs_script_future_resolve(await_futures[i],
            &(ecs_value_t){ .type = ecs_id(ecs_i32_t), .ptr = &v }));
        ecs_script_future_release(await_futures[i]);

        test_int(ecs_script_task_resume(task, NULL),
            EcsScriptTaskPending);

        char *json = ecs_ptr_to_json(world, ecs_id(EcsScriptTask), t);
        test_assert(json != NULL);
        char expect[256];
        ecs_os_snprintf(expect, sizeof(expect),
            "[{\"script\":\"task_script\", \"status\":\"Pending\", "
            "\"line\":0, \"column\":0, "
            "\"awaiting\":\"#0\", \"iteration\":%d}]", i + 1);
        test_str(json, expect);
        ecs_os_free(json);
    }

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}


static ecs_script_task_t *await_cancel_task;

static void Await_cancel_task_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)argc;
    (void)argv;

    await_futures[await_future_count ++] = future;
    ecs_script_task_cancel(await_cancel_task);
}

void Await_cancel_task_from_async_callback(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_cancel_task_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n"
        "Foo {}", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    await_cancel_task = task;

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskCancelled);
    test_int(await_future_count, 1);
    test_int(await_cancel_count, 1);
    test_int(ecs_script_future_status(await_futures[0]), EcsScriptFutureCancelled);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskCancelled);
    test_int(await_future_count, 1);
    test_assert(ecs_lookup(world, "Foo") == 0);

    ecs_script_future_release(await_futures[0]);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

static ecs_script_task_t *await_reentrant_task;
static bool await_reentrant_done;

static void Await_reentrant_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)argc;
    (void)argv;

    await_futures[await_future_count ++] = future;

    if (!await_reentrant_done) {
        await_reentrant_done = true;
        ecs_script_task_resume(await_reentrant_task, NULL);
    }
}

void Await_resume_from_async_callback(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    await_reentrant_done = false;

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_reentrant_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    await_reentrant_task = ecs_script_task_new(script, NULL);
    test_assert(await_reentrant_task != NULL);

    test_expect_abort();
    ecs_script_task_resume(await_reentrant_task, NULL);
}

static ecs_script_task_t *await_free_task;

static void Await_free_task_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)ctx;
    (void)argc;
    (void)argv;

    await_futures[await_future_count ++] = future;
    ecs_script_task_free(await_free_task);
}

void Await_free_task_from_async_callback(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_free_task_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()\n", &ir_desc, NULL);
    test_assert(script != NULL);

    await_free_task = ecs_script_task_new(script, NULL);
    test_assert(await_free_task != NULL);

    test_expect_abort();
    ecs_script_task_resume(await_free_task, NULL);
}

void Await_await_in_template_body_fails_task(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "template T {\n"
        "  prop v: f32 = 1\n"
        "  await fetch()\n"
        "}\n"
        "e { T: {v: 5} }\n", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);

    ecs_script_eval_result_t result = {0};
    test_int(ecs_script_task_resume(task, &result), EcsScriptTaskError);
    test_assert(result.error != NULL);
    ecs_os_free(result.error);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_deep_scope_resume(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ECS_TAG(world, Done);
    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{.name = "value", .type = ecs_id(ecs_i32_t)}},
        .callback = Await_store_callback
    });

    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 24; i ++) {
        ecs_strbuf_append(&buf, "e%d {\nconst v%d = %d\n", i, i, i);
    }
    ecs_strbuf_appendstr(&buf, "const result = await step($v0 + $v23)\n");
    for (int i = 0; i < 24; i ++) {
        ecs_strbuf_appendstr(&buf, "Done\n}\n");
    }
    char *code = ecs_strbuf_get(&buf);
    ecs_script_t *script = ecs_script_parse(world, NULL, code, &ir_desc, NULL);
    ecs_os_free(code);
    test_assert(script != NULL);
    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);
    test_int(await_args[0], 23);
    ecs_value_t value = ecs_value(ecs_i32_t, {42});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);

    ecs_entity_t parent = 0;
    for (int i = 0; i < 24; i ++) {
        char name[32];
        snprintf(name, sizeof(name), "e%d", i);
        parent = ecs_lookup_child(world, parent, name);
        test_assert(parent != 0);
        test_assert(ecs_has(world, parent, Done));
    }
    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_deep_scope_cancel(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 24; i ++) {
        ecs_strbuf_appendstr(&buf, "if true {\nconst text = \"retained\"\n");
    }
    ecs_strbuf_appendstr(&buf, "await step()\n");
    for (int i = 0; i < 24; i ++) ecs_strbuf_appendstr(&buf, "}\n");
    char *code = ecs_strbuf_get(&buf);
    ecs_script_t *script = ecs_script_parse(world, NULL, code, &ir_desc, NULL);
    ecs_os_free(code);
    test_assert(script != NULL);
    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    ecs_script_task_cancel(task);
    test_int(await_cancel_count, 1);
    test_int(ecs_script_future_status(await_futures[0]), EcsScriptFutureCancelled);
    ecs_script_future_release(await_futures[0]);
    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_many_live_strings_resume_and_cancel(void) {
    ecs_world_t *world = ecs_init();

    for (int32_t i = 0; i < 64; i ++) {
        ecs_os_free(await_strings[i]);
    }

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    await_tracked_ctor_count = 0;
    await_tracked_dtor_count = 0;
    await_method_instance = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_strings);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);
    ecs_os_zeromem(await_entity_args);
    ecs_os_zeromem(await_i32_args);

    ecs_async_function(world, {
        .name = "step",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });
    ecs_strbuf_t buf = ECS_STRBUF_INIT;
    for (int i = 0; i < 640; i ++) {
        ecs_strbuf_append(&buf, "const v%d = \"value_%d\"\n", i, i);
    }
    ecs_strbuf_appendstr(&buf, "await step()\n");
    for (int i = 0; i < 640; i ++) {
        ecs_strbuf_append(&buf, "\"{$v%d}\" {}\n", i);
    }
    char *code = ecs_strbuf_get(&buf);
    ecs_script_t *script = ecs_script_parse(world, NULL, code, &ir_desc, NULL);
    ecs_os_free(code);
    test_assert(script != NULL);
    for (int pass = 0; pass < 2; pass ++) {
        ecs_script_task_t *task = ecs_script_task_new(script, NULL);
        test_assert(task != NULL);
        test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
        test_int(await_future_count, pass + 1);
        if (!pass) {
            ecs_script_task_cancel(task);
            test_int(await_cancel_count, 1);
            test_int(ecs_script_future_status(await_futures[pass]), EcsScriptFutureCancelled);
            test_uint(ecs_lookup(world, "value_0"), 0);
        } else {
            ecs_value_t value = ecs_value(ecs_i32_t, {42});
            test_int(ecs_script_future_resolve(await_futures[pass], &value), 0);
            test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);
            for (int i = 0; i < 640; i ++) {
                char name[32];
                snprintf(name, sizeof(name), "value_%d", i);
                test_assert(ecs_lookup(world, name) != 0);
            }
        }
        ecs_script_future_release(await_futures[pass]);
        ecs_script_task_free(task);
    }
    ecs_script_free(script);
    ecs_fini(world);
}

static void Await_observe_function_registration(ecs_iter_t *it) {
    int32_t *counts = it->ctx;
    const EcsScriptFunction *functions = ecs_field(it, EcsScriptFunction, 0);
    for (int32_t i = 0; i < it->count; i ++) {
        counts[0] ++;
        if (!functions[i].callback && functions[i].async_callback == Await_callback) {
            counts[1] ++;
        }
    }
}

void Await_register_async_publishes_complete_function(void) {
    ecs_world_t *world = ecs_init();
    int32_t counts[2] = {0};
    ecs_observer(world, {
        .query.terms = {{ecs_id(EcsScriptFunction)}},
        .events = {EcsOnSet},
        .callback = Await_observe_function_registration,
        .ctx = counts
    });
    ecs_entity_t function = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_callback
    });
    test_assert(function != 0);
    test_int(counts[0], 1);
    test_int(counts[1], 1);
    ecs_fini(world);
}

static void Await_replacement_callback(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_value_t *result)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    *(ecs_i32_t*)result->ptr = 42;
}

void Await_replace_async_function_with_sync(void) {
    ecs_world_t *world = ecs_init();
    ecs_entity_t function = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_callback
    });
    test_uint(ecs_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_replacement_callback
    }), function);
    const EcsScriptFunction *f = ecs_get(world, function, EcsScriptFunction);
    test_assert(f->async_callback == NULL);
    test_assert(f->async_cancel == NULL);
    ecs_i32_t value = 0;
    ecs_value_t result = {ecs_id(ecs_i32_t), &value};
    test_int(ecs_function_call(world, function, 0, NULL, &result), 0);
    test_int(value, 42);
    ecs_fini(world);
}

void Await_eval_after_task_removes_stale_components(void) {
    ecs_world_t *world = ecs_init();

    ECS_COMPONENT(world, Position);
    ECS_COMPONENT(world, Mass);

    ecs_struct(world, {
        .entity = ecs_id(Position),
        .members = {{"x", ecs_id(ecs_f32_t)}, {"y", ecs_id(ecs_f32_t)}}
    });

    ecs_struct(world, {
        .entity = ecs_id(Mass),
        .members = {{"value", ecs_id(ecs_f32_t)}}
    });

    ecs_entity_t cfg = ecs_entity(world, { .name = "cfg" });
    ecs_set(world, cfg, Mass, {20});

    ecs_script_t *script = ecs_script_parse(world, NULL,
        HEAD "e { if cfg[Mass].value > 10 { Position: {1, 2} } }"
        LINE "if cfg[Mass].value > 10 { f {} }", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);
    ecs_script_task_free(task);

    ecs_entity_t e = ecs_lookup(world, "e");
    test_assert(e != 0);
    test_assert(ecs_has(world, e, Position));
    test_assert(ecs_lookup(world, "f") != 0);

    ecs_set(world, cfg, Mass, {5});
    test_int(ecs_script_eval(script, &ir_desc, NULL), 0);

    test_assert(ecs_lookup(world, "e") == e);
    test_assert(!ecs_has(world, e, Position));
    test_assert(ecs_lookup(world, "f") == 0);

    ecs_script_free(script);
    ecs_fini(world);
}

void Await_call_async_immediate_resolve(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t sum = ecs_async_function(world, {
        .name = "sum",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"a", ecs_id(ecs_i32_t)},
            {"b", ecs_id(ecs_i32_t)}
        },
        .callback = Await_sum_callback
    });

    int32_t a = 10, b = 20;
    ecs_value_t argv[] = {
        { .type = ecs_id(ecs_i32_t), .ptr = &a },
        { .type = ecs_id(ecs_i32_t), .ptr = &b }
    };

    ecs_script_future_t *future = ecs_async_function_call(world, sum, 2, argv);
    test_assert(future != NULL);
    test_int(await_future_count, 1);
    test_int(ecs_script_future_status(future), EcsScriptFutureResolved);

    const ecs_value_t *value = ecs_script_future_get_value(future);
    test_assert(value != NULL);
    test_uint(value->type, ecs_id(ecs_i32_t));
    test_int(*(int32_t*)value->ptr, 30);
    test_assert(ecs_script_future_get_error(future) == NULL);
    test_uint(ecs_script_future_get_error_id(future), 0);

    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_deferred_resolve(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"id", ecs_id(ecs_i32_t)}},
        .callback = Await_store_callback
    });

    int32_t id = 5;
    ecs_value_t arg = { .type = ecs_id(ecs_i32_t), .ptr = &id };
    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 1, &arg);
    test_assert(future != NULL);
    test_int(await_future_count, 1);
    test_assert(await_futures[0] == future);
    test_int(await_args[0], 5);
    test_int(ecs_script_future_status(future), EcsScriptFuturePending);
    test_assert(ecs_script_future_get_value(future) == NULL);
    test_assert(ecs_script_future_get_error(future) == NULL);

    ecs_value_t value = ecs_value(ecs_i32_t, {50});
    test_int(ecs_script_future_resolve(future, &value), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_future_status(future), EcsScriptFutureResolved);

    const ecs_value_t *result = ecs_script_future_get_value(future);
    test_assert(result != NULL);
    test_int(*(int32_t*)result->ptr, 50);

    test_assert(ecs_script_future_resolve(future, &value) != 0);

    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_reject(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 0, NULL);
    test_assert(future != NULL);
    test_int(await_future_count, 1);

    test_int(ecs_script_future_reject(future, "failed"), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_future_status(future), EcsScriptFutureRejected);
    test_assert(ecs_script_future_get_value(future) == NULL);
    test_str(ecs_script_future_get_error(future), "failed");
    test_uint(ecs_script_future_get_error_id(future), 0);

    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_reject_id(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_entity_t timeout = ecs_entity(world, { .name = "Timeout" });

    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 0, NULL);
    test_assert(future != NULL);

    test_int(ecs_script_future_reject_id(future, timeout, "timed out"), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_future_status(future), EcsScriptFutureRejected);
    test_str(ecs_script_future_get_error(future), "timed out");
    test_uint(ecs_script_future_get_error_id(future), timeout);

    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_cancel(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 0, NULL);
    test_assert(future != NULL);
    test_int(ecs_script_future_status(future), EcsScriptFuturePending);

    ecs_script_future_cancel(future);
    test_int(await_cancel_count, 1);
    test_int(ecs_script_future_status(future), EcsScriptFutureCancelled);
    test_assert(ecs_script_future_get_value(future) == NULL);
    test_assert(ecs_script_future_get_error(future) == NULL);

    ecs_script_future_cancel(future);
    test_int(await_cancel_count, 1);

    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    test_assert(ecs_script_future_resolve(future, &value) != 0);
    test_assert(ecs_script_future_reject(future, "failed") != 0);
    ecs_script_future_release(await_futures[0]);

    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_cancel_after_resolve(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_immediate_callback,
        .cancel = Await_cancel_callback
    });

    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 0, NULL);
    test_assert(future != NULL);
    test_int(ecs_script_future_status(future), EcsScriptFutureResolved);

    ecs_script_future_cancel(future);
    test_int(await_cancel_count, 0);
    test_int(ecs_script_future_status(future), EcsScriptFutureResolved);

    const ecs_value_t *value = ecs_script_future_get_value(future);
    test_assert(value != NULL);
    test_int(*(int32_t*)value->ptr, 10);

    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_release_before_resolve(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 0, NULL);
    test_assert(future != NULL);
    ecs_script_future_release(future);

    test_int(ecs_script_future_status(await_futures[0]), EcsScriptFuturePending);
    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);

    ecs_fini(world);
}

void Await_call_async_function_ctx(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {
            {"e", ecs_id(ecs_entity_t)},
            {"v", ecs_id(ecs_i32_t)}
        },
        .callback = Await_record_callback
    });

    ecs_entity_t e = ecs_new(world);
    int32_t v = 7;
    ecs_value_t argv[] = {
        { .type = ecs_id(ecs_entity_t), .ptr = &e },
        { .type = ecs_id(ecs_i32_t), .ptr = &v }
    };

    ecs_script_future_t *future = ecs_async_function_call(world, fetch, 2, argv);
    test_assert(future != NULL);
    test_int(await_future_count, 1);
    test_uint(await_functions[0], fetch);
    test_uint(await_entities[0], 0);
    test_uint(await_entity_args[0][0], e);
    test_int(await_i32_args[0][1], 7);

    ecs_script_future_cancel(future);
    ecs_script_future_release(await_futures[0]);
    ecs_script_future_release(future);
    ecs_fini(world);
}

void Await_call_async_w_sync_function(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t fetch = ecs_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_sync_callback
    });

    test_expect_abort();
    ecs_async_function_call(world, fetch, 0, NULL);
}

void Await_call_sync_w_async_function(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_value_t result = {0};
    test_expect_abort();
    ecs_function_call(world, fetch, 0, NULL, &result);
}

void Await_call_async_invalid_arg_count(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"id", ecs_id(ecs_i32_t)}},
        .callback = Await_store_callback
    });

    test_expect_abort();
    ecs_async_function_call(world, fetch, 0, NULL);
}

void Await_call_async_invalid_arg_type(void) {
    install_test_abort();

    ecs_world_t *world = ecs_init();

    ecs_entity_t fetch = ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .params = {{"id", ecs_id(ecs_i32_t)}},
        .callback = Await_store_callback
    });

    int64_t id = 5;
    ecs_value_t arg = { .type = ecs_id(ecs_i64_t), .ptr = &id };

    test_expect_abort();
    ecs_async_function_call(world, fetch, 1, &arg);
}

void Await_await_future_status_resolved(void) {
    ecs_world_t *world = ecs_init();

    ecs_os_zeromem(await_futures);
    await_future_count = 0;
    await_cancel_count = 0;
    ecs_os_zeromem(await_args);
    ecs_os_zeromem(await_functions);
    ecs_os_zeromem(await_entities);

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(
        world, NULL, "await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_script_task_t *task = ecs_script_task_new(script, NULL);
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);
    test_int(await_future_count, 1);
    test_int(ecs_script_future_status(await_futures[0]),
        EcsScriptFuturePending);

    ecs_script_future_t *future = ecs_script_future_retain(await_futures[0]);
    ecs_value_t value = ecs_value(ecs_i32_t, {10});
    test_int(ecs_script_future_resolve(await_futures[0], &value), 0);
    ecs_script_future_release(await_futures[0]);
    test_int(ecs_script_future_status(future), EcsScriptFutureResolved);
    test_int(*(int32_t*)ecs_script_future_get_value(future)->ptr, 10);

    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskDone);
    test_int(*(int32_t*)ecs_script_future_get_value(future)->ptr, 10);
    ecs_script_future_release(future);

    ecs_script_task_free(task);
    ecs_script_free(script);
    ecs_fini(world);
}

void Await_serialize_task_after_state_type_renamed(void) {
    ecs_world_t *world = ecs_init();
    await_future_count = 0;

    ecs_async_function(world, {
        .name = "fetch",
        .return_type = ecs_id(ecs_i32_t),
        .callback = Await_store_callback
    });

    ecs_script_t *script = ecs_script_parse(world, NULL,
        "const v = await fetch()", &ir_desc, NULL);
    test_assert(script != NULL);

    ecs_entity_t e = ecs_entity(world, { .name = "e" });
    ecs_script_task_t *task = ecs_script_task_new(script,
        &(ecs_script_task_desc_t){ .entity = e });
    test_assert(task != NULL);
    test_int(ecs_script_task_resume(task, NULL), EcsScriptTaskPending);

    ecs_entity_t state_type = ecs_lookup(world, "flecs.script.task_state_t");
    test_assert(state_type != 0);
    ecs_set_name(world, state_type, "renamed");

    ecs_entity_to_json_desc_t desc = ECS_ENTITY_TO_JSON_INIT;
    desc.serialize_values = true;
    char *json = ecs_entity_to_json(world, e, &desc);
    test_assert(json != NULL);
    ecs_os_free(json);

    test_int(await_future_count, 1);
    ecs_script_task_free(task);
    ecs_script_future_release(await_futures[0]);
    ecs_script_free(script);
    ecs_fini(world);
}
