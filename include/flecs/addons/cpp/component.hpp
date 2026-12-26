/**
 * @file addons/cpp/component.hpp
 * @brief Registering/obtaining info from components.
 */

#pragma once

/**
 * @defgroup cpp_components Components
 * @ingroup cpp_core
 * Registering and working with components.
 *
 * @{
 */

namespace flecs {

namespace _ {

template <typename T>
inline const char* component_symbol_name() {
    return nullptr;
}

template <> inline const char* component_symbol_name<uint8_t>() {
    return "u8";
}
template <> inline const char* component_symbol_name<uint16_t>() {
    return "u16";
}
template <> inline const char* component_symbol_name<uint32_t>() {
    return "u32";
}
template <> inline const char* component_symbol_name<uint64_t>() {
    return "u64";
}
template <> inline const char* component_symbol_name<int8_t>() {
    return "i8";
}
template <> inline const char* component_symbol_name<int16_t>() {
    return "i16";
}
template <> inline const char* component_symbol_name<int32_t>() {
    return "i32";
}
template <> inline const char* component_symbol_name<int64_t>() {
    return "i64";
}
template <> inline const char* component_symbol_name<float>() {
    return "f32";
}
template <> inline const char* component_symbol_name<double>() {
    return "f64";
}

// If the type is trivial, don't register lifecycle actions. While the functions
// that obtain the lifecycle callback do detect whether the callback is required,
// adding a special case for trivial types eases the burden a bit on the
// compiler, as it reduces the number of templates to evaluate.
template<typename T>
void register_lifecycle_actions(
    ecs_world_t *world,
    ecs_entity_t component)
{
    (void)world; (void)component;
    if constexpr (!(std::is_trivially_default_constructible<T>::value &&
        std::is_trivially_copyable<T>::value))
    {
        // If the component is non-trivial, register component lifecycle actions.
        // Depending on the type, not all callbacks may be available.
        ecs_type_hooks_t cl{};
        cl.ctor = xtor<T, false>(cl.flags);
        cl.dtor = xtor<T, true>(cl.flags);

        cl.copy = transfer<T, false, false>(cl.flags);
        cl.copy_ctor = transfer<T, false, true>(cl.flags);
        cl.move = transfer<T, true, false>(cl.flags);
        cl.move_ctor = transfer<T, true, true>(cl.flags);

        cl.ctor_move_dtor = transfer<T, true, true, true>(cl.flags);
        cl.move_dtor = transfer<T, true, false, true>(cl.flags);

        cl.flags &= ECS_TYPE_HOOKS_ILLEGAL;
        ecs_set_hooks_id(world, component, &cl);

        if (cl.flags & (ECS_TYPE_HOOK_MOVE_ILLEGAL|ECS_TYPE_HOOK_MOVE_CTOR_ILLEGAL))
        {
            ecs_add_id(world, component, flecs::Sparse);
        }
    }
}

template <typename T>
inline ecs_cpp_type_action_t lifecycle_action() {
    if constexpr (std::is_trivially_default_constructible<T>::value &&
        std::is_trivially_copyable<T>::value)
    {
        return nullptr;
    } else {
        return &register_lifecycle_actions<T>;
    }
}

#ifdef FLECS_META
template <typename T, typename = void>
struct has_cpp_meta_desc : std::false_type {};

template <typename T>
struct has_cpp_meta_desc<T, decltype(void(
    flecs_meta_cpp_desc(static_cast<T*>(nullptr))))> : std::true_type {};
#endif

template <typename T>
inline ecs_cpp_type_action_t enum_action() {
#if FLECS_CPP_ENUM_REFLECTION_SUPPORT
#ifdef FLECS_META
    if constexpr (has_cpp_meta_desc<T>::value) {
        return nullptr;
    } else
#endif
    if constexpr (is_enum_v<T>) {
        return &_::init_enum<T>;
    } else {
        return nullptr;
    }
#else
    return nullptr;
#endif
}

#ifdef FLECS_META

template <typename T>
inline void register_cpp_meta(ecs_world_t *world, ecs_entity_t component) {
    (void)world; (void)component;
    if constexpr (has_cpp_meta_desc<T>::value) {
        ecs_type_kind_t kind = flecs_meta_cpp_kind(static_cast<T*>(nullptr));
        if (kind == EcsStructType && ecs_has_id(world, component,
                ecs_id(EcsStruct))) {
            return;
        }
        if (kind == EcsEnumType && ecs_has_id(world, component,
                ecs_id(EcsEnum))) {
            return;
        }
        if (kind == EcsBitmaskType && ecs_has_id(world, component,
                ecs_id(EcsBitmask))) {
            return;
        }
        ecs_meta_from_desc(world, component, kind,
            flecs_meta_cpp_desc(static_cast<T*>(nullptr)));
    }
}
#endif

template <typename T>
struct type_impl {
    static_assert(is_pointer<T>::value == false,
        "pointer types are not allowed for components");

