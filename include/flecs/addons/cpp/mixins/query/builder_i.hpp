/**
 * @file addons/cpp/mixins/query/builder_i.hpp
 * @brief Query builder interface.
 */

#pragma once

#include "../term/builder_i.hpp"

namespace flecs 
{

/** Query builder interface.
 * 
 * @ingroup cpp_core_queries
 */
template<typename Base, typename ... Components>
struct query_builder_i : term_builder_i<Base> {
    /** Construct from a query descriptor. */
    query_builder_i(ecs_query_desc_t *desc, int32_t term_index = 0)
        : term_index_(term_index)
        , desc_(desc) { }

    /** Set the query flags. */
    Base& query_flags(ecs_flags32_t flags) {
        desc_->flags |= flags;
        return *this;
    }

    /** Set the cache kind for the query. */
    Base& cache_kind(query_cache_kind_t kind) {
        desc_->cache_kind = static_cast<ecs_query_cache_kind_t>(kind);
        return *this;
    }

    /** Enable auto-caching for the query. */
    Base& cached() {
        return cache_kind(flecs::QueryCacheAuto);
    }

    /** Enable change detection for the query. */
    Base& detect_changes() {
        desc_->flags |= EcsQueryDetectChanges;
        return *this;
    }

    /** Set the query expression string. */
    Base& expr(const char *expr) {
        ecs_check(desc_->expr == nullptr, ECS_INVALID_OPERATION,
            "query_builder::expr() called more than once");
        desc_->expr = expr;

    error:
        return *this;
    }

    template <typename T>
    Base& with() {
        return with(_::type<T>::id(this->world_v())).inout(_::type_to_inout<T>());
    }

    template <typename First, typename Second>
    Base& with() {
        return with(_::type<First>::id(this->world_v()), _::type<Second>::id(this->world_v()));
    }

    template <typename First, typename Second>
    Base& with(Second second) {
        return with(_::type<First>::id(this->world_v()), second);
    }

    template <typename Arg>
    Base& with(Arg&& arg) {
        using T = decay_t<Arg>;
        if constexpr (is_enum_v<T>) {
            return with(_::type<T>::id(this->world_v()), _::entity_id(this->world_v(), arg));
        } else {
            this->term();
            if constexpr (std::is_same_v<T, flecs::term>) {
                *this->term_ = arg;
            } else if constexpr (std::is_convertible_v<T, const char*>) {
                *this->term_ = flecs::term().first(arg);
            } else {
                *this->term_ = flecs::term(arg);
            }
            return *this;
        }
    }

    template <typename First, typename Second>
    Base& with(First first, Second second) {
        this->term();
        *this->term_ = flecs::term().first(first).second(second);
        return *this;
    }

    template <typename... T, typename... Args>
    Base& without(Args&&... args) {
        return this->template with<T...>(FLECS_FWD(args)...).not_();
    }

    Base& write() {
        return term_builder_i<Base>::write();
    }

    template <typename... T, typename... Args>
    Base& write(Args&&... args) {
        return this->template with<T...>(FLECS_FWD(args)...).write();
    }

    Base& read() {
        return term_builder_i<Base>::read();
    }

    template <typename... T, typename... Args>
    Base& read(Args&&... args) {
        return this->template with<T...>(FLECS_FWD(args)...).read();
    }

    /** Open a query scope. */
    Base& scope_open() {
        return this->with(flecs::ScopeOpen).entity(0);
    }

    /** Close a query scope. */
    Base& scope_close() {
        return this->with(flecs::ScopeClose).entity(0);
    }

    /** Set the current term to the next one in the term list. */
    Base& term() {
        if (this->term_) {
            ecs_check(ecs_term_is_initialized(this->term_), 
                ECS_INVALID_OPERATION, 
                    "query_builder::term() called without initializing term");
        }

        ecs_check(term_index_ < FLECS_TERM_COUNT_MAX, 
            ECS_INVALID_PARAMETER, "maximum number of terms exceeded");

        this->set_term(&desc_->terms[term_index_]);

        term_index_ ++;
    
    error:
        return *this;
    }

    /** Set the current term to the one with the provided type.
     * This loops over all terms to find the one with the provided type.
     * For performance-critical paths, use term_at(int32_t) instead.
     */
    template <typename T>
    Base& term_at() {
        flecs::id_t term_id = _::type<T>::id(this->world_v());
        for (int i = 0; i < term_index_; i ++) {
            ecs_term_t cur_term = desc_->terms[i];
            ecs_id_t cur_term_id = cur_term.id;
            ecs_id_t cur_term_pair = ecs_pair(cur_term.first.id, cur_term.second.id);

            if ((term_id == cur_term_id || (cur_term_id != 0 && term_id == ecs_get_typeid(this->world_v(), cur_term_id))) ||
                (term_id == cur_term_pair || (cur_term_pair != 0 && term_id == ecs_get_typeid(this->world_v(), cur_term_pair)))) {
                return term_at(i);
            }
        }

        ecs_err("term not found");
        return *this;
    }

    /** Set the current term to the one at the provided index. */
    Base& term_at(int32_t term_index) {
        ecs_assert(term_index >= 0, ECS_INVALID_PARAMETER, nullptr);
        int32_t prev_index = term_index_;
        term_index_ = term_index;
        this->term();
        term_index_ = prev_index;
        ecs_assert(ecs_term_is_initialized(this->term_), 
            ECS_INVALID_PARAMETER, nullptr);
        return *this;
    }

