/**
 * @file addons/script/modules/input.c
 * @brief Mouse, keyboard, focus and activate events for flecs script.
 */

#include "flecs.h"

#ifdef FLECS_SCRIPT_INPUT
#include "../script.h"

ECS_COMPONENT_DECLARE(EcsScriptMouseEvent);
ECS_COMPONENT_DECLARE(EcsScriptKeyboardEvent);
ECS_COMPONENT_DECLARE(EcsScriptFocusEvent);
ECS_COMPONENT_DECLARE(EcsScriptActivateEvent);

#define FLECS_SCRIPT_INPUT_PROGRESS_MAX (16)

typedef enum {
    FlecsScriptInputPress,
    FlecsScriptInputDrag,
    FlecsScriptInputRelease,
    FlecsScriptInputClick,
    FlecsScriptInputMove,
    FlecsScriptInputEnter,
    FlecsScriptInputLeave,
    FlecsScriptInputKeyDown,
    FlecsScriptInputKeyUp,
    FlecsScriptInputFocus,
    FlecsScriptInputBlur,
    FlecsScriptInputActivate,
    FlecsScriptInputKindCount
} flecs_script_input_kind_t;

static const char *flecs_script_input_names[] = {
    "press", "drag", "release", "click", "move", "enter", "leave",
    "key_down", "key_up", "focus", "blur", "activate"
};

typedef struct {
    ecs_script_future_t *future;
    ecs_entity_t target;
} flecs_script_input_waiter_t;

/* Singleton with the pending listeners and the state of the last event */
typedef struct EcsScriptInputState {
    ecs_vec_t waiters[FlecsScriptInputKindCount];
    EcsScriptMouseEvent last;   /* Last event, with the deltas it was given */
    ecs_entity_t click_target;
    double click_time;
    float click_x, click_y;
    uint32_t click_mask;
    int32_t clicks;
    uint32_t pressed_mask;      /* Buttons pressed by the last event */
    uint32_t released_mask;     /* Buttons released by the last event */
    ecs_entity_t pressed;       /* Entity that received the last press */
    ecs_entity_t focus;         /* Receives keyboard events */
    ecs_entity_t hover;         /* Target of the last event */
    ecs_entity_t prev_hover;    /* Target of the event before that */
    ecs_entity_t space;
    ecs_script_event_hooks_t hooks;
    uint64_t last_id;
    uint64_t current;
    int32_t resolved;
    int32_t resolved_total;
    bool stopped;
} EcsScriptInputState;

static ECS_COMPONENT_DECLARE(EcsScriptInputState);

static ECS_CTOR(EcsScriptKeyboardEvent, ptr, {
    ecs_os_zeromem(ptr);
})

static ECS_DTOR(EcsScriptKeyboardEvent, ptr, {
    ecs_os_free(ptr->key);
})

static ECS_COPY(EcsScriptKeyboardEvent, dst, src, {
    ecs_os_free(dst->key);
    *dst = *src;
    dst->key = ecs_os_strdup(src->key);
})

static ECS_MOVE(EcsScriptKeyboardEvent, dst, src, {
    ecs_os_free(dst->key);
    *dst = *src;
    src->key = NULL;
})

static ECS_CTOR(EcsScriptInputState, state, {
    ecs_os_zeromem(state);
    for (int32_t k = 0; k < FlecsScriptInputKindCount; k ++) {
        ecs_vec_init_t(NULL, &state->waiters[k], flecs_script_input_waiter_t, 0);
    }
})

static ECS_DTOR(EcsScriptInputState, state, {
    for (int32_t k = 0; k < FlecsScriptInputKindCount; k ++) {
        flecs_script_input_waiter_t *waiters = ecs_vec_first(&state->waiters[k]);
        for (int32_t w = 0; w < ecs_vec_count(&state->waiters[k]); w ++) {
            ecs_script_future_release(waiters[w].future);
        }

        ecs_vec_fini_t(NULL, &state->waiters[k], flecs_script_input_waiter_t);
    }
})

static EcsScriptInputState* flecs_script_input_state(
    ecs_world_t *world)
{
    if (!ecs_id(EcsScriptInputState) || ecs_is_fini(world)) {
        return NULL;
    }

    EcsScriptInputState *state = ecs_singleton_get_mut(
        world, EcsScriptInputState);
    return state ? state : ecs_singleton_ensure(world, EcsScriptInputState);
}

