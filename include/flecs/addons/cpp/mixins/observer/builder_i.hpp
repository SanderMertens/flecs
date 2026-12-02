/**
 * @file addons/cpp/mixins/observer/builder_i.hpp
 * @brief Observer builder interface.
 */

#pragma once

#include "../query/builder_i.hpp"

namespace flecs {

/** Observer builder interface.
 * 
 * @ingroup cpp_observers
 */
template<typename Base, typename ... Components>
struct observer_builder_i : query_builder_i<Base, Components ...> {
    using BaseClass = query_builder_i<Base, Components ...>;
    /** Default constructor. */
    observer_builder_i()
        : BaseClass(nullptr)
        , desc_(nullptr) { }

    /** Construct from an observer descriptor. */
    observer_builder_i(ecs_observer_desc_t *desc, int32_t term_index = 0)
        : BaseClass(&desc->query, term_index)
        , desc_(desc) { }

    /** Specify the event(s) for when the observer should run.
     * @param evt The event.
     */
    Base& event(entity_t evt) {
        int32_t i = 0;
        while (i < FLECS_EVENT_DESC_MAX && desc_->events[i]) {
            i ++;
        }
        ecs_assert(i < FLECS_EVENT_DESC_MAX, ECS_INVALID_PARAMETER,
            "maximum number of events exceeded");
        desc_->events[i] = evt;
        return *this;
    }

    /** Specify the event(s) for when the observer should run.
     * @tparam E The event.
     */
    template <typename E>
    Base& event() {
        return event(_::type<E>().id(world_v()));
    }

    /** Invoke the observer for anything that matches its query on creation. */
    Base& yield_existing(bool value = true) {
        desc_->yield_existing = value;
        return *this;
    }

    /** Set the observer flags. */
    Base& observer_flags(ecs_flags32_t flags) {
        desc_->flags_ |= flags;
        return *this;
    }

    /** Set the observer context. */
    Base& ctx(void *ptr) {
        desc_->ctx = ptr;
        return *this;
    }

    /** Set the observer run callback. */
    Base& run(ecs_iter_action_t action) {
        desc_->run = action;
        return *this;
    }

protected:
    virtual flecs::world_t* world_v() override = 0;

private:
    operator Base&() {
        return *static_cast<Base*>(this);
    }

    ecs_observer_desc_t *desc_;
};

}