    // Initialize the component identifier.
    static void init(
        bool allow_tag = true)
    {
#ifdef FLECS_MULTI_WORLD
        index(); // Make sure the global component index is initialized.
#endif

        s_has_data = !is_empty<T>::value || !allow_tag;
    }

    static void init_builtin(
        flecs::world_t *world,
        flecs::entity_t id,
        bool allow_tag = true)
    {
        init(allow_tag);
#ifdef FLECS_MULTI_WORLD
        flecs_component_ids_set(world, index(), id);
#else
        (void)world;
        s_id = id;
#endif
    }

    // Register the component ID.
    static entity_t register_id(
        world_t *world,                     // The world
        const char *name = nullptr,         // User-provided name (overrides typename)
        bool allow_tag = true,              // Register empty types as zero-sized components
        bool is_component = true,           // Add flecs::Component to the result
        bool explicit_registration = false, // Entered from world.component<T>()?
        flecs::id_t id = 0)                 // User-provided component ID
    {
        init(allow_tag);
#ifdef FLECS_MULTI_WORLD
        ecs_assert(index() != 0, ECS_INTERNAL_ERROR, nullptr);
#endif

        ecs_cpp_component_desc_t desc = {
            id,
#ifdef FLECS_MULTI_WORLD
            index(),
#else
            &s_id,
#endif
            name,
            type_name<T>(),
            component_symbol_name<T>(),
            size(),
            alignment(),
            lifecycle_action<T>(),
            enum_action<T>(),
            is_component,
            explicit_registration
        };

        flecs::entity_t c = ecs_cpp_component_register(world, &desc);

        ecs_assert(c != 0, ECS_INTERNAL_ERROR, nullptr);

        if constexpr (flecs::sparse<T>::value) {
            ecs_add_id(world, c, flecs::Sparse);
        }

        if constexpr (flecs::dont_fragment<T>::value) {
            ecs_add_id(world, c, flecs::DontFragment);
        }

        if constexpr (flecs::on_instantiate_trait<T>::declared) {
            constexpr flecs::on_instantiate policy =
                flecs::on_instantiate_trait<T>::value;
#ifdef FLECS_PREFAB
            if constexpr (policy == flecs::on_instantiate::override) {
                ecs_add_pair(world, c, flecs::OnInstantiate, flecs::Copy);
            }
            if constexpr (policy == flecs::on_instantiate::inherit) {
                ecs_add_pair(world, c, flecs::OnInstantiate, flecs::Inherit);
            }
#endif
            if constexpr (policy == flecs::on_instantiate::dont_inherit) {
                ecs_add_pair(world, c, flecs::OnInstantiate,
                    flecs::DontInherit);
            }
        }

#ifdef FLECS_META
        register_cpp_meta<T>(world, c);
#endif

        return c;
    }

    // Get the type (component) ID.
    // If the type was not yet registered and automatic registration is allowed,
    // this function will also register the type.
    static entity_t id(world_t *world)
    {
#ifdef FLECS_CPP_NO_AUTO_REGISTRATION
        ecs_assert(registered(world), ECS_INVALID_OPERATION, 
            "component '%s' must be registered before use",
            type_name<T>());

#ifdef FLECS_MULTI_WORLD
        flecs::entity_t c = flecs_component_ids_get(world, index());
#else
        flecs::entity_t c = s_id;
#endif
        ecs_assert(c != 0, ECS_INTERNAL_ERROR, nullptr);
        ecs_assert(ecs_is_alive(world, c), ECS_INVALID_OPERATION,
            "component '%s' was deleted, reregister before using",
            type_name<T>());
#else
#ifdef FLECS_MULTI_WORLD
        flecs::entity_t c = flecs_component_ids_get_alive(world, index());
#else
        flecs::entity_t c = s_id;
        if (c && !ecs_is_alive(world, c)) {
            c = 0;
        }
#endif
        if (!c) {
            c = register_id(world);
        }
#endif
        return c;
    }

