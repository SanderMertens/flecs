#include <addons.h>

static char *log_msg = NULL;

static void log_capture(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)level; (void)file; (void)line;
    ecs_os_free(log_msg);
    log_msg = ecs_os_strdup(msg);
}

void Log_parser_error_column_0_at_newline(void) {
    ecs_world_t *world = ecs_mini();

    /* Expression starts at buf + 1, so buf[0] is before the expression */
    char buf[] = "a\nX";
    const char *expr = &buf[1];

    ecs_os_api_log_t prev_log = ecs_os_api.log_;
    ecs_os_api.log_ = log_capture;
    ecs_parser_error(NULL, expr, 0, "error");
    ecs_os_api.log_ = prev_log;

    test_assert(log_msg != NULL);
    test_str(log_msg, "1: error\n\n^");
    ecs_os_free(log_msg);
    log_msg = NULL;

    ecs_fini(world);
}

static int error_count = 0;

static void count_errors(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    (void)file; (void)line; (void)msg;
    if (level == -3) {
        error_count ++;
    }
}

static void* log_error_thread(void *arg) {
    (void)arg;
    ecs_err("other thread error");
    return NULL;
}

static void* capture_error_thread(void *arg) {
    (void)arg;
    ecs_log_start_capture(true);
    ecs_err("other thread error");
    return ecs_log_stop_capture();
}

static void* get_log_level_thread(void *arg) {
    (void)arg;
    return (void*)(intptr_t)ecs_log_get_level();
}

void Log_capture_ignores_error_from_other_thread(void) {
    ecs_world_t *world = ecs_mini();

    ecs_os_api_log_t prev_log = ecs_os_api.log_;
    int prev_level = ecs_log_set_level(-1);
    ecs_os_api.log_ = count_errors;
    error_count = 0;

    ecs_log_start_capture(true);
    ecs_os_thread_join(ecs_os_thread_new(log_error_thread, NULL));
    ecs_err("this thread error");
    char *err = ecs_log_stop_capture();

    ecs_os_api.log_ = prev_log;
    ecs_log_set_level(prev_level);

    test_str(err, "this thread error");
    test_int(error_count, 1);
    ecs_os_free(err);

    ecs_fini(world);
}

void Log_capture_on_other_thread(void) {
    ecs_world_t *world = ecs_mini();

    ecs_log_start_capture(true);
    char *other = ecs_os_thread_join(
        ecs_os_thread_new(capture_error_thread, NULL));
    ecs_err("this thread error");
    char *err = ecs_log_stop_capture();

    test_str(other, "other thread error");
    test_str(err, "this thread error");
    ecs_os_free(other);
    ecs_os_free(err);

    ecs_fini(world);
}

void Log_collect_errors_ignores_error_from_other_thread(void) {
    ecs_world_t *world = ecs_mini();

    ecs_os_api_log_t prev_log = ecs_os_api.log_;
    int prev_level = ecs_log_set_level(-1);
    ecs_os_api.log_ = count_errors;
    error_count = 0;

    ecs_vec_t errors;
    ecs_vec_init_t(NULL, &errors, char*, 0);
    ecs_log_start_collect_errors(&errors);
    ecs_os_thread_join(ecs_os_thread_new(log_error_thread, NULL));
    ecs_log_stop_collect_errors();

    ecs_os_api.log_ = prev_log;
    ecs_log_set_level(prev_level);

    test_int(ecs_vec_count(&errors), 0);
    test_int(error_count, 1);
    ecs_vec_fini_t(NULL, &errors, char*);

    ecs_fini(world);
}

void Log_capture_keeps_log_level_of_other_thread(void) {
    ecs_world_t *world = ecs_mini();

    int prev_level = ecs_log_set_level(-4);
    ecs_log_start_capture(true);
    intptr_t level = (intptr_t)ecs_os_thread_join(
        ecs_os_thread_new(get_log_level_thread, NULL));
    ecs_os_free(ecs_log_stop_capture());
    ecs_log_set_level(prev_level);

    test_int(level, -4);

    ecs_fini(world);
}
