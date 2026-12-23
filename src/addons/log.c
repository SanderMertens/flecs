/**
 * @file addons/log.c
 * @brief Log addon.
 */

#include "../private_api.h"

#ifdef FLECS_LOG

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

typedef struct flecs_log_collect_frame_t {
    ecs_vec_t *errors;
    ecs_os_api_log_t prev_log;
    int32_t prev_level;
    int32_t capture_depth;
    struct flecs_log_collect_frame_t *prev;
} flecs_log_collect_frame_t;

/* Capture state of a thread. Only exists while a capture or error collection
 * is active, so that a thread never logs into the capture of another thread. */
typedef struct flecs_log_state_t {
    ecs_os_api_log_t log;         /* Active capture/collect hook */
    int32_t log_level;            /* Log level of thread while log is set */
    ecs_strbuf_t *last_err;
    bool append_errors;
    bool try_;
    bool uncaptured_active;
    int32_t last_err_line;
    int32_t last_err_column;
    int32_t parser_err_line;
    int32_t parser_err_column;
    ecs_os_api_log_t prev_log;
    int32_t prev_level;
    int32_t capture_depth;
    flecs_log_capture_frame_t *capture_frames;
    flecs_log_collect_frame_t *collect_frames;
} flecs_log_state_t;

static ecs_os_tls_key_t flecs_log_tls_key;
static bool flecs_log_tls_valid = false;

/* Used when the OS API has no thread-local storage */
static flecs_log_state_t *flecs_log_shared_state = NULL;

void flecs_log_init_tls(void) {
    if (!flecs_log_tls_valid && ecs_os_api.tls_new_ && 
        ecs_os_api.tls_get_ && ecs_os_api.tls_set_)
    {
        flecs_log_tls_key = ecs_os_tls_new();
        flecs_log_tls_valid = true;
    }
}

static flecs_log_state_t* flecs_log_state(void) {
    if (flecs_log_tls_valid) {
        return ecs_os_tls_get(flecs_log_tls_key);
    }
    return flecs_log_shared_state;
}

static void flecs_log_set_state(
    flecs_log_state_t *state)
{
    if (flecs_log_tls_valid) {
        ecs_os_tls_set(flecs_log_tls_key, state);
    } else {
        flecs_log_shared_state = state;
    }
}

static flecs_log_state_t* flecs_log_state_ensure(void) {
    flecs_log_state_t *state = flecs_log_state();
    if (!state) {
        state = ecs_os_calloc_t(flecs_log_state_t);
        flecs_log_set_state(state);
    }
    return state;
}

static void flecs_log_state_release(
    flecs_log_state_t *state)
{
    if (!state->log) {
        flecs_log_set_state(NULL);
        ecs_os_free(state);
    }
}

static int32_t* flecs_log_level_ptr(void) {
    flecs_log_state_t *state = flecs_log_state();
    if (state && state->log) {
        return &state->log_level;
    }
    return &ecs_os_api.log_level_;
}

/* Forward to hook that was active before a capture, NULL is the OS API hook */
static bool flecs_log_forward(
    ecs_os_api_log_t log,
    int32_t level, 
    const char *file,
    int32_t line, 
    const char *msg)
{
    if (!log) {
        log = ecs_os_api.log_;
    }
    if (!log) {
        return false;
    }
    log(level, file, line, msg);
    return true;
}

void flecs_log_dispatch(
    int32_t level, 
    const char *file,
    int32_t line, 
    const char *msg)
{
    flecs_log_state_t *state = flecs_log_state();
    flecs_log_forward(state ? state->log : NULL, level, file, line, msg);
}