static void flecs_script_input_wait(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    flecs_script_input_kind_t kind =
        (flecs_script_input_kind_t)(uintptr_t)ctx->ctx;
    (void)argc;
    ecs_entity_t target = *(ecs_entity_t*)argv[0].ptr;
    EcsScriptInputState *state = flecs_script_input_state(ctx->world);
    if (!target || !state) {
        char msg[64];
        ecs_os_snprintf(msg, sizeof(msg), "on.%s expects an entity",
            flecs_script_input_names[kind]);
        ecs_script_future_reject(future, msg);
        ecs_script_future_release(future);
        return;
    }

    ecs_vec_append_t(NULL, &state->waiters[kind], flecs_script_input_waiter_t)[0] =
        (flecs_script_input_waiter_t){ future, target };
}

static void flecs_script_input_cancel(
    const ecs_function_ctx_t *ctx,
    ecs_script_future_t *future)
{
    EcsScriptInputState *state = flecs_script_input_state(ctx->world);
    if (!state) {
        return;
    }

    ecs_vec_t *vec = &state->waiters[(uintptr_t)ctx->ctx];
    flecs_script_input_waiter_t *waiters = ecs_vec_first(vec);
    for (int32_t i = 0; i < ecs_vec_count(vec); i ++) {
        if (waiters[i].future == future) {
            ecs_script_future_release(future);
            ecs_vec_remove_ordered_t(vec, flecs_script_input_waiter_t, i);
            return;
        }
    }
}

/* Resolve the listeners for an event kind on a single entity */
static int32_t flecs_script_input_deliver_one(
    EcsScriptInputState *state,
    flecs_script_input_kind_t kind,
    ecs_entity_t target,
    ecs_entity_t type,
    void *value)
{
    int32_t resolved = 0;
    ecs_vec_t *waiters = &state->waiters[kind];
    for (int32_t i = 0; i < ecs_vec_count(waiters); ) {
        flecs_script_input_waiter_t *w = ecs_vec_get_t(
            waiters, flecs_script_input_waiter_t, i);
        if (w->target != target) {
            i ++;
            continue;
        }

        ecs_script_future_t *future = w->future;
        ecs_vec_remove_ordered_t(waiters, flecs_script_input_waiter_t, i);
        ecs_script_future_resolve(future,
            &(ecs_value_t){ .type = type, .ptr = value });
        ecs_script_future_release(future);
        resolved ++;
    }

    state->resolved += resolved;
    state->resolved_total += resolved;
    return resolved;
}

static EcsScriptInputState* flecs_script_input_progress(
    ecs_world_t *world)
{
    EcsScriptInputState *state = flecs_script_input_state(world);
    if (flecs_script_runtime_get(world)->async_progressing) {
        return state;
    }

    for (int32_t i = 0; state && state->resolved &&
        i < FLECS_SCRIPT_INPUT_PROGRESS_MAX; i ++)
    {
        state->resolved = 0;
        ecs_script_tasks_progress(world);
        state = flecs_script_input_state(world);
    }

    return state;
}

static EcsScriptInputState* flecs_script_input_bubble(
    ecs_world_t *world,
    flecs_script_input_kind_t kind,
    ecs_entity_t target,
    ecs_entity_t type,
    void *value,
    uint64_t id,
    EcsScriptActivateEvent *activate,
    bool *stopped_out)
{
    EcsScriptInputState *state = flecs_script_input_state(world);
    uint64_t current = state->current;
    bool stopped = state->stopped;
    state->current = id;
    state->stopped = false;

    ecs_entity_t cur = target;
    while (cur && ecs_is_alive(world, cur) && !state->stopped) {
        ecs_entity_t parent = ecs_get_target(world, cur, EcsChildOf, 0);
        int32_t resolved = flecs_script_input_deliver_one(
            state, kind, cur, type, value);
        if (activate) {
            resolved += flecs_script_input_deliver_one(state,
                FlecsScriptInputActivate, cur,
                ecs_id(EcsScriptActivateEvent), activate);
        }

        if (resolved) {
            state = flecs_script_input_progress(world);
        }

        cur = parent;
    }

    if (stopped_out) {
        *stopped_out = state->stopped;
    }

    state->current = current;
    state->stopped = stopped;
    return state;
}