    // Return the size of a component.
    static size_t size() {
        return s_has_data ? sizeof(T) : 0;
    }

    // Return the alignment of a component.
    static size_t alignment() {
        return s_has_data ? alignof(T) : 0;
    }

    // Was the component already registered?
    static bool registered(flecs::world_t *world) {
        ecs_assert(world != nullptr, ECS_INVALID_PARAMETER, nullptr);

#ifdef FLECS_MULTI_WORLD
        flecs::entity_t c = flecs_component_ids_get(world, index());
#else
        flecs::entity_t c = s_id;
#endif
        return c && ecs_is_alive(world, c);
    }

    // This function is only used to test cross-translation-unit features. No
    // code other than test cases should invoke this function.
    static void reset() {
        s_has_data = false;
#ifndef FLECS_MULTI_WORLD
        s_id = 0;
#endif
    }

#ifdef FLECS_MULTI_WORLD
    static int32_t index() {
        static int32_t index_ = flecs_component_ids_index_get();
        return index_;
    }
#else
    static entity_t s_id;
#endif

    static bool s_has_data;
};

// Global templated variables that hold the component identifier and other info.
template <typename T> inline bool type_impl<T>::s_has_data;
#ifndef FLECS_MULTI_WORLD
template <typename T> inline entity_t type_impl<T>::s_id;
#endif

// Front-facing class for implicitly registering a component and obtaining
// static component data.

// Regular type.
template <typename T>
struct type<T, if_not_t< is_pair<T>::value >>
    : type_impl<base_type_t<T>> { };

// Pair type.
template <typename T>
struct type<T, if_t< is_pair<T>::value >>
{
    // Override the id() method to return the ID of a pair.
    static id_t id(world_t *world = nullptr) {
        return ecs_pair(
            type< pair_first_t<T> >::id(world),
            type< pair_second_t<T> >::id(world));
    }
};

} // namespace _

/** Untyped component class.
 * Generic base class for flecs::component.
 *
 * @ingroup cpp_components
 */
struct untyped_component : entity {
    using entity::entity;

    /** Default constructor. */
    untyped_component() : entity() { }

    /** Construct from world and entity ID.
     *
     * @param world The world.
     * @param id The component entity ID.
     */
    explicit untyped_component(flecs::world_t *world, flecs::entity_t id) : entity(world, id) { }

    /** Construct from entity ID.
     *
     * @param id The component entity ID.
     */
    explicit untyped_component(flecs::entity_t id) : entity(id) { }

    /** Construct from world and name.
     *
     * @param world The world.
     * @param name The component name.
     */
    explicit untyped_component(flecs::world_t *world, const char *name)
    {
        world_ = world;

        ecs_entity_desc_t desc = {};
        desc.name = name;
        desc.sep = "::";
        desc.root_sep = "::";
        desc.use_low_id = true;
        id_ = ecs_entity_init(world, &desc);
    }

    /** Construct from world, name, and scope separators.
     *
     * @param world The world.
     * @param name The component name.
     * @param sep The scope separator.
     * @param root_sep The root scope separator.
     */
    explicit untyped_component(world_t *world, const char *name, const char *sep, const char *root_sep)
    {
        world_ = world;

        ecs_entity_desc_t desc = {};
        desc.name = name;
        desc.sep = sep;
        desc.root_sep = root_sep;
        desc.use_low_id = true;
        id_ = ecs_entity_init(world, &desc);
    }

protected:

    /** Get the type hooks for this component.
     *
     * @return The type hooks, or empty hooks if none are set.
     */
    flecs::type_hooks_t get_hooks() const {
        const flecs::type_hooks_t* h = ecs_get_hooks_id(world_, id_);
        if (h) {
            return *h;
        } else {
            return {};
        }
    }

