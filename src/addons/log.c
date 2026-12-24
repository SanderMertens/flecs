/**
 * @file addons/log.c
 * @brief Log addon.
 */

#include "../private_api.h"

/* Storage of state that belongs to the thread that captures the log. */
#ifndef FLECS_THREAD_LOCAL
#ifdef _MSC_VER
#define FLECS_THREAD_LOCAL __declspec(thread)
#else
#define FLECS_THREAD_LOCAL __thread
#endif
#endif

/* Log settings of a thread that captures, used instead of those of the OS API.
 * The OS API is shared by all threads, so a capture must not change it. */
typedef struct flecs_log_override_t {
    ecs_os_api_log_t log;     /* NULL if the thread doesn't capture */
    ecs_os_api_log_t api_log; /* Log function of the OS API at the start */
    int level;
    bool colors;
} flecs_log_override_t;

static FLECS_THREAD_LOCAL flecs_log_override_t flecs_log_override;

/* Get log function for the current thread. A log function that is set in the OS
 * API during a capture takes precedence over the capture. */
static ecs_os_api_log_t flecs_log_get_func(void) {
    if (flecs_log_override.log &&
        flecs_log_override.api_log == ecs_os_api.log_)
    {
        return flecs_log_override.log;
    }
    return ecs_os_api.log_;
}

void flecs_log_write(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    ecs_os_api_log_t log = flecs_log_get_func();
    if (log) {
        log(level, file, line, msg);
    }
}

bool flecs_log_has_colors(void) {
    if (flecs_log_override.log) {
        return flecs_log_override.colors;
    }
    return ECS_BIT_IS_SET(ecs_os_api.flags_, EcsOsApiLogWithColors);
}

#ifdef FLECS_LOG

static flecs_log_override_t flecs_log_override_new(
    ecs_os_api_log_t log,
    int level)
{
    return (flecs_log_override_t){
        .log = log,
        .api_log = ecs_os_api.log_,
        .level = level
    };
}

static FLECS_THREAD_LOCAL ecs_strbuf_t *flecs_log_last_err = NULL;
static FLECS_THREAD_LOCAL bool flecs_log_append_errors = false;
static FLECS_THREAD_LOCAL int32_t flecs_log_last_err_line = 0;
static FLECS_THREAD_LOCAL int32_t flecs_log_last_err_column = 0;
static FLECS_THREAD_LOCAL int32_t flecs_parser_err_line = 0;
static FLECS_THREAD_LOCAL int32_t flecs_parser_err_column = 0;
static FLECS_THREAD_LOCAL ecs_os_api_log_t flecs_log_prev_log = NULL;
static FLECS_THREAD_LOCAL ecs_os_api_log_t flecs_log_prev_fatal_log = NULL;
static FLECS_THREAD_LOCAL flecs_log_override_t flecs_log_prev_override;
static FLECS_THREAD_LOCAL int flecs_log_prev_level = 0;
static FLECS_THREAD_LOCAL int flecs_log_capture_depth = 0;
static FLECS_THREAD_LOCAL int32_t flecs_log_stopped_err_line = 0;
static FLECS_THREAD_LOCAL int32_t flecs_log_stopped_err_column = 0;

typedef struct flecs_log_capture_frame_t {
    ecs_strbuf_t *last_err;
    bool append_errors;
    int32_t last_err_line;
    int32_t last_err_column;
    int32_t parser_err_line;
    int32_t parser_err_column;
    int32_t depth;
    struct flecs_log_capture_frame_t *prev;
} flecs_log_capture_frame_t;

static FLECS_THREAD_LOCAL flecs_log_capture_frame_t
    *flecs_log_capture_frames = NULL;

typedef struct flecs_log_collect_frame_t {
    ecs_vec_t *errors;
    ecs_os_api_log_t prev_log;
    int prev_level;
    flecs_log_override_t prev_override;
    int32_t capture_depth;
    struct flecs_log_collect_frame_t *prev;
} flecs_log_collect_frame_t;

