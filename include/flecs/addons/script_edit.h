#ifdef FLECS_SCRIPT_EDIT
#ifndef FLECS_SCRIPT_EDIT_H
#define FLECS_SCRIPT_EDIT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Source preserving script edits */

/** Source location of a script statement.
 * Returned by ecs_script_entity_source(). The offset and length are byte
 * offsets into ecs_script_t::code.
 */
typedef struct ecs_script_source_t {
    int32_t offset;     /**< Offset of the first character of the statement. */
    int32_t length;     /**< Number of bytes occupied by the statement. */
    int32_t line;       /**< Line of the first character (1 based). */
    int32_t column;     /**< Column of the first character (1 based). */
    bool has_scope;     /**< Whether the statement is followed by a { } scope. */

    /** Set when the statement is inside the body of a `template` statement.
     * When set, this is the template entity that the body belongs to, and the
     * statement is shared by every instance of that template: editing it
     * changes all instances. Zero for regular entity statements. */
    ecs_entity_t template_;
} ecs_script_source_t;

/** Find the statement that declares an entity.
 * This operation returns the source location of the entity statement that
 * declared an entity. The script must have been evaluated at least once, as
 * the mapping from entity to statement is established during evaluation.
 *
 * Entities that were created by instantiating a `template` declared by this
 * script are resolved to the statement in the template body that created them.
 * Because a template body statement is shared by all instances of the template,
 * the same statement is returned for every instance, and
 * ecs_script_source_t::template_ is set to the template entity. The template
 * must be declared by this script; when a script instantiates a template that
 * is declared by another script (for example a template from an included file),
 * the body entities are reported by the script that declares the template, not
 * by the script that instantiates it.
 *
 * The operation returns false when the entity was not created by an entity
 * statement of this script. This is the case for:
 *
 * - entities that were not created by a script
 * - entities created by a different script (an `include` statement evaluates
 *   the included file as a separate script object, so entities created by an
 *   included file are never reported by the including script)
 * - entities created inside a `for` loop or a function body, also when the
 *   `for` loop is part of a template body
 * - entities created by a template body statement with a computed name
 * - entities created by a "new" expression
 *
 * An entity that carries the (EcsScriptTemplate, *) pair is never reported as a
 * plain (non-template) statement, also not by the script that instantiates the
 * template.
 *
 * When an entity is declared by more than one statement, the location of the
 * first declaration is returned.
 *
 * The returned offsets stay valid until the script is freed or reparsed.
 *
 * @param script The script.
 * @param entity The entity to find.
 * @param source Out parameter with the source location (optional).
 * @return True if the entity is declared by this script, false if not.
 */
FLECS_API
bool ecs_script_entity_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_script_source_t *source);

/** Find the managed script that declares an entity.
 * This operation returns the entity of the managed script (see ecs_script())
 * whose source code contains the statement that created the entity. The
 * returned script entity is the one to use with ecs_script_entity_source() and
 * ecs_script_edits_new():
 *
 * @code
 * ecs_entity_t s = ecs_script_entity_owner(world, e);
 * const EcsScript *sc = ecs_get(world, s, EcsScript);
 * ecs_script_edits_t *edits = ecs_script_edits_new(sc->script);
 * @endcode
 *
 * For entities that were created by a regular entity statement this is the
 * script that created the entity. For entities that were created by a template
 * body this is the script that *declares* the template, which is not
 * necessarily the script that instantiates it.
 *
 * The operation returns 0 when the entity is not editable, which is the case
 * when the entity was not created by a script, when the script that created it
 * is not managed (see ecs_script_parse()), or when the statement that created
 * the entity cannot be attributed to the entity (see
 * ecs_script_entity_source()).
 *
 * @param world The world.
 * @param entity The entity to find.
 * @return The managed script entity, or 0 if the entity is not editable.
 */
FLECS_API
ecs_entity_t ecs_script_entity_owner(
    const ecs_world_t *world,
    ecs_entity_t entity);

/** Set of pending edits for a script.
 * See ecs_script_edits_new().
 */
typedef struct ecs_script_edits_t ecs_script_edits_t;

typedef struct ecs_script_component_source_t {
    int32_t offset;
    int32_t length;
    int32_t line;
    int32_t column;
    ecs_entity_t template_;
    bool constant;
} ecs_script_component_source_t;

FLECS_API
bool ecs_script_component_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    ecs_script_component_source_t *source);

FLECS_API
bool ecs_script_member_source(
    const ecs_script_t *script,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *path,
    ecs_script_component_source_t *source);

FLECS_API
ecs_entity_t ecs_script_lookup(
    const ecs_script_t *script,
    ecs_entity_t scope,
    const char *name);

