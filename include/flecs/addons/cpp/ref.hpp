/**
 * @file addons/cpp/ref.hpp
 * @brief Class that caches data to speed up get operations.
 */

#pragma once

namespace flecs
{

/**
 * @defgroup cpp_ref Refs
 * @ingroup cpp_core
 * Refs are a fast mechanism for referring to a specific entity/component.
 *
 * @{
 */

/** Untyped component reference.
 * Reference to a component from a specific entity.
 */
struct untyped_ref {

    /** Default constructor. Creates an empty reference. */
    untyped_ref () : world_(nullptr), ref_{}, id_(0) {}

    /** Construct a reference from a world, entity, and component ID.
     *
     * @param world The world.
     * @param entity The entity.
     * @param id The component ID.
     */
    untyped_ref(world_t *world, entity_t entity, flecs::id_t id)
        : ref_(), id_(id) {
        ecs_assert(id != 0, ECS_INVALID_PARAMETER,
            "invalid id");
        // The world we were called with may be a stage; convert it to a world
        // here if that is the case.
        world_ = world ? const_cast<flecs::world_t *>(ecs_get_world(world))
            : nullptr;

#ifdef FLECS_DEBUG
        flecs::entity_t type = ecs_get_typeid(world, id);
        const flecs::type_info_t *ti = ecs_get_type_info(world, type);
        ecs_assert(ti && ti->size != 0, ECS_INVALID_PARAMETER,
            "cannot create ref to empty type");
#endif
        ref_ = ecs_ref_init_id(world_, entity, id);
    }

    /** Construct a reference from an entity and component ID.
     *
     * @param entity The entity.
     * @param id The component ID.
     */
    untyped_ref(flecs::entity entity, flecs::id_t id);

    /** Return the entity associated with the reference. */
    flecs::entity entity() const;

    /** Return the component associated with the reference. */
    flecs::id component() const {
        return flecs::id(world_, id_);
    }

    /** Get a pointer to the component value. */
    void* get() {
        return ecs_ref_get_id(world_, &ref_, id_);
    }

    /** Signal that the component value has been modified.
     *
     * @param world The world or stage to use (defaults to the ref's world).
     */
    void modified(world_t *world = nullptr) {
        ecs_ref_modified_id(world ? world : world_, &ref_, id_);
    }

    /** Check if the reference has a valid component value. */
    bool has() {
        return !!try_get();
    }

    /** Get the world associated with the reference. */
    flecs::world world() const {
        return flecs::world(world_);
    }

    /** Implicit conversion to bool.
     * Return true if there is a valid component instance being referred to.
     */
    operator bool() {
        return has();
    }

    /** Try to get a pointer to the component value.
     * Return nullptr if the reference is invalid.
     */
    void* try_get() {
        if (!world_ || !ref_.entity) {
            return nullptr;
        }

        return get();
    }

    /** Try to get a pointer to the component value without updating the ref.
     * Never writes to the ref, so multiple threads can call this on the same
     * ref. Set current to false and return nullptr if the ref is not up to
     * date, in which case the ref (or a copy of it) must be updated with
     * get() or try_get().
     *
     * @param current Set to true if the ref is up to date, false otherwise.
     */
    const void* try_get_const(bool& current) const {
        if (!world_ || !ref_.entity) {
            current = true;
            return nullptr;
        }

        return ecs_ref_get_const(world_, &ref_, id_, &current);
    }

private:
    world_t *world_;
    flecs::ref_t ref_;
    flecs::id_t id_;
};

/** Component reference.
 * Reference to a component from a specific entity.
 */
template <typename T>
struct ref : public untyped_ref {
    /** Default constructor. Creates an empty reference. */
    ref() : untyped_ref() { }

    /** Construct a reference from a world, entity, and optional component ID.
     *
     * @param world The world.
     * @param entity The entity.
     * @param id The component ID (defaults to type T's ID).
     */
    ref(world_t *world, entity_t entity, flecs::id_t id = 0)
        : untyped_ref(world, entity, id ? id : _::type<T>::id(world))
    {    }

    /** Construct a reference from an entity and optional component ID.
     *
     * @param entity The entity.
     * @param id The component ID (defaults to type T's ID).
     */
    ref(flecs::entity entity, flecs::id_t id = 0);

    /** Dereference operator. Return a pointer to the component value. */
    T* operator->() {
        T* result = static_cast<T*>(get());

        ecs_assert(result != nullptr, ECS_INVALID_PARAMETER,
            "nullptr dereference by flecs::ref");

        return result;
    }

    /** Get a typed pointer to the component value. */
    T* get() {
        return static_cast<T*>(untyped_ref::get());
    }

    /** Try to get a typed pointer to the component value.
     * Return nullptr if the reference is invalid.
     */
    T* try_get() {
        return static_cast<T*>(untyped_ref::try_get());
    }

    /** Try to get a typed pointer to the component value without updating
     * the ref. See untyped_ref::try_get_const().
     *
     * @param current Set to true if the ref is up to date, false otherwise.
     */
    const T* try_get_const(bool& current) const {
        return static_cast<const T*>(untyped_ref::try_get_const(current));
    }
};

/** @} */

}