static FLECS_THREAD_LOCAL flecs_log_collect_frame_t
    *flecs_log_collect_frames = NULL;
static FLECS_THREAD_LOCAL bool flecs_log_uncaptured_active = false;

static void flecs_set_prev_log(
    ecs_os_api_log_t prev_log,
    bool try)
{
    flecs_log_prev_log = try ? NULL : prev_log;
    flecs_log_prev_fatal_log = prev_log;
}

static void flecs_log_capture_log(
    int32_t level, 
    const char *file,
    int32_t line, 
    const char *msg)
{
    (void)file; (void)line;

    if (level <= -4) {
        /* Make sure to always log fatal errors */
        if (flecs_log_prev_fatal_log) {
            ecs_log_enable_colors(true);
            flecs_log_prev_fatal_log(level, file, line, msg);
            ecs_log_enable_colors(false);
            return;
        } else {
            fprintf(stderr, "%s:%d: %s", file, line, msg);
        }
    }

#ifdef FLECS_DEBUG
    /* In debug mode, log unexpected errors to the console */
    if (level < 0) {
        /* Also log to previous log function in debug mode */
        if (flecs_log_prev_log) {
            ecs_log_enable_colors(true);
            flecs_log_prev_log(level, file, line, msg);
            ecs_log_enable_colors(false);
        }
    }
#endif

    if (level <= -3 && (!flecs_log_last_err || flecs_log_append_errors)) {
        if (!flecs_log_last_err) {
            flecs_log_last_err = ecs_os_calloc_t(ecs_strbuf_t);
        } else {
            ecs_strbuf_appendch(flecs_log_last_err, '\n');
        }

        ecs_strbuf_appendstr(flecs_log_last_err, msg);
    }

    if (!flecs_log_last_err_line && level <= -3) {
        flecs_log_last_err_line = flecs_parser_err_line;
        flecs_log_last_err_column = flecs_parser_err_column;
    }
}

static char* flecs_log_get_captured_log(void) {
    if (!flecs_log_last_err) {
        return NULL;
    }

    char *result = ecs_strbuf_get(flecs_log_last_err);
    ecs_os_free(flecs_log_last_err);
    flecs_log_last_err = NULL;
    return result;
}

bool flecs_log_capture_set_append(bool append) {
    bool prev = flecs_log_append_errors;
    flecs_log_append_errors = append;
    return prev;
}

void ecs_log_start_capture(bool try) {
    if (flecs_log_capture_depth ++) {
        return;
    }

    flecs_log_last_err_line = 0;
    flecs_log_last_err_column = 0;
    flecs_parser_err_line = 0;
    flecs_parser_err_column = 0;
    flecs_log_prev_override = flecs_log_override;
    flecs_log_prev_level = ecs_log_get_level();
    flecs_set_prev_log(flecs_log_get_func(), try);

    /* Ignore debug tracing, log warnings/errors */
    flecs_log_override = flecs_log_override_new(flecs_log_capture_log, -1);
}

char* ecs_log_stop_capture(void) {
    ecs_assert(flecs_log_capture_depth > 0, ECS_INVALID_OPERATION,
        "log capture not active");
    if (-- flecs_log_capture_depth) {
        return NULL;
    }

    flecs_log_stopped_err_line = flecs_log_last_err_line;
    flecs_log_stopped_err_column = flecs_log_last_err_column;
    flecs_log_override = flecs_log_prev_override;
    return flecs_log_get_captured_log();
}

static void flecs_log_collect_log(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg);

static flecs_log_collect_frame_t* flecs_log_collect_outer(
    flecs_log_collect_frame_t *frame)
{
    while (frame->prev && frame->prev_log == flecs_log_collect_log) {
        frame = frame->prev;
    }
    return frame;
}