FLECS_API
char* ecs_script_id_str(
    const ecs_script_t *script,
    ecs_entity_t scope,
    ecs_id_t id);

FLECS_API
int ecs_script_edits_set_member(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *path,
    const char *expr);

FLECS_API
void ecs_script_edits_set_width(
    ecs_script_edits_t *edits,
    int32_t width);

FLECS_API
int ecs_script_edits_rename(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    const char *name);

/** Create an edit set for a script.
 * An edit set collects changes that are keyed by entity id, and turns them into
 * new script source code with ecs_script_edits_apply(). Only the edited
 * statements change; all other text (comments, whitespace, layout, expressions,
 * include statements) is preserved byte for byte.
 *
 * The script must be evaluated before edits can be added, and must outlive the
 * edit set.
 *
 * Edits are resolved to a source code span when they are recorded, not when
 * they are applied. The entity is only used to find the statement at that
 * moment; afterwards the recorded edit no longer depends on it. This means an
 * edit set can outlive the entities it was recorded for, but it also means
 * that a delete must be recorded *before* the entity is deleted:
 *
 * @code
 * ecs_script_edits_delete(edits, e);
 * ecs_delete(world, e);
 * @endcode
 *
 * Recording an edit for an entity that is no longer alive fails, as the
 * statement can no longer be found.
 *
 * A recorded edit can be dropped again with ecs_script_edits_clear(), which
 * makes it possible to use a single edit set as an undo/redo buffer for an
 * editing session.
 *
 * An edit set must be deleted with ecs_script_edits_free().
 *
 * @param script The script to edit.
 * @return A new edit set, or NULL if the script is invalid.
 */
FLECS_API
ecs_script_edits_t* ecs_script_edits_new(
    ecs_script_t *script);

/** Free an edit set.
 *
 * @param edits The edit set.
 */
FLECS_API
void ecs_script_edits_free(
    ecs_script_edits_t *edits);

/** Set a component value on an entity.
 * If the entity scope already contains a statement for the component, only the
 * value expression of that statement is replaced. The style of the existing
 * initializer is preserved:
 *
 * - a named initializer ("{x: 10, y: 20}") stays named
 * - a positional initializer ("{10, 20}") stays positional
 * - an empty initializer ("{}") becomes positional
 * - any other value form (a plain expression, a collection initializer, a match
 *   expression) is replaced with the default serialized form
 *
 * All members of the component are written, in the order in which they are
 * defined by the type. Floating point members are written as the shortest
 * decimal string that parses back to the same value ("1.2345" for a float with
 * value 1.2345f, "1" for a float with value 1.0f), so values roundtrip without
 * accumulating digits.
 *
 * When the entity was created by a template body statement (see
 * ecs_script_entity_source()) the statement in the template body is edited,
 * which changes the value for every instance of the template. Any expression
 * that the body used for the value (such as a prop or const reference) is
 * replaced by the literal value that is passed to this operation.
 *
 * If the entity scope does not contain a statement for the component, a new
 * "Component: {...}" statement is appended to the end of the entity scope,
 * using the indentation of the other statements in the scope (or the
 * indentation of the entity statement plus four spaces when the scope is
 * empty). When the entity statement has no scope, a scope is added.
 *
 * If the entity scope contains more than one statement for the component, the
 * last statement is replaced. If the entity is declared by more than one
 * statement, the first declaration is edited.
 *
 * Only statements in the scope of the entity itself are considered. A value
 * that the entity inherits from an enclosing `with` statement is not modified;
 * setting such a component adds a statement to the entity scope that overrides
 * the `with` value.
 *
 * The component is written with the shortest name that resolves to the same
 * component given the `using` and `module` statements of the script.
 *
 * @param edits The edit set.
 * @param entity The entity to edit.
 * @param component The component (or pair) to set.
 * @param value Pointer to the component value.
 * @return Zero if success, non-zero if failed.
 */
FLECS_API
int ecs_script_edits_set(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const void *value);

/** Set a component value on an entity from an expression string.
 * Same as ecs_script_edits_set(), but instead of serializing a value, the
 * provided expression is written to the script verbatim. The expression is not
 * validated.
 *
 * @param edits The edit set.
 * @param entity The entity to edit.
 * @param component The component (or pair) to set.
 * @param expr The value expression (for example "{10, 20}").
 * @return Zero if success, non-zero if failed.
 */
FLECS_API
int ecs_script_edits_set_expr(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component,
    const char *expr);