    /** Set the type hooks for this component.
     *
     * @param h The type hooks to set.
     */
    void set_hooks(flecs::type_hooks_t &h) {
        h.flags &= ECS_TYPE_HOOKS_ILLEGAL;
        ecs_set_hooks_id(world_, id_, &h);
    }

public:

/** Register a custom compare hook for this component.
 *
 * @param compare_callback The comparison callback function.
 * @return Reference to self for chaining.
 */
untyped_component& on_compare(
    ecs_cmp_t compare_callback)
{
    ecs_assert(compare_callback, ECS_INVALID_PARAMETER, nullptr);
    flecs::type_hooks_t h = get_hooks();
    h.cmp = compare_callback;
    h.flags &= ~ECS_TYPE_HOOK_CMP_ILLEGAL;
    if(h.flags & ECS_TYPE_HOOK_EQUALS_ILLEGAL) {
        h.flags &= ~ECS_TYPE_HOOK_EQUALS_ILLEGAL;
        h.equals = nullptr;
    }
    set_hooks(h);
    return *this;
}

/** Register a custom equals hook for this component.
 *
 * @param equals_callback The equality callback function.
 * @return Reference to self for chaining.
 */
untyped_component& on_equals(
    ecs_equals_t equals_callback)
{
    ecs_assert(equals_callback, ECS_INVALID_PARAMETER, nullptr);
    flecs::type_hooks_t h = get_hooks();
    h.equals = equals_callback;
    h.flags &= ~ECS_TYPE_HOOK_EQUALS_ILLEGAL;
    set_hooks(h);
    return *this;
}

#   ifdef FLECS_META
#   include "mixins/meta/untyped_component.inl"
#   endif
#   ifdef FLECS_METRICS
#   include "mixins/metrics/untyped_component.inl"
#   endif
};

/** Component class.
 * Class used to register components and component metadata.
 *
 * @ingroup cpp_components
 */
template <typename T>
struct component : untyped_component {
    /** Register a component.
     * If the component was already registered, this operation will return a handle
     * to the existing component.
     *
     * @param world The world for which to register the component.
     * @param name Optional name (overrides typename).
     * @param allow_tag If true, empty types will be registered with size 0.
     * @param id Optional component ID to register the component with.
     */
    component(
        flecs::world_t *world,
        const char *name = nullptr,
        bool allow_tag = true,
        flecs::id_t id = 0)
    {
        world_ = world;
        id_ = _::type<T>::register_id(world, name, allow_tag, true, true, id);
    }

    /** Mark this component as inheriting from a base component.
     *
     * @tparam Base The base component.
     * @return Reference to self for chaining.
     */
    template <typename Base>
    component<T>& is_a() {
        if constexpr (std::is_base_of<Base, T>::value &&
            !std::is_same<Base, T>::value)
        {
            alignas(T) static char storage[sizeof(T)];
            T* derived_ptr = reinterpret_cast<T*>(&storage[0]);
            Base* base_ptr = static_cast<Base*>(derived_ptr);
            ecs_assert(
                reinterpret_cast<char*>(base_ptr) ==
                    reinterpret_cast<char*>(derived_ptr),
                ECS_INVALID_OPERATION,
                "component inheritance requires the base component to be at "
                "offset 0 in the derived component (multiple/virtual "
                "inheritance is not supported)");
            (void)base_ptr;
        }
        this->add(flecs::IsA, _::type<Base>::id(this->world_));
        return *this;
    }

    /** Mark this component as inheriting from a base component.
     *
     * @param base The base component id.
     * @return Reference to self for chaining.
     */
    component<T>& is_a(flecs::entity_t base) {
        this->add(flecs::IsA, base);
        return *this;
    }

    /** Register on_add hook.
     *
     * @param func The callback function.
     * @return Reference to self for chaining.
     */
    template <typename Func>
    component<T>& on_add(Func&& func) {
        using Delegate = _::each_delegate<decay_t<Func>, T>;
        return set_hook<Delegate, &flecs::type_hooks_t::on_add,
            BindingCtx::OnAdd>(FLECS_FWD(func));
    }

    /** Register on_remove hook.
     *
     * @param func The callback function.
     * @return Reference to self for chaining.
     */
    template <typename Func>
    component<T>& on_remove(Func&& func) {
        using Delegate = _::each_delegate<decay_t<Func>, T>;
        return set_hook<Delegate, &flecs::type_hooks_t::on_remove,
            BindingCtx::OnRemove>(FLECS_FWD(func));
    }