static void flecs_log_capture_log(
    int32_t level, 
    const char *file,
    int32_t line, 
    const char *msg)
{
    flecs_log_state_t *state = flecs_log_state();

    if (level <= -4) {
        /* Make sure to always log fatal errors */
        if (flecs_log_forward(state->prev_log, level, file, line, msg)) {
            return;
        } else {
            fprintf(stderr, "%s:%d: %s", file, line, msg);
        }
    }

#ifdef FLECS_DEBUG
    /* In debug mode, log unexpected errors to the console */
    if (level < 0 && !state->try_) {
        flecs_log_forward(state->prev_log, level, file, line, msg);
    }
#endif

    if (level <= -3 && (!state->last_err || state->append_errors)) {
        if (!state->last_err) {
            state->last_err = ecs_os_calloc_t(ecs_strbuf_t);
        } else {
            ecs_strbuf_appendch(state->last_err, '\n');
        }

        ecs_strbuf_appendstr(state->last_err, msg);
    }

    if (!state->last_err_line && level <= -3) {
        state->last_err_line = state->parser_err_line;
        state->last_err_column = state->parser_err_column;
    }
}

static char* flecs_log_get_captured_log(
    flecs_log_state_t *state,
    int32_t *line,
    int32_t *column)
{
    if (line) {
        *line = state->last_err_line;
    }

    if (column) {
        *column = state->last_err_column;
    }

    if (!state->last_err) {
        return NULL;
    }

    char *result = ecs_strbuf_get(state->last_err);
    ecs_os_free(state->last_err);
    state->last_err = NULL;
    return result;
}

bool flecs_log_capture_set_append(bool append) {
    flecs_log_state_t *state = flecs_log_state();
    if (!state) {
        return false;
    }

    bool prev = state->append_errors;
    state->append_errors = append;
    return prev;
}

void ecs_log_start_capture(bool try) {
    flecs_log_state_t *state = flecs_log_state_ensure();
    if (state->capture_depth ++) {
        return;
    }

    state->last_err_line = 0;
    state->last_err_column = 0;
    state->parser_err_line = 0;
    state->parser_err_column = 0;
    state->try_ = try;
    state->prev_level = *flecs_log_level_ptr();
    state->prev_log = state->log;
    state->log = flecs_log_capture_log;
    state->log_level = -1; /* Ignore debug tracing, log warnings/errors */
}

static char* flecs_log_stop_capture(
    int32_t *line,
    int32_t *column)
{
    flecs_log_state_t *state = flecs_log_state();
    ecs_assert(state && state->capture_depth > 0, ECS_INVALID_OPERATION,
        "log capture not active");
    if (-- state->capture_depth) {
        return NULL;
    }

    state->log = state->prev_log;
    state->log_level = state->prev_level;
    char *result = flecs_log_get_captured_log(state, line, column);
    flecs_log_state_release(state);
    return result;
}

char* ecs_log_stop_capture(void) {
    return flecs_log_stop_capture(NULL, NULL);
}

static void flecs_log_collect_log(
    int32_t level,
    const char *file,
    int32_t line,
    const char *msg)
{
    flecs_log_state_t *state = flecs_log_state();
    flecs_log_collect_frame_t *frame = state->collect_frames;
    flecs_log_collect_frame_t *outer = frame;
    while (outer->prev && outer->prev_log == flecs_log_collect_log) {
        outer = outer->prev;
    }

    if (level <= -4) {
        flecs_log_forward(outer->prev_log, level, file, line, msg);
    }

    if (level <= -3) {
        if (state->capture_depth > frame->capture_depth &&
            !state->uncaptured_active)
        {
            return;
        }

        ecs_vec_append_t(NULL, frame->errors, char*)[0] = ecs_os_strdup(msg);
        return;
    }

    if (level <= outer->prev_level) {
        flecs_log_forward(outer->prev_log, level, file, line, msg);
    }
}

void ecs_log_start_collect_errors(
    ecs_vec_t *errors)
{
    ecs_assert(errors != NULL, ECS_INVALID_PARAMETER, NULL);
    flecs_log_state_t *state = flecs_log_state_ensure();
    flecs_log_collect_frame_t *frame =
        ecs_os_calloc_t(flecs_log_collect_frame_t);
    frame->errors = errors;
    frame->prev_log = state->log;
    frame->prev_level = *flecs_log_level_ptr();
    frame->capture_depth = state->capture_depth;
    frame->prev = state->collect_frames;
    state->collect_frames = frame;

    state->log = flecs_log_collect_log;
    state->log_level = frame->prev_level < -1 ? -1 : frame->prev_level;
}

