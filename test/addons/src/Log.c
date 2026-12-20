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