static ecs_entity_t flecs_script_input_get_focus(
    ecs_world_t *world,
    EcsScriptInputState *state)
{
    if (state->focus && !ecs_is_alive(world, state->focus)) {
        state->focus = 0;
    }

    return state->focus;
}

static ecs_entity_t flecs_script_input_set_focus(
    ecs_world_t *world,
    ecs_entity_t entity,
    ecs_script_focus_source_t source)
{
    EcsScriptInputState *state = flecs_script_input_state(world);
    ecs_entity_t from = flecs_script_input_get_focus(world, state);
    if (entity == from) {
        return from;
    }

    if (state->hooks.to_focus) {
        entity = state->hooks.to_focus(
            world, entity, from, source, state->hooks.ctx);
        state = flecs_script_input_state(world);
        from = flecs_script_input_get_focus(world, state);
        if (entity == from) {
            return from;
        }
    }

    state->focus = entity;

    ecs_entity_t type = ecs_id(EcsScriptFocusEvent);
    if (from) {
        EcsScriptFocusEvent blur = {
            .target = from, .related = entity, .id = ++ state->last_id };
        state = flecs_script_input_bubble(world, FlecsScriptInputBlur,
            from, type, &blur, blur.id, NULL, NULL);
    }

    if (entity) {
        EcsScriptFocusEvent focus = {
            .target = entity, .related = from, .id = ++ state->last_id };
        flecs_script_input_bubble(world, FlecsScriptInputFocus,
            entity, type, &focus, focus.id, NULL, NULL);
    }

    return entity;
}

static bool flecs_script_input_is_ancestor_or_self(
    ecs_world_t *world,
    ecs_entity_t e,
    ecs_entity_t target)
{
    while (target && target != e && ecs_is_alive(world, target)) {
        target = ecs_get_target(world, target, EcsChildOf, 0);
    }

    return target == e;
}

static void flecs_script_input_to_local(
    ecs_world_t *world,
    const EcsScriptInputState *state,
    ecs_entity_t entity,
    EcsScriptMouseEvent *e)
{
    e->local_x = e->screen_x;
    e->local_y = e->screen_y;
    if (state->hooks.to_local) {
        state->hooks.to_local(world, entity, e->screen_x, e->screen_y,
            &e->local_x, &e->local_y, state->hooks.ctx);
    }
}

void flecs_script_input_to_screen(
    ecs_world_t *world,
    ecs_entity_t entity,
    float local_x,
    float local_y,
    float *screen_x,
    float *screen_y)
{
    *screen_x = local_x;
    *screen_y = local_y;

    EcsScriptInputState *state = flecs_script_input_state(world);
    if (state && state->hooks.to_screen) {
        state->hooks.to_screen(world, entity, local_x, local_y,
            screen_x, screen_y, state->hooks.ctx);
    }
}

static ecs_script_event_result_t flecs_script_input_result(
    ecs_world_t *world,
    int32_t prev_resolved,
    bool stopped)
{
    EcsScriptInputState *state = flecs_script_input_state(world);
    ecs_script_event_result_t result = {
        .resolved = state->resolved_total,
        .stopped = stopped
    };

    state->resolved_total += prev_resolved;
    return result;
}

