/**
 * @file validate.h
 * @brief Validation of operations against world invariants.
 */

#ifndef FLECS_VALIDATE_H
#define FLECS_VALIDATE_H

/* Validators return NULL when an operation is valid, or otherwise an error
 * message that the caller must free with ecs_os_free(). */

/* Formats an error message. Supports %s (string), %d (int) and %I (id). */
char* flecs_invalid(
    const ecs_world_t *world,
    const char *fmt,
    ...);

const char* flecs_id_invalid_reason(
    const ecs_world_t *world,
    ecs_id_t id);

/* Returns whether an entity is the flecs or flecs.core module, or a child of
 * flecs.core. */
bool flecs_entity_is_builtin(
    const ecs_world_t *world,
    ecs_entity_t entity);

char* flecs_validate_entity(
    const ecs_world_t *world,
    ecs_entity_t entity);

char* flecs_validate_args(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component,
    bool allow_wildcard);

char* flecs_validate_constraints(
    const ecs_world_t *world,
    ecs_id_t component);

char* flecs_validate_inherit(
    const ecs_world_t *world,
    ecs_id_t component);

char* flecs_validate_trait(
    const ecs_world_t *world,
    ecs_entity_t component,
    ecs_entity_t trait);

char* flecs_validate_rename(
    const ecs_world_t *world,
    ecs_entity_t entity);

char* flecs_validate_value(
    const ecs_world_t *world,
    ecs_id_t component,
    const ecs_type_info_t *ti);

char* flecs_validate_clone_value(
    const ecs_world_t *world,
    const ecs_type_info_t *ti);

char* flecs_validate_size(
    const ecs_world_t *world,
    ecs_id_t component,
    const ecs_type_info_t *ti,
    ecs_size_t size);

char* flecs_validate_ref(
    const ecs_world_t *world,
    const ecs_ref_t *ref,
    ecs_id_t component);

char* flecs_validate_hooks(
    const ecs_world_t *world,
    const ecs_type_info_t *ti,
    ecs_flags32_t illegal);

FLECS_DBG_API
char* flecs_validate_children(
    const ecs_world_t *world,
    ecs_entity_t parent,
    ecs_id_t owner);

FLECS_DBG_API
char* flecs_validate_delete(
    const ecs_world_t *world,
    ecs_entity_t entity);

char* flecs_validate_toggle(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

FLECS_DBG_API
char* flecs_validate_layout(
    const ecs_world_t *world,
    ecs_entity_t component,
    const EcsComponent *c);

char* flecs_validate_id(
    const ecs_world_t *world,
    ecs_id_t component);

FLECS_DBG_API
char* flecs_validate_add(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

FLECS_DBG_API
char* flecs_validate_remove(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

FLECS_DBG_API
char* flecs_validate_set(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component,
    const void *value);

/* Returns whether flecs_validate_set() checks the value of a component. */
FLECS_DBG_API
bool flecs_validate_set_value_checked(
    ecs_id_t component);

char* flecs_validate_get(
    const ecs_world_t *world,
    ecs_entity_t entity,
    ecs_id_t component);

char* flecs_validate_type_ops(
    const ecs_world_t *world,
    ecs_id_t component,
    ecs_flags32_t illegal);

FLECS_DBG_API
bool flecs_id_creates_cycle(
    const ecs_world_t *world,
    ecs_entity_t e,
    ecs_id_t id);

#ifdef FLECS_META
FLECS_DBG_API
char* flecs_validate_redefine(
    const ecs_world_t *world,
    ecs_entity_t type);
#endif

#if defined(FLECS_NDEBUG) && !defined(FLECS_KEEP_ASSERT)
#define flecs_check_valid_w_code(validate, code) ecs_dummy_check
#define flecs_assert_valid(validate)
#else
#define flecs_check_valid_w_code(validate, code) {\
        char *invalid = validate;\
        ecs_check(!invalid, code, "%s", flecs_errstr(invalid));\
    }
#define flecs_assert_valid(validate) {\
        char *invalid = validate;\
        ecs_assert(!invalid, ECS_INVALID_OPERATION, "%s", flecs_errstr(invalid));\
    }
#endif

#define flecs_check_valid(validate)\
    flecs_check_valid_w_code(validate, ECS_INVALID_PARAMETER)

#define flecs_assert_writable(world, op)\
    ecs_assert(!((world)->flags & EcsWorldReadonly),\
        ECS_INVALID_WHILE_READONLY, "cannot %s while world is readonly", op)

#define flecs_check_writable(world, op)\
    ecs_check(!((world)->flags & EcsWorldReadonly),\
        ECS_INVALID_WHILE_READONLY, "cannot %s while world is readonly", op)

#define flecs_hooks_illegal(ti, illegal) ((illegal) & ((ti)->hooks.flags |\
    ((ti)->hooks.cmp ? 0 : ECS_TYPE_HOOK_CMP_ILLEGAL) |\
    ((ti)->hooks.equals ? 0 : ECS_TYPE_HOOK_EQUALS_ILLEGAL)))

#define flecs_assert_hook_legal(ti, hook) flecs_assert_valid(\
    flecs_validate_hooks(NULL, ti, ECS_TYPE_HOOK_##hook##_ILLEGAL))

#endif