/** Remove a component from an entity.
 * This removes the statement that adds the component (or tag) to the entity,
 * including the line(s) the statement occupies. If the entity scope contains
 * more than one statement for the component, the last statement is removed.
 *
 * The operation returns zero when the entity does not have a statement for the
 * component, as the resulting source has the requested state.
 *
 * @param edits The edit set.
 * @param entity The entity to edit.
 * @param component The component (or pair) to remove.
 * @return Zero if success, non-zero if failed.
 */
FLECS_API
int ecs_script_edits_remove(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component);

/** Delete an entity.
 * This removes the entity statement, its scope, and the line(s) the statement
 * occupies. Comments that precede the statement are preserved. A trailing
 * comment on the last line of the statement is removed together with the line.
 *
 * When the removed lines are surrounded by blank lines (where the start of the
 * file, the opening brace of the enclosing scope, the closing brace of the
 * enclosing scope and the end of the file count as blank), one of the blank
 * lines is removed as well, so that the statements around the deleted statement
 * stay separated by exactly one blank line.
 *
 * Other edits that fall inside the span of a deleted entity (such as edits to
 * child entities) are absorbed by the deletion.
 *
 * When the entity was created by a template body statement (see
 * ecs_script_entity_source()) the statement in the template body is deleted,
 * which removes the entity from every instance of the template.
 *
 * The operation only records the source code span of the statement, it does
 * not delete the entity. The edit must be recorded while the entity is still
 * alive; the recorded edit remains valid after the entity is deleted with
 * ecs_delete(). See ecs_script_edits_new().
 *
 * @param edits The edit set.
 * @param entity The entity to delete.
 * @return Zero if success, non-zero if failed.
 */
FLECS_API
int ecs_script_edits_delete(
    ecs_script_edits_t *edits,
    ecs_entity_t entity);

/** Remove a recorded edit from an edit set.
 * Edits are keyed by entity and component. This operation removes the edit
 * that was recorded for the provided key, which undoes the effect that the
 * edit would have had on ecs_script_edits_apply().
 *
 * Pass 0 for the component to clear the edit recorded by
 * ecs_script_edits_delete(). Pass a component (or pair) to clear the edit
 * recorded by ecs_script_edits_set(), ecs_script_edits_set_expr() or
 * ecs_script_edits_remove() for that component.
 *
 * The entity is only used as a key. It does not have to be alive, which means
 * an edit that was recorded before the entity was deleted can still be
 * cleared afterwards.
 *
 * @param edits The edit set.
 * @param entity The entity the edit was recorded for.
 * @param component The component the edit was recorded for, or 0 for a delete.
 * @return Zero if an edit was removed, non-zero if no edit was recorded.
 */
FLECS_API
int ecs_script_edits_clear(
    ecs_script_edits_t *edits,
    ecs_entity_t entity,
    ecs_id_t component);

/** Return the number of recorded edits in an edit set.
 * Edits are keyed by entity and component, which means that recording an edit
 * twice for the same key does not increase the count.
 *
 * @param edits The edit set.
 * @return The number of recorded edits.
 */
FLECS_API
int32_t ecs_script_edits_count(
    const ecs_script_edits_t *edits);

/** Apply an edit set.
 * This operation returns new script source code with the edits applied. The
 * operation does not modify the script or the edit set, which means that
 * applying the same edit set twice returns the same text.
 *
 * The operation returns NULL when two edits overlap in a way that cannot be
 * resolved.
 *
 * @param edits The edit set.
 * @return The new source code, must be freed with ecs_os_free(). NULL if
 *   failed.
 */
FLECS_API
char* ecs_script_edits_apply(
    const ecs_script_edits_t *edits);


/** Update the code of a managed script with the current values of its entities.
 * This operation iterates the entities created by a managed script, and for
 * each component statement in the scope of an entity statement compares the
 * value the statement assigns with the current value of the component. When the
 * values differ, the statement is updated with ecs_script_edits_set(), which
 * preserves the rest of the source code.
 *
 * Only statements with a constant value are compared. A statement whose value
 * depends on a variable, a function call or another non-constant expression is
 * left untouched. Statements in template bodies, components that the entity
 * no longer has and components that are added or removed after evaluation are
 * ignored.
 *
 * When there are changes, the script is reloaded with the new code (see
 * ecs_script_reload()), which updates EcsScript::code. When there are no
 * changes the script is left untouched.
 *
 * @param world The world.
 * @param script The script entity.
 * @return 1 if the script was updated, 0 if there were no changes, -1 if
 *   failed.
 */
FLECS_API
int ecs_script_from_scene(
    ecs_world_t *world,
    ecs_entity_t script);

#ifdef __cplusplus
}
#endif

#endif
#endif