void ecs_log_stop_collect_errors(void) {
    flecs_log_state_t *state = flecs_log_state();
    flecs_log_collect_frame_t *frame = state ? state->collect_frames : NULL;
    ecs_assert(frame != NULL, ECS_INVALID_OPERATION,
        "error collection not active");
    ecs_assert(frame->capture_depth == state->capture_depth,
        ECS_INVALID_OPERATION, "mismatching log capture calls");
    state->log = frame->prev_log;
    state->log_level = frame->prev_level;
    state->collect_frames = frame->prev;
    ecs_os_free(frame);
    flecs_log_state_release(state);
}

void flecs_log_capture_push(bool try) {
    ecs_log_start_capture(try);
    flecs_log_state_t *state = flecs_log_state();
    if (state->capture_depth == 1) {
        return;
    }

    flecs_log_capture_frame_t *frame =
        ecs_os_malloc_t(flecs_log_capture_frame_t);
    frame->last_err = state->last_err;
    frame->append_errors = state->append_errors;
    state->append_errors = false;
    frame->last_err_line = state->last_err_line;
    frame->last_err_column = state->last_err_column;
    frame->parser_err_line = state->parser_err_line;
    frame->parser_err_column = state->parser_err_column;
    frame->depth = state->capture_depth;
    frame->prev = state->capture_frames;
    state->capture_frames = frame;

    state->last_err = NULL;
    state->last_err_line = 0;
    state->last_err_column = 0;
    state->parser_err_line = 0;
    state->parser_err_column = 0;
}

char* flecs_log_capture_pop(
    int32_t *line,
    int32_t *column)
{
    flecs_log_state_t *state = flecs_log_state();
    flecs_log_capture_frame_t *frame = state ? state->capture_frames : NULL;
    if (!frame || frame->depth != state->capture_depth) {
        return flecs_log_stop_capture(line, column);
    }

    char *result = flecs_log_get_captured_log(state, line, column);
    state->last_err = frame->last_err;
    state->append_errors = frame->append_errors;
    state->last_err_line = frame->last_err_line;
    state->last_err_column = frame->last_err_column;
    state->parser_err_line = frame->parser_err_line;
    state->parser_err_column = frame->parser_err_column;
    state->capture_frames = frame->prev;
    ecs_os_free(frame);
    state->capture_depth --;
    return result;
}