ecs_script_event_result_t ecs_script_mouse_event(
    ecs_world_t *world,
    const EcsScriptMouseEvent *evt)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(evt != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    EcsScriptInputState *state = flecs_script_input_state(world);
    ecs_check(state != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");

    int32_t prev_resolved = state->resolved_total;
    state->resolved_total = 0;

    EcsScriptMouseEvent e = *evt;
    e.id = ++ state->last_id;
    ecs_entity_t type = ecs_id(EcsScriptMouseEvent);

    if (ECS_EQZERO(e.delta_x) && ECS_EQZERO(e.delta_y)) {
        e.delta_x = e.local_x - state->last.local_x;
        e.delta_y = e.local_y - state->last.local_y;
    }

    state->pressed_mask = e.buttons & ~state->last.buttons;
    state->released_mask = state->last.buttons & ~e.buttons;
    state->prev_hover = state->hover;
    state->hover = e.target;
    if (!state->last.buttons) {
        state->pressed = 0;
    }

    e.clicks = 0;
    if (state->pressed_mask) {
        state->pressed = e.target;
        double now = ecs_get_world_info(world)->world_time_total;
        float dx = e.screen_x - state->click_x;
        float dy = e.screen_y - state->click_y;
        if (e.target != state->click_target ||
            state->pressed_mask != state->click_mask ||
            now - state->click_time > 0.5 || dx * dx + dy * dy > 16 ||
            state->clicks == INT32_MAX)
        {
            state->clicks = 0;
        }

        state->click_time = now;
        state->click_x = e.screen_x;
        state->click_y = e.screen_y;
        state->click_target = e.target;
        state->click_mask = state->pressed_mask;
        e.clicks = ++ state->clicks;
    } else if (state->released_mask & state->click_mask) {
        e.clicks = state->clicks;
    }

    state->last = e;

    EcsScriptMouseEvent leave = e;
    leave.id = 0;
    ecs_entity_t prev = state->prev_hover;
    for (; prev && ecs_is_alive(world, prev) &&
        !flecs_script_input_is_ancestor_or_self(world, prev, e.target);
        prev = ecs_get_target(world, prev, EcsChildOf, 0))
    {
        flecs_script_input_deliver_one(
            state, FlecsScriptInputLeave, prev, type, &leave);
    }

    if (state->pressed_mask) {
        flecs_script_input_set_focus(world, e.target, EcsScriptFocusPress);
        state = flecs_script_input_state(world);
    }

    uint32_t pressed_mask = state->pressed_mask;
    uint32_t released_mask = state->released_mask;
    ecs_entity_t pressed = state->pressed;
    ecs_entity_t prev_hover = state->prev_hover;
    bool click = released_mask && e.target == pressed;
    uint64_t current = state->current;
    bool stopped = state->stopped;
    state->current = e.id;
    state->stopped = false;

    bool entered = true;
    int32_t resolved = 0;
    ecs_entity_t cur = e.target;
    while (cur && ecs_is_alive(world, cur)) {
        entered = (entered || resolved) &&
            !flecs_script_input_is_ancestor_or_self(world, cur, prev_hover);
        if (state->stopped && !entered) {
            break;
        }

        ecs_entity_t parent = ecs_get_target(world, cur, EcsChildOf, 0);
        EcsScriptMouseEvent level = e;
        if (cur != e.target) {
            flecs_script_input_to_local(world, state, cur, &level);
        }

        EcsScriptMouseEvent enter = level;
        enter.id = 0;

        bool bubble = !state->stopped;
        bool captured = flecs_script_input_is_ancestor_or_self(
            world, cur, pressed);
        bool released = released_mask && captured;
        bool deliver[] = {
            [FlecsScriptInputPress] = bubble && pressed_mask != 0,
            [FlecsScriptInputDrag] = bubble && (pressed_mask ||
                (e.buttons && !released_mask && captured)),
            [FlecsScriptInputRelease] = bubble && released,
            [FlecsScriptInputClick] = bubble && released && click,
            [FlecsScriptInputMove] = bubble && !e.buttons && !released_mask,
            [FlecsScriptInputEnter] = entered
        };

        for (int32_t k = FlecsScriptInputPress; k <= FlecsScriptInputEnter; k ++) {
            if (deliver[k]) {
                flecs_script_input_deliver_one(
                    state, (flecs_script_input_kind_t)k, cur, type,
                    k == FlecsScriptInputEnter ? &enter : &level);
            }
        }

        if (bubble && released && click) {
            EcsScriptActivateEvent activate = {
                .target = e.target,
                .local_x = level.local_x, .local_y = level.local_y,
                .ctrl = e.ctrl, .shift = e.shift, .alt = e.alt, .meta = e.meta,
                .id = e.id
            };
            flecs_script_input_deliver_one(state, FlecsScriptInputActivate,
                cur, ecs_id(EcsScriptActivateEvent), &activate);
        }

        resolved = state->resolved;
        state = flecs_script_input_progress(world);
        cur = parent;
    }

    state = flecs_script_input_progress(world);
    bool result_stopped = state->stopped;
    state->current = current;
    state->stopped = stopped;
    return flecs_script_input_result(world, prev_resolved, result_stopped);
error:
    return (ecs_script_event_result_t){0};
}

ecs_script_event_result_t ecs_script_keyboard_event(
    ecs_world_t *world,
    const EcsScriptKeyboardEvent *evt)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(evt != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    EcsScriptInputState *state = flecs_script_input_state(world);
    ecs_check(state != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");

    int32_t prev_resolved = state->resolved_total;
    state->resolved_total = 0;

    EcsScriptKeyboardEvent e = *evt;
    e.id = ++ state->last_id;
    flecs_script_input_kind_t kind = e.down
        ? FlecsScriptInputKeyDown : FlecsScriptInputKeyUp;
    ecs_entity_t focus = flecs_script_input_get_focus(world, state);

    bool activate = false;
    if (e.key && (!ecs_os_strcmp(e.key, " ") ||
        !ecs_os_strcmp(e.key, "Space")))
    {
        if (!e.down) {
            activate = state->space == focus;
            state->space = 0;
        } else if (!e.repeat) {
            state->space = focus;
        }
    } else if (e.key && !ecs_os_strcmp(e.key, "Enter")) {
        activate = e.down && !e.repeat;
    }

    EcsScriptActivateEvent act = {
        .target = focus, .keyboard = true,
        .ctrl = e.ctrl, .shift = e.shift, .alt = e.alt, .meta = e.meta,
        .id = e.id
    };

    bool result_stopped = false;
    flecs_script_input_bubble(world, kind, focus,
        ecs_id(EcsScriptKeyboardEvent), &e, e.id,
        activate && focus ? &act : NULL, &result_stopped);
    return flecs_script_input_result(world, prev_resolved, result_stopped);
error:
    return (ecs_script_event_result_t){0};
}

void ecs_script_set_event_hooks(
    ecs_world_t *world,
    const ecs_script_event_hooks_t *hooks)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    EcsScriptInputState *state = flecs_script_input_state(world);
    ecs_check(state != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");
    if (hooks) {
        state->hooks = *hooks;
    } else {
        ecs_os_zeromem(&state->hooks);
    }
error:
    return;
}

ecs_entity_t ecs_script_set_focus(
    ecs_world_t *world,
    ecs_entity_t entity)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ECS_CONST_CAST(ecs_world_t*, ecs_get_world(world));
    ecs_check(!entity || ecs_is_alive(world, entity),
        ECS_INVALID_PARAMETER, "cannot focus an entity that is not alive");
    ecs_check(flecs_script_input_state(world) != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");
    entity = flecs_script_input_set_focus(world, entity, EcsScriptFocusSet);
    flecs_script_input_progress(world);
    return entity;
error:
    return 0;
}

ecs_entity_t ecs_script_get_focus(
    const ecs_world_t *world)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ecs_get_world(world);
    const EcsScriptInputState *state = flecs_script_input_state(
        ECS_CONST_CAST(ecs_world_t*, world));
    ecs_check(state != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");
    if (state->focus && ecs_is_alive(world, state->focus)) {
        return state->focus;
    }
error:
    return 0;
}

bool ecs_script_get_mouse_state(
    const ecs_world_t *world,
    EcsScriptMouseEvent *last_out,
    ecs_entity_t *pressed_out)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ecs_get_world(world);
    const EcsScriptInputState *state = flecs_script_input_state(
        ECS_CONST_CAST(ecs_world_t*, world));
    ecs_check(state != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");

    if (last_out) {
        *last_out = state->last;
    }

    if (pressed_out) {
        ecs_entity_t pressed = state->last.buttons ? state->pressed : 0;
        if (pressed && !ecs_is_alive(world, pressed)) {
            pressed = 0;
        }
        *pressed_out = pressed;
    }

    return state->last.id != 0;
error:
    return false;
}

int32_t ecs_script_event_listeners(
    const ecs_world_t *world,
    ecs_entity_t entity,
    const char **kinds_out,
    int32_t count)
{
    ecs_check(world != NULL, ECS_INVALID_PARAMETER, NULL);
    ecs_check(!count || kinds_out != NULL, ECS_INVALID_PARAMETER, NULL);
    world = ecs_get_world(world);
    const EcsScriptInputState *state = flecs_script_input_state(
        ECS_CONST_CAST(ecs_world_t*, world));
    ecs_check(state != NULL, ECS_INVALID_OPERATION,
        "script input module is not imported");

    int32_t i, w, result = 0;
    for (i = 0; i < FlecsScriptInputKindCount; i ++) {
        const flecs_script_input_waiter_t *waiters =
            ecs_vec_first(&state->waiters[i]);
        for (w = 0; w < ecs_vec_count(&state->waiters[i]); w ++) {
            if (waiters[w].target == entity) {
                if (result < count) {
                    kinds_out[result] = flecs_script_input_names[i];
                }
                result ++;
                break;
            }
        }
    }

    return result;
error:
    return 0;
}

static void flecs_script_input_focus_call(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)argc;
    ecs_world_t *world = ECS_CONST_CAST(ecs_world_t*,
        ecs_get_world(ctx->world));
    ecs_entity_t entity = *(ecs_entity_t*)argv[0].ptr;
    if ((entity && !ecs_is_alive(world, entity)) ||
        !flecs_script_input_state(world))
    {
        ecs_script_future_reject(future, "focus expects an alive entity");
        ecs_script_future_release(future);
        return;
    }

    entity = flecs_script_input_set_focus(world, entity, EcsScriptFocusScript);
    ecs_script_future_resolve(future,
        &(ecs_value_t){ .type = ecs_id(ecs_entity_t), .ptr = &entity });
    ecs_script_future_release(future);
}

static void flecs_script_input_stop_propagation(
    const ecs_function_ctx_t *ctx,
    int32_t argc,
    const ecs_value_t *argv,
    ecs_script_future_t *future)
{
    (void)argc;
    uint64_t id = *(const uint64_t*)ECS_OFFSET(
        argv[0].ptr, (uintptr_t)ctx->ctx);
    EcsScriptInputState *state = flecs_script_input_state(ctx->world);
    bool stopped = state && id && state->current == id;
    if (stopped) {
        state->stopped = true;
    }

    ecs_script_future_resolve(future,
        &(ecs_value_t){ .type = ecs_id(ecs_bool_t), .ptr = &stopped });
    ecs_script_future_release(future);
}

void FlecsScriptInputImport(
    ecs_world_t *world)
{
    ECS_MODULE(world, FlecsScriptInput);
    ECS_IMPORT(world, FlecsScript);
    ecs_set_name_prefix(world, "EcsScript");

    ECS_COMPONENT_DEFINE(world, EcsScriptMouseEvent);
    ECS_COMPONENT_DEFINE(world, EcsScriptKeyboardEvent);
    ECS_COMPONENT_DEFINE(world, EcsScriptFocusEvent);
    ECS_COMPONENT_DEFINE(world, EcsScriptActivateEvent);
    ECS_COMPONENT_DEFINE(world, EcsScriptInputState);

    ecs_set_hooks(world, EcsScriptKeyboardEvent, {
        .ctor = ecs_ctor(EcsScriptKeyboardEvent),
        .dtor = ecs_dtor(EcsScriptKeyboardEvent),
        .copy = ecs_copy(EcsScriptKeyboardEvent),
        .move = ecs_move(EcsScriptKeyboardEvent)
    });

    ecs_set_hooks(world, EcsScriptInputState, {
        .ctor = ecs_ctor(EcsScriptInputState),
        .dtor = ecs_dtor(EcsScriptInputState),
        .flags = ECS_TYPE_HOOK_COPY_ILLEGAL | ECS_TYPE_HOOK_MOVE_ILLEGAL
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptMouseEvent),
        .members = {
            { .name = "target", .type = ecs_id(ecs_entity_t) },
            { .name = "screen_x", .type = ecs_id(ecs_f32_t) },
            { .name = "screen_y", .type = ecs_id(ecs_f32_t) },
            { .name = "local_x", .type = ecs_id(ecs_f32_t) },
            { .name = "local_y", .type = ecs_id(ecs_f32_t) },
            { .name = "delta_x", .type = ecs_id(ecs_f32_t) },
            { .name = "delta_y", .type = ecs_id(ecs_f32_t) },
            { .name = "button", .type = ecs_id(ecs_i32_t) },
            { .name = "buttons", .type = ecs_id(ecs_u32_t) },
            { .name = "ctrl", .type = ecs_id(ecs_bool_t) },
            { .name = "shift", .type = ecs_id(ecs_bool_t) },
            { .name = "alt", .type = ecs_id(ecs_bool_t) },
            { .name = "meta", .type = ecs_id(ecs_bool_t) },
            { .name = "id", .type = ecs_id(ecs_u64_t) },
            { .name = "clicks", .type = ecs_id(ecs_i32_t) }
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptKeyboardEvent),
        .members = {
            { .name = "key", .type = ecs_id(ecs_string_t) },
            { .name = "down", .type = ecs_id(ecs_bool_t) },
            { .name = "repeat", .type = ecs_id(ecs_bool_t) },
            { .name = "ctrl", .type = ecs_id(ecs_bool_t) },
            { .name = "shift", .type = ecs_id(ecs_bool_t) },
            { .name = "alt", .type = ecs_id(ecs_bool_t) },
            { .name = "meta", .type = ecs_id(ecs_bool_t) },
            { .name = "id", .type = ecs_id(ecs_u64_t) }
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptFocusEvent),
        .members = {
            { .name = "target", .type = ecs_id(ecs_entity_t) },
            { .name = "related", .type = ecs_id(ecs_entity_t) },
            { .name = "id", .type = ecs_id(ecs_u64_t) }
        }
    });

    ecs_struct(world, {
        .entity = ecs_id(EcsScriptActivateEvent),
        .members = {
            { .name = "target", .type = ecs_id(ecs_entity_t) },
            { .name = "keyboard", .type = ecs_id(ecs_bool_t) },
            { .name = "local_x", .type = ecs_id(ecs_f32_t) },
            { .name = "local_y", .type = ecs_id(ecs_f32_t) },
            { .name = "ctrl", .type = ecs_id(ecs_bool_t) },
            { .name = "shift", .type = ecs_id(ecs_bool_t) },
            { .name = "alt", .type = ecs_id(ecs_bool_t) },
            { .name = "meta", .type = ecs_id(ecs_bool_t) },
            { .name = "id", .type = ecs_id(ecs_u64_t) }
        }
    });

    ecs_entity_t script = ecs_lookup(world, "flecs.script");
    ecs_entity_t on = ecs_entity(world, { .name = "on", .parent = script });

    for (int32_t i = 0; i < FlecsScriptInputKindCount; i ++) {
        ecs_entity_t return_type = ecs_id(EcsScriptMouseEvent);
        if (i == FlecsScriptInputActivate) {
            return_type = ecs_id(EcsScriptActivateEvent);
        } else if (i >= FlecsScriptInputFocus) {
            return_type = ecs_id(EcsScriptFocusEvent);
        } else if (i >= FlecsScriptInputKeyDown) {
            return_type = ecs_id(EcsScriptKeyboardEvent);
        }

        ecs_async_function(world, {
            .name = flecs_script_input_names[i],
            .parent = on,
            .return_type = return_type,
            .params = {{ .name = "target", .type = ecs_id(ecs_entity_t) }},
            .callback = flecs_script_input_wait,
            .cancel = flecs_script_input_cancel,
            .ctx = (void*)(uintptr_t)i
        });
    }

    ecs_async_method(world, {
        .name = "stop_propagation",
        .parent = ecs_id(EcsScriptMouseEvent),
        .return_type = ecs_id(ecs_bool_t),
        .callback = flecs_script_input_stop_propagation,
        .ctx = (void*)offsetof(EcsScriptMouseEvent, id)
    });

    ecs_async_method(world, {
        .name = "stop_propagation",
        .parent = ecs_id(EcsScriptKeyboardEvent),
        .return_type = ecs_id(ecs_bool_t),
        .callback = flecs_script_input_stop_propagation,
        .ctx = (void*)offsetof(EcsScriptKeyboardEvent, id)
    });

    ecs_async_method(world, {
        .name = "stop_propagation",
        .parent = ecs_id(EcsScriptFocusEvent),
        .return_type = ecs_id(ecs_bool_t),
        .callback = flecs_script_input_stop_propagation,
        .ctx = (void*)offsetof(EcsScriptFocusEvent, id)
    });

    ecs_async_method(world, {
        .name = "stop_propagation",
        .parent = ecs_id(EcsScriptActivateEvent),
        .return_type = ecs_id(ecs_bool_t),
        .callback = flecs_script_input_stop_propagation,
        .ctx = (void*)offsetof(EcsScriptActivateEvent, id)
    });

    ecs_async_function(world, {
        .name = "focus",
        .parent = script,
        .return_type = ecs_id(ecs_entity_t),
        .params = {{ .name = "entity", .type = ecs_id(ecs_entity_t) }},
        .callback = flecs_script_input_focus_call
    });

    ecs_singleton_add(world, EcsScriptInputState);
}

#endif