    /** Register on_set hook.
     *
     * @param func The callback function.
     * @return Reference to self for chaining.
     */
    template <typename Func>
    component<T>& on_set(Func&& func) {
        using Delegate = _::each_delegate<decay_t<Func>, T>;
        return set_hook<Delegate, &flecs::type_hooks_t::on_set,
            BindingCtx::OnSet>(FLECS_FWD(func));
    }

    /** Register on_replace hook.
     *
     * @param func The callback function.
     * @return Reference to self for chaining.
     */
    template <typename Func>
    component<T>& on_replace(Func&& func) {
        using Delegate = _::each_delegate<decay_t<Func>, T, T>;
        return set_hook<Delegate, &flecs::type_hooks_t::on_replace,
            BindingCtx::OnReplace>(FLECS_FWD(func));
    }

    /** Register on_validate hook.
     * The hook is invoked with signature bool(flecs::entity, T&) before the
     * on_set hook and OnSet observers are invoked. When the hook returns
     * false, the on_set hook and OnSet observers are not invoked for the
     * entity.
     *
     * @param func The callback function.
     * @return Reference to self for chaining.
     */
    template <typename Func>
    component<T>& on_validate(Func&& func) {
        using Delegate = _::validate_delegate<decay_t<Func>, T>;
        return set_hook<Delegate, &flecs::type_hooks_t::on_validate,
            BindingCtx::OnValidate>(FLECS_FWD(func));
    }

    using untyped_component::on_compare;

    /** Register an operator compare hook using type T's comparison operators.
     *
     * @return Reference to self for chaining.
     */
    component<T>& on_compare() {
        ecs_cmp_t handler = _::compare<T>();
        ecs_assert(handler != nullptr, ECS_INVALID_OPERATION, 
            "Type does not have operator> or operator< const or is inaccessible");
        on_compare(handler);
        return *this;
    }

    using cmp_hook = int(*)(const T* a, const T* b, const ecs_type_info_t *ti);

    /** Type-safe variant of the compare op function.
     *
     * @param callback The comparison callback function.
     * @return Reference to self for chaining.
     */
    component<T>& on_compare(cmp_hook callback) {
        on_compare(reinterpret_cast<ecs_cmp_t>(callback));
        return *this;
    }

    using untyped_component::on_equals;

    /** Register an operator equals hook using type T's equality operator.
     *
     * @return Reference to self for chaining.
     */
    component<T>& on_equals() {
        ecs_equals_t handler = _::equals<T>();
        ecs_assert(handler != nullptr, ECS_INVALID_OPERATION, 
            "Type does not have operator== const or is inaccessible");
        on_equals(handler);
        return *this;
    }

    using equals_hook = bool(*)(const T* a, const T* b, const ecs_type_info_t *ti);

    /** Type-safe variant of the equals op function.
     *
     * @param callback The equality callback function.
     * @return Reference to self for chaining.
     */
    component<T>& on_equals(equals_hook callback) {
        on_equals(reinterpret_cast<ecs_equals_t>(callback));
        return *this;
    }

#   ifdef FLECS_META
#   include "mixins/meta/component.inl"
#   endif

private:
    using BindingCtx = _::component_binding_ctx;

    template <typename Delegate, auto Hook, BindingCtx::Hook Slot, typename Func>
    component<T>& set_hook(Func&& func) {
        flecs::type_hooks_t h = get_hooks();
        ecs_assert(h.*Hook == nullptr, ECS_INVALID_OPERATION,
            "component hook is already set");
        if constexpr (std::is_same_v<Delegate,
            _::validate_delegate<decay_t<Func>, T>>)
        {
            h.*Hook = Delegate::run;
        } else {
            h.*Hook = Delegate::template run_hook<Slot>;
        }
        BindingCtx *ctx = get_binding_ctx(h);
        ctx->callbacks[Slot] = FLECS_NEW(Delegate)(FLECS_FWD(func));
        ctx->free[Slot] = _::free_obj<Delegate>;
        set_hooks(h);
        return *this;
    }

    BindingCtx* get_binding_ctx(flecs::type_hooks_t& h){
        BindingCtx *result = static_cast<BindingCtx*>(h.binding_ctx);
        if (!result) {
            result = FLECS_NEW(BindingCtx);
            h.binding_ctx = result;
            h.binding_ctx_free = _::free_obj<BindingCtx>;
        }
        return result;
    }
};

}

/** @} */