void flecs_log_uncaptured(
    int32_t level,
    const char *fmt,
    ...)
{
    va_list args;
    va_start(args, fmt);
    flecs_log_state_t *state = flecs_log_state();
    if (!state || !state->capture_depth) {
        if (level <= *flecs_log_level_ptr()) {
            ecs_printv_(level, NULL, 0, fmt, args);
        }
    } else if (level <= state->prev_level) {
        bool prev_active = state->uncaptured_active;
        state->uncaptured_active = true;
        char *msg = flecs_vasprintf(fmt, args);
        flecs_log_forward(state->prev_log, level, NULL, 0, msg);
        ecs_os_free(msg);
        state->uncaptured_active = prev_active;
    }
    va_end(args);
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
    int32_t len;

    for (ptr = msg; (ch = *ptr); ptr += len) {
        len = 1;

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
            len = 0;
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
                len = 1;
                overrideColor = false;
            }

            if (!len) {
                ptr += 2;
                while ((ch = *ptr ++) != ']') { }
            }

            if (!autoColor) {
                overrideColor = true;
            }
        }

        if (ch == '\n' && (isNum || isStr || isVar || overrideColor)) {
            if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
            overrideColor = false;
            isNum = false;
            isStr = false;
            isVar = false;
        }

        if (len) {
            while (isalpha(ch) && (isalpha(ptr[len]) ||
                (ptr[len] == ' ' && !isNum && !isVar)))
            {
                len ++;
            }
            ecs_strbuf_appendstrn(buf, ptr, len);
        }

        if (!overrideColor && ((ch == '\'') || (ch == '"')) && !isStr) {
            if (enable_colors) ecs_strbuf_appendlit(buf, ECS_NORMAL);
        }

        prev = ptr[len - 1];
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
    flecs_log_state_t *state = flecs_log_state();
    ecs_os_api_log_t log = state ? state->log : NULL;
    char *msg_nocolor = flecs_vasprintf(fmt, args);
    flecs_colorize_buf(msg_nocolor, 
        !log && (ecs_os_api.flags_ & EcsOsApiLogWithColors), &msg_buf);
    ecs_os_free(msg_nocolor);

    char *msg = ecs_strbuf_get(&msg_buf);
    flecs_log_forward(log, level, file, line, msg ? msg : "");
    ecs_os_free(msg);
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
    if (level > *flecs_log_level_ptr()) {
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
    if (level > *flecs_log_level_ptr()) {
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
    if (level <= *flecs_log_level_ptr()) {
        if (ecs_os_has_threading()) {
            ecs_os_ainc(&ecs_os_api.log_indent_);
        } else {
            ecs_os_api.log_indent_ ++;
        }
    }
}

void ecs_log_pop_(
    int32_t level)
{
    if (level <= *flecs_log_level_ptr()) {
        if (ecs_os_has_threading()) {
            if (ecs_os_adec(&ecs_os_api.log_indent_) < 0) {
                ecs_os_ainc(&ecs_os_api.log_indent_);
            }
        } else if (ecs_os_api.log_indent_ > 0) {
            ecs_os_api.log_indent_ --;
        }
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

    if (*flecs_log_level_ptr() >= -2) {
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

        flecs_log_state_t *state = flecs_log_state();
        if (!is_warning && state) {
            bool has_pos = expr && column != -1;
            state->parser_err_line = has_pos ? line : 0;
            state->parser_err_column = has_pos ? column - line_start + 1 : 0;
        }

        ecs_strbuf_vappend(&msg_buf, fmt, args);

        if (expr) {
            ecs_strbuf_appendch(&msg_buf, '\n');

            /* Find start of line by taking column and looking for the
             * last occurring newline */
            if (column != -1) {
                const char *ptr = &expr[column];
                while (ptr > expr && ptr[-1] != '\n') {
                    ptr --;
                }

                column -= (int32_t)(ptr - expr);
                expr = ptr;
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
    if (*flecs_log_level_ptr() >= -2) {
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
    if (*flecs_log_level_ptr() >= -2) {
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

    return level <= *flecs_log_level_ptr();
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
    if (ecs_os_api.log_) {
        char *msg = NULL;
        if (fmt) {
            va_list args;
            va_start(args, fmt);
            msg = flecs_vasprintf(fmt, args);
            va_end(args);
        }
        ecs_os_api.log_(-4, file, line, msg ? msg : "");
        ecs_os_free(msg);
    }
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

char* flecs_log_capture_pop(
    int32_t *line,
    int32_t *column)
{
    if (line) {
        *line = 0;
    }

    if (column) {
        *column = 0;
    }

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

void flecs_log_init_tls(void) { }

void flecs_log_dispatch(
    int32_t level, 
    const char *file,
    int32_t line, 
    const char *msg)
{
    if (ecs_os_api.log_) {
        ecs_os_api.log_(level, file, line, msg);
    }
}

static int32_t* flecs_log_level_ptr(void) {
    return &ecs_os_api.log_level_;
}

#endif

int ecs_log_get_level(void) {
    return *flecs_log_level_ptr();
}

int ecs_log_set_level(
    int level)
{
    int32_t *ptr = flecs_log_level_ptr();
    int prev = *ptr;
    *ptr = level;
    return prev;
}

bool ecs_log_enable_colors(
    bool enabled)
{
    bool prev = ecs_os_api.flags_ & EcsOsApiLogWithColors;
    ECS_BIT_COND(ecs_os_api.flags_, EcsOsApiLogWithColors, enabled);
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