    /** Set the current term to the one at the provided index and assert
     * that the type matches. */
    template <typename T>
    Base& term_at(int32_t term_index) {
        this->term_at(term_index);
#if !defined(FLECS_NDEBUG) || defined(FLECS_KEEP_ASSERT)
        flecs::id_t term_id = _::type<T>::id(this->world_v());
        ecs_term_t cur_term = *this->term_;
        ecs_id_t cur_term_id = cur_term.id;
        ecs_id_t cur_term_pair = ecs_pair(cur_term.first.id, cur_term.second.id);

        ecs_assert((term_id == cur_term_id || (cur_term_id != 0 && term_id == ecs_get_typeid(this->world_v(), cur_term_id))) ||
            (term_id == cur_term_pair || (cur_term_pair != 0 && term_id == ecs_get_typeid(this->world_v(), cur_term_pair))),
            ECS_INVALID_PARAMETER, "term type mismatch");
#endif
        return *this;
    }

    /** Sort the output of a query.
     * This enables sorting of entities across matched tables. As a result of this
     * operation, the order of entities in the matched tables may be changed. 
     * Resorting happens when a query iterator is obtained, and only if the table
     * data has changed.
     *
     * If multiple queries that match the same (down)set of tables specify different 
     * sorting functions, resorting is likely to happen every time an iterator is
     * obtained, which can significantly slow down iterations.
     *
     * The sorting function will be applied to the specified component. Resorting
     * only happens if that component has changed, or when the entity order in the
     * table has changed. If no component is provided, resorting only happens when
     * the entity order changes.
     *
     * @tparam T The component used to sort.
     * @param compare The compare function used to sort the components.
     */      
    template <typename T>
    Base& order_by(int(*compare)(flecs::entity_t, const T*, flecs::entity_t, const T*)) {
        ecs_order_by_action_t cmp = reinterpret_cast<ecs_order_by_action_t>(compare);
        return this->order_by(_::type<T>::id(this->world_v()), cmp);
    }

    /** Sort the output of a query.
     * Same as order_by<T>(), but with a component identifier.
     *
     * @param component The component used to sort.
     * @param compare The compare function used to sort the components.
     */
    Base& order_by(flecs::entity_t component, int(*compare)(flecs::entity_t, const void*, flecs::entity_t, const void*)) {
        desc_->order_by_callback = reinterpret_cast<ecs_order_by_action_t>(compare);
        desc_->order_by = component;
        return *this;
    }

    /** Group and sort matched tables.
     * Similar to ecs_query_order_by(), but instead of sorting individual entities, this
     * operation only sorts matched tables. This can be useful if a query needs to
     * enforce a certain iteration order upon the tables it is iterating, for 
     * example by giving a certain component or tag a higher priority.
     *
     * The sorting function assigns a "rank" to each type, which is then used to
     * sort the tables. Tables with higher ranks will appear later in the iteration.
     * 
     * Resorting happens when a query iterator is obtained, and only if the set of
     * matched tables for a query has changed. If table sorting is enabled together
     * with entity sorting, table sorting takes precedence, and entities will be
     * sorted within each set of tables that are assigned the same rank.
     *
     * @tparam T The component used to determine the group rank.
     * @param group_by_action Callback that determines the group ID for a table.
     */
    template <typename T>
    Base& group_by(uint64_t(*group_by_action)(flecs::world_t*, flecs::table_t *table, flecs::id_t id, void* ctx)) {
        ecs_group_by_action_t action = reinterpret_cast<ecs_group_by_action_t>(group_by_action);
        return this->group_by(_::type<T>::id(this->world_v()), action);
    }

    /** Group and sort matched tables.
     * Same as group_by<T>(), but with a component identifier.
     *
     * @param component The component used to determine the group rank.
     * @param group_by_action Callback that determines the group ID for a table.
     */
    Base& group_by(flecs::entity_t component, uint64_t(*group_by_action)(flecs::world_t*, flecs::table_t *table, flecs::id_t id, void* ctx)) {
        desc_->group_by_callback = reinterpret_cast<ecs_group_by_action_t>(group_by_action);
        desc_->group_by = component;
        return *this;
    }

    /** Group and sort matched tables.
     * Same as group_by<T>(), but with the default group_by() action.
     *
     * @tparam T The component used to determine the group rank.
     */
    template <typename T>
    Base& group_by() {
        return this->group_by(_::type<T>::id(this->world_v()), nullptr);
    }

    /** Group and sort matched tables.
     * Same as group_by(), but with the default group_by() action.
     *
     * @param component The component used to determine the group rank.
     */
    Base& group_by(flecs::entity_t component) {
        return this->group_by(component, nullptr);
    }

    /** Specify context to be passed to the group_by() function.
     *
     * @param ctx Context to pass to the group_by() function.
     * @param ctx_free Function to clean up context (called when the query is deleted).
     */
    Base& group_by_ctx(void *ctx, ecs_ctx_free_t ctx_free = nullptr) {
        desc_->group_by_ctx = ctx;
        desc_->group_by_ctx_free = ctx_free;
        return *this;
    }

    /** Specify the on_group_create() action. */
    Base& on_group_create(ecs_group_create_action_t action) {
        desc_->on_group_create = action;
        return *this;
    }

    /** Specify the on_group_delete() action. */
    Base& on_group_delete(ecs_group_delete_action_t action) {
        desc_->on_group_delete = action;
        return *this;
    }

protected:
    virtual flecs::world_t* world_v() override = 0;
    int32_t term_index_;

    void copy_term(const query_builder_i& src) {
        if (src.term_) {
            this->set_term(
                &desc_->terms[src.term_ - src.desc_->terms], src);
        }
    }

private:
    operator Base&() {
        return *static_cast<Base*>(this);
    }

    ecs_query_desc_t *desc_;
};

}