static void flecs_log_collect_log(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    flecs_log_collect_frame_t *frame = flecs_log_collect_frames;
    if (!frame) {
        return;
    }

    flecs_log_collect_frame_t *outer = flecs_log_collect_outer(frame);

    if (level <= -4 && outer->prev_log) {
        outer->prev_log(level, file, line, msg);
    }

    if (level <= -3) {
        if (flecs_log_capture_depth > frame->capture_depth &&
            !flecs_log_uncaptured_active)
        {
            return;
        }

        ecs_vec_append_t(NULL, frame->errors, char*)[0] = ecs_os_strdup(msg);
        return;
    }

    if (outer->prev_log && level <= frame->prev_level &&
        level <= outer->prev_level)
    {
        outer->prev_log(level, file, line, msg);
    }
}

void ecs_log_start_collect_errors(
    ecs_vec_t *errors)
{
    ecs_assert(errors != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_log_collect_frame_t *frame =
        ecs_os_calloc_t(flecs_log_collect_frame_t);
    frame->errors = errors;
    frame->prev_log = flecs_log_get_func();
    frame->prev_level = ecs_log_get_level();
    frame->prev_override = flecs_log_override;
    frame->capture_depth = flecs_log_capture_depth;
    frame->prev = flecs_log_collect_frames;
    flecs_log_collect_frames = frame;

    flecs_log_override = flecs_log_override_new(
        flecs_log_collect_log, ECS_MAX(frame->prev_level, -1));
}

void ecs_log_stop_collect_errors(void) {
    flecs_log_collect_frame_t *frame = flecs_log_collect_frames;
    ecs_assert(frame != NULL, ECS_INVALID_OPERATION,
        "error collection not active");
    ecs_assert(frame->capture_depth == flecs_log_capture_depth,
        ECS_INVALID_OPERATION, "mismatching log capture calls");
    flecs_log_override = frame->prev_override;
    flecs_log_collect_frames = frame->prev;
    ecs_os_free(frame);
}

void flecs_log_capture_push(bool try) {
    ecs_log_start_capture(try);
    if (flecs_log_capture_depth == 1) {
        return;
    }

    flecs_log_capture_frame_t *frame =
        ecs_os_malloc_t(flecs_log_capture_frame_t);
    frame->last_err = flecs_log_last_err;
    frame->append_errors = flecs_log_append_errors;
    flecs_log_append_errors = false;
    frame->last_err_line = flecs_log_last_err_line;
    frame->last_err_column = flecs_log_last_err_column;
    frame->parser_err_line = flecs_parser_err_line;
    frame->parser_err_column = flecs_parser_err_column;
    frame->depth = flecs_log_capture_depth;
    frame->prev = flecs_log_capture_frames;
    flecs_log_capture_frames = frame;

    flecs_log_last_err = NULL;
    flecs_log_last_err_line = 0;
    flecs_log_last_err_column = 0;
    flecs_parser_err_line = 0;
    flecs_parser_err_column = 0;
}

char* flecs_log_capture_pop(void) {
    flecs_log_capture_frame_t *frame = flecs_log_capture_frames;
    if (!frame || frame->depth != flecs_log_capture_depth) {
        return ecs_log_stop_capture();
    }

    char *result = flecs_log_get_captured_log();
    flecs_log_stopped_err_line = flecs_log_last_err_line;
    flecs_log_stopped_err_column = flecs_log_last_err_column;

    flecs_log_last_err = frame->last_err;
    flecs_log_append_errors = frame->append_errors;
    flecs_log_last_err_line = frame->last_err_line;
    flecs_log_last_err_column = frame->last_err_column;
    flecs_parser_err_line = frame->parser_err_line;
    flecs_parser_err_column = frame->parser_err_column;
    flecs_log_capture_frames = frame->prev;
    ecs_os_free(frame);
    flecs_log_capture_depth --;
    return result;
}

void flecs_log_uncaptured(
    int32_t level,
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    bool prev_active = flecs_log_uncaptured_active;
    flecs_log_uncaptured_active = true;
    if (!flecs_log_capture_depth) {
        if (level <= ecs_log_get_level()) {
            ecs_printv_(level, NULL, 0, fmt, args);
        }
    } else if (flecs_log_prev_fatal_log && level <= flecs_log_prev_level) {
        char *msg = flecs_vasprintf(fmt, args);
        flecs_log_prev_fatal_log(level, NULL, 0, msg);
        ecs_os_free(msg);
    }
    flecs_log_uncaptured_active = prev_active;
    va_end(args);
}

void flecs_log_get_captured_error_pos(
    int32_t *line,
    int32_t *column)
{
    if (line) {
        *line = flecs_log_stopped_err_line;
    }

    if (column) {
        *column = flecs_log_stopped_err_column;
    }
}

void flecs_colorize_buf(
    char *msg,
    bool enable_colors,
    ecs_strbuf_t *buf)
{
    ecs_assert(msg != NULL, ECS_INTERNAL_ERROR, NULL);
    ecs_assert(buf != NULL, ECS_INTERNAL_ERROR, NULL);

    char *ptr, ch, prev = '\0';
    bool isNum = false;
    char isStr = '\0';
    bool isVar = false;
    bool overrideColor = false;
    bool autoColor = true;
    bool dontAppend = false;

    for (ptr = msg; (ch = *ptr); ptr++) {
        dontAppend = false;

        if (!overrideColor) {
            if (isNum && !isdigit(ch) && !isalpha(ch) && (ch != '.') && (ch != '%')) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
                isNum = false;
            }

            if (isStr && (isStr == ch) && prev != '\\') {
                isStr = '\0';
            } else if (((ch == '\'') || (ch == '"')) && !isStr &&
                !isalpha(prev) && (prev != '\\'))
            {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_CYAN);
                isStr = ch;
            }

            if ((isdigit(ch) || (ch == '%' && isdigit(prev)) ||
                (ch == '-' && isdigit(ptr[1]))) && !isNum && !isStr && !isVar &&
                 !isalpha(prev) && !isdigit(prev) && (prev != '_') &&
                 (prev != '.'))
            {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_GREEN);
                isNum = true;
            }

            if (isVar && !isalpha(ch) && !isdigit(ch) && ch != '_') {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
                isVar = false;
            }

            if (!isStr && !isVar && ch == '$' && isalpha(ptr[1])) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_CYAN);
                isVar = true;
            }
        }

        if (!isVar && !isStr && !isNum && ch == '#' && ptr[1] == '[') {
            bool isColor = true;
            overrideColor = true;

            /* Custom colors */
            if (!ecs_os_strncmp(&ptr[2], "]", ecs_os_strlen("]"))) {
                autoColor = false;
            } else if (!ecs_os_strncmp(&ptr[2], "green]", ecs_os_strlen("green]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_GREEN);
            } else if (!ecs_os_strncmp(&ptr[2], "red]", ecs_os_strlen("red]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_RED);
            } else if (!ecs_os_strncmp(&ptr[2], "blue]", ecs_os_strlen("blue]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_BLUE);
            } else if (!ecs_os_strncmp(&ptr[2], "magenta]", ecs_os_strlen("magenta]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_MAGENTA);
            } else if (!ecs_os_strncmp(&ptr[2], "cyan]", ecs_os_strlen("cyan]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_CYAN);
            } else if (!ecs_os_strncmp(&ptr[2], "yellow]", ecs_os_strlen("yellow]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_YELLOW);
            } else if (!ecs_os_strncmp(&ptr[2], "grey]", ecs_os_strlen("grey]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_GREY);
            } else if (!ecs_os_strncmp(&ptr[2], "white]", ecs_os_strlen("white]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
            } else if (!ecs_os_strncmp(&ptr[2], "bold]", ecs_os_strlen("bold]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_BOLD);
            } else if (!ecs_os_strncmp(&ptr[2], "normal]", ecs_os_strlen("normal]"))) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
            } else if (!ecs_os_strncmp(&ptr[2], "reset]", ecs_os_strlen("reset]"))) {
                overrideColor = false;
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
            } else {
                isColor = false;
                overrideColor = false;
            }

            if (isColor) {
                ptr += 2;
                while ((ch = *ptr) != ']') ptr ++;
                dontAppend = true;
            }

            if (!autoColor) {
                overrideColor = true;
            }
        }

        if (ch == '\n') {
            if (isNum || isStr || isVar || overrideColor) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
                overrideColor = false;
                isNum = false;
                isStr = false;
                isVar = false;
            }
        }

        if (!dontAppend) {
            ecs_strbuf_appendstrn(buf, ptr, 1);
        }

        if (!overrideColor) {
            if (((ch == '\'') || (ch == '"')) && !isStr) {
                if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
            }
        }

        prev = ch;
    }

    if (isNum || isStr || isVar || overrideColor) {
        if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
    }
}

void ecs_printv_(
    int32_t level,
    const char *file,
    int32_t line,
    const char *fmt,
    va_list args)
{
    (void)level;
    (void)line;

    ecs_strbuf_t msg_buf = ECS_STRBUF_INIT;

    /* Apply color. Even if we don't want color, we still need to call the
     * colorize function to get rid of the color tags (e.g. #[green]) */
    char *msg_nocolor = flecs_vasprintf(fmt, args);
    flecs_colorize_buf(msg_nocolor, 
        flecs_log_has_colors(), &msg_buf);
    ecs_os_free(msg_nocolor);

    char *msg = ecs_strbuf_get(&msg_buf);

    if (msg) {
        flecs_log_write(level, file, line, msg);
        ecs_os_free(msg);
    } else {
        flecs_log_write(level, file, line, "");
    }
}

void ecs_print_(
    int32_t level,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    ecs_printv_(level, file, line, fmt, args);
    va_end(args);    
}

void ecs_logv_(
    int32_t level,
    const char *file,
    int32_t line,
    const char *fmt,
    va_list args)
{
    if (level > ecs_log_get_level()) {
        return;
    }

    ecs_printv_(level, file, line, fmt, args);
}

void ecs_log_(
    int32_t level,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    if (level > ecs_log_get_level()) {
        return;
    }

    va_list args;
    va_start(args, fmt);
    ecs_printv_(level, file, line, fmt, args);
    va_end(args);    
}


void ecs_log_push_(
    int32_t level) 
{
    if (level <= ecs_log_get_level()) {
        ecs_os_api.log_indent_ ++;
    }
}

void ecs_log_pop_(
    int32_t level)
{
    if (level <= ecs_log_get_level()) {
        ecs_os_api.log_indent_ --;
        ecs_assert(ecs_os_api.log_indent_ >= 0, ECS_INTERNAL_ERROR, NULL);
    }
}

static void flecs_parser_errorv(
    const char *name,
    const char *expr, 
    int64_t column_arg,
    const char *fmt,
    va_list args,
    bool is_warning)
{
    if (expr) {
        if (column_arg > ecs_os_strlen(expr)) {
            column_arg = 0;
        }
    } else if (column_arg > 65536) {
        /* Limit column size, which prevents the code from throwing up when the
         * function is called with (expr - ptr), and expr is NULL. */
        column_arg = 0;
    }

    if (column_arg < -1) {
        column_arg = -1;
    }

    int32_t column = flecs_itoi32(column_arg);

    if (ecs_log_get_level() >= -2) {
        ecs_strbuf_t msg_buf = ECS_STRBUF_INIT;

        /* Count number of newlines up until column_arg */
        int32_t i, line = 1, line_start = 0;
        if (expr) {
            for (i = 0; i < column; i ++) {
                if (expr[i] == '\n') {
                    line ++;
                    line_start = i + 1;
                }
            }

            ecs_strbuf_append(&msg_buf, "%d: ", line);
        }

        if (!is_warning) {
            if (expr && column != -1) {
                flecs_parser_err_line = line;
                flecs_parser_err_column = column - line_start + 1;
            } else {
                flecs_parser_err_line = 0;
                flecs_parser_err_column = 0;
            }
        }

        ecs_strbuf_vappend(&msg_buf, fmt, args);

        if (expr) {
            ecs_strbuf_appendch(&msg_buf, '\n');

            /* Find start of line by taking column and looking for the
             * last occurring newline */
            if (column != -1) {
                const char *ptr = &expr[column];
                if (ptr[0] == '\n') {
                    ptr --;
                }

                while (ptr[0] != '\n' && ptr > expr) {
                    ptr --;
                }
                
                if (ptr[0] == '\n') {
                    ptr ++;
                }

                if (ptr == expr) {
                    /* ptr is already at start of line */
                } else {
                    column -= (int32_t)(ptr - expr);
                    expr = ptr;
                }
            }

            /* Strip newlines from current statement, if any */            
            const char *newline_ptr = strchr(expr, '\n');
            if (newline_ptr) {
                /* Strip newline from expr */
                ecs_strbuf_appendstrn(&msg_buf, expr, 
                    (int32_t)(newline_ptr - expr));
            } else {
                ecs_strbuf_appendstr(&msg_buf, expr);
            }

            ecs_strbuf_appendch(&msg_buf, '\n');

            if (column != -1) {
                int32_t c;
                for (c = 0; c < column; c ++) {
                    ecs_strbuf_appendch(&msg_buf, ' ');
                }

                ecs_strbuf_appendch(&msg_buf, '^');
            }
        }

        char *msg = ecs_strbuf_get(&msg_buf);
        if (is_warning) {
            ecs_os_warn(name, 0, msg);
        } else {
            ecs_os_err(name, 0, msg);
        }

        ecs_os_free(msg);
    }
}

void ecs_parser_errorv_(
    const char *name,
    const char *expr, 
    int64_t column_arg,
    const char *fmt,
    va_list args)
{
    flecs_parser_errorv(name, expr, column_arg, fmt, args, false);
}

void ecs_parser_warningv_(
    const char *name,
    const char *expr, 
    int64_t column_arg,
    const char *fmt,
    va_list args)
{
    flecs_parser_errorv(name, expr, column_arg, fmt, args, true);
}

void ecs_parser_error_(
    const char *name,
    const char *expr, 
    int64_t column,
    const char *fmt,
    ...)
{
    if (ecs_log_get_level() >= -2) {
        va_list args;
        va_start(args, fmt);
        ecs_parser_errorv_(name, expr, column, fmt, args);
        va_end(args);
    }
}

void ecs_parser_warning_(
    const char *name,
    const char *expr, 
    int64_t column,
    const char *fmt,
    ...)
{
    if (ecs_log_get_level() >= -2) {
        va_list args;
        va_start(args, fmt);
        ecs_parser_warningv_(name, expr, column, fmt, args);
        va_end(args);
    }
}

void ecs_abort_(
    int32_t err,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    if (fmt) {
        va_list args;
        va_start(args, fmt);
        char *msg = flecs_vasprintf(fmt, args);
        va_end(args);
        ecs_fatal_(file, line, "#[red]abort()#[reset]: %s (#[blue]%s#[reset])", 
            msg, ecs_strerror(err));
        ecs_os_free(msg);
    } else {
        ecs_fatal_(file, line, "#[red]abort()#[reset]: #[blue]%s#[reset]", 
            ecs_strerror(err));
    }

    ecs_os_api.log_last_error_ = err;
}

void ecs_assert_log_(
    int32_t err,
    const char *cond_str,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    if (fmt) {
        va_list args;
        va_start(args, fmt);
        char *msg = flecs_vasprintf(fmt, args);
        va_end(args);
        ecs_fatal_(file, line, "#[red]assert(%s)#[reset]: %s (#[blue]%s#[reset])",
            cond_str, msg, ecs_strerror(err));
        ecs_os_free(msg);
    } else {
        ecs_fatal_(file, line, "#[red]assert(%s)#[reset] (#[blue]%s#[reset])",
            cond_str, ecs_strerror(err));
    }

    ecs_os_api.log_last_error_ = err;
}

void ecs_deprecated_(
    const char *file,
    int32_t line,
    const char *msg)
{
    ecs_err_(file, line, "%s", msg);
}

bool ecs_should_log(int32_t level) {
#   if !defined(FLECS_LOG_3)
    if (level == 3) {
        return false;
    }
#   endif
#   if !defined(FLECS_LOG_2)
    if (level == 2) {
        return false;
    }
#   endif
#   if !defined(FLECS_LOG_1)
    if (level == 1) {
        return false;
    }
#   endif

    return level <= ecs_log_get_level();
}

#define ECS_ERR_STR(code) case code: return &(#code[4])

const char* ecs_strerror(
    int32_t error_code)
{
    switch (error_code) {
    ECS_ERR_STR(ECS_INVALID_PARAMETER);
    ECS_ERR_STR(ECS_INTERNAL_ERROR);
    ECS_ERR_STR(ECS_ALREADY_DEFINED);
    ECS_ERR_STR(ECS_INVALID_COMPONENT_SIZE);
    ECS_ERR_STR(ECS_INVALID_COMPONENT_ALIGNMENT);
    ECS_ERR_STR(ECS_NAME_IN_USE);
    ECS_ERR_STR(ECS_OUT_OF_MEMORY);
    ECS_ERR_STR(ECS_DOUBLE_FREE);
    ECS_ERR_STR(ECS_OPERATION_FAILED);
    ECS_ERR_STR(ECS_INVALID_CONVERSION);
    ECS_ERR_STR(ECS_MODULE_UNDEFINED);
    ECS_ERR_STR(ECS_MISSING_SYMBOL);
    ECS_ERR_STR(ECS_ALREADY_IN_USE);
    ECS_ERR_STR(ECS_CYCLE_DETECTED);
    ECS_ERR_STR(ECS_LEAK_DETECTED);
    ECS_ERR_STR(ECS_COLUMN_INDEX_OUT_OF_RANGE);
    ECS_ERR_STR(ECS_COLUMN_IS_NOT_SHARED);
    ECS_ERR_STR(ECS_COLUMN_IS_SHARED);
    ECS_ERR_STR(ECS_COLUMN_TYPE_MISMATCH);
    ECS_ERR_STR(ECS_INVALID_WHILE_READONLY);
    ECS_ERR_STR(ECS_INVALID_FROM_WORKER);
    ECS_ERR_STR(ECS_OUT_OF_RANGE);
    ECS_ERR_STR(ECS_MISSING_OS_API);
    ECS_ERR_STR(ECS_UNSUPPORTED);
    ECS_ERR_STR(ECS_ACCESS_VIOLATION);
    ECS_ERR_STR(ECS_COMPONENT_NOT_REGISTERED);
    ECS_ERR_STR(ECS_INCONSISTENT_COMPONENT_ID);
    ECS_ERR_STR(ECS_INCONSISTENT_NAME);
    ECS_ERR_STR(ECS_INCONSISTENT_COMPONENT_ACTION);
    ECS_ERR_STR(ECS_INVALID_OPERATION);
    ECS_ERR_STR(ECS_CONSTRAINT_VIOLATED);
    ECS_ERR_STR(ECS_LOCKED_STORAGE);
    }

    return "unknown error code";
}

#else

/* Empty bodies for when logging is disabled */

void ecs_log_(
    int32_t level,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    (void)level;
    (void)file;
    (void)line;
    (void)fmt;
}

void ecs_parser_error_(
    const char *name,
    const char *expr, 
    int64_t column,
    const char *fmt,
    ...)
{
    (void)name;
    (void)expr;
    (void)column;
    (void)fmt;
}

void ecs_parser_errorv_(
    const char *name,
    const char *expr, 
    int64_t column,
    const char *fmt,
    va_list args)
{
    (void)name;
    (void)expr;
    (void)column;
    (void)fmt;
    (void)args;
}


void ecs_parser_warning_(
    const char *name,
    const char *expr, 
    int64_t column,
    const char *fmt,
    ...)
{
    (void)name;
    (void)expr;
    (void)column;
    (void)fmt;
}

void ecs_parser_warningv_(
    const char *name,
    const char *expr, 
    int64_t column,
    const char *fmt,
    va_list args)
{
    (void)name;
    (void)expr;
    (void)column;
    (void)fmt;
    (void)args;
}

void ecs_abort_(
    int32_t error_code,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    (void)file;
    (void)line;
    (void)fmt;
    ecs_os_api.log_last_error_ = error_code;
}

void ecs_assert_log_(
    int32_t error_code,
    const char *condition_str,
    const char *file,
    int32_t line,
    const char *fmt,
    ...)
{
    (void)condition_str;
    (void)file;
    (void)line;
    (void)fmt;
    ecs_os_api.log_last_error_ = error_code;
}

bool flecs_log_capture_set_append(bool append) {
    (void)append;
    return false;
}

void ecs_log_start_capture(bool try) {
    (void)try;
}

char* ecs_log_stop_capture(void) {
    return NULL;
}

void ecs_log_start_collect_errors(
    ecs_vec_t *errors)
{
    (void)errors;
}

void ecs_log_stop_collect_errors(void) { }

void flecs_log_capture_push(bool try) {
    (void)try;
}

char* flecs_log_capture_pop(void) {
    return NULL;
}

void flecs_log_uncaptured(
    int32_t level,
    const char *fmt,
    ...)
{
    (void)level;
    (void)fmt;
}

void flecs_log_get_captured_error_pos(
    int32_t *line,
    int32_t *column)
{
    if (line) {
        *line = 0;
    }

    if (column) {
        *column = 0;
    }
}

#endif

int ecs_log_get_level(void) {
    if (flecs_log_override.log) {
        return flecs_log_override.level;
    }
    return ecs_os_api.log_level_;
}

int ecs_log_set_level(
    int level)
{
    int prev = ecs_log_get_level();
    if (flecs_log_override.log) {
        flecs_log_override.level = level;
    } else {
        ecs_os_api.log_level_ = level;
    }
    return prev;
}

bool ecs_log_enable_colors(
    bool enabled)
{
    bool prev = flecs_log_has_colors();
    if (flecs_log_override.log) {
        flecs_log_override.colors = enabled;
    } else {
        ECS_BIT_COND(ecs_os_api.flags_, EcsOsApiLogWithColors, enabled);
    }
    return prev;
}

bool ecs_log_enable_timestamp(
    bool enabled)
{
    bool prev = ecs_os_api.flags_ & EcsOsApiLogWithTimeStamp;
    ECS_BIT_COND(ecs_os_api.flags_, EcsOsApiLogWithTimeStamp, enabled);
    return prev;
}

bool ecs_log_enable_timedelta(
    bool enabled)
{
    bool prev = ecs_os_api.flags_ & EcsOsApiLogWithTimeDelta;
    ECS_BIT_COND(ecs_os_api.flags_, EcsOsApiLogWithTimeDelta, enabled);
    return prev;
}

int ecs_log_last_error(void)
{
    int result = ecs_os_api.log_last_error_;
    ecs_os_api.log_last_error_ = 0;
    return result;
}
